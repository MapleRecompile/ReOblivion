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
__attribute__((noinline)) void fn_0040858b(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0040858b LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0040858e SUB EDX,EAX */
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
    c->eip = 0x40858eu; recomp_jump(c, 0x408590u); return;
}
__attribute__((noinline)) void fn_00408590(X86 *RECOMP_CTX c) {
L_00408590: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 00408590 MOV CL,byte ptr [EAX] */
    wr8((c->r[2] + c->r[0]), (uint8_t)((uint8_t)c->r[1]));  /* 00408592 MOV byte ptr [EDX + EAX*0x1],CL */
    {   /* 00408595 INC EAX */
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
    {   /* 00408596 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x00408590u); }  /* 00408598 JNE 0x408590 */
    c->eip = 0x408598u; recomp_jump(c, 0x40859au); return;
}
__attribute__((noinline)) void fn_0040859a(X86 *RECOMP_CTX c) {
    c->eip = 0x40859au; recomp_jump(c, 0x4085a0u); return;  /* 0040859a JMP 0x4085a0 */
}
__attribute__((noinline)) void fn_0040859c(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x4u), (uint8_t)(0x0u));  /* 0040859c MOV byte ptr [ESI + 0x4],0x0 */
    c->eip = 0x40859cu; recomp_jump(c, 0x4085a0u); return;
}
__attribute__((noinline)) void fn_004085a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004085a0 MOV EAX,dword ptr [ESI] */
    {   /* 004085a2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004085a4 MOV ECX,ESI */
    {   /* 004085a6 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x4085a9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4085a6u; recomp_jump(c, 0x4085a9u); return;
}
__attribute__((noinline)) void fn_004085a9(X86 *RECOMP_CTX c) {
    {   /* 004085a9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4085abu; recomp_jump(c, 0x4085c1u); return; }  /* 004085ab JE 0x4085c1 */
    c->eip = 0x4085abu; recomp_jump(c, 0x4085adu); return;
}
__attribute__((noinline)) void fn_004085ad(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004085ad MOV EDX,dword ptr [ESI] */
    {   /* 004085af PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004085b0 MOV ECX,ESI */
    {   /* 004085b2 CALL dword ptr [EDX + 0x1c] */
        uint32_t t_ = rd32((c->r[2] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4085b5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4085b2u; recomp_jump(c, 0x4085b5u); return;
}
__attribute__((noinline)) void fn_004085b5(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 004085b5 MOV BL,AL */
    c->r[0] = rd32(c->r[6]);  /* 004085b7 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004085b9 MOV ECX,ESI */
    {   /* 004085bb CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x4085beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4085bbu; recomp_jump(c, 0x4085beu); return;
}
__attribute__((noinline)) void fn_004085be(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 004085be MOV AL,BL */
    {   /* 004085c0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x4085c0u; recomp_jump(c, 0x4085c1u); return;
}
__attribute__((noinline)) void fn_004085c1(X86 *RECOMP_CTX c) {
    {   /* 004085c1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004085c2 RET 0x4 */
}
__attribute__((noinline)) void fn_004085d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004085d0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004085d4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004085d6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004085d7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004085d8 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x4085dau; recomp_jump(c, 0x4085edu); return; }  /* 004085da JE 0x4085ed */
    c->eip = 0x4085dau; recomp_jump(c, 0x4085dcu); return;
}
__attribute__((noinline)) void fn_004085dc(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 004085dc LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 004085df SUB EDX,EAX */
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
    c->eip = 0x4085dfu; recomp_jump(c, 0x4085e1u); return;
}
__attribute__((noinline)) void fn_004085e1(X86 *RECOMP_CTX c) {
L_004085e1: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 004085e1 MOV CL,byte ptr [EAX] */
    wr8((c->r[2] + c->r[0]), (uint8_t)((uint8_t)c->r[1]));  /* 004085e3 MOV byte ptr [EDX + EAX*0x1],CL */
    {   /* 004085e6 INC EAX */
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
    {   /* 004085e7 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x004085e1u); }  /* 004085e9 JNE 0x4085e1 */
    c->eip = 0x4085e9u; recomp_jump(c, 0x4085ebu); return;
}
__attribute__((noinline)) void fn_004085eb(X86 *RECOMP_CTX c) {
    c->eip = 0x4085ebu; recomp_jump(c, 0x4085f1u); return;  /* 004085eb JMP 0x4085f1 */
}
__attribute__((noinline)) void fn_004085ed(X86 *RECOMP_CTX c) {
    wr8((c->r[6] + 0x4u), (uint8_t)(0x0u));  /* 004085ed MOV byte ptr [ESI + 0x4],0x0 */
    c->eip = 0x4085edu; recomp_jump(c, 0x4085f1u); return;
}
__attribute__((noinline)) void fn_004085f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004085f1 MOV EAX,dword ptr [ESI] */
    {   /* 004085f3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004085f5 MOV ECX,ESI */
    {   /* 004085f7 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x4085fau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4085f7u; recomp_jump(c, 0x4085fau); return;
}
__attribute__((noinline)) void fn_004085fa(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 004085fa MOV BL,AL */
    {   /* 004085fc TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4085feu; recomp_jump(c, 0x40860eu); return; }  /* 004085fe JE 0x40860e */
    c->eip = 0x4085feu; recomp_jump(c, 0x408600u); return;
}
__attribute__((noinline)) void fn_00408600(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00408600 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00408602 MOV ECX,ESI */
    {   /* 00408604 CALL dword ptr [EDX + 0x20] */
        uint32_t t_ = rd32((c->r[2] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x408607u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x408604u; recomp_jump(c, 0x408607u); return;
}
bool unit_0040858b(X86* c, uint32_t va) {
    switch (va) {
    case 0x40858b: fn_0040858b(c); return true;
    case 0x408590: fn_00408590(c); return true;
    case 0x40859a: fn_0040859a(c); return true;
    case 0x40859c: fn_0040859c(c); return true;
    case 0x4085a0: fn_004085a0(c); return true;
    case 0x4085a9: fn_004085a9(c); return true;
    case 0x4085ad: fn_004085ad(c); return true;
    case 0x4085b5: fn_004085b5(c); return true;
    case 0x4085be: fn_004085be(c); return true;
    case 0x4085c1: fn_004085c1(c); return true;
    case 0x4085d0: fn_004085d0(c); return true;
    case 0x4085dc: fn_004085dc(c); return true;
    case 0x4085e1: fn_004085e1(c); return true;
    case 0x4085eb: fn_004085eb(c); return true;
    case 0x4085ed: fn_004085ed(c); return true;
    case 0x4085f1: fn_004085f1(c); return true;
    case 0x4085fa: fn_004085fa(c); return true;
    case 0x408600: fn_00408600(c); return true;
    default: return false;
    }
}
