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
__attribute__((noinline)) void fn_00856284(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + 0x284u));  /* 00856284 MOV EDI,dword ptr [EBX + 0x284] */
    {   /* 0085628a CMP EDI,dword ptr [ESI + 0x284] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[6] + 0x284u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856290u; recomp_jump(c, 0x8562cau); return; }  /* 00856290 JE 0x8562ca */
    c->eip = 0x856290u; recomp_jump(c, 0x856292u); return;
}
__attribute__((noinline)) void fn_00856292(X86 *RECOMP_CTX c) {
    {   /* 00856292 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856294u; recomp_jump(c, 0x8562b0u); return; }  /* 00856294 JE 0x8562b0 */
    c->eip = 0x856294u; recomp_jump(c, 0x856296u); return;
}
__attribute__((noinline)) void fn_00856296(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 00856296 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 00856299 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085629a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8562a0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85629au; recomp_jump(c, 0x8562a0u); return;
}
__attribute__((noinline)) void fn_008562a0(X86 *RECOMP_CTX c) {
    {   /* 008562a0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8562a2u; recomp_jump(c, 0x8562b0u); return; }  /* 008562a2 JNE 0x8562b0 */
    c->eip = 0x8562a2u; recomp_jump(c, 0x8562a4u); return;
}
__attribute__((noinline)) void fn_008562a4(X86 *RECOMP_CTX c) {
    {   /* 008562a4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8562a6u; recomp_jump(c, 0x8562b0u); return; }  /* 008562a6 JE 0x8562b0 */
    c->eip = 0x8562a6u; recomp_jump(c, 0x8562a8u); return;
}
__attribute__((noinline)) void fn_008562a8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 008562a8 MOV EDX,dword ptr [EDI] */
    {   /* 008562aa PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 008562ac MOV ECX,EDI */
    {   /* 008562ae CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8562b0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8562aeu; recomp_jump(c, 0x8562b0u); return;
}
__attribute__((noinline)) void fn_008562b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x284u));  /* 008562b0 MOV EAX,dword ptr [ESI + 0x284] */
    {   /* 008562b6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x284u), (uint32_t)(c->r[0]));  /* 008562b8 MOV dword ptr [EBX + 0x284],EAX */
    if (c->eflags_zf) { c->eip = 0x8562beu; recomp_jump(c, 0x8562cau); return; }  /* 008562be JE 0x8562ca */
    c->eip = 0x8562beu; recomp_jump(c, 0x8562c0u); return;
}
__attribute__((noinline)) void fn_008562c0(X86 *RECOMP_CTX c) {
    {   /* 008562c0 ADD EAX,0x4 */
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
    {   /* 008562c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008562c4 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8562cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8562c4u; recomp_jump(c, 0x8562cau); return;
}
__attribute__((noinline)) void fn_008562ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x288u));  /* 008562ca MOV EAX,dword ptr [ESI + 0x288] */
    wr32((c->r[3] + 0x288u), (uint32_t)(c->r[0]));  /* 008562d0 MOV dword ptr [EBX + 0x288],EAX */
    c->r[1] = rd32((c->r[6] + 0x28cu));  /* 008562d6 MOV ECX,dword ptr [ESI + 0x28c] */
    wr32((c->r[3] + 0x28cu), (uint32_t)(c->r[1]));  /* 008562dc MOV dword ptr [EBX + 0x28c],ECX */
    c->r[2] = rd32((c->r[6] + 0x280u));  /* 008562e2 MOV EDX,dword ptr [ESI + 0x280] */
    {   /* 008562e8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 008562e9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[3] + 0x280u), (uint32_t)(c->r[2]));  /* 008562ea MOV dword ptr [EBX + 0x280],EDX */
    {   /* 008562f0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 008562f1 RET 0x8 */
}
__attribute__((noinline)) void fn_00856300(X86 *RECOMP_CTX c) {
    {   /* 00856300 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00856301 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 00856303 MOV EAX,dword ptr [ESI] */
    {   /* 00856305 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x856308u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x856305u; recomp_jump(c, 0x856308u); return;
}
__attribute__((noinline)) void fn_00856308(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00856308 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 0085630c MOV EDX,dword ptr [ECX] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0085630e MOV dword ptr [EAX + 0x8],EDX */
    wr32(c->r[0], (uint32_t)(0x0u));  /* 00856311 MOV dword ptr [EAX],0x0 */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 00856317 MOV ECX,dword ptr [ESI + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0085631a MOV dword ptr [EAX + 0x4],ECX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0085631d MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 00856320 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856322u; recomp_jump(c, 0x856330u); return; }  /* 00856322 JE 0x856330 */
    c->eip = 0x856322u; recomp_jump(c, 0x856324u); return;
}
__attribute__((noinline)) void fn_00856324(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 00856324 MOV dword ptr [ECX],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00856326 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 00856329 INC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    {   /* 0085632c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0085632d RET 0x4 */
}
__attribute__((noinline)) void fn_00856330(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 00856330 MOV dword ptr [ESI + 0x4],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00856333 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 00856336 INC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    {   /* 00856339 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0085633a RET 0x4 */
}
__attribute__((noinline)) void fn_00856360(X86 *RECOMP_CTX c) {
    {   /* 00856360 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856362 PUSH 0x98da18 */
        uint32_t v_ = 0x98da18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00856367 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085636d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085636e MOV dword ptr FS:[0x0],ESP */
    {   /* 00856375 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856376 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00856377 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00856379 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa5845cu));  /* 0085637d MOV dword ptr [ESI],0xa5845c */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00856383 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0085638b CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856390u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x85638bu; recomp_jump(c, 0x856390u); return;
}
__attribute__((noinline)) void fn_00856390(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00856390 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 00856392 MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32(c->r[6], (uint32_t)(0xa583a8u));  /* 0085639a MOV dword ptr [ESI],0xa583a8 */
    {   /* 008563a0 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8563a5u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x8563a0u; recomp_jump(c, 0x8563a5u); return;
}
__attribute__((noinline)) void fn_008563a5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 008563a5 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 008563a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008563a9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8563aeu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x8563a9u; recomp_jump(c, 0x8563aeu); return;
}
__attribute__((noinline)) void fn_008563ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 008563ae MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 008563b2 ADD ESP,0x4 */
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
    {   /* 008563b5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008563b6 MOV dword ptr FS:[0x0],ECX */
    {   /* 008563bd ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008563c0 RET */
}
__attribute__((noinline)) void fn_008563f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 008563f0 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 008563f4 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 008563f8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008563f9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 008563fa MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 008563fe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[0]);  /* 008563ff MOV ESI,dword ptr [EAX] */
    c->r[3] = c->r[1];  /* 00856401 MOV EBX,ECX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00856403 MOV ECX,dword ptr [ESI + 0x4] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 00856406 MOV dword ptr [EDX],ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00856408 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0085640b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[5]);  /* 0085640c MOV EDI,dword ptr [EBP] */
    {   /* 0085640f CMP EDI,EAX */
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
    if (c->eflags_zf) { c->eip = 0x856411u; recomp_jump(c, 0x856445u); return; }  /* 00856411 JE 0x856445 */
    c->eip = 0x856411u; recomp_jump(c, 0x856413u); return;
}
__attribute__((noinline)) void fn_00856413(X86 *RECOMP_CTX c) {
    {   /* 00856413 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856415u; recomp_jump(c, 0x856431u); return; }  /* 00856415 JE 0x856431 */
    c->eip = 0x856415u; recomp_jump(c, 0x856417u); return;
}
__attribute__((noinline)) void fn_00856417(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00856417 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085641a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085641b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x856421u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85641bu; recomp_jump(c, 0x856421u); return;
}
__attribute__((noinline)) void fn_00856421(X86 *RECOMP_CTX c) {
    {   /* 00856421 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x856423u; recomp_jump(c, 0x856431u); return; }  /* 00856423 JNE 0x856431 */
    c->eip = 0x856423u; recomp_jump(c, 0x856425u); return;
}
__attribute__((noinline)) void fn_00856425(X86 *RECOMP_CTX c) {
    {   /* 00856425 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856427u; recomp_jump(c, 0x856431u); return; }  /* 00856427 JE 0x856431 */
    c->eip = 0x856427u; recomp_jump(c, 0x856429u); return;
}
__attribute__((noinline)) void fn_00856429(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00856429 MOV EDX,dword ptr [EDI] */
    {   /* 0085642b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085642d MOV ECX,EDI */
    {   /* 0085642f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x856431u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85642fu; recomp_jump(c, 0x856431u); return;
}
__attribute__((noinline)) void fn_00856431(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00856431 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00856434 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[5], (uint32_t)(c->r[0]));  /* 00856436 MOV dword ptr [EBP],EAX */
    if (c->eflags_zf) { c->eip = 0x856439u; recomp_jump(c, 0x856445u); return; }  /* 00856439 JE 0x856445 */
    c->eip = 0x856439u; recomp_jump(c, 0x85643bu); return;
}
__attribute__((noinline)) void fn_0085643b(X86 *RECOMP_CTX c) {
    {   /* 0085643b ADD EAX,0x4 */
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
    {   /* 0085643e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085643f CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x856445u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85643fu; recomp_jump(c, 0x856445u); return;
}
__attribute__((noinline)) void fn_00856445(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00856445 MOV EAX,dword ptr [ESI] */
    {   /* 00856447 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856449u; recomp_jump(c, 0x856458u); return; }  /* 00856449 JE 0x856458 */
    c->eip = 0x856449u; recomp_jump(c, 0x85644bu); return;
}
__attribute__((noinline)) void fn_0085644b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0085644b MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0085644f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00856450 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00856451 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 00856452 MOV dword ptr [ECX],EAX */
    {   /* 00856454 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00856455 RET 0xc */
}
__attribute__((noinline)) void fn_00856458(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00856458 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[3]);  /* 0085645b MOV EDX,dword ptr [EBX] */
    {   /* 0085645d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0085645e MOV ECX,EBX */
    {   /* 00856460 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x856463u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x856460u; recomp_jump(c, 0x856463u); return;
}
__attribute__((noinline)) void fn_00856463(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 00856463 MOV ESI,dword ptr [EBX + 0x4] */
    {   /* 00856466 INC EAX */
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
    {   /* 00856467 CMP EAX,ESI */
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
    if (!c->eflags_cf) { c->eip = 0x856469u; recomp_jump(c, 0x85647fu); return; }  /* 00856469 JAE 0x85647f */
    c->eip = 0x856469u; recomp_jump(c, 0x85646bu); return;
}
__attribute__((noinline)) void fn_0085646b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0085646b MOV ECX,dword ptr [EBX + 0x8] */
    c->r[1] = (c->r[1] + c->r[0] * 4u);  /* 0085646e LEA ECX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x85646eu; recomp_jump(c, 0x856471u); return;
}
__attribute__((noinline)) void fn_00856471(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00856471 MOV EDX,dword ptr [ECX] */
    {   /* 00856473 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x856475u; recomp_jump(c, 0x856490u); return; }  /* 00856475 JNE 0x856490 */
    c->eip = 0x856475u; recomp_jump(c, 0x856477u); return;
}
__attribute__((noinline)) void fn_00856477(X86 *RECOMP_CTX c) {
    {   /* 00856477 INC EAX */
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
    {   /* 00856478 ADD ECX,0x4 */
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
    {   /* 0085647b CMP EAX,ESI */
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
    if (c->eflags_cf) { c->eip = 0x85647du; recomp_jump(c, 0x856471u); return; }  /* 0085647d JB 0x856471 */
    c->eip = 0x85647du; recomp_jump(c, 0x85647fu); return;
}
__attribute__((noinline)) void fn_0085647f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0085647f MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00856483 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00856484 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00856485 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->r[1], (uint32_t)(0x0u));  /* 00856486 MOV dword ptr [ECX],0x0 */
    {   /* 0085648c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0085648d RET 0xc */
}
__attribute__((noinline)) void fn_00856490(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00856490 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 00856494 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00856495 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00856496 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 00856497 MOV dword ptr [EAX],EDX */
    {   /* 00856499 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0085649a RET 0xc */
}
__attribute__((noinline)) void fn_008564a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 008564a0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008564a6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008564a8 PUSH 0x98da38 */
        uint32_t v_ = 0x98da38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008564ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008564ae MOV dword ptr FS:[0x0],ESP */
    {   /* 008564b5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008564b6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008564b7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008564b8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 008564b9 MOV EBX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 008564bd MOV EAX,dword ptr [ESP + 0x24] */
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 008564c1 MOV EDI,dword ptr [ESP + 0x28] */
    c->r[5] = rd32(0x9eb07cu);  /* 008564c5 MOV EBP,dword ptr [0x9eb07c] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[0]));  /* 008564cb MOV dword ptr [EBX + 0x4],EAX */
    c->r[6] = rd32((c->r[3] + 0x8u));  /* 008564ce MOV ESI,dword ptr [EBX + 0x8] */
    {   /* 008564d1 CMP ESI,EDI */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 008564d3 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x8564dbu; recomp_jump(c, 0x856508u); return; }  /* 008564db JE 0x856508 */
    c->eip = 0x8564dbu; recomp_jump(c, 0x8564ddu); return;
}
__attribute__((noinline)) void fn_008564dd(X86 *RECOMP_CTX c) {
    {   /* 008564dd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8564dfu; recomp_jump(c, 0x8564f7u); return; }  /* 008564df JE 0x8564f7 */
    c->eip = 0x8564dfu; recomp_jump(c, 0x8564e1u); return;
}
__attribute__((noinline)) void fn_008564e1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 008564e1 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 008564e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008564e5 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x8564e7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8564e5u; recomp_jump(c, 0x8564e7u); return;
}
__attribute__((noinline)) void fn_008564e7(X86 *RECOMP_CTX c) {
    {   /* 008564e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8564e9u; recomp_jump(c, 0x8564f7u); return; }  /* 008564e9 JNE 0x8564f7 */
    c->eip = 0x8564e9u; recomp_jump(c, 0x8564ebu); return;
}
__attribute__((noinline)) void fn_008564eb(X86 *RECOMP_CTX c) {
    {   /* 008564eb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8564edu; recomp_jump(c, 0x8564f7u); return; }  /* 008564ed JE 0x8564f7 */
    c->eip = 0x8564edu; recomp_jump(c, 0x8564efu); return;
}
__attribute__((noinline)) void fn_008564ef(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008564ef MOV EDX,dword ptr [ESI] */
    {   /* 008564f1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008564f3 MOV ECX,ESI */
    {   /* 008564f5 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8564f7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8564f5u; recomp_jump(c, 0x8564f7u); return;
}
__attribute__((noinline)) void fn_008564f7(X86 *RECOMP_CTX c) {
    {   /* 008564f7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[7]));  /* 008564f9 MOV dword ptr [EBX + 0x8],EDI */
    if (c->eflags_zf) { c->eip = 0x8564fcu; recomp_jump(c, 0x856508u); return; }  /* 008564fc JE 0x856508 */
    c->eip = 0x8564fcu; recomp_jump(c, 0x8564feu); return;
}
__attribute__((noinline)) void fn_008564fe(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 008564fe LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00856501 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856502 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x856508u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x856502u; recomp_jump(c, 0x856508u); return;
}
__attribute__((noinline)) void fn_00856508(X86 *RECOMP_CTX c) {
    {   /* 00856508 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0085650a MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x856512u; recomp_jump(c, 0x856526u); return; }  /* 00856512 JE 0x856526 */
    c->eip = 0x856512u; recomp_jump(c, 0x856514u); return;
}
__attribute__((noinline)) void fn_00856514(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 00856514 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 00856517 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856518 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x85651au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x856518u; recomp_jump(c, 0x85651au); return;
}
__attribute__((noinline)) void fn_0085651a(X86 *RECOMP_CTX c) {
    {   /* 0085651a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85651cu; recomp_jump(c, 0x856526u); return; }  /* 0085651c JNE 0x856526 */
    c->eip = 0x85651cu; recomp_jump(c, 0x85651eu); return;
}
__attribute__((noinline)) void fn_0085651e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0085651e MOV EDX,dword ptr [EDI] */
    {   /* 00856520 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00856522 MOV ECX,EDI */
    {   /* 00856524 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x856526u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x856524u; recomp_jump(c, 0x856526u); return;
}
__attribute__((noinline)) void fn_00856526(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00856526 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0085652a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0085652b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085652c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085652d MOV dword ptr FS:[0x0],ECX */
    {   /* 00856534 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00856535 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00856538 RET 0xc */
}
__attribute__((noinline)) void fn_00856540(X86 *RECOMP_CTX c) {
    {   /* 00856540 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856542 PUSH 0x98da58 */
        uint32_t v_ = 0x98da58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00856547 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085654d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085654e MOV dword ptr FS:[0x0],ESP */
    {   /* 00856555 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856556 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00856557 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 00856559 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa58478u));  /* 0085655d MOV dword ptr [ESI],0xa58478 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 00856563 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 0085656b CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856570u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x85656bu; recomp_jump(c, 0x856570u); return;
}
__attribute__((noinline)) void fn_00856570(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00856570 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 00856572 MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32(c->r[6], (uint32_t)(0xa583c4u));  /* 0085657a MOV dword ptr [ESI],0xa583c4 */
    {   /* 00856580 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856585u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x856580u; recomp_jump(c, 0x856585u); return;
}
__attribute__((noinline)) void fn_00856585(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00856585 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00856588 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856589 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85658eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x856589u; recomp_jump(c, 0x85658eu); return;
}
__attribute__((noinline)) void fn_0085658e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0085658e MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00856592 ADD ESP,0x4 */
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
    {   /* 00856595 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00856596 MOV dword ptr FS:[0x0],ECX */
    {   /* 0085659d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008565a0 RET */
}
__attribute__((noinline)) void fn_008565b0(X86 *RECOMP_CTX c) {
    {   /* 008565b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008565b1 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa583a8u));  /* 008565b3 MOV dword ptr [ESI],0xa583a8 */
    {   /* 008565b9 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8565beu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x8565b9u; recomp_jump(c, 0x8565beu); return;
}
__attribute__((noinline)) void fn_008565be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 008565be MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 008565c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008565c2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8565c7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x8565c2u; recomp_jump(c, 0x8565c7u); return;
}
__attribute__((noinline)) void fn_008565c7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 008565c7 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 008565cb ADD ESP,0x4 */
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
    {   /* 008565ce TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8565d0u; recomp_jump(c, 0x8565dbu); return; }  /* 008565d0 JE 0x8565db */
    c->eip = 0x8565d0u; recomp_jump(c, 0x8565d2u); return;
}
__attribute__((noinline)) void fn_008565d2(X86 *RECOMP_CTX c) {
    {   /* 008565d2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008565d3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8565d8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x8565d3u; recomp_jump(c, 0x8565d8u); return;
}
__attribute__((noinline)) void fn_008565d8(X86 *RECOMP_CTX c) {
    {   /* 008565d8 ADD ESP,0x4 */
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
    c->eip = 0x8565d8u; recomp_jump(c, 0x8565dbu); return;
}
__attribute__((noinline)) void fn_008565db(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 008565db MOV EAX,ESI */
    {   /* 008565dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008565de RET 0x4 */
}
__attribute__((noinline)) void fn_008565f0(X86 *RECOMP_CTX c) {
    {   /* 008565f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008565f1 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa583c4u));  /* 008565f3 MOV dword ptr [ESI],0xa583c4 */
    {   /* 008565f9 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8565feu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x8565f9u; recomp_jump(c, 0x8565feu); return;
}
__attribute__((noinline)) void fn_008565fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 008565fe MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00856601 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856602 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856607u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x856602u; recomp_jump(c, 0x856607u); return;
}
__attribute__((noinline)) void fn_00856607(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 00856607 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 0085660b ADD ESP,0x4 */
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
    {   /* 0085660e TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856610u; recomp_jump(c, 0x85661bu); return; }  /* 00856610 JE 0x85661b */
    c->eip = 0x856610u; recomp_jump(c, 0x856612u); return;
}
__attribute__((noinline)) void fn_00856612(X86 *RECOMP_CTX c) {
    {   /* 00856612 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856613 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856618u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x856613u; recomp_jump(c, 0x856618u); return;
}
__attribute__((noinline)) void fn_00856618(X86 *RECOMP_CTX c) {
    {   /* 00856618 ADD ESP,0x4 */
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
    c->eip = 0x856618u; recomp_jump(c, 0x85661bu); return;
}
__attribute__((noinline)) void fn_0085661b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0085661b MOV EAX,ESI */
    {   /* 0085661d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0085661e RET 0x4 */
}
__attribute__((noinline)) void fn_00856630(X86 *RECOMP_CTX c) {
    {   /* 00856630 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00856631 MOV ESI,ECX */
    {   /* 00856633 CALL 0x8561f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856638u);
        recomp_call(c, 0x8561f0u);
    }
    c->eip = 0x856633u; recomp_jump(c, 0x856638u); return;
}
__attribute__((noinline)) void fn_00856638(X86 *RECOMP_CTX c) {
    {   /* 00856638 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85663du; recomp_jump(c, 0x856648u); return; }  /* 0085663d JE 0x856648 */
    c->eip = 0x85663du; recomp_jump(c, 0x85663fu); return;
}
__attribute__((noinline)) void fn_0085663f(X86 *RECOMP_CTX c) {
    {   /* 0085663f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856640 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856645u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x856640u; recomp_jump(c, 0x856645u); return;
}
__attribute__((noinline)) void fn_00856645(X86 *RECOMP_CTX c) {
    {   /* 00856645 ADD ESP,0x4 */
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
    c->eip = 0x856645u; recomp_jump(c, 0x856648u); return;
}
__attribute__((noinline)) void fn_00856648(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00856648 MOV EAX,ESI */
    {   /* 0085664a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0085664b RET 0x4 */
}
__attribute__((noinline)) void fn_00856650(X86 *RECOMP_CTX c) {
    {   /* 00856650 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856652 PUSH 0x98daa1 */
        uint32_t v_ = 0x98daa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00856657 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085665d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085665e MOV dword ptr FS:[0x0],ESP */
    {   /* 00856665 SUB ESP,0x8 */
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
    {   /* 00856668 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856669 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085666a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085666b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0085666c MOV EDI,ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0085666e MOV dword ptr [ESP + 0x10],EDI */
    c->r[6] = rd32((c->r[7] + 0x1cu));  /* 00856672 MOV ESI,dword ptr [EDI + 0x1c] */
    {   /* 00856675 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x2u));  /* 00856677 MOV dword ptr [ESP + 0x20],0x2 */
    if (c->eflags_zf) { c->eip = 0x85667fu; recomp_jump(c, 0x8566a2u); return; }  /* 0085667f JE 0x8566a2 */
    c->eip = 0x85667fu; recomp_jump(c, 0x856681u); return;
}
__attribute__((noinline)) void fn_00856681(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00856681 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00856684 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856685 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85668bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x856685u; recomp_jump(c, 0x85668bu); return;
}
__attribute__((noinline)) void fn_0085668b(X86 *RECOMP_CTX c) {
    {   /* 0085668b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85668du; recomp_jump(c, 0x85669bu); return; }  /* 0085668d JNE 0x85669b */
    c->eip = 0x85668du; recomp_jump(c, 0x85668fu); return;
}
__attribute__((noinline)) void fn_0085668f(X86 *RECOMP_CTX c) {
    {   /* 0085668f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856691u; recomp_jump(c, 0x85669bu); return; }  /* 00856691 JE 0x85669b */
    c->eip = 0x856691u; recomp_jump(c, 0x856693u); return;
}
__attribute__((noinline)) void fn_00856693(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00856693 MOV EDX,dword ptr [ESI] */
    {   /* 00856695 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00856697 MOV ECX,ESI */
    {   /* 00856699 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85669bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x856699u; recomp_jump(c, 0x85669bu); return;
}
__attribute__((noinline)) void fn_0085669b(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x1cu), (uint32_t)(0x0u));  /* 0085669b MOV dword ptr [EDI + 0x1c],0x0 */
    c->eip = 0x85669bu; recomp_jump(c, 0x8566a2u); return;
}
__attribute__((noinline)) void fn_008566a2(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[7] + 0x20u);  /* 008566a2 LEA EBX,dword ptr [EDI + 0x20] */
    c->r[1] = c->r[3];  /* 008566a5 MOV ECX,EBX */
    {   /* 008566a7 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x8566acu);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x8566a7u; recomp_jump(c, 0x8566acu); return;
}
__attribute__((noinline)) void fn_008566ac(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x10u));  /* 008566ac MOV ESI,dword ptr [EDI + 0x10] */
    {   /* 008566af TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8566b1u; recomp_jump(c, 0x8566d3u); return; }  /* 008566b1 JE 0x8566d3 */
    c->eip = 0x8566b1u; recomp_jump(c, 0x8566b3u); return;
}
__attribute__((noinline)) void fn_008566b3(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x8u));  /* 008566b3 MOV EBP,dword ptr [ESI + 0x8] */
    {   /* 008566b6 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 008566b8 LEA EAX,dword ptr [ESI + 0x8] */
    c->r[6] = rd32(c->r[6]);  /* 008566bb MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x8566bdu; recomp_jump(c, 0x8566cfu); return; }  /* 008566bd JE 0x8566cf */
    c->eip = 0x8566bdu; recomp_jump(c, 0x8566bfu); return;
}
__attribute__((noinline)) void fn_008566bf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 008566bf MOV ECX,EBP */
    {   /* 008566c1 CALL 0x8b8320 */
        c->r[4] -= 4; wr32(c->r[4], 0x8566c6u);
        recomp_call(c, 0x8b8320u);
    }
    c->eip = 0x8566c1u; recomp_jump(c, 0x8566c6u); return;
}
__attribute__((noinline)) void fn_008566c6(X86 *RECOMP_CTX c) {
    {   /* 008566c6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008566c7 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8566ccu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x8566c7u; recomp_jump(c, 0x8566ccu); return;
}
__attribute__((noinline)) void fn_008566cc(X86 *RECOMP_CTX c) {
    {   /* 008566cc ADD ESP,0x4 */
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
    c->eip = 0x8566ccu; recomp_jump(c, 0x8566cfu); return;
}
__attribute__((noinline)) void fn_008566cf(X86 *RECOMP_CTX c) {
    {   /* 008566cf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8566d1u; recomp_jump(c, 0x8566b3u); return; }  /* 008566d1 JNE 0x8566b3 */
    c->eip = 0x8566d1u; recomp_jump(c, 0x8566d3u); return;
}
__attribute__((noinline)) void fn_008566d3(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[7] + 0xcu);  /* 008566d3 LEA EBP,dword ptr [EDI + 0xc] */
    c->r[1] = c->r[5];  /* 008566d6 MOV ECX,EBP */
    {   /* 008566d8 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x8566ddu);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x8566d8u; recomp_jump(c, 0x8566ddu); return;
}
__attribute__((noinline)) void fn_008566dd(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[3];  /* 008566dd MOV ESI,EBX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 008566df MOV dword ptr [ESP + 0x14],ESI */
    wr32(c->r[6], (uint32_t)(0xa33b2cu));  /* 008566e3 MOV dword ptr [ESI],0xa33b2c */
    c->r[1] = c->r[6];  /* 008566e9 MOV ECX,ESI */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x3u));  /* 008566eb MOV byte ptr [ESP + 0x20],0x3 */
    {   /* 008566f0 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x8566f5u);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x8566f0u; recomp_jump(c, 0x8566f5u); return;
}
__attribute__((noinline)) void fn_008566f5(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa33accu));  /* 008566f5 MOV dword ptr [ESI],0xa33acc */
    c->r[7] = rd32((c->r[7] + 0x1cu));  /* 008566fb MOV EDI,dword ptr [EDI + 0x1c] */
    {   /* 008566fe TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x0u));  /* 00856700 MOV byte ptr [ESP + 0x20],0x0 */
    if (c->eflags_zf) { c->eip = 0x856705u; recomp_jump(c, 0x856721u); return; }  /* 00856705 JE 0x856721 */
    c->eip = 0x856705u; recomp_jump(c, 0x856707u); return;
}
__attribute__((noinline)) void fn_00856707(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00856707 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0085670a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085670b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x856711u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85670bu; recomp_jump(c, 0x856711u); return;
}
__attribute__((noinline)) void fn_00856711(X86 *RECOMP_CTX c) {
    {   /* 00856711 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x856713u; recomp_jump(c, 0x856721u); return; }  /* 00856713 JNE 0x856721 */
    c->eip = 0x856713u; recomp_jump(c, 0x856715u); return;
}
__attribute__((noinline)) void fn_00856715(X86 *RECOMP_CTX c) {
    {   /* 00856715 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856717u; recomp_jump(c, 0x856721u); return; }  /* 00856717 JE 0x856721 */
    c->eip = 0x856717u; recomp_jump(c, 0x856719u); return;
}
__attribute__((noinline)) void fn_00856719(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00856719 MOV EDX,dword ptr [EDI] */
    {   /* 0085671b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0085671d MOV ECX,EDI */
    {   /* 0085671f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x856721u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85671fu; recomp_jump(c, 0x856721u); return;
}
__attribute__((noinline)) void fn_00856721(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 00856721 MOV dword ptr [ESP + 0x14],EBP */
    wr32(c->r[5], (uint32_t)(0xa58494u));  /* 00856725 MOV dword ptr [EBP],0xa58494 */
    c->r[1] = c->r[5];  /* 0085672c MOV ECX,EBP */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 0085672e MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 00856736 CALL 0x564b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x85673bu);
        recomp_call(c, 0x564b40u);
    }
    c->eip = 0x856736u; recomp_jump(c, 0x85673bu); return;
}
__attribute__((noinline)) void fn_0085673b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0085673b MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0085673f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00856740 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->r[5], (uint32_t)(0xa5839cu));  /* 00856741 MOV dword ptr [EBP],0xa5839c */
    {   /* 00856748 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00856749 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085674a MOV dword ptr FS:[0x0],ECX */
    {   /* 00856751 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00856754 RET */
}
__attribute__((noinline)) void fn_00856760(X86 *RECOMP_CTX c) {
    {   /* 00856760 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856762 PUSH 0x98dac6 */
        uint32_t v_ = 0x98dac6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00856767 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0085676d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0085676e MOV dword ptr FS:[0x0],ESP */
    {   /* 00856775 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856776 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 00856777 MOV EBP,ECX */
    c->r[0] = rd32((c->r[5] + 0x188u));  /* 00856779 MOV EAX,dword ptr [EBP + 0x188] */
    {   /* 0085677f CMP EAX,dword ptr [ESP + 0x1c] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x1cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856783u; recomp_jump(c, 0x856888u); return; }  /* 00856783 JE 0x856888 */
    c->eip = 0x856783u; recomp_jump(c, 0x856789u); return;
}
__attribute__((noinline)) void fn_00856789(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00856789 MOV ECX,EBP */
    {   /* 0085678b CALL 0x8881b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856790u);
        recomp_call(c, 0x8881b0u);
    }
    c->eip = 0x85678bu; recomp_jump(c, 0x856790u); return;
}
__attribute__((noinline)) void fn_00856790(X86 *RECOMP_CTX c) {
    {   /* 00856790 CMP dword ptr [0xb4f240],0x2 */
        uint32_t ad_ = 0xb4f240u;
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x856797u; recomp_jump(c, 0x8567f4u); return; }  /* 00856797 JL 0x8567f4 */
    c->eip = 0x856797u; recomp_jump(c, 0x856799u); return;
}
__attribute__((noinline)) void fn_00856799(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 00856799 MOV AL,byte ptr [0xb4f365] */
    {   /* 0085679e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8567a0u; recomp_jump(c, 0x8567f4u); return; }  /* 008567a0 JNE 0x8567f4 */
    c->eip = 0x8567a0u; recomp_jump(c, 0x8567a2u); return;
}
__attribute__((noinline)) void fn_008567a2(X86 *RECOMP_CTX c) {
    {   /* 008567a2 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008567a4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8567a9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8567a4u; recomp_jump(c, 0x8567a9u); return;
}
__attribute__((noinline)) void fn_008567a9(X86 *RECOMP_CTX c) {
    {   /* 008567a9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 008567ac MOV dword ptr [ESP + 0x4],EAX */
    {   /* 008567b0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 008567b2 MOV dword ptr [ESP + 0x10],0x0 */
    if (c->eflags_zf) { c->eip = 0x8567bau; recomp_jump(c, 0x8567d4u); return; }  /* 008567ba JE 0x8567d4 */
    c->eip = 0x8567bau; recomp_jump(c, 0x8567bcu); return;
}
__attribute__((noinline)) void fn_008567bc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 008567bc MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 008567c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008567c2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008567c4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008567c6 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008567c8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008567c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008567ca CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x8567cfu);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x8567cau; recomp_jump(c, 0x8567cfu); return;
}
__attribute__((noinline)) void fn_008567cf(X86 *RECOMP_CTX c) {
    {   /* 008567cf ADD ESP,0x18 */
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
    c->eip = 0x8567d2u; recomp_jump(c, 0x8567d6u); return;  /* 008567d2 JMP 0x8567d6 */
}
__attribute__((noinline)) void fn_008567d4(X86 *RECOMP_CTX c) {
    {   /* 008567d4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8567d4u; recomp_jump(c, 0x8567d6u); return;
}
__attribute__((noinline)) void fn_008567d6(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 008567d6 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 008567da PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x18cu);  /* 008567db LEA ECX,dword ptr [EBP + 0x18c] */
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 008567e1 MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 008567e9 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 008567ed CALL 0x567b50 */
        c->r[4] -= 4; wr32(c->r[4], 0x8567f2u);
        recomp_call(c, 0x567b50u);
    }
    c->eip = 0x8567edu; recomp_jump(c, 0x8567f2u); return;
}
__attribute__((noinline)) void fn_008567f2(X86 *RECOMP_CTX c) {
    c->eip = 0x8567f2u; recomp_jump(c, 0x856872u); return;  /* 008567f2 JMP 0x856872 */
}
__attribute__((noinline)) void fn_008567f4(X86 *RECOMP_CTX c) {
    {   /* 008567f4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008567f5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008567f6 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008567f8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8567fdu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8567f8u; recomp_jump(c, 0x8567fdu); return;
}
__attribute__((noinline)) void fn_008567fd(X86 *RECOMP_CTX c) {
    {   /* 008567fd ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00856800 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 00856804 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 00856806 MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x85680eu; recomp_jump(c, 0x85682du); return; }  /* 0085680e JE 0x85682d */
    c->eip = 0x85680eu; recomp_jump(c, 0x856810u); return;
}
__attribute__((noinline)) void fn_00856810(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00856810 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00856814 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856816 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856818 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085681a PUSH 0x194 */
        uint32_t v_ = 0x194u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085681f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856820 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856821 CALL 0x888070 */
        c->r[4] -= 4; wr32(c->r[4], 0x856826u);
        recomp_call(c, 0x888070u);
    }
    c->eip = 0x856821u; recomp_jump(c, 0x856826u); return;
}
__attribute__((noinline)) void fn_00856826(X86 *RECOMP_CTX c) {
    {   /* 00856826 ADD ESP,0x18 */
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
    c->r[7] = c->r[0];  /* 00856829 MOV EDI,EAX */
    c->eip = 0x85682bu; recomp_jump(c, 0x85682fu); return;  /* 0085682b JMP 0x85682f */
}
__attribute__((noinline)) void fn_0085682d(X86 *RECOMP_CTX c) {
    {   /* 0085682d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85682du; recomp_jump(c, 0x85682fu); return;
}
__attribute__((noinline)) void fn_0085682f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x18cu));  /* 0085682f MOV EDX,dword ptr [EBP + 0x18c] */
    c->r[6] = (c->r[5] + 0x18cu);  /* 00856835 LEA ESI,dword ptr [EBP + 0x18c] */
    c->r[1] = c->r[6];  /* 0085683b MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0085683d MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 00856845 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x856848u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x856845u; recomp_jump(c, 0x856848u); return;
}
__attribute__((noinline)) void fn_00856848(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[7]));  /* 00856848 MOV dword ptr [EAX + 0x8],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0085684b MOV dword ptr [EAX + 0x4],0x0 */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00856852 MOV ECX,dword ptr [ESI + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00856855 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00856857 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0085685a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85685cu; recomp_jump(c, 0x856863u); return; }  /* 0085685c JE 0x856863 */
    c->eip = 0x85685cu; recomp_jump(c, 0x85685eu); return;
}
__attribute__((noinline)) void fn_0085685e(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0085685e MOV dword ptr [ECX + 0x4],EAX */
    c->eip = 0x856861u; recomp_jump(c, 0x856866u); return;  /* 00856861 JMP 0x856866 */
}
__attribute__((noinline)) void fn_00856863(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00856863 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x856863u; recomp_jump(c, 0x856866u); return;
}
__attribute__((noinline)) void fn_00856866(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 00856866 MOV dword ptr [ESI + 0x4],EAX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 00856869 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0085686c INC EAX */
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
    {   /* 0085686d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0085686e MOV dword ptr [ESI + 0xc],EAX */
    {   /* 00856871 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x856871u; recomp_jump(c, 0x856872u); return;
}
__attribute__((noinline)) void fn_00856872(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16(0xb4f194u));  /* 00856872 MOVZX EDX,word ptr [0xb4f194] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00856879 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[2] = shl32_f(c, c->r[2], 0x8u);  /* 0085687d SHL EDX,0x8 */
    {   /* 00856880 OR EDX,EAX */
        uint32_t r_ = (c->r[2] | c->r[0]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x188u), (uint32_t)(c->r[2]));  /* 00856882 MOV dword ptr [EBP + 0x188],EDX */
    c->eip = 0x856882u; recomp_jump(c, 0x856888u); return;
}
__attribute__((noinline)) void fn_00856888(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00856888 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = (c->r[5] + 0x18cu);  /* 0085688c LEA EAX,dword ptr [EBP + 0x18c] */
    {   /* 00856892 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00856893 MOV dword ptr FS:[0x0],ECX */
    {   /* 0085689a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0085689d RET 0x10 */
}
__attribute__((noinline)) void fn_008568a0(X86 *RECOMP_CTX c) {
    {   /* 008568a0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008568a2 PUSH 0x98dadb */
        uint32_t v_ = 0x98dadbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008568a7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008568ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008568ae MOV dword ptr FS:[0x0],ESP */
    {   /* 008568b5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008568b6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008568b7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008568b8 PUSH 0x300 */
        uint32_t v_ = 0x300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 008568bd MOV EBX,ECX */
    {   /* 008568bf CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8568c4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8568bfu; recomp_jump(c, 0x8568c4u); return;
}
__attribute__((noinline)) void fn_008568c4(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 008568c4 MOV ESI,EAX */
    {   /* 008568c6 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 008568c9 MOV dword ptr [ESP + 0x8],ESI */
    {   /* 008568cd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 008568cf MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x8568d7u; recomp_jump(c, 0x8568fcu); return; }  /* 008568d7 JE 0x8568fc */
    c->eip = 0x8568d7u; recomp_jump(c, 0x8568d9u); return;
}
__attribute__((noinline)) void fn_008568d9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008568d9 MOV ECX,ESI */
    {   /* 008568db CALL 0x880400 */
        c->r[4] -= 4; wr32(c->r[4], 0x8568e0u);
        recomp_call(c, 0x880400u);
    }
    c->eip = 0x8568dbu; recomp_jump(c, 0x8568e0u); return;
}
__attribute__((noinline)) void fn_008568e0(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa583e0u));  /* 008568e0 MOV dword ptr [ESI],0xa583e0 */
    wr32((c->r[6] + 0x284u), (uint32_t)(0x0u));  /* 008568e6 MOV dword ptr [ESI + 0x284],0x0 */
    wr32((c->r[6] + 0x280u), (uint32_t)(0x0u));  /* 008568f0 MOV dword ptr [ESI + 0x280],0x0 */
    c->eip = 0x8568fau; recomp_jump(c, 0x8568feu); return;  /* 008568fa JMP 0x8568fe */
}
__attribute__((noinline)) void fn_008568fc(X86 *RECOMP_CTX c) {
    {   /* 008568fc XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8568fcu; recomp_jump(c, 0x8568feu); return;
}
__attribute__((noinline)) void fn_008568fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 008568fe MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00856902 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856903 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00856904 MOV ECX,EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00856906 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0085690e CALL 0x856270 */
        c->r[4] -= 4; wr32(c->r[4], 0x856913u);
        recomp_call(c, 0x856270u);
    }
    c->eip = 0x85690eu; recomp_jump(c, 0x856913u); return;
}
__attribute__((noinline)) void fn_00856913(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00856913 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[6];  /* 00856917 MOV EAX,ESI */
    {   /* 00856919 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0085691a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0085691b MOV dword ptr FS:[0x0],ECX */
    {   /* 00856922 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00856925 RET 0x4 */
}
__attribute__((noinline)) void fn_00856930(X86 *RECOMP_CTX c) {
    {   /* 00856930 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00856931 MOV ESI,ECX */
    {   /* 00856933 CALL 0x855fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856938u);
        recomp_call(c, 0x855fe0u);
    }
    c->eip = 0x856933u; recomp_jump(c, 0x856938u); return;
}
__attribute__((noinline)) void fn_00856938(X86 *RECOMP_CTX c) {
    {   /* 00856938 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85693du; recomp_jump(c, 0x856948u); return; }  /* 0085693d JE 0x856948 */
    c->eip = 0x85693du; recomp_jump(c, 0x85693fu); return;
}
__attribute__((noinline)) void fn_0085693f(X86 *RECOMP_CTX c) {
    {   /* 0085693f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856940 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856945u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x856940u; recomp_jump(c, 0x856945u); return;
}
__attribute__((noinline)) void fn_00856945(X86 *RECOMP_CTX c) {
    {   /* 00856945 ADD ESP,0x4 */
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
    c->eip = 0x856945u; recomp_jump(c, 0x856948u); return;
}
__attribute__((noinline)) void fn_00856948(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00856948 MOV EAX,ESI */
    {   /* 0085694a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0085694b RET 0x4 */
}
__attribute__((noinline)) void fn_00856950(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00856950 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00856956 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856958 PUSH 0x98daf8 */
        uint32_t v_ = 0x98daf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085695d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0085695e MOV EAX,dword ptr [ESP + 0x10] */
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00856962 MOV dword ptr FS:[0x0],ESP */
    {   /* 00856969 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085696a XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085696c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085696e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x85696fu; recomp_jump(c, 0x8569c1u); return; }  /* 0085696f JE 0x8569c1 */
    c->eip = 0x85696fu; recomp_jump(c, 0x856971u); return;
}
__attribute__((noinline)) void fn_00856971(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 00856971 MOV dword ptr [ESP + 0x18],0x0 */
    c->r[1] = (c->r[4] + 0x18u);  /* 00856979 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0085697d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085697e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f4c8u;  /* 0085697f MOV ECX,0xb4f4c8 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 00856984 MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 0085698c CALL 0x49a050 */
        c->r[4] -= 4; wr32(c->r[4], 0x856991u);
        recomp_call(c, 0x49a050u);
    }
    c->eip = 0x85698cu; recomp_jump(c, 0x856991u); return;
}
__attribute__((noinline)) void fn_00856991(X86 *RECOMP_CTX c) {
    {   /* 00856991 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 00856993 MOV ESI,dword ptr [ESP + 0x18] */
    if (c->eflags_zf) { c->eip = 0x856997u; recomp_jump(c, 0x85699fu); return; }  /* 00856997 JE 0x85699f */
    c->eip = 0x856997u; recomp_jump(c, 0x856999u); return;
}
__attribute__((noinline)) void fn_00856999(X86 *RECOMP_CTX c) {
    {   /* 00856999 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85699bu; recomp_jump(c, 0x85699fu); return; }  /* 0085699b JE 0x85699f */
    c->eip = 0x85699bu; recomp_jump(c, 0x85699du); return;
}
__attribute__((noinline)) void fn_0085699d(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0085699d MOV BL,0x1 */
    c->eip = 0x85699du; recomp_jump(c, 0x85699fu); return;
}
__attribute__((noinline)) void fn_0085699f(X86 *RECOMP_CTX c) {
    {   /* 0085699f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 008569a1 MOV dword ptr [ESP + 0x10],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x8569a9u; recomp_jump(c, 0x8569c1u); return; }  /* 008569a9 JE 0x8569c1 */
    c->eip = 0x8569a9u; recomp_jump(c, 0x8569abu); return;
}
__attribute__((noinline)) void fn_008569ab(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 008569ab LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 008569ae PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008569af CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8569b5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8569afu; recomp_jump(c, 0x8569b5u); return;
}
__attribute__((noinline)) void fn_008569b5(X86 *RECOMP_CTX c) {
    {   /* 008569b5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8569b7u; recomp_jump(c, 0x8569c1u); return; }  /* 008569b7 JNE 0x8569c1 */
    c->eip = 0x8569b7u; recomp_jump(c, 0x8569b9u); return;
}
__attribute__((noinline)) void fn_008569b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008569b9 MOV EAX,dword ptr [ESI] */
    {   /* 008569bb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008569bd MOV ECX,ESI */
    {   /* 008569bf CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8569c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8569bfu; recomp_jump(c, 0x8569c1u); return;
}
__attribute__((noinline)) void fn_008569c1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 008569c1 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 008569c5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 008569c6 MOV AL,BL */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 008569c8 MOV dword ptr FS:[0x0],ECX */
    {   /* 008569cf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 008569d0 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 008569d3 RET */
}
__attribute__((noinline)) void fn_008569e0(X86 *RECOMP_CTX c) {
    {   /* 008569e0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008569e2 PUSH 0x98dbd9 */
        uint32_t v_ = 0x98dbd9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 008569e7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 008569ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 008569ee MOV dword ptr FS:[0x0],ESP */
    {   /* 008569f5 SUB ESP,0x5f0 */
        uint32_t a_ = c->r[4], b_ = 0x5f0u;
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
    c->r[0] = rd32(0xad3404u);  /* 008569fb MOV EAX,dword ptr [0xad3404] */
    {   /* 00856a00 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856a01 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x5f4u), (uint32_t)(c->r[0]));  /* 00856a02 MOV dword ptr [ESP + 0x5f4],EAX */
    c->r[0] = rd32(0xb4f240u);  /* 00856a09 MOV EAX,dword ptr [0xb4f240] */
    {   /* 00856a0e XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00856a10 CMP EAX,EBX */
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
    {   /* 00856a12 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856a13 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x856a14u; recomp_jump(c, 0x856a6du); return; }  /* 00856a14 JE 0x856a6d */
    c->eip = 0x856a14u; recomp_jump(c, 0x856a16u); return;
}
__attribute__((noinline)) void fn_00856a16(X86 *RECOMP_CTX c) {
    {   /* 00856a16 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x16cu);  /* 00856a18 LEA ECX,dword ptr [ESP + 0x16c] */
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[7]));  /* 00856a1f MOV dword ptr [ESP + 0x68],EDI */
    {   /* 00856a23 CALL 0x70f0f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856a28u);
        recomp_call(c, 0x70f0f0u);
    }
    c->eip = 0x856a23u; recomp_jump(c, 0x856a28u); return;
}
__attribute__((noinline)) void fn_00856a28(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x16cu), (uint32_t)(0x9f24fcu));  /* 00856a28 MOV dword ptr [ESP + 0x16c],0x9f24fc */
    wr32((c->r[4] + 0x5f8u), (uint32_t)(c->r[3]));  /* 00856a33 MOV dword ptr [ESP + 0x5f8],EBX */
    wr32((c->r[4] + 0x5f4u), (uint32_t)(c->r[3]));  /* 00856a3a MOV dword ptr [ESP + 0x5f4],EBX */
    c->r[6] = rd32((c->r[4] + 0x610u));  /* 00856a41 MOV ESI,dword ptr [ESP + 0x610] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 00856a48 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 00856a4b CMP EAX,EBX */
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
    wr32((c->r[4] + 0x608u), (uint32_t)(c->r[3]));  /* 00856a4d MOV dword ptr [ESP + 0x608],EBX */
    if (!c->eflags_zf) { c->eip = 0x856a54u; recomp_jump(c, 0x856a74u); return; }  /* 00856a54 JNE 0x856a74 */
    c->eip = 0x856a54u; recomp_jump(c, 0x856a56u); return;
}
__attribute__((noinline)) void fn_00856a56(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x16cu);  /* 00856a56 LEA ECX,dword ptr [ESP + 0x16c] */
    wr32((c->r[4] + 0x608u), (uint32_t)(0xffffffffu));  /* 00856a5d MOV dword ptr [ESP + 0x608],0xffffffff */
    {   /* 00856a68 CALL 0x432b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x856a6du);
        recomp_call(c, 0x432b20u);
    }
    c->eip = 0x856a68u; recomp_jump(c, 0x856a6du); return;
}
__attribute__((noinline)) void fn_00856a6d(X86 *RECOMP_CTX c) {
    {   /* 00856a6d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x856a6fu; recomp_jump(c, 0x85780au); return;  /* 00856a6f JMP 0x85780a */
}
__attribute__((noinline)) void fn_00856a74(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[3]));  /* 00856a74 MOV dword ptr [ESP + 0x58],EBX */
    c->r[1] = (c->r[4] + 0x58u);  /* 00856a78 LEA ECX,dword ptr [ESP + 0x58] */
    {   /* 00856a7c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856a7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f4c8u;  /* 00856a7e MOV ECX,0xb4f4c8 */
    wr8((c->r[4] + 0x610u), (uint8_t)(0x1u));  /* 00856a83 MOV byte ptr [ESP + 0x610],0x1 */
    {   /* 00856a8b CALL 0x49a050 */
        c->r[4] -= 4; wr32(c->r[4], 0x856a90u);
        recomp_call(c, 0x49a050u);
    }
    c->eip = 0x856a8bu; recomp_jump(c, 0x856a90u); return;
}
__attribute__((noinline)) void fn_00856a90(X86 *RECOMP_CTX c) {
    {   /* 00856a90 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x856a92u; recomp_jump(c, 0x857791u); return; }  /* 00856a92 JNE 0x857791 */
    c->eip = 0x856a92u; recomp_jump(c, 0x856a98u); return;
}
__attribute__((noinline)) void fn_00856a98(X86 *RECOMP_CTX c) {
    {   /* 00856a98 CMP dword ptr [ESI + 0x4],EBX */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x856a9bu; recomp_jump(c, 0x856ac9u); return; }  /* 00856a9b JNE 0x856ac9 */
    c->eip = 0x856a9bu; recomp_jump(c, 0x856a9du); return;
}
__attribute__((noinline)) void fn_00856a9d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00856a9d MOV EAX,dword ptr [ESI] */
    {   /* 00856a9f CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x856aa1u; recomp_jump(c, 0x856ac9u); return; }  /* 00856aa1 JE 0x856ac9 */
    c->eip = 0x856aa1u; recomp_jump(c, 0x856aa3u); return;
}
__attribute__((noinline)) void fn_00856aa3(X86 *RECOMP_CTX c) {
    {   /* 00856aa3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x170u);  /* 00856aa4 LEA ECX,dword ptr [ESP + 0x170] */
    {   /* 00856aab CALL 0x706190 */
        c->r[4] -= 4; wr32(c->r[4], 0x856ab0u);
        recomp_call(c, 0x706190u);
    }
    c->eip = 0x856aabu; recomp_jump(c, 0x856ab0u); return;
}
__attribute__((noinline)) void fn_00856ab0(X86 *RECOMP_CTX c) {
    {   /* 00856ab0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856ab2u; recomp_jump(c, 0x856ac9u); return; }  /* 00856ab2 JE 0x856ac9 */
    c->eip = 0x856ab2u; recomp_jump(c, 0x856ab4u); return;
}
__attribute__((noinline)) void fn_00856ab4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x374u));  /* 00856ab4 MOV EDX,dword ptr [ESP + 0x374] */
    c->r[1] = rd32(c->r[2]);  /* 00856abb MOV ECX,dword ptr [EDX] */
    {   /* 00856abd CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x856abfu; recomp_jump(c, 0x856ac9u); return; }  /* 00856abf JE 0x856ac9 */
    c->eip = 0x856abfu; recomp_jump(c, 0x856ac1u); return;
}
__attribute__((noinline)) void fn_00856ac1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 00856ac1 MOV EAX,dword ptr [ECX] */
    {   /* 00856ac3 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x856ac6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x856ac3u; recomp_jump(c, 0x856ac6u); return;
}
__attribute__((noinline)) void fn_00856ac6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 00856ac6 MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x856ac6u; recomp_jump(c, 0x856ac9u); return;
}
__attribute__((noinline)) void fn_00856ac9(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x4u));  /* 00856ac9 MOV EBP,dword ptr [ESI + 0x4] */
    {   /* 00856acc CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856aceu; recomp_jump(c, 0x857791u); return; }  /* 00856ace JE 0x857791 */
    c->eip = 0x856aceu; recomp_jump(c, 0x856ad4u); return;
}
__attribute__((noinline)) void fn_00856ad4(X86 *RECOMP_CTX c) {
    {   /* 00856ad4 CMP EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x856ad6u; recomp_jump(c, 0x856b15u); return; }  /* 00856ad6 JE 0x856b15 */
    c->eip = 0x856ad6u; recomp_jump(c, 0x856ad8u); return;
}
__attribute__((noinline)) void fn_00856ad8(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[5] + 0x20au)));  /* 00856ad8 MOVZX EAX,word ptr [EBP + 0x20a] */
    {   /* 00856adf XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00856ae1 CMP EAX,EBX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x856ae3u; recomp_jump(c, 0x856b11u); return; }  /* 00856ae3 JBE 0x856b11 */
    c->eip = 0x856ae3u; recomp_jump(c, 0x856ae5u); return;
}
__attribute__((noinline)) void fn_00856ae5(X86 *RECOMP_CTX c) {
    {   /* 00856ae5 CMP EAX,ESI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x856ae7u; recomp_jump(c, 0x856b05u); return; }  /* 00856ae7 JBE 0x856b05 */
    c->eip = 0x856ae7u; recomp_jump(c, 0x856ae9u); return;
}
__attribute__((noinline)) void fn_00856ae9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x204u));  /* 00856ae9 MOV ECX,dword ptr [EBP + 0x204] */
    c->r[1] = rd32((c->r[1] + c->r[6] * 4u));  /* 00856aef MOV ECX,dword ptr [ECX + ESI*0x4] */
    {   /* 00856af2 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x856af4u; recomp_jump(c, 0x856b05u); return; }  /* 00856af4 JE 0x856b05 */
    c->eip = 0x856af4u; recomp_jump(c, 0x856af6u); return;
}
__attribute__((noinline)) void fn_00856af6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 00856af6 MOV EDX,dword ptr [ECX] */
    {   /* 00856af8 CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x856afbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x856af8u; recomp_jump(c, 0x856afbu); return;
}
__attribute__((noinline)) void fn_00856afb(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00856afb MOV EDI,EAX */
    {   /* 00856afd CMP EDI,EBX */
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
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[7]));  /* 00856aff MOV dword ptr [ESP + 0x68],EDI */
    if (!c->eflags_zf) { c->eip = 0x856b03u; recomp_jump(c, 0x856b15u); return; }  /* 00856b03 JNE 0x856b15 */
    c->eip = 0x856b03u; recomp_jump(c, 0x856b05u); return;
}
__attribute__((noinline)) void fn_00856b05(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[5] + 0x20au)));  /* 00856b05 MOVZX EAX,word ptr [EBP + 0x20a] */
    {   /* 00856b0c INC ESI */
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
    {   /* 00856b0d CMP EAX,ESI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x856b0fu; recomp_jump(c, 0x856ae9u); return; }  /* 00856b0f JA 0x856ae9 */
    c->eip = 0x856b0fu; recomp_jump(c, 0x856b11u); return;
}
__attribute__((noinline)) void fn_00856b11(X86 *RECOMP_CTX c) {
    {   /* 00856b11 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x856b13u; recomp_jump(c, 0x856ad4u); return; }  /* 00856b13 JE 0x856ad4 */
    c->eip = 0x856b13u; recomp_jump(c, 0x856b15u); return;
}
__attribute__((noinline)) void fn_00856b15(X86 *RECOMP_CTX c) {
    {   /* 00856b15 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856b16 PUSH 0xb48ec8 */
        uint32_t v_ = 0xb48ec8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856b1b CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x856b20u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x856b1bu; recomp_jump(c, 0x856b20u); return;
}
__attribute__((noinline)) void fn_00856b20(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f240u);  /* 00856b20 MOV EDX,dword ptr [0xb4f240] */
    {   /* 00856b26 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00856b28 ADD ESP,0x8 */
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
    {   /* 00856b2b CMP EDX,0x2 */
        uint32_t a_ = c->r[2], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_sf != c->eflags_of) ? 1u : 0u) & 0xffu);  /* 00856b2e SETL CL */
    {   /* 00856b31 DEC ECX */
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
    {   /* 00856b32 AND ECX,0x94 */
        uint32_t r_ = (c->r[1] & 0x94u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00856b38 ADD ECX,0x50 */
        uint32_t a_ = c->r[1], b_ = 0x50u;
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
    {   /* 00856b3b CMP EAX,EBX */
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
    c->r[6] = c->r[1];  /* 00856b3d MOV ESI,ECX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 00856b3f MOV dword ptr [ESP + 0x2c],ESI */
    if (!c->eflags_zf) { c->eip = 0x856b43u; recomp_jump(c, 0x856f70u); return; }  /* 00856b43 JNE 0x856f70 */
    c->eip = 0x856b43u; recomp_jump(c, 0x856b49u); return;
}
__attribute__((noinline)) void fn_00856b49(X86 *RECOMP_CTX c) {
    {   /* 00856b49 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856b4a PUSH 0xb48dac */
        uint32_t v_ = 0xb48dacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x2fu), (uint8_t)(0x0u));  /* 00856b4f MOV byte ptr [ESP + 0x2f],0x0 */
    {   /* 00856b54 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x856b59u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x856b54u; recomp_jump(c, 0x856b59u); return;
}
__attribute__((noinline)) void fn_00856b59(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x208u));  /* 00856b59 MOV EDI,dword ptr [EDI + 0x208] */
    {   /* 00856b5f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856b60 PUSH 0xb49324 */
        uint32_t v_ = 0xb49324u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856b65 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x856b6au);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x856b65u; recomp_jump(c, 0x856b6au); return;
}
__attribute__((noinline)) void fn_00856b6a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x1cu));  /* 00856b6a MOV EDX,dword ptr [EAX + 0x1c] */
    c->r[7] = rd32((c->r[0] + 0x44u));  /* 00856b6d MOV EDI,dword ptr [EAX + 0x44] */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[2]));  /* 00856b70 MOV dword ptr [ESP + 0x84],EDX */
    c->r[2] = rd32((c->r[0] + 0x20u));  /* 00856b77 MOV EDX,dword ptr [EAX + 0x20] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[2]));  /* 00856b7a MOV dword ptr [ESP + 0x60],EDX */
    c->r[2] = rd32((c->r[0] + 0x24u));  /* 00856b7e MOV EDX,dword ptr [EAX + 0x24] */
    {   /* 00856b81 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[0] + 0x8u))) & 0xffffu);  /* 00856b83 MOV CX,word ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x9cu), (uint32_t)(c->r[2]));  /* 00856b87 MOV dword ptr [ESP + 0x9c],EDX */
    c->r[2] = rd32((c->r[0] + 0x28u));  /* 00856b8e MOV EDX,dword ptr [EAX + 0x28] */
    c->r[0] = rd32((c->r[0] + 0x48u));  /* 00856b91 MOV EAX,dword ptr [EAX + 0x48] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 00856b94 MOV dword ptr [ESP + 0x7c],EAX */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[2]));  /* 00856b98 MOV dword ptr [ESP + 0xa0],EDX */
    c->r[5] = (uint32_t)((uint16_t)c->r[1]);  /* 00856b9f MOVZX EBP,CX */
    c->r[0] = 0xffffu;  /* 00856ba2 MOV EAX,0xffff */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 00856ba7 CDQ */
    {   /* 00856ba8 IDIV EBP */
        idiv32(c, (uint32_t)(c->r[5]), 0x856ba8u);
        if (reob_fault) return;
    }
    {   /* 00856baa ADD ESP,0x10 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 00856bad MOV dword ptr [ESP + 0x18],ECX */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[5]));  /* 00856bb1 MOV dword ptr [ESP + 0x78],EBP */
    {   /* 00856bb5 CMP SI,AX */
        uint32_t a_ = (uint16_t)c->r[6], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 00856bb8 MOV dword ptr [ESP + 0x10],EDX */
    if (c->eflags_cf) { c->eip = 0x856bbcu; recomp_jump(c, 0x856bc4u); return; }  /* 00856bbc JB 0x856bc4 */
    c->eip = 0x856bbcu; recomp_jump(c, 0x856bbeu); return;
}
__attribute__((noinline)) void fn_00856bbe(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00856bbe MOV ESI,EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 00856bc0 MOV dword ptr [ESP + 0x2c],ESI */
    c->eip = 0x856bc0u; recomp_jump(c, 0x856bc4u); return;
}
__attribute__((noinline)) void fn_00856bc4(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[7]);  /* 00856bc4 MOVZX ECX,DI */
    c->r[0] = 0xffffu;  /* 00856bc7 MOV EAX,0xffff */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 00856bcc CDQ */
    {   /* 00856bcd IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x856bcdu);
        if (reob_fault) return;
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 00856bcf MOV dword ptr [ESP + 0x1c],ECX */
    {   /* 00856bd3 CMP SI,AX */
        uint32_t a_ = (uint16_t)c->r[6], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x856bd6u; recomp_jump(c, 0x856bdeu); return; }  /* 00856bd6 JB 0x856bde */
    c->eip = 0x856bd6u; recomp_jump(c, 0x856bd8u); return;
}
__attribute__((noinline)) void fn_00856bd8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00856bd8 MOV ESI,EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 00856bda MOV dword ptr [ESP + 0x2c],ESI */
    c->eip = 0x856bdau; recomp_jump(c, 0x856bdeu); return;
}
__attribute__((noinline)) void fn_00856bde(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)((uint16_t)c->r[6]);  /* 00856bde MOVZX EDI,SI */
    c->r[6] = c->r[7];  /* 00856be1 MOV ESI,EDI */
    c->r[6] = imul2_32_f(c, c->r[6], c->r[5]);  /* 00856be3 IMUL ESI,EBP */
    c->r[1] = (c->r[6] + c->r[6] * 2u);  /* 00856be6 LEA ECX,dword ptr [ESI + ESI*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 00856be9 SHL ECX,0x2 */
    {   /* 00856bec PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856bed CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856bf2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x856bedu; recomp_jump(c, 0x856bf2u); return;
}
__attribute__((noinline)) void fn_00856bf2(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00856bf2 MOV EBX,EAX */
    {   /* 00856bf4 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 00856bf7 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 00856bfb TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0x2u));  /* 00856bfd MOV byte ptr [ESP + 0x608],0x2 */
    if (c->eflags_zf) { c->eip = 0x856c05u; recomp_jump(c, 0x856c1bu); return; }  /* 00856c05 JE 0x856c1b */
    c->eip = 0x856c05u; recomp_jump(c, 0x856c07u); return;
}
__attribute__((noinline)) void fn_00856c07(X86 *RECOMP_CTX c) {
    {   /* 00856c07 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856c0c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856c0d PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856c0f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856c10 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x856c15u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x856c10u; recomp_jump(c, 0x856c15u); return;
}
__attribute__((noinline)) void fn_00856c15(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[3]));  /* 00856c15 MOV dword ptr [ESP + 0x38],EBX */
    c->eip = 0x856c19u; recomp_jump(c, 0x856c23u); return;  /* 00856c19 JMP 0x856c23 */
}
__attribute__((noinline)) void fn_00856c1b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 00856c1b MOV dword ptr [ESP + 0x38],0x0 */
    c->eip = 0x856c1bu; recomp_jump(c, 0x856c23u); return;
}
__attribute__((noinline)) void fn_00856c23(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + c->r[6] * 2u);  /* 00856c23 LEA EDX,dword ptr [ESI + ESI*0x2] */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 00856c26 SHL EDX,0x2 */
    {   /* 00856c29 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x60cu), (uint8_t)(0x1u));  /* 00856c2a MOV byte ptr [ESP + 0x60c],0x1 */
    {   /* 00856c32 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856c37u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x856c32u; recomp_jump(c, 0x856c37u); return;
}
__attribute__((noinline)) void fn_00856c37(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00856c37 MOV EBX,EAX */
    {   /* 00856c39 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 00856c3c MOV dword ptr [ESP + 0x10],EBX */
    {   /* 00856c40 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0x3u));  /* 00856c42 MOV byte ptr [ESP + 0x608],0x3 */
    if (c->eflags_zf) { c->eip = 0x856c4au; recomp_jump(c, 0x856c60u); return; }  /* 00856c4a JE 0x856c60 */
    c->eip = 0x856c4au; recomp_jump(c, 0x856c4cu); return;
}
__attribute__((noinline)) void fn_00856c4c(X86 *RECOMP_CTX c) {
    {   /* 00856c4c PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856c51 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856c52 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856c54 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856c55 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x856c5au);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x856c55u; recomp_jump(c, 0x856c5au); return;
}
__attribute__((noinline)) void fn_00856c5a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 00856c5a MOV dword ptr [ESP + 0x20],EBX */
    c->eip = 0x856c5eu; recomp_jump(c, 0x856c68u); return;  /* 00856c5e JMP 0x856c68 */
}
__attribute__((noinline)) void fn_00856c60(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00856c60 MOV dword ptr [ESP + 0x20],0x0 */
    c->eip = 0x856c60u; recomp_jump(c, 0x856c68u); return;
}
__attribute__((noinline)) void fn_00856c68(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00856c68 MOV EAX,ESI */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 00856c6a SHL EAX,0x4 */
    {   /* 00856c6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x60cu), (uint8_t)(0x1u));  /* 00856c6e MOV byte ptr [ESP + 0x60c],0x1 */
    {   /* 00856c76 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856c7bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x856c76u; recomp_jump(c, 0x856c7bu); return;
}
__attribute__((noinline)) void fn_00856c7b(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00856c7b MOV EBX,EAX */
    {   /* 00856c7d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 00856c80 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 00856c84 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0x4u));  /* 00856c86 MOV byte ptr [ESP + 0x608],0x4 */
    if (c->eflags_zf) { c->eip = 0x856c8eu; recomp_jump(c, 0x856ca4u); return; }  /* 00856c8e JE 0x856ca4 */
    c->eip = 0x856c8eu; recomp_jump(c, 0x856c90u); return;
}
__attribute__((noinline)) void fn_00856c90(X86 *RECOMP_CTX c) {
    {   /* 00856c90 PUSH 0x4773f0 */
        uint32_t v_ = 0x4773f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856c95 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856c96 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856c98 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856c99 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x856c9eu);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x856c99u; recomp_jump(c, 0x856c9eu); return;
}
__attribute__((noinline)) void fn_00856c9e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[3]));  /* 00856c9e MOV dword ptr [ESP + 0x40],EBX */
    c->eip = 0x856ca2u; recomp_jump(c, 0x856cacu); return;  /* 00856ca2 JMP 0x856cac */
}
__attribute__((noinline)) void fn_00856ca4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 00856ca4 MOV dword ptr [ESP + 0x40],0x0 */
    c->eip = 0x856ca4u; recomp_jump(c, 0x856cacu); return;
}
__attribute__((noinline)) void fn_00856cac(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6] * 8u;  /* 00856cac LEA ECX,dword ptr [ESI*0x8] */
    {   /* 00856cb3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x60cu), (uint8_t)(0x1u));  /* 00856cb4 MOV byte ptr [ESP + 0x60c],0x1 */
    {   /* 00856cbc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856cc1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x856cbcu; recomp_jump(c, 0x856cc1u); return;
}
__attribute__((noinline)) void fn_00856cc1(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00856cc1 MOV EBX,EAX */
    {   /* 00856cc3 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 00856cc6 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 00856cca TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0x5u));  /* 00856ccc MOV byte ptr [ESP + 0x608],0x5 */
    if (c->eflags_zf) { c->eip = 0x856cd4u; recomp_jump(c, 0x856ceau); return; }  /* 00856cd4 JE 0x856cea */
    c->eip = 0x856cd4u; recomp_jump(c, 0x856cd6u); return;
}
__attribute__((noinline)) void fn_00856cd6(X86 *RECOMP_CTX c) {
    {   /* 00856cd6 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856cdb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856cdc PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856cde PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856cdf CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x856ce4u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x856cdfu; recomp_jump(c, 0x856ce4u); return;
}
__attribute__((noinline)) void fn_00856ce4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[3]));  /* 00856ce4 MOV dword ptr [ESP + 0x4c],EBX */
    c->eip = 0x856ce8u; recomp_jump(c, 0x856cf2u); return;  /* 00856ce8 JMP 0x856cf2 */
}
__attribute__((noinline)) void fn_00856cea(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 00856cea MOV dword ptr [ESP + 0x4c],0x0 */
    c->eip = 0x856ceau; recomp_jump(c, 0x856cf2u); return;
}
__attribute__((noinline)) void fn_00856cf2(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[6] * 4u;  /* 00856cf2 LEA EDX,dword ptr [ESI*0x4] */
    {   /* 00856cf9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x60cu), (uint8_t)(0x1u));  /* 00856cfa MOV byte ptr [ESP + 0x60c],0x1 */
    {   /* 00856d02 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856d07u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x856d02u; recomp_jump(c, 0x856d07u); return;
}
__attribute__((noinline)) void fn_00856d07(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[0]));  /* 00856d07 MOV dword ptr [ESP + 0x60],EAX */
    c->r[0] = c->r[7];  /* 00856d0b MOV EAX,EDI */
    c->r[0] = imul2_32_f(c, c->r[0], rd32((c->r[4] + 0x20u)));  /* 00856d0d IMUL EAX,dword ptr [ESP + 0x20] */
    c->r[0] = shl32_f(c, c->r[0], 0x1u);  /* 00856d12 SHL EAX,0x1 */
    {   /* 00856d14 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856d15 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856d1au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x856d15u; recomp_jump(c, 0x856d1au); return;
}
__attribute__((noinline)) void fn_00856d1a(X86 *RECOMP_CTX c) {
    {   /* 00856d1a XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00856d1c ADD ESP,0x8 */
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
    {   /* 00856d1f CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 00856d21 MOV dword ptr [ESP + 0x30],EAX */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[6]));  /* 00856d25 MOV dword ptr [ESP + 0x80],ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[6]));  /* 00856d2c MOV dword ptr [ESP + 0x48],ESI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x856d30u; recomp_jump(c, 0x856f02u); return; }  /* 00856d30 JLE 0x856f02 */
    c->eip = 0x856d30u; recomp_jump(c, 0x856d36u); return;
}
__attribute__((noinline)) void fn_00856d36(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x4cu));  /* 00856d36 MOV EDI,dword ptr [ESP + 0x4c] */
    c->r[2] = (c->r[5] + c->r[5] * 2u);  /* 00856d3a LEA EDX,dword ptr [EBP + EBP*0x2] */
    {   /* 00856d3e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 00856d40 SHL EDX,0x2 */
    c->r[0] = c->r[5];  /* 00856d43 MOV EAX,EBP */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 00856d45 SHL EAX,0x4 */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00856d48 MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00856d4c MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 00856d50 MOV dword ptr [ESP + 0x28],EAX */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 00856d54 MOV EAX,dword ptr [ESP + 0x40] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 00856d58 MOV dword ptr [ESP + 0x3c],EDI */
    c->r[7] = rd32((c->r[4] + 0x5cu));  /* 00856d5c MOV EDI,dword ptr [ESP + 0x5c] */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[1]));  /* 00856d60 MOV dword ptr [ESP + 0x7c],ECX */
    wr32((c->r[4] + 0x70u), (uint32_t)(c->r[2]));  /* 00856d64 MOV dword ptr [ESP + 0x70],EDX */
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 00856d68 MOV dword ptr [ESP + 0x54],EAX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 00856d6c MOV dword ptr [ESP + 0x34],EDI */
    c->eip = 0x856d6cu; recomp_jump(c, 0x856d70u); return;
}
__attribute__((noinline)) void fn_00856d70(X86 *RECOMP_CTX c) {
    {   /* 00856d70 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x856d72u; recomp_jump(c, 0x856e86u); return; }  /* 00856d72 JLE 0x856e86 */
    c->eip = 0x856d72u; recomp_jump(c, 0x856d78u); return;
}
__attribute__((noinline)) void fn_00856d78(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8cu));  /* 00856d78 MOV ECX,dword ptr [ESP + 0x8c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x48u)));  /* 00856d7f FILD dword ptr [ESP + 0x48] */
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 00856d83 MOV EBX,dword ptr [ESP + 0x20] */
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 00856d87 MOV EDI,dword ptr [ESP + 0x38] */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 00856d8b MOV EDX,dword ptr [ESP + 0x34] */
    c->r[6] = rd32((c->r[4] + 0x90u));  /* 00856d8f MOV ESI,dword ptr [ESP + 0x90] */
    {   /* 00856d96 SUB EDI,EBX */
        uint32_t a_ = c->r[7], b_ = c->r[3];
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
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[1]));  /* 00856d98 MOV dword ptr [ESP + 0x44],ECX */
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 00856d9c MOV ECX,dword ptr [ESP + 0x50] */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[7]));  /* 00856da0 MOV dword ptr [ESP + 0x64],EDI */
    c->r[7] = rd32((c->r[4] + 0x74u));  /* 00856da4 MOV EDI,dword ptr [ESP + 0x74] */
    c->r[3] = c->r[1];  /* 00856da8 MOV EBX,ECX */
    {   /* 00856daa SUB EDI,EBX */
        uint32_t a_ = c->r[7], b_ = c->r[3];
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
    wr32((c->r[4] + 0x88u), (uint32_t)(c->r[2]));  /* 00856dac MOV dword ptr [ESP + 0x88],EDX */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 00856db3 MOV EDX,dword ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 00856db7 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00856dbb MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[7]));  /* 00856dbf MOV dword ptr [ESP + 0x60],EDI */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[5]));  /* 00856dc3 MOV dword ptr [ESP + 0x84],EBP */
    c->eip = 0x856dcau; recomp_jump(c, 0x856dd0u); return;  /* 00856dca JMP 0x856dd0 */
}
__attribute__((noinline)) void fn_00856dcc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x60u));  /* 00856dcc MOV EDI,dword ptr [ESP + 0x60] */
    c->eip = 0x856dccu; recomp_jump(c, 0x856dd0u); return;
}
__attribute__((noinline)) void fn_00856dd0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x64u));  /* 00856dd0 MOV EBX,dword ptr [ESP + 0x64] */
    fpush_st(c, 0);  /* 00856dd4 FLD ST0 */
    {   /* 00856dd6 ADD EDI,ECX */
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
    c->r[5] = rd32(c->r[7]);  /* 00856dd8 MOV EBP,dword ptr [EDI] */
    {   /* 00856dda ADD EBX,EAX */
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
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 00856ddc MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 00856dde MOV EBP,dword ptr [EDI + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 00856de1 MOV dword ptr [EBX + 0x4],EBP */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 00856de4 MOV EDI,dword ptr [EDI + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[7]));  /* 00856de7 MOV dword ptr [EBX + 0x8],EDI */
    c->r[7] = c->r[1];  /* 00856dea MOV EDI,ECX */
    c->r[5] = rd32(c->r[7]);  /* 00856dec MOV EBP,dword ptr [EDI] */
    c->r[3] = c->r[0];  /* 00856dee MOV EBX,EAX */
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 00856df0 MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 00856df2 MOV EBP,dword ptr [EDI + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 00856df5 MOV dword ptr [EBX + 0x4],EBP */
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 00856df8 MOV EDI,dword ptr [EDI + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[7]));  /* 00856dfb MOV dword ptr [EBX + 0x8],EDI */
    c->r[7] = rd32((c->r[4] + 0x44u));  /* 00856dfe MOV EDI,dword ptr [ESP + 0x44] */
    c->r[5] = rd32(c->r[7]);  /* 00856e02 MOV EBP,dword ptr [EDI] */
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00856e04 MOV EBX,dword ptr [ESP + 0x14] */
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 00856e08 MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 00856e0a MOV EBP,dword ptr [EDI + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 00856e0d MOV dword ptr [EBX + 0x4],EBP */
    c->r[5] = rd32((c->r[7] + 0x8u));  /* 00856e10 MOV EBP,dword ptr [EDI + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[5]));  /* 00856e13 MOV dword ptr [EBX + 0x8],EBP */
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 00856e16 MOV EDI,dword ptr [EDI + 0xc] */
    wr32((c->r[3] + 0xcu), (uint32_t)(c->r[7]));  /* 00856e19 MOV dword ptr [EBX + 0xc],EDI */
    c->r[7] = rd32(c->r[6]);  /* 00856e1c MOV EDI,dword ptr [ESI] */
    wr32(c->r[2], (uint32_t)(c->r[7]));  /* 00856e1e MOV dword ptr [EDX],EDI */
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 00856e20 MOV EDI,dword ptr [ESI + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[7]));  /* 00856e23 MOV dword ptr [EDX + 0x4],EDI */
    c->r[7] = rd32((c->r[4] + 0x88u));  /* 00856e26 MOV EDI,dword ptr [ESP + 0x88] */
    {   /* 00856e2d FSTP float ptr [EDI] */
        wrf32(c->r[7], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00856e2f ADD EDI,0x4 */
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
    wr32((c->r[4] + 0x88u), (uint32_t)(c->r[7]));  /* 00856e32 MOV dword ptr [ESP + 0x88],EDI */
    c->r[5] = c->r[3];  /* 00856e39 MOV EBP,EBX */
    c->r[3] = rd32((c->r[4] + 0x44u));  /* 00856e3b MOV EBX,dword ptr [ESP + 0x44] */
    c->r[7] = 0x10u;  /* 00856e3f MOV EDI,0x10 */
    {   /* 00856e44 ADD EBP,EDI */
        uint32_t a_ = c->r[5], b_ = c->r[7];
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
    {   /* 00856e46 ADD EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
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
    c->r[7] = rd32((c->r[4] + 0x84u));  /* 00856e48 MOV EDI,dword ptr [ESP + 0x84] */
    {   /* 00856e4f ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    {   /* 00856e52 ADD ECX,0xc */
        uint32_t a_ = c->r[1], b_ = 0xcu;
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
    {   /* 00856e55 ADD EDX,0x8 */
        uint32_t a_ = c->r[2], b_ = 0x8u;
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
    {   /* 00856e58 ADD ESI,0x8 */
        uint32_t a_ = c->r[6], b_ = 0x8u;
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
    {   /* 00856e5b DEC EDI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 00856e5c MOV dword ptr [ESP + 0x14],EBP */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 00856e60 MOV dword ptr [ESP + 0x44],EBX */
    wr32((c->r[4] + 0x84u), (uint32_t)(c->r[7]));  /* 00856e64 MOV dword ptr [ESP + 0x84],EDI */
    if (!c->eflags_zf) { c->eip = 0x856e6bu; recomp_jump(c, 0x856dccu); return; }  /* 00856e6b JNE 0x856dcc */
    c->eip = 0x856e6bu; recomp_jump(c, 0x856e71u); return;
}
__attribute__((noinline)) void fn_00856e71(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x80u));  /* 00856e71 MOV ESI,dword ptr [ESP + 0x80] */
    fdrop(c);  /* 00856e78 FSTP ST0 */
    c->r[1] = rd32((c->r[4] + 0x7cu));  /* 00856e7a MOV ECX,dword ptr [ESP + 0x7c] */
    c->r[2] = rd32((c->r[4] + 0x70u));  /* 00856e7e MOV EDX,dword ptr [ESP + 0x70] */
    c->r[5] = rd32((c->r[4] + 0x78u));  /* 00856e82 MOV EBP,dword ptr [ESP + 0x78] */
    c->eip = 0x856e82u; recomp_jump(c, 0x856e86u); return;
}
__attribute__((noinline)) void fn_00856e86(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 00856e86 MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 00856e8a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00856e8c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x856e8eu; recomp_jump(c, 0x856eb4u); return; }  /* 00856e8e JLE 0x856eb4 */
    c->eip = 0x856e8eu; recomp_jump(c, 0x856e90u); return;
}
__attribute__((noinline)) void fn_00856e90(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x30u));  /* 00856e90 MOV EDI,dword ptr [ESP + 0x30] */
    c->eip = 0x856e90u; recomp_jump(c, 0x856e94u); return;
}
__attribute__((noinline)) void fn_00856e94(X86 *RECOMP_CTX c) {
L_00856e94: ;
    c->r[3] = rd32((c->r[4] + 0x6cu));  /* 00856e94 MOV EBX,dword ptr [ESP + 0x6c] */
    c->r[3] = (c->r[3] & 0xffff0000u) | ((rd16((c->r[3] + c->r[0] * 2u))) & 0xffffu);  /* 00856e98 MOV BX,word ptr [EBX + EAX*0x2] */
    {   /* 00856e9c ADD BX,CX */
        uint32_t a_ = (uint16_t)c->r[3], b_ = (uint16_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[3] = (c->r[3] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[7] + c->r[6] * 2u), (uint16_t)((uint16_t)c->r[3]));  /* 00856e9f MOV word ptr [EDI + ESI*0x2],BX */
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 00856ea3 MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 00856ea7 INC ESI */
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
    {   /* 00856ea8 INC EAX */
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
    {   /* 00856ea9 CMP EAX,EBX */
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
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x00856e94u); }  /* 00856eab JL 0x856e94 */
    c->eip = 0x856eabu; recomp_jump(c, 0x856eadu); return;
}
__attribute__((noinline)) void fn_00856ead(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[6]));  /* 00856ead MOV dword ptr [ESP + 0x80],ESI */
    c->eip = 0x856eadu; recomp_jump(c, 0x856eb4u); return;
}
__attribute__((noinline)) void fn_00856eb4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x34u));  /* 00856eb4 MOV EDI,dword ptr [ESP + 0x34] */
    c->r[3] = rd32((c->r[4] + 0x48u));  /* 00856eb8 MOV EBX,dword ptr [ESP + 0x48] */
    c->r[0] = c->r[5] * 4u;  /* 00856ebc LEA EAX,dword ptr [EBP*0x4] */
    {   /* 00856ec3 ADD EDI,EAX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 00856ec5 MOV dword ptr [ESP + 0x34],EDI */
    c->r[7] = rd32((c->r[4] + 0x3cu));  /* 00856ec9 MOV EDI,dword ptr [ESP + 0x3c] */
    c->r[0] = c->r[5] * 8u;  /* 00856ecd LEA EAX,dword ptr [EBP*0x8] */
    {   /* 00856ed4 ADD EDI,EAX */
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
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 00856ed6 MOV EAX,dword ptr [ESP + 0x54] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 00856eda MOV dword ptr [ESP + 0x3c],EDI */
    {   /* 00856ede ADD EAX,dword ptr [ESP + 0x10] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x10u));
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
    {   /* 00856ee2 ADD dword ptr [ESP + 0x28],EDX */
        uint32_t ad_ = (c->r[4] + 0x28u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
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
    c->r[7] = (uint32_t)(rd16((c->r[4] + 0x2cu)));  /* 00856ee6 MOVZX EDI,word ptr [ESP + 0x2c] */
    {   /* 00856eeb INC EBX */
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
    {   /* 00856eec ADD ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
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
    {   /* 00856eee CMP EBX,EDI */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 00856ef0 MOV dword ptr [ESP + 0x48],EBX */
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[1]));  /* 00856ef4 MOV dword ptr [ESP + 0x7c],ECX */
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 00856ef8 MOV dword ptr [ESP + 0x54],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x856efcu; recomp_jump(c, 0x856d70u); return; }  /* 00856efc JL 0x856d70 */
    c->eip = 0x856efcu; recomp_jump(c, 0x856f02u); return;
}
__attribute__((noinline)) void fn_00856f02(X86 *RECOMP_CTX c) {
    c->r[0] = 0x55555556u;  /* 00856f02 MOV EAX,0x55555556 */
    imul32(c, (uint32_t)(rd32((c->r[4] + 0x1cu))));  /* 00856f07 IMUL dword ptr [ESP + 0x1c] */
    c->r[3] = c->r[2];  /* 00856f0b MOV EBX,EDX */
    c->r[3] = shr32_f(c, c->r[3], 0x1fu);  /* 00856f0d SHR EBX,0x1f */
    {   /* 00856f10 ADD EBX,EDX */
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
    {   /* 00856f12 PUSH 0x5c */
        uint32_t v_ = 0x5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 00856f14 MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 00856f18 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x856f1du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x856f18u; recomp_jump(c, 0x856f1du); return;
}
__attribute__((noinline)) void fn_00856f1d(X86 *RECOMP_CTX c) {
    {   /* 00856f1d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00856f20 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00856f24 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0x6u));  /* 00856f26 MOV byte ptr [ESP + 0x608],0x6 */
    if (c->eflags_zf) { c->eip = 0x856f2eu; recomp_jump(c, 0x8573b6u); return; }  /* 00856f2e JE 0x8573b6 */
    c->eip = 0x856f2eu; recomp_jump(c, 0x856f34u); return;
}
__attribute__((noinline)) void fn_00856f34(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 00856f34 MOV ESI,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00856f38 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[3] = imul2_32_f(c, c->r[3], c->r[6]);  /* 00856f3c IMUL EBX,ESI */
    c->r[2] = c->r[6];  /* 00856f3f MOV EDX,ESI */
    c->r[2] = imul2_32_f(c, c->r[2], rd32((c->r[4] + 0x18u)));  /* 00856f41 IMUL EDX,dword ptr [ESP + 0x18] */
    {   /* 00856f46 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856f48 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856f49 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x58u));  /* 00856f4a MOV ECX,dword ptr [ESP + 0x58] */
    {   /* 00856f4e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856f4f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856f51 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856f53 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 00856f54 MOV ECX,dword ptr [ESP + 0x5c] */
    {   /* 00856f58 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 00856f59 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 00856f5d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 00856f5e MOV ECX,dword ptr [ESP + 0x5c] */
    {   /* 00856f62 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856f63 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00856f64 MOV ECX,EAX */
    {   /* 00856f66 CALL 0x762780 */
        c->r[4] -= 4; wr32(c->r[4], 0x856f6bu);
        recomp_call(c, 0x762780u);
    }
    c->eip = 0x856f66u; recomp_jump(c, 0x856f6bu); return;
}
__attribute__((noinline)) void fn_00856f6b(X86 *RECOMP_CTX c) {
    c->eip = 0x856f6bu; recomp_jump(c, 0x8573b8u); return;  /* 00856f6b JMP 0x8573b8 */
}
__attribute__((noinline)) void fn_00856f70(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x208u));  /* 00856f70 MOV EDI,dword ptr [EDI + 0x208] */
    {   /* 00856f76 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00856f77 PUSH 0xb48ed0 */
        uint32_t v_ = 0xb48ed0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x2fu), (uint8_t)(0x1u));  /* 00856f7c MOV byte ptr [ESP + 0x2f],0x1 */
    {   /* 00856f81 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x856f86u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x856f81u; recomp_jump(c, 0x856f86u); return;
}
__attribute__((noinline)) void fn_00856f86(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x1cu));  /* 00856f86 MOV EDX,dword ptr [EAX + 0x1c] */
    c->r[7] = rd32((c->r[0] + 0x48u));  /* 00856f89 MOV EDI,dword ptr [EAX + 0x48] */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[2]));  /* 00856f8c MOV dword ptr [ESP + 0x74],EDX */
    c->r[2] = rd32((c->r[0] + 0x20u));  /* 00856f90 MOV EDX,dword ptr [EAX + 0x20] */
    wr32((c->r[4] + 0x80u), (uint32_t)(c->r[2]));  /* 00856f93 MOV dword ptr [ESP + 0x80],EDX */
    c->r[2] = rd32((c->r[0] + 0x24u));  /* 00856f9a MOV EDX,dword ptr [EAX + 0x24] */
    {   /* 00856f9d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[0] + 0x8u))) & 0xffffu);  /* 00856f9f MOV CX,word ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[2]));  /* 00856fa3 MOV dword ptr [ESP + 0x78],EDX */
    c->r[2] = rd32((c->r[0] + 0x28u));  /* 00856fa7 MOV EDX,dword ptr [EAX + 0x28] */
    c->r[0] = rd32((c->r[0] + 0x4cu));  /* 00856faa MOV EAX,dword ptr [EAX + 0x4c] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 00856fad MOV dword ptr [ESP + 0x40],EAX */
    wr32((c->r[4] + 0x6cu), (uint32_t)(c->r[2]));  /* 00856fb1 MOV dword ptr [ESP + 0x6c],EDX */
    c->r[0] = 0xffffu;  /* 00856fb5 MOV EAX,0xffff */
    c->r[5] = (uint32_t)((uint16_t)c->r[1]);  /* 00856fba MOVZX EBP,CX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 00856fbd CDQ */
    {   /* 00856fbe IDIV EBP */
        idiv32(c, (uint32_t)(c->r[5]), 0x856fbeu);
        if (reob_fault) return;
    }
    {   /* 00856fc0 ADD ESP,0x8 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 00856fc3 MOV dword ptr [ESP + 0x18],ECX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 00856fc7 MOV dword ptr [ESP + 0x1c],EDI */
    {   /* 00856fcb CMP SI,AX */
        uint32_t a_ = (uint16_t)c->r[6], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 00856fce MOV dword ptr [ESP + 0x10],EDX */
    if (c->eflags_cf) { c->eip = 0x856fd2u; recomp_jump(c, 0x856fdau); return; }  /* 00856fd2 JB 0x856fda */
    c->eip = 0x856fd2u; recomp_jump(c, 0x856fd4u); return;
}
__attribute__((noinline)) void fn_00856fd4(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00856fd4 MOV ESI,EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 00856fd6 MOV dword ptr [ESP + 0x2c],ESI */
    c->eip = 0x856fd6u; recomp_jump(c, 0x856fdau); return;
}
__attribute__((noinline)) void fn_00856fda(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16(c->r[7]));  /* 00856fda MOVZX EAX,word ptr [EDI] */
    c->r[1] = c->r[0];  /* 00856fdd MOV ECX,EAX */
    {   /* 00856fdf AND ECX,0x80000001 */
        uint32_t r_ = (c->r[1] & 0x80000001u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x856fe5u; recomp_jump(c, 0x856fecu); return; }  /* 00856fe5 JNS 0x856fec */
    c->eip = 0x856fe5u; recomp_jump(c, 0x856fe7u); return;
}
__attribute__((noinline)) void fn_00856fe7(X86 *RECOMP_CTX c) {
    {   /* 00856fe7 DEC ECX */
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
    {   /* 00856fe8 OR ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] | 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00856feb INC ECX */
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
    c->eip = 0x856febu; recomp_jump(c, 0x856fecu); return;
}
__attribute__((noinline)) void fn_00856fec(X86 *RECOMP_CTX c) {
    {   /* 00856fec NEG ECX */
        uint32_t b_ = c->r[1], a_ = 0u;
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
    {   /* 00856fee SBB ECX,ECX */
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
    {   /* 00856ff0 NEG ECX */
        uint32_t b_ = c->r[1], a_ = 0u;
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
    {   /* 00856ff2 ADD ECX,0x2 */
        uint32_t a_ = c->r[1], b_ = 0x2u;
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
    {   /* 00856ff5 ADD ECX,EAX */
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
    c->r[0] = 0xffffu;  /* 00856ff7 MOV EAX,0xffff */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 00856ffc CDQ */
    {   /* 00856ffd IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x856ffdu);
        if (reob_fault) return;
    }
    {   /* 00856fff CMP SI,AX */
        uint32_t a_ = (uint16_t)c->r[6], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x857002u; recomp_jump(c, 0x85700au); return; }  /* 00857002 JB 0x85700a */
    c->eip = 0x857002u; recomp_jump(c, 0x857004u); return;
}
__attribute__((noinline)) void fn_00857004(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00857004 MOV ESI,EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 00857006 MOV dword ptr [ESP + 0x2c],ESI */
    c->eip = 0x857006u; recomp_jump(c, 0x85700au); return;
}
__attribute__((noinline)) void fn_0085700a(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)((uint16_t)c->r[6]);  /* 0085700a MOVZX EDI,SI */
    c->r[6] = c->r[7];  /* 0085700d MOV ESI,EDI */
    c->r[6] = imul2_32_f(c, c->r[6], c->r[5]);  /* 0085700f IMUL ESI,EBP */
    c->r[2] = (c->r[6] + c->r[6] * 2u);  /* 00857012 LEA EDX,dword ptr [ESI + ESI*0x2] */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 00857015 SHL EDX,0x2 */
    {   /* 00857018 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857019 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85701eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x857019u; recomp_jump(c, 0x85701eu); return;
}
__attribute__((noinline)) void fn_0085701e(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0085701e MOV EBX,EAX */
    {   /* 00857020 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 00857023 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 00857027 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0x7u));  /* 00857029 MOV byte ptr [ESP + 0x608],0x7 */
    if (c->eflags_zf) { c->eip = 0x857031u; recomp_jump(c, 0x857047u); return; }  /* 00857031 JE 0x857047 */
    c->eip = 0x857031u; recomp_jump(c, 0x857033u); return;
}
__attribute__((noinline)) void fn_00857033(X86 *RECOMP_CTX c) {
    {   /* 00857033 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857038 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857039 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085703b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085703c CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x857041u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x85703cu; recomp_jump(c, 0x857041u); return;
}
__attribute__((noinline)) void fn_00857041(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[3]));  /* 00857041 MOV dword ptr [ESP + 0x50],EBX */
    c->eip = 0x857045u; recomp_jump(c, 0x85704fu); return;  /* 00857045 JMP 0x85704f */
}
__attribute__((noinline)) void fn_00857047(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x50u), (uint32_t)(0x0u));  /* 00857047 MOV dword ptr [ESP + 0x50],0x0 */
    c->eip = 0x857047u; recomp_jump(c, 0x85704fu); return;
}
__attribute__((noinline)) void fn_0085704f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + c->r[6] * 2u);  /* 0085704f LEA EAX,dword ptr [ESI + ESI*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 00857052 SHL EAX,0x2 */
    {   /* 00857055 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x60cu), (uint8_t)(0x1u));  /* 00857056 MOV byte ptr [ESP + 0x60c],0x1 */
    {   /* 0085705e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857063u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85705eu; recomp_jump(c, 0x857063u); return;
}
__attribute__((noinline)) void fn_00857063(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 00857063 MOV EBX,EAX */
    {   /* 00857065 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 00857068 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 0085706c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0x8u));  /* 0085706e MOV byte ptr [ESP + 0x608],0x8 */
    if (c->eflags_zf) { c->eip = 0x857076u; recomp_jump(c, 0x85708cu); return; }  /* 00857076 JE 0x85708c */
    c->eip = 0x857076u; recomp_jump(c, 0x857078u); return;
}
__attribute__((noinline)) void fn_00857078(X86 *RECOMP_CTX c) {
    {   /* 00857078 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085707d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085707e PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857080 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857081 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x857086u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x857081u; recomp_jump(c, 0x857086u); return;
}
__attribute__((noinline)) void fn_00857086(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 00857086 MOV dword ptr [ESP + 0x44],EBX */
    c->eip = 0x85708au; recomp_jump(c, 0x857094u); return;  /* 0085708a JMP 0x857094 */
}
__attribute__((noinline)) void fn_0085708c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 0085708c MOV dword ptr [ESP + 0x44],0x0 */
    c->eip = 0x85708cu; recomp_jump(c, 0x857094u); return;
}
__attribute__((noinline)) void fn_00857094(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00857094 MOV ECX,ESI */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 00857096 SHL ECX,0x4 */
    {   /* 00857099 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x60cu), (uint8_t)(0x1u));  /* 0085709a MOV byte ptr [ESP + 0x60c],0x1 */
    {   /* 008570a2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8570a7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8570a2u; recomp_jump(c, 0x8570a7u); return;
}
__attribute__((noinline)) void fn_008570a7(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 008570a7 MOV EBX,EAX */
    {   /* 008570a9 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 008570ac MOV dword ptr [ESP + 0x10],EBX */
    {   /* 008570b0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0x9u));  /* 008570b2 MOV byte ptr [ESP + 0x608],0x9 */
    if (c->eflags_zf) { c->eip = 0x8570bau; recomp_jump(c, 0x8570d0u); return; }  /* 008570ba JE 0x8570d0 */
    c->eip = 0x8570bau; recomp_jump(c, 0x8570bcu); return;
}
__attribute__((noinline)) void fn_008570bc(X86 *RECOMP_CTX c) {
    {   /* 008570bc PUSH 0x4773f0 */
        uint32_t v_ = 0x4773f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008570c1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008570c2 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008570c4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008570c5 CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x8570cau);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x8570c5u; recomp_jump(c, 0x8570cau); return;
}
__attribute__((noinline)) void fn_008570ca(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 008570ca MOV dword ptr [ESP + 0x48],EBX */
    c->eip = 0x8570ceu; recomp_jump(c, 0x8570d8u); return;  /* 008570ce JMP 0x8570d8 */
}
__attribute__((noinline)) void fn_008570d0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x48u), (uint32_t)(0x0u));  /* 008570d0 MOV dword ptr [ESP + 0x48],0x0 */
    c->eip = 0x8570d0u; recomp_jump(c, 0x8570d8u); return;
}
__attribute__((noinline)) void fn_008570d8(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[6] * 8u;  /* 008570d8 LEA EDX,dword ptr [ESI*0x8] */
    {   /* 008570df PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x60cu), (uint8_t)(0x1u));  /* 008570e0 MOV byte ptr [ESP + 0x60c],0x1 */
    {   /* 008570e8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8570edu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8570e8u; recomp_jump(c, 0x8570edu); return;
}
__attribute__((noinline)) void fn_008570ed(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 008570ed MOV EBX,EAX */
    {   /* 008570ef ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 008570f2 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 008570f6 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0xau));  /* 008570f8 MOV byte ptr [ESP + 0x608],0xa */
    if (c->eflags_zf) { c->eip = 0x857100u; recomp_jump(c, 0x857116u); return; }  /* 00857100 JE 0x857116 */
    c->eip = 0x857100u; recomp_jump(c, 0x857102u); return;
}
__attribute__((noinline)) void fn_00857102(X86 *RECOMP_CTX c) {
    {   /* 00857102 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857107 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857108 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085710a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085710b CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x857110u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x85710bu; recomp_jump(c, 0x857110u); return;
}
__attribute__((noinline)) void fn_00857110(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 00857110 MOV dword ptr [ESP + 0x34],EBX */
    c->eip = 0x857114u; recomp_jump(c, 0x85711eu); return;  /* 00857114 JMP 0x85711e */
}
__attribute__((noinline)) void fn_00857116(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 00857116 MOV dword ptr [ESP + 0x34],0x0 */
    c->eip = 0x857116u; recomp_jump(c, 0x85711eu); return;
}
__attribute__((noinline)) void fn_0085711e(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6] * 4u;  /* 0085711e LEA EAX,dword ptr [ESI*0x4] */
    {   /* 00857125 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x60cu), (uint8_t)(0x1u));  /* 00857126 MOV byte ptr [ESP + 0x60c],0x1 */
    {   /* 0085712e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857133u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85712eu; recomp_jump(c, 0x857133u); return;
}
__attribute__((noinline)) void fn_00857133(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00857133 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[1] = (uint32_t)(rd16(c->r[1]));  /* 00857137 MOVZX ECX,word ptr [ECX] */
    c->r[2] = (uint32_t)((uint16_t)c->r[1]);  /* 0085713a MOVZX EDX,CX */
    c->r[6] = c->r[0];  /* 0085713d MOV ESI,EAX */
    c->r[0] = c->r[2];  /* 0085713f MOV EAX,EDX */
    {   /* 00857141 AND EAX,0x80000001 */
        uint32_t r_ = (c->r[0] & 0x80000001u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[6]));  /* 00857146 MOV dword ptr [ESP + 0x60],ESI */
    if (!c->eflags_sf) { c->eip = 0x85714au; recomp_jump(c, 0x857151u); return; }  /* 0085714a JNS 0x857151 */
    c->eip = 0x85714au; recomp_jump(c, 0x85714cu); return;
}
__attribute__((noinline)) void fn_0085714c(X86 *RECOMP_CTX c) {
    {   /* 0085714c DEC EAX */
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
    {   /* 0085714d OR EAX,0xfffffffe */
        uint32_t r_ = (c->r[0] | 0xfffffffeu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00857150 INC EAX */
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
    c->eip = 0x857150u; recomp_jump(c, 0x857151u); return;
}
__attribute__((noinline)) void fn_00857151(X86 *RECOMP_CTX c) {
    {   /* 00857151 NEG EAX */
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
    {   /* 00857153 SBB EAX,EAX */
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
    {   /* 00857155 NEG EAX */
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
    {   /* 00857157 ADD EAX,0x2 */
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
    {   /* 0085715a ADD EAX,ECX */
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
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0085715c MOVZX EAX,AX */
    c->r[1] = (c->r[7] + 0xffffffffu);  /* 0085715f LEA ECX,dword ptr [EDI + -0x1] */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[0]);  /* 00857162 IMUL ECX,EAX */
    {   /* 00857165 ADD ECX,EDX */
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
    c->r[1] = shl32_f(c, c->r[1], 0x1u);  /* 00857167 SHL ECX,0x1 */
    {   /* 00857169 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085716a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x85716fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85716au; recomp_jump(c, 0x85716fu); return;
}
__attribute__((noinline)) void fn_0085716f(X86 *RECOMP_CTX c) {
    {   /* 0085716f XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00857171 ADD ESP,0x8 */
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
    {   /* 00857174 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 00857176 MOV dword ptr [ESP + 0x3c],EAX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0085717a MOV dword ptr [ESP + 0x20],EBX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x85717eu; recomp_jump(c, 0x85732cu); return; }  /* 0085717e JLE 0x85732c */
    c->eip = 0x85717eu; recomp_jump(c, 0x857184u); return;
}
__attribute__((noinline)) void fn_00857184(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00857184 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[0] = c->r[5];  /* 00857188 MOV EAX,EBP */
    c->r[0] = shl32_f(c, c->r[0], 0x4u);  /* 0085718a SHL EAX,0x4 */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0085718d MOV dword ptr [ESP + 0x30],EAX */
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 00857191 MOV EAX,dword ptr [ESP + 0x48] */
    c->r[2] = (c->r[5] + c->r[5] * 2u);  /* 00857195 LEA EDX,dword ptr [EBP + EBP*0x2] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 00857199 MOV dword ptr [ESP + 0x40],EAX */
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 0085719d MOV EAX,dword ptr [ESP + 0x50] */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 008571a1 SHL EDX,0x2 */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[1]));  /* 008571a4 MOV dword ptr [ESP + 0x4c],ECX */
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 008571a8 MOV ECX,dword ptr [ESP + 0x44] */
    {   /* 008571ac DEC EDI */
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
    {   /* 008571ad SUB EAX,ECX */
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
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[7]));  /* 008571af MOV dword ptr [ESP + 0x74],EDI */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[6]));  /* 008571b3 MOV dword ptr [ESP + 0x28],ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 008571b7 MOV dword ptr [ESP + 0x14],ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 008571bb MOV dword ptr [ESP + 0x10],EAX */
    ;  /* 008571bf NOP */
    c->eip = 0x8571bfu; recomp_jump(c, 0x8571c0u); return;
}
__attribute__((noinline)) void fn_008571c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 008571c0 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 008571c4 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[6] = rd32((c->r[4] + 0x6cu));  /* 008571c8 MOV ESI,dword ptr [ESP + 0x6c] */
    {   /* 008571cc ADD EDI,EAX */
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
    c->r[1] = c->r[2];  /* 008571ce MOV ECX,EDX */
    c->r[0] = c->r[1];  /* 008571d0 MOV EAX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 008571d2 SHR ECX,0x2 */
    rep_movsd(c);  /* 008571d5 MOVSD.REP */
    c->r[1] = c->r[0];  /* 008571d7 MOV ECX,EAX */
    {   /* 008571d9 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 008571dc MOVSB.REP */
    c->r[6] = rd32((c->r[4] + 0x78u));  /* 008571de MOV ESI,dword ptr [ESP + 0x78] */
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 008571e2 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[1] = c->r[2];  /* 008571e6 MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 008571e8 SHR ECX,0x2 */
    rep_movsd(c);  /* 008571eb MOVSD.REP */
    c->r[1] = c->r[0];  /* 008571ed MOV ECX,EAX */
    {   /* 008571ef AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 008571f2 MOVSB.REP */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008571f4 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[6] = rd32((c->r[4] + 0x70u));  /* 008571f8 MOV ESI,dword ptr [ESP + 0x70] */
    c->r[7] = rd32((c->r[4] + 0x40u));  /* 008571fc MOV EDI,dword ptr [ESP + 0x40] */
    c->r[0] = c->r[1];  /* 00857200 MOV EAX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 00857202 SHR ECX,0x2 */
    rep_movsd(c);  /* 00857205 MOVSD.REP */
    c->r[1] = c->r[0];  /* 00857207 MOV ECX,EAX */
    {   /* 00857209 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0085720c MOVSB.REP */
    c->r[6] = rd32((c->r[4] + 0x64u));  /* 0085720e MOV ESI,dword ptr [ESP + 0x64] */
    c->r[7] = rd32((c->r[4] + 0x4cu));  /* 00857212 MOV EDI,dword ptr [ESP + 0x4c] */
    c->r[1] = c->r[5] * 8u;  /* 00857216 LEA ECX,dword ptr [EBP*0x8] */
    c->r[0] = c->r[1];  /* 0085721d MOV EAX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0085721f SHR ECX,0x2 */
    rep_movsd(c);  /* 00857222 MOVSD.REP */
    c->r[1] = c->r[0];  /* 00857224 MOV ECX,EAX */
    {   /* 00857226 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00857229 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 0085722b MOVSB.REP */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x85722du; recomp_jump(c, 0x857243u); return; }  /* 0085722d JLE 0x857243 */
    c->eip = 0x85722du; recomp_jump(c, 0x85722fu); return;
}
__attribute__((noinline)) void fn_0085722f(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0085722f FILD dword ptr [ESP + 0x20] */
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 00857233 MOV EDI,dword ptr [ESP + 0x28] */
    c->r[1] = c->r[5];  /* 00857237 MOV ECX,EBP */
    {   /* 00857239 FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x60u));  /* 0085723d MOV EAX,dword ptr [ESP + 0x60] */
    rep_stosd(c);  /* 00857241 STOSD.REP */
    c->eip = 0x857241u; recomp_jump(c, 0x857243u); return;
}
__attribute__((noinline)) void fn_00857243(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00857243 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 00857247 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 0085724b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085724d CMP word ptr [ECX],AX */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 00857250 MOV ECX,dword ptr [ESP + 0x3c] */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x857254u; recomp_jump(c, 0x857280u); return; }  /* 00857254 JBE 0x857280 */
    c->eip = 0x857254u; recomp_jump(c, 0x857256u); return;
}
__attribute__((noinline)) void fn_00857256(X86 *RECOMP_CTX c) {
    c->r[6] = imul2_32_f(c, c->r[6], rd32((c->r[4] + 0x18u)));  /* 00857256 IMUL ESI,dword ptr [ESP + 0x18] */
    c->eip = 0x85725bu; recomp_jump(c, 0x857260u); return;  /* 0085725b JMP 0x857260 */
}
__attribute__((noinline)) void fn_00857260(X86 *RECOMP_CTX c) {
L_00857260: ;
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 00857260 MOV EDI,dword ptr [ESP + 0x38] */
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16((c->r[7] + c->r[0] * 2u))) & 0xffffu);  /* 00857264 MOV DI,word ptr [EDI + EAX*0x2] */
    {   /* 00857268 ADD DI,SI */
        uint32_t a_ = (uint16_t)c->r[7], b_ = (uint16_t)c->r[6];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[7] = (c->r[7] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[1] + c->r[3] * 2u), (uint16_t)((uint16_t)c->r[7]));  /* 0085726b MOV word ptr [ECX + EBX*0x2],DI */
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0085726f MOV EDI,dword ptr [ESP + 0x1c] */
    c->r[7] = (uint32_t)(rd16(c->r[7]));  /* 00857273 MOVZX EDI,word ptr [EDI] */
    {   /* 00857276 INC EBX */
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
    {   /* 00857277 INC EAX */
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
    {   /* 00857278 CMP EAX,EDI */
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
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x00857260u); }  /* 0085727a JL 0x857260 */
    c->eip = 0x85727au; recomp_jump(c, 0x85727cu); return;
}
__attribute__((noinline)) void fn_0085727c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 0085727c MOV ESI,dword ptr [ESP + 0x20] */
    c->eip = 0x85727cu; recomp_jump(c, 0x857280u); return;
}
__attribute__((noinline)) void fn_00857280(X86 *RECOMP_CTX c) {
    {   /* 00857280 CMP ESI,dword ptr [ESP + 0x74] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[4] + 0x74u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x857284u; recomp_jump(c, 0x8572e0u); return; }  /* 00857284 JGE 0x8572e0 */
    c->eip = 0x857284u; recomp_jump(c, 0x857286u); return;
}
__attribute__((noinline)) void fn_00857286(X86 *RECOMP_CTX c) {
    c->r[6] = imul2_32_f(c, c->r[6], rd32((c->r[4] + 0x18u)));  /* 00857286 IMUL ESI,dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0085728b MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[0] = (uint32_t)(rd16(c->r[0]));  /* 0085728f MOVZX EAX,word ptr [EAX] */
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 00857292 MOV EDI,dword ptr [ESP + 0x38] */
    {   /* 00857296 ADD SI,word ptr [EDI + EAX*0x2 + -0x2] */
        uint32_t a_ = (uint16_t)c->r[6], b_ = rd16((c->r[7] + c->r[0] * 2u + 0xfffffffeu));
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[6] = (c->r[6] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085729b INC EBX */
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
    wr16((c->r[1] + c->r[3] * 2u + 0xfffffffeu), (uint16_t)((uint16_t)c->r[6]));  /* 0085729c MOV word ptr [ECX + EBX*0x2 + -0x2],SI */
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 008572a1 MOV ESI,dword ptr [ESP + 0x20] */
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16(c->r[7])) & 0xffffu);  /* 008572a5 MOV DI,word ptr [EDI] */
    c->r[0] = (c->r[6] + 0x1u);  /* 008572a8 LEA EAX,dword ptr [ESI + 0x1] */
    c->r[0] = imul2_32_f(c, c->r[0], rd32((c->r[4] + 0x18u)));  /* 008572ab IMUL EAX,dword ptr [ESP + 0x18] */
    {   /* 008572b0 ADD DI,AX */
        uint32_t a_ = (uint16_t)c->r[7], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[7] = (c->r[7] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[1] + c->r[3] * 2u), (uint16_t)((uint16_t)c->r[7]));  /* 008572b3 MOV word ptr [ECX + EBX*0x2],DI */
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 008572b7 MOV EDI,dword ptr [ESP + 0x1c] */
    c->r[7] = (uint32_t)(rd16(c->r[7]));  /* 008572bb MOVZX EDI,word ptr [EDI] */
    {   /* 008572be INC EBX */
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
    {   /* 008572bf AND EDI,0x80000001 */
        uint32_t r_ = (c->r[7] & 0x80000001u) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x8572c5u; recomp_jump(c, 0x8572ccu); return; }  /* 008572c5 JNS 0x8572cc */
    c->eip = 0x8572c5u; recomp_jump(c, 0x8572c7u); return;
}
__attribute__((noinline)) void fn_008572c7(X86 *RECOMP_CTX c) {
    {   /* 008572c7 DEC EDI */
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
    {   /* 008572c8 OR EDI,0xfffffffe */
        uint32_t r_ = (c->r[7] | 0xfffffffeu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 008572cb INC EDI */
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
    c->eip = 0x8572cbu; recomp_jump(c, 0x8572ccu); return;
}
__attribute__((noinline)) void fn_008572cc(X86 *RECOMP_CTX c) {
    {   /* 008572cc CMP EDI,0x1 */
        uint32_t a_ = c->r[7], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8572cfu; recomp_jump(c, 0x8572e0u); return; }  /* 008572cf JNE 0x8572e0 */
    c->eip = 0x8572cfu; recomp_jump(c, 0x8572d1u); return;
}
__attribute__((noinline)) void fn_008572d1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 008572d1 MOV EDI,dword ptr [ESP + 0x38] */
    c->r[7] = (c->r[7] & 0xffff0000u) | ((rd16(c->r[7])) & 0xffffu);  /* 008572d5 MOV DI,word ptr [EDI] */
    {   /* 008572d8 ADD DI,AX */
        uint32_t a_ = (uint16_t)c->r[7], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[7] = (c->r[7] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[1] + c->r[3] * 2u), (uint16_t)((uint16_t)c->r[7]));  /* 008572db MOV word ptr [ECX + EBX*0x2],DI */
    {   /* 008572df INC EBX */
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
    c->eip = 0x8572dfu; recomp_jump(c, 0x8572e0u); return;
}
__attribute__((noinline)) void fn_008572e0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 008572e0 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 008572e4 MOV EAX,dword ptr [ESP + 0x40] */
    c->r[7] = rd32((c->r[4] + 0x4cu));  /* 008572e8 MOV EDI,dword ptr [ESP + 0x4c] */
    {   /* 008572ec ADD ECX,EDX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 008572ee MOV dword ptr [ESP + 0x14],ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 008572f2 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 008572f6 ADD EAX,ECX */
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
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 008572f8 MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[0]));  /* 008572fc MOV dword ptr [ESP + 0x40],EAX */
    c->r[0] = c->r[5] * 8u;  /* 00857300 LEA EAX,dword ptr [EBP*0x8] */
    {   /* 00857307 ADD EDI,EAX */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[7]));  /* 00857309 MOV dword ptr [ESP + 0x4c],EDI */
    c->r[7] = (uint32_t)(rd16((c->r[4] + 0x2cu)));  /* 0085730d MOVZX EDI,word ptr [ESP + 0x2c] */
    {   /* 00857312 INC ESI */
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
    c->r[0] = c->r[5] * 4u;  /* 00857313 LEA EAX,dword ptr [EBP*0x4] */
    {   /* 0085731a ADD ECX,EAX */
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
    {   /* 0085731c CMP ESI,EDI */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 0085731e MOV dword ptr [ESP + 0x20],ESI */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 00857322 MOV dword ptr [ESP + 0x28],ECX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x857326u; recomp_jump(c, 0x8571c0u); return; }  /* 00857326 JL 0x8571c0 */
    c->eip = 0x857326u; recomp_jump(c, 0x85732cu); return;
}
__attribute__((noinline)) void fn_0085732c(X86 *RECOMP_CTX c) {
    {   /* 0085732c PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085732e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857333u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85732eu; recomp_jump(c, 0x857333u); return;
}
__attribute__((noinline)) void fn_00857333(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00857333 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[6] = c->r[0];  /* 00857337 MOV ESI,EAX */
    wr16(c->r[6], (uint16_t)((uint16_t)c->r[3]));  /* 00857339 MOV word ptr [ESI],BX */
    c->r[0] = (uint32_t)(rd16(c->r[2]));  /* 0085733c MOVZX EAX,word ptr [EDX] */
    c->r[1] = c->r[0];  /* 0085733f MOV ECX,EAX */
    {   /* 00857341 ADD ESP,0x4 */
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
    {   /* 00857344 AND ECX,0x80000001 */
        uint32_t r_ = (c->r[1] & 0x80000001u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_sf) { c->eip = 0x85734au; recomp_jump(c, 0x857351u); return; }  /* 0085734a JNS 0x857351 */
    c->eip = 0x85734au; recomp_jump(c, 0x85734cu); return;
}
__attribute__((noinline)) void fn_0085734c(X86 *RECOMP_CTX c) {
    {   /* 0085734c DEC ECX */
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
    {   /* 0085734d OR ECX,0xfffffffe */
        uint32_t r_ = (c->r[1] | 0xfffffffeu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00857350 INC ECX */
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
    c->eip = 0x857350u; recomp_jump(c, 0x857351u); return;
}
__attribute__((noinline)) void fn_00857351(X86 *RECOMP_CTX c) {
    {   /* 00857351 CMP ECX,0x1 */
        uint32_t a_ = c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857354u; recomp_jump(c, 0x85735bu); return; }  /* 00857354 JNE 0x85735b */
    c->eip = 0x857354u; recomp_jump(c, 0x857356u); return;
}
__attribute__((noinline)) void fn_00857356(X86 *RECOMP_CTX c) {
    {   /* 00857356 ADD EAX,0x3 */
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
    c->eip = 0x857359u; recomp_jump(c, 0x85735eu); return;  /* 00857359 JMP 0x85735e */
}
__attribute__((noinline)) void fn_0085735b(X86 *RECOMP_CTX c) {
    {   /* 0085735b ADD EAX,0x2 */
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
    c->eip = 0x85735bu; recomp_jump(c, 0x85735eu); return;
}
__attribute__((noinline)) void fn_0085735e(X86 *RECOMP_CTX c) {
    {   /* 0085735e PUSH 0x54 */
        uint32_t v_ = 0x54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 00857360 MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 00857364 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857369u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x857364u; recomp_jump(c, 0x857369u); return;
}
__attribute__((noinline)) void fn_00857369(X86 *RECOMP_CTX c) {
    {   /* 00857369 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0085736c MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00857370 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0xbu));  /* 00857372 MOV byte ptr [ESP + 0x608],0xb */
    if (c->eflags_zf) { c->eip = 0x85737au; recomp_jump(c, 0x8573b6u); return; }  /* 0085737a JE 0x8573b6 */
    c->eip = 0x85737au; recomp_jump(c, 0x85737cu); return;
}
__attribute__((noinline)) void fn_0085737c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0085737c MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[2] = imul2_32_f(c, c->r[2], rd32((c->r[4] + 0x18u)));  /* 00857380 IMUL EDX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 00857385 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 00857389 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085738b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085738c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0085738d MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 00857391 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857392 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857394 ADD EBX,-0x2 */
        uint32_t a_ = c->r[3], b_ = 0xfffffffeu;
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
    {   /* 00857397 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857398 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085739a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085739c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 0085739d MOV ECX,dword ptr [ESP + 0x6c] */
    {   /* 008573a1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x6cu));  /* 008573a2 MOV ECX,dword ptr [ESP + 0x6c] */
    {   /* 008573a6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x7cu));  /* 008573a7 MOV ECX,dword ptr [ESP + 0x7c] */
    {   /* 008573ab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008573ac PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 008573ad MOV ECX,EAX */
    {   /* 008573af CALL 0x7e2190 */
        c->r[4] -= 4; wr32(c->r[4], 0x8573b4u);
        recomp_call(c, 0x7e2190u);
    }
    c->eip = 0x8573afu; recomp_jump(c, 0x8573b4u); return;
}
__attribute__((noinline)) void fn_008573b4(X86 *RECOMP_CTX c) {
    c->eip = 0x8573b4u; recomp_jump(c, 0x8573b8u); return;  /* 008573b4 JMP 0x8573b8 */
}
__attribute__((noinline)) void fn_008573b6(X86 *RECOMP_CTX c) {
    {   /* 008573b6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8573b6u; recomp_jump(c, 0x8573b8u); return;
}
__attribute__((noinline)) void fn_008573b8(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 008573b8 MOV dword ptr [ESP + 0x14],EAX */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 008573bc MOV dword ptr [ESP + 0x18],0x0 */
    c->r[6] = rd32((c->r[4] + 0x68u));  /* 008573c4 MOV ESI,dword ptr [ESP + 0x68] */
    {   /* 008573c8 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008573ca MOV ECX,ESI */
    wr8((c->r[4] + 0x60cu), (uint8_t)(0xcu));  /* 008573cc MOV byte ptr [ESP + 0x60c],0xc */
    {   /* 008573d4 CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x8573d9u);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x8573d4u; recomp_jump(c, 0x8573d9u); return;
}
__attribute__((noinline)) void fn_008573d9(X86 *RECOMP_CTX c) {
    {   /* 008573d9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8573dbu; recomp_jump(c, 0x8573feu); return; }  /* 008573db JE 0x8573fe */
    c->eip = 0x8573dbu; recomp_jump(c, 0x8573ddu); return;
}
__attribute__((noinline)) void fn_008573dd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x108u));  /* 008573dd MOV EDX,dword ptr [EAX + 0x108] */
    c->r[0] = rd32(c->r[2]);  /* 008573e3 MOV EAX,dword ptr [EDX] */
    {   /* 008573e5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8573e7u; recomp_jump(c, 0x8573feu); return; }  /* 008573e7 JE 0x8573fe */
    c->eip = 0x8573e7u; recomp_jump(c, 0x8573e9u); return;
}
__attribute__((noinline)) void fn_008573e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 008573e9 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 008573ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8573eeu; recomp_jump(c, 0x8573feu); return; }  /* 008573ee JE 0x8573fe */
    c->eip = 0x8573eeu; recomp_jump(c, 0x8573f0u); return;
}
__attribute__((noinline)) void fn_008573f0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 008573f0 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 008573f4 ADD EAX,0x4 */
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
    {   /* 008573f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008573f8 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8573feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8573f8u; recomp_jump(c, 0x8573feu); return;
}
__attribute__((noinline)) void fn_008573fe(X86 *RECOMP_CTX c) {
    {   /* 008573fe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 00857400 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 00857404 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00857405 MOV ECX,ESI */
    {   /* 00857407 CALL 0x6fe270 */
        c->r[4] -= 4; wr32(c->r[4], 0x85740cu);
        recomp_call(c, 0x6fe270u);
    }
    c->eip = 0x857407u; recomp_jump(c, 0x85740cu); return;
}
__attribute__((noinline)) void fn_0085740c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0085740c MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 00857410 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857412u; recomp_jump(c, 0x85742eu); return; }  /* 00857412 JE 0x85742e */
    c->eip = 0x857412u; recomp_jump(c, 0x857414u); return;
}
__attribute__((noinline)) void fn_00857414(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 00857414 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 00857417 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857418 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85741eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857418u; recomp_jump(c, 0x85741eu); return;
}
__attribute__((noinline)) void fn_0085741e(X86 *RECOMP_CTX c) {
    {   /* 0085741e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857420u; recomp_jump(c, 0x85742eu); return; }  /* 00857420 JNE 0x85742e */
    c->eip = 0x857420u; recomp_jump(c, 0x857422u); return;
}
__attribute__((noinline)) void fn_00857422(X86 *RECOMP_CTX c) {
    {   /* 00857422 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857424u; recomp_jump(c, 0x85742eu); return; }  /* 00857424 JE 0x85742e */
    c->eip = 0x857424u; recomp_jump(c, 0x857426u); return;
}
__attribute__((noinline)) void fn_00857426(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00857426 MOV EDX,dword ptr [ESI] */
    {   /* 00857428 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0085742a MOV ECX,ESI */
    {   /* 0085742c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x85742eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85742cu; recomp_jump(c, 0x85742eu); return;
}
__attribute__((noinline)) void fn_0085742e(X86 *RECOMP_CTX c) {
    {   /* 0085742e PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857433 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857438u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x857433u; recomp_jump(c, 0x857438u); return;
}
__attribute__((noinline)) void fn_00857438(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00857438 MOV ESI,EAX */
    {   /* 0085743a ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0085743d MOV dword ptr [ESP + 0x10],ESI */
    {   /* 00857441 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0xdu));  /* 00857443 MOV byte ptr [ESP + 0x608],0xd */
    c->r[3] = 0xecu;  /* 0085744b MOV EBX,0xec */
    if (c->eflags_zf) { c->eip = 0x857450u; recomp_jump(c, 0x85746fu); return; }  /* 00857450 JE 0x85746f */
    c->eip = 0x857450u; recomp_jump(c, 0x857452u); return;
}
__attribute__((noinline)) void fn_00857452(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00857452 MOV ECX,ESI */
    {   /* 00857454 CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857459u);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x857454u; recomp_jump(c, 0x857459u); return;
}
__attribute__((noinline)) void fn_00857459(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x9f9294u));  /* 00857459 MOV dword ptr [ESI],0x9f9294 */
    wr16((c->r[6] + 0x100u), (uint16_t)((uint16_t)c->r[3]));  /* 0085745f MOV word ptr [ESI + 0x100],BX */
    wr8((c->r[6] + 0x102u), (uint8_t)(0x0u));  /* 00857466 MOV byte ptr [ESI + 0x102],0x0 */
    c->eip = 0x85746du; recomp_jump(c, 0x857471u); return;  /* 0085746d JMP 0x857471 */
}
__attribute__((noinline)) void fn_0085746f(X86 *RECOMP_CTX c) {
    {   /* 0085746f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x85746fu; recomp_jump(c, 0x857471u); return;
}
__attribute__((noinline)) void fn_00857471(X86 *RECOMP_CTX c) {
    {   /* 00857471 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x100u))) & 0xffffu);  /* 00857473 MOV AX,word ptr [ESI + 0x100] */
    {   /* 0085747a PUSH 0x180 */
        uint32_t v_ = 0x180u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[6]));  /* 0085747f MOV dword ptr [ESP + 0x58],ESI */
    wr8((c->r[4] + 0x60cu), (uint8_t)(0xcu));  /* 00857483 MOV byte ptr [ESP + 0x60c],0xc */
    wr8((c->r[6] + 0x102u), (uint8_t)(0x0u));  /* 0085748b MOV byte ptr [ESI + 0x102],0x0 */
    {   /* 00857492 AND EAX,0xf3ff */
        uint32_t r_ = (c->r[0] & 0xf3ffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00857497 OR EAX,0x1201 */
        uint32_t r_ = (c->r[0] | 0x1201u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[6] + 0x100u), (uint16_t)((uint16_t)c->r[0]));  /* 0085749c MOV word ptr [ESI + 0x100],AX */
    {   /* 008574a3 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8574a8u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8574a3u; recomp_jump(c, 0x8574a8u); return;
}
__attribute__((noinline)) void fn_008574a8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 008574a8 MOV ESI,EAX */
    {   /* 008574aa ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 008574ad MOV dword ptr [ESP + 0x10],ESI */
    {   /* 008574b1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0xeu));  /* 008574b3 MOV byte ptr [ESP + 0x608],0xe */
    if (c->eflags_zf) { c->eip = 0x8574bbu; recomp_jump(c, 0x8574dau); return; }  /* 008574bb JE 0x8574da */
    c->eip = 0x8574bbu; recomp_jump(c, 0x8574bdu); return;
}
__attribute__((noinline)) void fn_008574bd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 008574bd MOV ECX,ESI */
    {   /* 008574bf CALL 0x6f1dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8574c4u);
        recomp_call(c, 0x6f1dd0u);
    }
    c->eip = 0x8574bfu; recomp_jump(c, 0x8574c4u); return;
}
__attribute__((noinline)) void fn_008574c4(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x9f9294u));  /* 008574c4 MOV dword ptr [ESI],0x9f9294 */
    wr16((c->r[6] + 0x100u), (uint16_t)((uint16_t)c->r[3]));  /* 008574ca MOV word ptr [ESI + 0x100],BX */
    wr8((c->r[6] + 0x102u), (uint8_t)(0x0u));  /* 008574d1 MOV byte ptr [ESI + 0x102],0x0 */
    c->eip = 0x8574d8u; recomp_jump(c, 0x8574dcu); return;  /* 008574d8 JMP 0x8574dc */
}
__attribute__((noinline)) void fn_008574da(X86 *RECOMP_CTX c) {
    {   /* 008574da XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x8574dau; recomp_jump(c, 0x8574dcu); return;
}
__attribute__((noinline)) void fn_008574dc(X86 *RECOMP_CTX c) {
    {   /* 008574dc XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + 0x100u))) & 0xffffu);  /* 008574de MOV CX,word ptr [ESI + 0x100] */
    wr8((c->r[6] + 0x102u), (uint8_t)(0x0u));  /* 008574e5 MOV byte ptr [ESI + 0x102],0x0 */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 008574ec MOV dword ptr [ESP + 0x30],ESI */
    {   /* 008574f0 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x60cu), (uint8_t)(0xcu));  /* 008574f2 MOV byte ptr [ESP + 0x60c],0xc */
    {   /* 008574fa AND ECX,0xf3fe */
        uint32_t r_ = (c->r[1] & 0xf3feu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00857500 OR ECX,0x1200 */
        uint32_t r_ = (c->r[1] | 0x1200u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[6] + 0x100u), (uint16_t)((uint16_t)c->r[1]));  /* 00857506 MOV word ptr [ESI + 0x100],CX */
    c->r[6] = rd32((c->r[4] + 0x6cu));  /* 0085750d MOV ESI,dword ptr [ESP + 0x6c] */
    c->r[1] = c->r[6];  /* 00857511 MOV ECX,ESI */
    {   /* 00857513 CALL 0x6fd340 */
        c->r[4] -= 4; wr32(c->r[4], 0x857518u);
        recomp_call(c, 0x6fd340u);
    }
    c->eip = 0x857513u; recomp_jump(c, 0x857518u); return;
}
__attribute__((noinline)) void fn_00857518(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00857518 MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32((c->r[6] + 0x208u));  /* 0085751c MOV EAX,dword ptr [ESI + 0x208] */
    {   /* 00857522 ADD EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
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
    c->r[2] = rd32(c->r[0]);  /* 00857525 MOV EDX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00857527 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x94u), (uint32_t)(c->r[2]));  /* 0085752a MOV dword ptr [ESP + 0x94],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 00857531 MOV EDX,dword ptr [EAX + 0x8] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 00857534 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 00857537 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x9cu), (uint32_t)(c->r[1]));  /* 00857539 MOV dword ptr [ESP + 0x9c],ECX */
    wr32((c->r[4] + 0xa0u), (uint32_t)(c->r[2]));  /* 00857540 MOV dword ptr [ESP + 0xa0],EDX */
    wr32((c->r[4] + 0xa4u), (uint32_t)(c->r[0]));  /* 00857547 MOV dword ptr [ESP + 0xa4],EAX */
    {   /* 0085754e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857553u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85754eu; recomp_jump(c, 0x857553u); return;
}
__attribute__((noinline)) void fn_00857553(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00857553 MOV ESI,EAX */
    {   /* 00857555 ADD ESP,0x4 */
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
    {   /* 00857558 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0085755a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85755cu; recomp_jump(c, 0x857589u); return; }  /* 0085755c JE 0x857589 */
    c->eip = 0x85755cu; recomp_jump(c, 0x85755eu); return;
}
__attribute__((noinline)) void fn_0085755e(X86 *RECOMP_CTX c) {
    {   /* 0085755e PUSH 0xb493c8 */
        uint32_t v_ = 0xb493c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x9fba10u));  /* 00857563 MOV dword ptr [ESI],0x9fba10 */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 00857569 MOV dword ptr [ESI + 0x4],EBX */
    {   /* 0085756c CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x857572u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85756cu; recomp_jump(c, 0x857572u); return;
}
__attribute__((noinline)) void fn_00857572(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa58458u));  /* 00857572 MOV dword ptr [ESI],0xa58458 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 00857578 MOV dword ptr [ESI + 0x8],EBX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[3]));  /* 0085757b MOV dword ptr [ESI + 0x18],EBX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[3]));  /* 0085757e MOV dword ptr [ESI + 0x1c],EBX */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[3]));  /* 00857581 MOV dword ptr [ESI + 0x20],EBX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[3]));  /* 00857584 MOV dword ptr [ESI + 0x24],EBX */
    c->r[3] = c->r[6];  /* 00857587 MOV EBX,ESI */
    c->eip = 0x857587u; recomp_jump(c, 0x857589u); return;
}
__attribute__((noinline)) void fn_00857589(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x58u));  /* 00857589 MOV ESI,dword ptr [ESP + 0x58] */
    {   /* 0085758d CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x85758fu; recomp_jump(c, 0x8575bfu); return; }  /* 0085758f JE 0x8575bf */
    c->eip = 0x85758fu; recomp_jump(c, 0x857591u); return;
}
__attribute__((noinline)) void fn_00857591(X86 *RECOMP_CTX c) {
    {   /* 00857591 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857593u; recomp_jump(c, 0x8575abu); return; }  /* 00857593 JE 0x8575ab */
    c->eip = 0x857593u; recomp_jump(c, 0x857595u); return;
}
__attribute__((noinline)) void fn_00857595(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 00857595 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 00857598 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857599 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85759fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857599u; recomp_jump(c, 0x85759fu); return;
}
__attribute__((noinline)) void fn_0085759f(X86 *RECOMP_CTX c) {
    {   /* 0085759f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8575a1u; recomp_jump(c, 0x8575abu); return; }  /* 008575a1 JNE 0x8575ab */
    c->eip = 0x8575a1u; recomp_jump(c, 0x8575a3u); return;
}
__attribute__((noinline)) void fn_008575a3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 008575a3 MOV EDX,dword ptr [ESI] */
    {   /* 008575a5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008575a7 MOV ECX,ESI */
    {   /* 008575a9 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8575abu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8575a9u; recomp_jump(c, 0x8575abu); return;
}
__attribute__((noinline)) void fn_008575ab(X86 *RECOMP_CTX c) {
    {   /* 008575ab TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[3];  /* 008575ad MOV ESI,EBX */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[6]));  /* 008575af MOV dword ptr [ESP + 0x58],ESI */
    if (c->eflags_zf) { c->eip = 0x8575b3u; recomp_jump(c, 0x8575bfu); return; }  /* 008575b3 JE 0x8575bf */
    c->eip = 0x8575b3u; recomp_jump(c, 0x8575b5u); return;
}
__attribute__((noinline)) void fn_008575b5(X86 *RECOMP_CTX c) {
    {   /* 008575b5 ADD EBX,0x4 */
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
    {   /* 008575b8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008575b9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8575bfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8575b9u; recomp_jump(c, 0x8575bfu); return;
}
__attribute__((noinline)) void fn_008575bf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x27u))) & 0xffu);  /* 008575bf MOV AL,byte ptr [ESP + 0x27] */
    wr8((c->r[6] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 008575c3 MOV byte ptr [ESI + 0xc],AL */
    c->r[3] = rd32((c->r[6] + 0x8u));  /* 008575c6 MOV EBX,dword ptr [ESI + 0x8] */
    {   /* 008575c9 CMP EBX,dword ptr [ESP + 0x14] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[4] + 0x14u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8575cdu; recomp_jump(c, 0x857602u); return; }  /* 008575cd JE 0x857602 */
    c->eip = 0x8575cdu; recomp_jump(c, 0x8575cfu); return;
}
__attribute__((noinline)) void fn_008575cf(X86 *RECOMP_CTX c) {
    {   /* 008575cf TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8575d1u; recomp_jump(c, 0x8575edu); return; }  /* 008575d1 JE 0x8575ed */
    c->eip = 0x8575d1u; recomp_jump(c, 0x8575d3u); return;
}
__attribute__((noinline)) void fn_008575d3(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 008575d3 LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 008575d6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008575d7 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8575ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8575d7u; recomp_jump(c, 0x8575ddu); return;
}
__attribute__((noinline)) void fn_008575dd(X86 *RECOMP_CTX c) {
    {   /* 008575dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8575dfu; recomp_jump(c, 0x8575edu); return; }  /* 008575df JNE 0x8575ed */
    c->eip = 0x8575dfu; recomp_jump(c, 0x8575e1u); return;
}
__attribute__((noinline)) void fn_008575e1(X86 *RECOMP_CTX c) {
    {   /* 008575e1 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8575e3u; recomp_jump(c, 0x8575edu); return; }  /* 008575e3 JE 0x8575ed */
    c->eip = 0x8575e3u; recomp_jump(c, 0x8575e5u); return;
}
__attribute__((noinline)) void fn_008575e5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 008575e5 MOV EDX,dword ptr [EBX] */
    {   /* 008575e7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008575e9 MOV ECX,EBX */
    {   /* 008575eb CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8575edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8575ebu; recomp_jump(c, 0x8575edu); return;
}
__attribute__((noinline)) void fn_008575ed(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 008575ed MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 008575f1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 008575f3 MOV dword ptr [ESI + 0x8],EAX */
    if (c->eflags_zf) { c->eip = 0x8575f6u; recomp_jump(c, 0x857602u); return; }  /* 008575f6 JE 0x857602 */
    c->eip = 0x8575f6u; recomp_jump(c, 0x8575f8u); return;
}
__attribute__((noinline)) void fn_008575f8(X86 *RECOMP_CTX c) {
    {   /* 008575f8 ADD EAX,0x4 */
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
    {   /* 008575fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008575fc CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x857602u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8575fcu; recomp_jump(c, 0x857602u); return;
}
__attribute__((noinline)) void fn_00857602(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x5cu));  /* 00857602 MOV ECX,dword ptr [ESP + 0x5c] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00857606 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[1]));  /* 0085760a MOV dword ptr [ESI + 0x10],ECX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[5]));  /* 0085760d MOV dword ptr [ESI + 0x14],EBP */
    c->r[5] = rd32((c->r[6] + 0x18u));  /* 00857610 MOV EBP,dword ptr [ESI + 0x18] */
    {   /* 00857613 CMP EBP,EAX */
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
    if (c->eflags_zf) { c->eip = 0x857615u; recomp_jump(c, 0x85764bu); return; }  /* 00857615 JE 0x85764b */
    c->eip = 0x857615u; recomp_jump(c, 0x857617u); return;
}
__attribute__((noinline)) void fn_00857617(X86 *RECOMP_CTX c) {
    {   /* 00857617 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857619u; recomp_jump(c, 0x857636u); return; }  /* 00857619 JE 0x857636 */
    c->eip = 0x857619u; recomp_jump(c, 0x85761bu); return;
}
__attribute__((noinline)) void fn_0085761b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x4u);  /* 0085761b LEA EDX,dword ptr [EBP + 0x4] */
    {   /* 0085761e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085761f CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x857625u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85761fu; recomp_jump(c, 0x857625u); return;
}
__attribute__((noinline)) void fn_00857625(X86 *RECOMP_CTX c) {
    {   /* 00857625 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857627u; recomp_jump(c, 0x857636u); return; }  /* 00857627 JNE 0x857636 */
    c->eip = 0x857627u; recomp_jump(c, 0x857629u); return;
}
__attribute__((noinline)) void fn_00857629(X86 *RECOMP_CTX c) {
    {   /* 00857629 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85762bu; recomp_jump(c, 0x857636u); return; }  /* 0085762b JE 0x857636 */
    c->eip = 0x85762bu; recomp_jump(c, 0x85762du); return;
}
__attribute__((noinline)) void fn_0085762d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0085762d MOV EAX,dword ptr [EBP] */
    {   /* 00857630 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00857632 MOV ECX,EBP */
    {   /* 00857634 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x857636u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857634u; recomp_jump(c, 0x857636u); return;
}
__attribute__((noinline)) void fn_00857636(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00857636 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0085763a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 0085763c MOV dword ptr [ESI + 0x18],EAX */
    if (c->eflags_zf) { c->eip = 0x85763fu; recomp_jump(c, 0x85764bu); return; }  /* 0085763f JE 0x85764b */
    c->eip = 0x85763fu; recomp_jump(c, 0x857641u); return;
}
__attribute__((noinline)) void fn_00857641(X86 *RECOMP_CTX c) {
    {   /* 00857641 ADD EAX,0x4 */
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
    {   /* 00857644 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857645 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x85764bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857645u; recomp_jump(c, 0x85764bu); return;
}
__attribute__((noinline)) void fn_0085764b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x20u));  /* 0085764b MOV EBX,dword ptr [ESI + 0x20] */
    c->r[5] = rd32((c->r[4] + 0x30u));  /* 0085764e MOV EBP,dword ptr [ESP + 0x30] */
    {   /* 00857652 CMP EBX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x857654u; recomp_jump(c, 0x857681u); return; }  /* 00857654 JE 0x857681 */
    c->eip = 0x857654u; recomp_jump(c, 0x857656u); return;
}
__attribute__((noinline)) void fn_00857656(X86 *RECOMP_CTX c) {
    {   /* 00857656 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857658u; recomp_jump(c, 0x857674u); return; }  /* 00857658 JE 0x857674 */
    c->eip = 0x857658u; recomp_jump(c, 0x85765au); return;
}
__attribute__((noinline)) void fn_0085765a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 0085765a LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 0085765d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085765e CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x857664u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85765eu; recomp_jump(c, 0x857664u); return;
}
__attribute__((noinline)) void fn_00857664(X86 *RECOMP_CTX c) {
    {   /* 00857664 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857666u; recomp_jump(c, 0x857674u); return; }  /* 00857666 JNE 0x857674 */
    c->eip = 0x857666u; recomp_jump(c, 0x857668u); return;
}
__attribute__((noinline)) void fn_00857668(X86 *RECOMP_CTX c) {
    {   /* 00857668 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85766au; recomp_jump(c, 0x857674u); return; }  /* 0085766a JE 0x857674 */
    c->eip = 0x85766au; recomp_jump(c, 0x85766cu); return;
}
__attribute__((noinline)) void fn_0085766c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0085766c MOV EDX,dword ptr [EBX] */
    {   /* 0085766e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00857670 MOV ECX,EBX */
    {   /* 00857672 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x857674u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857672u; recomp_jump(c, 0x857674u); return;
}
__attribute__((noinline)) void fn_00857674(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[5]));  /* 00857674 MOV dword ptr [ESI + 0x20],EBP */
    {   /* 00857677 ADD EBP,0x4 */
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
    {   /* 0085767a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085767b CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x857681u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85767bu; recomp_jump(c, 0x857681u); return;
}
__attribute__((noinline)) void fn_00857681(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x1cu));  /* 00857681 MOV EBX,dword ptr [ESI + 0x1c] */
    c->r[5] = rd32((c->r[4] + 0x54u));  /* 00857684 MOV EBP,dword ptr [ESP + 0x54] */
    {   /* 00857688 CMP EBX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x85768au; recomp_jump(c, 0x8576b7u); return; }  /* 0085768a JE 0x8576b7 */
    c->eip = 0x85768au; recomp_jump(c, 0x85768cu); return;
}
__attribute__((noinline)) void fn_0085768c(X86 *RECOMP_CTX c) {
    {   /* 0085768c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x85768eu; recomp_jump(c, 0x8576aau); return; }  /* 0085768e JE 0x8576aa */
    c->eip = 0x85768eu; recomp_jump(c, 0x857690u); return;
}
__attribute__((noinline)) void fn_00857690(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 00857690 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 00857693 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857694 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85769au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857694u; recomp_jump(c, 0x85769au); return;
}
__attribute__((noinline)) void fn_0085769a(X86 *RECOMP_CTX c) {
    {   /* 0085769a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x85769cu; recomp_jump(c, 0x8576aau); return; }  /* 0085769c JNE 0x8576aa */
    c->eip = 0x85769cu; recomp_jump(c, 0x85769eu); return;
}
__attribute__((noinline)) void fn_0085769e(X86 *RECOMP_CTX c) {
    {   /* 0085769e TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8576a0u; recomp_jump(c, 0x8576aau); return; }  /* 008576a0 JE 0x8576aa */
    c->eip = 0x8576a0u; recomp_jump(c, 0x8576a2u); return;
}
__attribute__((noinline)) void fn_008576a2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 008576a2 MOV EDX,dword ptr [EBX] */
    {   /* 008576a4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008576a6 MOV ECX,EBX */
    {   /* 008576a8 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8576aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8576a8u; recomp_jump(c, 0x8576aau); return;
}
__attribute__((noinline)) void fn_008576aa(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[5]));  /* 008576aa MOV dword ptr [ESI + 0x1c],EBP */
    {   /* 008576ad ADD EBP,0x4 */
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
    {   /* 008576b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008576b1 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8576b7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8576b1u; recomp_jump(c, 0x8576b7u); return;
}
__attribute__((noinline)) void fn_008576b7(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x24u));  /* 008576b7 MOV EBX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 008576ba MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 008576be CMP EBX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x8576c0u; recomp_jump(c, 0x8576f1u); return; }  /* 008576c0 JE 0x8576f1 */
    c->eip = 0x8576c0u; recomp_jump(c, 0x8576c2u); return;
}
__attribute__((noinline)) void fn_008576c2(X86 *RECOMP_CTX c) {
    {   /* 008576c2 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8576c4u; recomp_jump(c, 0x8576e0u); return; }  /* 008576c4 JE 0x8576e0 */
    c->eip = 0x8576c4u; recomp_jump(c, 0x8576c6u); return;
}
__attribute__((noinline)) void fn_008576c6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 008576c6 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 008576c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008576ca CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8576d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8576cau; recomp_jump(c, 0x8576d0u); return;
}
__attribute__((noinline)) void fn_008576d0(X86 *RECOMP_CTX c) {
    {   /* 008576d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8576d2u; recomp_jump(c, 0x8576e0u); return; }  /* 008576d2 JNE 0x8576e0 */
    c->eip = 0x8576d2u; recomp_jump(c, 0x8576d4u); return;
}
__attribute__((noinline)) void fn_008576d4(X86 *RECOMP_CTX c) {
    {   /* 008576d4 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8576d6u; recomp_jump(c, 0x8576e0u); return; }  /* 008576d6 JE 0x8576e0 */
    c->eip = 0x8576d6u; recomp_jump(c, 0x8576d8u); return;
}
__attribute__((noinline)) void fn_008576d8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 008576d8 MOV EDX,dword ptr [EBX] */
    {   /* 008576da PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 008576dc MOV ECX,EBX */
    {   /* 008576de CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x8576e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8576deu; recomp_jump(c, 0x8576e0u); return;
}
__attribute__((noinline)) void fn_008576e0(X86 *RECOMP_CTX c) {
    {   /* 008576e0 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[5]));  /* 008576e2 MOV dword ptr [ESI + 0x24],EBP */
    if (c->eflags_zf) { c->eip = 0x8576e5u; recomp_jump(c, 0x8576f1u); return; }  /* 008576e5 JE 0x8576f1 */
    c->eip = 0x8576e5u; recomp_jump(c, 0x8576e7u); return;
}
__attribute__((noinline)) void fn_008576e7(X86 *RECOMP_CTX c) {
    {   /* 008576e7 ADD EBP,0x4 */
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
    {   /* 008576ea PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008576eb CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x8576f1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8576ebu; recomp_jump(c, 0x8576f1u); return;
}
__attribute__((noinline)) void fn_008576f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xa0u));  /* 008576f1 MOV EAX,dword ptr [ESP + 0xa0] */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[4] + 0x28u))) & 0xffffu);  /* 008576f8 MOV CX,word ptr [ESP + 0x28] */
    c->r[3] = rd32((c->r[4] + 0x610u));  /* 008576fd MOV EBX,dword ptr [ESP + 0x610] */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 00857704 MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[7]));  /* 00857707 MOV dword ptr [ESI + 0x2c],EDI */
    wr16((c->r[6] + 0x32u), (uint16_t)((uint16_t)c->r[1]));  /* 0085770a MOV word ptr [ESI + 0x32],CX */
    wr8((c->r[6] + 0x30u), (uint8_t)(0x0u));  /* 0085770e MOV byte ptr [ESI + 0x30],0x0 */
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 00857712 MOV EDI,dword ptr [EBX + 0x4] */
    {   /* 00857715 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857717u; recomp_jump(c, 0x857744u); return; }  /* 00857717 JE 0x857744 */
    c->eip = 0x857717u; recomp_jump(c, 0x857719u); return;
}
__attribute__((noinline)) void fn_00857719(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00857719 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0085771b MOV ECX,EDI */
    {   /* 0085771d CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x857720u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x85771du; recomp_jump(c, 0x857720u); return;
}
__attribute__((noinline)) void fn_00857720(X86 *RECOMP_CTX c) {
    {   /* 00857720 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857722u; recomp_jump(c, 0x857732u); return; }  /* 00857722 JE 0x857732 */
    c->eip = 0x857722u; recomp_jump(c, 0x857724u); return;
}
__attribute__((noinline)) void fn_00857724(X86 *RECOMP_CTX c) {
    {   /* 00857724 CMP EAX,0xb493b0 */
        uint32_t a_ = c->r[0], b_ = 0xb493b0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857729u; recomp_jump(c, 0x85778du); return; }  /* 00857729 JE 0x85778d */
    c->eip = 0x857729u; recomp_jump(c, 0x85772bu); return;
}
__attribute__((noinline)) void fn_0085772b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0085772b MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0085772e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857730u; recomp_jump(c, 0x857724u); return; }  /* 00857730 JNE 0x857724 */
    c->eip = 0x857730u; recomp_jump(c, 0x857732u); return;
}
__attribute__((noinline)) void fn_00857732(X86 *RECOMP_CTX c) {
    {   /* 00857732 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x857732u; recomp_jump(c, 0x857734u); return;
}
__attribute__((noinline)) void fn_00857734(X86 *RECOMP_CTX c) {
    {   /* 00857734 NEG AL */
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
    {   /* 00857736 SBB EAX,EAX */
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
    {   /* 00857738 AND EAX,EDI */
        uint32_t r_ = (c->r[0] & c->r[7]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0085773a MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x85773eu; recomp_jump(c, 0x857744u); return; }  /* 0085773e JE 0x857744 */
    c->eip = 0x85773eu; recomp_jump(c, 0x857740u); return;
}
__attribute__((noinline)) void fn_00857740(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x30u), (uint8_t)(0x1u));  /* 00857740 MOV byte ptr [ESI + 0x30],0x1 */
    c->eip = 0x857740u; recomp_jump(c, 0x857744u); return;
}
__attribute__((noinline)) void fn_00857744(X86 *RECOMP_CTX c) {
    {   /* 00857744 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[4];  /* 00857745 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 00857747 MOV dword ptr [EAX],ESI */
    c->r[0] = (c->r[6] + 0x4u);  /* 00857749 LEA EAX,dword ptr [ESI + 0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[4]));  /* 0085774c MOV dword ptr [ESP + 0x14],ESP */
    {   /* 00857750 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857751 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x857757u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857751u; recomp_jump(c, 0x857757u); return;
}
__attribute__((noinline)) void fn_00857757(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 00857757 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0085775a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f4c8u;  /* 0085775b MOV ECX,0xb4f4c8 */
    {   /* 00857760 CALL 0x856030 */
        c->r[4] -= 4; wr32(c->r[4], 0x857765u);
        recomp_call(c, 0x856030u);
    }
    c->eip = 0x857760u; recomp_jump(c, 0x857765u); return;
}
__attribute__((noinline)) void fn_00857765(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 00857765 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 00857769 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0x1u));  /* 0085776b MOV byte ptr [ESP + 0x608],0x1 */
    if (c->eflags_zf) { c->eip = 0x857773u; recomp_jump(c, 0x857795u); return; }  /* 00857773 JE 0x857795 */
    c->eip = 0x857773u; recomp_jump(c, 0x857775u); return;
}
__attribute__((noinline)) void fn_00857775(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 00857775 LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 00857778 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857779 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x85777fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857779u; recomp_jump(c, 0x85777fu); return;
}
__attribute__((noinline)) void fn_0085777f(X86 *RECOMP_CTX c) {
    {   /* 0085777f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857781u; recomp_jump(c, 0x857795u); return; }  /* 00857781 JNE 0x857795 */
    c->eip = 0x857781u; recomp_jump(c, 0x857783u); return;
}
__attribute__((noinline)) void fn_00857783(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00857783 MOV EAX,dword ptr [EDI] */
    {   /* 00857785 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00857787 MOV ECX,EDI */
    {   /* 00857789 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x85778bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857789u; recomp_jump(c, 0x85778bu); return;
}
__attribute__((noinline)) void fn_0085778b(X86 *RECOMP_CTX c) {
    c->eip = 0x85778bu; recomp_jump(c, 0x857795u); return;  /* 0085778b JMP 0x857795 */
}
__attribute__((noinline)) void fn_0085778d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0085778d MOV AL,0x1 */
    c->eip = 0x85778fu; recomp_jump(c, 0x857734u); return;  /* 0085778f JMP 0x857734 */
}
__attribute__((noinline)) void fn_00857791(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x58u));  /* 00857791 MOV ESI,dword ptr [ESP + 0x58] */
    c->eip = 0x857791u; recomp_jump(c, 0x857795u); return;
}
__attribute__((noinline)) void fn_00857795(X86 *RECOMP_CTX c) {
    {   /* 00857795 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857797u; recomp_jump(c, 0x8577cfu); return; }  /* 00857797 JNE 0x8577cf */
    c->eip = 0x857797u; recomp_jump(c, 0x857799u); return;
}
__attribute__((noinline)) void fn_00857799(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x610u));  /* 00857799 MOV ECX,dword ptr [ESP + 0x610] */
    c->r[2] = rd32(c->r[1]);  /* 008577a0 MOV EDX,dword ptr [ECX] */
    {   /* 008577a2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xa8u);  /* 008577a3 LEA EAX,dword ptr [ESP + 0xa8] */
    {   /* 008577aa PUSH 0xa584a0 */
        uint32_t v_ = 0xa584a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008577af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008577b0 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x8577b5u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x8577b0u; recomp_jump(c, 0x8577b5u); return;
}
__attribute__((noinline)) void fn_008577b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f170u);  /* 008577b5 MOV EAX,dword ptr [0xb4f170] */
    {   /* 008577ba ADD ESP,0xc */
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
    {   /* 008577bd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8577bfu; recomp_jump(c, 0x8577cfu); return; }  /* 008577bf JE 0x8577cf */
    c->eip = 0x8577bfu; recomp_jump(c, 0x8577c1u); return;
}
__attribute__((noinline)) void fn_008577c1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0xa4u);  /* 008577c1 LEA ECX,dword ptr [ESP + 0xa4] */
    {   /* 008577c8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008577c9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008577ca CALL EAX */
        uint32_t t_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], 0x8577ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8577cau; recomp_jump(c, 0x8577ccu); return;
}
__attribute__((noinline)) void fn_008577cc(X86 *RECOMP_CTX c) {
    {   /* 008577cc ADD ESP,0x8 */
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
    c->eip = 0x8577ccu; recomp_jump(c, 0x8577cfu); return;
}
__attribute__((noinline)) void fn_008577cf(X86 *RECOMP_CTX c) {
    {   /* 008577cf TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x608u), (uint8_t)(0x0u));  /* 008577d1 MOV byte ptr [ESP + 0x608],0x0 */
    if (c->eflags_zf) { c->eip = 0x8577d9u; recomp_jump(c, 0x8577f1u); return; }  /* 008577d9 JE 0x8577f1 */
    c->eip = 0x8577d9u; recomp_jump(c, 0x8577dbu); return;
}
__attribute__((noinline)) void fn_008577db(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 008577db LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 008577de PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008577df CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x8577e5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8577dfu; recomp_jump(c, 0x8577e5u); return;
}
__attribute__((noinline)) void fn_008577e5(X86 *RECOMP_CTX c) {
    {   /* 008577e5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x8577e7u; recomp_jump(c, 0x8577f1u); return; }  /* 008577e7 JNE 0x8577f1 */
    c->eip = 0x8577e7u; recomp_jump(c, 0x8577e9u); return;
}
__attribute__((noinline)) void fn_008577e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 008577e9 MOV EAX,dword ptr [ESI] */
    {   /* 008577eb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 008577ed MOV ECX,ESI */
    {   /* 008577ef CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x8577f1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x8577efu; recomp_jump(c, 0x8577f1u); return;
}
__attribute__((noinline)) void fn_008577f1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x16cu);  /* 008577f1 LEA ECX,dword ptr [ESP + 0x16c] */
    wr32((c->r[4] + 0x608u), (uint32_t)(0xffffffffu));  /* 008577f8 MOV dword ptr [ESP + 0x608],0xffffffff */
    {   /* 00857803 CALL 0x432b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x857808u);
        recomp_call(c, 0x432b20u);
    }
    c->eip = 0x857803u; recomp_jump(c, 0x857808u); return;
}
__attribute__((noinline)) void fn_00857808(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00857808 MOV EAX,ESI */
    c->eip = 0x857808u; recomp_jump(c, 0x85780au); return;
}
__attribute__((noinline)) void fn_0085780a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x600u));  /* 0085780a MOV ECX,dword ptr [ESP + 0x600] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00857811 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x5fcu));  /* 00857818 MOV ECX,dword ptr [ESP + 0x5fc] */
    {   /* 0085781f CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x857824u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x85781fu; recomp_jump(c, 0x857824u); return;
}
__attribute__((noinline)) void fn_00857824(X86 *RECOMP_CTX c) {
    {   /* 00857824 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00857825 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00857826 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00857827 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00857828 ADD ESP,0x5fc */
        uint32_t a_ = c->r[4], b_ = 0x5fcu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0085782e RET */
}
__attribute__((noinline)) void fn_00857950(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00857950 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00857954 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00857955 MOV ESI,ECX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 00857957 MOV dword ptr [ESI + 0x4],EAX */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0085795a SHL EAX,0x2 */
    {   /* 0085795d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0085795e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa583a8u));  /* 0085795f MOV dword ptr [ESI],0xa583a8 */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 00857965 MOV dword ptr [ESI + 0xc],0x0 */
    {   /* 0085796c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857971u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x85796cu; recomp_jump(c, 0x857971u); return;
}
__attribute__((noinline)) void fn_00857971(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00857971 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 00857974 SHL ECX,0x2 */
    c->r[2] = c->r[1];  /* 00857977 MOV EDX,ECX */
    c->r[7] = c->r[0];  /* 00857979 MOV EDI,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0085797b SHR ECX,0x2 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0085797e MOV dword ptr [ESI + 0x8],EDI */
    {   /* 00857981 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 00857983 STOSD.REP */
    c->r[1] = c->r[2];  /* 00857985 MOV ECX,EDX */
    {   /* 00857987 ADD ESP,0x4 */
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
    {   /* 0085798a AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 0085798d STOSB.REP */
    {   /* 0085798f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[6], (uint32_t)(0xa5845cu));  /* 00857990 MOV dword ptr [ESI],0xa5845c */
    c->r[0] = c->r[6];  /* 00857996 MOV EAX,ESI */
    {   /* 00857998 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00857999 RET 0x4 */
}
__attribute__((noinline)) void fn_008579a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 008579a0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 008579a4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008579a5 MOV ESI,ECX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 008579a7 MOV dword ptr [ESI + 0x4],EAX */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 008579aa SHL EAX,0x2 */
    {   /* 008579ad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 008579ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa583c4u));  /* 008579af MOV dword ptr [ESI],0xa583c4 */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 008579b5 MOV dword ptr [ESI + 0xc],0x0 */
    {   /* 008579bc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x8579c1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x8579bcu; recomp_jump(c, 0x8579c1u); return;
}
__attribute__((noinline)) void fn_008579c1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 008579c1 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 008579c4 SHL ECX,0x2 */
    c->r[2] = c->r[1];  /* 008579c7 MOV EDX,ECX */
    c->r[7] = c->r[0];  /* 008579c9 MOV EDI,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 008579cb SHR ECX,0x2 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 008579ce MOV dword ptr [ESI + 0x8],EDI */
    {   /* 008579d1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 008579d3 STOSD.REP */
    c->r[1] = c->r[2];  /* 008579d5 MOV ECX,EDX */
    {   /* 008579d7 ADD ESP,0x4 */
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
    {   /* 008579da AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 008579dd STOSB.REP */
    {   /* 008579df POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[6], (uint32_t)(0xa58478u));  /* 008579e0 MOV dword ptr [ESI],0xa58478 */
    c->r[0] = c->r[6];  /* 008579e6 MOV EAX,ESI */
    {   /* 008579e8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 008579e9 RET 0x4 */
}
__attribute__((noinline)) void fn_008579f0(X86 *RECOMP_CTX c) {
    {   /* 008579f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 008579f1 MOV ESI,ECX */
    {   /* 008579f3 CALL 0x856360 */
        c->r[4] -= 4; wr32(c->r[4], 0x8579f8u);
        recomp_call(c, 0x856360u);
    }
    c->eip = 0x8579f3u; recomp_jump(c, 0x8579f8u); return;
}
__attribute__((noinline)) void fn_008579f8(X86 *RECOMP_CTX c) {
    {   /* 008579f8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x8579fdu; recomp_jump(c, 0x857a08u); return; }  /* 008579fd JE 0x857a08 */
    c->eip = 0x8579fdu; recomp_jump(c, 0x8579ffu); return;
}
__attribute__((noinline)) void fn_008579ff(X86 *RECOMP_CTX c) {
    {   /* 008579ff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857a00 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857a05u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x857a00u; recomp_jump(c, 0x857a05u); return;
}
__attribute__((noinline)) void fn_00857a05(X86 *RECOMP_CTX c) {
    {   /* 00857a05 ADD ESP,0x4 */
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
    c->eip = 0x857a05u; recomp_jump(c, 0x857a08u); return;
}
__attribute__((noinline)) void fn_00857a08(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00857a08 MOV EAX,ESI */
    {   /* 00857a0a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00857a0b RET 0x4 */
}
__attribute__((noinline)) void fn_00857a10(X86 *RECOMP_CTX c) {
    {   /* 00857a10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00857a11 MOV ESI,ECX */
    {   /* 00857a13 CALL 0x856540 */
        c->r[4] -= 4; wr32(c->r[4], 0x857a18u);
        recomp_call(c, 0x856540u);
    }
    c->eip = 0x857a13u; recomp_jump(c, 0x857a18u); return;
}
__attribute__((noinline)) void fn_00857a18(X86 *RECOMP_CTX c) {
    {   /* 00857a18 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857a1du; recomp_jump(c, 0x857a28u); return; }  /* 00857a1d JE 0x857a28 */
    c->eip = 0x857a1du; recomp_jump(c, 0x857a1fu); return;
}
__attribute__((noinline)) void fn_00857a1f(X86 *RECOMP_CTX c) {
    {   /* 00857a1f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857a20 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857a25u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x857a20u; recomp_jump(c, 0x857a25u); return;
}
__attribute__((noinline)) void fn_00857a25(X86 *RECOMP_CTX c) {
    {   /* 00857a25 ADD ESP,0x4 */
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
    c->eip = 0x857a25u; recomp_jump(c, 0x857a28u); return;
}
__attribute__((noinline)) void fn_00857a28(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00857a28 MOV EAX,ESI */
    {   /* 00857a2a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00857a2b RET 0x4 */
}
__attribute__((noinline)) void fn_00857a30(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f4ecu);  /* 00857a30 MOV EDX,dword ptr [0xb4f4ec] */
    {   /* 00857a36 SUB ESP,0xc */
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
    {   /* 00857a39 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00857a3b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00857a3d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x857a3eu; recomp_jump(c, 0x857a51u); return; }  /* 00857a3e JBE 0x857a51 */
    c->eip = 0x857a3eu; recomp_jump(c, 0x857a40u); return;
}
__attribute__((noinline)) void fn_00857a40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f4f0u);  /* 00857a40 MOV ECX,dword ptr [0xb4f4f0] */
    c->eip = 0x857a40u; recomp_jump(c, 0x857a46u); return;
}
__attribute__((noinline)) void fn_00857a46(X86 *RECOMP_CTX c) {
    {   /* 00857a46 CMP dword ptr [ECX + EAX*0x4],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x857a4au; recomp_jump(c, 0x857ac4u); return; }  /* 00857a4a JNE 0x857ac4 */
    c->eip = 0x857a4au; recomp_jump(c, 0x857a4cu); return;
}
__attribute__((noinline)) void fn_00857a4c(X86 *RECOMP_CTX c) {
    {   /* 00857a4c INC EAX */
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
    {   /* 00857a4d CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x857a4fu; recomp_jump(c, 0x857a46u); return; }  /* 00857a4f JB 0x857a46 */
    c->eip = 0x857a4fu; recomp_jump(c, 0x857a51u); return;
}
__attribute__((noinline)) void fn_00857a51(X86 *RECOMP_CTX c) {
    {   /* 00857a51 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x857a51u; recomp_jump(c, 0x857a53u); return;
}
__attribute__((noinline)) void fn_00857a53(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f4f4u);  /* 00857a53 MOV ECX,dword ptr [0xb4f4f4] */
    {   /* 00857a59 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 00857a5b MOV dword ptr [ESP + 0x8],EAX */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 00857a5f MOV dword ptr [ESP + 0x4],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x857a67u; recomp_jump(c, 0x857b5bu); return; }  /* 00857a67 JBE 0x857b5b */
    c->eip = 0x857a67u; recomp_jump(c, 0x857a6du); return;
}
__attribute__((noinline)) void fn_00857a6d(X86 *RECOMP_CTX c) {
    {   /* 00857a6d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857a6fu; recomp_jump(c, 0x857b5bu); return; }  /* 00857a6f JE 0x857b5b */
    c->eip = 0x857a6fu; recomp_jump(c, 0x857a75u); return;
}
__attribute__((noinline)) void fn_00857a75(X86 *RECOMP_CTX c) {
    {   /* 00857a75 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857a76 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 00857a77 MOV EBP,dword ptr [ESP + 0x1c] */
    {   /* 00857a7b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[4] = c->r[4];  /* 00857a7c LEA ESP,dword ptr [ESP] */
    c->eip = 0x857a7cu; recomp_jump(c, 0x857a80u); return;
}
__attribute__((noinline)) void fn_00857a80(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00857a80 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00857a84 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 00857a85 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00857a89 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 00857a8a LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 00857a8e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f4e8u;  /* 00857a8f MOV ECX,0xb4f4e8 */
    {   /* 00857a94 CALL 0x6e0fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857a99u);
        recomp_call(c, 0x6e0fb0u);
    }
    c->eip = 0x857a94u; recomp_jump(c, 0x857a99u); return;
}
__attribute__((noinline)) void fn_00857a99(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 00857a99 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 00857a9d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857a9fu; recomp_jump(c, 0x857b4cu); return; }  /* 00857a9f JE 0x857b4c */
    c->eip = 0x857a9fu; recomp_jump(c, 0x857aa5u); return;
}
__attribute__((noinline)) void fn_00857aa5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 00857aa5 MOV EAX,dword ptr [EBX + 0x24] */
    {   /* 00857aa8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857aaau; recomp_jump(c, 0x857b1cu); return; }  /* 00857aaa JE 0x857b1c */
    c->eip = 0x857aaau; recomp_jump(c, 0x857aacu); return;
}
__attribute__((noinline)) void fn_00857aac(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00857aac LEA ESP,dword ptr [ESP] */
    c->eip = 0x857aacu; recomp_jump(c, 0x857ab0u); return;
}
__attribute__((noinline)) void fn_00857ab0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 00857ab0 MOV ESI,dword ptr [EAX + 0x8] */
    {   /* 00857ab3 CMP EBP,ESI */
        uint32_t a_ = c->r[5], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[0] + 0x8u);  /* 00857ab5 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[2] = c->r[0];  /* 00857ab8 MOV EDX,EAX */
    c->r[0] = rd32(c->r[0]);  /* 00857aba MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x857abcu; recomp_jump(c, 0x857ac9u); return; }  /* 00857abc JE 0x857ac9 */
    c->eip = 0x857abcu; recomp_jump(c, 0x857abeu); return;
}
__attribute__((noinline)) void fn_00857abe(X86 *RECOMP_CTX c) {
    {   /* 00857abe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857ac0u; recomp_jump(c, 0x857ab0u); return; }  /* 00857ac0 JNE 0x857ab0 */
    c->eip = 0x857ac0u; recomp_jump(c, 0x857ac2u); return;
}
__attribute__((noinline)) void fn_00857ac2(X86 *RECOMP_CTX c) {
    c->eip = 0x857ac2u; recomp_jump(c, 0x857b1cu); return;  /* 00857ac2 JMP 0x857b1c */
}
__attribute__((noinline)) void fn_00857ac4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 00857ac4 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x857ac7u; recomp_jump(c, 0x857a53u); return;  /* 00857ac7 JMP 0x857a53 */
}
__attribute__((noinline)) void fn_00857ac9(X86 *RECOMP_CTX c) {
    {   /* 00857ac9 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857acbu; recomp_jump(c, 0x857b1cu); return; }  /* 00857acb JE 0x857b1c */
    c->eip = 0x857acbu; recomp_jump(c, 0x857acdu); return;
}
__attribute__((noinline)) void fn_00857acd(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x10u));  /* 00857acd MOV ESI,dword ptr [EBX + 0x10] */
    {   /* 00857ad0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857ad2u; recomp_jump(c, 0x857b1cu); return; }  /* 00857ad2 JE 0x857b1c */
    c->eip = 0x857ad2u; recomp_jump(c, 0x857ad4u); return;
}
__attribute__((noinline)) void fn_00857ad4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 00857ad4 MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 00857ad7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x8u);  /* 00857ad9 LEA EAX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 00857adc MOV dword ptr [ESP + 0x18],ESI */
    c->r[6] = rd32(c->r[6]);  /* 00857ae0 MOV ESI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x857ae2u; recomp_jump(c, 0x857b18u); return; }  /* 00857ae2 JE 0x857b18 */
    c->eip = 0x857ae2u; recomp_jump(c, 0x857ae4u); return;
}
__attribute__((noinline)) void fn_00857ae4(X86 *RECOMP_CTX c) {
    {   /* 00857ae4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00857ae5 MOV ECX,EDI */
    {   /* 00857ae7 CALL 0x8b7be0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857aecu);
        recomp_call(c, 0x8b7be0u);
    }
    c->eip = 0x857ae7u; recomp_jump(c, 0x857aecu); return;
}
__attribute__((noinline)) void fn_00857aec(X86 *RECOMP_CTX c) {
    {   /* 00857aec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857aeeu; recomp_jump(c, 0x857b18u); return; }  /* 00857aee JNE 0x857b18 */
    c->eip = 0x857aeeu; recomp_jump(c, 0x857af0u); return;
}
__attribute__((noinline)) void fn_00857af0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 00857af0 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 00857af4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0xcu);  /* 00857af5 LEA ECX,dword ptr [EBX + 0xc] */
    {   /* 00857af8 CALL 0x6d28b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857afdu);
        recomp_call(c, 0x6d28b0u);
    }
    c->eip = 0x857af8u; recomp_jump(c, 0x857afdu); return;
}
__attribute__((noinline)) void fn_00857afd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00857afd MOV ECX,EDI */
    {   /* 00857aff CALL 0x8b8320 */
        c->r[4] -= 4; wr32(c->r[4], 0x857b04u);
        recomp_call(c, 0x8b8320u);
    }
    c->eip = 0x857affu; recomp_jump(c, 0x857b04u); return;
}
__attribute__((noinline)) void fn_00857b04(X86 *RECOMP_CTX c) {
    {   /* 00857b04 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857b05 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857b0au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x857b05u; recomp_jump(c, 0x857b0au); return;
}
__attribute__((noinline)) void fn_00857b0a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f4bcu);  /* 00857b0a MOV EAX,dword ptr [0xb4f4bc] */
    {   /* 00857b0f ADD ESP,0x4 */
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
    {   /* 00857b12 DEC EAX */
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
    wr32(0xb4f4bcu, (uint32_t)(c->r[0]));  /* 00857b13 MOV dword ptr [0xb4f4bc],EAX */
    c->eip = 0x857b13u; recomp_jump(c, 0x857b18u); return;
}
__attribute__((noinline)) void fn_00857b18(X86 *RECOMP_CTX c) {
    {   /* 00857b18 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857b1au; recomp_jump(c, 0x857ad4u); return; }  /* 00857b1a JNE 0x857ad4 */
    c->eip = 0x857b1au; recomp_jump(c, 0x857b1cu); return;
}
__attribute__((noinline)) void fn_00857b1c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x24u));  /* 00857b1c MOV EAX,dword ptr [EBX + 0x24] */
    {   /* 00857b1f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[3] + 0x20u);  /* 00857b21 LEA ECX,dword ptr [EBX + 0x20] */
    if (c->eflags_zf) { c->eip = 0x857b24u; recomp_jump(c, 0x857b38u); return; }  /* 00857b24 JE 0x857b38 */
    c->eip = 0x857b24u; recomp_jump(c, 0x857b26u); return;
}
__attribute__((noinline)) void fn_00857b26(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x8u));  /* 00857b26 MOV EDI,dword ptr [EAX + 0x8] */
    {   /* 00857b29 CMP EBP,EDI */
        uint32_t a_ = c->r[5], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[0] + 0x8u);  /* 00857b2b LEA EDX,dword ptr [EAX + 0x8] */
    c->r[6] = c->r[0];  /* 00857b2e MOV ESI,EAX */
    c->r[0] = rd32(c->r[0]);  /* 00857b30 MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x857b32u; recomp_jump(c, 0x857b3au); return; }  /* 00857b32 JE 0x857b3a */
    c->eip = 0x857b32u; recomp_jump(c, 0x857b34u); return;
}
__attribute__((noinline)) void fn_00857b34(X86 *RECOMP_CTX c) {
    {   /* 00857b34 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857b36u; recomp_jump(c, 0x857b26u); return; }  /* 00857b36 JNE 0x857b26 */
    c->eip = 0x857b36u; recomp_jump(c, 0x857b38u); return;
}
__attribute__((noinline)) void fn_00857b38(X86 *RECOMP_CTX c) {
    {   /* 00857b38 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x857b38u; recomp_jump(c, 0x857b3au); return;
}
__attribute__((noinline)) void fn_00857b3a(X86 *RECOMP_CTX c) {
    {   /* 00857b3a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 00857b3c MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_zf) { c->eip = 0x857b40u; recomp_jump(c, 0x857b4cu); return; }  /* 00857b40 JE 0x857b4c */
    c->eip = 0x857b40u; recomp_jump(c, 0x857b42u); return;
}
__attribute__((noinline)) void fn_00857b42(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 00857b42 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 00857b46 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857b47 CALL 0x6d28b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857b4cu);
        recomp_call(c, 0x6d28b0u);
    }
    c->eip = 0x857b47u; recomp_jump(c, 0x857b4cu); return;
}
__attribute__((noinline)) void fn_00857b4c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00857b4c MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 00857b50 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857b52u; recomp_jump(c, 0x857a80u); return; }  /* 00857b52 JNE 0x857a80 */
    c->eip = 0x857b52u; recomp_jump(c, 0x857b58u); return;
}
__attribute__((noinline)) void fn_00857b58(X86 *RECOMP_CTX c) {
    {   /* 00857b58 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00857b59 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00857b5a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x857b5au; recomp_jump(c, 0x857b5bu); return;
}
__attribute__((noinline)) void fn_00857b5b(X86 *RECOMP_CTX c) {
    {   /* 00857b5b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00857b5c ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00857b5f RET */
}
__attribute__((noinline)) void fn_00857b60(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 00857b60 MOV EAX,ECX */
    {   /* 00857b62 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 00857b64 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 00857b67 MOV dword ptr [EAX + 0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00857b6a MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[1]));  /* 00857b6c MOV dword ptr [EAX + 0x18],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 00857b6f MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 00857b72 MOV dword ptr [EAX + 0x14],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(0xa58494u));  /* 00857b75 MOV dword ptr [EAX + 0xc],0xa58494 */
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[1]));  /* 00857b7c MOV dword ptr [EAX + 0x1c],ECX */
    wr32((c->r[0] + 0x2cu), (uint32_t)(c->r[1]));  /* 00857b7f MOV dword ptr [EAX + 0x2c],ECX */
    wr32((c->r[0] + 0x24u), (uint32_t)(c->r[1]));  /* 00857b82 MOV dword ptr [EAX + 0x24],ECX */
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[1]));  /* 00857b85 MOV dword ptr [EAX + 0x28],ECX */
    wr32((c->r[0] + 0x20u), (uint32_t)(0xa33dc4u));  /* 00857b88 MOV dword ptr [EAX + 0x20],0xa33dc4 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00857b8f RET */
}
__attribute__((noinline)) void fn_00857b90(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f4ecu);  /* 00857b90 MOV EDX,dword ptr [0xb4f4ec] */
    {   /* 00857b96 SUB ESP,0xc */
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
    {   /* 00857b99 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00857b9b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00857b9d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x857b9eu; recomp_jump(c, 0x857bb5u); return; }  /* 00857b9e JBE 0x857bb5 */
    c->eip = 0x857b9eu; recomp_jump(c, 0x857ba0u); return;
}
__attribute__((noinline)) void fn_00857ba0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f4f0u);  /* 00857ba0 MOV ECX,dword ptr [0xb4f4f0] */
    c->eip = 0x857ba0u; recomp_jump(c, 0x857ba6u); return;
}
__attribute__((noinline)) void fn_00857ba6(X86 *RECOMP_CTX c) {
    {   /* 00857ba6 CMP dword ptr [ECX + EAX*0x4],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x857baau; recomp_jump(c, 0x857c2du); return; }  /* 00857baa JNE 0x857c2d */
    c->eip = 0x857baau; recomp_jump(c, 0x857bb0u); return;
}
__attribute__((noinline)) void fn_00857bb0(X86 *RECOMP_CTX c) {
    {   /* 00857bb0 INC EAX */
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
    {   /* 00857bb1 CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x857bb3u; recomp_jump(c, 0x857ba6u); return; }  /* 00857bb3 JB 0x857ba6 */
    c->eip = 0x857bb3u; recomp_jump(c, 0x857bb5u); return;
}
__attribute__((noinline)) void fn_00857bb5(X86 *RECOMP_CTX c) {
    {   /* 00857bb5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x857bb5u; recomp_jump(c, 0x857bb7u); return;
}
__attribute__((noinline)) void fn_00857bb7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f4f4u);  /* 00857bb7 MOV ECX,dword ptr [0xb4f4f4] */
    {   /* 00857bbd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 00857bbf MOV dword ptr [ESP + 0x8],EAX */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 00857bc3 MOV dword ptr [ESP + 0x4],0x0 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x857bcbu; recomp_jump(c, 0x857c0au); return; }  /* 00857bcb JBE 0x857c0a */
    c->eip = 0x857bcbu; recomp_jump(c, 0x857bcdu); return;
}
__attribute__((noinline)) void fn_00857bcd(X86 *RECOMP_CTX c) {
    {   /* 00857bcd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857bcfu; recomp_jump(c, 0x857c0au); return; }  /* 00857bcf JE 0x857c0a */
    c->eip = 0x857bcfu; recomp_jump(c, 0x857bd1u); return;
}
__attribute__((noinline)) void fn_00857bd1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x4u);  /* 00857bd1 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00857bd5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 00857bd6 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00857bda PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 00857bdb LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00857bdf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f4e8u;  /* 00857be0 MOV ECX,0xb4f4e8 */
    {   /* 00857be5 CALL 0x6e0fb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857beau);
        recomp_call(c, 0x6e0fb0u);
    }
    c->eip = 0x857be5u; recomp_jump(c, 0x857beau); return;
}
__attribute__((noinline)) void fn_00857bea(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x4u));  /* 00857bea MOV ESI,dword ptr [ESP + 0x4] */
    {   /* 00857bee TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x857bf0u; recomp_jump(c, 0x857c02u); return; }  /* 00857bf0 JE 0x857c02 */
    c->eip = 0x857bf0u; recomp_jump(c, 0x857bf2u); return;
}
__attribute__((noinline)) void fn_00857bf2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00857bf2 MOV ECX,ESI */
    {   /* 00857bf4 CALL 0x856650 */
        c->r[4] -= 4; wr32(c->r[4], 0x857bf9u);
        recomp_call(c, 0x856650u);
    }
    c->eip = 0x857bf4u; recomp_jump(c, 0x857bf9u); return;
}
__attribute__((noinline)) void fn_00857bf9(X86 *RECOMP_CTX c) {
    {   /* 00857bf9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857bfa CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857bffu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x857bfau; recomp_jump(c, 0x857bffu); return;
}
__attribute__((noinline)) void fn_00857bff(X86 *RECOMP_CTX c) {
    {   /* 00857bff ADD ESP,0x4 */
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
    c->eip = 0x857bffu; recomp_jump(c, 0x857c02u); return;
}
__attribute__((noinline)) void fn_00857c02(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00857c02 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 00857c06 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857c08u; recomp_jump(c, 0x857bd1u); return; }  /* 00857c08 JNE 0x857bd1 */
    c->eip = 0x857c08u; recomp_jump(c, 0x857c0au); return;
}
__attribute__((noinline)) void fn_00857c0a(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4f4e8u;  /* 00857c0a MOV ECX,0xb4f4e8 */
    {   /* 00857c0f CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857c14u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x857c0fu; recomp_jump(c, 0x857c14u); return;
}
__attribute__((noinline)) void fn_00857c14(X86 *RECOMP_CTX c) {
    wr32(0xb4f4bcu, (uint32_t)(0x0u));  /* 00857c14 MOV dword ptr [0xb4f4bc],0x0 */
    wr32(0xb4f4c0u, (uint32_t)(0x0u));  /* 00857c1e MOV dword ptr [0xb4f4c0],0x0 */
    {   /* 00857c28 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00857c29 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00857c2c RET */
}
__attribute__((noinline)) void fn_00857c2d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 00857c2d MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x857c30u; recomp_jump(c, 0x857bb7u); return;  /* 00857c30 JMP 0x857bb7 */
}
__attribute__((noinline)) void fn_00857c40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 00857c40 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00857c46 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857c48 PUSH 0x98dc38 */
        uint32_t v_ = 0x98dc38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857c4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00857c4e MOV dword ptr FS:[0x0],ESP */
    {   /* 00857c55 SUB ESP,0xc */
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
    {   /* 00857c58 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857c59 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857c5a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857c5b CALL 0x857b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x857c60u);
        recomp_call(c, 0x857b90u);
    }
    c->eip = 0x857c5bu; recomp_jump(c, 0x857c60u); return;
}
__attribute__((noinline)) void fn_00857c60(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f4ccu);  /* 00857c60 MOV EDX,dword ptr [0xb4f4cc] */
    {   /* 00857c66 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00857c68 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00857c6a CMP EDX,EBX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x857c6cu; recomp_jump(c, 0x857c82u); return; }  /* 00857c6c JBE 0x857c82 */
    c->eip = 0x857c6cu; recomp_jump(c, 0x857c6eu); return;
}
__attribute__((noinline)) void fn_00857c6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f4d0u);  /* 00857c6e MOV ECX,dword ptr [0xb4f4d0] */
    c->eip = 0x857c6eu; recomp_jump(c, 0x857c74u); return;
}
__attribute__((noinline)) void fn_00857c74(X86 *RECOMP_CTX c) {
    {   /* 00857c74 CMP dword ptr [ECX + EAX*0x4],EBX */
        uint32_t ad_ = (c->r[1] + c->r[0] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x857c77u; recomp_jump(c, 0x857dc9u); return; }  /* 00857c77 JNE 0x857dc9 */
    c->eip = 0x857c77u; recomp_jump(c, 0x857c7du); return;
}
__attribute__((noinline)) void fn_00857c7d(X86 *RECOMP_CTX c) {
    {   /* 00857c7d INC EAX */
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
    {   /* 00857c7e CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x857c80u; recomp_jump(c, 0x857c74u); return; }  /* 00857c80 JB 0x857c74 */
    c->eip = 0x857c80u; recomp_jump(c, 0x857c82u); return;
}
__attribute__((noinline)) void fn_00857c82(X86 *RECOMP_CTX c) {
    {   /* 00857c82 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x857c82u; recomp_jump(c, 0x857c84u); return;
}
__attribute__((noinline)) void fn_00857c84(X86 *RECOMP_CTX c) {
    {   /* 00857c84 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00857c86 MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 00857c8a MOV dword ptr [ESP + 0xc],ESI */
    {   /* 00857c8e CMP dword ptr [0xb4f4d4],EBX */
        uint32_t ad_ = 0xb4f4d4u;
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
    c->r[5] = rd32(0x9eb07cu);  /* 00857c94 MOV EBP,dword ptr [0x9eb07c] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 00857c9a MOV dword ptr [ESP + 0x20],EBX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x857c9eu; recomp_jump(c, 0x857d99u); return; }  /* 00857c9e JBE 0x857d99 */
    c->eip = 0x857c9eu; recomp_jump(c, 0x857ca4u); return;
}
__attribute__((noinline)) void fn_00857ca4(X86 *RECOMP_CTX c) {
    {   /* 00857ca4 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x857ca6u; recomp_jump(c, 0x857d8fu); return; }  /* 00857ca6 JE 0x857d8f */
    c->eip = 0x857ca6u; recomp_jump(c, 0x857cacu); return;
}
__attribute__((noinline)) void fn_00857cac(X86 *RECOMP_CTX c) {
    {   /* 00857cac PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[1];  /* 00857cad LEA ECX,dword ptr [ECX] */
    c->eip = 0x857cadu; recomp_jump(c, 0x857cb0u); return;
}
__attribute__((noinline)) void fn_00857cb0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00857cb0 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00857cb4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 00857cb5 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00857cb9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 00857cba LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 00857cbe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb4f4c8u;  /* 00857cbf MOV ECX,0xb4f4c8 */
    {   /* 00857cc4 CALL 0x8563f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857cc9u);
        recomp_call(c, 0x8563f0u);
    }
    c->eip = 0x857cc4u; recomp_jump(c, 0x857cc9u); return;
}
__attribute__((noinline)) void fn_00857cc9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00857cc9 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 00857ccd CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x857ccfu; recomp_jump(c, 0x857d84u); return; }  /* 00857ccf JE 0x857d84 */
    c->eip = 0x857ccfu; recomp_jump(c, 0x857cd5u); return;
}
__attribute__((noinline)) void fn_00857cd5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 00857cd5 MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 00857cd8 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x857cdau; recomp_jump(c, 0x857cf5u); return; }  /* 00857cda JE 0x857cf5 */
    c->eip = 0x857cdau; recomp_jump(c, 0x857cdcu); return;
}
__attribute__((noinline)) void fn_00857cdc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00857cdc LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00857cdf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857ce0 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x857ce2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857ce0u; recomp_jump(c, 0x857ce2u); return;
}
__attribute__((noinline)) void fn_00857ce2(X86 *RECOMP_CTX c) {
    {   /* 00857ce2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857ce4u; recomp_jump(c, 0x857cf2u); return; }  /* 00857ce4 JNE 0x857cf2 */
    c->eip = 0x857ce4u; recomp_jump(c, 0x857ce6u); return;
}
__attribute__((noinline)) void fn_00857ce6(X86 *RECOMP_CTX c) {
    {   /* 00857ce6 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x857ce8u; recomp_jump(c, 0x857cf2u); return; }  /* 00857ce8 JE 0x857cf2 */
    c->eip = 0x857ce8u; recomp_jump(c, 0x857ceau); return;
}
__attribute__((noinline)) void fn_00857cea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00857cea MOV EDX,dword ptr [EDI] */
    {   /* 00857cec PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00857cee MOV ECX,EDI */
    {   /* 00857cf0 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x857cf2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857cf0u; recomp_jump(c, 0x857cf2u); return;
}
__attribute__((noinline)) void fn_00857cf2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 00857cf2 MOV dword ptr [ESI + 0x8],EBX */
    c->eip = 0x857cf2u; recomp_jump(c, 0x857cf5u); return;
}
__attribute__((noinline)) void fn_00857cf5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 00857cf5 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 00857cf8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857cf9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857cfeu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x857cf9u; recomp_jump(c, 0x857cfeu); return;
}
__attribute__((noinline)) void fn_00857cfe(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 00857cfe MOV dword ptr [ESI + 0x10],EBX */
    c->r[7] = rd32((c->r[6] + 0x18u));  /* 00857d01 MOV EDI,dword ptr [ESI + 0x18] */
    {   /* 00857d04 ADD ESP,0x4 */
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
    {   /* 00857d07 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x857d09u; recomp_jump(c, 0x857d24u); return; }  /* 00857d09 JE 0x857d24 */
    c->eip = 0x857d09u; recomp_jump(c, 0x857d0bu); return;
}
__attribute__((noinline)) void fn_00857d0b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00857d0b LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00857d0e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857d0f CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x857d11u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857d0fu; recomp_jump(c, 0x857d11u); return;
}
__attribute__((noinline)) void fn_00857d11(X86 *RECOMP_CTX c) {
    {   /* 00857d11 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857d13u; recomp_jump(c, 0x857d21u); return; }  /* 00857d13 JNE 0x857d21 */
    c->eip = 0x857d13u; recomp_jump(c, 0x857d15u); return;
}
__attribute__((noinline)) void fn_00857d15(X86 *RECOMP_CTX c) {
    {   /* 00857d15 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x857d17u; recomp_jump(c, 0x857d21u); return; }  /* 00857d17 JE 0x857d21 */
    c->eip = 0x857d17u; recomp_jump(c, 0x857d19u); return;
}
__attribute__((noinline)) void fn_00857d19(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00857d19 MOV EDX,dword ptr [EDI] */
    {   /* 00857d1b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00857d1d MOV ECX,EDI */
    {   /* 00857d1f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x857d21u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857d1fu; recomp_jump(c, 0x857d21u); return;
}
__attribute__((noinline)) void fn_00857d21(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[3]));  /* 00857d21 MOV dword ptr [ESI + 0x18],EBX */
    c->eip = 0x857d21u; recomp_jump(c, 0x857d24u); return;
}
__attribute__((noinline)) void fn_00857d24(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x20u));  /* 00857d24 MOV EDI,dword ptr [ESI + 0x20] */
    {   /* 00857d27 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x857d29u; recomp_jump(c, 0x857d44u); return; }  /* 00857d29 JE 0x857d44 */
    c->eip = 0x857d29u; recomp_jump(c, 0x857d2bu); return;
}
__attribute__((noinline)) void fn_00857d2b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00857d2b LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00857d2e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857d2f CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x857d31u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857d2fu; recomp_jump(c, 0x857d31u); return;
}
__attribute__((noinline)) void fn_00857d31(X86 *RECOMP_CTX c) {
    {   /* 00857d31 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857d33u; recomp_jump(c, 0x857d41u); return; }  /* 00857d33 JNE 0x857d41 */
    c->eip = 0x857d33u; recomp_jump(c, 0x857d35u); return;
}
__attribute__((noinline)) void fn_00857d35(X86 *RECOMP_CTX c) {
    {   /* 00857d35 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x857d37u; recomp_jump(c, 0x857d41u); return; }  /* 00857d37 JE 0x857d41 */
    c->eip = 0x857d37u; recomp_jump(c, 0x857d39u); return;
}
__attribute__((noinline)) void fn_00857d39(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00857d39 MOV EDX,dword ptr [EDI] */
    {   /* 00857d3b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00857d3d MOV ECX,EDI */
    {   /* 00857d3f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x857d41u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857d3fu; recomp_jump(c, 0x857d41u); return;
}
__attribute__((noinline)) void fn_00857d41(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[3]));  /* 00857d41 MOV dword ptr [ESI + 0x20],EBX */
    c->eip = 0x857d41u; recomp_jump(c, 0x857d44u); return;
}
__attribute__((noinline)) void fn_00857d44(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x1cu));  /* 00857d44 MOV EDI,dword ptr [ESI + 0x1c] */
    {   /* 00857d47 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x857d49u; recomp_jump(c, 0x857d64u); return; }  /* 00857d49 JE 0x857d64 */
    c->eip = 0x857d49u; recomp_jump(c, 0x857d4bu); return;
}
__attribute__((noinline)) void fn_00857d4b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00857d4b LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00857d4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857d4f CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x857d51u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857d4fu; recomp_jump(c, 0x857d51u); return;
}
__attribute__((noinline)) void fn_00857d51(X86 *RECOMP_CTX c) {
    {   /* 00857d51 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857d53u; recomp_jump(c, 0x857d61u); return; }  /* 00857d53 JNE 0x857d61 */
    c->eip = 0x857d53u; recomp_jump(c, 0x857d55u); return;
}
__attribute__((noinline)) void fn_00857d55(X86 *RECOMP_CTX c) {
    {   /* 00857d55 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x857d57u; recomp_jump(c, 0x857d61u); return; }  /* 00857d57 JE 0x857d61 */
    c->eip = 0x857d57u; recomp_jump(c, 0x857d59u); return;
}
__attribute__((noinline)) void fn_00857d59(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00857d59 MOV EDX,dword ptr [EDI] */
    {   /* 00857d5b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00857d5d MOV ECX,EDI */
    {   /* 00857d5f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x857d61u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857d5fu; recomp_jump(c, 0x857d61u); return;
}
__attribute__((noinline)) void fn_00857d61(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[3]));  /* 00857d61 MOV dword ptr [ESI + 0x1c],EBX */
    c->eip = 0x857d61u; recomp_jump(c, 0x857d64u); return;
}
__attribute__((noinline)) void fn_00857d64(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x24u));  /* 00857d64 MOV EDI,dword ptr [ESI + 0x24] */
    {   /* 00857d67 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x857d69u; recomp_jump(c, 0x857d84u); return; }  /* 00857d69 JE 0x857d84 */
    c->eip = 0x857d69u; recomp_jump(c, 0x857d6bu); return;
}
__attribute__((noinline)) void fn_00857d6b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 00857d6b LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 00857d6e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857d6f CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x857d71u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857d6fu; recomp_jump(c, 0x857d71u); return;
}
__attribute__((noinline)) void fn_00857d71(X86 *RECOMP_CTX c) {
    {   /* 00857d71 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857d73u; recomp_jump(c, 0x857d81u); return; }  /* 00857d73 JNE 0x857d81 */
    c->eip = 0x857d73u; recomp_jump(c, 0x857d75u); return;
}
__attribute__((noinline)) void fn_00857d75(X86 *RECOMP_CTX c) {
    {   /* 00857d75 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x857d77u; recomp_jump(c, 0x857d81u); return; }  /* 00857d77 JE 0x857d81 */
    c->eip = 0x857d77u; recomp_jump(c, 0x857d79u); return;
}
__attribute__((noinline)) void fn_00857d79(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00857d79 MOV EDX,dword ptr [EDI] */
    {   /* 00857d7b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00857d7d MOV ECX,EDI */
    {   /* 00857d7f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x857d81u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857d7fu; recomp_jump(c, 0x857d81u); return;
}
__attribute__((noinline)) void fn_00857d81(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[3]));  /* 00857d81 MOV dword ptr [ESI + 0x24],EBX */
    c->eip = 0x857d81u; recomp_jump(c, 0x857d84u); return;
}
__attribute__((noinline)) void fn_00857d84(X86 *RECOMP_CTX c) {
    {   /* 00857d84 CMP dword ptr [ESP + 0x14],EBX */
        uint32_t ad_ = (c->r[4] + 0x14u);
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
    if (!c->eflags_zf) { c->eip = 0x857d88u; recomp_jump(c, 0x857cb0u); return; }  /* 00857d88 JNE 0x857cb0 */
    c->eip = 0x857d88u; recomp_jump(c, 0x857d8eu); return;
}
__attribute__((noinline)) void fn_00857d8e(X86 *RECOMP_CTX c) {
    {   /* 00857d8e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x857d8eu; recomp_jump(c, 0x857d8fu); return;
}
__attribute__((noinline)) void fn_00857d8f(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb4f4c8u;  /* 00857d8f MOV ECX,0xb4f4c8 */
    {   /* 00857d94 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x857d99u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x857d94u; recomp_jump(c, 0x857d99u); return;
}
__attribute__((noinline)) void fn_00857d99(X86 *RECOMP_CTX c) {
    {   /* 00857d99 CMP ESI,EBX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 00857d9b MOV dword ptr [ESP + 0x20],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x857da3u; recomp_jump(c, 0x857db7u); return; }  /* 00857da3 JE 0x857db7 */
    c->eip = 0x857da3u; recomp_jump(c, 0x857da5u); return;
}
__attribute__((noinline)) void fn_00857da5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00857da5 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00857da8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00857da9 CALL EBP */
        uint32_t t_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], 0x857dabu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857da9u; recomp_jump(c, 0x857dabu); return;
}
__attribute__((noinline)) void fn_00857dab(X86 *RECOMP_CTX c) {
    {   /* 00857dab TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x857dadu; recomp_jump(c, 0x857db7u); return; }  /* 00857dad JNE 0x857db7 */
    c->eip = 0x857dadu; recomp_jump(c, 0x857dafu); return;
}
__attribute__((noinline)) void fn_00857daf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00857daf MOV EDX,dword ptr [ESI] */
    {   /* 00857db1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00857db3 MOV ECX,ESI */
    {   /* 00857db5 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x857db7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x857db5u; recomp_jump(c, 0x857db7u); return;
}
bool unit_00856284(X86* c, uint32_t va) {
    switch (va) {
    case 0x856284: fn_00856284(c); return true;
    case 0x856292: fn_00856292(c); return true;
    case 0x856296: fn_00856296(c); return true;
    case 0x8562a0: fn_008562a0(c); return true;
    case 0x8562a4: fn_008562a4(c); return true;
    case 0x8562a8: fn_008562a8(c); return true;
    case 0x8562b0: fn_008562b0(c); return true;
    case 0x8562c0: fn_008562c0(c); return true;
    case 0x8562ca: fn_008562ca(c); return true;
    case 0x856300: fn_00856300(c); return true;
    case 0x856308: fn_00856308(c); return true;
    case 0x856324: fn_00856324(c); return true;
    case 0x856330: fn_00856330(c); return true;
    case 0x856360: fn_00856360(c); return true;
    case 0x856390: fn_00856390(c); return true;
    case 0x8563a5: fn_008563a5(c); return true;
    case 0x8563ae: fn_008563ae(c); return true;
    case 0x8563f0: fn_008563f0(c); return true;
    case 0x856413: fn_00856413(c); return true;
    case 0x856417: fn_00856417(c); return true;
    case 0x856421: fn_00856421(c); return true;
    case 0x856425: fn_00856425(c); return true;
    case 0x856429: fn_00856429(c); return true;
    case 0x856431: fn_00856431(c); return true;
    case 0x85643b: fn_0085643b(c); return true;
    case 0x856445: fn_00856445(c); return true;
    case 0x85644b: fn_0085644b(c); return true;
    case 0x856458: fn_00856458(c); return true;
    case 0x856463: fn_00856463(c); return true;
    case 0x85646b: fn_0085646b(c); return true;
    case 0x856471: fn_00856471(c); return true;
    case 0x856477: fn_00856477(c); return true;
    case 0x85647f: fn_0085647f(c); return true;
    case 0x856490: fn_00856490(c); return true;
    case 0x8564a0: fn_008564a0(c); return true;
    case 0x8564dd: fn_008564dd(c); return true;
    case 0x8564e1: fn_008564e1(c); return true;
    case 0x8564e7: fn_008564e7(c); return true;
    case 0x8564eb: fn_008564eb(c); return true;
    case 0x8564ef: fn_008564ef(c); return true;
    case 0x8564f7: fn_008564f7(c); return true;
    case 0x8564fe: fn_008564fe(c); return true;
    case 0x856508: fn_00856508(c); return true;
    case 0x856514: fn_00856514(c); return true;
    case 0x85651a: fn_0085651a(c); return true;
    case 0x85651e: fn_0085651e(c); return true;
    case 0x856526: fn_00856526(c); return true;
    case 0x856540: fn_00856540(c); return true;
    case 0x856570: fn_00856570(c); return true;
    case 0x856585: fn_00856585(c); return true;
    case 0x85658e: fn_0085658e(c); return true;
    case 0x8565b0: fn_008565b0(c); return true;
    case 0x8565be: fn_008565be(c); return true;
    case 0x8565c7: fn_008565c7(c); return true;
    case 0x8565d2: fn_008565d2(c); return true;
    case 0x8565d8: fn_008565d8(c); return true;
    case 0x8565db: fn_008565db(c); return true;
    case 0x8565f0: fn_008565f0(c); return true;
    case 0x8565fe: fn_008565fe(c); return true;
    case 0x856607: fn_00856607(c); return true;
    case 0x856612: fn_00856612(c); return true;
    case 0x856618: fn_00856618(c); return true;
    case 0x85661b: fn_0085661b(c); return true;
    case 0x856630: fn_00856630(c); return true;
    case 0x856638: fn_00856638(c); return true;
    case 0x85663f: fn_0085663f(c); return true;
    case 0x856645: fn_00856645(c); return true;
    case 0x856648: fn_00856648(c); return true;
    case 0x856650: fn_00856650(c); return true;
    case 0x856681: fn_00856681(c); return true;
    case 0x85668b: fn_0085668b(c); return true;
    case 0x85668f: fn_0085668f(c); return true;
    case 0x856693: fn_00856693(c); return true;
    case 0x85669b: fn_0085669b(c); return true;
    case 0x8566a2: fn_008566a2(c); return true;
    case 0x8566ac: fn_008566ac(c); return true;
    case 0x8566b3: fn_008566b3(c); return true;
    case 0x8566bf: fn_008566bf(c); return true;
    case 0x8566c6: fn_008566c6(c); return true;
    case 0x8566cc: fn_008566cc(c); return true;
    case 0x8566cf: fn_008566cf(c); return true;
    case 0x8566d3: fn_008566d3(c); return true;
    case 0x8566dd: fn_008566dd(c); return true;
    case 0x8566f5: fn_008566f5(c); return true;
    case 0x856707: fn_00856707(c); return true;
    case 0x856711: fn_00856711(c); return true;
    case 0x856715: fn_00856715(c); return true;
    case 0x856719: fn_00856719(c); return true;
    case 0x856721: fn_00856721(c); return true;
    case 0x85673b: fn_0085673b(c); return true;
    case 0x856760: fn_00856760(c); return true;
    case 0x856789: fn_00856789(c); return true;
    case 0x856790: fn_00856790(c); return true;
    case 0x856799: fn_00856799(c); return true;
    case 0x8567a2: fn_008567a2(c); return true;
    case 0x8567a9: fn_008567a9(c); return true;
    case 0x8567bc: fn_008567bc(c); return true;
    case 0x8567cf: fn_008567cf(c); return true;
    case 0x8567d4: fn_008567d4(c); return true;
    case 0x8567d6: fn_008567d6(c); return true;
    case 0x8567f2: fn_008567f2(c); return true;
    case 0x8567f4: fn_008567f4(c); return true;
    case 0x8567fd: fn_008567fd(c); return true;
    case 0x856810: fn_00856810(c); return true;
    case 0x856826: fn_00856826(c); return true;
    case 0x85682d: fn_0085682d(c); return true;
    case 0x85682f: fn_0085682f(c); return true;
    case 0x856848: fn_00856848(c); return true;
    case 0x85685e: fn_0085685e(c); return true;
    case 0x856863: fn_00856863(c); return true;
    case 0x856866: fn_00856866(c); return true;
    case 0x856872: fn_00856872(c); return true;
    case 0x856888: fn_00856888(c); return true;
    case 0x8568a0: fn_008568a0(c); return true;
    case 0x8568c4: fn_008568c4(c); return true;
    case 0x8568d9: fn_008568d9(c); return true;
    case 0x8568e0: fn_008568e0(c); return true;
    case 0x8568fc: fn_008568fc(c); return true;
    case 0x8568fe: fn_008568fe(c); return true;
    case 0x856913: fn_00856913(c); return true;
    case 0x856930: fn_00856930(c); return true;
    case 0x856938: fn_00856938(c); return true;
    case 0x85693f: fn_0085693f(c); return true;
    case 0x856945: fn_00856945(c); return true;
    case 0x856948: fn_00856948(c); return true;
    case 0x856950: fn_00856950(c); return true;
    case 0x856971: fn_00856971(c); return true;
    case 0x856991: fn_00856991(c); return true;
    case 0x856999: fn_00856999(c); return true;
    case 0x85699d: fn_0085699d(c); return true;
    case 0x85699f: fn_0085699f(c); return true;
    case 0x8569ab: fn_008569ab(c); return true;
    case 0x8569b5: fn_008569b5(c); return true;
    case 0x8569b9: fn_008569b9(c); return true;
    case 0x8569c1: fn_008569c1(c); return true;
    case 0x8569e0: fn_008569e0(c); return true;
    case 0x856a16: fn_00856a16(c); return true;
    case 0x856a28: fn_00856a28(c); return true;
    case 0x856a56: fn_00856a56(c); return true;
    case 0x856a6d: fn_00856a6d(c); return true;
    case 0x856a74: fn_00856a74(c); return true;
    case 0x856a90: fn_00856a90(c); return true;
    case 0x856a98: fn_00856a98(c); return true;
    case 0x856a9d: fn_00856a9d(c); return true;
    case 0x856aa3: fn_00856aa3(c); return true;
    case 0x856ab0: fn_00856ab0(c); return true;
    case 0x856ab4: fn_00856ab4(c); return true;
    case 0x856ac1: fn_00856ac1(c); return true;
    case 0x856ac6: fn_00856ac6(c); return true;
    case 0x856ac9: fn_00856ac9(c); return true;
    case 0x856ad4: fn_00856ad4(c); return true;
    case 0x856ad8: fn_00856ad8(c); return true;
    case 0x856ae5: fn_00856ae5(c); return true;
    case 0x856ae9: fn_00856ae9(c); return true;
    case 0x856af6: fn_00856af6(c); return true;
    case 0x856afb: fn_00856afb(c); return true;
    case 0x856b05: fn_00856b05(c); return true;
    case 0x856b11: fn_00856b11(c); return true;
    case 0x856b15: fn_00856b15(c); return true;
    case 0x856b20: fn_00856b20(c); return true;
    case 0x856b49: fn_00856b49(c); return true;
    case 0x856b59: fn_00856b59(c); return true;
    case 0x856b6a: fn_00856b6a(c); return true;
    case 0x856bbe: fn_00856bbe(c); return true;
    case 0x856bc4: fn_00856bc4(c); return true;
    case 0x856bd8: fn_00856bd8(c); return true;
    case 0x856bde: fn_00856bde(c); return true;
    case 0x856bf2: fn_00856bf2(c); return true;
    case 0x856c07: fn_00856c07(c); return true;
    case 0x856c15: fn_00856c15(c); return true;
    case 0x856c1b: fn_00856c1b(c); return true;
    case 0x856c23: fn_00856c23(c); return true;
    case 0x856c37: fn_00856c37(c); return true;
    case 0x856c4c: fn_00856c4c(c); return true;
    case 0x856c5a: fn_00856c5a(c); return true;
    case 0x856c60: fn_00856c60(c); return true;
    case 0x856c68: fn_00856c68(c); return true;
    case 0x856c7b: fn_00856c7b(c); return true;
    case 0x856c90: fn_00856c90(c); return true;
    case 0x856c9e: fn_00856c9e(c); return true;
    case 0x856ca4: fn_00856ca4(c); return true;
    case 0x856cac: fn_00856cac(c); return true;
    case 0x856cc1: fn_00856cc1(c); return true;
    case 0x856cd6: fn_00856cd6(c); return true;
    case 0x856ce4: fn_00856ce4(c); return true;
    case 0x856cea: fn_00856cea(c); return true;
    case 0x856cf2: fn_00856cf2(c); return true;
    case 0x856d07: fn_00856d07(c); return true;
    case 0x856d1a: fn_00856d1a(c); return true;
    case 0x856d36: fn_00856d36(c); return true;
    case 0x856d70: fn_00856d70(c); return true;
    case 0x856d78: fn_00856d78(c); return true;
    case 0x856dcc: fn_00856dcc(c); return true;
    case 0x856dd0: fn_00856dd0(c); return true;
    case 0x856e71: fn_00856e71(c); return true;
    case 0x856e86: fn_00856e86(c); return true;
    case 0x856e90: fn_00856e90(c); return true;
    case 0x856e94: fn_00856e94(c); return true;
    case 0x856ead: fn_00856ead(c); return true;
    case 0x856eb4: fn_00856eb4(c); return true;
    case 0x856f02: fn_00856f02(c); return true;
    case 0x856f1d: fn_00856f1d(c); return true;
    case 0x856f34: fn_00856f34(c); return true;
    case 0x856f6b: fn_00856f6b(c); return true;
    case 0x856f70: fn_00856f70(c); return true;
    case 0x856f86: fn_00856f86(c); return true;
    case 0x856fd4: fn_00856fd4(c); return true;
    case 0x856fda: fn_00856fda(c); return true;
    case 0x856fe7: fn_00856fe7(c); return true;
    case 0x856fec: fn_00856fec(c); return true;
    case 0x857004: fn_00857004(c); return true;
    case 0x85700a: fn_0085700a(c); return true;
    case 0x85701e: fn_0085701e(c); return true;
    case 0x857033: fn_00857033(c); return true;
    case 0x857041: fn_00857041(c); return true;
    case 0x857047: fn_00857047(c); return true;
    case 0x85704f: fn_0085704f(c); return true;
    case 0x857063: fn_00857063(c); return true;
    case 0x857078: fn_00857078(c); return true;
    case 0x857086: fn_00857086(c); return true;
    case 0x85708c: fn_0085708c(c); return true;
    case 0x857094: fn_00857094(c); return true;
    case 0x8570a7: fn_008570a7(c); return true;
    case 0x8570bc: fn_008570bc(c); return true;
    case 0x8570ca: fn_008570ca(c); return true;
    case 0x8570d0: fn_008570d0(c); return true;
    case 0x8570d8: fn_008570d8(c); return true;
    case 0x8570ed: fn_008570ed(c); return true;
    case 0x857102: fn_00857102(c); return true;
    case 0x857110: fn_00857110(c); return true;
    case 0x857116: fn_00857116(c); return true;
    case 0x85711e: fn_0085711e(c); return true;
    case 0x857133: fn_00857133(c); return true;
    case 0x85714c: fn_0085714c(c); return true;
    case 0x857151: fn_00857151(c); return true;
    case 0x85716f: fn_0085716f(c); return true;
    case 0x857184: fn_00857184(c); return true;
    case 0x8571c0: fn_008571c0(c); return true;
    case 0x85722f: fn_0085722f(c); return true;
    case 0x857243: fn_00857243(c); return true;
    case 0x857256: fn_00857256(c); return true;
    case 0x857260: fn_00857260(c); return true;
    case 0x85727c: fn_0085727c(c); return true;
    case 0x857280: fn_00857280(c); return true;
    case 0x857286: fn_00857286(c); return true;
    case 0x8572c7: fn_008572c7(c); return true;
    case 0x8572cc: fn_008572cc(c); return true;
    case 0x8572d1: fn_008572d1(c); return true;
    case 0x8572e0: fn_008572e0(c); return true;
    case 0x85732c: fn_0085732c(c); return true;
    case 0x857333: fn_00857333(c); return true;
    case 0x85734c: fn_0085734c(c); return true;
    case 0x857351: fn_00857351(c); return true;
    case 0x857356: fn_00857356(c); return true;
    case 0x85735b: fn_0085735b(c); return true;
    case 0x85735e: fn_0085735e(c); return true;
    case 0x857369: fn_00857369(c); return true;
    case 0x85737c: fn_0085737c(c); return true;
    case 0x8573b4: fn_008573b4(c); return true;
    case 0x8573b6: fn_008573b6(c); return true;
    case 0x8573b8: fn_008573b8(c); return true;
    case 0x8573d9: fn_008573d9(c); return true;
    case 0x8573dd: fn_008573dd(c); return true;
    case 0x8573e9: fn_008573e9(c); return true;
    case 0x8573f0: fn_008573f0(c); return true;
    case 0x8573fe: fn_008573fe(c); return true;
    case 0x85740c: fn_0085740c(c); return true;
    case 0x857414: fn_00857414(c); return true;
    case 0x85741e: fn_0085741e(c); return true;
    case 0x857422: fn_00857422(c); return true;
    case 0x857426: fn_00857426(c); return true;
    case 0x85742e: fn_0085742e(c); return true;
    case 0x857438: fn_00857438(c); return true;
    case 0x857452: fn_00857452(c); return true;
    case 0x857459: fn_00857459(c); return true;
    case 0x85746f: fn_0085746f(c); return true;
    case 0x857471: fn_00857471(c); return true;
    case 0x8574a8: fn_008574a8(c); return true;
    case 0x8574bd: fn_008574bd(c); return true;
    case 0x8574c4: fn_008574c4(c); return true;
    case 0x8574da: fn_008574da(c); return true;
    case 0x8574dc: fn_008574dc(c); return true;
    case 0x857518: fn_00857518(c); return true;
    case 0x857553: fn_00857553(c); return true;
    case 0x85755e: fn_0085755e(c); return true;
    case 0x857572: fn_00857572(c); return true;
    case 0x857589: fn_00857589(c); return true;
    case 0x857591: fn_00857591(c); return true;
    case 0x857595: fn_00857595(c); return true;
    case 0x85759f: fn_0085759f(c); return true;
    case 0x8575a3: fn_008575a3(c); return true;
    case 0x8575ab: fn_008575ab(c); return true;
    case 0x8575b5: fn_008575b5(c); return true;
    case 0x8575bf: fn_008575bf(c); return true;
    case 0x8575cf: fn_008575cf(c); return true;
    case 0x8575d3: fn_008575d3(c); return true;
    case 0x8575dd: fn_008575dd(c); return true;
    case 0x8575e1: fn_008575e1(c); return true;
    case 0x8575e5: fn_008575e5(c); return true;
    case 0x8575ed: fn_008575ed(c); return true;
    case 0x8575f8: fn_008575f8(c); return true;
    case 0x857602: fn_00857602(c); return true;
    case 0x857617: fn_00857617(c); return true;
    case 0x85761b: fn_0085761b(c); return true;
    case 0x857625: fn_00857625(c); return true;
    case 0x857629: fn_00857629(c); return true;
    case 0x85762d: fn_0085762d(c); return true;
    case 0x857636: fn_00857636(c); return true;
    case 0x857641: fn_00857641(c); return true;
    case 0x85764b: fn_0085764b(c); return true;
    case 0x857656: fn_00857656(c); return true;
    case 0x85765a: fn_0085765a(c); return true;
    case 0x857664: fn_00857664(c); return true;
    case 0x857668: fn_00857668(c); return true;
    case 0x85766c: fn_0085766c(c); return true;
    case 0x857674: fn_00857674(c); return true;
    case 0x857681: fn_00857681(c); return true;
    case 0x85768c: fn_0085768c(c); return true;
    case 0x857690: fn_00857690(c); return true;
    case 0x85769a: fn_0085769a(c); return true;
    case 0x85769e: fn_0085769e(c); return true;
    case 0x8576a2: fn_008576a2(c); return true;
    case 0x8576aa: fn_008576aa(c); return true;
    case 0x8576b7: fn_008576b7(c); return true;
    case 0x8576c2: fn_008576c2(c); return true;
    case 0x8576c6: fn_008576c6(c); return true;
    case 0x8576d0: fn_008576d0(c); return true;
    case 0x8576d4: fn_008576d4(c); return true;
    case 0x8576d8: fn_008576d8(c); return true;
    case 0x8576e0: fn_008576e0(c); return true;
    case 0x8576e7: fn_008576e7(c); return true;
    case 0x8576f1: fn_008576f1(c); return true;
    case 0x857719: fn_00857719(c); return true;
    case 0x857720: fn_00857720(c); return true;
    case 0x857724: fn_00857724(c); return true;
    case 0x85772b: fn_0085772b(c); return true;
    case 0x857732: fn_00857732(c); return true;
    case 0x857734: fn_00857734(c); return true;
    case 0x857740: fn_00857740(c); return true;
    case 0x857744: fn_00857744(c); return true;
    case 0x857757: fn_00857757(c); return true;
    case 0x857765: fn_00857765(c); return true;
    case 0x857775: fn_00857775(c); return true;
    case 0x85777f: fn_0085777f(c); return true;
    case 0x857783: fn_00857783(c); return true;
    case 0x85778b: fn_0085778b(c); return true;
    case 0x85778d: fn_0085778d(c); return true;
    case 0x857791: fn_00857791(c); return true;
    case 0x857795: fn_00857795(c); return true;
    case 0x857799: fn_00857799(c); return true;
    case 0x8577b5: fn_008577b5(c); return true;
    case 0x8577c1: fn_008577c1(c); return true;
    case 0x8577cc: fn_008577cc(c); return true;
    case 0x8577cf: fn_008577cf(c); return true;
    case 0x8577db: fn_008577db(c); return true;
    case 0x8577e5: fn_008577e5(c); return true;
    case 0x8577e9: fn_008577e9(c); return true;
    case 0x8577f1: fn_008577f1(c); return true;
    case 0x857808: fn_00857808(c); return true;
    case 0x85780a: fn_0085780a(c); return true;
    case 0x857824: fn_00857824(c); return true;
    case 0x857950: fn_00857950(c); return true;
    case 0x857971: fn_00857971(c); return true;
    case 0x8579a0: fn_008579a0(c); return true;
    case 0x8579c1: fn_008579c1(c); return true;
    case 0x8579f0: fn_008579f0(c); return true;
    case 0x8579f8: fn_008579f8(c); return true;
    case 0x8579ff: fn_008579ff(c); return true;
    case 0x857a05: fn_00857a05(c); return true;
    case 0x857a08: fn_00857a08(c); return true;
    case 0x857a10: fn_00857a10(c); return true;
    case 0x857a18: fn_00857a18(c); return true;
    case 0x857a1f: fn_00857a1f(c); return true;
    case 0x857a25: fn_00857a25(c); return true;
    case 0x857a28: fn_00857a28(c); return true;
    case 0x857a30: fn_00857a30(c); return true;
    case 0x857a40: fn_00857a40(c); return true;
    case 0x857a46: fn_00857a46(c); return true;
    case 0x857a4c: fn_00857a4c(c); return true;
    case 0x857a51: fn_00857a51(c); return true;
    case 0x857a53: fn_00857a53(c); return true;
    case 0x857a6d: fn_00857a6d(c); return true;
    case 0x857a75: fn_00857a75(c); return true;
    case 0x857a80: fn_00857a80(c); return true;
    case 0x857a99: fn_00857a99(c); return true;
    case 0x857aa5: fn_00857aa5(c); return true;
    case 0x857aac: fn_00857aac(c); return true;
    case 0x857ab0: fn_00857ab0(c); return true;
    case 0x857abe: fn_00857abe(c); return true;
    case 0x857ac2: fn_00857ac2(c); return true;
    case 0x857ac4: fn_00857ac4(c); return true;
    case 0x857ac9: fn_00857ac9(c); return true;
    case 0x857acd: fn_00857acd(c); return true;
    case 0x857ad4: fn_00857ad4(c); return true;
    case 0x857ae4: fn_00857ae4(c); return true;
    case 0x857aec: fn_00857aec(c); return true;
    case 0x857af0: fn_00857af0(c); return true;
    case 0x857afd: fn_00857afd(c); return true;
    case 0x857b04: fn_00857b04(c); return true;
    case 0x857b0a: fn_00857b0a(c); return true;
    case 0x857b18: fn_00857b18(c); return true;
    case 0x857b1c: fn_00857b1c(c); return true;
    case 0x857b26: fn_00857b26(c); return true;
    case 0x857b34: fn_00857b34(c); return true;
    case 0x857b38: fn_00857b38(c); return true;
    case 0x857b3a: fn_00857b3a(c); return true;
    case 0x857b42: fn_00857b42(c); return true;
    case 0x857b4c: fn_00857b4c(c); return true;
    case 0x857b58: fn_00857b58(c); return true;
    case 0x857b5b: fn_00857b5b(c); return true;
    case 0x857b60: fn_00857b60(c); return true;
    case 0x857b90: fn_00857b90(c); return true;
    case 0x857ba0: fn_00857ba0(c); return true;
    case 0x857ba6: fn_00857ba6(c); return true;
    case 0x857bb0: fn_00857bb0(c); return true;
    case 0x857bb5: fn_00857bb5(c); return true;
    case 0x857bb7: fn_00857bb7(c); return true;
    case 0x857bcd: fn_00857bcd(c); return true;
    case 0x857bd1: fn_00857bd1(c); return true;
    case 0x857bea: fn_00857bea(c); return true;
    case 0x857bf2: fn_00857bf2(c); return true;
    case 0x857bf9: fn_00857bf9(c); return true;
    case 0x857bff: fn_00857bff(c); return true;
    case 0x857c02: fn_00857c02(c); return true;
    case 0x857c0a: fn_00857c0a(c); return true;
    case 0x857c14: fn_00857c14(c); return true;
    case 0x857c2d: fn_00857c2d(c); return true;
    case 0x857c40: fn_00857c40(c); return true;
    case 0x857c60: fn_00857c60(c); return true;
    case 0x857c6e: fn_00857c6e(c); return true;
    case 0x857c74: fn_00857c74(c); return true;
    case 0x857c7d: fn_00857c7d(c); return true;
    case 0x857c82: fn_00857c82(c); return true;
    case 0x857c84: fn_00857c84(c); return true;
    case 0x857ca4: fn_00857ca4(c); return true;
    case 0x857cac: fn_00857cac(c); return true;
    case 0x857cb0: fn_00857cb0(c); return true;
    case 0x857cc9: fn_00857cc9(c); return true;
    case 0x857cd5: fn_00857cd5(c); return true;
    case 0x857cdc: fn_00857cdc(c); return true;
    case 0x857ce2: fn_00857ce2(c); return true;
    case 0x857ce6: fn_00857ce6(c); return true;
    case 0x857cea: fn_00857cea(c); return true;
    case 0x857cf2: fn_00857cf2(c); return true;
    case 0x857cf5: fn_00857cf5(c); return true;
    case 0x857cfe: fn_00857cfe(c); return true;
    case 0x857d0b: fn_00857d0b(c); return true;
    case 0x857d11: fn_00857d11(c); return true;
    case 0x857d15: fn_00857d15(c); return true;
    case 0x857d19: fn_00857d19(c); return true;
    case 0x857d21: fn_00857d21(c); return true;
    case 0x857d24: fn_00857d24(c); return true;
    case 0x857d2b: fn_00857d2b(c); return true;
    case 0x857d31: fn_00857d31(c); return true;
    case 0x857d35: fn_00857d35(c); return true;
    case 0x857d39: fn_00857d39(c); return true;
    case 0x857d41: fn_00857d41(c); return true;
    case 0x857d44: fn_00857d44(c); return true;
    case 0x857d4b: fn_00857d4b(c); return true;
    case 0x857d51: fn_00857d51(c); return true;
    case 0x857d55: fn_00857d55(c); return true;
    case 0x857d59: fn_00857d59(c); return true;
    case 0x857d61: fn_00857d61(c); return true;
    case 0x857d64: fn_00857d64(c); return true;
    case 0x857d6b: fn_00857d6b(c); return true;
    case 0x857d71: fn_00857d71(c); return true;
    case 0x857d75: fn_00857d75(c); return true;
    case 0x857d79: fn_00857d79(c); return true;
    case 0x857d81: fn_00857d81(c); return true;
    case 0x857d84: fn_00857d84(c); return true;
    case 0x857d8e: fn_00857d8e(c); return true;
    case 0x857d8f: fn_00857d8f(c); return true;
    case 0x857d99: fn_00857d99(c); return true;
    case 0x857da5: fn_00857da5(c); return true;
    case 0x857dab: fn_00857dab(c); return true;
    case 0x857daf: fn_00857daf(c); return true;
    default: return false;
    }
}
