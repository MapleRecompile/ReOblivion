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
__attribute__((noinline)) void fn_004a000d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 004a000d FLD float ptr [ESP + 0x18] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 004a0011 FSQRT */
    fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x38u)));  /* 004a0013 FCOM float ptr [ESP + 0x38] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004a0017 FNSTSW AX */
    {   /* 004a0019 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4a001cu; recomp_jump(c, 0x4a002au); return; }  /* 004a001c JNE 0x4a002a */
    c->eip = 0x4a001cu; recomp_jump(c, 0x4a001eu); return;
}
__attribute__((noinline)) void fn_004a001e(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004a001e FSTP ST0 */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 004a0020 MOV dword ptr [ESP + 0x34],0x3f800000 */
    c->eip = 0x4a0028u; recomp_jump(c, 0x4a0032u); return;  /* 004a0028 JMP 0x4a0032 */
}
__attribute__((noinline)) void fn_004a002a(X86 *RECOMP_CTX c) {
    {   /* 004a002a FDIV float ptr [ESP + 0x38] */
        double v_ = (double)rdf32((c->r[4] + 0x38u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 004a002e FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x4a002eu; recomp_jump(c, 0x4a0032u); return;
}
__attribute__((noinline)) void fn_004a0032(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 004a0032 MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 004a0035 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4a0037u; recomp_jump(c, 0x4a0042u); return; }  /* 004a0037 JE 0x4a0042 */
    c->eip = 0x4a0037u; recomp_jump(c, 0x4a0039u); return;
}
__attribute__((noinline)) void fn_004a0039(X86 *RECOMP_CTX c) {
    {   /* 004a0039 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a003a CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a003fu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4a003au; recomp_jump(c, 0x4a003fu); return;
}
__attribute__((noinline)) void fn_004a003f(X86 *RECOMP_CTX c) {
    {   /* 004a003f ADD ESP,0x4 */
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
    c->eip = 0x4a003fu; recomp_jump(c, 0x4a0042u); return;
}
__attribute__((noinline)) void fn_004a0042(X86 *RECOMP_CTX c) {
    {   /* 004a0042 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004a0044 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a0049u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4a0044u; recomp_jump(c, 0x4a0049u); return;
}
__attribute__((noinline)) void fn_004a0049(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004a0049 MOV ESI,EAX */
    {   /* 004a004b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 004a004e MOV dword ptr [ESP + 0x20],ESI */
    {   /* 004a0052 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 004a0054 MOV dword ptr [ESP + 0x2c],0x0 */
    if (c->eflags_zf) { c->eip = 0x4a005cu; recomp_jump(c, 0x4a0069u); return; }  /* 004a005c JE 0x4a0069 */
    c->eip = 0x4a005cu; recomp_jump(c, 0x4a005eu); return;
}
__attribute__((noinline)) void fn_004a005e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004a005e MOV ECX,ESI */
    {   /* 004a0060 CALL 0x55cd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a0065u);
        recomp_call(c, 0x55cd30u);
    }
    c->eip = 0x4a0060u; recomp_jump(c, 0x4a0065u); return;
}
__attribute__((noinline)) void fn_004a0065(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004a0065 MOV EAX,ESI */
    c->eip = 0x4a0067u; recomp_jump(c, 0x4a006bu); return;  /* 004a0067 JMP 0x4a006b */
}
__attribute__((noinline)) void fn_004a0069(X86 *RECOMP_CTX c) {
    {   /* 004a0069 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4a0069u; recomp_jump(c, 0x4a006bu); return;
}
__attribute__((noinline)) void fn_004a006b(X86 *RECOMP_CTX c) {
    {   /* 004a006b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004a006c MOV ECX,EBP */
    wr32((c->r[4] + 0x30u), (uint32_t)(0xffffffffu));  /* 004a006e MOV dword ptr [ESP + 0x30],0xffffffff */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[0]));  /* 004a0076 MOV dword ptr [EBX + 0x8],EAX */
    {   /* 004a0079 CALL 0x49f410 */
        c->r[4] -= 4; wr32(c->r[4], 0x4a007eu);
        recomp_call(c, 0x49f410u);
    }
    c->eip = 0x4a0079u; recomp_jump(c, 0x4a007eu); return;
}
__attribute__((noinline)) void fn_004a007e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 004a007e FLD float ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[3] + 0x8u));  /* 004a0082 MOV EDX,dword ptr [EBX + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 004a0085 MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 004a0089 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 004a008a MOV dword ptr [EDX + 0x8],EAX */
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 004a008d MOV ECX,dword ptr [EBX + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 004a0090 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 004a0094 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004a0095 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 004a0096 MOV dword ptr [ECX + 0xc],EDX */
    {   /* 004a0099 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004a009a MOV ECX,dword ptr [ESP + 0x14] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004a009e MOV dword ptr FS:[0x0],ECX */
    {   /* 004a00a5 ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004a00a8 RET 0x8 */
}
__attribute__((noinline)) void fn_004a00ab(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004a00ab MOV ECX,dword ptr [ESP + 0x1c] */
    fpush(c, (double)rdf32(0xa60f94u));  /* 004a00af FLD float ptr [0xa60f94] */
    {   /* 004a00b5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004a00b6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004a00b7 MOV dword ptr FS:[0x0],ECX */
    {   /* 004a00be ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004a00c1 RET 0x8 */
}
bool unit_004a000d(X86* c, uint32_t va) {
    switch (va) {
    case 0x4a000d: fn_004a000d(c); return true;
    case 0x4a001e: fn_004a001e(c); return true;
    case 0x4a002a: fn_004a002a(c); return true;
    case 0x4a0032: fn_004a0032(c); return true;
    case 0x4a0039: fn_004a0039(c); return true;
    case 0x4a003f: fn_004a003f(c); return true;
    case 0x4a0042: fn_004a0042(c); return true;
    case 0x4a0049: fn_004a0049(c); return true;
    case 0x4a005e: fn_004a005e(c); return true;
    case 0x4a0065: fn_004a0065(c); return true;
    case 0x4a0069: fn_004a0069(c); return true;
    case 0x4a006b: fn_004a006b(c); return true;
    case 0x4a007e: fn_004a007e(c); return true;
    case 0x4a00ab: fn_004a00ab(c); return true;
    default: return false;
    }
}
