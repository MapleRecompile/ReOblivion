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
__attribute__((noinline)) void fn_0092fc06(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0092fc06 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x92fc06u; recomp_jump(c, 0x92fc09u); return;
}
__attribute__((noinline)) void fn_0092fc09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0092fc09 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0092fc0c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fc0e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fc10 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fc12 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fc17u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x92fc12u; recomp_jump(c, 0x92fc17u); return;
}
__attribute__((noinline)) void fn_0092fc17(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0092fc17 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0092fc1a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x92fc1cu; recomp_jump(c, 0x92fc26u); return; }  /* 0092fc1c JNE 0x92fc26 */
    c->eip = 0x92fc1cu; recomp_jump(c, 0x92fc1eu); return;
}
__attribute__((noinline)) void fn_0092fc1e(X86 *RECOMP_CTX c) {
    {   /* 0092fc1e CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fc23u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x92fc1eu; recomp_jump(c, 0x92fc23u); return;
}
__attribute__((noinline)) void fn_0092fc23(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0092fc23 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x92fc23u; recomp_jump(c, 0x92fc26u); return;
}
__attribute__((noinline)) void fn_0092fc26(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0092fc26 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0092fc29 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fc2b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fc2d PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fc2f CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fc34u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x92fc2fu; recomp_jump(c, 0x92fc34u); return;
}
__attribute__((noinline)) void fn_0092fc34(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb503f0u);  /* 0092fc34 MOV ECX,dword ptr [0xb503f0] */
    c->r[2] = rd32(0xb50a78u);  /* 0092fc3a MOV EDX,dword ptr [0xb50a78] */
    c->r[0] = rd32(0xb4fd68u);  /* 0092fc40 MOV EAX,dword ptr [0xb4fd68] */
    wr32(0xb50408u, (uint32_t)(c->r[1]));  /* 0092fc45 MOV dword ptr [0xb50408],ECX */
    c->r[1] = rd32(0xb51100u);  /* 0092fc4b MOV ECX,dword ptr [0xb51100] */
    wr32(0xb51118u, (uint32_t)(c->r[1]));  /* 0092fc51 MOV dword ptr [0xb51118],ECX */
    {   /* 0092fc57 PUSH 0xb53ad0 */
        uint32_t v_ = 0xb53ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0092fc5c LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb50a90u, (uint32_t)(c->r[2]));  /* 0092fc60 MOV dword ptr [0xb50a90],EDX */
    wr32(0xb4fd80u, (uint32_t)(c->r[0]));  /* 0092fc66 MOV dword ptr [0xb4fd80],EAX */
    {   /* 0092fc6b CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fc70u);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x92fc6bu; recomp_jump(c, 0x92fc70u); return;
}
__attribute__((noinline)) void fn_0092fc70(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0092fc70 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0092fc74 CMP dword ptr [ESI + 0x18],EBX */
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
    if (!c->eflags_cf) { c->eip = 0x92fc77u; recomp_jump(c, 0x92feb5u); return; }  /* 0092fc77 JAE 0x92feb5 */
    c->eip = 0x92fc77u; recomp_jump(c, 0x92fc7du); return;
}
__attribute__((noinline)) void fn_0092fc7d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0092fc7d LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0092fc81 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fc82 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fc87u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x92fc82u; recomp_jump(c, 0x92fc87u); return;
}
__attribute__((noinline)) void fn_0092fc87(X86 *RECOMP_CTX c) {
    {   /* 0092fc87 ADD ESP,0x4 */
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
    {   /* 0092fc8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0092fc8b LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x66u));  /* 0092fc8f MOV byte ptr [ESP + 0x2c],0x66 */
    {   /* 0092fc94 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fc99u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x92fc94u; recomp_jump(c, 0x92fc99u); return;
}
__attribute__((noinline)) void fn_0092fc99(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0092fc99 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0092fc9d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0092fc9f MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x92fca4u; recomp_jump(c, 0x92fcbcu); return; }  /* 0092fca4 JE 0x92fcbc */
    c->eip = 0x92fca4u; recomp_jump(c, 0x92fca6u); return;
}
__attribute__((noinline)) void fn_0092fca6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0092fca6 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0092fca9 MOV ECX,EAX */
    {   /* 0092fcab ADD EAX,0x5c */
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
    {   /* 0092fcae DEC EDI */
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
    c->r[2] = c->r[7];  /* 0092fcaf MOV EDX,EDI */
    {   /* 0092fcb1 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0092fcb3 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x92fcb5u; recomp_jump(c, 0x92fcbcu); return; }  /* 0092fcb5 JNE 0x92fcbc */
    c->eip = 0x92fcb5u; recomp_jump(c, 0x92fcb7u); return;
}
__attribute__((noinline)) void fn_0092fcb7(X86 *RECOMP_CTX c) {
    {   /* 0092fcb7 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fcbcu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x92fcb7u; recomp_jump(c, 0x92fcbcu); return;
}
__attribute__((noinline)) void fn_0092fcbc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0092fcbc MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0092fcc0 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fcc2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fcc4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fcc6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fcc7 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fcccu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x92fcc7u; recomp_jump(c, 0x92fcccu); return;
}
__attribute__((noinline)) void fn_0092fccc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 0092fccc MOV EAX,dword ptr [ESI + 0x14] */
    {   /* 0092fccf ADD ESP,0x10 */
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
    {   /* 0092fcd2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fcd3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0092fcd4 MOV ECX,ESI */
    {   /* 0092fcd6 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fcdbu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x92fcd6u; recomp_jump(c, 0x92fcdbu); return;
}
__attribute__((noinline)) void fn_0092fcdb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x1cu);  /* 0092fcdb LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0092fcdf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fce0 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fce5u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x92fce0u; recomp_jump(c, 0x92fce5u); return;
}
__attribute__((noinline)) void fn_0092fce5(X86 *RECOMP_CTX c) {
    {   /* 0092fce5 ADD ESP,0x4 */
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
    {   /* 0092fce8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0092fce9 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x67u));  /* 0092fced MOV byte ptr [ESP + 0x2c],0x67 */
    {   /* 0092fcf2 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fcf7u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x92fcf2u; recomp_jump(c, 0x92fcf7u); return;
}
__attribute__((noinline)) void fn_0092fcf7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0092fcf7 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0092fcfb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0092fcfd MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x92fd02u; recomp_jump(c, 0x92fd1au); return; }  /* 0092fd02 JE 0x92fd1a */
    c->eip = 0x92fd02u; recomp_jump(c, 0x92fd04u); return;
}
__attribute__((noinline)) void fn_0092fd04(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0092fd04 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0092fd07 MOV ECX,EAX */
    {   /* 0092fd09 ADD EAX,0x5c */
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
    {   /* 0092fd0c DEC EDI */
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
    c->r[2] = c->r[7];  /* 0092fd0d MOV EDX,EDI */
    {   /* 0092fd0f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0092fd11 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x92fd13u; recomp_jump(c, 0x92fd1au); return; }  /* 0092fd13 JNE 0x92fd1a */
    c->eip = 0x92fd13u; recomp_jump(c, 0x92fd15u); return;
}
__attribute__((noinline)) void fn_0092fd15(X86 *RECOMP_CTX c) {
    {   /* 0092fd15 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fd1au);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x92fd15u; recomp_jump(c, 0x92fd1au); return;
}
__attribute__((noinline)) void fn_0092fd1a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0092fd1a MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0092fd1e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fd20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fd22 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fd24 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fd25 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fd2au);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x92fd25u; recomp_jump(c, 0x92fd2au); return;
}
__attribute__((noinline)) void fn_0092fd2a(X86 *RECOMP_CTX c) {
    {   /* 0092fd2a ADD ESP,0x10 */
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
    {   /* 0092fd2d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fd2e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0092fd30 MOV ECX,ESI */
    {   /* 0092fd32 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fd37u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x92fd32u; recomp_jump(c, 0x92fd37u); return;
}
__attribute__((noinline)) void fn_0092fd37(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0092fd37 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0092fd3b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fd3c CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fd41u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x92fd3cu; recomp_jump(c, 0x92fd41u); return;
}
__attribute__((noinline)) void fn_0092fd41(X86 *RECOMP_CTX c) {
    {   /* 0092fd41 ADD ESP,0x4 */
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
    {   /* 0092fd44 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0092fd45 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x68u));  /* 0092fd49 MOV byte ptr [ESP + 0x2c],0x68 */
    {   /* 0092fd4e CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fd53u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x92fd4eu; recomp_jump(c, 0x92fd53u); return;
}
__attribute__((noinline)) void fn_0092fd53(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0092fd53 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0092fd57 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0092fd59 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x92fd5eu; recomp_jump(c, 0x92fd76u); return; }  /* 0092fd5e JE 0x92fd76 */
    c->eip = 0x92fd5eu; recomp_jump(c, 0x92fd60u); return;
}
__attribute__((noinline)) void fn_0092fd60(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0092fd60 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0092fd63 MOV ECX,EAX */
    {   /* 0092fd65 ADD EAX,0x5c */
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
    {   /* 0092fd68 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0092fd69 MOV EDX,EDI */
    {   /* 0092fd6b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0092fd6d MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x92fd6fu; recomp_jump(c, 0x92fd76u); return; }  /* 0092fd6f JNE 0x92fd76 */
    c->eip = 0x92fd6fu; recomp_jump(c, 0x92fd71u); return;
}
__attribute__((noinline)) void fn_0092fd71(X86 *RECOMP_CTX c) {
    {   /* 0092fd71 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fd76u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x92fd71u; recomp_jump(c, 0x92fd76u); return;
}
__attribute__((noinline)) void fn_0092fd76(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0092fd76 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0092fd7a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fd7c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fd7e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fd80 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fd81 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fd86u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x92fd81u; recomp_jump(c, 0x92fd86u); return;
}
__attribute__((noinline)) void fn_0092fd86(X86 *RECOMP_CTX c) {
    {   /* 0092fd86 ADD ESP,0x10 */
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
    {   /* 0092fd89 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fd8a PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0092fd8c MOV ECX,ESI */
    {   /* 0092fd8e CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fd93u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x92fd8eu; recomp_jump(c, 0x92fd93u); return;
}
__attribute__((noinline)) void fn_0092fd93(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0092fd93 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0092fd97 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fd98 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fd9du);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x92fd98u; recomp_jump(c, 0x92fd9du); return;
}
__attribute__((noinline)) void fn_0092fd9d(X86 *RECOMP_CTX c) {
    {   /* 0092fd9d ADD ESP,0x4 */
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
    {   /* 0092fda0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0092fda1 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x69u));  /* 0092fda5 MOV byte ptr [ESP + 0x2c],0x69 */
    {   /* 0092fdaa CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fdafu);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x92fdaau; recomp_jump(c, 0x92fdafu); return;
}
__attribute__((noinline)) void fn_0092fdaf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0092fdaf MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0092fdb3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0092fdb5 MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x92fdbau; recomp_jump(c, 0x92fdd2u); return; }  /* 0092fdba JE 0x92fdd2 */
    c->eip = 0x92fdbau; recomp_jump(c, 0x92fdbcu); return;
}
__attribute__((noinline)) void fn_0092fdbc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0092fdbc MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0092fdbf MOV ECX,EAX */
    {   /* 0092fdc1 ADD EAX,0x5c */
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
    {   /* 0092fdc4 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0092fdc5 MOV EDX,EDI */
    {   /* 0092fdc7 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0092fdc9 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x92fdcbu; recomp_jump(c, 0x92fdd2u); return; }  /* 0092fdcb JNE 0x92fdd2 */
    c->eip = 0x92fdcbu; recomp_jump(c, 0x92fdcdu); return;
}
__attribute__((noinline)) void fn_0092fdcd(X86 *RECOMP_CTX c) {
    {   /* 0092fdcd CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fdd2u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x92fdcdu; recomp_jump(c, 0x92fdd2u); return;
}
__attribute__((noinline)) void fn_0092fdd2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f420u);  /* 0092fdd2 MOV ECX,dword ptr [0xb4f420] */
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0092fdd8 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0092fddc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0092fddd MOV ECX,EDI */
    {   /* 0092fddf CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fde4u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x92fddfu; recomp_jump(c, 0x92fde4u); return;
}
__attribute__((noinline)) void fn_0092fde4(X86 *RECOMP_CTX c) {
    {   /* 0092fde4 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fde6 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fde8 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fdea PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fdeb CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fdf0u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x92fdebu; recomp_jump(c, 0x92fdf0u); return;
}
__attribute__((noinline)) void fn_0092fdf0(X86 *RECOMP_CTX c) {
    {   /* 0092fdf0 ADD ESP,0x10 */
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
    {   /* 0092fdf3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fdf4 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0092fdf6 MOV ECX,ESI */
    {   /* 0092fdf8 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fdfdu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x92fdf8u; recomp_jump(c, 0x92fdfdu); return;
}
__attribute__((noinline)) void fn_0092fdfd(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x1cu);  /* 0092fdfd LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0092fe01 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fe02 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fe07u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x92fe02u; recomp_jump(c, 0x92fe07u); return;
}
__attribute__((noinline)) void fn_0092fe07(X86 *RECOMP_CTX c) {
    {   /* 0092fe07 ADD ESP,0x4 */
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
    {   /* 0092fe0a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0092fe0b LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x6au));  /* 0092fe0f MOV byte ptr [ESP + 0x2c],0x6a */
    {   /* 0092fe14 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fe19u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x92fe14u; recomp_jump(c, 0x92fe19u); return;
}
__attribute__((noinline)) void fn_0092fe19(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0092fe19 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0092fe1d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0092fe1f MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x92fe24u; recomp_jump(c, 0x92fe3cu); return; }  /* 0092fe24 JE 0x92fe3c */
    c->eip = 0x92fe24u; recomp_jump(c, 0x92fe26u); return;
}
__attribute__((noinline)) void fn_0092fe26(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0092fe26 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0092fe29 MOV ECX,EAX */
    {   /* 0092fe2b ADD EAX,0x5c */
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
    {   /* 0092fe2e DEC EDI */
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
    c->r[2] = c->r[7];  /* 0092fe2f MOV EDX,EDI */
    {   /* 0092fe31 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0092fe33 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x92fe35u; recomp_jump(c, 0x92fe3cu); return; }  /* 0092fe35 JNE 0x92fe3c */
    c->eip = 0x92fe35u; recomp_jump(c, 0x92fe37u); return;
}
__attribute__((noinline)) void fn_0092fe37(X86 *RECOMP_CTX c) {
    {   /* 0092fe37 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fe3cu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x92fe37u; recomp_jump(c, 0x92fe3cu); return;
}
__attribute__((noinline)) void fn_0092fe3c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0092fe3c MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0092fe40 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fe42 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fe44 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fe46 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fe47 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fe4cu);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x92fe47u; recomp_jump(c, 0x92fe4cu); return;
}
__attribute__((noinline)) void fn_0092fe4c(X86 *RECOMP_CTX c) {
    {   /* 0092fe4c ADD ESP,0x10 */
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
    {   /* 0092fe4f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fe50 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0092fe52 MOV ECX,ESI */
    {   /* 0092fe54 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fe59u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x92fe54u; recomp_jump(c, 0x92fe59u); return;
}
__attribute__((noinline)) void fn_0092fe59(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0092fe59 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0092fe5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fe5e CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fe63u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x92fe5eu; recomp_jump(c, 0x92fe63u); return;
}
__attribute__((noinline)) void fn_0092fe63(X86 *RECOMP_CTX c) {
    {   /* 0092fe63 ADD ESP,0x4 */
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
    {   /* 0092fe66 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0092fe67 LEA ECX,dword ptr [ESP + 0x14] */
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x6bu));  /* 0092fe6b MOV byte ptr [ESP + 0x2c],0x6b */
    {   /* 0092fe70 CALL 0x6c4330 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fe75u);
        recomp_call(c, 0x6c4330u);
    }
    c->eip = 0x92fe70u; recomp_jump(c, 0x92fe75u); return;
}
__attribute__((noinline)) void fn_0092fe75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0092fe75 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0092fe79 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)(0x1u));  /* 0092fe7b MOV byte ptr [ESP + 0x28],0x1 */
    if (c->eflags_zf) { c->eip = 0x92fe80u; recomp_jump(c, 0x92fe98u); return; }  /* 0092fe80 JE 0x92fe98 */
    c->eip = 0x92fe80u; recomp_jump(c, 0x92fe82u); return;
}
__attribute__((noinline)) void fn_0092fe82(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x5cu));  /* 0092fe82 MOV EDI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0092fe85 MOV ECX,EAX */
    {   /* 0092fe87 ADD EAX,0x5c */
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
    {   /* 0092fe8a DEC EDI */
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
    c->r[2] = c->r[7];  /* 0092fe8b MOV EDX,EDI */
    {   /* 0092fe8d TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0092fe8f MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x92fe91u; recomp_jump(c, 0x92fe98u); return; }  /* 0092fe91 JNE 0x92fe98 */
    c->eip = 0x92fe91u; recomp_jump(c, 0x92fe93u); return;
}
__attribute__((noinline)) void fn_0092fe93(X86 *RECOMP_CTX c) {
    {   /* 0092fe93 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fe98u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x92fe93u; recomp_jump(c, 0x92fe98u); return;
}
__attribute__((noinline)) void fn_0092fe98(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0092fe98 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0092fe9c PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fe9e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fea0 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fea2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fea3 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fea8u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x92fea3u; recomp_jump(c, 0x92fea8u); return;
}
__attribute__((noinline)) void fn_0092fea8(X86 *RECOMP_CTX c) {
    {   /* 0092fea8 ADD ESP,0x10 */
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
    {   /* 0092feab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092feac PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0092feae MOV ECX,ESI */
    {   /* 0092feb0 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92feb5u);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x92feb0u; recomp_jump(c, 0x92feb5u); return;
}
__attribute__((noinline)) void fn_0092feb5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xfcu));  /* 0092feb5 MOV EAX,dword ptr [EBP + 0xfc] */
    {   /* 0092febb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0092febc MOV ECX,ESI */
    {   /* 0092febe CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fec3u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x92febeu; recomp_jump(c, 0x92fec3u); return;
}
__attribute__((noinline)) void fn_0092fec3(X86 *RECOMP_CTX c) {
    {   /* 0092fec3 PUSH 0x54 */
        uint32_t v_ = 0x54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fec5 CALL 0x92a4b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fecau);
        recomp_call(c, 0x92a4b0u);
    }
    c->eip = 0x92fec5u; recomp_jump(c, 0x92fecau); return;
}
__attribute__((noinline)) void fn_0092feca(X86 *RECOMP_CTX c) {
    {   /* 0092feca ADD ESP,0x4 */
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
    {   /* 0092fecd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0092fece MOV ECX,ESI */
    {   /* 0092fed0 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fed5u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x92fed0u; recomp_jump(c, 0x92fed5u); return;
}
__attribute__((noinline)) void fn_0092fed5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0092fed5 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0092fed8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x92fedau; recomp_jump(c, 0x92fee4u); return; }  /* 0092feda JNE 0x92fee4 */
    c->eip = 0x92fedau; recomp_jump(c, 0x92fedcu); return;
}
__attribute__((noinline)) void fn_0092fedc(X86 *RECOMP_CTX c) {
    {   /* 0092fedc CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fee1u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x92fedcu; recomp_jump(c, 0x92fee1u); return;
}
__attribute__((noinline)) void fn_0092fee1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0092fee1 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x92fee1u; recomp_jump(c, 0x92fee4u); return;
}
__attribute__((noinline)) void fn_0092fee4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0092fee4 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0092fee7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092fee9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092feeb PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092feed CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fef2u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x92feedu; recomp_jump(c, 0x92fef2u); return;
}
__attribute__((noinline)) void fn_0092fef2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0092fef2 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0092fef5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x92fef7u; recomp_jump(c, 0x92ff01u); return; }  /* 0092fef7 JNE 0x92ff01 */
    c->eip = 0x92fef7u; recomp_jump(c, 0x92fef9u); return;
}
__attribute__((noinline)) void fn_0092fef9(X86 *RECOMP_CTX c) {
    {   /* 0092fef9 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fefeu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x92fef9u; recomp_jump(c, 0x92fefeu); return;
}
__attribute__((noinline)) void fn_0092fefe(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0092fefe MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x92fefeu; recomp_jump(c, 0x92ff01u); return;
}
__attribute__((noinline)) void fn_0092ff01(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0092ff01 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0092ff04 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff06 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff08 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff0a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ff0fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x92ff0au; recomp_jump(c, 0x92ff0fu); return;
}
__attribute__((noinline)) void fn_0092ff0f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0092ff0f MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0092ff12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x92ff14u; recomp_jump(c, 0x92ff1eu); return; }  /* 0092ff14 JNE 0x92ff1e */
    c->eip = 0x92ff14u; recomp_jump(c, 0x92ff16u); return;
}
__attribute__((noinline)) void fn_0092ff16(X86 *RECOMP_CTX c) {
    {   /* 0092ff16 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ff1bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x92ff16u; recomp_jump(c, 0x92ff1bu); return;
}
__attribute__((noinline)) void fn_0092ff1b(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0092ff1b MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x92ff1bu; recomp_jump(c, 0x92ff1eu); return;
}
__attribute__((noinline)) void fn_0092ff1e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0092ff1e MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0092ff21 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff23 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff25 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff27 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ff2cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x92ff27u; recomp_jump(c, 0x92ff2cu); return;
}
__attribute__((noinline)) void fn_0092ff2c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0092ff2c MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0092ff2f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x92ff31u; recomp_jump(c, 0x92ff3bu); return; }  /* 0092ff31 JNE 0x92ff3b */
    c->eip = 0x92ff31u; recomp_jump(c, 0x92ff33u); return;
}
__attribute__((noinline)) void fn_0092ff33(X86 *RECOMP_CTX c) {
    {   /* 0092ff33 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ff38u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x92ff33u; recomp_jump(c, 0x92ff38u); return;
}
__attribute__((noinline)) void fn_0092ff38(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0092ff38 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x92ff38u; recomp_jump(c, 0x92ff3bu); return;
}
__attribute__((noinline)) void fn_0092ff3b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0092ff3b MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0092ff3e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff42 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff44 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ff49u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x92ff44u; recomp_jump(c, 0x92ff49u); return;
}
__attribute__((noinline)) void fn_0092ff49(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0092ff49 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0092ff4c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x92ff4eu; recomp_jump(c, 0x92ff58u); return; }  /* 0092ff4e JNE 0x92ff58 */
    c->eip = 0x92ff4eu; recomp_jump(c, 0x92ff50u); return;
}
__attribute__((noinline)) void fn_0092ff50(X86 *RECOMP_CTX c) {
    {   /* 0092ff50 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ff55u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x92ff50u; recomp_jump(c, 0x92ff55u); return;
}
__attribute__((noinline)) void fn_0092ff55(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0092ff55 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x92ff55u; recomp_jump(c, 0x92ff58u); return;
}
__attribute__((noinline)) void fn_0092ff58(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0092ff58 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0092ff5b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff5d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff5f PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff61 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ff66u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x92ff61u; recomp_jump(c, 0x92ff66u); return;
}
__attribute__((noinline)) void fn_0092ff66(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0092ff66 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0092ff69 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x92ff6bu; recomp_jump(c, 0x92ff75u); return; }  /* 0092ff6b JNE 0x92ff75 */
    c->eip = 0x92ff6bu; recomp_jump(c, 0x92ff6du); return;
}
__attribute__((noinline)) void fn_0092ff6d(X86 *RECOMP_CTX c) {
    {   /* 0092ff6d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ff72u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x92ff6du; recomp_jump(c, 0x92ff72u); return;
}
__attribute__((noinline)) void fn_0092ff72(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0092ff72 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x92ff72u; recomp_jump(c, 0x92ff75u); return;
}
__attribute__((noinline)) void fn_0092ff75(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0092ff75 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0092ff78 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff7a PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff7c PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff7e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ff83u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x92ff7eu; recomp_jump(c, 0x92ff83u); return;
}
__attribute__((noinline)) void fn_0092ff83(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0092ff83 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0092ff86 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x92ff88u; recomp_jump(c, 0x92ff92u); return; }  /* 0092ff88 JNE 0x92ff92 */
    c->eip = 0x92ff88u; recomp_jump(c, 0x92ff8au); return;
}
__attribute__((noinline)) void fn_0092ff8a(X86 *RECOMP_CTX c) {
    {   /* 0092ff8a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ff8fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x92ff8au; recomp_jump(c, 0x92ff8fu); return;
}
__attribute__((noinline)) void fn_0092ff8f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0092ff8f MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x92ff8fu; recomp_jump(c, 0x92ff92u); return;
}
__attribute__((noinline)) void fn_0092ff92(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0092ff92 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0092ff95 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff97 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff99 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ff9b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ffa0u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x92ff9bu; recomp_jump(c, 0x92ffa0u); return;
}
__attribute__((noinline)) void fn_0092ffa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0092ffa0 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0092ffa3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x92ffa5u; recomp_jump(c, 0x92ffafu); return; }  /* 0092ffa5 JNE 0x92ffaf */
    c->eip = 0x92ffa5u; recomp_jump(c, 0x92ffa7u); return;
}
__attribute__((noinline)) void fn_0092ffa7(X86 *RECOMP_CTX c) {
    {   /* 0092ffa7 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ffacu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x92ffa7u; recomp_jump(c, 0x92ffacu); return;
}
__attribute__((noinline)) void fn_0092ffac(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0092ffac MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x92ffacu; recomp_jump(c, 0x92ffafu); return;
}
__attribute__((noinline)) void fn_0092ffaf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0092ffaf MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0092ffb2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ffb4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ffb6 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0092ffb8 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x92ffbdu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x92ffb8u; recomp_jump(c, 0x92ffbdu); return;
}
__attribute__((noinline)) void fn_0092ffbd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb5046cu);  /* 0092ffbd MOV ECX,dword ptr [0xb5046c] */
    c->r[2] = rd32(0xb50af4u);  /* 0092ffc3 MOV EDX,dword ptr [0xb50af4] */
    c->r[0] = rd32(0xb4fde4u);  /* 0092ffc9 MOV EAX,dword ptr [0xb4fde4] */
    wr32(0xb50484u, (uint32_t)(c->r[1]));  /* 0092ffce MOV dword ptr [0xb50484],ECX */
    c->r[1] = rd32(0xb5117cu);  /* 0092ffd4 MOV ECX,dword ptr [0xb5117c] */
    wr32(0xb51194u, (uint32_t)(c->r[1]));  /* 0092ffda MOV dword ptr [0xb51194],ECX */
    {   /* 0092ffe0 PUSH 0xb53ad4 */
        uint32_t v_ = 0xb53ad4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0092ffe5 LEA ECX,dword ptr [ESP + 0x18] */
    wr32(0xb50b0cu, (uint32_t)(c->r[2]));  /* 0092ffe9 MOV dword ptr [0xb50b0c],EDX */
    wr32(0xb4fdfcu, (uint32_t)(c->r[0]));  /* 0092ffef MOV dword ptr [0xb4fdfc],EAX */
    {   /* 0092fff4 CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x92fff9u);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x92fff4u; recomp_jump(c, 0x92fff9u); return;
}
__attribute__((noinline)) void fn_0092fff9(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0092fff9 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0092fffd CMP dword ptr [ESI + 0x18],EBX */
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
    if (!c->eflags_cf) { c->eip = 0x930000u; recomp_jump(c, 0x93023eu); return; }  /* 00930000 JAE 0x93023e */
    c->eip = 0x930000u; recomp_jump(c, 0x930006u); return;
}
bool unit_0092fc06(X86* c, uint32_t va) {
    switch (va) {
    case 0x92fc06: fn_0092fc06(c); return true;
    case 0x92fc09: fn_0092fc09(c); return true;
    case 0x92fc17: fn_0092fc17(c); return true;
    case 0x92fc1e: fn_0092fc1e(c); return true;
    case 0x92fc23: fn_0092fc23(c); return true;
    case 0x92fc26: fn_0092fc26(c); return true;
    case 0x92fc34: fn_0092fc34(c); return true;
    case 0x92fc70: fn_0092fc70(c); return true;
    case 0x92fc7d: fn_0092fc7d(c); return true;
    case 0x92fc87: fn_0092fc87(c); return true;
    case 0x92fc99: fn_0092fc99(c); return true;
    case 0x92fca6: fn_0092fca6(c); return true;
    case 0x92fcb7: fn_0092fcb7(c); return true;
    case 0x92fcbc: fn_0092fcbc(c); return true;
    case 0x92fccc: fn_0092fccc(c); return true;
    case 0x92fcdb: fn_0092fcdb(c); return true;
    case 0x92fce5: fn_0092fce5(c); return true;
    case 0x92fcf7: fn_0092fcf7(c); return true;
    case 0x92fd04: fn_0092fd04(c); return true;
    case 0x92fd15: fn_0092fd15(c); return true;
    case 0x92fd1a: fn_0092fd1a(c); return true;
    case 0x92fd2a: fn_0092fd2a(c); return true;
    case 0x92fd37: fn_0092fd37(c); return true;
    case 0x92fd41: fn_0092fd41(c); return true;
    case 0x92fd53: fn_0092fd53(c); return true;
    case 0x92fd60: fn_0092fd60(c); return true;
    case 0x92fd71: fn_0092fd71(c); return true;
    case 0x92fd76: fn_0092fd76(c); return true;
    case 0x92fd86: fn_0092fd86(c); return true;
    case 0x92fd93: fn_0092fd93(c); return true;
    case 0x92fd9d: fn_0092fd9d(c); return true;
    case 0x92fdaf: fn_0092fdaf(c); return true;
    case 0x92fdbc: fn_0092fdbc(c); return true;
    case 0x92fdcd: fn_0092fdcd(c); return true;
    case 0x92fdd2: fn_0092fdd2(c); return true;
    case 0x92fde4: fn_0092fde4(c); return true;
    case 0x92fdf0: fn_0092fdf0(c); return true;
    case 0x92fdfd: fn_0092fdfd(c); return true;
    case 0x92fe07: fn_0092fe07(c); return true;
    case 0x92fe19: fn_0092fe19(c); return true;
    case 0x92fe26: fn_0092fe26(c); return true;
    case 0x92fe37: fn_0092fe37(c); return true;
    case 0x92fe3c: fn_0092fe3c(c); return true;
    case 0x92fe4c: fn_0092fe4c(c); return true;
    case 0x92fe59: fn_0092fe59(c); return true;
    case 0x92fe63: fn_0092fe63(c); return true;
    case 0x92fe75: fn_0092fe75(c); return true;
    case 0x92fe82: fn_0092fe82(c); return true;
    case 0x92fe93: fn_0092fe93(c); return true;
    case 0x92fe98: fn_0092fe98(c); return true;
    case 0x92fea8: fn_0092fea8(c); return true;
    case 0x92feb5: fn_0092feb5(c); return true;
    case 0x92fec3: fn_0092fec3(c); return true;
    case 0x92feca: fn_0092feca(c); return true;
    case 0x92fed5: fn_0092fed5(c); return true;
    case 0x92fedc: fn_0092fedc(c); return true;
    case 0x92fee1: fn_0092fee1(c); return true;
    case 0x92fee4: fn_0092fee4(c); return true;
    case 0x92fef2: fn_0092fef2(c); return true;
    case 0x92fef9: fn_0092fef9(c); return true;
    case 0x92fefe: fn_0092fefe(c); return true;
    case 0x92ff01: fn_0092ff01(c); return true;
    case 0x92ff0f: fn_0092ff0f(c); return true;
    case 0x92ff16: fn_0092ff16(c); return true;
    case 0x92ff1b: fn_0092ff1b(c); return true;
    case 0x92ff1e: fn_0092ff1e(c); return true;
    case 0x92ff2c: fn_0092ff2c(c); return true;
    case 0x92ff33: fn_0092ff33(c); return true;
    case 0x92ff38: fn_0092ff38(c); return true;
    case 0x92ff3b: fn_0092ff3b(c); return true;
    case 0x92ff49: fn_0092ff49(c); return true;
    case 0x92ff50: fn_0092ff50(c); return true;
    case 0x92ff55: fn_0092ff55(c); return true;
    case 0x92ff58: fn_0092ff58(c); return true;
    case 0x92ff66: fn_0092ff66(c); return true;
    case 0x92ff6d: fn_0092ff6d(c); return true;
    case 0x92ff72: fn_0092ff72(c); return true;
    case 0x92ff75: fn_0092ff75(c); return true;
    case 0x92ff83: fn_0092ff83(c); return true;
    case 0x92ff8a: fn_0092ff8a(c); return true;
    case 0x92ff8f: fn_0092ff8f(c); return true;
    case 0x92ff92: fn_0092ff92(c); return true;
    case 0x92ffa0: fn_0092ffa0(c); return true;
    case 0x92ffa7: fn_0092ffa7(c); return true;
    case 0x92ffac: fn_0092ffac(c); return true;
    case 0x92ffaf: fn_0092ffaf(c); return true;
    case 0x92ffbd: fn_0092ffbd(c); return true;
    case 0x92fff9: fn_0092fff9(c); return true;
    default: return false;
    }
}
