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
__attribute__((noinline)) void fn_004844a8(X86 *RECOMP_CTX c) {
    {   /* 004844a8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4844a8u; recomp_jump(c, 0x4844aau); return;
}
__attribute__((noinline)) void fn_004844aa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 004844aa MOV EDX,dword ptr [EDI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 004844ad MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 004844b0 MOV dword ptr [EDI + 0x4],EAX */
    c->eip = 0x4844b0u; recomp_jump(c, 0x4844b3u); return;
}
__attribute__((noinline)) void fn_004844b3(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 004844b3 MOV dword ptr [EDI],ESI */
    c->eip = 0x4844b3u; recomp_jump(c, 0x4844b5u); return;
}
__attribute__((noinline)) void fn_004844b5(X86 *RECOMP_CTX c) {
    {   /* 004844b5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004844b7 MOV ECX,ESI */
    {   /* 004844b9 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x4844beu);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x4844b9u; recomp_jump(c, 0x4844beu); return;
}
__attribute__((noinline)) void fn_004844be(X86 *RECOMP_CTX c) {
    {   /* 004844be TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4844c0u; recomp_jump(c, 0x484546u); return; }  /* 004844c0 JE 0x484546 */
    c->eip = 0x4844c0u; recomp_jump(c, 0x4844c6u); return;
}
__attribute__((noinline)) void fn_004844c6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004844c6 MOV ECX,ESI */
    {   /* 004844c8 CALL 0x41d410 */
        c->r[4] -= 4; wr32(c->r[4], 0x4844cdu);
        recomp_call(c, 0x41d410u);
    }
    c->eip = 0x4844c8u; recomp_jump(c, 0x4844cdu); return;
}
__attribute__((noinline)) void fn_004844cd(X86 *RECOMP_CTX c) {
    {   /* 004844cd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4844cfu; recomp_jump(c, 0x484546u); return; }  /* 004844cf JNE 0x484546 */
    c->eip = 0x4844cfu; recomp_jump(c, 0x4844d1u); return;
}
__attribute__((noinline)) void fn_004844d1(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 004844d1 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 004844d5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004844d6 MOV ECX,ESI */
    {   /* 004844d8 CALL 0x41dab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4844ddu);
        recomp_call(c, 0x41dab0u);
    }
    c->eip = 0x4844d8u; recomp_jump(c, 0x4844ddu); return;
}
__attribute__((noinline)) void fn_004844dd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004844dd MOV ECX,ESI */
    {   /* 004844df CALL 0x41d410 */
        c->r[4] -= 4; wr32(c->r[4], 0x4844e4u);
        recomp_call(c, 0x41d410u);
    }
    c->eip = 0x4844dfu; recomp_jump(c, 0x4844e4u); return;
}
__attribute__((noinline)) void fn_004844e4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004844e4 MOV ECX,EAX */
    {   /* 004844e6 CALL 0x4f1dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4844ebu);
        recomp_call(c, 0x4f1dc0u);
    }
    c->eip = 0x4844e6u; recomp_jump(c, 0x4844ebu); return;
}
__attribute__((noinline)) void fn_004844eb(X86 *RECOMP_CTX c) {
    {   /* 004844eb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004844ec MOV ECX,ESI */
    {   /* 004844ee CALL 0x41db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x4844f3u);
        recomp_call(c, 0x41db40u);
    }
    c->eip = 0x4844eeu; recomp_jump(c, 0x4844f3u); return;
}
__attribute__((noinline)) void fn_004844f3(X86 *RECOMP_CTX c) {
    {   /* 004844f3 PUSH 0x58 */
        uint32_t v_ = 0x58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004844f5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4844fau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4844f5u; recomp_jump(c, 0x4844fau); return;
}
__attribute__((noinline)) void fn_004844fa(X86 *RECOMP_CTX c) {
    {   /* 004844fa ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 004844fd MOV dword ptr [ESP + 0x28],EAX */
    {   /* 00484501 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x7u));  /* 00484503 MOV dword ptr [ESP + 0x34],0x7 */
    if (c->eflags_zf) { c->eip = 0x48450bu; recomp_jump(c, 0x484518u); return; }  /* 0048450b JE 0x484518 */
    c->eip = 0x48450bu; recomp_jump(c, 0x48450du); return;
}
__attribute__((noinline)) void fn_0048450d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0048450d MOV ECX,EAX */
    {   /* 0048450f CALL 0x4d4320 */
        c->r[4] -= 4; wr32(c->r[4], 0x484514u);
        recomp_call(c, 0x4d4320u);
    }
    c->eip = 0x48450fu; recomp_jump(c, 0x484514u); return;
}
__attribute__((noinline)) void fn_00484514(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00484514 MOV EDI,EAX */
    c->eip = 0x484516u; recomp_jump(c, 0x48451au); return;  /* 00484516 JMP 0x48451a */
}
__attribute__((noinline)) void fn_00484518(X86 *RECOMP_CTX c) {
    {   /* 00484518 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484518u; recomp_jump(c, 0x48451au); return;
}
__attribute__((noinline)) void fn_0048451a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0048451a MOV ECX,EDI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0048451c MOV dword ptr [ESP + 0x34],EBX */
    {   /* 00484520 CALL 0x4659d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484525u);
        recomp_call(c, 0x4659d0u);
    }
    c->eip = 0x484520u; recomp_jump(c, 0x484525u); return;
}
__attribute__((noinline)) void fn_00484525(X86 *RECOMP_CTX c) {
    {   /* 00484525 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484527 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00484529 MOV ECX,ESI */
    {   /* 0048452b CALL 0x41d430 */
        c->r[4] -= 4; wr32(c->r[4], 0x484530u);
        recomp_call(c, 0x41d430u);
    }
    c->eip = 0x48452bu; recomp_jump(c, 0x484530u); return;
}
__attribute__((noinline)) void fn_00484530(X86 *RECOMP_CTX c) {
    {   /* 00484530 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484531 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00484532 MOV ECX,EBP */
    {   /* 00484534 CALL 0x4f1e00 */
        c->r[4] -= 4; wr32(c->r[4], 0x484539u);
        recomp_call(c, 0x4f1e00u);
    }
    c->eip = 0x484534u; recomp_jump(c, 0x484539u); return;
}
__attribute__((noinline)) void fn_00484539(X86 *RECOMP_CTX c) {
    {   /* 00484539 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48453bu; recomp_jump(c, 0x484546u); return; }  /* 0048453b JE 0x484546 */
    c->eip = 0x48453bu; recomp_jump(c, 0x48453du); return;
}
__attribute__((noinline)) void fn_0048453d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0048453d MOV EAX,dword ptr [EDI] */
    {   /* 0048453f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00484541 MOV ECX,EDI */
    {   /* 00484543 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x484546u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x484543u; recomp_jump(c, 0x484546u); return;
}
__attribute__((noinline)) void fn_00484546(X86 *RECOMP_CTX c) {
    {   /* 00484546 DEC dword ptr [ESP + 0x20] */
        uint32_t ad_ = (c->r[4] + 0x20u);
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
    if (!c->eflags_zf) { c->eip = 0x48454au; recomp_jump(c, 0x484450u); return; }  /* 0048454a JNE 0x484450 */
    c->eip = 0x48454au; recomp_jump(c, 0x484550u); return;
}
__attribute__((noinline)) void fn_00484550(X86 *RECOMP_CTX c) {
    c->eip = 0x484550u; recomp_jump(c, 0x4845c5u); return;  /* 00484550 JMP 0x4845c5 */
}
__attribute__((noinline)) void fn_00484552(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00484552 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[5] = rd32(c->r[1]);  /* 00484556 MOV EBP,dword ptr [ECX] */
    {   /* 00484558 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48455au; recomp_jump(c, 0x4845c5u); return; }  /* 0048455a JE 0x4845c5 */
    c->eip = 0x48455au; recomp_jump(c, 0x48455cu); return;
}
__attribute__((noinline)) void fn_0048455c(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0048455c MOV EBX,dword ptr [ESP + 0x14] */
    c->eip = 0x48455cu; recomp_jump(c, 0x484560u); return;
}
__attribute__((noinline)) void fn_00484560(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 00484560 MOV EDI,dword ptr [EBP] */
    {   /* 00484563 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484565u; recomp_jump(c, 0x4845c5u); return; }  /* 00484565 JE 0x4845c5 */
    c->eip = 0x484565u; recomp_jump(c, 0x484567u); return;
}
__attribute__((noinline)) void fn_00484567(X86 *RECOMP_CTX c) {
    {   /* 00484567 PUSH 0x58 */
        uint32_t v_ = 0x58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484569 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48456eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x484569u; recomp_jump(c, 0x48456eu); return;
}
__attribute__((noinline)) void fn_0048456e(X86 *RECOMP_CTX c) {
    {   /* 0048456e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 00484571 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 00484575 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x8u));  /* 00484577 MOV dword ptr [ESP + 0x34],0x8 */
    if (c->eflags_zf) { c->eip = 0x48457fu; recomp_jump(c, 0x48458cu); return; }  /* 0048457f JE 0x48458c */
    c->eip = 0x48457fu; recomp_jump(c, 0x484581u); return;
}
__attribute__((noinline)) void fn_00484581(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00484581 MOV ECX,EAX */
    {   /* 00484583 CALL 0x4d4320 */
        c->r[4] -= 4; wr32(c->r[4], 0x484588u);
        recomp_call(c, 0x4d4320u);
    }
    c->eip = 0x484583u; recomp_jump(c, 0x484588u); return;
}
__attribute__((noinline)) void fn_00484588(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00484588 MOV ESI,EAX */
    c->eip = 0x48458au; recomp_jump(c, 0x48458eu); return;  /* 0048458a JMP 0x48458e */
}
__attribute__((noinline)) void fn_0048458c(X86 *RECOMP_CTX c) {
    {   /* 0048458c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x48458cu; recomp_jump(c, 0x48458eu); return;
}
__attribute__((noinline)) void fn_0048458e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0048458e MOV ECX,ESI */
    wr32((c->r[4] + 0x34u), (uint32_t)(0xffffffffu));  /* 00484590 MOV dword ptr [ESP + 0x34],0xffffffff */
    {   /* 00484598 CALL 0x4659d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48459du);
        recomp_call(c, 0x4659d0u);
    }
    c->eip = 0x484598u; recomp_jump(c, 0x48459du); return;
}
__attribute__((noinline)) void fn_0048459d(X86 *RECOMP_CTX c) {
    {   /* 0048459d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048459f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004845a1 MOV ECX,EDI */
    {   /* 004845a3 CALL 0x41d430 */
        c->r[4] -= 4; wr32(c->r[4], 0x4845a8u);
        recomp_call(c, 0x41d430u);
    }
    c->eip = 0x4845a3u; recomp_jump(c, 0x4845a8u); return;
}
__attribute__((noinline)) void fn_004845a8(X86 *RECOMP_CTX c) {
    {   /* 004845a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004845a9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004845aa MOV ECX,EBX */
    {   /* 004845ac CALL 0x4f1e00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4845b1u);
        recomp_call(c, 0x4f1e00u);
    }
    c->eip = 0x4845acu; recomp_jump(c, 0x4845b1u); return;
}
__attribute__((noinline)) void fn_004845b1(X86 *RECOMP_CTX c) {
    {   /* 004845b1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4845b3u; recomp_jump(c, 0x4845beu); return; }  /* 004845b3 JE 0x4845be */
    c->eip = 0x4845b3u; recomp_jump(c, 0x4845b5u); return;
}
__attribute__((noinline)) void fn_004845b5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004845b5 MOV EDX,dword ptr [ESI] */
    {   /* 004845b7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004845b9 MOV ECX,ESI */
    {   /* 004845bb CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x4845beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4845bbu; recomp_jump(c, 0x4845beu); return;
}
__attribute__((noinline)) void fn_004845be(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 004845be MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 004845c1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4845c3u; recomp_jump(c, 0x484560u); return; }  /* 004845c3 JNE 0x484560 */
    c->eip = 0x4845c3u; recomp_jump(c, 0x4845c5u); return;
}
__attribute__((noinline)) void fn_004845c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 004845c5 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004845c9 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004845cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 004845ce MOV dword ptr [ESP + 0x24],EAX */
    if (!c->eflags_zf) { c->eip = 0x4845d2u; recomp_jump(c, 0x4842cdu); return; }  /* 004845d2 JNE 0x4842cd */
    c->eip = 0x4845d2u; recomp_jump(c, 0x4845d8u); return;
}
__attribute__((noinline)) void fn_004845d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 004845d8 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 004845dc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004845dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004845de POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004845df POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004845e0 MOV dword ptr FS:[0x0],ECX */
    {   /* 004845e7 ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004845ea RET */
}
__attribute__((noinline)) void fn_004845f0(X86 *RECOMP_CTX c) {
    {   /* 004845f0 SUB ESP,0x1c */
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
    {   /* 004845f3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004845f4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004845f5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 004845f6 MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 004845fa TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004845fc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004845fd MOV EDI,ECX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 004845ff MOV dword ptr [ESP + 0x28],EDI */
    if (c->eflags_zf) { c->eip = 0x484603u; recomp_jump(c, 0x484655u); return; }  /* 00484603 JE 0x484655 */
    c->eip = 0x484603u; recomp_jump(c, 0x484605u); return;
}
__attribute__((noinline)) void fn_00484605(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00484605 MOV ECX,ESI */
    {   /* 00484607 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48460cu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x484607u; recomp_jump(c, 0x48460cu); return;
}
__attribute__((noinline)) void fn_0048460c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 0048460c MOV EDI,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0048460e MOV ECX,EDI */
    {   /* 00484610 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00484612 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 00484614 MOV dword ptr [ESP + 0x14],EDI */
    if (c->eflags_zf) { c->eip = 0x484618u; recomp_jump(c, 0x48462du); return; }  /* 00484618 JE 0x48462d */
    c->eip = 0x484618u; recomp_jump(c, 0x48461au); return;
}
__attribute__((noinline)) void fn_0048461a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0048461a LEA EBX,dword ptr [EBX] */
    c->eip = 0x48461au; recomp_jump(c, 0x484620u); return;
}
__attribute__((noinline)) void fn_00484620(X86 *RECOMP_CTX c) {
    {   /* 00484620 CMP dword ptr [ECX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x484623u; recomp_jump(c, 0x484626u); return; }  /* 00484623 JE 0x484626 */
    c->eip = 0x484623u; recomp_jump(c, 0x484625u); return;
}
__attribute__((noinline)) void fn_00484625(X86 *RECOMP_CTX c) {
    {   /* 00484625 INC EDX */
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
    c->eip = 0x484625u; recomp_jump(c, 0x484626u); return;
}
__attribute__((noinline)) void fn_00484626(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 00484626 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 00484629 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48462bu; recomp_jump(c, 0x484620u); return; }  /* 0048462b JNE 0x484620 */
    c->eip = 0x48462bu; recomp_jump(c, 0x48462du); return;
}
__attribute__((noinline)) void fn_0048462d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0048462d MOV dword ptr [ESP + 0x18],EDX */
    c->r[1] = c->r[7];  /* 00484631 MOV ECX,EDI */
    {   /* 00484633 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00484635 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484637u; recomp_jump(c, 0x48464du); return; }  /* 00484637 JE 0x48464d */
    c->eip = 0x484637u; recomp_jump(c, 0x484639u); return;
}
__attribute__((noinline)) void fn_00484639(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00484639 LEA ESP,dword ptr [ESP] */
    c->eip = 0x484639u; recomp_jump(c, 0x484640u); return;
}
__attribute__((noinline)) void fn_00484640(X86 *RECOMP_CTX c) {
    {   /* 00484640 CMP dword ptr [ECX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x484643u; recomp_jump(c, 0x484646u); return; }  /* 00484643 JE 0x484646 */
    c->eip = 0x484643u; recomp_jump(c, 0x484645u); return;
}
__attribute__((noinline)) void fn_00484645(X86 *RECOMP_CTX c) {
    {   /* 00484645 INC EDX */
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
    c->eip = 0x484645u; recomp_jump(c, 0x484646u); return;
}
__attribute__((noinline)) void fn_00484646(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 00484646 MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 00484649 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48464bu; recomp_jump(c, 0x484640u); return; }  /* 0048464b JNE 0x484640 */
    c->eip = 0x48464bu; recomp_jump(c, 0x48464du); return;
}
__attribute__((noinline)) void fn_0048464d(X86 *RECOMP_CTX c) {
    {   /* 0048464d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0048464f MOV dword ptr [ESP + 0x1c],EDX */
    if (!c->eflags_zf) { c->eip = 0x484653u; recomp_jump(c, 0x484661u); return; }  /* 00484653 JNE 0x484661 */
    c->eip = 0x484653u; recomp_jump(c, 0x484655u); return;
}
__attribute__((noinline)) void fn_00484655(X86 *RECOMP_CTX c) {
    {   /* 00484655 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00484657 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00484658 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00484659 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0048465a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0048465b ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0048465e RET 0x4 */
}
__attribute__((noinline)) void fn_00484661(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8588u);  /* 00484661 MOV ECX,dword ptr [0xad8588] */
    c->r[2] = rd32(c->r[1]);  /* 00484667 MOV EDX,dword ptr [ECX] */
    {   /* 00484669 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x17u), (uint8_t)(0x0u));  /* 0048466a MOV byte ptr [ESP + 0x17],0x0 */
    {   /* 0048466f CALL dword ptr [EDX + 0x194] */
        uint32_t t_ = rd32((c->r[2] + 0x194u));
        c->r[4] -= 4; wr32(c->r[4], 0x484675u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x48466fu; recomp_jump(c, 0x484675u); return;
}
__attribute__((noinline)) void fn_00484675(X86 *RECOMP_CTX c) {
    {   /* 00484675 ADD ESI,0x2c */
        uint32_t a_ = c->r[6], b_ = 0x2cu;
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
    c->r[1] = rd32(c->r[6]);  /* 00484678 MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0048467a MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0048467d SUB ESP,0xc */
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
    c->r[0] = c->r[4];  /* 00484680 MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00484682 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 00484684 MOV ECX,dword ptr [ESI + 0x8] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00484687 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0048468a MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = rd32(0xad8588u);  /* 0048468d MOV ECX,dword ptr [0xad8588] */
    {   /* 00484693 CALL 0x4cee00 */
        c->r[4] -= 4; wr32(c->r[4], 0x484698u);
        recomp_call(c, 0x4cee00u);
    }
    c->eip = 0x484693u; recomp_jump(c, 0x484698u); return;
}
__attribute__((noinline)) void fn_00484698(X86 *RECOMP_CTX c) {
    {   /* 00484698 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48469au; recomp_jump(c, 0x484828u); return; }  /* 0048469a JE 0x484828 */
    c->eip = 0x48469au; recomp_jump(c, 0x4846a0u); return;
}
__attribute__((noinline)) void fn_004846a0(X86 *RECOMP_CTX c) {
    c->eip = 0x4846a0u; recomp_jump(c, 0x4846a6u); return;  /* 004846a0 JMP 0x4846a6 */
}
__attribute__((noinline)) void fn_004846a2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 004846a2 MOV EDI,dword ptr [ESP + 0x14] */
    c->eip = 0x4846a2u; recomp_jump(c, 0x4846a6u); return;
}
__attribute__((noinline)) void fn_004846a6(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[7]);  /* 004846a6 MOV EBP,dword ptr [EDI] */
    {   /* 004846a8 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 004846aa MOV EAX,dword ptr [EDI + 0x4] */
    if (c->eflags_zf) { c->eip = 0x4846adu; recomp_jump(c, 0x484828u); return; }  /* 004846ad JE 0x484828 */
    c->eip = 0x4846adu; recomp_jump(c, 0x4846b3u); return;
}
__attribute__((noinline)) void fn_004846b3(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[5]);  /* 004846b3 MOV EBX,dword ptr [EBP] */
    {   /* 004846b6 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[3];  /* 004846b8 MOV EAX,EBX */
    {   /* 004846ba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 004846bc MOV dword ptr [ESP + 0x24],ECX */
    if (c->eflags_zf) { c->eip = 0x4846c0u; recomp_jump(c, 0x4846d3u); return; }  /* 004846c0 JE 0x4846d3 */
    c->eip = 0x4846c0u; recomp_jump(c, 0x4846c2u); return;
}
__attribute__((noinline)) void fn_004846c2(X86 *RECOMP_CTX c) {
    {   /* 004846c2 CMP dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x4846c5u; recomp_jump(c, 0x4846c8u); return; }  /* 004846c5 JE 0x4846c8 */
    c->eip = 0x4846c5u; recomp_jump(c, 0x4846c7u); return;
}
__attribute__((noinline)) void fn_004846c7(X86 *RECOMP_CTX c) {
    {   /* 004846c7 INC ECX */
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
    c->eip = 0x4846c7u; recomp_jump(c, 0x4846c8u); return;
}
__attribute__((noinline)) void fn_004846c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004846c8 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004846cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4846cdu; recomp_jump(c, 0x4846c2u); return; }  /* 004846cd JNE 0x4846c2 */
    c->eip = 0x4846cdu; recomp_jump(c, 0x4846cfu); return;
}
__attribute__((noinline)) void fn_004846cf(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 004846cf MOV dword ptr [ESP + 0x24],ECX */
    c->eip = 0x4846cfu; recomp_jump(c, 0x4846d3u); return;
}
__attribute__((noinline)) void fn_004846d3(X86 *RECOMP_CTX c) {
    {   /* 004846d3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 004846d5 MOV dword ptr [ESP + 0x20],0x0 */
    if (c->eflags_zf) { c->eip = 0x4846ddu; recomp_jump(c, 0x4847e5u); return; }  /* 004846dd JE 0x4847e5 */
    c->eip = 0x4846ddu; recomp_jump(c, 0x4846e3u); return;
}
__attribute__((noinline)) void fn_004846e3(X86 *RECOMP_CTX c) {
    c->eip = 0x4846e3u; recomp_jump(c, 0x4846f0u); return;  /* 004846e3 JMP 0x4846f0 */
}
__attribute__((noinline)) void fn_004846e5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 004846e5 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[4] = c->r[4];  /* 004846e9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x4846e9u; recomp_jump(c, 0x4846f0u); return;
}
__attribute__((noinline)) void fn_004846f0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 004846f0 MOV ESI,dword ptr [EBX] */
    {   /* 004846f2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4846f4u; recomp_jump(c, 0x4847e5u); return; }  /* 004846f4 JE 0x4847e5 */
    c->eip = 0x4846f4u; recomp_jump(c, 0x4846fau); return;
}
__attribute__((noinline)) void fn_004846fa(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004846fa MOV ECX,ESI */
    {   /* 004846fc CALL 0x41d410 */
        c->r[4] -= 4; wr32(c->r[4], 0x484701u);
        recomp_call(c, 0x41d410u);
    }
    c->eip = 0x4846fcu; recomp_jump(c, 0x484701u); return;
}
__attribute__((noinline)) void fn_00484701(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00484701 MOV EDI,EAX */
    {   /* 00484703 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484705u; recomp_jump(c, 0x4847d6u); return; }  /* 00484705 JE 0x4847d6 */
    c->eip = 0x484705u; recomp_jump(c, 0x48470bu); return;
}
__attribute__((noinline)) void fn_0048470b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 0048470b MOV EDX,dword ptr [EDI + 0x8] */
    c->r[2] = shr32_f(c, c->r[2], 0x3u);  /* 0048470e SHR EDX,0x3 */
    {   /* 00484711 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484714u; recomp_jump(c, 0x4847d6u); return; }  /* 00484714 JE 0x4847d6 */
    c->eip = 0x484714u; recomp_jump(c, 0x48471au); return;
}
__attribute__((noinline)) void fn_0048471a(X86 *RECOMP_CTX c) {
    {   /* 0048471a CMP byte ptr [EDI + 0x4],0xd */
        uint32_t ad_ = (c->r[7] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48471eu; recomp_jump(c, 0x4847c2u); return; }  /* 0048471e JNE 0x4847c2 */
    c->eip = 0x48471eu; recomp_jump(c, 0x484724u); return;
}
__attribute__((noinline)) void fn_00484724(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8588u);  /* 00484724 MOV ECX,dword ptr [0xad8588] */
    {   /* 0048472a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048472b CALL 0x4cddb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484730u);
        recomp_call(c, 0x4cddb0u);
    }
    c->eip = 0x48472bu; recomp_jump(c, 0x484730u); return;
}
__attribute__((noinline)) void fn_00484730(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00484730 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[1] = rd32(0xad8588u);  /* 00484733 MOV ECX,dword ptr [0xad8588] */
    {   /* 00484739 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0048473a CALL 0x66ac90 */
        c->r[4] -= 4; wr32(c->r[4], 0x48473fu);
        recomp_call(c, 0x66ac90u);
    }
    c->eip = 0x48473au; recomp_jump(c, 0x48473fu); return;
}
__attribute__((noinline)) void fn_0048473f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0048473f MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00484743 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484745 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00484746 MOV ECX,ESI */
    {   /* 00484748 CALL 0x41d430 */
        c->r[4] -= 4; wr32(c->r[4], 0x48474du);
        recomp_call(c, 0x41d430u);
    }
    c->eip = 0x484748u; recomp_jump(c, 0x48474du); return;
}
__attribute__((noinline)) void fn_0048474d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad8588u);  /* 0048474d MOV EDX,dword ptr [0xad8588] */
    {   /* 00484753 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484754 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00484755 MOV ECX,EDI */
    {   /* 00484757 CALL 0x4f1e00 */
        c->r[4] -= 4; wr32(c->r[4], 0x48475cu);
        recomp_call(c, 0x4f1e00u);
    }
    c->eip = 0x484757u; recomp_jump(c, 0x48475cu); return;
}
__attribute__((noinline)) void fn_0048475c(X86 *RECOMP_CTX c) {
    {   /* 0048475c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48475eu; recomp_jump(c, 0x484765u); return; }  /* 0048475e JE 0x484765 */
    c->eip = 0x48475eu; recomp_jump(c, 0x484760u); return;
}
__attribute__((noinline)) void fn_00484760(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 00484760 MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x484760u; recomp_jump(c, 0x484765u); return;
}
__attribute__((noinline)) void fn_00484765(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00484765 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[0] = rd32(c->r[0]);  /* 00484769 MOV EAX,dword ptr [EAX] */
    {   /* 0048476b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048476d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48476fu; recomp_jump(c, 0x48477eu); return; }  /* 0048476f JE 0x48477e */
    c->eip = 0x48476fu; recomp_jump(c, 0x484771u); return;
}
__attribute__((noinline)) void fn_00484771(X86 *RECOMP_CTX c) {
    {   /* 00484771 CMP dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x484774u; recomp_jump(c, 0x484777u); return; }  /* 00484774 JE 0x484777 */
    c->eip = 0x484774u; recomp_jump(c, 0x484776u); return;
}
__attribute__((noinline)) void fn_00484776(X86 *RECOMP_CTX c) {
    {   /* 00484776 INC ECX */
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
    c->eip = 0x484776u; recomp_jump(c, 0x484777u); return;
}
__attribute__((noinline)) void fn_00484777(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00484777 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0048477a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48477cu; recomp_jump(c, 0x484771u); return; }  /* 0048477c JNE 0x484771 */
    c->eip = 0x48477cu; recomp_jump(c, 0x48477eu); return;
}
__attribute__((noinline)) void fn_0048477e(X86 *RECOMP_CTX c) {
    {   /* 0048477e CMP dword ptr [ESP + 0x18],ECX */
        uint32_t ad_ = (c->r[4] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 00484782 MOV dword ptr [ESP + 0x1c],ECX */
    if (!c->eflags_zf) { c->eip = 0x484786u; recomp_jump(c, 0x4847a2u); return; }  /* 00484786 JNE 0x4847a2 */
    c->eip = 0x484786u; recomp_jump(c, 0x484788u); return;
}
__attribute__((noinline)) void fn_00484788(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00484788 MOV EAX,dword ptr [EBP] */
    {   /* 0048478b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0048478d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48478fu; recomp_jump(c, 0x48479eu); return; }  /* 0048478f JE 0x48479e */
    c->eip = 0x48478fu; recomp_jump(c, 0x484791u); return;
}
__attribute__((noinline)) void fn_00484791(X86 *RECOMP_CTX c) {
    {   /* 00484791 CMP dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x484794u; recomp_jump(c, 0x484797u); return; }  /* 00484794 JE 0x484797 */
    c->eip = 0x484794u; recomp_jump(c, 0x484796u); return;
}
__attribute__((noinline)) void fn_00484796(X86 *RECOMP_CTX c) {
    {   /* 00484796 INC ECX */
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
    c->eip = 0x484796u; recomp_jump(c, 0x484797u); return;
}
__attribute__((noinline)) void fn_00484797(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00484797 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0048479a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48479cu; recomp_jump(c, 0x484791u); return; }  /* 0048479c JNE 0x484791 */
    c->eip = 0x48479cu; recomp_jump(c, 0x48479eu); return;
}
__attribute__((noinline)) void fn_0048479e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0048479e MOV dword ptr [ESP + 0x20],ECX */
    c->eip = 0x48479eu; recomp_jump(c, 0x4847a2u); return;
}
__attribute__((noinline)) void fn_004847a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8588u);  /* 004847a2 MOV ECX,dword ptr [0xad8588] */
    {   /* 004847a8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004847aa ADD ECX,0x44 */
        uint32_t a_ = c->r[1], b_ = 0x44u;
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
    {   /* 004847ad CALL 0x41db40 */
        c->r[4] -= 4; wr32(c->r[4], 0x4847b2u);
        recomp_call(c, 0x41db40u);
    }
    c->eip = 0x4847adu; recomp_jump(c, 0x4847b2u); return;
}
__attribute__((noinline)) void fn_004847b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8588u);  /* 004847b2 MOV ECX,dword ptr [0xad8588] */
    {   /* 004847b8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004847ba ADD ECX,0x44 */
        uint32_t a_ = c->r[1], b_ = 0x44u;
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
    {   /* 004847bd CALL 0x41cef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4847c2u);
        recomp_call(c, 0x41cef0u);
    }
    c->eip = 0x4847bdu; recomp_jump(c, 0x4847c2u); return;
}
__attribute__((noinline)) void fn_004847c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 004847c2 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 004847c6 CMP ECX,dword ptr [ESP + 0x24] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[4] + 0x24u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4847cau; recomp_jump(c, 0x4847e1u); return; }  /* 004847ca JNE 0x4847e1 */
    c->eip = 0x4847cau; recomp_jump(c, 0x4847ccu); return;
}
__attribute__((noinline)) void fn_004847cc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 004847cc MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 004847d0 CMP dword ptr [ESP + 0x18],EDX */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (!c->eflags_zf) { c->eip = 0x4847d4u; recomp_jump(c, 0x4847efu); return; }  /* 004847d4 JNE 0x4847ef */
    c->eip = 0x4847d4u; recomp_jump(c, 0x4847d6u); return;
}
__attribute__((noinline)) void fn_004847d6(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 004847d6 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 004847d9 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4847dbu; recomp_jump(c, 0x4846e5u); return; }  /* 004847db JNE 0x4846e5 */
    c->eip = 0x4847dbu; recomp_jump(c, 0x4847e1u); return;
}
__attribute__((noinline)) void fn_004847e1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 004847e1 MOV EDI,dword ptr [ESP + 0x14] */
    c->eip = 0x4847e1u; recomp_jump(c, 0x4847e5u); return;
}
__attribute__((noinline)) void fn_004847e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 004847e5 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 004847e9 CMP dword ptr [ESP + 0x18],EAX */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    if (c->eflags_zf) { c->eip = 0x4847edu; recomp_jump(c, 0x484819u); return; }  /* 004847ed JE 0x484819 */
    c->eip = 0x4847edu; recomp_jump(c, 0x4847efu); return;
}
__attribute__((noinline)) void fn_004847ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 004847ef MOV ECX,dword ptr [ESP + 0x28] */
    c->r[0] = rd32(c->r[1]);  /* 004847f3 MOV EAX,dword ptr [ECX] */
    {   /* 004847f5 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004847f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 004847f9 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_zf) { c->eip = 0x4847fdu; recomp_jump(c, 0x48480du); return; }  /* 004847fd JE 0x48480d */
    c->eip = 0x4847fdu; recomp_jump(c, 0x4847ffu); return;
}
__attribute__((noinline)) void fn_004847ff(X86 *RECOMP_CTX c) {
    ;  /* 004847ff NOP */
    c->eip = 0x4847ffu; recomp_jump(c, 0x484800u); return;
}
__attribute__((noinline)) void fn_00484800(X86 *RECOMP_CTX c) {
    {   /* 00484800 CMP dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x484803u; recomp_jump(c, 0x484806u); return; }  /* 00484803 JE 0x484806 */
    c->eip = 0x484803u; recomp_jump(c, 0x484805u); return;
}
__attribute__((noinline)) void fn_00484805(X86 *RECOMP_CTX c) {
    {   /* 00484805 INC ECX */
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
    c->eip = 0x484805u; recomp_jump(c, 0x484806u); return;
}
__attribute__((noinline)) void fn_00484806(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00484806 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00484809 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48480bu; recomp_jump(c, 0x484800u); return; }  /* 0048480b JNE 0x484800 */
    c->eip = 0x48480bu; recomp_jump(c, 0x48480du); return;
}
__attribute__((noinline)) void fn_0048480d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0048480d MOV EDI,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 00484811 MOV dword ptr [ESP + 0x18],ECX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 00484815 MOV dword ptr [ESP + 0x1c],ECX */
    c->eip = 0x484815u; recomp_jump(c, 0x484819u); return;
}
__attribute__((noinline)) void fn_00484819(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 00484819 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0048481c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0048481e MOV dword ptr [ESP + 0x14],EAX */
    if (!c->eflags_zf) { c->eip = 0x484822u; recomp_jump(c, 0x4846a2u); return; }  /* 00484822 JNE 0x4846a2 */
    c->eip = 0x484822u; recomp_jump(c, 0x484828u); return;
}
__attribute__((noinline)) void fn_00484828(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8588u);  /* 00484828 MOV ECX,dword ptr [0xad8588] */
    c->r[2] = rd32(c->r[1]);  /* 0048482e MOV EDX,dword ptr [ECX] */
    {   /* 00484830 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484832 CALL dword ptr [EDX + 0x194] */
        uint32_t t_ = rd32((c->r[2] + 0x194u));
        c->r[4] -= 4; wr32(c->r[4], 0x484838u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x484832u; recomp_jump(c, 0x484838u); return;
}
__attribute__((noinline)) void fn_00484838(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8588u);  /* 00484838 MOV ECX,dword ptr [0xad8588] */
    {   /* 0048483e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484840 CALL 0x66ac90 */
        c->r[4] -= 4; wr32(c->r[4], 0x484845u);
        recomp_call(c, 0x66ac90u);
    }
    c->eip = 0x484840u; recomp_jump(c, 0x484845u); return;
}
__attribute__((noinline)) void fn_00484845(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 00484845 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 00484849 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0048484a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0048484b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0048484c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0048484d ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00484850 RET 0x4 */
}
__attribute__((noinline)) void fn_00484860(X86 *RECOMP_CTX c) {
    {   /* 00484860 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484862 PUSH 0x978022 */
        uint32_t v_ = 0x978022u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00484867 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0048486d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0048486e MOV dword ptr FS:[0x0],ESP */
    {   /* 00484875 SUB ESP,0x10 */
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
    {   /* 00484878 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484879 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0048487a MOV EBP,ECX */
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 0048487c MOV ECX,dword ptr [EBP + 0x4] */
    {   /* 0048487f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00484881 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484882 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 00484883 MOV dword ptr [ESP + 0x14],EBP */
    if (c->eflags_zf) { c->eip = 0x484887u; recomp_jump(c, 0x484890u); return; }  /* 00484887 JE 0x484890 */
    c->eip = 0x484887u; recomp_jump(c, 0x484889u); return;
}
__attribute__((noinline)) void fn_00484889(X86 *RECOMP_CTX c) {
    {   /* 00484889 CALL 0x4cd4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x48488eu);
        recomp_call(c, 0x4cd4d0u);
    }
    c->eip = 0x484889u; recomp_jump(c, 0x48488eu); return;
}
__attribute__((noinline)) void fn_0048488e(X86 *RECOMP_CTX c) {
    c->eip = 0x48488eu; recomp_jump(c, 0x484892u); return;  /* 0048488e JMP 0x484892 */
}
__attribute__((noinline)) void fn_00484890(X86 *RECOMP_CTX c) {
    {   /* 00484890 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484890u; recomp_jump(c, 0x484892u); return;
}
__attribute__((noinline)) void fn_00484892(X86 *RECOMP_CTX c) {
    {   /* 00484892 ADD EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00484895 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x484899u; recomp_jump(c, 0x484becu); return; }  /* 00484899 JE 0x484bec */
    c->eip = 0x484899u; recomp_jump(c, 0x48489fu); return;
}
__attribute__((noinline)) void fn_0048489f(X86 *RECOMP_CTX c) {
    c->eip = 0x48489fu; recomp_jump(c, 0x4848a5u); return;  /* 0048489f JMP 0x4848a5 */
}
__attribute__((noinline)) void fn_004848a1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004848a1 MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x4848a1u; recomp_jump(c, 0x4848a5u); return;
}
__attribute__((noinline)) void fn_004848a5(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[0]);  /* 004848a5 MOV EBX,dword ptr [EAX] */
    {   /* 004848a7 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004848a9 CMP EBX,ESI */
        uint32_t a_ = c->r[3], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 004848ab MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x4848afu; recomp_jump(c, 0x484becu); return; }  /* 004848af JE 0x484bec */
    c->eip = 0x4848afu; recomp_jump(c, 0x4848b5u); return;
}
__attribute__((noinline)) void fn_004848b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 004848b5 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 004848b8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004848b9 PUSH 0xab2398 */
        uint32_t v_ = 0xab2398u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004848be PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004848c3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004848c4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004848c5 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4848cau);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4848c5u; recomp_jump(c, 0x4848cau); return;
}
__attribute__((noinline)) void fn_004848ca(X86 *RECOMP_CTX c) {
    {   /* 004848ca PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 004848cc MOV EDI,EAX */
    {   /* 004848ce CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4848d3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4848ceu; recomp_jump(c, 0x4848d3u); return;
}
__attribute__((noinline)) void fn_004848d3(X86 *RECOMP_CTX c) {
    {   /* 004848d3 ADD ESP,0x18 */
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
    {   /* 004848d6 CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x4848d8u; recomp_jump(c, 0x4848e4u); return; }  /* 004848d8 JE 0x4848e4 */
    c->eip = 0x4848d8u; recomp_jump(c, 0x4848dau); return;
}
__attribute__((noinline)) void fn_004848da(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 004848da MOV dword ptr [EAX + 0x8],ESI */
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 004848dd MOV dword ptr [EAX],ESI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[6]));  /* 004848df MOV dword ptr [EAX + 0x4],ESI */
    c->r[6] = c->r[0];  /* 004848e2 MOV ESI,EAX */
    c->eip = 0x4848e2u; recomp_jump(c, 0x4848e4u); return;
}
__attribute__((noinline)) void fn_004848e4(X86 *RECOMP_CTX c) {
    {   /* 004848e4 CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x4848e7u; recomp_jump(c, 0x48490au); return; }  /* 004848e7 JNE 0x48490a */
    c->eip = 0x4848e7u; recomp_jump(c, 0x4848e9u); return;
}
__attribute__((noinline)) void fn_004848e9(X86 *RECOMP_CTX c) {
    {   /* 004848e9 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004848eb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4848f0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4848ebu; recomp_jump(c, 0x4848f0u); return;
}
__attribute__((noinline)) void fn_004848f0(X86 *RECOMP_CTX c) {
    {   /* 004848f0 ADD ESP,0x4 */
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
    {   /* 004848f3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4848f5u; recomp_jump(c, 0x484906u); return; }  /* 004848f5 JE 0x484906 */
    c->eip = 0x4848f5u; recomp_jump(c, 0x4848f7u); return;
}
__attribute__((noinline)) void fn_004848f7(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 004848f7 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 004848fd MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x484904u; recomp_jump(c, 0x484908u); return;  /* 00484904 JMP 0x484908 */
}
__attribute__((noinline)) void fn_00484906(X86 *RECOMP_CTX c) {
    {   /* 00484906 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484906u; recomp_jump(c, 0x484908u); return;
}
__attribute__((noinline)) void fn_00484908(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 00484908 MOV dword ptr [ESI],EAX */
    c->eip = 0x484908u; recomp_jump(c, 0x48490au); return;
}
__attribute__((noinline)) void fn_0048490a(X86 *RECOMP_CTX c) {
    {   /* 0048490a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48490cu; recomp_jump(c, 0x484b8eu); return; }  /* 0048490c JNE 0x484b8e */
    c->eip = 0x48490cu; recomp_jump(c, 0x484912u); return;
}
__attribute__((noinline)) void fn_00484912(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00484912 MOV EAX,dword ptr [EBP] */
    {   /* 00484915 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[3] + 0x4u));  /* 00484917 MOV EDI,dword ptr [EBX + 0x4] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0048491a MOV DL,0x1 */
    if (c->eflags_zf) { c->eip = 0x48491cu; recomp_jump(c, 0x48493au); return; }  /* 0048491c JE 0x48493a */
    c->eip = 0x48491cu; recomp_jump(c, 0x48491eu); return;
}
__attribute__((noinline)) void fn_0048491e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0048491e MOV EDI,EDI */
    c->eip = 0x48491eu; recomp_jump(c, 0x484920u); return;
}
__attribute__((noinline)) void fn_00484920(X86 *RECOMP_CTX c) {
    {   /* 00484920 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484922u; recomp_jump(c, 0x484941u); return; }  /* 00484922 JE 0x484941 */
    c->eip = 0x484922u; recomp_jump(c, 0x484924u); return;
}
__attribute__((noinline)) void fn_00484924(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00484924 MOV ECX,dword ptr [EAX] */
    {   /* 00484926 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484928u; recomp_jump(c, 0x484933u); return; }  /* 00484928 JE 0x484933 */
    c->eip = 0x484928u; recomp_jump(c, 0x48492au); return;
}
__attribute__((noinline)) void fn_0048492a(X86 *RECOMP_CTX c) {
    {   /* 0048492a CMP dword ptr [ECX + 0x8],EDI */
        uint32_t ad_ = (c->r[1] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x48492du; recomp_jump(c, 0x484933u); return; }  /* 0048492d JNE 0x484933 */
    c->eip = 0x48492du; recomp_jump(c, 0x48492fu); return;
}
__attribute__((noinline)) void fn_0048492f(X86 *RECOMP_CTX c) {
    {   /* 0048492f XOR DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] ^ (uint8_t)c->r[2]) & 0xffu;
        c->r[2] = (c->r[2] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484931u; recomp_jump(c, 0x484936u); return;  /* 00484931 JMP 0x484936 */
}
__attribute__((noinline)) void fn_00484933(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00484933 MOV EAX,dword ptr [EAX + 0x4] */
    c->eip = 0x484933u; recomp_jump(c, 0x484936u); return;
}
__attribute__((noinline)) void fn_00484936(X86 *RECOMP_CTX c) {
    {   /* 00484936 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484938u; recomp_jump(c, 0x484920u); return; }  /* 00484938 JNE 0x484920 */
    c->eip = 0x484938u; recomp_jump(c, 0x48493au); return;
}
__attribute__((noinline)) void fn_0048493a(X86 *RECOMP_CTX c) {
    {   /* 0048493a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x48493cu; recomp_jump(c, 0x4849fau); return;  /* 0048493c JMP 0x4849fa */
}
__attribute__((noinline)) void fn_00484941(X86 *RECOMP_CTX c) {
    {   /* 00484941 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484943u; recomp_jump(c, 0x48493au); return; }  /* 00484943 JE 0x48493a */
    c->eip = 0x484943u; recomp_jump(c, 0x484945u); return;
}
__attribute__((noinline)) void fn_00484945(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 00484945 MOV EDI,dword ptr [EAX] */
    {   /* 00484947 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484949u; recomp_jump(c, 0x4849fau); return; }  /* 00484949 JE 0x4849fa */
    c->eip = 0x484949u; recomp_jump(c, 0x48494fu); return;
}
__attribute__((noinline)) void fn_0048494f(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[7]);  /* 0048494f MOV EBP,dword ptr [EDI] */
    {   /* 00484951 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484953u; recomp_jump(c, 0x484975u); return; }  /* 00484953 JE 0x484975 */
    c->eip = 0x484953u; recomp_jump(c, 0x484955u); return;
}
__attribute__((noinline)) void fn_00484955(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[5]);  /* 00484955 MOV EBX,dword ptr [EBP] */
    {   /* 00484958 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x48495au; recomp_jump(c, 0x484975u); return; }  /* 0048495a JE 0x484975 */
    c->eip = 0x48495au; recomp_jump(c, 0x48495cu); return;
}
__attribute__((noinline)) void fn_0048495c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0048495c MOV ECX,EBX */
    {   /* 0048495e CALL 0x41d290 */
        c->r[4] -= 4; wr32(c->r[4], 0x484963u);
        recomp_call(c, 0x41d290u);
    }
    c->eip = 0x48495eu; recomp_jump(c, 0x484963u); return;
}
__attribute__((noinline)) void fn_00484963(X86 *RECOMP_CTX c) {
    {   /* 00484963 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484965u; recomp_jump(c, 0x48496eu); return; }  /* 00484965 JE 0x48496e */
    c->eip = 0x484965u; recomp_jump(c, 0x484967u); return;
}
__attribute__((noinline)) void fn_00484967(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00484967 MOV ECX,EBX */
    {   /* 00484969 CALL 0x420330 */
        c->r[4] -= 4; wr32(c->r[4], 0x48496eu);
        recomp_call(c, 0x420330u);
    }
    c->eip = 0x484969u; recomp_jump(c, 0x48496eu); return;
}
__attribute__((noinline)) void fn_0048496e(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0048496e MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 00484971 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484973u; recomp_jump(c, 0x484955u); return; }  /* 00484973 JNE 0x484955 */
    c->eip = 0x484973u; recomp_jump(c, 0x484975u); return;
}
__attribute__((noinline)) void fn_00484975(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[7]);  /* 00484975 MOV EBP,dword ptr [EDI] */
    {   /* 00484977 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484979u; recomp_jump(c, 0x4849a5u); return; }  /* 00484979 JE 0x4849a5 */
    c->eip = 0x484979u; recomp_jump(c, 0x48497bu); return;
}
__attribute__((noinline)) void fn_0048497b(X86 *RECOMP_CTX c) {
    c->eip = 0x48497bu; recomp_jump(c, 0x484980u); return;  /* 0048497b JMP 0x484980 */
}
__attribute__((noinline)) void fn_00484980(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 00484980 MOV ECX,dword ptr [EBP] */
    {   /* 00484983 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484985u; recomp_jump(c, 0x4849a5u); return; }  /* 00484985 JE 0x4849a5 */
    c->eip = 0x484985u; recomp_jump(c, 0x484987u); return;
}
__attribute__((noinline)) void fn_00484987(X86 *RECOMP_CTX c) {
    {   /* 00484987 CALL 0x41d360 */
        c->r[4] -= 4; wr32(c->r[4], 0x48498cu);
        recomp_call(c, 0x41d360u);
    }
    c->eip = 0x484987u; recomp_jump(c, 0x48498cu); return;
}
__attribute__((noinline)) void fn_0048498c(X86 *RECOMP_CTX c) {
    {   /* 0048498c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x48498eu; recomp_jump(c, 0x484999u); return; }  /* 0048498e JNE 0x484999 */
    c->eip = 0x48498eu; recomp_jump(c, 0x484990u); return;
}
__attribute__((noinline)) void fn_00484990(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 00484990 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 00484993 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484995u; recomp_jump(c, 0x484980u); return; }  /* 00484995 JNE 0x484980 */
    c->eip = 0x484995u; recomp_jump(c, 0x484997u); return;
}
__attribute__((noinline)) void fn_00484997(X86 *RECOMP_CTX c) {
    c->eip = 0x484997u; recomp_jump(c, 0x4849a5u); return;  /* 00484997 JMP 0x4849a5 */
}
__attribute__((noinline)) void fn_00484999(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00484999 MOV ECX,EDI */
    {   /* 0048499b CALL 0x47d780 */
        c->r[4] -= 4; wr32(c->r[4], 0x4849a0u);
        recomp_call(c, 0x47d780u);
    }
    c->eip = 0x48499bu; recomp_jump(c, 0x4849a0u); return;
}
__attribute__((noinline)) void fn_004849a0(X86 *RECOMP_CTX c) {
    {   /* 004849a0 CMP EAX,0x1 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4849a3u; recomp_jump(c, 0x4849b2u); return; }  /* 004849a3 JGE 0x4849b2 */
    c->eip = 0x4849a3u; recomp_jump(c, 0x4849a5u); return;
}
__attribute__((noinline)) void fn_004849a5(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 004849a5 MOV EBX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 004849a9 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 004849ac ADD ECX,dword ptr [EBX] */
        uint32_t a_ = c->r[1], b_ = rd32(c->r[3]);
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
    if (c->eflags_zf) { c->eip = 0x4849aeu; recomp_jump(c, 0x4849d7u); return; }  /* 004849ae JE 0x4849d7 */
    c->eip = 0x4849aeu; recomp_jump(c, 0x4849b0u); return;
}
__attribute__((noinline)) void fn_004849b0(X86 *RECOMP_CTX c) {
    c->eip = 0x4849b0u; recomp_jump(c, 0x4849b6u); return;  /* 004849b0 JMP 0x4849b6 */
}
__attribute__((noinline)) void fn_004849b2(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 004849b2 MOV EBX,dword ptr [ESP + 0x18] */
    c->eip = 0x4849b2u; recomp_jump(c, 0x4849b6u); return;
}
__attribute__((noinline)) void fn_004849b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 004849b6 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 004849b9 MOV EDX,dword ptr [ECX] */
    {   /* 004849bb CALL dword ptr [EDX + 0x78] */
        uint32_t t_ = rd32((c->r[2] + 0x78u));
        c->r[4] -= 4; wr32(c->r[4], 0x4849beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4849bbu; recomp_jump(c, 0x4849beu); return;
}
__attribute__((noinline)) void fn_004849be(X86 *RECOMP_CTX c) {
    {   /* 004849be TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4849c0u; recomp_jump(c, 0x4849cau); return; }  /* 004849c0 JE 0x4849ca */
    c->eip = 0x4849c0u; recomp_jump(c, 0x4849c2u); return;
}
__attribute__((noinline)) void fn_004849c2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 004849c2 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 004849c6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4849c8u; recomp_jump(c, 0x4849d7u); return; }  /* 004849c8 JNE 0x4849d7 */
    c->eip = 0x4849c8u; recomp_jump(c, 0x4849cau); return;
}
__attribute__((noinline)) void fn_004849ca(X86 *RECOMP_CTX c) {
    {   /* 004849ca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004849cc MOV ECX,EDI */
    {   /* 004849ce CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4849d3u);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x4849ceu; recomp_jump(c, 0x4849d3u); return;
}
__attribute__((noinline)) void fn_004849d3(X86 *RECOMP_CTX c) {
    {   /* 004849d3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4849d5u; recomp_jump(c, 0x4849ebu); return; }  /* 004849d5 JE 0x4849eb */
    c->eip = 0x4849d5u; recomp_jump(c, 0x4849d7u); return;
}
__attribute__((noinline)) void fn_004849d7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 004849d7 MOV ECX,dword ptr [ESI] */
    {   /* 004849d9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4849dbu; recomp_jump(c, 0x484bbeu); return; }  /* 004849db JE 0x484bbe */
    c->eip = 0x4849dbu; recomp_jump(c, 0x4849e1u); return;
}
__attribute__((noinline)) void fn_004849e1(X86 *RECOMP_CTX c) {
    {   /* 004849e1 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4849e6u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x4849e1u; recomp_jump(c, 0x4849e6u); return;
}
__attribute__((noinline)) void fn_004849e6(X86 *RECOMP_CTX c) {
    c->eip = 0x4849e6u; recomp_jump(c, 0x484bbeu); return;  /* 004849e6 JMP 0x484bbe */
}
__attribute__((noinline)) void fn_004849eb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004849eb MOV ECX,EDI */
    {   /* 004849ed CALL 0x47d610 */
        c->r[4] -= 4; wr32(c->r[4], 0x4849f2u);
        recomp_call(c, 0x47d610u);
    }
    c->eip = 0x4849edu; recomp_jump(c, 0x4849f2u); return;
}
__attribute__((noinline)) void fn_004849f2(X86 *RECOMP_CTX c) {
    {   /* 004849f2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4849f4u; recomp_jump(c, 0x484ac3u); return; }  /* 004849f4 JNE 0x484ac3 */
    c->eip = 0x4849f4u; recomp_jump(c, 0x4849fau); return;
}
__attribute__((noinline)) void fn_004849fa(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[3]);  /* 004849fa MOV EBP,dword ptr [EBX] */
    {   /* 004849fc TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4849feu; recomp_jump(c, 0x484a02u); return; }  /* 004849fe JGE 0x484a02 */
    c->eip = 0x4849feu; recomp_jump(c, 0x484a00u); return;
}
__attribute__((noinline)) void fn_00484a00(X86 *RECOMP_CTX c) {
    {   /* 00484a00 NEG EBP */
        uint32_t b_ = c->r[5], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484a00u; recomp_jump(c, 0x484a02u); return;
}
__attribute__((noinline)) void fn_00484a02(X86 *RECOMP_CTX c) {
    {   /* 00484a02 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484a04u; recomp_jump(c, 0x484a19u); return; }  /* 00484a04 JE 0x484a19 */
    c->eip = 0x484a04u; recomp_jump(c, 0x484a06u); return;
}
__attribute__((noinline)) void fn_00484a06(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00484a06 MOV ECX,EDI */
    {   /* 00484a08 CALL 0x47d610 */
        c->r[4] -= 4; wr32(c->r[4], 0x484a0du);
        recomp_call(c, 0x47d610u);
    }
    c->eip = 0x484a08u; recomp_jump(c, 0x484a0du); return;
}
__attribute__((noinline)) void fn_00484a0d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 00484a0d MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 00484a10 ADD ECX,EBP */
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
    {   /* 00484a12 SUB ECX,EAX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 00484a14 MOV dword ptr [ESI + 0x4],ECX */
    c->eip = 0x484a17u; recomp_jump(c, 0x484a1cu); return;  /* 00484a17 JMP 0x484a1c */
}
__attribute__((noinline)) void fn_00484a19(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[5]));  /* 00484a19 MOV dword ptr [ESI + 0x4],EBP */
    c->eip = 0x484a19u; recomp_jump(c, 0x484a1cu); return;
}
__attribute__((noinline)) void fn_00484a1c(X86 *RECOMP_CTX c) {
    {   /* 00484a1c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 00484a1e MOV EAX,dword ptr [EBX + 0x4] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00484a21 MOV dword ptr [ESI + 0x8],EAX */
    if (c->eflags_zf) { c->eip = 0x484a24u; recomp_jump(c, 0x484a72u); return; }  /* 00484a24 JE 0x484a72 */
    c->eip = 0x484a24u; recomp_jump(c, 0x484a26u); return;
}
__attribute__((noinline)) void fn_00484a26(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00484a26 MOV ECX,EDI */
    {   /* 00484a28 CALL 0x47df30 */
        c->r[4] -= 4; wr32(c->r[4], 0x484a2du);
        recomp_call(c, 0x47df30u);
    }
    c->eip = 0x484a28u; recomp_jump(c, 0x484a2du); return;
}
__attribute__((noinline)) void fn_00484a2d(X86 *RECOMP_CTX c) {
    {   /* 00484a2d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484a2fu; recomp_jump(c, 0x484a72u); return; }  /* 00484a2f JE 0x484a72 */
    c->eip = 0x484a2fu; recomp_jump(c, 0x484a31u); return;
}
__attribute__((noinline)) void fn_00484a31(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[7]);  /* 00484a31 MOV EDI,dword ptr [EDI] */
    {   /* 00484a33 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484a35u; recomp_jump(c, 0x484b80u); return; }  /* 00484a35 JE 0x484b80 */
    c->eip = 0x484a35u; recomp_jump(c, 0x484a3bu); return;
}
__attribute__((noinline)) void fn_00484a3b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x34u));  /* 00484a3b MOV EBX,dword ptr [ESP + 0x34] */
    ;  /* 00484a3f NOP */
    c->eip = 0x484a3fu; recomp_jump(c, 0x484a40u); return;
}
__attribute__((noinline)) void fn_00484a40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 00484a40 MOV ECX,dword ptr [EDI] */
    {   /* 00484a42 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484a44u; recomp_jump(c, 0x484b80u); return; }  /* 00484a44 JE 0x484b80 */
    c->eip = 0x484a44u; recomp_jump(c, 0x484a4au); return;
}
__attribute__((noinline)) void fn_00484a4a(X86 *RECOMP_CTX c) {
    {   /* 00484a4a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484a4b CALL 0x41d210 */
        c->r[4] -= 4; wr32(c->r[4], 0x484a50u);
        recomp_call(c, 0x41d210u);
    }
    c->eip = 0x484a4bu; recomp_jump(c, 0x484a50u); return;
}
__attribute__((noinline)) void fn_00484a50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00484a50 MOV EAX,dword ptr [EDI] */
    c->r[1] = rd32(c->r[6]);  /* 00484a52 MOV ECX,dword ptr [ESI] */
    {   /* 00484a54 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484a55 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x484a5au);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x484a55u; recomp_jump(c, 0x484a5au); return;
}
__attribute__((noinline)) void fn_00484a5a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 00484a5a MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 00484a5d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484a5fu; recomp_jump(c, 0x484a40u); return; }  /* 00484a5f JNE 0x484a40 */
    c->eip = 0x484a5fu; recomp_jump(c, 0x484a61u); return;
}
__attribute__((noinline)) void fn_00484a61(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00484a61 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00484a65 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484a67 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484a68 CALL 0x480950 */
        c->r[4] -= 4; wr32(c->r[4], 0x484a6du);
        recomp_call(c, 0x480950u);
    }
    c->eip = 0x484a68u; recomp_jump(c, 0x484a6du); return;
}
__attribute__((noinline)) void fn_00484a6d(X86 *RECOMP_CTX c) {
    c->eip = 0x484a6du; recomp_jump(c, 0x484bd5u); return;  /* 00484a6d JMP 0x484bd5 */
}
__attribute__((noinline)) void fn_00484a72(X86 *RECOMP_CTX c) {
    {   /* 00484a72 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00484a74 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00484a75 MOV ECX,ESI */
    {   /* 00484a77 CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x484a7cu);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x484a77u; recomp_jump(c, 0x484a7cu); return;
}
__attribute__((noinline)) void fn_00484a7c(X86 *RECOMP_CTX c) {
    {   /* 00484a7c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484a7eu; recomp_jump(c, 0x484aa9u); return; }  /* 00484a7e JNE 0x484aa9 */
    c->eip = 0x484a7eu; recomp_jump(c, 0x484a80u); return;
}
__attribute__((noinline)) void fn_00484a80(X86 *RECOMP_CTX c) {
    {   /* 00484a80 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484a82 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484a87u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x484a82u; recomp_jump(c, 0x484a87u); return;
}
__attribute__((noinline)) void fn_00484a87(X86 *RECOMP_CTX c) {
    {   /* 00484a87 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00484a8a MOV dword ptr [ESP + 0x18],EAX */
    {   /* 00484a8e CMP EAX,EDI */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 00484a90 MOV dword ptr [ESP + 0x28],EDI */
    if (c->eflags_zf) { c->eip = 0x484a94u; recomp_jump(c, 0x484a9fu); return; }  /* 00484a94 JE 0x484a9f */
    c->eip = 0x484a94u; recomp_jump(c, 0x484a96u); return;
}
__attribute__((noinline)) void fn_00484a96(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00484a96 MOV ECX,EAX */
    {   /* 00484a98 CALL 0x41fd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x484a9du);
        recomp_call(c, 0x41fd70u);
    }
    c->eip = 0x484a98u; recomp_jump(c, 0x484a9du); return;
}
__attribute__((noinline)) void fn_00484a9d(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00484a9d MOV EDI,EAX */
    c->eip = 0x484a9du; recomp_jump(c, 0x484a9fu); return;
}
__attribute__((noinline)) void fn_00484a9f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 00484a9f MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 00484aa3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x484aa4u; recomp_jump(c, 0x484b5eu); return;  /* 00484aa4 JMP 0x484b5e */
}
__attribute__((noinline)) void fn_00484aa9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00484aa9 MOV ECX,dword ptr [ESI] */
    {   /* 00484aab CMP ECX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x484aadu; recomp_jump(c, 0x484ab4u); return; }  /* 00484aad JE 0x484ab4 */
    c->eip = 0x484aadu; recomp_jump(c, 0x484aafu); return;
}
__attribute__((noinline)) void fn_00484aaf(X86 *RECOMP_CTX c) {
    {   /* 00484aaf CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x484ab4u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x484aafu; recomp_jump(c, 0x484ab4u); return;
}
__attribute__((noinline)) void fn_00484ab4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00484ab4 MOV EAX,dword ptr [ESI] */
    {   /* 00484ab6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484ab7 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484abcu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x484ab7u; recomp_jump(c, 0x484abcu); return;
}
__attribute__((noinline)) void fn_00484abc(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 00484abc MOV dword ptr [ESI],EDI */
    c->eip = 0x484abeu; recomp_jump(c, 0x484bccu); return;  /* 00484abe JMP 0x484bcc */
}
__attribute__((noinline)) void fn_00484ac3(X86 *RECOMP_CTX c) {
    {   /* 00484ac3 CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x484ac6u; recomp_jump(c, 0x484ad0u); return; }  /* 00484ac6 JE 0x484ad0 */
    c->eip = 0x484ac6u; recomp_jump(c, 0x484ac8u); return;
}
__attribute__((noinline)) void fn_00484ac8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00484ac8 MOV ECX,EDI */
    {   /* 00484aca CALL 0x47d610 */
        c->r[4] -= 4; wr32(c->r[4], 0x484acfu);
        recomp_call(c, 0x47d610u);
    }
    c->eip = 0x484acau; recomp_jump(c, 0x484acfu); return;
}
__attribute__((noinline)) void fn_00484acf(X86 *RECOMP_CTX c) {
    ;  /* 00484acf NOP */
    c->eip = 0x484acfu; recomp_jump(c, 0x484ad0u); return;
}
__attribute__((noinline)) void fn_00484ad0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00484ad0 MOV ECX,EDI */
    {   /* 00484ad2 CALL 0x47d610 */
        c->r[4] -= 4; wr32(c->r[4], 0x484ad7u);
        recomp_call(c, 0x47d610u);
    }
    c->eip = 0x484ad2u; recomp_jump(c, 0x484ad7u); return;
}
__attribute__((noinline)) void fn_00484ad7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 00484ad7 MOV ECX,dword ptr [EBX] */
    {   /* 00484ad9 ADD ECX,dword ptr [EDI + 0x4] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[7] + 0x4u));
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
    {   /* 00484adc CMP EAX,ECX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x484adeu; recomp_jump(c, 0x484bd5u); return; }  /* 00484ade JGE 0x484bd5 */
    c->eip = 0x484adeu; recomp_jump(c, 0x484ae4u); return;
}
__attribute__((noinline)) void fn_00484ae4(X86 *RECOMP_CTX c) {
    {   /* 00484ae4 CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x484ae7u; recomp_jump(c, 0x484b0au); return; }  /* 00484ae7 JNE 0x484b0a */
    c->eip = 0x484ae7u; recomp_jump(c, 0x484ae9u); return;
}
__attribute__((noinline)) void fn_00484ae9(X86 *RECOMP_CTX c) {
    {   /* 00484ae9 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484aeb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484af0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x484aebu; recomp_jump(c, 0x484af0u); return;
}
__attribute__((noinline)) void fn_00484af0(X86 *RECOMP_CTX c) {
    {   /* 00484af0 ADD ESP,0x4 */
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
    {   /* 00484af3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484af5u; recomp_jump(c, 0x484b06u); return; }  /* 00484af5 JE 0x484b06 */
    c->eip = 0x484af5u; recomp_jump(c, 0x484af7u); return;
}
__attribute__((noinline)) void fn_00484af7(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 00484af7 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 00484afd MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x484b04u; recomp_jump(c, 0x484b08u); return;  /* 00484b04 JMP 0x484b08 */
}
__attribute__((noinline)) void fn_00484b06(X86 *RECOMP_CTX c) {
    {   /* 00484b06 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484b06u; recomp_jump(c, 0x484b08u); return;
}
__attribute__((noinline)) void fn_00484b08(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 00484b08 MOV dword ptr [ESI],EAX */
    c->eip = 0x484b08u; recomp_jump(c, 0x484b0au); return;
}
__attribute__((noinline)) void fn_00484b0a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00484b0a MOV ECX,EDI */
    {   /* 00484b0c CALL 0x47d610 */
        c->r[4] -= 4; wr32(c->r[4], 0x484b11u);
        recomp_call(c, 0x47d610u);
    }
    c->eip = 0x484b0cu; recomp_jump(c, 0x484b11u); return;
}
__attribute__((noinline)) void fn_00484b11(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 00484b11 MOV EDX,dword ptr [EBX] */
    {   /* 00484b13 ADD EDX,dword ptr [EDI + 0x4] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[7] + 0x4u));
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
    {   /* 00484b16 SUB EDX,EAX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 00484b18 MOV dword ptr [ESI + 0x4],EDX */
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 00484b1b MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 00484b1e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00484b20 MOV ECX,ESI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00484b22 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 00484b25 CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x484b2au);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x484b25u; recomp_jump(c, 0x484b2au); return;
}
__attribute__((noinline)) void fn_00484b2a(X86 *RECOMP_CTX c) {
    {   /* 00484b2a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484b2cu; recomp_jump(c, 0x4849d7u); return; }  /* 00484b2c JNE 0x4849d7 */
    c->eip = 0x484b2cu; recomp_jump(c, 0x484b32u); return;
}
__attribute__((noinline)) void fn_00484b32(X86 *RECOMP_CTX c) {
    {   /* 00484b32 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484b34 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484b39u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x484b34u; recomp_jump(c, 0x484b39u); return;
}
__attribute__((noinline)) void fn_00484b39(X86 *RECOMP_CTX c) {
    {   /* 00484b39 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00484b3c MOV dword ptr [ESP + 0x18],EAX */
    {   /* 00484b40 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 00484b42 MOV dword ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x484b4au; recomp_jump(c, 0x484b57u); return; }  /* 00484b4a JE 0x484b57 */
    c->eip = 0x484b4au; recomp_jump(c, 0x484b4cu); return;
}
__attribute__((noinline)) void fn_00484b4c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00484b4c MOV ECX,EAX */
    {   /* 00484b4e CALL 0x41fd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x484b53u);
        recomp_call(c, 0x41fd70u);
    }
    c->eip = 0x484b4eu; recomp_jump(c, 0x484b53u); return;
}
__attribute__((noinline)) void fn_00484b53(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00484b53 MOV EDI,EAX */
    c->eip = 0x484b55u; recomp_jump(c, 0x484b59u); return;  /* 00484b55 JMP 0x484b59 */
}
__attribute__((noinline)) void fn_00484b57(X86 *RECOMP_CTX c) {
    {   /* 00484b57 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484b57u; recomp_jump(c, 0x484b59u); return;
}
__attribute__((noinline)) void fn_00484b59(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 00484b59 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 00484b5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x484b5du; recomp_jump(c, 0x484b5eu); return;
}
__attribute__((noinline)) void fn_00484b5e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00484b5e MOV ECX,EDI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xffffffffu));  /* 00484b60 MOV dword ptr [ESP + 0x2c],0xffffffff */
    {   /* 00484b68 CALL 0x41d210 */
        c->r[4] -= 4; wr32(c->r[4], 0x484b6du);
        recomp_call(c, 0x41d210u);
    }
    c->eip = 0x484b68u; recomp_jump(c, 0x484b6du); return;
}
__attribute__((noinline)) void fn_00484b6d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00484b6d MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00484b70 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00484b71 MOV ECX,EDI */
    {   /* 00484b73 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x484b78u);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x484b73u; recomp_jump(c, 0x484b78u); return;
}
__attribute__((noinline)) void fn_00484b78(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00484b78 MOV ECX,dword ptr [ESI] */
    {   /* 00484b7a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484b7b CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x484b80u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x484b7bu; recomp_jump(c, 0x484b80u); return;
}
__attribute__((noinline)) void fn_00484b80(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00484b80 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00484b84 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484b86 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484b87 CALL 0x480950 */
        c->r[4] -= 4; wr32(c->r[4], 0x484b8cu);
        recomp_call(c, 0x480950u);
    }
    c->eip = 0x484b87u; recomp_jump(c, 0x484b8cu); return;
}
__attribute__((noinline)) void fn_00484b8c(X86 *RECOMP_CTX c) {
    c->eip = 0x484b8cu; recomp_jump(c, 0x484bd5u); return;  /* 00484b8c JMP 0x484bd5 */
}
__attribute__((noinline)) void fn_00484b8e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 00484b8e MOV EDI,dword ptr [ESI] */
    {   /* 00484b90 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484b92u; recomp_jump(c, 0x484bbeu); return; }  /* 00484b92 JE 0x484bbe */
    c->eip = 0x484b92u; recomp_jump(c, 0x484b94u); return;
}
__attribute__((noinline)) void fn_00484b94(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 00484b94 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 00484b97 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484b99u; recomp_jump(c, 0x484bb8u); return; }  /* 00484b99 JE 0x484bb8 */
    c->eip = 0x484b99u; recomp_jump(c, 0x484b9bu); return;
}
__attribute__((noinline)) void fn_00484b9b(X86 *RECOMP_CTX c) {
    c->eip = 0x484b9bu; recomp_jump(c, 0x484ba0u); return;  /* 00484b9b JMP 0x484ba0 */
}
__attribute__((noinline)) void fn_00484ba0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 00484ba0 MOV EAX,dword ptr [EDI + 0x4] */
    c->r[5] = rd32((c->r[0] + 0x4u));  /* 00484ba3 MOV EBP,dword ptr [EAX + 0x4] */
    {   /* 00484ba6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484ba7 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484bacu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x484ba7u; recomp_jump(c, 0x484bacu); return;
}
__attribute__((noinline)) void fn_00484bac(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5];  /* 00484bac MOV EAX,EBP */
    {   /* 00484bae ADD ESP,0x4 */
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
    {   /* 00484bb1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[5]));  /* 00484bb3 MOV dword ptr [EDI + 0x4],EBP */
    if (!c->eflags_zf) { c->eip = 0x484bb6u; recomp_jump(c, 0x484ba0u); return; }  /* 00484bb6 JNE 0x484ba0 */
    c->eip = 0x484bb6u; recomp_jump(c, 0x484bb8u); return;
}
__attribute__((noinline)) void fn_00484bb8(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 00484bb8 MOV dword ptr [EDI],0x0 */
    c->eip = 0x484bb8u; recomp_jump(c, 0x484bbeu); return;
}
__attribute__((noinline)) void fn_00484bbe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00484bbe MOV EAX,dword ptr [ESI] */
    {   /* 00484bc0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484bc1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484bc6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x484bc1u; recomp_jump(c, 0x484bc6u); return;
}
__attribute__((noinline)) void fn_00484bc6(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 00484bc6 MOV dword ptr [ESI],0x0 */
    c->eip = 0x484bc6u; recomp_jump(c, 0x484bccu); return;
}
__attribute__((noinline)) void fn_00484bcc(X86 *RECOMP_CTX c) {
    {   /* 00484bcc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484bcd CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484bd2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x484bcdu; recomp_jump(c, 0x484bd2u); return;
}
__attribute__((noinline)) void fn_00484bd2(X86 *RECOMP_CTX c) {
    {   /* 00484bd2 ADD ESP,0x8 */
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
    c->eip = 0x484bd2u; recomp_jump(c, 0x484bd5u); return;
}
__attribute__((noinline)) void fn_00484bd5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00484bd5 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 00484bd9 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 00484bdc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 00484bde MOV EBP,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00484be2 MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x484be6u; recomp_jump(c, 0x4848a1u); return; }  /* 00484be6 JNE 0x4848a1 */
    c->eip = 0x484be6u; recomp_jump(c, 0x484becu); return;
}
__attribute__((noinline)) void fn_00484bec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00484bec MOV EAX,dword ptr [EBP] */
    {   /* 00484bef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00484bf1 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x484bf5u; recomp_jump(c, 0x48502eu); return; }  /* 00484bf5 JE 0x48502e */
    c->eip = 0x484bf5u; recomp_jump(c, 0x484bfbu); return;
}
__attribute__((noinline)) void fn_00484bfb(X86 *RECOMP_CTX c) {
    c->eip = 0x484bfbu; recomp_jump(c, 0x484c01u); return;  /* 00484bfb JMP 0x484c01 */
}
__attribute__((noinline)) void fn_00484bfd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00484bfd MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x484bfdu; recomp_jump(c, 0x484c01u); return;
}
__attribute__((noinline)) void fn_00484c01(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00484c01 MOV ECX,dword ptr [EAX] */
    {   /* 00484c03 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00484c05 CMP ECX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x484c07u; recomp_jump(c, 0x48502eu); return; }  /* 00484c07 JE 0x48502e */
    c->eip = 0x484c07u; recomp_jump(c, 0x484c0du); return;
}
__attribute__((noinline)) void fn_00484c0d(X86 *RECOMP_CTX c) {
    {   /* 00484c0d PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484c0f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484c14u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x484c0fu; recomp_jump(c, 0x484c14u); return;
}
__attribute__((noinline)) void fn_00484c14(X86 *RECOMP_CTX c) {
    {   /* 00484c14 ADD ESP,0x4 */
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
    {   /* 00484c17 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x484c19u; recomp_jump(c, 0x484c27u); return; }  /* 00484c19 JE 0x484c27 */
    c->eip = 0x484c19u; recomp_jump(c, 0x484c1bu); return;
}
__attribute__((noinline)) void fn_00484c1b(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[7]));  /* 00484c1b MOV dword ptr [EAX + 0x8],EDI */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00484c1e MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 00484c20 MOV dword ptr [EAX + 0x4],EDI */
    c->r[6] = c->r[0];  /* 00484c23 MOV ESI,EAX */
    c->eip = 0x484c25u; recomp_jump(c, 0x484c29u); return;  /* 00484c25 JMP 0x484c29 */
}
__attribute__((noinline)) void fn_00484c27(X86 *RECOMP_CTX c) {
    {   /* 00484c27 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484c27u; recomp_jump(c, 0x484c29u); return;
}
__attribute__((noinline)) void fn_00484c29(X86 *RECOMP_CTX c) {
    {   /* 00484c29 CMP dword ptr [ESI],EDI */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x484c2bu; recomp_jump(c, 0x484c46u); return; }  /* 00484c2b JNE 0x484c46 */
    c->eip = 0x484c2bu; recomp_jump(c, 0x484c2du); return;
}
__attribute__((noinline)) void fn_00484c2d(X86 *RECOMP_CTX c) {
    {   /* 00484c2d PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484c2f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484c34u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x484c2fu; recomp_jump(c, 0x484c34u); return;
}
__attribute__((noinline)) void fn_00484c34(X86 *RECOMP_CTX c) {
    {   /* 00484c34 ADD ESP,0x4 */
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
    {   /* 00484c37 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x484c39u; recomp_jump(c, 0x484c42u); return; }  /* 00484c39 JE 0x484c42 */
    c->eip = 0x484c39u; recomp_jump(c, 0x484c3bu); return;
}
__attribute__((noinline)) void fn_00484c3b(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00484c3b MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 00484c3d MOV dword ptr [EAX + 0x4],EDI */
    c->eip = 0x484c40u; recomp_jump(c, 0x484c44u); return;  /* 00484c40 JMP 0x484c44 */
}
__attribute__((noinline)) void fn_00484c42(X86 *RECOMP_CTX c) {
    {   /* 00484c42 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484c42u; recomp_jump(c, 0x484c44u); return;
}
__attribute__((noinline)) void fn_00484c44(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 00484c44 MOV dword ptr [ESI],EAX */
    c->eip = 0x484c44u; recomp_jump(c, 0x484c46u); return;
}
__attribute__((noinline)) void fn_00484c46(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00484c46 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[3] = rd32(c->r[2]);  /* 00484c4a MOV EBX,dword ptr [EDX] */
    {   /* 00484c4c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 00484c4e MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x484c52u; recomp_jump(c, 0x484fd9u); return; }  /* 00484c52 JE 0x484fd9 */
    c->eip = 0x484c52u; recomp_jump(c, 0x484c58u); return;
}
__attribute__((noinline)) void fn_00484c58(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 00484c58 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 00484c5b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x484c5du; recomp_jump(c, 0x484fd9u); return; }  /* 00484c5d JLE 0x484fd9 */
    c->eip = 0x484c5du; recomp_jump(c, 0x484c63u); return;
}
__attribute__((noinline)) void fn_00484c63(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00484c63 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 00484c67 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 00484c6a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484c6cu; recomp_jump(c, 0x484c9au); return; }  /* 00484c6c JE 0x484c9a */
    c->eip = 0x484c6cu; recomp_jump(c, 0x484c6eu); return;
}
__attribute__((noinline)) void fn_00484c6e(X86 *RECOMP_CTX c) {
    {   /* 00484c6e CALL 0x4cd4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484c73u);
        recomp_call(c, 0x4cd4d0u);
    }
    c->eip = 0x484c6eu; recomp_jump(c, 0x484c73u); return;
}
__attribute__((noinline)) void fn_00484c73(X86 *RECOMP_CTX c) {
    {   /* 00484c73 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484c75u; recomp_jump(c, 0x484c9au); return; }  /* 00484c75 JE 0x484c9a */
    c->eip = 0x484c75u; recomp_jump(c, 0x484c77u); return;
}
__attribute__((noinline)) void fn_00484c77(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 00484c77 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 00484c7a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484c7cu; recomp_jump(c, 0x484c85u); return; }  /* 00484c7c JE 0x484c85 */
    c->eip = 0x484c7cu; recomp_jump(c, 0x484c7eu); return;
}
__attribute__((noinline)) void fn_00484c7e(X86 *RECOMP_CTX c) {
    {   /* 00484c7e CALL 0x4cd4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484c83u);
        recomp_call(c, 0x4cd4d0u);
    }
    c->eip = 0x484c7eu; recomp_jump(c, 0x484c83u); return;
}
__attribute__((noinline)) void fn_00484c83(X86 *RECOMP_CTX c) {
    c->eip = 0x484c83u; recomp_jump(c, 0x484c87u); return;  /* 00484c83 JMP 0x484c87 */
}
__attribute__((noinline)) void fn_00484c85(X86 *RECOMP_CTX c) {
    {   /* 00484c85 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484c85u; recomp_jump(c, 0x484c87u); return;
}
__attribute__((noinline)) void fn_00484c87(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 00484c87 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 00484c8a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00484c8b MOV ECX,EAX */
    {   /* 00484c8d CALL 0x463770 */
        c->r[4] -= 4; wr32(c->r[4], 0x484c92u);
        recomp_call(c, 0x463770u);
    }
    c->eip = 0x484c8du; recomp_jump(c, 0x484c92u); return;
}
__attribute__((noinline)) void fn_00484c92(X86 *RECOMP_CTX c) {
    {   /* 00484c92 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484c94u; recomp_jump(c, 0x484fd9u); return; }  /* 00484c94 JNE 0x484fd9 */
    c->eip = 0x484c94u; recomp_jump(c, 0x484c9au); return;
}
__attribute__((noinline)) void fn_00484c9a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00484c9a MOV ECX,EBX */
    {   /* 00484c9c CALL 0x47d610 */
        c->r[4] -= 4; wr32(c->r[4], 0x484ca1u);
        recomp_call(c, 0x47d610u);
    }
    c->eip = 0x484c9cu; recomp_jump(c, 0x484ca1u); return;
}
__attribute__((noinline)) void fn_00484ca1(X86 *RECOMP_CTX c) {
    {   /* 00484ca1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484ca3u; recomp_jump(c, 0x484ddeu); return; }  /* 00484ca3 JE 0x484dde */
    c->eip = 0x484ca3u; recomp_jump(c, 0x484ca9u); return;
}
__attribute__((noinline)) void fn_00484ca9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00484ca9 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[3] = rd32(c->r[2]);  /* 00484cad MOV EBX,dword ptr [EDX] */
    {   /* 00484caf TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 00484cb1 MOV dword ptr [ESP + 0x38],0x0 */
    if (c->eflags_zf) { c->eip = 0x484cb9u; recomp_jump(c, 0x484d20u); return; }  /* 00484cb9 JE 0x484d20 */
    c->eip = 0x484cb9u; recomp_jump(c, 0x484cbbu); return;
}
__attribute__((noinline)) void fn_00484cbb(X86 *RECOMP_CTX c) {
    c->eip = 0x484cbbu; recomp_jump(c, 0x484cc0u); return;  /* 00484cbb JMP 0x484cc0 */
}
__attribute__((noinline)) void fn_00484cc0(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[3]);  /* 00484cc0 MOV EBP,dword ptr [EBX] */
    {   /* 00484cc2 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484cc4u; recomp_jump(c, 0x484d20u); return; }  /* 00484cc4 JE 0x484d20 */
    c->eip = 0x484cc4u; recomp_jump(c, 0x484cc6u); return;
}
__attribute__((noinline)) void fn_00484cc6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 00484cc6 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 00484cca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00484ccb MOV ECX,EBP */
    {   /* 00484ccd CALL 0x41d210 */
        c->r[4] -= 4; wr32(c->r[4], 0x484cd2u);
        recomp_call(c, 0x41d210u);
    }
    c->eip = 0x484ccdu; recomp_jump(c, 0x484cd2u); return;
}
__attribute__((noinline)) void fn_00484cd2(X86 *RECOMP_CTX c) {
    {   /* 00484cd2 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(c->r[6]);  /* 00484cd4 MOV EDI,dword ptr [ESI] */
    if (c->eflags_zf) { c->eip = 0x484cd6u; recomp_jump(c, 0x484d05u); return; }  /* 00484cd6 JE 0x484d05 */
    c->eip = 0x484cd6u; recomp_jump(c, 0x484cd8u); return;
}
__attribute__((noinline)) void fn_00484cd8(X86 *RECOMP_CTX c) {
    {   /* 00484cd8 CMP dword ptr [EDI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x484cdbu; recomp_jump(c, 0x484d03u); return; }  /* 00484cdb JE 0x484d03 */
    c->eip = 0x484cdbu; recomp_jump(c, 0x484cddu); return;
}
__attribute__((noinline)) void fn_00484cdd(X86 *RECOMP_CTX c) {
    {   /* 00484cdd PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484cdf CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484ce4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x484cdfu; recomp_jump(c, 0x484ce4u); return;
}
__attribute__((noinline)) void fn_00484ce4(X86 *RECOMP_CTX c) {
    {   /* 00484ce4 ADD ESP,0x4 */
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
    {   /* 00484ce7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484ce9u; recomp_jump(c, 0x484cf8u); return; }  /* 00484ce9 JE 0x484cf8 */
    c->eip = 0x484ce9u; recomp_jump(c, 0x484cebu); return;
}
__attribute__((noinline)) void fn_00484ceb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 00484ceb MOV ECX,dword ptr [EDI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00484ced MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 00484cef MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x484cf6u; recomp_jump(c, 0x484cfau); return;  /* 00484cf6 JMP 0x484cfa */
}
__attribute__((noinline)) void fn_00484cf8(X86 *RECOMP_CTX c) {
    {   /* 00484cf8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484cf8u; recomp_jump(c, 0x484cfau); return;
}
__attribute__((noinline)) void fn_00484cfa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 00484cfa MOV EDX,dword ptr [EDI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00484cfd MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 00484d00 MOV dword ptr [EDI + 0x4],EAX */
    c->eip = 0x484d00u; recomp_jump(c, 0x484d03u); return;
}
__attribute__((noinline)) void fn_00484d03(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[5]));  /* 00484d03 MOV dword ptr [EDI],EBP */
    c->eip = 0x484d03u; recomp_jump(c, 0x484d05u); return;
}
__attribute__((noinline)) void fn_00484d05(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 00484d05 MOV EBX,dword ptr [EBX + 0x4] */
    c->r[1] = c->r[5];  /* 00484d08 MOV ECX,EBP */
    {   /* 00484d0a CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x484d0fu);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x484d0au; recomp_jump(c, 0x484d0fu); return;
}
__attribute__((noinline)) void fn_00484d0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 00484d0f MOV ECX,dword ptr [ESP + 0x38] */
    c->r[0] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 00484d13 MOVSX EAX,AX */
    {   /* 00484d16 ADD ECX,EAX */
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
    {   /* 00484d18 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 00484d1a MOV dword ptr [ESP + 0x38],ECX */
    if (!c->eflags_zf) { c->eip = 0x484d1eu; recomp_jump(c, 0x484cc0u); return; }  /* 00484d1e JNE 0x484cc0 */
    c->eip = 0x484d1eu; recomp_jump(c, 0x484d20u); return;
}
__attribute__((noinline)) void fn_00484d20(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 00484d20 MOV EDI,dword ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 00484d24 MOV EAX,dword ptr [EDI + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00484d27 MOV dword ptr [ESI + 0x8],EAX */
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 00484d2a MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 00484d2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00484d2f MOV ECX,ESI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 00484d31 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 00484d34 CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x484d39u);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x484d34u; recomp_jump(c, 0x484d39u); return;
}
__attribute__((noinline)) void fn_00484d39(X86 *RECOMP_CTX c) {
    {   /* 00484d39 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484d3bu; recomp_jump(c, 0x484da0u); return; }  /* 00484d3b JNE 0x484da0 */
    c->eip = 0x484d3bu; recomp_jump(c, 0x484d3du); return;
}
__attribute__((noinline)) void fn_00484d3d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 00484d3d MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 00484d41 CMP ECX,dword ptr [EDI + 0x4] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[7] + 0x4u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x484d44u; recomp_jump(c, 0x484da0u); return; }  /* 00484d44 JGE 0x484da0 */
    c->eip = 0x484d44u; recomp_jump(c, 0x484d46u); return;
}
__attribute__((noinline)) void fn_00484d46(X86 *RECOMP_CTX c) {
    {   /* 00484d46 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484d48 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484d4du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x484d48u; recomp_jump(c, 0x484d4du); return;
}
__attribute__((noinline)) void fn_00484d4d(X86 *RECOMP_CTX c) {
    {   /* 00484d4d ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00484d50 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 00484d54 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x2u));  /* 00484d56 MOV dword ptr [ESP + 0x28],0x2 */
    if (c->eflags_zf) { c->eip = 0x484d5eu; recomp_jump(c, 0x484d6bu); return; }  /* 00484d5e JE 0x484d6b */
    c->eip = 0x484d5eu; recomp_jump(c, 0x484d60u); return;
}
__attribute__((noinline)) void fn_00484d60(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00484d60 MOV ECX,EAX */
    {   /* 00484d62 CALL 0x41fd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x484d67u);
        recomp_call(c, 0x41fd70u);
    }
    c->eip = 0x484d62u; recomp_jump(c, 0x484d67u); return;
}
__attribute__((noinline)) void fn_00484d67(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00484d67 MOV EDI,EAX */
    c->eip = 0x484d69u; recomp_jump(c, 0x484d6du); return;  /* 00484d69 JMP 0x484d6d */
}
__attribute__((noinline)) void fn_00484d6b(X86 *RECOMP_CTX c) {
    {   /* 00484d6b XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484d6bu; recomp_jump(c, 0x484d6du); return;
}
__attribute__((noinline)) void fn_00484d6d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 00484d6d MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 00484d71 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00484d72 MOV ECX,EDI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xffffffffu));  /* 00484d74 MOV dword ptr [ESP + 0x2c],0xffffffff */
    {   /* 00484d7c CALL 0x41d210 */
        c->r[4] -= 4; wr32(c->r[4], 0x484d81u);
        recomp_call(c, 0x41d210u);
    }
    c->eip = 0x484d7cu; recomp_jump(c, 0x484d81u); return;
}
__attribute__((noinline)) void fn_00484d81(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00484d81 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00484d85 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[0] + 0x4u))) & 0xffffu);  /* 00484d87 MOV CX,word ptr [EAX + 0x4] */
    {   /* 00484d8b SUB CX,word ptr [ESP + 0x38] */
        uint32_t a_ = (uint16_t)c->r[1], b_ = rd16((c->r[4] + 0x38u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[1] = (c->r[1] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00484d90 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00484d91 MOV ECX,EDI */
    {   /* 00484d93 CALL 0x420790 */
        c->r[4] -= 4; wr32(c->r[4], 0x484d98u);
        recomp_call(c, 0x420790u);
    }
    c->eip = 0x484d93u; recomp_jump(c, 0x484d98u); return;
}
__attribute__((noinline)) void fn_00484d98(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00484d98 MOV ECX,dword ptr [ESI] */
    {   /* 00484d9a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484d9b CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x484da0u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x484d9bu; recomp_jump(c, 0x484da0u); return;
}
__attribute__((noinline)) void fn_00484da0(X86 *RECOMP_CTX c) {
    {   /* 00484da0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00484da2 MOV ECX,ESI */
    {   /* 00484da4 CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x484da9u);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x484da4u; recomp_jump(c, 0x484da9u); return;
}
__attribute__((noinline)) void fn_00484da9(X86 *RECOMP_CTX c) {
    {   /* 00484da9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484dabu; recomp_jump(c, 0x484dbeu); return; }  /* 00484dab JNE 0x484dbe */
    c->eip = 0x484dabu; recomp_jump(c, 0x484dadu); return;
}
__attribute__((noinline)) void fn_00484dad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00484dad MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00484db1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484db3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484db4 CALL 0x480950 */
        c->r[4] -= 4; wr32(c->r[4], 0x484db9u);
        recomp_call(c, 0x480950u);
    }
    c->eip = 0x484db4u; recomp_jump(c, 0x484db9u); return;
}
__attribute__((noinline)) void fn_00484db9(X86 *RECOMP_CTX c) {
    c->eip = 0x484db9u; recomp_jump(c, 0x48501bu); return;  /* 00484db9 JMP 0x48501b */
}
__attribute__((noinline)) void fn_00484dbe(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00484dbe MOV EDX,dword ptr [ESI] */
    c->r[1] = rd32(c->r[2]);  /* 00484dc0 MOV ECX,dword ptr [EDX] */
    {   /* 00484dc2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484dc4u; recomp_jump(c, 0x484dcbu); return; }  /* 00484dc4 JE 0x484dcb */
    c->eip = 0x484dc4u; recomp_jump(c, 0x484dc6u); return;
}
__attribute__((noinline)) void fn_00484dc6(X86 *RECOMP_CTX c) {
    {   /* 00484dc6 CALL 0x420330 */
        c->r[4] -= 4; wr32(c->r[4], 0x484dcbu);
        recomp_call(c, 0x420330u);
    }
    c->eip = 0x484dc6u; recomp_jump(c, 0x484dcbu); return;
}
__attribute__((noinline)) void fn_00484dcb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00484dcb MOV ECX,dword ptr [ESI] */
    {   /* 00484dcd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484dcfu; recomp_jump(c, 0x484dd6u); return; }  /* 00484dcf JE 0x484dd6 */
    c->eip = 0x484dcfu; recomp_jump(c, 0x484dd1u); return;
}
__attribute__((noinline)) void fn_00484dd1(X86 *RECOMP_CTX c) {
    {   /* 00484dd1 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x484dd6u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x484dd1u; recomp_jump(c, 0x484dd6u); return;
}
__attribute__((noinline)) void fn_00484dd6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00484dd6 MOV EAX,dword ptr [ESI] */
    {   /* 00484dd8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x484dd9u; recomp_jump(c, 0x485007u); return;  /* 00484dd9 JMP 0x485007 */
}
__attribute__((noinline)) void fn_00484dde(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[3]);  /* 00484dde MOV EBP,dword ptr [EBX] */
    {   /* 00484de0 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00484de2 CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x484de4u; recomp_jump(c, 0x484f6eu); return; }  /* 00484de4 JE 0x484f6e */
    c->eip = 0x484de4u; recomp_jump(c, 0x484deau); return;
}
__attribute__((noinline)) void fn_00484dea(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[7]));  /* 00484dea MOV dword ptr [ESP + 0x38],EDI */
    c->r[7] = c->r[7];  /* 00484dee MOV EDI,EDI */
    c->eip = 0x484deeu; recomp_jump(c, 0x484df0u); return;
}
__attribute__((noinline)) void fn_00484df0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00484df0 MOV EAX,dword ptr [EBP] */
    {   /* 00484df3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484df5u; recomp_jump(c, 0x484e27u); return; }  /* 00484df5 JE 0x484e27 */
    c->eip = 0x484df5u; recomp_jump(c, 0x484df7u); return;
}
__attribute__((noinline)) void fn_00484df7(X86 *RECOMP_CTX c) {
    {   /* 00484df7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484df9u; recomp_jump(c, 0x484e2fu); return; }  /* 00484df9 JNE 0x484e2f */
    c->eip = 0x484df9u; recomp_jump(c, 0x484dfbu); return;
}
__attribute__((noinline)) void fn_00484dfb(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00484dfb MOV EDI,EAX */
    c->r[1] = c->r[7];  /* 00484dfd MOV ECX,EDI */
    {   /* 00484dff CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x484e04u);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x484dffu; recomp_jump(c, 0x484e04u); return;
}
__attribute__((noinline)) void fn_00484e04(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 00484e04 MOVSX ECX,AX */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 00484e07 MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 00484e0b ADD EAX,ECX */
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
    {   /* 00484e0d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00484e0f MOV ECX,EDI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[0]));  /* 00484e11 MOV dword ptr [ESP + 0x3c],EAX */
    {   /* 00484e15 CALL 0x41e5c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484e1au);
        recomp_call(c, 0x41e5c0u);
    }
    c->eip = 0x484e15u; recomp_jump(c, 0x484e1au); return;
}
__attribute__((noinline)) void fn_00484e1a(X86 *RECOMP_CTX c) {
    {   /* 00484e1a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484e1cu; recomp_jump(c, 0x484e20u); return; }  /* 00484e1c JNE 0x484e20 */
    c->eip = 0x484e1cu; recomp_jump(c, 0x484e1eu); return;
}
__attribute__((noinline)) void fn_00484e1e(X86 *RECOMP_CTX c) {
    {   /* 00484e1e XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484e1eu; recomp_jump(c, 0x484e20u); return;
}
__attribute__((noinline)) void fn_00484e20(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 00484e20 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 00484e23 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484e25u; recomp_jump(c, 0x484df0u); return; }  /* 00484e25 JNE 0x484df0 */
    c->eip = 0x484e25u; recomp_jump(c, 0x484e27u); return;
}
__attribute__((noinline)) void fn_00484e27(X86 *RECOMP_CTX c) {
    {   /* 00484e27 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484e29u; recomp_jump(c, 0x484eccu); return; }  /* 00484e29 JE 0x484ecc */
    c->eip = 0x484e29u; recomp_jump(c, 0x484e2fu); return;
}
__attribute__((noinline)) void fn_00484e2f(X86 *RECOMP_CTX c) {
    {   /* 00484e2f CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_zf) { c->eip = 0x484e32u; recomp_jump(c, 0x484e55u); return; }  /* 00484e32 JNE 0x484e55 */
    c->eip = 0x484e32u; recomp_jump(c, 0x484e34u); return;
}
__attribute__((noinline)) void fn_00484e34(X86 *RECOMP_CTX c) {
    {   /* 00484e34 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484e36 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484e3bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x484e36u; recomp_jump(c, 0x484e3bu); return;
}
__attribute__((noinline)) void fn_00484e3b(X86 *RECOMP_CTX c) {
    {   /* 00484e3b ADD ESP,0x4 */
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
    {   /* 00484e3e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x484e40u; recomp_jump(c, 0x484e51u); return; }  /* 00484e40 JE 0x484e51 */
    c->eip = 0x484e40u; recomp_jump(c, 0x484e42u); return;
}
__attribute__((noinline)) void fn_00484e42(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(0x0u));  /* 00484e42 MOV dword ptr [EAX],0x0 */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 00484e48 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x484e4fu; recomp_jump(c, 0x484e53u); return;  /* 00484e4f JMP 0x484e53 */
}
__attribute__((noinline)) void fn_00484e51(X86 *RECOMP_CTX c) {
    {   /* 00484e51 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484e51u; recomp_jump(c, 0x484e53u); return;
}
__attribute__((noinline)) void fn_00484e53(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 00484e53 MOV dword ptr [ESI],EAX */
    c->eip = 0x484e53u; recomp_jump(c, 0x484e55u); return;
}
__attribute__((noinline)) void fn_00484e55(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x34u));  /* 00484e55 MOV EBP,dword ptr [ESP + 0x34] */
    {   /* 00484e59 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00484e5a MOV ECX,EDI */
    {   /* 00484e5c CALL 0x41d210 */
        c->r[4] -= 4; wr32(c->r[4], 0x484e61u);
        recomp_call(c, 0x41d210u);
    }
    c->eip = 0x484e5cu; recomp_jump(c, 0x484e61u); return;
}
__attribute__((noinline)) void fn_00484e61(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00484e61 MOV ECX,dword ptr [ESI] */
    {   /* 00484e63 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484e64 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x484e69u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x484e64u; recomp_jump(c, 0x484e69u); return;
}
__attribute__((noinline)) void fn_00484e69(X86 *RECOMP_CTX c) {
    {   /* 00484e69 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00484e6b MOV ECX,ESI */
    {   /* 00484e6d CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x484e72u);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x484e6du; recomp_jump(c, 0x484e72u); return;
}
__attribute__((noinline)) void fn_00484e72(X86 *RECOMP_CTX c) {
    {   /* 00484e72 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x484e74u; recomp_jump(c, 0x484f1du); return; }  /* 00484e74 JNE 0x484f1d */
    c->eip = 0x484e74u; recomp_jump(c, 0x484e7au); return;
}
__attribute__((noinline)) void fn_00484e7a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 00484e7a MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 00484e7e CMP EDX,dword ptr [EBX + 0x4] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[3] + 0x4u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x484e81u; recomp_jump(c, 0x484f1du); return; }  /* 00484e81 JGE 0x484f1d */
    c->eip = 0x484e81u; recomp_jump(c, 0x484e87u); return;
}
__attribute__((noinline)) void fn_00484e87(X86 *RECOMP_CTX c) {
    {   /* 00484e87 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484e89 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484e8eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x484e89u; recomp_jump(c, 0x484e8eu); return;
}
__attribute__((noinline)) void fn_00484e8e(X86 *RECOMP_CTX c) {
    {   /* 00484e8e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00484e91 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 00484e95 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x3u));  /* 00484e97 MOV dword ptr [ESP + 0x28],0x3 */
    if (c->eflags_zf) { c->eip = 0x484e9fu; recomp_jump(c, 0x484eacu); return; }  /* 00484e9f JE 0x484eac */
    c->eip = 0x484e9fu; recomp_jump(c, 0x484ea1u); return;
}
__attribute__((noinline)) void fn_00484ea1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00484ea1 MOV ECX,EAX */
    {   /* 00484ea3 CALL 0x41fd70 */
        c->r[4] -= 4; wr32(c->r[4], 0x484ea8u);
        recomp_call(c, 0x41fd70u);
    }
    c->eip = 0x484ea3u; recomp_jump(c, 0x484ea8u); return;
}
__attribute__((noinline)) void fn_00484ea8(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00484ea8 MOV EDI,EAX */
    c->eip = 0x484eaau; recomp_jump(c, 0x484eaeu); return;  /* 00484eaa JMP 0x484eae */
}
__attribute__((noinline)) void fn_00484eac(X86 *RECOMP_CTX c) {
    {   /* 00484eac XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x484eacu; recomp_jump(c, 0x484eaeu); return;
}
__attribute__((noinline)) void fn_00484eae(X86 *RECOMP_CTX c) {
    {   /* 00484eae PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00484eaf MOV ECX,EDI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xffffffffu));  /* 00484eb1 MOV dword ptr [ESP + 0x2c],0xffffffff */
    {   /* 00484eb9 CALL 0x41d210 */
        c->r[4] -= 4; wr32(c->r[4], 0x484ebeu);
        recomp_call(c, 0x41d210u);
    }
    c->eip = 0x484eb9u; recomp_jump(c, 0x484ebeu); return;
}
__attribute__((noinline)) void fn_00484ebe(X86 *RECOMP_CTX c) {
    {   /* 00484ebe XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[3] + 0x4u))) & 0xffffu);  /* 00484ec0 MOV AX,word ptr [EBX + 0x4] */
    {   /* 00484ec4 SUB AX,word ptr [ESP + 0x38] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[4] + 0x38u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[0] = (c->r[0] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00484ec9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x484ecau; recomp_jump(c, 0x484f0eu); return;  /* 00484eca JMP 0x484f0e */
}
__attribute__((noinline)) void fn_00484ecc(X86 *RECOMP_CTX c) {
    {   /* 00484ecc PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00484ece CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x484ed3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x484eceu; recomp_jump(c, 0x484ed3u); return;
}
__attribute__((noinline)) void fn_00484ed3(X86 *RECOMP_CTX c) {
    {   /* 00484ed3 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 00484ed6 MOV dword ptr [ESP + 0x38],EAX */
    {   /* 00484eda TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 00484edc MOV dword ptr [ESP + 0x28],0x4 */
    if (c->eflags_zf) { c->eip = 0x484ee4u; recomp_jump(c, 0x484ef1u); return; }  /* 00484ee4 JE 0x484ef1 */
    c->eip = 0x484ee4u; recomp_jump(c, 0x484ee6u); return;
}
bool unit_004844a8(X86* c, uint32_t va) {
    switch (va) {
    case 0x4844a8: fn_004844a8(c); return true;
    case 0x4844aa: fn_004844aa(c); return true;
    case 0x4844b3: fn_004844b3(c); return true;
    case 0x4844b5: fn_004844b5(c); return true;
    case 0x4844be: fn_004844be(c); return true;
    case 0x4844c6: fn_004844c6(c); return true;
    case 0x4844cd: fn_004844cd(c); return true;
    case 0x4844d1: fn_004844d1(c); return true;
    case 0x4844dd: fn_004844dd(c); return true;
    case 0x4844e4: fn_004844e4(c); return true;
    case 0x4844eb: fn_004844eb(c); return true;
    case 0x4844f3: fn_004844f3(c); return true;
    case 0x4844fa: fn_004844fa(c); return true;
    case 0x48450d: fn_0048450d(c); return true;
    case 0x484514: fn_00484514(c); return true;
    case 0x484518: fn_00484518(c); return true;
    case 0x48451a: fn_0048451a(c); return true;
    case 0x484525: fn_00484525(c); return true;
    case 0x484530: fn_00484530(c); return true;
    case 0x484539: fn_00484539(c); return true;
    case 0x48453d: fn_0048453d(c); return true;
    case 0x484546: fn_00484546(c); return true;
    case 0x484550: fn_00484550(c); return true;
    case 0x484552: fn_00484552(c); return true;
    case 0x48455c: fn_0048455c(c); return true;
    case 0x484560: fn_00484560(c); return true;
    case 0x484567: fn_00484567(c); return true;
    case 0x48456e: fn_0048456e(c); return true;
    case 0x484581: fn_00484581(c); return true;
    case 0x484588: fn_00484588(c); return true;
    case 0x48458c: fn_0048458c(c); return true;
    case 0x48458e: fn_0048458e(c); return true;
    case 0x48459d: fn_0048459d(c); return true;
    case 0x4845a8: fn_004845a8(c); return true;
    case 0x4845b1: fn_004845b1(c); return true;
    case 0x4845b5: fn_004845b5(c); return true;
    case 0x4845be: fn_004845be(c); return true;
    case 0x4845c5: fn_004845c5(c); return true;
    case 0x4845d8: fn_004845d8(c); return true;
    case 0x4845f0: fn_004845f0(c); return true;
    case 0x484605: fn_00484605(c); return true;
    case 0x48460c: fn_0048460c(c); return true;
    case 0x48461a: fn_0048461a(c); return true;
    case 0x484620: fn_00484620(c); return true;
    case 0x484625: fn_00484625(c); return true;
    case 0x484626: fn_00484626(c); return true;
    case 0x48462d: fn_0048462d(c); return true;
    case 0x484639: fn_00484639(c); return true;
    case 0x484640: fn_00484640(c); return true;
    case 0x484645: fn_00484645(c); return true;
    case 0x484646: fn_00484646(c); return true;
    case 0x48464d: fn_0048464d(c); return true;
    case 0x484655: fn_00484655(c); return true;
    case 0x484661: fn_00484661(c); return true;
    case 0x484675: fn_00484675(c); return true;
    case 0x484698: fn_00484698(c); return true;
    case 0x4846a0: fn_004846a0(c); return true;
    case 0x4846a2: fn_004846a2(c); return true;
    case 0x4846a6: fn_004846a6(c); return true;
    case 0x4846b3: fn_004846b3(c); return true;
    case 0x4846c2: fn_004846c2(c); return true;
    case 0x4846c7: fn_004846c7(c); return true;
    case 0x4846c8: fn_004846c8(c); return true;
    case 0x4846cf: fn_004846cf(c); return true;
    case 0x4846d3: fn_004846d3(c); return true;
    case 0x4846e3: fn_004846e3(c); return true;
    case 0x4846e5: fn_004846e5(c); return true;
    case 0x4846f0: fn_004846f0(c); return true;
    case 0x4846fa: fn_004846fa(c); return true;
    case 0x484701: fn_00484701(c); return true;
    case 0x48470b: fn_0048470b(c); return true;
    case 0x48471a: fn_0048471a(c); return true;
    case 0x484724: fn_00484724(c); return true;
    case 0x484730: fn_00484730(c); return true;
    case 0x48473f: fn_0048473f(c); return true;
    case 0x48474d: fn_0048474d(c); return true;
    case 0x48475c: fn_0048475c(c); return true;
    case 0x484760: fn_00484760(c); return true;
    case 0x484765: fn_00484765(c); return true;
    case 0x484771: fn_00484771(c); return true;
    case 0x484776: fn_00484776(c); return true;
    case 0x484777: fn_00484777(c); return true;
    case 0x48477e: fn_0048477e(c); return true;
    case 0x484788: fn_00484788(c); return true;
    case 0x484791: fn_00484791(c); return true;
    case 0x484796: fn_00484796(c); return true;
    case 0x484797: fn_00484797(c); return true;
    case 0x48479e: fn_0048479e(c); return true;
    case 0x4847a2: fn_004847a2(c); return true;
    case 0x4847b2: fn_004847b2(c); return true;
    case 0x4847c2: fn_004847c2(c); return true;
    case 0x4847cc: fn_004847cc(c); return true;
    case 0x4847d6: fn_004847d6(c); return true;
    case 0x4847e1: fn_004847e1(c); return true;
    case 0x4847e5: fn_004847e5(c); return true;
    case 0x4847ef: fn_004847ef(c); return true;
    case 0x4847ff: fn_004847ff(c); return true;
    case 0x484800: fn_00484800(c); return true;
    case 0x484805: fn_00484805(c); return true;
    case 0x484806: fn_00484806(c); return true;
    case 0x48480d: fn_0048480d(c); return true;
    case 0x484819: fn_00484819(c); return true;
    case 0x484828: fn_00484828(c); return true;
    case 0x484838: fn_00484838(c); return true;
    case 0x484845: fn_00484845(c); return true;
    case 0x484860: fn_00484860(c); return true;
    case 0x484889: fn_00484889(c); return true;
    case 0x48488e: fn_0048488e(c); return true;
    case 0x484890: fn_00484890(c); return true;
    case 0x484892: fn_00484892(c); return true;
    case 0x48489f: fn_0048489f(c); return true;
    case 0x4848a1: fn_004848a1(c); return true;
    case 0x4848a5: fn_004848a5(c); return true;
    case 0x4848b5: fn_004848b5(c); return true;
    case 0x4848ca: fn_004848ca(c); return true;
    case 0x4848d3: fn_004848d3(c); return true;
    case 0x4848da: fn_004848da(c); return true;
    case 0x4848e4: fn_004848e4(c); return true;
    case 0x4848e9: fn_004848e9(c); return true;
    case 0x4848f0: fn_004848f0(c); return true;
    case 0x4848f7: fn_004848f7(c); return true;
    case 0x484906: fn_00484906(c); return true;
    case 0x484908: fn_00484908(c); return true;
    case 0x48490a: fn_0048490a(c); return true;
    case 0x484912: fn_00484912(c); return true;
    case 0x48491e: fn_0048491e(c); return true;
    case 0x484920: fn_00484920(c); return true;
    case 0x484924: fn_00484924(c); return true;
    case 0x48492a: fn_0048492a(c); return true;
    case 0x48492f: fn_0048492f(c); return true;
    case 0x484933: fn_00484933(c); return true;
    case 0x484936: fn_00484936(c); return true;
    case 0x48493a: fn_0048493a(c); return true;
    case 0x484941: fn_00484941(c); return true;
    case 0x484945: fn_00484945(c); return true;
    case 0x48494f: fn_0048494f(c); return true;
    case 0x484955: fn_00484955(c); return true;
    case 0x48495c: fn_0048495c(c); return true;
    case 0x484963: fn_00484963(c); return true;
    case 0x484967: fn_00484967(c); return true;
    case 0x48496e: fn_0048496e(c); return true;
    case 0x484975: fn_00484975(c); return true;
    case 0x48497b: fn_0048497b(c); return true;
    case 0x484980: fn_00484980(c); return true;
    case 0x484987: fn_00484987(c); return true;
    case 0x48498c: fn_0048498c(c); return true;
    case 0x484990: fn_00484990(c); return true;
    case 0x484997: fn_00484997(c); return true;
    case 0x484999: fn_00484999(c); return true;
    case 0x4849a0: fn_004849a0(c); return true;
    case 0x4849a5: fn_004849a5(c); return true;
    case 0x4849b0: fn_004849b0(c); return true;
    case 0x4849b2: fn_004849b2(c); return true;
    case 0x4849b6: fn_004849b6(c); return true;
    case 0x4849be: fn_004849be(c); return true;
    case 0x4849c2: fn_004849c2(c); return true;
    case 0x4849ca: fn_004849ca(c); return true;
    case 0x4849d3: fn_004849d3(c); return true;
    case 0x4849d7: fn_004849d7(c); return true;
    case 0x4849e1: fn_004849e1(c); return true;
    case 0x4849e6: fn_004849e6(c); return true;
    case 0x4849eb: fn_004849eb(c); return true;
    case 0x4849f2: fn_004849f2(c); return true;
    case 0x4849fa: fn_004849fa(c); return true;
    case 0x484a00: fn_00484a00(c); return true;
    case 0x484a02: fn_00484a02(c); return true;
    case 0x484a06: fn_00484a06(c); return true;
    case 0x484a0d: fn_00484a0d(c); return true;
    case 0x484a19: fn_00484a19(c); return true;
    case 0x484a1c: fn_00484a1c(c); return true;
    case 0x484a26: fn_00484a26(c); return true;
    case 0x484a2d: fn_00484a2d(c); return true;
    case 0x484a31: fn_00484a31(c); return true;
    case 0x484a3b: fn_00484a3b(c); return true;
    case 0x484a40: fn_00484a40(c); return true;
    case 0x484a4a: fn_00484a4a(c); return true;
    case 0x484a50: fn_00484a50(c); return true;
    case 0x484a5a: fn_00484a5a(c); return true;
    case 0x484a61: fn_00484a61(c); return true;
    case 0x484a6d: fn_00484a6d(c); return true;
    case 0x484a72: fn_00484a72(c); return true;
    case 0x484a7c: fn_00484a7c(c); return true;
    case 0x484a80: fn_00484a80(c); return true;
    case 0x484a87: fn_00484a87(c); return true;
    case 0x484a96: fn_00484a96(c); return true;
    case 0x484a9d: fn_00484a9d(c); return true;
    case 0x484a9f: fn_00484a9f(c); return true;
    case 0x484aa9: fn_00484aa9(c); return true;
    case 0x484aaf: fn_00484aaf(c); return true;
    case 0x484ab4: fn_00484ab4(c); return true;
    case 0x484abc: fn_00484abc(c); return true;
    case 0x484ac3: fn_00484ac3(c); return true;
    case 0x484ac8: fn_00484ac8(c); return true;
    case 0x484acf: fn_00484acf(c); return true;
    case 0x484ad0: fn_00484ad0(c); return true;
    case 0x484ad7: fn_00484ad7(c); return true;
    case 0x484ae4: fn_00484ae4(c); return true;
    case 0x484ae9: fn_00484ae9(c); return true;
    case 0x484af0: fn_00484af0(c); return true;
    case 0x484af7: fn_00484af7(c); return true;
    case 0x484b06: fn_00484b06(c); return true;
    case 0x484b08: fn_00484b08(c); return true;
    case 0x484b0a: fn_00484b0a(c); return true;
    case 0x484b11: fn_00484b11(c); return true;
    case 0x484b2a: fn_00484b2a(c); return true;
    case 0x484b32: fn_00484b32(c); return true;
    case 0x484b39: fn_00484b39(c); return true;
    case 0x484b4c: fn_00484b4c(c); return true;
    case 0x484b53: fn_00484b53(c); return true;
    case 0x484b57: fn_00484b57(c); return true;
    case 0x484b59: fn_00484b59(c); return true;
    case 0x484b5e: fn_00484b5e(c); return true;
    case 0x484b6d: fn_00484b6d(c); return true;
    case 0x484b78: fn_00484b78(c); return true;
    case 0x484b80: fn_00484b80(c); return true;
    case 0x484b8c: fn_00484b8c(c); return true;
    case 0x484b8e: fn_00484b8e(c); return true;
    case 0x484b94: fn_00484b94(c); return true;
    case 0x484b9b: fn_00484b9b(c); return true;
    case 0x484ba0: fn_00484ba0(c); return true;
    case 0x484bac: fn_00484bac(c); return true;
    case 0x484bb8: fn_00484bb8(c); return true;
    case 0x484bbe: fn_00484bbe(c); return true;
    case 0x484bc6: fn_00484bc6(c); return true;
    case 0x484bcc: fn_00484bcc(c); return true;
    case 0x484bd2: fn_00484bd2(c); return true;
    case 0x484bd5: fn_00484bd5(c); return true;
    case 0x484bec: fn_00484bec(c); return true;
    case 0x484bfb: fn_00484bfb(c); return true;
    case 0x484bfd: fn_00484bfd(c); return true;
    case 0x484c01: fn_00484c01(c); return true;
    case 0x484c0d: fn_00484c0d(c); return true;
    case 0x484c14: fn_00484c14(c); return true;
    case 0x484c1b: fn_00484c1b(c); return true;
    case 0x484c27: fn_00484c27(c); return true;
    case 0x484c29: fn_00484c29(c); return true;
    case 0x484c2d: fn_00484c2d(c); return true;
    case 0x484c34: fn_00484c34(c); return true;
    case 0x484c3b: fn_00484c3b(c); return true;
    case 0x484c42: fn_00484c42(c); return true;
    case 0x484c44: fn_00484c44(c); return true;
    case 0x484c46: fn_00484c46(c); return true;
    case 0x484c58: fn_00484c58(c); return true;
    case 0x484c63: fn_00484c63(c); return true;
    case 0x484c6e: fn_00484c6e(c); return true;
    case 0x484c73: fn_00484c73(c); return true;
    case 0x484c77: fn_00484c77(c); return true;
    case 0x484c7e: fn_00484c7e(c); return true;
    case 0x484c83: fn_00484c83(c); return true;
    case 0x484c85: fn_00484c85(c); return true;
    case 0x484c87: fn_00484c87(c); return true;
    case 0x484c92: fn_00484c92(c); return true;
    case 0x484c9a: fn_00484c9a(c); return true;
    case 0x484ca1: fn_00484ca1(c); return true;
    case 0x484ca9: fn_00484ca9(c); return true;
    case 0x484cbb: fn_00484cbb(c); return true;
    case 0x484cc0: fn_00484cc0(c); return true;
    case 0x484cc6: fn_00484cc6(c); return true;
    case 0x484cd2: fn_00484cd2(c); return true;
    case 0x484cd8: fn_00484cd8(c); return true;
    case 0x484cdd: fn_00484cdd(c); return true;
    case 0x484ce4: fn_00484ce4(c); return true;
    case 0x484ceb: fn_00484ceb(c); return true;
    case 0x484cf8: fn_00484cf8(c); return true;
    case 0x484cfa: fn_00484cfa(c); return true;
    case 0x484d03: fn_00484d03(c); return true;
    case 0x484d05: fn_00484d05(c); return true;
    case 0x484d0f: fn_00484d0f(c); return true;
    case 0x484d20: fn_00484d20(c); return true;
    case 0x484d39: fn_00484d39(c); return true;
    case 0x484d3d: fn_00484d3d(c); return true;
    case 0x484d46: fn_00484d46(c); return true;
    case 0x484d4d: fn_00484d4d(c); return true;
    case 0x484d60: fn_00484d60(c); return true;
    case 0x484d67: fn_00484d67(c); return true;
    case 0x484d6b: fn_00484d6b(c); return true;
    case 0x484d6d: fn_00484d6d(c); return true;
    case 0x484d81: fn_00484d81(c); return true;
    case 0x484d98: fn_00484d98(c); return true;
    case 0x484da0: fn_00484da0(c); return true;
    case 0x484da9: fn_00484da9(c); return true;
    case 0x484dad: fn_00484dad(c); return true;
    case 0x484db9: fn_00484db9(c); return true;
    case 0x484dbe: fn_00484dbe(c); return true;
    case 0x484dc6: fn_00484dc6(c); return true;
    case 0x484dcb: fn_00484dcb(c); return true;
    case 0x484dd1: fn_00484dd1(c); return true;
    case 0x484dd6: fn_00484dd6(c); return true;
    case 0x484dde: fn_00484dde(c); return true;
    case 0x484dea: fn_00484dea(c); return true;
    case 0x484df0: fn_00484df0(c); return true;
    case 0x484df7: fn_00484df7(c); return true;
    case 0x484dfb: fn_00484dfb(c); return true;
    case 0x484e04: fn_00484e04(c); return true;
    case 0x484e1a: fn_00484e1a(c); return true;
    case 0x484e1e: fn_00484e1e(c); return true;
    case 0x484e20: fn_00484e20(c); return true;
    case 0x484e27: fn_00484e27(c); return true;
    case 0x484e2f: fn_00484e2f(c); return true;
    case 0x484e34: fn_00484e34(c); return true;
    case 0x484e3b: fn_00484e3b(c); return true;
    case 0x484e42: fn_00484e42(c); return true;
    case 0x484e51: fn_00484e51(c); return true;
    case 0x484e53: fn_00484e53(c); return true;
    case 0x484e55: fn_00484e55(c); return true;
    case 0x484e61: fn_00484e61(c); return true;
    case 0x484e69: fn_00484e69(c); return true;
    case 0x484e72: fn_00484e72(c); return true;
    case 0x484e7a: fn_00484e7a(c); return true;
    case 0x484e87: fn_00484e87(c); return true;
    case 0x484e8e: fn_00484e8e(c); return true;
    case 0x484ea1: fn_00484ea1(c); return true;
    case 0x484ea8: fn_00484ea8(c); return true;
    case 0x484eac: fn_00484eac(c); return true;
    case 0x484eae: fn_00484eae(c); return true;
    case 0x484ebe: fn_00484ebe(c); return true;
    case 0x484ecc: fn_00484ecc(c); return true;
    case 0x484ed3: fn_00484ed3(c); return true;
    default: return false;
    }
}
