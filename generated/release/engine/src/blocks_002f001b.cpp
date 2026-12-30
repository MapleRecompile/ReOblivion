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
__attribute__((noinline)) void fn_006f001b(X86 *RECOMP_CTX c) {
    {   /* 006f001b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 006f001e MOV dword ptr [ESP + 0x24],EAX */
    {   /* 006f0022 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 006f0024 MOV dword ptr [ESP + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6f002cu; recomp_jump(c, 0x6f004au); return; }  /* 006f002c JE 0x6f004a */
    c->eip = 0x6f002cu; recomp_jump(c, 0x6f002eu); return;
}
__attribute__((noinline)) void fn_006f002e(X86 *RECOMP_CTX c) {
    {   /* 006f002e PUSH 0x463110 */
        uint32_t v_ = 0x463110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006f0033 PUSH 0x4cd130 */
        uint32_t v_ = 0x4cd130u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006f0038 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x4u);  /* 006f0039 LEA ESI,dword ptr [EAX + 0x4] */
    {   /* 006f003c PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006f003e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 006f003f MOV dword ptr [EAX],EDI */
    {   /* 006f0041 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x6f0046u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x6f0041u; recomp_jump(c, 0x6f0046u); return;
}
__attribute__((noinline)) void fn_006f0046(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[6];  /* 006f0046 MOV EBP,ESI */
    c->eip = 0x6f0048u; recomp_jump(c, 0x6f004cu); return;  /* 006f0048 JMP 0x6f004c */
}
__attribute__((noinline)) void fn_006f004a(X86 *RECOMP_CTX c) {
    {   /* 006f004a XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6f004au; recomp_jump(c, 0x6f004cu); return;
}
__attribute__((noinline)) void fn_006f004c(X86 *RECOMP_CTX c) {
    {   /* 006f004c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 006f004e MOV dword ptr [ESP + 0x18],0xffffffff */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6f0056u; recomp_jump(c, 0x6f006eu); return; }  /* 006f0056 JBE 0x6f006e */
    c->eip = 0x6f0056u; recomp_jump(c, 0x6f0058u); return;
}
__attribute__((noinline)) void fn_006f0058(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 006f0058 MOV EBX,dword ptr [ESP + 0x20] */
    c->r[6] = c->r[5];  /* 006f005c MOV ESI,EBP */
    c->r[7] = c->r[7];  /* 006f005e MOV EDI,EDI */
    c->eip = 0x6f005eu; recomp_jump(c, 0x6f0060u); return;
}
__attribute__((noinline)) void fn_006f0060(X86 *RECOMP_CTX c) {
    {   /* 006f0060 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006f0061 MOV ECX,ESI */
    {   /* 006f0063 CALL 0x6e9bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6f0068u);
        recomp_call(c, 0x6e9bb0u);
    }
    c->eip = 0x6f0063u; recomp_jump(c, 0x6f0068u); return;
}
__attribute__((noinline)) void fn_006f0068(X86 *RECOMP_CTX c) {
    {   /* 006f0068 ADD ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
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
    {   /* 006f006b DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6f006cu; recomp_jump(c, 0x6f0060u); return; }  /* 006f006c JNE 0x6f0060 */
    c->eip = 0x6f006cu; recomp_jump(c, 0x6f006eu); return;
}
__attribute__((noinline)) void fn_006f006e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006f006e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 006f0072 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006f0073 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 006f0074 MOV EAX,EBP */
    {   /* 006f0076 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 006f0077 MOV dword ptr FS:[0x0],ECX */
    {   /* 006f007e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006f007f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006f0082 RET */
}
bool unit_006f001b(X86* c, uint32_t va) {
    switch (va) {
    case 0x6f001b: fn_006f001b(c); return true;
    case 0x6f002e: fn_006f002e(c); return true;
    case 0x6f0046: fn_006f0046(c); return true;
    case 0x6f004a: fn_006f004a(c); return true;
    case 0x6f004c: fn_006f004c(c); return true;
    case 0x6f0058: fn_006f0058(c); return true;
    case 0x6f0060: fn_006f0060(c); return true;
    case 0x6f0068: fn_006f0068(c); return true;
    case 0x6f006e: fn_006f006e(c); return true;
    default: return false;
    }
}
