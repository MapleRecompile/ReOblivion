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
__attribute__((noinline)) void fn_0045b1d3(X86 *RECOMP_CTX c) {
    {   /* 0045b1d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0045b1d4 MOV ECX,EBX */
    {   /* 0045b1d6 CALL 0x458270 */
        c->r[4] -= 4; wr32(c->r[4], 0x45b1dbu);
        recomp_call(c, 0x458270u);
    }
    c->eip = 0x45b1d6u; recomp_jump(c, 0x45b1dbu); return;
}
__attribute__((noinline)) void fn_0045b1db(X86 *RECOMP_CTX c) {
    c->eip = 0x45b1dbu; recomp_jump(c, 0x45b1e7u); return;  /* 0045b1db JMP 0x45b1e7 */
}
__attribute__((noinline)) void fn_0045b1dd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0045b1dd MOV ECX,dword ptr [EBX] */
    {   /* 0045b1df PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0045b1e1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0045b1e2 CALL 0x453100 */
        c->r[4] -= 4; wr32(c->r[4], 0x45b1e7u);
        recomp_call(c, 0x453100u);
    }
    c->eip = 0x45b1e2u; recomp_jump(c, 0x45b1e7u); return;
}
__attribute__((noinline)) void fn_0045b1e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 0045b1e7 MOV EAX,dword ptr [0xad76b4] */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[0] + 0xccau))) & 0xffu);  /* 0045b1ec MOV BL,byte ptr [EAX + 0xcca] */
    c->r[2] = rd32((c->r[4] + 0x50u));  /* 0045b1f2 MOV EDX,dword ptr [ESP + 0x50] */
    {   /* 0045b1f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[0] + 0xccau), (uint8_t)(0x1u));  /* 0045b1f8 MOV byte ptr [EAX + 0xcca],0x1 */
    c->r[1] = rd32(0xad76b4u);  /* 0045b1ff MOV ECX,dword ptr [0xad76b4] */
    {   /* 0045b205 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0045b206 CALL 0x449350 */
        c->r[4] -= 4; wr32(c->r[4], 0x45b20bu);
        recomp_call(c, 0x449350u);
    }
    c->eip = 0x45b206u; recomp_jump(c, 0x45b20bu); return;
}
__attribute__((noinline)) void fn_0045b20b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 0045b20b MOV EAX,dword ptr [0xad76b4] */
    wr8((c->r[0] + 0xccau), (uint8_t)((uint8_t)c->r[3]));  /* 0045b210 MOV byte ptr [EAX + 0xcca],BL */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0045b216 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0045b219 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x45b21cu; recomp_jump(c, 0x45b224u); return; }  /* 0045b21c JNE 0x45b224 */
    c->eip = 0x45b21cu; recomp_jump(c, 0x45b21eu); return;
}
__attribute__((noinline)) void fn_0045b21e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x148u));  /* 0045b21e MOV EAX,dword ptr [EDI + 0x148] */
    c->eip = 0x45b21eu; recomp_jump(c, 0x45b224u); return;
}
__attribute__((noinline)) void fn_0045b224(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0045b224 MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 0045b228 SUB EAX,EBP */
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
    {   /* 0045b22a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[0];  /* 0045b22b MOV EBP,EAX */
    {   /* 0045b22d CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x45b232u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x45b22du; recomp_jump(c, 0x45b232u); return;
}
__attribute__((noinline)) void fn_0045b232(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0045b232 MOV ESI,EAX */
    {   /* 0045b234 ADD ESP,0x4 */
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
    {   /* 0045b237 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x45b239u; recomp_jump(c, 0x45b2e1u); return; }  /* 0045b239 JE 0x45b2e1 */
    c->eip = 0x45b239u; recomp_jump(c, 0x45b23fu); return;
}
__attribute__((noinline)) void fn_0045b23f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x10u);  /* 0045b23f LEA ECX,dword ptr [ESI + 0x10] */
    {   /* 0045b242 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x45b244u; recomp_jump(c, 0x45b24bu); return; }  /* 0045b244 JE 0x45b24b */
    c->eip = 0x45b244u; recomp_jump(c, 0x45b246u); return;
}
__attribute__((noinline)) void fn_0045b246(X86 *RECOMP_CTX c) {
    {   /* 0045b246 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x45b24bu);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x45b246u; recomp_jump(c, 0x45b24bu); return;
}
__attribute__((noinline)) void fn_0045b24b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0045b24b MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0045b24d MOV ECX,ESI */
    {   /* 0045b24f CALL dword ptr [EDX + 0x6c] */
        uint32_t t_ = rd32((c->r[2] + 0x6cu));
        c->r[4] -= 4; wr32(c->r[4], 0x45b252u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x45b24fu; recomp_jump(c, 0x45b252u); return;
}
__attribute__((noinline)) void fn_0045b252(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0045b252 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 0045b256 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0045b257 MOV ECX,EBX */
    {   /* 0045b259 CALL 0x455a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x45b25eu);
        recomp_call(c, 0x455a90u);
    }
    c->eip = 0x45b259u; recomp_jump(c, 0x45b25eu); return;
}
__attribute__((noinline)) void fn_0045b25e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x44u));  /* 0045b25e MOV ECX,dword ptr [EBX + 0x44] */
    {   /* 0045b261 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x45b263u; recomp_jump(c, 0x45b28au); return; }  /* 0045b263 JE 0x45b28a */
    c->eip = 0x45b263u; recomp_jump(c, 0x45b265u); return;
}
__attribute__((noinline)) void fn_0045b265(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 0045b265 MOV AL,byte ptr [ESI + 0x4] */
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0045b268 MOV EDX,dword ptr [ESI + 0xc] */
    wr8((c->r[4] + 0x24u), (uint8_t)((uint8_t)c->r[0]));  /* 0045b26b MOV byte ptr [ESP + 0x24],AL */
    c->r[0] = (c->r[4] + 0x20u);  /* 0045b26f LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0045b273 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0045b274 MOV dword ptr [ESP + 0x24],EDX */
    wr16((c->r[4] + 0x2eu), (uint16_t)((uint16_t)c->r[5]));  /* 0045b278 MOV word ptr [ESP + 0x2e],BP */
    wr32((c->r[4] + 0x29u), (uint32_t)(0x0u));  /* 0045b27d MOV dword ptr [ESP + 0x29],0x0 */
    {   /* 0045b285 CALL 0x457480 */
        c->r[4] -= 4; wr32(c->r[4], 0x45b28au);
        recomp_call(c, 0x457480u);
    }
    c->eip = 0x45b285u; recomp_jump(c, 0x45b28au); return;
}
__attribute__((noinline)) void fn_0045b28a(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x50u));  /* 0045b28a MOV ESI,dword ptr [ESP + 0x50] */
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0045b28e MOV EBX,dword ptr [ESP + 0x10] */
    c->eip = 0x45b28eu; recomp_jump(c, 0x45b292u); return;
}
__attribute__((noinline)) void fn_0045b292(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0045b292 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0045b296 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0045b29a INC EAX */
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
    {   /* 0045b29b CMP EAX,ECX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0045b29d MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_cf) { c->eip = 0x45b2a1u; recomp_jump(c, 0x45b173u); return; }  /* 0045b2a1 JB 0x45b173 */
    c->eip = 0x45b2a1u; recomp_jump(c, 0x45b2a7u); return;
}
bool unit_0045b1d3(X86* c, uint32_t va) {
    switch (va) {
    case 0x45b1d3: fn_0045b1d3(c); return true;
    case 0x45b1db: fn_0045b1db(c); return true;
    case 0x45b1dd: fn_0045b1dd(c); return true;
    case 0x45b1e7: fn_0045b1e7(c); return true;
    case 0x45b20b: fn_0045b20b(c); return true;
    case 0x45b21e: fn_0045b21e(c); return true;
    case 0x45b224: fn_0045b224(c); return true;
    case 0x45b232: fn_0045b232(c); return true;
    case 0x45b23f: fn_0045b23f(c); return true;
    case 0x45b246: fn_0045b246(c); return true;
    case 0x45b24b: fn_0045b24b(c); return true;
    case 0x45b252: fn_0045b252(c); return true;
    case 0x45b25e: fn_0045b25e(c); return true;
    case 0x45b265: fn_0045b265(c); return true;
    case 0x45b28a: fn_0045b28a(c); return true;
    case 0x45b292: fn_0045b292(c); return true;
    default: return false;
    }
}
