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
__attribute__((noinline)) void fn_005ce445(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce445 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005ce44b MOV EDX,dword ptr [ECX] */
    {   /* 005ce44d PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce44f CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ce455u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ce44fu; recomp_jump(c, 0x5ce455u); return;
}
__attribute__((noinline)) void fn_005ce455(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce455 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce459 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce45d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce45e MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce461 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce464 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce469 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce46eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce469u; recomp_jump(c, 0x5ce46eu); return;
}
__attribute__((noinline)) void fn_005ce46e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce46e MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce474 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce476 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce47bu);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ce476u; recomp_jump(c, 0x5ce47bu); return;
}
__attribute__((noinline)) void fn_005ce47b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce47b MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce47f FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce483 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce484 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce487 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce48a PUSH 0xfbc */
        uint32_t v_ = 0xfbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce48f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce494u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce48fu; recomp_jump(c, 0x5ce494u); return;
}
__attribute__((noinline)) void fn_005ce494(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce494 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005ce49a MOV EAX,dword ptr [ECX] */
    {   /* 005ce49c PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce49e CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ce4a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ce49eu; recomp_jump(c, 0x5ce4a4u); return;
}
__attribute__((noinline)) void fn_005ce4a4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce4a4 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce4a8 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce4ac PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce4ad MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce4b0 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce4b3 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce4b8 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce4bdu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce4b8u; recomp_jump(c, 0x5ce4bdu); return;
}
__attribute__((noinline)) void fn_005ce4bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce4bd MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce4c3 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce4c5 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce4cau);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ce4c5u; recomp_jump(c, 0x5ce4cau); return;
}
__attribute__((noinline)) void fn_005ce4ca(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce4ca MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce4ce FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce4d2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce4d3 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce4d6 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce4d9 PUSH 0xfbd */
        uint32_t v_ = 0xfbdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce4de CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce4e3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce4deu; recomp_jump(c, 0x5ce4e3u); return;
}
__attribute__((noinline)) void fn_005ce4e3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce4e3 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005ce4e9 MOV EDX,dword ptr [ECX] */
    {   /* 005ce4eb PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce4ed CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ce4f3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ce4edu; recomp_jump(c, 0x5ce4f3u); return;
}
__attribute__((noinline)) void fn_005ce4f3(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce4f3 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce4f7 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce4fb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce4fc MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce4ff FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce502 PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce507 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce50cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce507u; recomp_jump(c, 0x5ce50cu); return;
}
__attribute__((noinline)) void fn_005ce50c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce50c MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce512 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce514 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce519u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ce514u; recomp_jump(c, 0x5ce519u); return;
}
__attribute__((noinline)) void fn_005ce519(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce519 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce51d FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce521 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce522 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce525 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce528 PUSH 0xfbe */
        uint32_t v_ = 0xfbeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce52d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce532u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce52du; recomp_jump(c, 0x5ce532u); return;
}
__attribute__((noinline)) void fn_005ce532(X86 *RECOMP_CTX c) {
    c->r[7] = 0xcu;  /* 005ce532 MOV EDI,0xc */
    {   /* 005ce537 ADD ESI,0x60 */
        uint32_t a_ = c->r[6], b_ = 0x60u;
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
    c->r[3] = c->r[3];  /* 005ce53a LEA EBX,dword ptr [EBX] */
    c->eip = 0x5ce53au; recomp_jump(c, 0x5ce540u); return;
}
__attribute__((noinline)) void fn_005ce540(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0xfffffff4u);  /* 005ce540 LEA EAX,dword ptr [EDI + -0xc] */
    {   /* 005ce543 CMP EAX,0x15 */
        uint32_t a_ = c->r[0], b_ = 0x15u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5ce546u; recomp_jump(c, 0x5ce61au); return; }  /* 005ce546 JGE 0x5ce61a */
    c->eip = 0x5ce546u; recomp_jump(c, 0x5ce54cu); return;
}
__attribute__((noinline)) void fn_005ce54c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 005ce54c MOV ECX,dword ptr [ESI] */
    {   /* 005ce54e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ce550u; recomp_jump(c, 0x5ce61au); return; }  /* 005ce550 JE 0x5ce61a */
    c->eip = 0x5ce550u; recomp_jump(c, 0x5ce556u); return;
}
__attribute__((noinline)) void fn_005ce556(X86 *RECOMP_CTX c) {
    {   /* 005ce556 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce55b PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce560 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce565u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce560u; recomp_jump(c, 0x5ce565u); return;
}
__attribute__((noinline)) void fn_005ce565(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce565 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce56b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce56c CALL 0x649800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce571u);
        recomp_call(c, 0x649800u);
    }
    c->eip = 0x5ce56cu; recomp_jump(c, 0x5ce571u); return;
}
__attribute__((noinline)) void fn_005ce571(X86 *RECOMP_CTX c) {
    {   /* 005ce571 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[6]);  /* 005ce572 MOV ECX,dword ptr [ESI] */
    {   /* 005ce574 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce577 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce57c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce581u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce57cu; recomp_jump(c, 0x5ce581u); return;
}
__attribute__((noinline)) void fn_005ce581(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce581 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005ce587 MOV EDX,dword ptr [ECX] */
    {   /* 005ce589 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce58a CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ce590u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ce58au; recomp_jump(c, 0x5ce590u); return;
}
__attribute__((noinline)) void fn_005ce590(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce590 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce594 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce598 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[6]);  /* 005ce599 MOV ECX,dword ptr [ESI] */
    {   /* 005ce59b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce59e PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce5a3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce5a8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce5a3u; recomp_jump(c, 0x5ce5a8u); return;
}
__attribute__((noinline)) void fn_005ce5a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce5a8 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce5ae PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce5af CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce5b4u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ce5afu; recomp_jump(c, 0x5ce5b4u); return;
}
__attribute__((noinline)) void fn_005ce5b4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce5b4 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce5b8 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce5bc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[6]);  /* 005ce5bd MOV ECX,dword ptr [ESI] */
    {   /* 005ce5bf FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce5c2 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce5c7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce5ccu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce5c7u; recomp_jump(c, 0x5ce5ccu); return;
}
__attribute__((noinline)) void fn_005ce5cc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce5cc MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce5d2 CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce5d7u);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x5ce5d2u; recomp_jump(c, 0x5ce5d7u); return;
}
__attribute__((noinline)) void fn_005ce5d7(X86 *RECOMP_CTX c) {
    {   /* 005ce5d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ce5d9u; recomp_jump(c, 0x5ce601u); return; }  /* 005ce5d9 JE 0x5ce601 */
    c->eip = 0x5ce5d9u; recomp_jump(c, 0x5ce5dbu); return;
}
__attribute__((noinline)) void fn_005ce5db(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce5db MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce5e1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce5e2 CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce5e7u);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x5ce5e2u; recomp_jump(c, 0x5ce5e7u); return;
}
__attribute__((noinline)) void fn_005ce5e7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ce5e7 MOV ECX,EAX */
    {   /* 005ce5e9 CALL 0x511820 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce5eeu);
        recomp_call(c, 0x511820u);
    }
    c->eip = 0x5ce5e9u; recomp_jump(c, 0x5ce5eeu); return;
}
__attribute__((noinline)) void fn_005ce5ee(X86 *RECOMP_CTX c) {
    {   /* 005ce5ee TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ce5f0u; recomp_jump(c, 0x5ce601u); return; }  /* 005ce5f0 JE 0x5ce601 */
    c->eip = 0x5ce5f0u; recomp_jump(c, 0x5ce5f2u); return;
}
__attribute__((noinline)) void fn_005ce5f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005ce5f2 MOV EAX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce5f6 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 005ce5fa INC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005ce5fb MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x5ce5ffu; recomp_jump(c, 0x5ce606u); return;  /* 005ce5ff JMP 0x5ce606 */
}
__attribute__((noinline)) void fn_005ce601(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 005ce601 MOV dword ptr [ESP + 0x1c],EBP */
    {   /* 005ce605 INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ce605u; recomp_jump(c, 0x5ce606u); return;
}
__attribute__((noinline)) void fn_005ce606(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce606 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce60a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[6]);  /* 005ce60b MOV ECX,dword ptr [ESI] */
    {   /* 005ce60d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce610 PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce615 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce61au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce615u; recomp_jump(c, 0x5ce61au); return;
}
__attribute__((noinline)) void fn_005ce61a(X86 *RECOMP_CTX c) {
    {   /* 005ce61a INC EDI */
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
    {   /* 005ce61b ADD ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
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
    {   /* 005ce61e CMP EDI,0x21 */
        uint32_t a_ = c->r[7], b_ = 0x21u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5ce621u; recomp_jump(c, 0x5ce540u); return; }  /* 005ce621 JLE 0x5ce540 */
    c->eip = 0x5ce621u; recomp_jump(c, 0x5ce627u); return;
}
__attribute__((noinline)) void fn_005ce627(X86 *RECOMP_CTX c) {
    {   /* 005ce627 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ce628 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ce629 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005ce62a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005ce62b ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ce62e RET 0x8 */
}
__attribute__((noinline)) void fn_005ce640(X86 *RECOMP_CTX c) {
    {   /* 005ce640 SUB ESP,0x10 */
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
    {   /* 005ce643 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce644 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce645 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce646 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ce647 MOV ESI,ECX */
    {   /* 005ce649 CALL 0x5cb250 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce64eu);
        recomp_call(c, 0x5cb250u);
    }
    c->eip = 0x5ce649u; recomp_jump(c, 0x5ce64eu); return;
}
__attribute__((noinline)) void fn_005ce64e(X86 *RECOMP_CTX c) {
    {   /* 005ce64e XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ce650 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 005ce652 MOV dword ptr [ESP + 0x18],EDI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 005ce656 MOV dword ptr [ESP + 0x10],EBP */
    c->r[3] = c->r[3];  /* 005ce65a LEA EBX,dword ptr [EBX] */
    c->eip = 0x5ce65au; recomp_jump(c, 0x5ce660u); return;
}
__attribute__((noinline)) void fn_005ce660(X86 *RECOMP_CTX c) {
    {   /* 005ce660 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce661 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce663 CALL 0x559c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce668u);
        recomp_call(c, 0x559c90u);
    }
    c->eip = 0x5ce663u; recomp_jump(c, 0x5ce668u); return;
}
__attribute__((noinline)) void fn_005ce668(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce668 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce66e ADD ESP,0x8 */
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
    c->r[3] = c->r[0];  /* 005ce671 MOV EBX,EAX */
    {   /* 005ce673 CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce678u);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x5ce673u; recomp_jump(c, 0x5ce678u); return;
}
__attribute__((noinline)) void fn_005ce678(X86 *RECOMP_CTX c) {
    {   /* 005ce678 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ce67au; recomp_jump(c, 0x5ce694u); return; }  /* 005ce67a JE 0x5ce694 */
    c->eip = 0x5ce67au; recomp_jump(c, 0x5ce67cu); return;
}
__attribute__((noinline)) void fn_005ce67c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce67c MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce682 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce683 CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce688u);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x5ce683u; recomp_jump(c, 0x5ce688u); return;
}
__attribute__((noinline)) void fn_005ce688(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005ce688 MOV ECX,EAX */
    {   /* 005ce68a CALL 0x511820 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce68fu);
        recomp_call(c, 0x511820u);
    }
    c->eip = 0x5ce68au; recomp_jump(c, 0x5ce68fu); return;
}
__attribute__((noinline)) void fn_005ce68f(X86 *RECOMP_CTX c) {
    {   /* 005ce68f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ce691u; recomp_jump(c, 0x5ce694u); return; }  /* 005ce691 JE 0x5ce694 */
    c->eip = 0x5ce691u; recomp_jump(c, 0x5ce693u); return;
}
__attribute__((noinline)) void fn_005ce693(X86 *RECOMP_CTX c) {
    {   /* 005ce693 INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ce693u; recomp_jump(c, 0x5ce694u); return;
}
__attribute__((noinline)) void fn_005ce694(X86 *RECOMP_CTX c) {
    {   /* 005ce694 INC EDI */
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
    {   /* 005ce695 CMP EDI,0x15 */
        uint32_t a_ = c->r[7], b_ = 0x15u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5ce698u; recomp_jump(c, 0x5ce660u); return; }  /* 005ce698 JL 0x5ce660 */
    c->eip = 0x5ce698u; recomp_jump(c, 0x5ce69au); return;
}
__attribute__((noinline)) void fn_005ce69a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 005ce69a MOV dword ptr [ESP + 0x10],EBP */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005ce69e FILD dword ptr [ESP + 0x10] */
    {   /* 005ce6a2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005ce6a3 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005ce6a6 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce6a9 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce6ae CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce6b3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce6aeu; recomp_jump(c, 0x5ce6b3u); return;
}
__attribute__((noinline)) void fn_005ce6b3(X86 *RECOMP_CTX c) {
    {   /* 005ce6b3 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5ce6b5u; recomp_jump(c, 0x5ce6b8u); return; }  /* 005ce6b5 JLE 0x5ce6b8 */
    c->eip = 0x5ce6b5u; recomp_jump(c, 0x5ce6b7u); return;
}
__attribute__((noinline)) void fn_005ce6b7(X86 *RECOMP_CTX c) {
    {   /* 005ce6b7 INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5ce6b7u; recomp_jump(c, 0x5ce6b8u); return;
}
__attribute__((noinline)) void fn_005ce6b8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce6b8 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce6be PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce6c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce6c2 CALL 0x6492d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce6c7u);
        recomp_call(c, 0x6492d0u);
    }
    c->eip = 0x5ce6c2u; recomp_jump(c, 0x5ce6c7u); return;
}
__attribute__((noinline)) void fn_005ce6c7(X86 *RECOMP_CTX c) {
    {   /* 005ce6c7 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 005ce6cb MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005ce6d1 MOV EAX,dword ptr [ECX] */
    {   /* 005ce6d3 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce6d5 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ce6dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ce6d5u; recomp_jump(c, 0x5ce6dbu); return;
}
__attribute__((noinline)) void fn_005ce6db(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005ce6db MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005ce6df FILD dword ptr [ESP + 0x14] */
    {   /* 005ce6e3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ce6e4 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ce6e7 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce6ea PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce6ef CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce6f4u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce6efu; recomp_jump(c, 0x5ce6f4u); return;
}
__attribute__((noinline)) void fn_005ce6f4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 005ce6f4 FLD float ptr [0xa60f94] */
    {   /* 005ce6fa FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ce6fe FNSTSW AX */
    {   /* 005ce700 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ce703u; recomp_jump(c, 0x5ce70fu); return; }  /* 005ce703 JNE 0x5ce70f */
    c->eip = 0x5ce703u; recomp_jump(c, 0x5ce705u); return;
}
__attribute__((noinline)) void fn_005ce705(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005ce705 MOV dword ptr [ESP + 0x14],0x0 */
    c->eip = 0x5ce70du; recomp_jump(c, 0x5ce717u); return;  /* 005ce70d JMP 0x5ce717 */
}
__attribute__((noinline)) void fn_005ce70f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005ce70f MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 005ce713 MOV dword ptr [ESP + 0x14],ECX */
    c->eip = 0x5ce713u; recomp_jump(c, 0x5ce717u); return;
}
__attribute__((noinline)) void fn_005ce717(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce717 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce71d PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce71f CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce724u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ce71fu; recomp_jump(c, 0x5ce724u); return;
}
__attribute__((noinline)) void fn_005ce724(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce724 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce728 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce72c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ce72d MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ce730 FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005ce734 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce737 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce73c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce741u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce73cu; recomp_jump(c, 0x5ce741u); return;
}
__attribute__((noinline)) void fn_005ce741(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005ce741 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ce745 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ce748 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce749 PUSH 0xfba */
        uint32_t v_ = 0xfbau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce74e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce753u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce74eu; recomp_jump(c, 0x5ce753u); return;
}
__attribute__((noinline)) void fn_005ce753(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce753 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce759 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce75b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce75d CALL 0x6492d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce762u);
        recomp_call(c, 0x6492d0u);
    }
    c->eip = 0x5ce75du; recomp_jump(c, 0x5ce762u); return;
}
__attribute__((noinline)) void fn_005ce762(X86 *RECOMP_CTX c) {
    {   /* 005ce762 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 005ce766 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005ce76c MOV EAX,dword ptr [ECX] */
    {   /* 005ce76e PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce770 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ce776u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ce770u; recomp_jump(c, 0x5ce776u); return;
}
__attribute__((noinline)) void fn_005ce776(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce776 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce77a FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce77e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ce77f MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ce782 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce785 PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce78a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce78fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce78au; recomp_jump(c, 0x5ce78fu); return;
}
__attribute__((noinline)) void fn_005ce78f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 005ce78f FLD float ptr [0xa60f94] */
    {   /* 005ce795 FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ce799 FNSTSW AX */
    {   /* 005ce79b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ce79eu; recomp_jump(c, 0x5ce7aau); return; }  /* 005ce79e JNE 0x5ce7aa */
    c->eip = 0x5ce79eu; recomp_jump(c, 0x5ce7a0u); return;
}
__attribute__((noinline)) void fn_005ce7a0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005ce7a0 MOV dword ptr [ESP + 0x14],0x0 */
    c->eip = 0x5ce7a8u; recomp_jump(c, 0x5ce7b2u); return;  /* 005ce7a8 JMP 0x5ce7b2 */
}
__attribute__((noinline)) void fn_005ce7aa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005ce7aa MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 005ce7ae MOV dword ptr [ESP + 0x14],ECX */
    c->eip = 0x5ce7aeu; recomp_jump(c, 0x5ce7b2u); return;
}
__attribute__((noinline)) void fn_005ce7b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce7b2 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce7b8 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce7ba CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce7bfu);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ce7bau; recomp_jump(c, 0x5ce7bfu); return;
}
__attribute__((noinline)) void fn_005ce7bf(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce7bf MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce7c3 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce7c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ce7c8 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ce7cb FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005ce7cf FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce7d2 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce7d7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce7dcu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce7d7u; recomp_jump(c, 0x5ce7dcu); return;
}
__attribute__((noinline)) void fn_005ce7dc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005ce7dc MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ce7e0 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ce7e3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce7e4 PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce7e9 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce7eeu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce7e9u; recomp_jump(c, 0x5ce7eeu); return;
}
__attribute__((noinline)) void fn_005ce7ee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce7ee MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce7f4 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce7f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce7f8 CALL 0x6492d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce7fdu);
        recomp_call(c, 0x6492d0u);
    }
    c->eip = 0x5ce7f8u; recomp_jump(c, 0x5ce7fdu); return;
}
__attribute__((noinline)) void fn_005ce7fd(X86 *RECOMP_CTX c) {
    {   /* 005ce7fd FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 005ce801 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005ce807 MOV EAX,dword ptr [ECX] */
    {   /* 005ce809 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce80b CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ce811u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ce80bu; recomp_jump(c, 0x5ce811u); return;
}
__attribute__((noinline)) void fn_005ce811(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce811 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce815 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce819 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ce81a MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ce81d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce820 PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce825 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce82au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce825u; recomp_jump(c, 0x5ce82au); return;
}
__attribute__((noinline)) void fn_005ce82a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 005ce82a FLD float ptr [0xa60f94] */
    {   /* 005ce830 FCOMP float ptr [ESP + 0x10] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x10u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ce834 FNSTSW AX */
    {   /* 005ce836 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5ce839u; recomp_jump(c, 0x5ce845u); return; }  /* 005ce839 JNE 0x5ce845 */
    c->eip = 0x5ce839u; recomp_jump(c, 0x5ce83bu); return;
}
__attribute__((noinline)) void fn_005ce83b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 005ce83b MOV dword ptr [ESP + 0x14],0x0 */
    c->eip = 0x5ce843u; recomp_jump(c, 0x5ce84du); return;  /* 005ce843 JMP 0x5ce84d */
}
__attribute__((noinline)) void fn_005ce845(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005ce845 MOV ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 005ce849 MOV dword ptr [ESP + 0x14],ECX */
    c->eip = 0x5ce849u; recomp_jump(c, 0x5ce84du); return;
}
__attribute__((noinline)) void fn_005ce84d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce84d MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce853 PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce855 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce85au);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ce855u; recomp_jump(c, 0x5ce85au); return;
}
__attribute__((noinline)) void fn_005ce85a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce85a MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce85e FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce862 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ce863 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ce866 FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005ce86a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce86d PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce872 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce877u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce872u; recomp_jump(c, 0x5ce877u); return;
}
__attribute__((noinline)) void fn_005ce877(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 005ce877 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 005ce87b MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 005ce87e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce87f PUSH 0xfbc */
        uint32_t v_ = 0xfbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce884 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce889u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce884u; recomp_jump(c, 0x5ce889u); return;
}
__attribute__((noinline)) void fn_005ce889(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce889 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005ce88f MOV EAX,dword ptr [ECX] */
    {   /* 005ce891 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce893 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ce899u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ce893u; recomp_jump(c, 0x5ce899u); return;
}
__attribute__((noinline)) void fn_005ce899(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce899 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce89d FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce8a1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce8a2 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce8a5 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce8a8 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce8ad CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce8b2u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce8adu; recomp_jump(c, 0x5ce8b2u); return;
}
__attribute__((noinline)) void fn_005ce8b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce8b2 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce8b8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce8ba CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce8bfu);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ce8bau; recomp_jump(c, 0x5ce8bfu); return;
}
__attribute__((noinline)) void fn_005ce8bf(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce8bf MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce8c3 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce8c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce8c8 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce8cb FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce8ce PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce8d3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce8d8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce8d3u; recomp_jump(c, 0x5ce8d8u); return;
}
__attribute__((noinline)) void fn_005ce8d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce8d8 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005ce8de MOV EDX,dword ptr [ECX] */
    {   /* 005ce8e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce8e2 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ce8e8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ce8e2u; recomp_jump(c, 0x5ce8e8u); return;
}
__attribute__((noinline)) void fn_005ce8e8(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce8e8 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce8ec FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce8f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce8f1 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce8f4 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce8f7 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce8fc CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce901u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce8fcu; recomp_jump(c, 0x5ce901u); return;
}
__attribute__((noinline)) void fn_005ce901(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce901 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce907 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce909 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce90eu);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ce909u; recomp_jump(c, 0x5ce90eu); return;
}
__attribute__((noinline)) void fn_005ce90e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce90e MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce912 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce916 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce917 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce91a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce91d PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce922 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce927u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce922u; recomp_jump(c, 0x5ce927u); return;
}
__attribute__((noinline)) void fn_005ce927(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce927 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005ce92d MOV EAX,dword ptr [ECX] */
    {   /* 005ce92f PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce931 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ce937u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ce931u; recomp_jump(c, 0x5ce937u); return;
}
__attribute__((noinline)) void fn_005ce937(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce937 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce93b FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce93f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce940 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce943 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce946 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce94b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce950u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce94bu; recomp_jump(c, 0x5ce950u); return;
}
__attribute__((noinline)) void fn_005ce950(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce950 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce956 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce958 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce95du);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ce958u; recomp_jump(c, 0x5ce95du); return;
}
__attribute__((noinline)) void fn_005ce95d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce95d MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce961 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce965 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce966 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce969 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce96c PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce971 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce976u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce971u; recomp_jump(c, 0x5ce976u); return;
}
__attribute__((noinline)) void fn_005ce976(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce976 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005ce97c MOV EDX,dword ptr [ECX] */
    {   /* 005ce97e PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce980 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ce986u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ce980u; recomp_jump(c, 0x5ce986u); return;
}
__attribute__((noinline)) void fn_005ce986(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce986 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce98a FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce98e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce98f MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce992 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce995 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce99a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce99fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce99au; recomp_jump(c, 0x5ce99fu); return;
}
__attribute__((noinline)) void fn_005ce99f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce99f MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce9a5 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce9a7 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce9acu);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ce9a7u; recomp_jump(c, 0x5ce9acu); return;
}
__attribute__((noinline)) void fn_005ce9ac(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce9ac MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce9b0 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce9b4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce9b5 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce9b8 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce9bb PUSH 0xfba */
        uint32_t v_ = 0xfbau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce9c0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce9c5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce9c0u; recomp_jump(c, 0x5ce9c5u); return;
}
__attribute__((noinline)) void fn_005ce9c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce9c5 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005ce9cb MOV EAX,dword ptr [ECX] */
    {   /* 005ce9cd PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce9cf CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ce9d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ce9cfu; recomp_jump(c, 0x5ce9d5u); return;
}
__attribute__((noinline)) void fn_005ce9d5(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce9d5 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce9d9 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ce9dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ce9de MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ce9e1 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ce9e4 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce9e9 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce9eeu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ce9e9u; recomp_jump(c, 0x5ce9eeu); return;
}
__attribute__((noinline)) void fn_005ce9ee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ce9ee MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ce9f4 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ce9f6 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ce9fbu);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ce9f6u; recomp_jump(c, 0x5ce9fbu); return;
}
__attribute__((noinline)) void fn_005ce9fb(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ce9fb MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ce9ff FILD dword ptr [ESP + 0x1c] */
    {   /* 005cea03 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005cea04 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005cea07 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cea0a PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cea0f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cea14u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cea0fu; recomp_jump(c, 0x5cea14u); return;
}
__attribute__((noinline)) void fn_005cea14(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005cea14 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005cea1a MOV EDX,dword ptr [ECX] */
    {   /* 005cea1c PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cea1e CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5cea24u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5cea1eu; recomp_jump(c, 0x5cea24u); return;
}
__attribute__((noinline)) void fn_005cea24(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005cea24 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005cea28 FILD dword ptr [ESP + 0x1c] */
    {   /* 005cea2c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005cea2d MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005cea30 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cea33 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cea38 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cea3du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cea38u; recomp_jump(c, 0x5cea3du); return;
}
__attribute__((noinline)) void fn_005cea3d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005cea3d MOV ECX,dword ptr [0xad51d4] */
    {   /* 005cea43 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cea45 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cea4au);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5cea45u; recomp_jump(c, 0x5cea4au); return;
}
__attribute__((noinline)) void fn_005cea4a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005cea4a MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005cea4e FILD dword ptr [ESP + 0x1c] */
    {   /* 005cea52 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005cea53 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005cea56 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cea59 PUSH 0xfbc */
        uint32_t v_ = 0xfbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cea5e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cea63u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cea5eu; recomp_jump(c, 0x5cea63u); return;
}
__attribute__((noinline)) void fn_005cea63(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005cea63 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 005cea69 MOV EAX,dword ptr [ECX] */
    {   /* 005cea6b PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cea6d CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5cea73u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5cea6du; recomp_jump(c, 0x5cea73u); return;
}
__attribute__((noinline)) void fn_005cea73(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005cea73 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005cea77 FILD dword ptr [ESP + 0x1c] */
    {   /* 005cea7b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005cea7c MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005cea7f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cea82 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cea87 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cea8cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cea87u; recomp_jump(c, 0x5cea8cu); return;
}
__attribute__((noinline)) void fn_005cea8c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005cea8c MOV ECX,dword ptr [0xad51d4] */
    {   /* 005cea92 PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cea94 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cea99u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5cea94u; recomp_jump(c, 0x5cea99u); return;
}
__attribute__((noinline)) void fn_005cea99(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005cea99 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005cea9d FILD dword ptr [ESP + 0x1c] */
    {   /* 005ceaa1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ceaa2 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ceaa5 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ceaa8 PUSH 0xfbd */
        uint32_t v_ = 0xfbdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceaad CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceab2u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ceaadu; recomp_jump(c, 0x5ceab2u); return;
}
__attribute__((noinline)) void fn_005ceab2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ceab2 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005ceab8 MOV EDX,dword ptr [ECX] */
    {   /* 005ceaba PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceabc CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ceac2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ceabcu; recomp_jump(c, 0x5ceac2u); return;
}
__attribute__((noinline)) void fn_005ceac2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ceac2 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ceac6 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ceaca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ceacb MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ceace FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cead1 PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cead6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceadbu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cead6u; recomp_jump(c, 0x5ceadbu); return;
}
__attribute__((noinline)) void fn_005ceadb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ceadb MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ceae1 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceae3 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceae8u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ceae3u; recomp_jump(c, 0x5ceae8u); return;
}
__attribute__((noinline)) void fn_005ceae8(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ceae8 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ceaec FILD dword ptr [ESP + 0x1c] */
    {   /* 005ceaf0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005ceaf1 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005ceaf4 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ceaf7 PUSH 0xfbe */
        uint32_t v_ = 0xfbeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceafc CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceb01u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ceafcu; recomp_jump(c, 0x5ceb01u); return;
}
__attribute__((noinline)) void fn_005ceb01(X86 *RECOMP_CTX c) {
    c->r[7] = 0xcu;  /* 005ceb01 MOV EDI,0xc */
    c->r[3] = (c->r[6] + 0x60u);  /* 005ceb06 LEA EBX,dword ptr [ESI + 0x60] */
    c->r[4] = c->r[4];  /* 005ceb09 LEA ESP,dword ptr [ESP] */
    c->eip = 0x5ceb09u; recomp_jump(c, 0x5ceb10u); return;
}
__attribute__((noinline)) void fn_005ceb10(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0xfffffff4u);  /* 005ceb10 LEA EAX,dword ptr [EDI + -0xc] */
    {   /* 005ceb13 CMP EAX,0x15 */
        uint32_t a_ = c->r[0], b_ = 0x15u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5ceb16u; recomp_jump(c, 0x5cebeau); return; }  /* 005ceb16 JGE 0x5cebea */
    c->eip = 0x5ceb16u; recomp_jump(c, 0x5ceb1cu); return;
}
__attribute__((noinline)) void fn_005ceb1c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 005ceb1c MOV ECX,dword ptr [EBX] */
    {   /* 005ceb1e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ceb20u; recomp_jump(c, 0x5cebeau); return; }  /* 005ceb20 JE 0x5cebea */
    c->eip = 0x5ceb20u; recomp_jump(c, 0x5ceb26u); return;
}
__attribute__((noinline)) void fn_005ceb26(X86 *RECOMP_CTX c) {
    {   /* 005ceb26 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceb2b PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceb30 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceb35u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ceb30u; recomp_jump(c, 0x5ceb35u); return;
}
__attribute__((noinline)) void fn_005ceb35(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ceb35 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ceb3b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceb3c CALL 0x649800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceb41u);
        recomp_call(c, 0x649800u);
    }
    c->eip = 0x5ceb3cu; recomp_jump(c, 0x5ceb41u); return;
}
__attribute__((noinline)) void fn_005ceb41(X86 *RECOMP_CTX c) {
    {   /* 005ceb41 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[3]);  /* 005ceb42 MOV ECX,dword ptr [EBX] */
    {   /* 005ceb44 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ceb47 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceb4c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceb51u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ceb4cu; recomp_jump(c, 0x5ceb51u); return;
}
__attribute__((noinline)) void fn_005ceb51(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ceb51 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005ceb57 MOV EDX,dword ptr [ECX] */
    {   /* 005ceb59 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceb5a CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5ceb60u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5ceb5au; recomp_jump(c, 0x5ceb60u); return;
}
__attribute__((noinline)) void fn_005ceb60(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ceb60 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ceb64 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ceb68 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[3]);  /* 005ceb69 MOV ECX,dword ptr [EBX] */
    {   /* 005ceb6b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ceb6e PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceb73 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceb78u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ceb73u; recomp_jump(c, 0x5ceb78u); return;
}
__attribute__((noinline)) void fn_005ceb78(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ceb78 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ceb7e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceb7f CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceb84u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5ceb7fu; recomp_jump(c, 0x5ceb84u); return;
}
__attribute__((noinline)) void fn_005ceb84(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 005ceb84 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 005ceb88 FILD dword ptr [ESP + 0x1c] */
    {   /* 005ceb8c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[3]);  /* 005ceb8d MOV ECX,dword ptr [EBX] */
    {   /* 005ceb8f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005ceb92 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceb97 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceb9cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ceb97u; recomp_jump(c, 0x5ceb9cu); return;
}
__attribute__((noinline)) void fn_005ceb9c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005ceb9c MOV ECX,dword ptr [0xad51d4] */
    {   /* 005ceba2 CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceba7u);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x5ceba2u; recomp_jump(c, 0x5ceba7u); return;
}
__attribute__((noinline)) void fn_005ceba7(X86 *RECOMP_CTX c) {
    {   /* 005ceba7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ceba9u; recomp_jump(c, 0x5cebd1u); return; }  /* 005ceba9 JE 0x5cebd1 */
    c->eip = 0x5ceba9u; recomp_jump(c, 0x5cebabu); return;
}
__attribute__((noinline)) void fn_005cebab(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005cebab MOV ECX,dword ptr [0xad51d4] */
    {   /* 005cebb1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cebb2 CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cebb7u);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x5cebb2u; recomp_jump(c, 0x5cebb7u); return;
}
__attribute__((noinline)) void fn_005cebb7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005cebb7 MOV ECX,EAX */
    {   /* 005cebb9 CALL 0x511820 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cebbeu);
        recomp_call(c, 0x511820u);
    }
    c->eip = 0x5cebb9u; recomp_jump(c, 0x5cebbeu); return;
}
__attribute__((noinline)) void fn_005cebbe(X86 *RECOMP_CTX c) {
    {   /* 005cebbe TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cebc0u; recomp_jump(c, 0x5cebd1u); return; }  /* 005cebc0 JE 0x5cebd1 */
    c->eip = 0x5cebc0u; recomp_jump(c, 0x5cebc2u); return;
}
__attribute__((noinline)) void fn_005cebc2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005cebc2 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005cebc6 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 005cebca INC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 005cebcb MOV dword ptr [ESP + 0x18],EAX */
    c->eip = 0x5cebcfu; recomp_jump(c, 0x5cebd6u); return;  /* 005cebcf JMP 0x5cebd6 */
}
__attribute__((noinline)) void fn_005cebd1(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 005cebd1 MOV dword ptr [ESP + 0x14],EBP */
    {   /* 005cebd5 INC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5cebd5u; recomp_jump(c, 0x5cebd6u); return;
}
__attribute__((noinline)) void fn_005cebd6(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005cebd6 FILD dword ptr [ESP + 0x14] */
    {   /* 005cebda PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[3]);  /* 005cebdb MOV ECX,dword ptr [EBX] */
    {   /* 005cebdd FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cebe0 PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cebe5 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cebeau);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cebe5u; recomp_jump(c, 0x5cebeau); return;
}
__attribute__((noinline)) void fn_005cebea(X86 *RECOMP_CTX c) {
    {   /* 005cebea INC EDI */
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
    {   /* 005cebeb ADD EBX,0x4 */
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
    {   /* 005cebee CMP EDI,0x21 */
        uint32_t a_ = c->r[7], b_ = 0x21u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5cebf1u; recomp_jump(c, 0x5ceb10u); return; }  /* 005cebf1 JLE 0x5ceb10 */
    c->eip = 0x5cebf1u; recomp_jump(c, 0x5cebf7u); return;
}
__attribute__((noinline)) void fn_005cebf7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005cebf7 MOV ECX,ESI */
    {   /* 005cebf9 CALL 0x5ccfe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cebfeu);
        recomp_call(c, 0x5ccfe0u);
    }
    c->eip = 0x5cebf9u; recomp_jump(c, 0x5cebfeu); return;
}
__attribute__((noinline)) void fn_005cebfe(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005cebfe MOV ECX,ESI */
    {   /* 005cec00 CALL 0x5cb310 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cec05u);
        recomp_call(c, 0x5cb310u);
    }
    c->eip = 0x5cec00u; recomp_jump(c, 0x5cec05u); return;
}
__attribute__((noinline)) void fn_005cec05(X86 *RECOMP_CTX c) {
    {   /* 005cec05 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = c->r[6];  /* 005cec06 MOV ECX,ESI */
    {   /* 005cec08 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005cec09 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005cec0a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005cec0b ADD ESP,0x10 */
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
    c->eip = 0x5cec0eu; recomp_jump(c, 0x5caa50u); return;  /* 005cec0e JMP 0x5caa50 */
}
__attribute__((noinline)) void fn_005cec20(X86 *RECOMP_CTX c) {
    {   /* 005cec20 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec21 PUSH 0x41b */
        uint32_t v_ = 0x41bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec26 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cec2bu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5cec26u; recomp_jump(c, 0x5cec2bu); return;
}
__attribute__((noinline)) void fn_005cec2b(X86 *RECOMP_CTX c) {
    {   /* 005cec2b ADD ESP,0x4 */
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
    {   /* 005cec2e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cec30u; recomp_jump(c, 0x5cec3au); return; }  /* 005cec30 JE 0x5cec3a */
    c->eip = 0x5cec30u; recomp_jump(c, 0x5cec32u); return;
}
__attribute__((noinline)) void fn_005cec32(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005cec32 MOV EDX,dword ptr [EAX] */
    {   /* 005cec34 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005cec36 MOV ECX,EAX */
    {   /* 005cec38 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5cec3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5cec38u; recomp_jump(c, 0x5cec3au); return;
}
__attribute__((noinline)) void fn_005cec3a(X86 *RECOMP_CTX c) {
    {   /* 005cec3a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec3b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec3c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec3e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec40 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cec45u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5cec40u; recomp_jump(c, 0x5cec45u); return;
}
__attribute__((noinline)) void fn_005cec45(X86 *RECOMP_CTX c) {
    {   /* 005cec45 ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 005cec48 MOV ESI,EAX */
    {   /* 005cec4a CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cec4fu);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x5cec4au; recomp_jump(c, 0x5cec4fu); return;
}
__attribute__((noinline)) void fn_005cec4f(X86 *RECOMP_CTX c) {
    {   /* 005cec4f FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 005cec53 MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 005cec56 PUSH 0xa2a418 */
        uint32_t v_ = 0xa2a418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec5b CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cec60u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x5cec5bu; recomp_jump(c, 0x5cec60u); return;
}
__attribute__((noinline)) void fn_005cec60(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 005cec60 MOV EBP,EAX */
    c->r[1] = c->r[5];  /* 005cec62 MOV ECX,EBP */
    {   /* 005cec64 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cec69u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5cec64u; recomp_jump(c, 0x5cec69u); return;
}
__attribute__((noinline)) void fn_005cec69(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005cec69 MOV ESI,EAX */
    {   /* 005cec6b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cec6du; recomp_jump(c, 0x5cedafu); return; }  /* 005cec6d JE 0x5cedaf */
    c->eip = 0x5cec6du; recomp_jump(c, 0x5cec73u); return;
}
__attribute__((noinline)) void fn_005cec73(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005cec73 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005cec75 MOV ECX,ESI */
    {   /* 005cec77 CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5cec7au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5cec77u; recomp_jump(c, 0x5cec7au); return;
}
__attribute__((noinline)) void fn_005cec7a(X86 *RECOMP_CTX c) {
    {   /* 005cec7a CMP EAX,0x41b */
        uint32_t a_ = c->r[0], b_ = 0x41bu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cec7fu; recomp_jump(c, 0x5ceda0u); return; }  /* 005cec7f JNE 0x5ceda0 */
    c->eip = 0x5cec7fu; recomp_jump(c, 0x5cec85u); return;
}
__attribute__((noinline)) void fn_005cec85(X86 *RECOMP_CTX c) {
    {   /* 005cec85 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec86 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec87 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec89 PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec8e PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec93 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec95 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cec96 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5cec9bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5cec96u; recomp_jump(c, 0x5cec9bu); return;
}
__attribute__((noinline)) void fn_005cec9b(X86 *RECOMP_CTX c) {
    {   /* 005cec9b ADD ESP,0x14 */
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
    {   /* 005cec9e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cec9f MOV ECX,ESI */
    {   /* 005ceca1 CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceca6u);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x5ceca1u; recomp_jump(c, 0x5ceca6u); return;
}
__attribute__((noinline)) void fn_005ceca6(X86 *RECOMP_CTX c) {
    {   /* 005ceca6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceca8 PUSH 0xabf05c */
        uint32_t v_ = 0xabf05cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cecad PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cecb2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cecb4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cecb5 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5cecbau);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5cecb5u; recomp_jump(c, 0x5cecbau); return;
}
__attribute__((noinline)) void fn_005cecba(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005cecba MOV EDI,EAX */
    c->r[3] = (c->r[7] + 0x28u);  /* 005cecbc LEA EBX,dword ptr [EDI + 0x28] */
    {   /* 005cecbf ADD ESP,0x14 */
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
    {   /* 005cecc2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[3];  /* 005cecc4 MOV ECX,EBX */
    c->eip = 0x5cecc4u; recomp_jump(c, 0x5cecc6u); return;
}
__attribute__((noinline)) void fn_005cecc6(X86 *RECOMP_CTX c) {
    {   /* 005cecc6 CMP dword ptr [ECX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x5cecc9u; recomp_jump(c, 0x5ced8bu); return; }  /* 005cecc9 JE 0x5ced8b */
    c->eip = 0x5cecc9u; recomp_jump(c, 0x5ceccfu); return;
}
__attribute__((noinline)) void fn_005ceccf(X86 *RECOMP_CTX c) {
    {   /* 005ceccf INC EAX */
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
    {   /* 005cecd0 ADD ECX,0x4 */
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
    {   /* 005cecd3 CMP EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5cecd6u; recomp_jump(c, 0x5cecc6u); return; }  /* 005cecd6 JL 0x5cecc6 */
    c->eip = 0x5cecd6u; recomp_jump(c, 0x5cecd8u); return;
}
__attribute__((noinline)) void fn_005cecd8(X86 *RECOMP_CTX c) {
    {   /* 005cecd8 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005cecdd MOV ECX,EBP */
    {   /* 005cecdf CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cece4u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5cecdfu; recomp_jump(c, 0x5cece4u); return;
}
__attribute__((noinline)) void fn_005cece4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 005cece4 FLD float ptr [0xa25b74] */
    {   /* 005cecea FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cecec FNSTSW AX */
    {   /* 005cecee TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5cecf1u; recomp_jump(c, 0x5ced0eu); return; }  /* 005cecf1 JNP 0x5ced0e */
    c->eip = 0x5cecf1u; recomp_jump(c, 0x5cecf3u); return;
}
__attribute__((noinline)) void fn_005cecf3(X86 *RECOMP_CTX c) {
    {   /* 005cecf3 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005cecf8 MOV ECX,EBP */
    {   /* 005cecfa CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cecffu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5cecfau; recomp_jump(c, 0x5cecffu); return;
}
__attribute__((noinline)) void fn_005cecff(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 005cecff FLD float ptr [0xa25b78] */
    {   /* 005ced05 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005ced07 FNSTSW AX */
    {   /* 005ced09 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5ced0cu; recomp_jump(c, 0x5ced1fu); return; }  /* 005ced0c JP 0x5ced1f */
    c->eip = 0x5ced0cu; recomp_jump(c, 0x5ced0eu); return;
}
__attribute__((noinline)) void fn_005ced0e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 005ced0e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 005ced12 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ced13 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ced18 MOV ECX,EBP */
    {   /* 005ced1a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ced1fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5ced1au; recomp_jump(c, 0x5ced1fu); return;
}
__attribute__((noinline)) void fn_005ced1f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005ced1f MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 005ced23 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ced24 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 005ced29 MOV ECX,EBP */
    {   /* 005ced2b CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ced30u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5ced2bu; recomp_jump(c, 0x5ced30u); return;
}
__attribute__((noinline)) void fn_005ced30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005ced30 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32(c->r[3]);  /* 005ced34 MOV ECX,dword ptr [EBX] */
    {   /* 005ced36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ced37 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ced3c CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ced41u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5ced3cu; recomp_jump(c, 0x5ced41u); return;
}
__attribute__((noinline)) void fn_005ced41(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 005ced41 MOV ECX,dword ptr [EBX] */
    {   /* 005ced43 PUSH 0xfd4 */
        uint32_t v_ = 0xfd4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ced48 ADD EDI,0x34 */
        uint32_t a_ = c->r[7], b_ = 0x34u;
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
    {   /* 005ced4b CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ced50u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5ced4bu; recomp_jump(c, 0x5ced50u); return;
}
__attribute__((noinline)) void fn_005ced50(X86 *RECOMP_CTX c) {
    {   /* 005ced50 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ced55u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5ced50u; recomp_jump(c, 0x5ced55u); return;
}
__attribute__((noinline)) void fn_005ced55(X86 *RECOMP_CTX c) {
    {   /* 005ced55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ced56 MOV ECX,EDI */
    {   /* 005ced58 CALL 0x577200 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ced5du);
        recomp_call(c, 0x577200u);
    }
    c->eip = 0x5ced58u; recomp_jump(c, 0x5ced5du); return;
}
__attribute__((noinline)) void fn_005ced5d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 005ced5d MOV ECX,dword ptr [EBX] */
    {   /* 005ced5f PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ced64 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ced69u);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5ced64u; recomp_jump(c, 0x5ced69u); return;
}
__attribute__((noinline)) void fn_005ced69(X86 *RECOMP_CTX c) {
    {   /* 005ced69 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ced6a MOV ECX,EDI */
    {   /* 005ced6c CALL 0x5750b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ced71u);
        recomp_call(c, 0x5750b0u);
    }
    c->eip = 0x5ced6cu; recomp_jump(c, 0x5ced71u); return;
}
__attribute__((noinline)) void fn_005ced71(X86 *RECOMP_CTX c) {
    {   /* 005ced71 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005ced73 MOV ECX,EDI */
    {   /* 005ced75 CALL 0x572600 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ced7au);
        recomp_call(c, 0x572600u);
    }
    c->eip = 0x5ced75u; recomp_jump(c, 0x5ced7au); return;
}
__attribute__((noinline)) void fn_005ced7a(X86 *RECOMP_CTX c) {
    {   /* 005ced7a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005ced7c MOV ECX,ESI */
    {   /* 005ced7e CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ced83u);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5ced7eu; recomp_jump(c, 0x5ced83u); return;
}
__attribute__((noinline)) void fn_005ced83(X86 *RECOMP_CTX c) {
    {   /* 005ced83 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ced84 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005ced85 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005ced86 MOV AL,0x1 */
    {   /* 005ced88 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005ced89 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ced8a RET */
}
__attribute__((noinline)) void fn_005ced8b(X86 *RECOMP_CTX c) {
    {   /* 005ced8b PUSH 0xa2a3c8 */
        uint32_t v_ = 0xa2a3c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ced90 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ced95u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x5ced90u; recomp_jump(c, 0x5ced95u); return;
}
__attribute__((noinline)) void fn_005ced95(X86 *RECOMP_CTX c) {
    {   /* 005ced95 ADD ESP,0x4 */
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
    {   /* 005ced98 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005ced99 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005ced9a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005ced9b XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005ced9d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005ced9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005ced9f RET */
}
__attribute__((noinline)) void fn_005ceda0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 005ceda0 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 005ceda3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5ceda5u; recomp_jump(c, 0x5cedafu); return; }  /* 005ceda5 JE 0x5cedaf */
    c->eip = 0x5ceda5u; recomp_jump(c, 0x5ceda7u); return;
}
__attribute__((noinline)) void fn_005ceda7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005ceda7 MOV EDX,dword ptr [ESI] */
    {   /* 005ceda9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cedab MOV ECX,ESI */
    {   /* 005cedad CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5cedafu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5cedadu; recomp_jump(c, 0x5cedafu); return;
}
__attribute__((noinline)) void fn_005cedaf(X86 *RECOMP_CTX c) {
    {   /* 005cedaf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005cedb0 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005cedb2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 005cedb3 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cedb4 RET */
}
__attribute__((noinline)) void fn_005cedc0(X86 *RECOMP_CTX c) {
    {   /* 005cedc0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cedc1 PUSH 0x41b */
        uint32_t v_ = 0x41bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cedc6 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cedcbu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5cedc6u; recomp_jump(c, 0x5cedcbu); return;
}
__attribute__((noinline)) void fn_005cedcb(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005cedcb MOV ESI,EAX */
    {   /* 005cedcd ADD ESP,0x4 */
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
    {   /* 005cedd0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cedd2u; recomp_jump(c, 0x5cedfdu); return; }  /* 005cedd2 JE 0x5cedfd */
    c->eip = 0x5cedd2u; recomp_jump(c, 0x5cedd4u); return;
}
__attribute__((noinline)) void fn_005cedd4(X86 *RECOMP_CTX c) {
    {   /* 005cedd4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cedd5 MOV ECX,ESI */
    {   /* 005cedd7 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceddcu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5cedd7u; recomp_jump(c, 0x5ceddcu); return;
}
__attribute__((noinline)) void fn_005ceddc(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005ceddc MOV EDI,EAX */
    {   /* 005cedde TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cede0u; recomp_jump(c, 0x5cedfcu); return; }  /* 005cede0 JE 0x5cedfc */
    c->eip = 0x5cede0u; recomp_jump(c, 0x5cede2u); return;
}
__attribute__((noinline)) void fn_005cede2(X86 *RECOMP_CTX c) {
    {   /* 005cede2 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cede7 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cedec MOV ECX,ESI */
    {   /* 005cedee CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cedf3u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cedeeu; recomp_jump(c, 0x5cedf3u); return;
}
__attribute__((noinline)) void fn_005cedf3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005cedf3 MOV ECX,EDI */
    {   /* 005cedf5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005cedf6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5cedf7u; recomp_jump(c, 0x5779c0u); return;  /* 005cedf7 JMP 0x5779c0 */
}
__attribute__((noinline)) void fn_005cedfc(X86 *RECOMP_CTX c) {
    {   /* 005cedfc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5cedfcu; recomp_jump(c, 0x5cedfdu); return;
}
__attribute__((noinline)) void fn_005cedfd(X86 *RECOMP_CTX c) {
    {   /* 005cedfd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cedfe RET */
}
__attribute__((noinline)) void fn_005cee00(X86 *RECOMP_CTX c) {
    {   /* 005cee00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cee01 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005cee02 MOV EDI,ECX */
    c->r[6] = (c->r[7] + 0x34u);  /* 005cee04 LEA ESI,dword ptr [EDI + 0x34] */
    c->r[1] = c->r[6];  /* 005cee07 MOV ECX,ESI */
    {   /* 005cee09 CALL 0x570f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cee0eu);
        recomp_call(c, 0x570f90u);
    }
    c->eip = 0x5cee09u; recomp_jump(c, 0x5cee0eu); return;
}
__attribute__((noinline)) void fn_005cee0e(X86 *RECOMP_CTX c) {
    {   /* 005cee0e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cee10u; recomp_jump(c, 0x5cee2eu); return; }  /* 005cee10 JE 0x5cee2e */
    c->eip = 0x5cee10u; recomp_jump(c, 0x5cee12u); return;
}
__attribute__((noinline)) void fn_005cee12(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005cee12 MOV ECX,ESI */
    {   /* 005cee14 CALL 0x570fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cee19u);
        recomp_call(c, 0x570fa0u);
    }
    c->eip = 0x5cee14u; recomp_jump(c, 0x5cee19u); return;
}
__attribute__((noinline)) void fn_005cee19(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005cee19 MOV ECX,ESI */
    {   /* 005cee1b CALL 0x5752d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cee20u);
        recomp_call(c, 0x5752d0u);
    }
    c->eip = 0x5cee1bu; recomp_jump(c, 0x5cee20u); return;
}
__attribute__((noinline)) void fn_005cee20(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 005cee20 MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 005cee23 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cee24 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cee29 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cee2eu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cee29u; recomp_jump(c, 0x5cee2eu); return;
}
__attribute__((noinline)) void fn_005cee2e(X86 *RECOMP_CTX c) {
    {   /* 005cee2e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005cee2f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cee30 RET */
}
__attribute__((noinline)) void fn_005cee40(X86 *RECOMP_CTX c) {
    {   /* 005cee40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cee41 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 005cee42 MOV EDI,ECX */
    c->r[6] = (c->r[7] + 0x34u);  /* 005cee44 LEA ESI,dword ptr [EDI + 0x34] */
    c->r[1] = c->r[6];  /* 005cee47 MOV ECX,ESI */
    {   /* 005cee49 CALL 0x570f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cee4eu);
        recomp_call(c, 0x570f90u);
    }
    c->eip = 0x5cee49u; recomp_jump(c, 0x5cee4eu); return;
}
__attribute__((noinline)) void fn_005cee4e(X86 *RECOMP_CTX c) {
    {   /* 005cee4e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cee50u; recomp_jump(c, 0x5cee7au); return; }  /* 005cee50 JE 0x5cee7a */
    c->eip = 0x5cee50u; recomp_jump(c, 0x5cee52u); return;
}
__attribute__((noinline)) void fn_005cee52(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005cee52 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 005cee56 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cee57 MOV ECX,ESI */
    {   /* 005cee59 CALL 0x5750e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cee5eu);
        recomp_call(c, 0x5750e0u);
    }
    c->eip = 0x5cee59u; recomp_jump(c, 0x5cee5eu); return;
}
__attribute__((noinline)) void fn_005cee5e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005cee5e MOV ECX,ESI */
    {   /* 005cee60 CALL 0x5752d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cee65u);
        recomp_call(c, 0x5752d0u);
    }
    c->eip = 0x5cee60u; recomp_jump(c, 0x5cee65u); return;
}
__attribute__((noinline)) void fn_005cee65(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 005cee65 MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 005cee68 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cee69 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cee6e CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cee73u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cee6eu; recomp_jump(c, 0x5cee73u); return;
}
__attribute__((noinline)) void fn_005cee73(X86 *RECOMP_CTX c) {
    {   /* 005cee73 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005cee74 MOV AL,0x1 */
    {   /* 005cee76 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005cee77 RET 0x4 */
}
__attribute__((noinline)) void fn_005cee7a(X86 *RECOMP_CTX c) {
    {   /* 005cee7a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005cee7b XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005cee7d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005cee7e RET 0x4 */
}
__attribute__((noinline)) void fn_005cee90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005cee90 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005cee94 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5cee96u; recomp_jump(c, 0x5ceea0u); return; }  /* 005cee96 JLE 0x5ceea0 */
    c->eip = 0x5cee96u; recomp_jump(c, 0x5cee98u); return;
}
__attribute__((noinline)) void fn_005cee98(X86 *RECOMP_CTX c) {
    {   /* 005cee98 CMP EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5cee9bu; recomp_jump(c, 0x5ceea0u); return; }  /* 005cee9b JG 0x5ceea0 */
    c->eip = 0x5cee9bu; recomp_jump(c, 0x5cee9du); return;
}
__attribute__((noinline)) void fn_005cee9d(X86 *RECOMP_CTX c) {
    {   /* 005cee9d DEC EAX */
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
    c->eip = 0x5cee9eu; recomp_jump(c, 0x5ceea5u); return;  /* 005cee9e JMP 0x5ceea5 */
}
__attribute__((noinline)) void fn_005ceea0(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3u;  /* 005ceea0 MOV EAX,0x3 */
    c->eip = 0x5ceea0u; recomp_jump(c, 0x5ceea5u); return;
}
__attribute__((noinline)) void fn_005ceea5(X86 *RECOMP_CTX c) {
    {   /* 005ceea5 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x5ceea6u; recomp_jump(c, 0x5ceeb3u); return; }  /* 005ceea6 JE 0x5ceeb3 */
    c->eip = 0x5ceea6u; recomp_jump(c, 0x5ceea8u); return;
}
__attribute__((noinline)) void fn_005ceea8(X86 *RECOMP_CTX c) {
    {   /* 005ceea8 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x5ceea9u; recomp_jump(c, 0x5ceecdu); return; }  /* 005ceea9 JNE 0x5ceecd */
    c->eip = 0x5ceea9u; recomp_jump(c, 0x5ceeabu); return;
}
__attribute__((noinline)) void fn_005ceeab(X86 *RECOMP_CTX c) {
    {   /* 005ceeab CALL 0x5cedc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceeb0u);
        recomp_call(c, 0x5cedc0u);
    }
    c->eip = 0x5ceeabu; recomp_jump(c, 0x5ceeb0u); return;
}
__attribute__((noinline)) void fn_005ceeb0(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ceeb0 RET 0x8 */
}
__attribute__((noinline)) void fn_005ceeb3(X86 *RECOMP_CTX c) {
    {   /* 005ceeb3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005ceeb5 ADD ECX,0x34 */
        uint32_t a_ = c->r[1], b_ = 0x34u;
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
    {   /* 005ceeb8 CALL 0x61bb20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceebdu);
        recomp_call(c, 0x61bb20u);
    }
    c->eip = 0x5ceeb8u; recomp_jump(c, 0x5ceebdu); return;
}
__attribute__((noinline)) void fn_005ceebd(X86 *RECOMP_CTX c) {
    {   /* 005ceebd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae3afcu;  /* 005ceebe MOV ECX,0xae3afc */
    {   /* 005ceec3 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceec8u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x5ceec3u; recomp_jump(c, 0x5ceec8u); return;
}
__attribute__((noinline)) void fn_005ceec8(X86 *RECOMP_CTX c) {
    {   /* 005ceec8 CALL 0x5cedc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceecdu);
        recomp_call(c, 0x5cedc0u);
    }
    c->eip = 0x5ceec8u; recomp_jump(c, 0x5ceecdu); return;
}
__attribute__((noinline)) void fn_005ceecd(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ceecd RET 0x8 */
}
__attribute__((noinline)) void fn_005ceed0(X86 *RECOMP_CTX c) {
    {   /* 005ceed0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005ceed1 MOV ESI,ECX */
    {   /* 005ceed3 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5ceed8u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x5ceed3u; recomp_jump(c, 0x5ceed8u); return;
}
__attribute__((noinline)) void fn_005ceed8(X86 *RECOMP_CTX c) {
    {   /* 005ceed8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 005ceeda MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 005ceedd MOV dword ptr [ESI + 0x2c],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 005ceee0 MOV dword ptr [ESI + 0x30],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 005ceee3 MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 005ceee6 MOV dword ptr [ESI + 0x38],EAX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 005ceee9 MOV dword ptr [ESI + 0x3c],EAX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 005ceeec MOV dword ptr [ESI + 0x40],EAX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[0]));  /* 005ceeef MOV dword ptr [ESI + 0x44],EAX */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 005ceef2 MOV dword ptr [ESI + 0x48],EAX */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[0]));  /* 005ceef5 MOV dword ptr [ESI + 0x54],EAX */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[0]));  /* 005ceef8 MOV dword ptr [ESI + 0x58],EAX */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[0]));  /* 005ceefb MOV dword ptr [ESI + 0x4c],EAX */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[0]));  /* 005ceefe MOV dword ptr [ESI + 0x50],EAX */
    wr32(c->r[6], (uint32_t)(0xa2a44cu));  /* 005cef01 MOV dword ptr [ESI],0xa2a44c */
    c->r[0] = c->r[6];  /* 005cef07 MOV EAX,ESI */
    {   /* 005cef09 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cef0a RET */
}
__attribute__((noinline)) void fn_005cef10(X86 *RECOMP_CTX c) {
    c->r[0] = 0x404u;  /* 005cef10 MOV EAX,0x404 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cef15 RET */
}
__attribute__((noinline)) void fn_005cef20(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa2a44cu));  /* 005cef20 MOV dword ptr [ECX],0xa2a44c */
    c->eip = 0x5cef26u; recomp_jump(c, 0x578930u); return;  /* 005cef26 JMP 0x578930 */
}
__attribute__((noinline)) void fn_005cef30(X86 *RECOMP_CTX c) {
    {   /* 005cef30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cef31 PUSH 0x404 */
        uint32_t v_ = 0x404u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cef36 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cef3bu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5cef36u; recomp_jump(c, 0x5cef3bu); return;
}
__attribute__((noinline)) void fn_005cef3b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005cef3b MOV ESI,EAX */
    {   /* 005cef3d ADD ESP,0x4 */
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
    {   /* 005cef40 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cef42u; recomp_jump(c, 0x5cefbeu); return; }  /* 005cef42 JE 0x5cefbe */
    c->eip = 0x5cef42u; recomp_jump(c, 0x5cef44u); return;
}
__attribute__((noinline)) void fn_005cef44(X86 *RECOMP_CTX c) {
    {   /* 005cef44 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cef45 MOV ECX,ESI */
    {   /* 005cef47 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cef4cu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5cef47u; recomp_jump(c, 0x5cef4cu); return;
}
__attribute__((noinline)) void fn_005cef4c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005cef4c MOV EDI,EAX */
    {   /* 005cef4e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cef50u; recomp_jump(c, 0x5cefbdu); return; }  /* 005cef50 JE 0x5cefbd */
    c->eip = 0x5cef50u; recomp_jump(c, 0x5cef52u); return;
}
__attribute__((noinline)) void fn_005cef52(X86 *RECOMP_CTX c) {
    {   /* 005cef52 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cef57 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cef5c MOV ECX,ESI */
    {   /* 005cef5e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cef63u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cef5eu; recomp_jump(c, 0x5cef63u); return;
}
__attribute__((noinline)) void fn_005cef63(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005cef63 MOV ECX,EDI */
    {   /* 005cef65 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cef6au);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5cef65u; recomp_jump(c, 0x5cef6au); return;
}
__attribute__((noinline)) void fn_005cef6a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 005cef6a MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 005cef6f MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 005cef72 CALL 0x6929d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cef77u);
        recomp_call(c, 0x6929d0u);
    }
    c->eip = 0x5cef72u; recomp_jump(c, 0x5cef77u); return;
}
__attribute__((noinline)) void fn_005cef77(X86 *RECOMP_CTX c) {
    {   /* 005cef77 PUSH 0x3f1 */
        uint32_t v_ = 0x3f1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cef7c CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cef81u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5cef7cu; recomp_jump(c, 0x5cef81u); return;
}
__attribute__((noinline)) void fn_005cef81(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005cef81 MOV ESI,EAX */
    {   /* 005cef83 ADD ESP,0x4 */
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
    {   /* 005cef86 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cef88u; recomp_jump(c, 0x5cefbdu); return; }  /* 005cef88 JE 0x5cefbd */
    c->eip = 0x5cef88u; recomp_jump(c, 0x5cef8au); return;
}
__attribute__((noinline)) void fn_005cef8a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005cef8a MOV ECX,ESI */
    {   /* 005cef8c CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cef91u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5cef8cu; recomp_jump(c, 0x5cef91u); return;
}
__attribute__((noinline)) void fn_005cef91(X86 *RECOMP_CTX c) {
    {   /* 005cef91 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cef93 MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 005cef95 MOV EDI,EAX */
    {   /* 005cef97 CALL 0x582d90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cef9cu);
        recomp_call(c, 0x582d90u);
    }
    c->eip = 0x5cef97u; recomp_jump(c, 0x5cef9cu); return;
}
__attribute__((noinline)) void fn_005cef9c(X86 *RECOMP_CTX c) {
    {   /* 005cef9c PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cefa1 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cefa6 MOV ECX,ESI */
    {   /* 005cefa8 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cefadu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cefa8u; recomp_jump(c, 0x5cefadu); return;
}
__attribute__((noinline)) void fn_005cefad(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x96u), (uint8_t)(0x1u));  /* 005cefad MOV byte ptr [EDI + 0x96],0x1 */
    c->r[1] = c->r[7];  /* 005cefb4 MOV ECX,EDI */
    {   /* 005cefb6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005cefb7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5cefb8u; recomp_jump(c, 0x590e30u); return;  /* 005cefb8 JMP 0x590e30 */
}
__attribute__((noinline)) void fn_005cefbd(X86 *RECOMP_CTX c) {
    {   /* 005cefbd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5cefbdu; recomp_jump(c, 0x5cefbeu); return;
}
__attribute__((noinline)) void fn_005cefbe(X86 *RECOMP_CTX c) {
    {   /* 005cefbe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cefbf RET */
}
__attribute__((noinline)) void fn_005cefc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005cefc0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005cefc4 DEC EAX */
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
    {   /* 005cefc5 CMP EAX,0xb */
        uint32_t a_ = c->r[0], b_ = 0xbu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5cefc8u; recomp_jump(c, 0x5cf03cu); return; }  /* 005cefc8 JA 0x5cf03c */
    c->eip = 0x5cefc8u; recomp_jump(c, 0x5cefcau); return;
}
__attribute__((noinline)) void fn_005cefca(X86 *RECOMP_CTX c) {
    {   /* 005cefca JMP dword ptr [EAX*0x4 + 0x5cf040] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x5cf040u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005cefd1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005cefd1 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 005cefd5 MOV dword ptr [ECX + 0x28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cefd8 RET 0x8 */
}
__attribute__((noinline)) void fn_005cefdb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005cefdb MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[2]));  /* 005cefdf MOV dword ptr [ECX + 0x2c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cefe2 RET 0x8 */
}
__attribute__((noinline)) void fn_005cefe5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005cefe5 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[0]));  /* 005cefe9 MOV dword ptr [ECX + 0x30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cefec RET 0x8 */
}
__attribute__((noinline)) void fn_005cefef(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005cefef MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[2]));  /* 005ceff3 MOV dword ptr [ECX + 0x34],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005ceff6 RET 0x8 */
}
__attribute__((noinline)) void fn_005ceff9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005ceff9 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x44u), (uint32_t)(c->r[0]));  /* 005ceffd MOV dword ptr [ECX + 0x44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf000 RET 0x8 */
}
__attribute__((noinline)) void fn_005cf003(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005cf003 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x38u), (uint32_t)(c->r[2]));  /* 005cf007 MOV dword ptr [ECX + 0x38],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf00a RET 0x8 */
}
__attribute__((noinline)) void fn_005cf00d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005cf00d MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x3cu), (uint32_t)(c->r[0]));  /* 005cf011 MOV dword ptr [ECX + 0x3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf014 RET 0x8 */
}
__attribute__((noinline)) void fn_005cf017(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005cf017 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x40u), (uint32_t)(c->r[2]));  /* 005cf01b MOV dword ptr [ECX + 0x40],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf01e RET 0x8 */
}
__attribute__((noinline)) void fn_005cf021(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005cf021 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x48u), (uint32_t)(c->r[0]));  /* 005cf025 MOV dword ptr [ECX + 0x48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf028 RET 0x8 */
}
__attribute__((noinline)) void fn_005cf02b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005cf02b MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x4cu), (uint32_t)(c->r[2]));  /* 005cf02f MOV dword ptr [ECX + 0x4c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf032 RET 0x8 */
}
__attribute__((noinline)) void fn_005cf035(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005cf035 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x50u), (uint32_t)(c->r[0]));  /* 005cf039 MOV dword ptr [ECX + 0x50],EAX */
    c->eip = 0x5cf039u; recomp_jump(c, 0x5cf03cu); return;
}
__attribute__((noinline)) void fn_005cf03c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf03c RET 0x8 */
}
__attribute__((noinline)) void fn_005cf070(X86 *RECOMP_CTX c) {
    {   /* 005cf070 PUSH 0x404 */
        uint32_t v_ = 0x404u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf075 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf07au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5cf075u; recomp_jump(c, 0x5cf07au); return;
}
__attribute__((noinline)) void fn_005cf07a(X86 *RECOMP_CTX c) {
    {   /* 005cf07a ADD ESP,0x4 */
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
    {   /* 005cf07d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf07fu; recomp_jump(c, 0x5cf13du); return; }  /* 005cf07f JE 0x5cf13d */
    c->eip = 0x5cf07fu; recomp_jump(c, 0x5cf085u); return;
}
__attribute__((noinline)) void fn_005cf085(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005cf085 MOV ECX,EAX */
    {   /* 005cf087 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf08cu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5cf087u; recomp_jump(c, 0x5cf08cu); return;
}
__attribute__((noinline)) void fn_005cf08c(X86 *RECOMP_CTX c) {
    {   /* 005cf08c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf08eu; recomp_jump(c, 0x5cf13du); return; }  /* 005cf08e JE 0x5cf13d */
    c->eip = 0x5cf08eu; recomp_jump(c, 0x5cf094u); return;
}
__attribute__((noinline)) void fn_005cf094(X86 *RECOMP_CTX c) {
    {   /* 005cf094 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf095 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf097 PUSH 0xabfbdc */
        uint32_t v_ = 0xabfbdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf09c PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf0a1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf0a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf0a4 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf0a9u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5cf0a4u; recomp_jump(c, 0x5cf0a9u); return;
}
__attribute__((noinline)) void fn_005cf0a9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005cf0a9 MOV ESI,EAX */
    {   /* 005cf0ab ADD ESP,0x14 */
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
    {   /* 005cf0ae TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf0b0u; recomp_jump(c, 0x5cf13cu); return; }  /* 005cf0b0 JE 0x5cf13c */
    c->eip = 0x5cf0b0u; recomp_jump(c, 0x5cf0b6u); return;
}
__attribute__((noinline)) void fn_005cf0b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005cf0b6 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 005cf0ba CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x5cf0bdu; recomp_jump(c, 0x5cf128u); return; }  /* 005cf0bd JNE 0x5cf128 */
    c->eip = 0x5cf0bdu; recomp_jump(c, 0x5cf0bfu); return;
}
__attribute__((noinline)) void fn_005cf0bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005cf0bf MOV ECX,dword ptr [0xad51d4] */
    {   /* 005cf0c5 CALL 0x5d3470 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf0cau);
        recomp_call(c, 0x5d3470u);
    }
    c->eip = 0x5cf0c5u; recomp_jump(c, 0x5cf0cau); return;
}
__attribute__((noinline)) void fn_005cf0ca(X86 *RECOMP_CTX c) {
    {   /* 005cf0ca CMP dword ptr [ESI + 0x5c],EAX */
        uint32_t ad_ = (c->r[6] + 0x5cu);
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5cf0cdu; recomp_jump(c, 0x5cf109u); return; }  /* 005cf0cd JG 0x5cf109 */
    c->eip = 0x5cf0cdu; recomp_jump(c, 0x5cf0cfu); return;
}
__attribute__((noinline)) void fn_005cf0cf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005cf0cf MOV EAX,dword ptr [ESI + 0x58] */
    c->r[1] = rd32(0xad51d4u);  /* 005cf0d2 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005cf0d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf0d9 CALL 0x653790 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf0deu);
        recomp_call(c, 0x653790u);
    }
    c->eip = 0x5cf0d9u; recomp_jump(c, 0x5cf0deu); return;
}
__attribute__((noinline)) void fn_005cf0de(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005cf0de MOV ECX,dword ptr [0xad51d4] */
    {   /* 005cf0e4 ADD ECX,0x44 */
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
    {   /* 005cf0e7 CALL 0x41d1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf0ecu);
        recomp_call(c, 0x41d1f0u);
    }
    c->eip = 0x5cf0e7u; recomp_jump(c, 0x5cf0ecu); return;
}
__attribute__((noinline)) void fn_005cf0ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 005cf0ec MOV ECX,dword ptr [ESI + 0x5c] */
    c->r[2] = rd32(0xad51d4u);  /* 005cf0ef MOV EDX,dword ptr [0xad51d4] */
    {   /* 005cf0f5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf0f7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf0f8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005cf0f9 MOV ECX,EAX */
    {   /* 005cf0fb CALL 0x489db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf100u);
        recomp_call(c, 0x489db0u);
    }
    c->eip = 0x5cf0fbu; recomp_jump(c, 0x5cf100u); return;
}
__attribute__((noinline)) void fn_005cf100(X86 *RECOMP_CTX c) {
    {   /* 005cf100 CALL 0x5cef30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf105u);
        recomp_call(c, 0x5cef30u);
    }
    c->eip = 0x5cf100u; recomp_jump(c, 0x5cf105u); return;
}
__attribute__((noinline)) void fn_005cf105(X86 *RECOMP_CTX c) {
    {   /* 005cf105 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf106 RET 0x8 */
}
__attribute__((noinline)) void fn_005cf109(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade800u);  /* 005cf109 MOV EAX,dword ptr [0xade800] */
    c->r[1] = rd32(0xadeed8u);  /* 005cf10e MOV ECX,dword ptr [0xadeed8] */
    {   /* 005cf114 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf116 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf117 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf119 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf11b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf11c CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf121u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5cf11cu; recomp_jump(c, 0x5cf121u); return;
}
__attribute__((noinline)) void fn_005cf121(X86 *RECOMP_CTX c) {
    {   /* 005cf121 ADD ESP,0x14 */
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
    {   /* 005cf124 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf125 RET 0x8 */
}
__attribute__((noinline)) void fn_005cf128(X86 *RECOMP_CTX c) {
    {   /* 005cf128 CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cf12bu; recomp_jump(c, 0x5cf13cu); return; }  /* 005cf12b JNE 0x5cf13c */
    c->eip = 0x5cf12bu; recomp_jump(c, 0x5cf12du); return;
}
__attribute__((noinline)) void fn_005cf12d(X86 *RECOMP_CTX c) {
    {   /* 005cf12d PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf12f CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf134u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x5cf12fu; recomp_jump(c, 0x5cf134u); return;
}
__attribute__((noinline)) void fn_005cf134(X86 *RECOMP_CTX c) {
    {   /* 005cf134 ADD ESP,0x4 */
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
    {   /* 005cf137 CALL 0x5cef30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf13cu);
        recomp_call(c, 0x5cef30u);
    }
    c->eip = 0x5cf137u; recomp_jump(c, 0x5cf13cu); return;
}
__attribute__((noinline)) void fn_005cf13c(X86 *RECOMP_CTX c) {
    {   /* 005cf13c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5cf13cu; recomp_jump(c, 0x5cf13du); return;
}
__attribute__((noinline)) void fn_005cf13d(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf13d RET 0x8 */
}
__attribute__((noinline)) void fn_005cf140(X86 *RECOMP_CTX c) {
    {   /* 005cf140 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005cf141 MOV ESI,ECX */
    {   /* 005cf143 CALL 0x5cef20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf148u);
        recomp_call(c, 0x5cef20u);
    }
    c->eip = 0x5cf143u; recomp_jump(c, 0x5cf148u); return;
}
__attribute__((noinline)) void fn_005cf148(X86 *RECOMP_CTX c) {
    {   /* 005cf148 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf14du; recomp_jump(c, 0x5cf158u); return; }  /* 005cf14d JE 0x5cf158 */
    c->eip = 0x5cf14du; recomp_jump(c, 0x5cf14fu); return;
}
__attribute__((noinline)) void fn_005cf14f(X86 *RECOMP_CTX c) {
    {   /* 005cf14f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf150 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf155u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5cf150u; recomp_jump(c, 0x5cf155u); return;
}
__attribute__((noinline)) void fn_005cf155(X86 *RECOMP_CTX c) {
    {   /* 005cf155 ADD ESP,0x4 */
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
    c->eip = 0x5cf155u; recomp_jump(c, 0x5cf158u); return;
}
__attribute__((noinline)) void fn_005cf158(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005cf158 MOV EAX,ESI */
    {   /* 005cf15a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005cf15b RET 0x4 */
}
__attribute__((noinline)) void fn_005cf160(X86 *RECOMP_CTX c) {
    {   /* 005cf160 SUB ESP,0x138 */
        uint32_t a_ = c->r[4], b_ = 0x138u;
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
    c->r[0] = rd32(0xad3404u);  /* 005cf166 MOV EAX,dword ptr [0xad3404] */
    {   /* 005cf16b PUSH 0x404 */
        uint32_t v_ = 0x404u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x138u), (uint32_t)(c->r[0]));  /* 005cf170 MOV dword ptr [ESP + 0x138],EAX */
    {   /* 005cf177 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf17cu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5cf177u; recomp_jump(c, 0x5cf17cu); return;
}
__attribute__((noinline)) void fn_005cf17c(X86 *RECOMP_CTX c) {
    {   /* 005cf17c ADD ESP,0x4 */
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
    {   /* 005cf17f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf181u; recomp_jump(c, 0x5cf18bu); return; }  /* 005cf181 JE 0x5cf18b */
    c->eip = 0x5cf181u; recomp_jump(c, 0x5cf183u); return;
}
__attribute__((noinline)) void fn_005cf183(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005cf183 MOV EDX,dword ptr [EAX] */
    {   /* 005cf185 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005cf187 MOV ECX,EAX */
    {   /* 005cf189 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5cf18bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5cf189u; recomp_jump(c, 0x5cf18bu); return;
}
__attribute__((noinline)) void fn_005cf18b(X86 *RECOMP_CTX c) {
    {   /* 005cf18b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf18c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf18d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf18f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf191 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf196u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5cf191u; recomp_jump(c, 0x5cf196u); return;
}
__attribute__((noinline)) void fn_005cf196(X86 *RECOMP_CTX c) {
    {   /* 005cf196 ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 005cf199 MOV ESI,EAX */
    {   /* 005cf19b CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf1a0u);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x5cf19bu; recomp_jump(c, 0x5cf1a0u); return;
}
__attribute__((noinline)) void fn_005cf1a0(X86 *RECOMP_CTX c) {
    {   /* 005cf1a0 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 005cf1a4 MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 005cf1a7 PUSH 0xa25f68 */
        uint32_t v_ = 0xa25f68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf1ac CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf1b1u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x5cf1acu; recomp_jump(c, 0x5cf1b1u); return;
}
__attribute__((noinline)) void fn_005cf1b1(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 005cf1b1 MOV EBX,EAX */
    c->r[1] = c->r[3];  /* 005cf1b3 MOV ECX,EBX */
    {   /* 005cf1b5 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf1bau);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5cf1b5u; recomp_jump(c, 0x5cf1bau); return;
}
__attribute__((noinline)) void fn_005cf1ba(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005cf1ba MOV ESI,EAX */
    {   /* 005cf1bc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 005cf1be MOV dword ptr [ESP + 0xc],ESI */
    if (c->eflags_zf) { c->eip = 0x5cf1c2u; recomp_jump(c, 0x5cf5dau); return; }  /* 005cf1c2 JE 0x5cf5da */
    c->eip = 0x5cf1c2u; recomp_jump(c, 0x5cf1c8u); return;
}
__attribute__((noinline)) void fn_005cf1c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005cf1c8 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 005cf1ca MOV ECX,ESI */
    {   /* 005cf1cc CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x5cf1cfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5cf1ccu; recomp_jump(c, 0x5cf1cfu); return;
}
__attribute__((noinline)) void fn_005cf1cf(X86 *RECOMP_CTX c) {
    {   /* 005cf1cf CMP EAX,0x404 */
        uint32_t a_ = c->r[0], b_ = 0x404u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cf1d4u; recomp_jump(c, 0x5cf5cbu); return; }  /* 005cf1d4 JNE 0x5cf5cb */
    c->eip = 0x5cf1d4u; recomp_jump(c, 0x5cf1dau); return;
}
__attribute__((noinline)) void fn_005cf1da(X86 *RECOMP_CTX c) {
    {   /* 005cf1da PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf1dc PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf1e1 PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf1e6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf1e8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf1e9 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf1eeu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5cf1e9u; recomp_jump(c, 0x5cf1eeu); return;
}
__attribute__((noinline)) void fn_005cf1ee(X86 *RECOMP_CTX c) {
    {   /* 005cf1ee ADD ESP,0x14 */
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
    {   /* 005cf1f1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cf1f2 MOV ECX,ESI */
    {   /* 005cf1f4 CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf1f9u);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x5cf1f4u; recomp_jump(c, 0x5cf1f9u); return;
}
__attribute__((noinline)) void fn_005cf1f9(X86 *RECOMP_CTX c) {
    {   /* 005cf1f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf1fb PUSH 0xabfbdc */
        uint32_t v_ = 0xabfbdcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf200 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf205 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf207 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf208 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf20du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5cf208u; recomp_jump(c, 0x5cf20du); return;
}
__attribute__((noinline)) void fn_005cf20d(X86 *RECOMP_CTX c) {
    {   /* 005cf20d ADD ESP,0x14 */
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
    {   /* 005cf210 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005cf215 MOV ECX,EBX */
    c->r[6] = c->r[0];  /* 005cf217 MOV ESI,EAX */
    {   /* 005cf219 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf21eu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5cf219u; recomp_jump(c, 0x5cf21eu); return;
}
__attribute__((noinline)) void fn_005cf21e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 005cf21e FLD float ptr [0xa25b74] */
    {   /* 005cf224 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cf226 FNSTSW AX */
    {   /* 005cf228 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5cf22bu; recomp_jump(c, 0x5cf248u); return; }  /* 005cf22b JNP 0x5cf248 */
    c->eip = 0x5cf22bu; recomp_jump(c, 0x5cf22du); return;
}
__attribute__((noinline)) void fn_005cf22d(X86 *RECOMP_CTX c) {
    {   /* 005cf22d PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005cf232 MOV ECX,EBX */
    {   /* 005cf234 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf239u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5cf234u; recomp_jump(c, 0x5cf239u); return;
}
__attribute__((noinline)) void fn_005cf239(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 005cf239 FLD float ptr [0xa25b78] */
    {   /* 005cf23f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cf241 FNSTSW AX */
    {   /* 005cf243 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5cf246u; recomp_jump(c, 0x5cf259u); return; }  /* 005cf246 JP 0x5cf259 */
    c->eip = 0x5cf246u; recomp_jump(c, 0x5cf248u); return;
}
__attribute__((noinline)) void fn_005cf248(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005cf248 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 005cf24c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf24d PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005cf252 MOV ECX,EBX */
    {   /* 005cf254 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf259u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cf254u; recomp_jump(c, 0x5cf259u); return;
}
__attribute__((noinline)) void fn_005cf259(X86 *RECOMP_CTX c) {
    {   /* 005cf259 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf25a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14cu));  /* 005cf25b MOV EDI,dword ptr [ESP + 0x14c] */
    {   /* 005cf262 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005cf264 MOV ECX,EDI */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[7]));  /* 005cf266 MOV dword ptr [ESI + 0x54],EDI */
    {   /* 005cf269 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf26eu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5cf269u; recomp_jump(c, 0x5cf26eu); return;
}
__attribute__((noinline)) void fn_005cf26e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005cf26e MOV ECX,EAX */
    {   /* 005cf270 ADD ECX,0x68 */
        uint32_t a_ = c->r[1], b_ = 0x68u;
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
    {   /* 005cf273 CALL 0x461e00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf278u);
        recomp_call(c, 0x461e00u);
    }
    c->eip = 0x5cf273u; recomp_jump(c, 0x5cf278u); return;
}
__attribute__((noinline)) void fn_005cf278(X86 *RECOMP_CTX c) {
    {   /* 005cf278 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf279 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf27b CALL 0x559d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf280u);
        recomp_call(c, 0x559d00u);
    }
    c->eip = 0x5cf27bu; recomp_jump(c, 0x5cf280u); return;
}
__attribute__((noinline)) void fn_005cf280(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 005cf280 MOV ECX,dword ptr [0xad76b4] */
    {   /* 005cf286 ADD ESP,0x8 */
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
    {   /* 005cf289 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf28a CALL 0x441ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf28fu);
        recomp_call(c, 0x441ca0u);
    }
    c->eip = 0x5cf28au; recomp_jump(c, 0x5cf28fu); return;
}
__attribute__((noinline)) void fn_005cf28f(X86 *RECOMP_CTX c) {
    {   /* 005cf28f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005cf291 MOV ECX,EDI */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[0]));  /* 005cf293 MOV dword ptr [ESI + 0x58],EAX */
    {   /* 005cf296 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf29bu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5cf296u; recomp_jump(c, 0x5cf29bu); return;
}
__attribute__((noinline)) void fn_005cf29b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005cf29b MOV ECX,EAX */
    {   /* 005cf29d ADD ECX,0x68 */
        uint32_t a_ = c->r[1], b_ = 0x68u;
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
    {   /* 005cf2a0 CALL 0x461e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf2a5u);
        recomp_call(c, 0x461e70u);
    }
    c->eip = 0x5cf2a0u; recomp_jump(c, 0x5cf2a5u); return;
}
__attribute__((noinline)) void fn_005cf2a5(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 005cf2a5 MOVZX EDX,AL */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[2]));  /* 005cf2a8 MOV dword ptr [ESI + 0x60],EDX */
    c->r[0] = rd32(0xad51d4u);  /* 005cf2ab MOV EAX,dword ptr [0xad51d4] */
    c->r[5] = rd32(c->r[0]);  /* 005cf2b0 MOV EBP,dword ptr [EAX] */
    {   /* 005cf2b2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005cf2b4 MOV ECX,EDI */
    {   /* 005cf2b6 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf2bbu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x5cf2b6u; recomp_jump(c, 0x5cf2bbu); return;
}
__attribute__((noinline)) void fn_005cf2bb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005cf2bb MOV ECX,EAX */
    {   /* 005cf2bd ADD ECX,0x68 */
        uint32_t a_ = c->r[1], b_ = 0x68u;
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
    {   /* 005cf2c0 CALL 0x461e00 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf2c5u);
        recomp_call(c, 0x461e00u);
    }
    c->eip = 0x5cf2c0u; recomp_jump(c, 0x5cf2c5u); return;
}
__attribute__((noinline)) void fn_005cf2c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005cf2c5 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005cf2cb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf2cc CALL dword ptr [EBP + 0x288] */
        uint32_t t_ = rd32((c->r[5] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x5cf2d2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5cf2ccu; recomp_jump(c, 0x5cf2d2u); return;
}
__attribute__((noinline)) void fn_005cf2d2(X86 *RECOMP_CTX c) {
    {   /* 005cf2d2 FMUL float ptr [0xade118] */
        double v_ = (double)rdf32(0xade118u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005cf2d8 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf2ddu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5cf2d8u; recomp_jump(c, 0x5cf2ddu); return;
}
__attribute__((noinline)) void fn_005cf2dd(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 005cf2dd MOV dword ptr [ESI + 0x5c],EAX */
    c->r[1] = rd32(0xad51d4u);  /* 005cf2e0 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005cf2e6 CALL 0x5d3470 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf2ebu);
        recomp_call(c, 0x5d3470u);
    }
    c->eip = 0x5cf2e6u; recomp_jump(c, 0x5cf2ebu); return;
}
__attribute__((noinline)) void fn_005cf2eb(X86 *RECOMP_CTX c) {
    {   /* 005cf2eb CMP dword ptr [ESI + 0x5c],EAX */
        uint32_t ad_ = (c->r[6] + 0x5cu);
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5cf2eeu; recomp_jump(c, 0x5cf302u); return; }  /* 005cf2ee JLE 0x5cf302 */
    c->eip = 0x5cf2eeu; recomp_jump(c, 0x5cf2f0u); return;
}
__attribute__((noinline)) void fn_005cf2f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005cf2f0 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005cf2f3 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf2f8 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf2fd CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf302u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cf2fdu; recomp_jump(c, 0x5cf302u); return;
}
__attribute__((noinline)) void fn_005cf302(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 005cf302 MOV ECX,dword ptr [ESI + 0x60] */
    {   /* 005cf305 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf306 CALL 0x55e0c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf30bu);
        recomp_call(c, 0x55e0c0u);
    }
    c->eip = 0x5cf306u; recomp_jump(c, 0x5cf30bu); return;
}
__attribute__((noinline)) void fn_005cf30b(X86 *RECOMP_CTX c) {
    {   /* 005cf30b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf30c CALL 0x55e100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf311u);
        recomp_call(c, 0x55e100u);
    }
    c->eip = 0x5cf30cu; recomp_jump(c, 0x5cf311u); return;
}
__attribute__((noinline)) void fn_005cf311(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadebc0u);  /* 005cf311 MOV EDX,dword ptr [0xadebc0] */
    c->r[1] = rd32(0xad51d4u);  /* 005cf317 MOV ECX,dword ptr [0xad51d4] */
    c->r[7] = rd32(0xadf0e8u);  /* 005cf31d MOV EDI,dword ptr [0xadf0e8] */
    {   /* 005cf323 ADD ESP,0x8 */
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
    c->r[5] = c->r[0];  /* 005cf326 MOV EBP,EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 005cf328 MOV dword ptr [ESP + 0x10],EDX */
    {   /* 005cf32c CALL 0x5d3470 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf331u);
        recomp_call(c, 0x5d3470u);
    }
    c->eip = 0x5cf32cu; recomp_jump(c, 0x5cf331u); return;
}
__attribute__((noinline)) void fn_005cf331(X86 *RECOMP_CTX c) {
    {   /* 005cf331 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 005cf332 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 005cf336 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf337 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 005cf338 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 005cf33c PUSH 0xa2a494 */
        uint32_t v_ = 0xa2a494u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf341 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf342 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf347u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5cf342u; recomp_jump(c, 0x5cf347u); return;
}
__attribute__((noinline)) void fn_005cf347(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf0e8u);  /* 005cf347 MOV EDX,dword ptr [0xadf0e8] */
    {   /* 005cf34d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x30u);  /* 005cf34e LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 005cf352 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf353 CALL 0x963c74 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf358u);
        recomp_call(c, 0x963c74u);
    }
    c->eip = 0x5cf353u; recomp_jump(c, 0x5cf358u); return;
}
__attribute__((noinline)) void fn_005cf358(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005cf358 MOV EDI,EAX */
    c->r[1] = (uint32_t)(int32_t)(int8_t)(rd8(c->r[7]));  /* 005cf35a MOVSX ECX,byte ptr [EDI] */
    {   /* 005cf35d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf35e CALL 0x9639a8 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf363u);
        recomp_call(c, 0x9639a8u);
    }
    c->eip = 0x5cf35eu; recomp_jump(c, 0x5cf363u); return;
}
__attribute__((noinline)) void fn_005cf363(X86 *RECOMP_CTX c) {
    {   /* 005cf363 ADD ESP,0x20 */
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
    c->r[2] = (c->r[4] + 0x18u);  /* 005cf366 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 005cf36a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf36b PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 005cf370 MOV ECX,EBX */
    wr8(c->r[7], (uint8_t)((uint8_t)c->r[0]));  /* 005cf372 MOV byte ptr [EDI],AL */
    {   /* 005cf374 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf379u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf374u; recomp_jump(c, 0x5cf379u); return;
}
__attribute__((noinline)) void fn_005cf379(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005cf379 MOV EAX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32((c->r[0] + 0x2cu));  /* 005cf37c MOV EAX,dword ptr [EAX + 0x2c] */
    {   /* 005cf37f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf380 CALL 0x559bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf385u);
        recomp_call(c, 0x559bb0u);
    }
    c->eip = 0x5cf380u; recomp_jump(c, 0x5cf385u); return;
}
__attribute__((noinline)) void fn_005cf385(X86 *RECOMP_CTX c) {
    {   /* 005cf385 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 005cf386 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 005cf38a PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf38f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf390 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf395u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5cf390u; recomp_jump(c, 0x5cf395u); return;
}
__attribute__((noinline)) void fn_005cf395(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005cf395 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 005cf398 ADD ESP,0x10 */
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
    c->r[2] = (c->r[4] + 0x18u);  /* 005cf39b LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 005cf39f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf3a0 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf3a5 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf3aau);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf3a5u; recomp_jump(c, 0x5cf3aau); return;
}
__attribute__((noinline)) void fn_005cf3aa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 005cf3aa MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 005cf3ad PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf3ae PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf3b3 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf3b8u);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5cf3b3u; recomp_jump(c, 0x5cf3b8u); return;
}
__attribute__((noinline)) void fn_005cf3b8(X86 *RECOMP_CTX c) {
    {   /* 005cf3b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 005cf3b9 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 005cf3bd PUSH 0x9ee53c */
        uint32_t v_ = 0x9ee53cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf3c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf3c3 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf3c8u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5cf3c3u; recomp_jump(c, 0x5cf3c8u); return;
}
__attribute__((noinline)) void fn_005cf3c8(X86 *RECOMP_CTX c) {
    {   /* 005cf3c8 ADD ESP,0x10 */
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
    c->r[1] = (c->r[4] + 0x18u);  /* 005cf3cb LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 005cf3cf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 005cf3d0 MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 005cf3d3 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf3d8 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf3ddu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf3d8u; recomp_jump(c, 0x5cf3ddu); return;
}
__attribute__((noinline)) void fn_005cf3dd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x5cu));  /* 005cf3dd MOV EDX,dword ptr [ESI + 0x5c] */
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005cf3e0 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005cf3e3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf3e4 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf3e9 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf3eeu);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5cf3e9u; recomp_jump(c, 0x5cf3eeu); return;
}
__attribute__((noinline)) void fn_005cf3ee(X86 *RECOMP_CTX c) {
    {   /* 005cf3ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 005cf3ef LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 005cf3f3 PUSH 0x9f6ce4 */
        uint32_t v_ = 0x9f6ce4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf3f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf3f9 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf3feu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5cf3f9u; recomp_jump(c, 0x5cf3feu); return;
}
__attribute__((noinline)) void fn_005cf3fe(X86 *RECOMP_CTX c) {
    {   /* 005cf3fe ADD ESP,0x10 */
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
    c->r[1] = (c->r[4] + 0x18u);  /* 005cf401 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 005cf405 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 005cf406 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 005cf409 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf40e CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf413u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf40eu; recomp_jump(c, 0x5cf413u); return;
}
__attribute__((noinline)) void fn_005cf413(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x58u));  /* 005cf413 MOV EDX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32((c->r[2] + 0x2cu));  /* 005cf416 MOV EAX,dword ptr [EDX + 0x2c] */
    c->r[1] = rd32(0xad51d4u);  /* 005cf419 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005cf41f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf420 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf425u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5cf420u; recomp_jump(c, 0x5cf425u); return;
}
__attribute__((noinline)) void fn_005cf425(X86 *RECOMP_CTX c) {
    {   /* 005cf425 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf426 CALL 0x55e100 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf42bu);
        recomp_call(c, 0x55e100u);
    }
    c->eip = 0x5cf426u; recomp_jump(c, 0x5cf42bu); return;
}
__attribute__((noinline)) void fn_005cf42b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4cu));  /* 005cf42b MOV ECX,dword ptr [ESI + 0x4c] */
    {   /* 005cf42e ADD ESP,0x4 */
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
    {   /* 005cf431 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf432 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf437 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf43cu);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5cf437u; recomp_jump(c, 0x5cf43cu); return;
}
__attribute__((noinline)) void fn_005cf43c(X86 *RECOMP_CTX c) {
    {   /* 005cf43c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 005cf43d LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 005cf441 PUSH 0x9ee53c */
        uint32_t v_ = 0x9ee53cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf446 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf447 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf44cu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5cf447u; recomp_jump(c, 0x5cf44cu); return;
}
__attribute__((noinline)) void fn_005cf44c(X86 *RECOMP_CTX c) {
    {   /* 005cf44c ADD ESP,0x10 */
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
    c->r[1] = (c->r[4] + 0x18u);  /* 005cf44f LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 005cf453 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x4cu));  /* 005cf454 MOV ECX,dword ptr [ESI + 0x4c] */
    {   /* 005cf457 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf45c CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf461u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf45cu; recomp_jump(c, 0x5cf461u); return;
}
__attribute__((noinline)) void fn_005cf461(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadd908u);  /* 005cf461 MOV ECX,dword ptr [0xadd908] */
    c->r[2] = rd32(0xad51d4u);  /* 005cf467 MOV EDX,dword ptr [0xad51d4] */
    c->r[0] = rd32((c->r[2] + 0x5bcu));  /* 005cf46d MOV EAX,dword ptr [EDX + 0x5bc] */
    {   /* 005cf473 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005cf474 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005cf477 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf478 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf47d CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf482u);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x5cf47du; recomp_jump(c, 0x5cf482u); return;
}
__attribute__((noinline)) void fn_005cf482(X86 *RECOMP_CTX c) {
    {   /* 005cf482 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 005cf483 LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 005cf487 PUSH 0xa2a488 */
        uint32_t v_ = 0xa2a488u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf48c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf48d CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf492u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5cf48du; recomp_jump(c, 0x5cf492u); return;
}
__attribute__((noinline)) void fn_005cf492(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x50u));  /* 005cf492 MOV ECX,dword ptr [ESI + 0x50] */
    {   /* 005cf495 ADD ESP,0x14 */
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
    c->r[0] = (c->r[4] + 0x18u);  /* 005cf498 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 005cf49c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf49d PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf4a2 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf4a7u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf4a2u; recomp_jump(c, 0x5cf4a7u); return;
}
__attribute__((noinline)) void fn_005cf4a7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005cf4a7 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32((c->r[1] + 0x18u));  /* 005cf4aa MOV EDX,dword ptr [ECX + 0x18] */
    {   /* 005cf4ad ADD ECX,0x18 */
        uint32_t a_ = c->r[1], b_ = 0x18u;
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
    {   /* 005cf4b0 PUSH 0x43534544 */
        uint32_t v_ = 0x43534544u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf4b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf4b7 CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x5cf4bau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5cf4b7u; recomp_jump(c, 0x5cf4bau); return;
}
__attribute__((noinline)) void fn_005cf4ba(X86 *RECOMP_CTX c) {
    {   /* 005cf4ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 005cf4bb LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 005cf4bf PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf4c4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf4c5 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf4cau);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5cf4c5u; recomp_jump(c, 0x5cf4cau); return;
}
__attribute__((noinline)) void fn_005cf4ca(X86 *RECOMP_CTX c) {
    {   /* 005cf4ca ADD ESP,0xc */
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
    c->r[1] = (c->r[4] + 0x18u);  /* 005cf4cd LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 005cf4d1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005cf4d2 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 005cf4d5 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf4da CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf4dfu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf4dau; recomp_jump(c, 0x5cf4dfu); return;
}
__attribute__((noinline)) void fn_005cf4df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005cf4df MOV EAX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32((c->r[0] + 0x24u));  /* 005cf4e2 MOV EDX,dword ptr [EAX + 0x24] */
    c->r[0] = c->r[2];  /* 005cf4e5 MOV EAX,EDX */
    {   /* 005cf4e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005cf4e9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 005cf4ea MOV dword ptr [ESP + 0xc],EDX */
    {   /* 005cf4ee POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x5cf4efu; recomp_jump(c, 0x5cf4f6u); return; }  /* 005cf4ef JNE 0x5cf4f6 */
    c->eip = 0x5cf4efu; recomp_jump(c, 0x5cf4f1u); return;
}
__attribute__((noinline)) void fn_005cf4f1(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 005cf4f1 MOV EAX,0x9eb416 */
    c->eip = 0x5cf4f1u; recomp_jump(c, 0x5cf4f6u); return;
}
__attribute__((noinline)) void fn_005cf4f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005cf4f6 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005cf4f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf4fa PUSH 0xfe6 */
        uint32_t v_ = 0xfe6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf4ff CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf504u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf4ffu; recomp_jump(c, 0x5cf504u); return;
}
__attribute__((noinline)) void fn_005cf504(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 005cf504 MOV EAX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32((c->r[0] + 0x2cu));  /* 005cf507 MOV EAX,dword ptr [EAX + 0x2c] */
    c->r[1] = rd32(0xad51d4u);  /* 005cf50a MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005cf510 MOV EDX,dword ptr [ECX] */
    {   /* 005cf512 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf513 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x5cf519u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5cf513u; recomp_jump(c, 0x5cf519u); return;
}
__attribute__((noinline)) void fn_005cf519(X86 *RECOMP_CTX c) {
    {   /* 005cf519 CMP EAX,dword ptr [ESI + 0x60] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0x60u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5cf51cu; recomp_jump(c, 0x5cf525u); return; }  /* 005cf51c JL 0x5cf525 */
    c->eip = 0x5cf51cu; recomp_jump(c, 0x5cf51eu); return;
}
__attribute__((noinline)) void fn_005cf51e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf958u);  /* 005cf51e MOV EAX,dword ptr [0xadf958] */
    c->eip = 0x5cf523u; recomp_jump(c, 0x5cf53eu); return;  /* 005cf523 JMP 0x5cf53e */
}
__attribute__((noinline)) void fn_005cf525(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005cf525 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32((c->r[1] + 0x5bcu));  /* 005cf52b MOV EDX,dword ptr [ECX + 0x5bc] */
    {   /* 005cf531 CMP EDX,dword ptr [0xadd908] */
        uint32_t a_ = c->r[2], b_ = rd32(0xadd908u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5cf537u; recomp_jump(c, 0x5cf570u); return; }  /* 005cf537 JL 0x5cf570 */
    c->eip = 0x5cf537u; recomp_jump(c, 0x5cf539u); return;
}
__attribute__((noinline)) void fn_005cf539(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf918u);  /* 005cf539 MOV EAX,dword ptr [0xadf918] */
    c->eip = 0x5cf539u; recomp_jump(c, 0x5cf53eu); return;
}
__attribute__((noinline)) void fn_005cf53e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 005cf53e MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 005cf541 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf542 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf547 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf54cu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cf547u; recomp_jump(c, 0x5cf54cu); return;
}
__attribute__((noinline)) void fn_005cf54c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005cf54c MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005cf54f PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf554 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf559 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf55eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cf559u; recomp_jump(c, 0x5cf55eu); return;
}
__attribute__((noinline)) void fn_005cf55e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x48u));  /* 005cf55e MOV ECX,dword ptr [ESI + 0x48] */
    {   /* 005cf561 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf566 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf56b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf570u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cf56bu; recomp_jump(c, 0x5cf570u); return;
}
__attribute__((noinline)) void fn_005cf570(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005cf570 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005cf574 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf576 CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf57bu);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x5cf576u; recomp_jump(c, 0x5cf57bu); return;
}
__attribute__((noinline)) void fn_005cf57b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 005cf57b MOV ECX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[1] + 0x20u));  /* 005cf581 MOV ECX,dword ptr [ECX + 0x20] */
    {   /* 005cf584 CALL 0x6929d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf589u);
        recomp_call(c, 0x6929d0u);
    }
    c->eip = 0x5cf584u; recomp_jump(c, 0x5cf589u); return;
}
__attribute__((noinline)) void fn_005cf589(X86 *RECOMP_CTX c) {
    {   /* 005cf589 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf58b PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf58d CALL 0x523c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf592u);
        recomp_call(c, 0x523c90u);
    }
    c->eip = 0x5cf58du; recomp_jump(c, 0x5cf592u); return;
}
__attribute__((noinline)) void fn_005cf592(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xad51d4u);  /* 005cf592 MOV ESI,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[4] + 0x14cu));  /* 005cf598 MOV ECX,dword ptr [ESP + 0x14c] */
    c->r[2] = rd32(c->r[1]);  /* 005cf59f MOV EDX,dword ptr [ECX] */
    {   /* 005cf5a1 ADD ESP,0x8 */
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
    {   /* 005cf5a4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf5a6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf5a8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf5aa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf5ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf5ac CALL dword ptr [EDX + 0xdc] */
        uint32_t t_ = rd32((c->r[2] + 0xdcu));
        c->r[4] -= 4; wr32(c->r[4], 0x5cf5b2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5cf5acu; recomp_jump(c, 0x5cf5b2u); return;
}
__attribute__((noinline)) void fn_005cf5b2(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 005cf5b2 FSTP ST0 */
    {   /* 005cf5b4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 005cf5b5 MOV EAX,EBX */
    {   /* 005cf5b7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x134u));  /* 005cf5b8 MOV ECX,dword ptr [ESP + 0x134] */
    {   /* 005cf5bf CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf5c4u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5cf5bfu; recomp_jump(c, 0x5cf5c4u); return;
}
__attribute__((noinline)) void fn_005cf5c4(X86 *RECOMP_CTX c) {
    {   /* 005cf5c4 ADD ESP,0x138 */
        uint32_t a_ = c->r[4], b_ = 0x138u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cf5ca RET */
}
__attribute__((noinline)) void fn_005cf5cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 005cf5cb MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 005cf5ce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf5d0u; recomp_jump(c, 0x5cf5dau); return; }  /* 005cf5d0 JE 0x5cf5da */
    c->eip = 0x5cf5d0u; recomp_jump(c, 0x5cf5d2u); return;
}
__attribute__((noinline)) void fn_005cf5d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005cf5d2 MOV EAX,dword ptr [ESI] */
    {   /* 005cf5d4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cf5d6 MOV ECX,ESI */
    {   /* 005cf5d8 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x5cf5dau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5cf5d8u; recomp_jump(c, 0x5cf5dau); return;
}
__attribute__((noinline)) void fn_005cf5da(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x13cu));  /* 005cf5da MOV ECX,dword ptr [ESP + 0x13c] */
    {   /* 005cf5e1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005cf5e2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005cf5e4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005cf5e5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf5eau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5cf5e5u; recomp_jump(c, 0x5cf5eau); return;
}
__attribute__((noinline)) void fn_005cf5ea(X86 *RECOMP_CTX c) {
    {   /* 005cf5ea ADD ESP,0x138 */
        uint32_t a_ = c->r[4], b_ = 0x138u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cf5f0 RET */
}
__attribute__((noinline)) void fn_005cf600(X86 *RECOMP_CTX c) {
    {   /* 005cf600 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005cf601 MOV ESI,ECX */
    {   /* 005cf603 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf608u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x5cf603u; recomp_jump(c, 0x5cf608u); return;
}
__attribute__((noinline)) void fn_005cf608(X86 *RECOMP_CTX c) {
    {   /* 005cf608 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[0]));  /* 005cf60a MOV dword ptr [ESI + 0x2c],EAX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 005cf60d MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 005cf610 MOV dword ptr [ESI + 0x34],EAX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 005cf613 MOV dword ptr [ESI + 0x38],EAX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 005cf616 MOV dword ptr [ESI + 0x3c],EAX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 005cf619 MOV dword ptr [ESI + 0x40],EAX */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[0]));  /* 005cf61c MOV dword ptr [ESI + 0x44],EAX */
    wr32(c->r[6], (uint32_t)(0xa2a4b4u));  /* 005cf61f MOV dword ptr [ESI],0xa2a4b4 */
    c->r[0] = c->r[6];  /* 005cf625 MOV EAX,ESI */
    {   /* 005cf627 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cf628 RET */
}
__attribute__((noinline)) void fn_005cf630(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3fbu;  /* 005cf630 MOV EAX,0x3fb */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cf635 RET */
}
__attribute__((noinline)) void fn_005cf640(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa2a4b4u));  /* 005cf640 MOV dword ptr [ECX],0xa2a4b4 */
    c->eip = 0x5cf646u; recomp_jump(c, 0x578930u); return;  /* 005cf646 JMP 0x578930 */
}
__attribute__((noinline)) void fn_005cf650(X86 *RECOMP_CTX c) {
    {   /* 005cf650 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf651 PUSH 0x3fb */
        uint32_t v_ = 0x3fbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf656 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf65bu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5cf656u; recomp_jump(c, 0x5cf65bu); return;
}
__attribute__((noinline)) void fn_005cf65b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005cf65b MOV ESI,EAX */
    {   /* 005cf65d ADD ESP,0x4 */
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
    {   /* 005cf660 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf662u; recomp_jump(c, 0x5cf68du); return; }  /* 005cf662 JE 0x5cf68d */
    c->eip = 0x5cf662u; recomp_jump(c, 0x5cf664u); return;
}
__attribute__((noinline)) void fn_005cf664(X86 *RECOMP_CTX c) {
    {   /* 005cf664 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cf665 MOV ECX,ESI */
    {   /* 005cf667 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf66cu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5cf667u; recomp_jump(c, 0x5cf66cu); return;
}
__attribute__((noinline)) void fn_005cf66c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005cf66c MOV EDI,EAX */
    {   /* 005cf66e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf670u; recomp_jump(c, 0x5cf68cu); return; }  /* 005cf670 JE 0x5cf68c */
    c->eip = 0x5cf670u; recomp_jump(c, 0x5cf672u); return;
}
__attribute__((noinline)) void fn_005cf672(X86 *RECOMP_CTX c) {
    {   /* 005cf672 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf677 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cf67c MOV ECX,ESI */
    {   /* 005cf67e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf683u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cf67eu; recomp_jump(c, 0x5cf683u); return;
}
__attribute__((noinline)) void fn_005cf683(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005cf683 MOV ECX,EDI */
    {   /* 005cf685 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005cf686 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5cf687u; recomp_jump(c, 0x5779c0u); return;  /* 005cf687 JMP 0x5779c0 */
}
__attribute__((noinline)) void fn_005cf68c(X86 *RECOMP_CTX c) {
    {   /* 005cf68c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5cf68cu; recomp_jump(c, 0x5cf68du); return;
}
__attribute__((noinline)) void fn_005cf68d(X86 *RECOMP_CTX c) {
    {   /* 005cf68d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cf68e RET */
}
__attribute__((noinline)) void fn_005cf690(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005cf690 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005cf694 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x5cf697u; recomp_jump(c, 0x5cf6a3u); return; }  /* 005cf697 JNE 0x5cf6a3 */
    c->eip = 0x5cf697u; recomp_jump(c, 0x5cf699u); return;
}
__attribute__((noinline)) void fn_005cf699(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005cf699 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 005cf69d MOV dword ptr [ECX + 0x28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf6a0 RET 0x8 */
}
__attribute__((noinline)) void fn_005cf6a3(X86 *RECOMP_CTX c) {
    {   /* 005cf6a3 CMP EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cf6a6u; recomp_jump(c, 0x5cf6b2u); return; }  /* 005cf6a6 JNE 0x5cf6b2 */
    c->eip = 0x5cf6a6u; recomp_jump(c, 0x5cf6a8u); return;
}
__attribute__((noinline)) void fn_005cf6a8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005cf6a8 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[2]));  /* 005cf6ac MOV dword ptr [ECX + 0x2c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf6af RET 0x8 */
}
__attribute__((noinline)) void fn_005cf6b2(X86 *RECOMP_CTX c) {
    {   /* 005cf6b2 CMP EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cf6b5u; recomp_jump(c, 0x5cf6c1u); return; }  /* 005cf6b5 JNE 0x5cf6c1 */
    c->eip = 0x5cf6b5u; recomp_jump(c, 0x5cf6b7u); return;
}
__attribute__((noinline)) void fn_005cf6b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005cf6b7 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[0]));  /* 005cf6bb MOV dword ptr [ECX + 0x30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf6be RET 0x8 */
}
__attribute__((noinline)) void fn_005cf6c1(X86 *RECOMP_CTX c) {
    {   /* 005cf6c1 CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x5cf6c4u; recomp_jump(c, 0x5cf6d0u); return; }  /* 005cf6c4 JNE 0x5cf6d0 */
    c->eip = 0x5cf6c4u; recomp_jump(c, 0x5cf6c6u); return;
}
__attribute__((noinline)) void fn_005cf6c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005cf6c6 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[2]));  /* 005cf6ca MOV dword ptr [ECX + 0x34],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf6cd RET 0x8 */
}
__attribute__((noinline)) void fn_005cf6d0(X86 *RECOMP_CTX c) {
    {   /* 005cf6d0 CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cf6d3u; recomp_jump(c, 0x5cf6dfu); return; }  /* 005cf6d3 JNE 0x5cf6df */
    c->eip = 0x5cf6d3u; recomp_jump(c, 0x5cf6d5u); return;
}
__attribute__((noinline)) void fn_005cf6d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005cf6d5 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x38u), (uint32_t)(c->r[0]));  /* 005cf6d9 MOV dword ptr [ECX + 0x38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf6dc RET 0x8 */
}
__attribute__((noinline)) void fn_005cf6df(X86 *RECOMP_CTX c) {
    {   /* 005cf6df CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x5cf6e2u; recomp_jump(c, 0x5cf6eeu); return; }  /* 005cf6e2 JNE 0x5cf6ee */
    c->eip = 0x5cf6e2u; recomp_jump(c, 0x5cf6e4u); return;
}
__attribute__((noinline)) void fn_005cf6e4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005cf6e4 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x3cu), (uint32_t)(c->r[2]));  /* 005cf6e8 MOV dword ptr [ECX + 0x3c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf6eb RET 0x8 */
}
__attribute__((noinline)) void fn_005cf6ee(X86 *RECOMP_CTX c) {
    {   /* 005cf6ee CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cf6f1u; recomp_jump(c, 0x5cf6fdu); return; }  /* 005cf6f1 JNE 0x5cf6fd */
    c->eip = 0x5cf6f1u; recomp_jump(c, 0x5cf6f3u); return;
}
__attribute__((noinline)) void fn_005cf6f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005cf6f3 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x40u), (uint32_t)(c->r[0]));  /* 005cf6f7 MOV dword ptr [ECX + 0x40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf6fa RET 0x8 */
}
__attribute__((noinline)) void fn_005cf6fd(X86 *RECOMP_CTX c) {
    {   /* 005cf6fd CMP EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cf700u; recomp_jump(c, 0x5cf709u); return; }  /* 005cf700 JNE 0x5cf709 */
    c->eip = 0x5cf700u; recomp_jump(c, 0x5cf702u); return;
}
__attribute__((noinline)) void fn_005cf702(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 005cf702 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x44u), (uint32_t)(c->r[2]));  /* 005cf706 MOV dword ptr [ECX + 0x44],EDX */
    c->eip = 0x5cf706u; recomp_jump(c, 0x5cf709u); return;
}
__attribute__((noinline)) void fn_005cf709(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf709 RET 0x8 */
}
__attribute__((noinline)) void fn_005cf710(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005cf710 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 005cf714 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 005cf718 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf719 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf71a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf71b CALL 0x490ab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf720u);
        recomp_call(c, 0x490ab0u);
    }
    c->eip = 0x5cf71bu; recomp_jump(c, 0x5cf720u); return;
}
__attribute__((noinline)) void fn_005cf720(X86 *RECOMP_CTX c) {
    {   /* 005cf720 PUSH 0x3fb */
        uint32_t v_ = 0x3fbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf725 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf72au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5cf725u; recomp_jump(c, 0x5cf72au); return;
}
__attribute__((noinline)) void fn_005cf72a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005cf72a MOV ESI,EAX */
    {   /* 005cf72c ADD ESP,0xc */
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
    {   /* 005cf72f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf731u; recomp_jump(c, 0x5cf75au); return; }  /* 005cf731 JE 0x5cf75a */
    c->eip = 0x5cf731u; recomp_jump(c, 0x5cf733u); return;
}
__attribute__((noinline)) void fn_005cf733(X86 *RECOMP_CTX c) {
    {   /* 005cf733 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cf734 MOV ECX,ESI */
    {   /* 005cf736 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf73bu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5cf736u; recomp_jump(c, 0x5cf73bu); return;
}
__attribute__((noinline)) void fn_005cf73b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005cf73b MOV EDI,EAX */
    {   /* 005cf73d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf73fu; recomp_jump(c, 0x5cf759u); return; }  /* 005cf73f JE 0x5cf759 */
    c->eip = 0x5cf73fu; recomp_jump(c, 0x5cf741u); return;
}
__attribute__((noinline)) void fn_005cf741(X86 *RECOMP_CTX c) {
    {   /* 005cf741 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf746 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cf74b MOV ECX,ESI */
    {   /* 005cf74d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf752u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cf74du; recomp_jump(c, 0x5cf752u); return;
}
__attribute__((noinline)) void fn_005cf752(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 005cf752 MOV ECX,EDI */
    {   /* 005cf754 CALL 0x5779c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf759u);
        recomp_call(c, 0x5779c0u);
    }
    c->eip = 0x5cf754u; recomp_jump(c, 0x5cf759u); return;
}
__attribute__((noinline)) void fn_005cf759(X86 *RECOMP_CTX c) {
    {   /* 005cf759 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5cf759u; recomp_jump(c, 0x5cf75au); return;
}
__attribute__((noinline)) void fn_005cf75a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade800u);  /* 005cf75a MOV EDX,dword ptr [0xade800] */
    c->r[0] = rd32(0xade900u);  /* 005cf760 MOV EAX,dword ptr [0xade900] */
    {   /* 005cf765 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf767 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf768 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf76a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf76c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf76d CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf772u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5cf76du; recomp_jump(c, 0x5cf772u); return;
}
__attribute__((noinline)) void fn_005cf772(X86 *RECOMP_CTX c) {
    {   /* 005cf772 ADD ESP,0x14 */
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
    {   /* 005cf775 CALL 0x5cfc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf77au);
        recomp_call(c, 0x5cfc30u);
    }
    c->eip = 0x5cf775u; recomp_jump(c, 0x5cf77au); return;
}
__attribute__((noinline)) void fn_005cf77a(X86 *RECOMP_CTX c) {
    {   /* 005cf77a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf77b RET 0x8 */
}
__attribute__((noinline)) void fn_005cf780(X86 *RECOMP_CTX c) {
    {   /* 005cf780 CMP dword ptr [ESP + 0x4],0x3 */
        uint32_t ad_ = (c->r[4] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cf785u; recomp_jump(c, 0x5cf79fu); return; }  /* 005cf785 JNE 0x5cf79f */
    c->eip = 0x5cf785u; recomp_jump(c, 0x5cf787u); return;
}
__attribute__((noinline)) void fn_005cf787(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x30u));  /* 005cf787 MOV ECX,dword ptr [ECX + 0x30] */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 005cf78a MOV dword ptr [ESP + 0x8],0x0 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0xfa7u));  /* 005cf792 MOV dword ptr [ESP + 0x4],0xfa7 */
    c->eip = 0x5cf79au; recomp_jump(c, 0x5800a0u); return;  /* 005cf79a JMP 0x5800a0 */
}
__attribute__((noinline)) void fn_005cf79f(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf79f RET 0x8 */
}
__attribute__((noinline)) void fn_005cf7b0(X86 *RECOMP_CTX c) {
    {   /* 005cf7b0 CMP dword ptr [ESP + 0x4],0x3 */
        uint32_t ad_ = (c->r[4] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cf7b5u; recomp_jump(c, 0x5cf7cfu); return; }  /* 005cf7b5 JNE 0x5cf7cf */
    c->eip = 0x5cf7b5u; recomp_jump(c, 0x5cf7b7u); return;
}
__attribute__((noinline)) void fn_005cf7b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x30u));  /* 005cf7b7 MOV ECX,dword ptr [ECX + 0x30] */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x437f0000u));  /* 005cf7ba MOV dword ptr [ESP + 0x8],0x437f0000 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0xfa7u));  /* 005cf7c2 MOV dword ptr [ESP + 0x4],0xfa7 */
    c->eip = 0x5cf7cau; recomp_jump(c, 0x5800a0u); return;  /* 005cf7ca JMP 0x5800a0 */
}
__attribute__((noinline)) void fn_005cf7cf(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf7cf RET 0x8 */
}
__attribute__((noinline)) void fn_005cf7e0(X86 *RECOMP_CTX c) {
    {   /* 005cf7e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005cf7e1 MOV ESI,ECX */
    {   /* 005cf7e3 CALL 0x5cf640 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf7e8u);
        recomp_call(c, 0x5cf640u);
    }
    c->eip = 0x5cf7e3u; recomp_jump(c, 0x5cf7e8u); return;
}
__attribute__((noinline)) void fn_005cf7e8(X86 *RECOMP_CTX c) {
    {   /* 005cf7e8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf7edu; recomp_jump(c, 0x5cf7f8u); return; }  /* 005cf7ed JE 0x5cf7f8 */
    c->eip = 0x5cf7edu; recomp_jump(c, 0x5cf7efu); return;
}
__attribute__((noinline)) void fn_005cf7ef(X86 *RECOMP_CTX c) {
    {   /* 005cf7ef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf7f0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf7f5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x5cf7f0u; recomp_jump(c, 0x5cf7f5u); return;
}
__attribute__((noinline)) void fn_005cf7f5(X86 *RECOMP_CTX c) {
    {   /* 005cf7f5 ADD ESP,0x4 */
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
    c->eip = 0x5cf7f5u; recomp_jump(c, 0x5cf7f8u); return;
}
__attribute__((noinline)) void fn_005cf7f8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 005cf7f8 MOV EAX,ESI */
    {   /* 005cf7fa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 005cf7fb RET 0x4 */
}
__attribute__((noinline)) void fn_005cf800(X86 *RECOMP_CTX c) {
    {   /* 005cf800 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf801 PUSH 0x3fb */
        uint32_t v_ = 0x3fbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005cf806 MOV ESI,ECX */
    {   /* 005cf808 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf80du);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5cf808u; recomp_jump(c, 0x5cf80du); return;
}
__attribute__((noinline)) void fn_005cf80d(X86 *RECOMP_CTX c) {
    {   /* 005cf80d ADD ESP,0x4 */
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
    {   /* 005cf810 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf812u; recomp_jump(c, 0x5cf8cfu); return; }  /* 005cf812 JE 0x5cf8cf */
    c->eip = 0x5cf812u; recomp_jump(c, 0x5cf818u); return;
}
__attribute__((noinline)) void fn_005cf818(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005cf818 MOV ECX,EAX */
    {   /* 005cf81a CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf81fu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5cf81au; recomp_jump(c, 0x5cf81fu); return;
}
__attribute__((noinline)) void fn_005cf81f(X86 *RECOMP_CTX c) {
    {   /* 005cf81f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf821u; recomp_jump(c, 0x5cf8cfu); return; }  /* 005cf821 JE 0x5cf8cf */
    c->eip = 0x5cf821u; recomp_jump(c, 0x5cf827u); return;
}
__attribute__((noinline)) void fn_005cf827(X86 *RECOMP_CTX c) {
    {   /* 005cf827 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf829 PUSH 0xabfbf8 */
        uint32_t v_ = 0xabfbf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf82e PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf833 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf835 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf836 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf83bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5cf836u; recomp_jump(c, 0x5cf83bu); return;
}
__attribute__((noinline)) void fn_005cf83b(X86 *RECOMP_CTX c) {
    {   /* 005cf83b ADD ESP,0x14 */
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
    {   /* 005cf83e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cf840u; recomp_jump(c, 0x5cf8cfu); return; }  /* 005cf840 JE 0x5cf8cf */
    c->eip = 0x5cf840u; recomp_jump(c, 0x5cf846u); return;
}
__attribute__((noinline)) void fn_005cf846(X86 *RECOMP_CTX c) {
    {   /* 005cf846 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 005cf847 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 005cf84b CMP EDI,0x3 */
        uint32_t a_ = c->r[7], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cf84eu; recomp_jump(c, 0x5cf85au); return; }  /* 005cf84e JNE 0x5cf85a */
    c->eip = 0x5cf84eu; recomp_jump(c, 0x5cf850u); return;
}
__attribute__((noinline)) void fn_005cf850(X86 *RECOMP_CTX c) {
    {   /* 005cf850 CALL 0x5cf650 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf855u);
        recomp_call(c, 0x5cf650u);
    }
    c->eip = 0x5cf850u; recomp_jump(c, 0x5cf855u); return;
}
__attribute__((noinline)) void fn_005cf855(X86 *RECOMP_CTX c) {
    {   /* 005cf855 CALL 0x5cfc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf85au);
        recomp_call(c, 0x5cfc30u);
    }
    c->eip = 0x5cf855u; recomp_jump(c, 0x5cf85au); return;
}
__attribute__((noinline)) void fn_005cf85a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0xfffffffcu);  /* 005cf85a LEA EAX,dword ptr [EDI + -0x4] */
    {   /* 005cf85d CMP EAX,0x4 */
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
    {   /* 005cf860 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x5cf861u; recomp_jump(c, 0x5cf8cfu); return; }  /* 005cf861 JA 0x5cf8cf */
    c->eip = 0x5cf861u; recomp_jump(c, 0x5cf863u); return;
}
__attribute__((noinline)) void fn_005cf863(X86 *RECOMP_CTX c) {
    {   /* 005cf863 JMP dword ptr [EAX*0x4 + 0x5cf8d4] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x5cf8d4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_005cf86a(X86 *RECOMP_CTX c) {
    {   /* 005cf86a PUSH 0x258 */
        uint32_t v_ = 0x258u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf86f PUSH 0x320 */
        uint32_t v_ = 0x320u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cf874 MOV ECX,ESI */
    {   /* 005cf876 CALL 0x5cf710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf87bu);
        recomp_call(c, 0x5cf710u);
    }
    c->eip = 0x5cf876u; recomp_jump(c, 0x5cf87bu); return;
}
__attribute__((noinline)) void fn_005cf87b(X86 *RECOMP_CTX c) {
    {   /* 005cf87b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf87c RET 0x8 */
}
__attribute__((noinline)) void fn_005cf87f(X86 *RECOMP_CTX c) {
    {   /* 005cf87f PUSH 0x25f */
        uint32_t v_ = 0x25fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf884 PUSH 0x438 */
        uint32_t v_ = 0x438u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cf889 MOV ECX,ESI */
    {   /* 005cf88b CALL 0x5cf710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf890u);
        recomp_call(c, 0x5cf710u);
    }
    c->eip = 0x5cf88bu; recomp_jump(c, 0x5cf890u); return;
}
__attribute__((noinline)) void fn_005cf890(X86 *RECOMP_CTX c) {
    {   /* 005cf890 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf891 RET 0x8 */
}
__attribute__((noinline)) void fn_005cf894(X86 *RECOMP_CTX c) {
    {   /* 005cf894 PUSH 0x300 */
        uint32_t v_ = 0x300u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf899 PUSH 0x400 */
        uint32_t v_ = 0x400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cf89e MOV ECX,ESI */
    {   /* 005cf8a0 CALL 0x5cf710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf8a5u);
        recomp_call(c, 0x5cf710u);
    }
    c->eip = 0x5cf8a0u; recomp_jump(c, 0x5cf8a5u); return;
}
__attribute__((noinline)) void fn_005cf8a5(X86 *RECOMP_CTX c) {
    {   /* 005cf8a5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf8a6 RET 0x8 */
}
__attribute__((noinline)) void fn_005cf8a9(X86 *RECOMP_CTX c) {
    {   /* 005cf8a9 PUSH 0x25f */
        uint32_t v_ = 0x25fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf8ae PUSH 0x500 */
        uint32_t v_ = 0x500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cf8b3 MOV ECX,ESI */
    {   /* 005cf8b5 CALL 0x5cf710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf8bau);
        recomp_call(c, 0x5cf710u);
    }
    c->eip = 0x5cf8b5u; recomp_jump(c, 0x5cf8bau); return;
}
__attribute__((noinline)) void fn_005cf8ba(X86 *RECOMP_CTX c) {
    {   /* 005cf8ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf8bb RET 0x8 */
}
__attribute__((noinline)) void fn_005cf8be(X86 *RECOMP_CTX c) {
    {   /* 005cf8be PUSH 0x2d0 */
        uint32_t v_ = 0x2d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cf8c3 PUSH 0x500 */
        uint32_t v_ = 0x500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cf8c8 MOV ECX,ESI */
    {   /* 005cf8ca CALL 0x5cf710 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cf8cfu);
        recomp_call(c, 0x5cf710u);
    }
    c->eip = 0x5cf8cau; recomp_jump(c, 0x5cf8cfu); return;
}
__attribute__((noinline)) void fn_005cf8cf(X86 *RECOMP_CTX c) {
    {   /* 005cf8cf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cf8d0 RET 0x8 */
}
__attribute__((noinline)) void fn_005cfa30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005cfa30 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005cfa34 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5cfa36u; recomp_jump(c, 0x5cfa64u); return; }  /* 005cfa36 JLE 0x5cfa64 */
    c->eip = 0x5cfa36u; recomp_jump(c, 0x5cfa38u); return;
}
__attribute__((noinline)) void fn_005cfa38(X86 *RECOMP_CTX c) {
    {   /* 005cfa38 CMP EAX,0x30 */
        uint32_t a_ = c->r[0], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5cfa3bu; recomp_jump(c, 0x5cfa64u); return; }  /* 005cfa3b JG 0x5cfa64 */
    c->eip = 0x5cfa3bu; recomp_jump(c, 0x5cfa3du); return;
}
__attribute__((noinline)) void fn_005cfa3d(X86 *RECOMP_CTX c) {
    {   /* 005cfa3d DEC EAX */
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
    {   /* 005cfa3e CMP EAX,0x17 */
        uint32_t a_ = c->r[0], b_ = 0x17u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfa41u; recomp_jump(c, 0x5cfa5au); return; }  /* 005cfa41 JE 0x5cfa5a */
    c->eip = 0x5cfa41u; recomp_jump(c, 0x5cfa43u); return;
}
__attribute__((noinline)) void fn_005cfa43(X86 *RECOMP_CTX c) {
    {   /* 005cfa43 CMP EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfa46u; recomp_jump(c, 0x5cfa5au); return; }  /* 005cfa46 JE 0x5cfa5a */
    c->eip = 0x5cfa46u; recomp_jump(c, 0x5cfa48u); return;
}
__attribute__((noinline)) void fn_005cfa48(X86 *RECOMP_CTX c) {
    {   /* 005cfa48 CMP EAX,0x6 */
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
    if (!c->eflags_zf) { c->eip = 0x5cfa4bu; recomp_jump(c, 0x5cfa64u); return; }  /* 005cfa4b JNE 0x5cfa64 */
    c->eip = 0x5cfa4bu; recomp_jump(c, 0x5cfa4du); return;
}
__attribute__((noinline)) void fn_005cfa4d(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0xe8u), (uint32_t)(0x0u));  /* 005cfa4d MOV dword ptr [ECX + 0xe8],0x0 */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cfa57 RET 0x8 */
}
__attribute__((noinline)) void fn_005cfa5a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u + 0x28u));  /* 005cfa5a MOV EAX,dword ptr [ECX + EAX*0x4 + 0x28] */
    wr32((c->r[1] + 0xe8u), (uint32_t)(c->r[0]));  /* 005cfa5e MOV dword ptr [ECX + 0xe8],EAX */
    c->eip = 0x5cfa5eu; recomp_jump(c, 0x5cfa64u); return;
}
__attribute__((noinline)) void fn_005cfa64(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cfa64 RET 0x8 */
}
__attribute__((noinline)) void fn_005cfa70(X86 *RECOMP_CTX c) {
    {   /* 005cfa70 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfa71 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 005cfa72 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 005cfa76 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 005cfa78 MOV EBX,ECX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5cfa7au; recomp_jump(c, 0x5cfab8u); return; }  /* 005cfa7a JLE 0x5cfab8 */
    c->eip = 0x5cfa7au; recomp_jump(c, 0x5cfa7cu); return;
}
__attribute__((noinline)) void fn_005cfa7c(X86 *RECOMP_CTX c) {
    {   /* 005cfa7c CMP ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5cfa7fu; recomp_jump(c, 0x5cfab8u); return; }  /* 005cfa7f JG 0x5cfab8 */
    c->eip = 0x5cfa7fu; recomp_jump(c, 0x5cfa81u); return;
}
__attribute__((noinline)) void fn_005cfa81(X86 *RECOMP_CTX c) {
    {   /* 005cfa81 DEC ESI */
        uint32_t a_ = c->r[6], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005cfa82 CMP ESI,0x5 */
        uint32_t a_ = c->r[6], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfa85u; recomp_jump(c, 0x5cfac1u); return; }  /* 005cfa85 JE 0x5cfac1 */
    c->eip = 0x5cfa85u; recomp_jump(c, 0x5cfa87u); return;
}
__attribute__((noinline)) void fn_005cfa87(X86 *RECOMP_CTX c) {
    {   /* 005cfa87 CMP ESI,0xc */
        uint32_t a_ = c->r[6], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfa8au; recomp_jump(c, 0x5cfac1u); return; }  /* 005cfa8a JE 0x5cfac1 */
    c->eip = 0x5cfa8au; recomp_jump(c, 0x5cfa8cu); return;
}
__attribute__((noinline)) void fn_005cfa8c(X86 *RECOMP_CTX c) {
    {   /* 005cfa8c CMP ESI,0xe */
        uint32_t a_ = c->r[6], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfa8fu; recomp_jump(c, 0x5cfac1u); return; }  /* 005cfa8f JE 0x5cfac1 */
    c->eip = 0x5cfa8fu; recomp_jump(c, 0x5cfa91u); return;
}
__attribute__((noinline)) void fn_005cfa91(X86 *RECOMP_CTX c) {
    {   /* 005cfa91 CMP ESI,0x10 */
        uint32_t a_ = c->r[6], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfa94u; recomp_jump(c, 0x5cfac1u); return; }  /* 005cfa94 JE 0x5cfac1 */
    c->eip = 0x5cfa94u; recomp_jump(c, 0x5cfa96u); return;
}
__attribute__((noinline)) void fn_005cfa96(X86 *RECOMP_CTX c) {
    {   /* 005cfa96 CMP ESI,0x12 */
        uint32_t a_ = c->r[6], b_ = 0x12u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfa99u; recomp_jump(c, 0x5cfac1u); return; }  /* 005cfa99 JE 0x5cfac1 */
    c->eip = 0x5cfa99u; recomp_jump(c, 0x5cfa9bu); return;
}
__attribute__((noinline)) void fn_005cfa9b(X86 *RECOMP_CTX c) {
    {   /* 005cfa9b CMP ESI,0x16 */
        uint32_t a_ = c->r[6], b_ = 0x16u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfa9eu; recomp_jump(c, 0x5cfac1u); return; }  /* 005cfa9e JE 0x5cfac1 */
    c->eip = 0x5cfa9eu; recomp_jump(c, 0x5cfaa0u); return;
}
__attribute__((noinline)) void fn_005cfaa0(X86 *RECOMP_CTX c) {
    {   /* 005cfaa0 CMP ESI,0x1c */
        uint32_t a_ = c->r[6], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfaa3u; recomp_jump(c, 0x5cfac1u); return; }  /* 005cfaa3 JE 0x5cfac1 */
    c->eip = 0x5cfaa3u; recomp_jump(c, 0x5cfaa5u); return;
}
__attribute__((noinline)) void fn_005cfaa5(X86 *RECOMP_CTX c) {
    {   /* 005cfaa5 CMP ESI,0x20 */
        uint32_t a_ = c->r[6], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfaa8u; recomp_jump(c, 0x5cfac1u); return; }  /* 005cfaa8 JE 0x5cfac1 */
    c->eip = 0x5cfaa8u; recomp_jump(c, 0x5cfaaau); return;
}
__attribute__((noinline)) void fn_005cfaaa(X86 *RECOMP_CTX c) {
    {   /* 005cfaaa CMP ESI,0x22 */
        uint32_t a_ = c->r[6], b_ = 0x22u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfaadu; recomp_jump(c, 0x5cfac1u); return; }  /* 005cfaad JE 0x5cfac1 */
    c->eip = 0x5cfaadu; recomp_jump(c, 0x5cfaafu); return;
}
__attribute__((noinline)) void fn_005cfaaf(X86 *RECOMP_CTX c) {
    {   /* 005cfaaf CMP ESI,0x24 */
        uint32_t a_ = c->r[6], b_ = 0x24u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfab2u; recomp_jump(c, 0x5cfac1u); return; }  /* 005cfab2 JE 0x5cfac1 */
    c->eip = 0x5cfab2u; recomp_jump(c, 0x5cfab4u); return;
}
__attribute__((noinline)) void fn_005cfab4(X86 *RECOMP_CTX c) {
    {   /* 005cfab4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5cfab6u; recomp_jump(c, 0x5cfac3u); return;  /* 005cfab6 JMP 0x5cfac3 */
}
__attribute__((noinline)) void fn_005cfab8(X86 *RECOMP_CTX c) {
    c->r[6] = 0x30u;  /* 005cfab8 MOV ESI,0x30 */
    {   /* 005cfabd XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5cfabfu; recomp_jump(c, 0x5cfac3u); return;  /* 005cfabf JMP 0x5cfac3 */
}
__attribute__((noinline)) void fn_005cfac1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005cfac1 MOV AL,0x1 */
    c->eip = 0x5cfac1u; recomp_jump(c, 0x5cfac3u); return;
}
__attribute__((noinline)) void fn_005cfac3(X86 *RECOMP_CTX c) {
    {   /* 005cfac3 CMP ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfac6u; recomp_jump(c, 0x5cfad0u); return; }  /* 005cfac6 JE 0x5cfad0 */
    c->eip = 0x5cfac6u; recomp_jump(c, 0x5cfac8u); return;
}
__attribute__((noinline)) void fn_005cfac8(X86 *RECOMP_CTX c) {
    {   /* 005cfac8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfacau; recomp_jump(c, 0x5cfbc0u); return; }  /* 005cfaca JE 0x5cfbc0 */
    c->eip = 0x5cfacau; recomp_jump(c, 0x5cfad0u); return;
}
__attribute__((noinline)) void fn_005cfad0(X86 *RECOMP_CTX c) {
    {   /* 005cfad0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfad1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfad3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfad5 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfadau);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5cfad5u; recomp_jump(c, 0x5cfadau); return;
}
__attribute__((noinline)) void fn_005cfada(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + c->r[6] * 4u + 0x24u));  /* 005cfada MOV EBX,dword ptr [EBX + ESI*0x4 + 0x24] */
    {   /* 005cfade ADD ESP,0x8 */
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
    {   /* 005cfae1 CMP ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 005cfae4 MOV EDI,EAX */
    if (!c->eflags_zf) { c->eip = 0x5cfae6u; recomp_jump(c, 0x5cfb39u); return; }  /* 005cfae6 JNE 0x5cfb39 */
    c->eip = 0x5cfae6u; recomp_jump(c, 0x5cfae8u); return;
}
__attribute__((noinline)) void fn_005cfae8(X86 *RECOMP_CTX c) {
    {   /* 005cfae8 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfaedu);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5cfae8u; recomp_jump(c, 0x5cfaedu); return;
}
__attribute__((noinline)) void fn_005cfaed(X86 *RECOMP_CTX c) {
    {   /* 005cfaed FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cfaf1 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfaf6u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x5cfaf1u; recomp_jump(c, 0x5cfaf6u); return;
}
__attribute__((noinline)) void fn_005cfaf6(X86 *RECOMP_CTX c) {
    {   /* 005cfaf6 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005cfafc FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005cfaff FSUBR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 005cfb03 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfb08u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5cfb03u; recomp_jump(c, 0x5cfb08u); return;
}
__attribute__((noinline)) void fn_005cfb08(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005cfb08 MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005cfb0c FILD dword ptr [ESP + 0x10] */
    c->r[1] = c->r[3];  /* 005cfb10 MOV ECX,EBX */
    {   /* 005cfb12 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cfb16 CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfb1bu);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x5cfb16u; recomp_jump(c, 0x5cfb1bu); return;
}
__attribute__((noinline)) void fn_005cfb1b(X86 *RECOMP_CTX c) {
    {   /* 005cfb1b FSUBR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 005cfb1f MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 005cfb23 PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cfb28 MOV ECX,ESI */
    {   /* 005cfb2a FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cfb2e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfb33u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5cfb2eu; recomp_jump(c, 0x5cfb33u); return;
}
__attribute__((noinline)) void fn_005cfb33(X86 *RECOMP_CTX c) {
    {   /* 005cfb33 FDIVR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->eip = 0x5cfb37u; recomp_jump(c, 0x5cfb7bu); return;  /* 005cfb37 JMP 0x5cfb7b */
}
__attribute__((noinline)) void fn_005cfb39(X86 *RECOMP_CTX c) {
    {   /* 005cfb39 CALL 0x570b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfb3eu);
        recomp_call(c, 0x570b20u);
    }
    c->eip = 0x5cfb39u; recomp_jump(c, 0x5cfb3eu); return;
}
__attribute__((noinline)) void fn_005cfb3e(X86 *RECOMP_CTX c) {
    {   /* 005cfb3e FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005cfb44 FADD float ptr [EDI + 0x20] */
        double v_ = (double)rdf32((c->r[7] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 005cfb47 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfb4cu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5cfb47u; recomp_jump(c, 0x5cfb4cu); return;
}
__attribute__((noinline)) void fn_005cfb4c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 005cfb4c MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 005cfb50 FILD dword ptr [ESP + 0x10] */
    c->r[1] = c->r[3];  /* 005cfb54 MOV ECX,EBX */
    {   /* 005cfb56 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cfb5a CALL 0x57c730 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfb5fu);
        recomp_call(c, 0x57c730u);
    }
    c->eip = 0x5cfb5au; recomp_jump(c, 0x5cfb5fu); return;
}
__attribute__((noinline)) void fn_005cfb5f(X86 *RECOMP_CTX c) {
    {   /* 005cfb5f FSUBR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 005cfb63 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 005cfb67 PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cfb6c MOV ECX,ESI */
    {   /* 005cfb6e FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cfb72 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfb77u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5cfb72u; recomp_jump(c, 0x5cfb77u); return;
}
__attribute__((noinline)) void fn_005cfb77(X86 *RECOMP_CTX c) {
    {   /* 005cfb77 FDIVR float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->eip = 0x5cfb77u; recomp_jump(c, 0x5cfb7bu); return;
}
__attribute__((noinline)) void fn_005cfb7b(X86 *RECOMP_CTX c) {
    {   /* 005cfb7b PUSH 0xce6e6b28 */
        uint32_t v_ = 0xce6e6b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfb80 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cfb84 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cfb89 MOV ECX,ESI */
    {   /* 005cfb8b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfb90u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfb8bu; recomp_jump(c, 0x5cfb90u); return;
}
__attribute__((noinline)) void fn_005cfb90(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 005cfb90 FLD float ptr [ESP + 0x14] */
    {   /* 005cfb94 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfb99u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5cfb94u; recomp_jump(c, 0x5cfb99u); return;
}
__attribute__((noinline)) void fn_005cfb99(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005cfb99 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 005cfb9d FILD dword ptr [ESP + 0x14] */
    {   /* 005cfba1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cfba2 MOV ECX,ESI */
    {   /* 005cfba4 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cfba7 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfbac CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfbb1u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfbacu; recomp_jump(c, 0x5cfbb1u); return;
}
__attribute__((noinline)) void fn_005cfbb1(X86 *RECOMP_CTX c) {
    {   /* 005cfbb1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfbb3 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005cfbb8 MOV ECX,ESI */
    {   /* 005cfbba CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfbbfu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfbbau; recomp_jump(c, 0x5cfbbfu); return;
}
__attribute__((noinline)) void fn_005cfbbf(X86 *RECOMP_CTX c) {
    {   /* 005cfbbf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5cfbbfu; recomp_jump(c, 0x5cfbc0u); return;
}
__attribute__((noinline)) void fn_005cfbc0(X86 *RECOMP_CTX c) {
    {   /* 005cfbc0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005cfbc1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cfbc2 RET 0x8 */
}
__attribute__((noinline)) void fn_005cfbd0(X86 *RECOMP_CTX c) {
    {   /* 005cfbd0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfbd1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfbd2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfbd4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005cfbd6 MOV ESI,ECX */
    {   /* 005cfbd8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfbddu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5cfbd8u; recomp_jump(c, 0x5cfbddu); return;
}
__attribute__((noinline)) void fn_005cfbdd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x38u)));  /* 005cfbdd FLD float ptr [EAX + 0x38] */
    {   /* 005cfbe0 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfbe5u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x5cfbe0u; recomp_jump(c, 0x5cfbe5u); return;
}
__attribute__((noinline)) void fn_005cfbe5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005cfbe5 MOV ECX,EAX */
    c->r[0] = 0x77777777u;  /* 005cfbe7 MOV EAX,0x77777777 */
    imul32(c, (uint32_t)(c->r[1]));  /* 005cfbec IMUL ECX */
    {   /* 005cfbee SUB EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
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
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005cfbf0 MOV ECX,dword ptr [ESI + 0x30] */
    c->r[2] = sar32_f(c, c->r[2], 0x6u);  /* 005cfbf3 SAR EDX,0x6 */
    c->r[0] = c->r[2];  /* 005cfbf6 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 005cfbf8 SHR EAX,0x1f */
    {   /* 005cfbfb ADD EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 005cfbfd MOV dword ptr [ESP + 0xc],EAX */
    {   /* 005cfc01 ADD ESP,0x4 */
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 005cfc04 FILD dword ptr [ESP + 0x8] */
    {   /* 005cfc08 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cfc0b PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfc10 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfc15u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfc10u; recomp_jump(c, 0x5cfc15u); return;
}
__attribute__((noinline)) void fn_005cfc15(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005cfc15 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005cfc18 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfc1a PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfc1f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfc24u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfc1fu; recomp_jump(c, 0x5cfc24u); return;
}
__attribute__((noinline)) void fn_005cfc24(X86 *RECOMP_CTX c) {
    {   /* 005cfc24 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005cfc25 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 005cfc26 RET 0x8 */
}
__attribute__((noinline)) void fn_005cfc30(X86 *RECOMP_CTX c) {
    {   /* 005cfc30 PUSH 0x3fa */
        uint32_t v_ = 0x3fau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfc35 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfc3au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5cfc35u; recomp_jump(c, 0x5cfc3au); return;
}
__attribute__((noinline)) void fn_005cfc3a(X86 *RECOMP_CTX c) {
    {   /* 005cfc3a ADD ESP,0x4 */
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
    {   /* 005cfc3d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfc3fu; recomp_jump(c, 0x5cfc53u); return; }  /* 005cfc3f JE 0x5cfc53 */
    c->eip = 0x5cfc3fu; recomp_jump(c, 0x5cfc41u); return;
}
__attribute__((noinline)) void fn_005cfc41(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005cfc41 MOV ECX,EAX */
    {   /* 005cfc43 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfc48u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5cfc43u; recomp_jump(c, 0x5cfc48u); return;
}
__attribute__((noinline)) void fn_005cfc48(X86 *RECOMP_CTX c) {
    {   /* 005cfc48 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfc4au; recomp_jump(c, 0x5cfc53u); return; }  /* 005cfc4a JE 0x5cfc53 */
    c->eip = 0x5cfc4au; recomp_jump(c, 0x5cfc4cu); return;
}
__attribute__((noinline)) void fn_005cfc4c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005cfc4c MOV ECX,EAX */
    c->eip = 0x5cfc4eu; recomp_jump(c, 0x577af0u); return;  /* 005cfc4e JMP 0x577af0 */
}
__attribute__((noinline)) void fn_005cfc53(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005cfc53 RET */
}
__attribute__((noinline)) void fn_005cfc60(X86 *RECOMP_CTX c) {
    {   /* 005cfc60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005cfc61 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xecu));  /* 005cfc63 MOV EAX,dword ptr [ESI + 0xec] */
    c->r[0] = rd32((c->r[0] * 4u + 0xabfc18u));  /* 005cfc69 MOV EAX,dword ptr [EAX*0x4 + 0xabfc18] */
    {   /* 005cfc70 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfc72u; recomp_jump(c, 0x5cfc78u); return; }  /* 005cfc72 JE 0x5cfc78 */
    c->eip = 0x5cfc72u; recomp_jump(c, 0x5cfc74u); return;
}
__attribute__((noinline)) void fn_005cfc74(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 005cfc74 MOV EAX,dword ptr [EAX] */
    c->eip = 0x5cfc76u; recomp_jump(c, 0x5cfc7au); return;  /* 005cfc76 JMP 0x5cfc7a */
}
__attribute__((noinline)) void fn_005cfc78(X86 *RECOMP_CTX c) {
    {   /* 005cfc78 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5cfc78u; recomp_jump(c, 0x5cfc7au); return;
}
__attribute__((noinline)) void fn_005cfc7a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x74u));  /* 005cfc7a MOV ECX,dword ptr [ESI + 0x74] */
    {   /* 005cfc7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfc7e PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfc83 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfc88u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cfc83u; recomp_jump(c, 0x5cfc88u); return;
}
__attribute__((noinline)) void fn_005cfc88(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xf0u));  /* 005cfc88 MOV ECX,dword ptr [ESI + 0xf0] */
    c->r[0] = rd32((c->r[1] * 4u + 0xabfc24u));  /* 005cfc8e MOV EAX,dword ptr [ECX*0x4 + 0xabfc24] */
    {   /* 005cfc95 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfc97u; recomp_jump(c, 0x5cfc9du); return; }  /* 005cfc97 JE 0x5cfc9d */
    c->eip = 0x5cfc97u; recomp_jump(c, 0x5cfc99u); return;
}
__attribute__((noinline)) void fn_005cfc99(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 005cfc99 MOV EAX,dword ptr [EAX] */
    c->eip = 0x5cfc9bu; recomp_jump(c, 0x5cfc9fu); return;  /* 005cfc9b JMP 0x5cfc9f */
}
__attribute__((noinline)) void fn_005cfc9d(X86 *RECOMP_CTX c) {
    {   /* 005cfc9d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5cfc9du; recomp_jump(c, 0x5cfc9fu); return;
}
__attribute__((noinline)) void fn_005cfc9f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xd0u));  /* 005cfc9f MOV ECX,dword ptr [ESI + 0xd0] */
    {   /* 005cfca5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfca6 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfcab CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfcb0u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cfcabu; recomp_jump(c, 0x5cfcb0u); return;
}
__attribute__((noinline)) void fn_005cfcb0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xf8u));  /* 005cfcb0 MOV EDX,dword ptr [ESI + 0xf8] */
    c->r[0] = rd32((c->r[2] * 4u + 0xabfc30u));  /* 005cfcb6 MOV EAX,dword ptr [EDX*0x4 + 0xabfc30] */
    {   /* 005cfcbd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfcbfu; recomp_jump(c, 0x5cfcc5u); return; }  /* 005cfcbf JE 0x5cfcc5 */
    c->eip = 0x5cfcbfu; recomp_jump(c, 0x5cfcc1u); return;
}
__attribute__((noinline)) void fn_005cfcc1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 005cfcc1 MOV EAX,dword ptr [EAX] */
    c->eip = 0x5cfcc3u; recomp_jump(c, 0x5cfcc7u); return;  /* 005cfcc3 JMP 0x5cfcc7 */
}
__attribute__((noinline)) void fn_005cfcc5(X86 *RECOMP_CTX c) {
    {   /* 005cfcc5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5cfcc5u; recomp_jump(c, 0x5cfcc7u); return;
}
__attribute__((noinline)) void fn_005cfcc7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xc0u));  /* 005cfcc7 MOV ECX,dword ptr [ESI + 0xc0] */
    {   /* 005cfccd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfcce PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfcd3 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfcd8u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cfcd3u; recomp_jump(c, 0x5cfcd8u); return;
}
__attribute__((noinline)) void fn_005cfcd8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xf4u));  /* 005cfcd8 MOV EAX,dword ptr [ESI + 0xf4] */
    c->r[0] = rd32((c->r[0] * 4u + 0xabfc24u));  /* 005cfcde MOV EAX,dword ptr [EAX*0x4 + 0xabfc24] */
    {   /* 005cfce5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cfce7u; recomp_jump(c, 0x5cfcedu); return; }  /* 005cfce7 JE 0x5cfced */
    c->eip = 0x5cfce7u; recomp_jump(c, 0x5cfce9u); return;
}
__attribute__((noinline)) void fn_005cfce9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 005cfce9 MOV EAX,dword ptr [EAX] */
    c->eip = 0x5cfcebu; recomp_jump(c, 0x5cfcefu); return;  /* 005cfceb JMP 0x5cfcef */
}
__attribute__((noinline)) void fn_005cfced(X86 *RECOMP_CTX c) {
    {   /* 005cfced XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x5cfcedu; recomp_jump(c, 0x5cfcefu); return;
}
__attribute__((noinline)) void fn_005cfcef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xe4u));  /* 005cfcef MOV ECX,dword ptr [ESI + 0xe4] */
    {   /* 005cfcf5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfcf6 PUSH 0xfde */
        uint32_t v_ = 0xfdeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfcfb CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfd00u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5cfcfbu; recomp_jump(c, 0x5cfd00u); return;
}
__attribute__((noinline)) void fn_005cfd00(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005cfd00 MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005cfd03 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfd08 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfd0d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfd12u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfd0du; recomp_jump(c, 0x5cfd12u); return;
}
__attribute__((noinline)) void fn_005cfd12(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c54u));  /* 005cfd12 FLD float ptr [0xae3c54] */
    {   /* 005cfd18 FCOMP float ptr [0xad9b90] */
        fcom(c, ST(c, 0), (double)rdf32(0xad9b90u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cfd1e FNSTSW AX */
    {   /* 005cfd20 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cfd23u; recomp_jump(c, 0x5cfd2du); return; }  /* 005cfd23 JNE 0x5cfd2d */
    c->eip = 0x5cfd23u; recomp_jump(c, 0x5cfd25u); return;
}
__attribute__((noinline)) void fn_005cfd25(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c54u));  /* 005cfd25 FLD float ptr [0xae3c54] */
    c->eip = 0x5cfd2bu; recomp_jump(c, 0x5cfd33u); return;  /* 005cfd2b JMP 0x5cfd33 */
}
__attribute__((noinline)) void fn_005cfd2d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad9b90u));  /* 005cfd2d FLD float ptr [0xad9b90] */
    c->eip = 0x5cfd2du; recomp_jump(c, 0x5cfd33u); return;
}
__attribute__((noinline)) void fn_005cfd33(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c4cu));  /* 005cfd33 FLD float ptr [0xae3c4c] */
    {   /* 005cfd39 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cfd3b FNSTSW AX */
    fdrop(c);  /* 005cfd3d FSTP ST0 */
    {   /* 005cfd3f TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5cfd42u; recomp_jump(c, 0x5cfd4cu); return; }  /* 005cfd42 JP 0x5cfd4c */
    c->eip = 0x5cfd42u; recomp_jump(c, 0x5cfd44u); return;
}
__attribute__((noinline)) void fn_005cfd44(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c4cu));  /* 005cfd44 FLD float ptr [0xae3c4c] */
    c->eip = 0x5cfd4au; recomp_jump(c, 0x5cfd6du); return;  /* 005cfd4a JMP 0x5cfd6d */
}
__attribute__((noinline)) void fn_005cfd4c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c54u));  /* 005cfd4c FLD float ptr [0xae3c54] */
    {   /* 005cfd52 FCOMP float ptr [0xad9b90] */
        fcom(c, ST(c, 0), (double)rdf32(0xad9b90u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cfd58 FNSTSW AX */
    {   /* 005cfd5a TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cfd5du; recomp_jump(c, 0x5cfd67u); return; }  /* 005cfd5d JNE 0x5cfd67 */
    c->eip = 0x5cfd5du; recomp_jump(c, 0x5cfd5fu); return;
}
__attribute__((noinline)) void fn_005cfd5f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c54u));  /* 005cfd5f FLD float ptr [0xae3c54] */
    c->eip = 0x5cfd65u; recomp_jump(c, 0x5cfd6du); return;  /* 005cfd65 JMP 0x5cfd6d */
}
__attribute__((noinline)) void fn_005cfd67(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad9b90u));  /* 005cfd67 FLD float ptr [0xad9b90] */
    c->eip = 0x5cfd67u; recomp_jump(c, 0x5cfd6du); return;
}
__attribute__((noinline)) void fn_005cfd6d(X86 *RECOMP_CTX c) {
    {   /* 005cfd6d FSUB float ptr [0xae3c54] */
        double v_ = (double)rdf32(0xae3c54u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005cfd73 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32(0xae3c4cu));  /* 005cfd74 FLD float ptr [0xae3c4c] */
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005cfd7a MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005cfd7d FSUB float ptr [0xae3c54] */
        double v_ = (double)rdf32(0xae3c54u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005cfd83 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 005cfd85 FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005cfd8b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cfd8e PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfd93 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfd98u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfd93u; recomp_jump(c, 0x5cfd98u); return;
}
__attribute__((noinline)) void fn_005cfd98(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 005cfd98 MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 005cfd9b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfd9d PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfda2 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfda7u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfda2u; recomp_jump(c, 0x5cfda7u); return;
}
__attribute__((noinline)) void fn_005cfda7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 005cfda7 MOV ECX,dword ptr [ESI + 0x5c] */
    {   /* 005cfdaa PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfdaf PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfdb4 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfdb9u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfdb4u; recomp_jump(c, 0x5cfdb9u); return;
}
__attribute__((noinline)) void fn_005cfdb9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3bf8u));  /* 005cfdb9 FLD float ptr [0xae3bf8] */
    {   /* 005cfdbf FCOMP float ptr [0xad9bbc] */
        fcom(c, ST(c, 0), (double)rdf32(0xad9bbcu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cfdc5 FNSTSW AX */
    {   /* 005cfdc7 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cfdcau; recomp_jump(c, 0x5cfdd4u); return; }  /* 005cfdca JNE 0x5cfdd4 */
    c->eip = 0x5cfdcau; recomp_jump(c, 0x5cfdccu); return;
}
__attribute__((noinline)) void fn_005cfdcc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3bf8u));  /* 005cfdcc FLD float ptr [0xae3bf8] */
    c->eip = 0x5cfdd2u; recomp_jump(c, 0x5cfddau); return;  /* 005cfdd2 JMP 0x5cfdda */
}
__attribute__((noinline)) void fn_005cfdd4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad9bbcu));  /* 005cfdd4 FLD float ptr [0xad9bbc] */
    c->eip = 0x5cfdd4u; recomp_jump(c, 0x5cfddau); return;
}
__attribute__((noinline)) void fn_005cfdda(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c5cu));  /* 005cfdda FLD float ptr [0xae3c5c] */
    {   /* 005cfde0 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cfde2 FNSTSW AX */
    fdrop(c);  /* 005cfde4 FSTP ST0 */
    {   /* 005cfde6 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5cfde9u; recomp_jump(c, 0x5cfdf3u); return; }  /* 005cfde9 JP 0x5cfdf3 */
    c->eip = 0x5cfde9u; recomp_jump(c, 0x5cfdebu); return;
}
__attribute__((noinline)) void fn_005cfdeb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c5cu));  /* 005cfdeb FLD float ptr [0xae3c5c] */
    c->eip = 0x5cfdf1u; recomp_jump(c, 0x5cfe14u); return;  /* 005cfdf1 JMP 0x5cfe14 */
}
__attribute__((noinline)) void fn_005cfdf3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3bf8u));  /* 005cfdf3 FLD float ptr [0xae3bf8] */
    {   /* 005cfdf9 FCOMP float ptr [0xad9bbc] */
        fcom(c, ST(c, 0), (double)rdf32(0xad9bbcu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cfdff FNSTSW AX */
    {   /* 005cfe01 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cfe04u; recomp_jump(c, 0x5cfe0eu); return; }  /* 005cfe04 JNE 0x5cfe0e */
    c->eip = 0x5cfe04u; recomp_jump(c, 0x5cfe06u); return;
}
__attribute__((noinline)) void fn_005cfe06(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3bf8u));  /* 005cfe06 FLD float ptr [0xae3bf8] */
    c->eip = 0x5cfe0cu; recomp_jump(c, 0x5cfe14u); return;  /* 005cfe0c JMP 0x5cfe14 */
}
__attribute__((noinline)) void fn_005cfe0e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad9bbcu));  /* 005cfe0e FLD float ptr [0xad9bbc] */
    c->eip = 0x5cfe0eu; recomp_jump(c, 0x5cfe14u); return;
}
__attribute__((noinline)) void fn_005cfe14(X86 *RECOMP_CTX c) {
    {   /* 005cfe14 FSUB float ptr [0xae3bf8] */
        double v_ = (double)rdf32(0xae3bf8u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005cfe1a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32(0xae3c5cu));  /* 005cfe1b FLD float ptr [0xae3c5c] */
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 005cfe21 MOV ECX,dword ptr [ESI + 0x5c] */
    {   /* 005cfe24 FSUB float ptr [0xae3bf8] */
        double v_ = (double)rdf32(0xae3bf8u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005cfe2a FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 005cfe2c FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005cfe32 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cfe35 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfe3a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfe3fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfe3au; recomp_jump(c, 0x5cfe3fu); return;
}
__attribute__((noinline)) void fn_005cfe3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 005cfe3f MOV ECX,dword ptr [ESI + 0x5c] */
    {   /* 005cfe42 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfe44 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfe49 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfe4eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfe49u; recomp_jump(c, 0x5cfe4eu); return;
}
__attribute__((noinline)) void fn_005cfe4e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 005cfe4e MOV ECX,dword ptr [ESI + 0x64] */
    {   /* 005cfe51 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfe56 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfe5b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfe60u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfe5bu; recomp_jump(c, 0x5cfe60u); return;
}
__attribute__((noinline)) void fn_005cfe60(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3cb4u));  /* 005cfe60 FLD float ptr [0xae3cb4] */
    {   /* 005cfe66 FCOMP float ptr [0xad9b88] */
        fcom(c, ST(c, 0), (double)rdf32(0xad9b88u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cfe6c FNSTSW AX */
    {   /* 005cfe6e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cfe71u; recomp_jump(c, 0x5cfe7bu); return; }  /* 005cfe71 JNE 0x5cfe7b */
    c->eip = 0x5cfe71u; recomp_jump(c, 0x5cfe73u); return;
}
__attribute__((noinline)) void fn_005cfe73(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3cb4u));  /* 005cfe73 FLD float ptr [0xae3cb4] */
    c->eip = 0x5cfe79u; recomp_jump(c, 0x5cfe81u); return;  /* 005cfe79 JMP 0x5cfe81 */
}
__attribute__((noinline)) void fn_005cfe7b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad9b88u));  /* 005cfe7b FLD float ptr [0xad9b88] */
    c->eip = 0x5cfe7bu; recomp_jump(c, 0x5cfe81u); return;
}
__attribute__((noinline)) void fn_005cfe81(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3ce4u));  /* 005cfe81 FLD float ptr [0xae3ce4] */
    {   /* 005cfe87 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cfe89 FNSTSW AX */
    fdrop(c);  /* 005cfe8b FSTP ST0 */
    {   /* 005cfe8d TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5cfe90u; recomp_jump(c, 0x5cfe9au); return; }  /* 005cfe90 JP 0x5cfe9a */
    c->eip = 0x5cfe90u; recomp_jump(c, 0x5cfe92u); return;
}
__attribute__((noinline)) void fn_005cfe92(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3ce4u));  /* 005cfe92 FLD float ptr [0xae3ce4] */
    c->eip = 0x5cfe98u; recomp_jump(c, 0x5cfebbu); return;  /* 005cfe98 JMP 0x5cfebb */
}
__attribute__((noinline)) void fn_005cfe9a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3cb4u));  /* 005cfe9a FLD float ptr [0xae3cb4] */
    {   /* 005cfea0 FCOMP float ptr [0xad9b88] */
        fcom(c, ST(c, 0), (double)rdf32(0xad9b88u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cfea6 FNSTSW AX */
    {   /* 005cfea8 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cfeabu; recomp_jump(c, 0x5cfeb5u); return; }  /* 005cfeab JNE 0x5cfeb5 */
    c->eip = 0x5cfeabu; recomp_jump(c, 0x5cfeadu); return;
}
__attribute__((noinline)) void fn_005cfead(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3cb4u));  /* 005cfead FLD float ptr [0xae3cb4] */
    c->eip = 0x5cfeb3u; recomp_jump(c, 0x5cfebbu); return;  /* 005cfeb3 JMP 0x5cfebb */
}
__attribute__((noinline)) void fn_005cfeb5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad9b88u));  /* 005cfeb5 FLD float ptr [0xad9b88] */
    c->eip = 0x5cfeb5u; recomp_jump(c, 0x5cfebbu); return;
}
__attribute__((noinline)) void fn_005cfebb(X86 *RECOMP_CTX c) {
    {   /* 005cfebb FSUB float ptr [0xae3cb4] */
        double v_ = (double)rdf32(0xae3cb4u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005cfec1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32(0xae3ce4u));  /* 005cfec2 FLD float ptr [0xae3ce4] */
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 005cfec8 MOV ECX,dword ptr [ESI + 0x64] */
    {   /* 005cfecb FSUB float ptr [0xae3cb4] */
        double v_ = (double)rdf32(0xae3cb4u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005cfed1 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 005cfed3 FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005cfed9 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cfedc PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfee1 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfee6u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfee1u; recomp_jump(c, 0x5cfee6u); return;
}
__attribute__((noinline)) void fn_005cfee6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x64u));  /* 005cfee6 MOV ECX,dword ptr [ESI + 0x64] */
    {   /* 005cfee9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfeeb PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfef0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cfef5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cfef0u; recomp_jump(c, 0x5cfef5u); return;
}
__attribute__((noinline)) void fn_005cfef5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x6cu));  /* 005cfef5 MOV ECX,dword ptr [ESI + 0x6c] */
    {   /* 005cfef8 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cfefd PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cff02 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cff07u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cff02u; recomp_jump(c, 0x5cff07u); return;
}
__attribute__((noinline)) void fn_005cff07(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c00u));  /* 005cff07 FLD float ptr [0xae3c00] */
    {   /* 005cff0d FCOMP float ptr [0xad9bcc] */
        fcom(c, ST(c, 0), (double)rdf32(0xad9bccu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cff13 FNSTSW AX */
    {   /* 005cff15 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cff18u; recomp_jump(c, 0x5cff22u); return; }  /* 005cff18 JNE 0x5cff22 */
    c->eip = 0x5cff18u; recomp_jump(c, 0x5cff1au); return;
}
__attribute__((noinline)) void fn_005cff1a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c00u));  /* 005cff1a FLD float ptr [0xae3c00] */
    c->eip = 0x5cff20u; recomp_jump(c, 0x5cff28u); return;  /* 005cff20 JMP 0x5cff28 */
}
__attribute__((noinline)) void fn_005cff22(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad9bccu));  /* 005cff22 FLD float ptr [0xad9bcc] */
    c->eip = 0x5cff22u; recomp_jump(c, 0x5cff28u); return;
}
__attribute__((noinline)) void fn_005cff28(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3ca4u));  /* 005cff28 FLD float ptr [0xae3ca4] */
    {   /* 005cff2e FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cff30 FNSTSW AX */
    fdrop(c);  /* 005cff32 FSTP ST0 */
    {   /* 005cff34 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5cff37u; recomp_jump(c, 0x5cff41u); return; }  /* 005cff37 JP 0x5cff41 */
    c->eip = 0x5cff37u; recomp_jump(c, 0x5cff39u); return;
}
__attribute__((noinline)) void fn_005cff39(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3ca4u));  /* 005cff39 FLD float ptr [0xae3ca4] */
    c->eip = 0x5cff3fu; recomp_jump(c, 0x5cff62u); return;  /* 005cff3f JMP 0x5cff62 */
}
__attribute__((noinline)) void fn_005cff41(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c00u));  /* 005cff41 FLD float ptr [0xae3c00] */
    {   /* 005cff47 FCOMP float ptr [0xad9bcc] */
        fcom(c, ST(c, 0), (double)rdf32(0xad9bccu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cff4d FNSTSW AX */
    {   /* 005cff4f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cff52u; recomp_jump(c, 0x5cff5cu); return; }  /* 005cff52 JNE 0x5cff5c */
    c->eip = 0x5cff52u; recomp_jump(c, 0x5cff54u); return;
}
__attribute__((noinline)) void fn_005cff54(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c00u));  /* 005cff54 FLD float ptr [0xae3c00] */
    c->eip = 0x5cff5au; recomp_jump(c, 0x5cff62u); return;  /* 005cff5a JMP 0x5cff62 */
}
__attribute__((noinline)) void fn_005cff5c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad9bccu));  /* 005cff5c FLD float ptr [0xad9bcc] */
    c->eip = 0x5cff5cu; recomp_jump(c, 0x5cff62u); return;
}
__attribute__((noinline)) void fn_005cff62(X86 *RECOMP_CTX c) {
    {   /* 005cff62 FSUB float ptr [0xae3c00] */
        double v_ = (double)rdf32(0xae3c00u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005cff68 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32(0xae3ca4u));  /* 005cff69 FLD float ptr [0xae3ca4] */
    c->r[1] = rd32((c->r[6] + 0x6cu));  /* 005cff6f MOV ECX,dword ptr [ESI + 0x6c] */
    {   /* 005cff72 FSUB float ptr [0xae3c00] */
        double v_ = (double)rdf32(0xae3c00u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005cff78 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 005cff7a FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005cff80 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005cff83 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cff88 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cff8du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cff88u; recomp_jump(c, 0x5cff8du); return;
}
__attribute__((noinline)) void fn_005cff8d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x6cu));  /* 005cff8d MOV ECX,dword ptr [ESI + 0x6c] */
    {   /* 005cff90 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cff92 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cff97 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cff9cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cff97u; recomp_jump(c, 0x5cff9cu); return;
}
__attribute__((noinline)) void fn_005cff9c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x7cu));  /* 005cff9c MOV ECX,dword ptr [ESI + 0x7c] */
    {   /* 005cff9f PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cffa4 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005cffa9 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5cffaeu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5cffa9u; recomp_jump(c, 0x5cffaeu); return;
}
__attribute__((noinline)) void fn_005cffae(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa28ec0u));  /* 005cffae FLD float ptr [0xa28ec0] */
    {   /* 005cffb4 FCOMP float ptr [0xadb5e4] */
        fcom(c, ST(c, 0), (double)rdf32(0xadb5e4u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cffba FNSTSW AX */
    {   /* 005cffbc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5cffbfu; recomp_jump(c, 0x5cfff3u); return; }  /* 005cffbf JE 0x5cfff3 */
    c->eip = 0x5cffbfu; recomp_jump(c, 0x5cffc1u); return;
}
__attribute__((noinline)) void fn_005cffc1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadb5e4u));  /* 005cffc1 FLD float ptr [0xadb5e4] */
    fpush(c, (double)rdf32(0xa2a500u));  /* 005cffc7 FLD float ptr [0xa2a500] */
    {   /* 005cffcd FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cffcf FNSTSW AX */
    fdrop(c);  /* 005cffd1 FSTP ST0 */
    {   /* 005cffd3 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5cffd6u; recomp_jump(c, 0x5cffe0u); return; }  /* 005cffd6 JP 0x5cffe0 */
    c->eip = 0x5cffd6u; recomp_jump(c, 0x5cffd8u); return;
}
__attribute__((noinline)) void fn_005cffd8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa2a500u));  /* 005cffd8 FLD float ptr [0xa2a500] */
    c->eip = 0x5cffdeu; recomp_jump(c, 0x5d0001u); return;  /* 005cffde JMP 0x5d0001 */
}
__attribute__((noinline)) void fn_005cffe0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa28ec0u));  /* 005cffe0 FLD float ptr [0xa28ec0] */
    {   /* 005cffe6 FCOMP float ptr [0xadb5e4] */
        fcom(c, ST(c, 0), (double)rdf32(0xadb5e4u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005cffec FNSTSW AX */
    {   /* 005cffee TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5cfff1u; recomp_jump(c, 0x5cfffbu); return; }  /* 005cfff1 JNE 0x5cfffb */
    c->eip = 0x5cfff1u; recomp_jump(c, 0x5cfff3u); return;
}
__attribute__((noinline)) void fn_005cfff3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa28ec0u));  /* 005cfff3 FLD float ptr [0xa28ec0] */
    c->eip = 0x5cfff9u; recomp_jump(c, 0x5d0001u); return;  /* 005cfff9 JMP 0x5d0001 */
}
__attribute__((noinline)) void fn_005cfffb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadb5e4u));  /* 005cfffb FLD float ptr [0xadb5e4] */
    c->eip = 0x5cfffbu; recomp_jump(c, 0x5d0001u); return;
}
bool unit_005ce445(X86* c, uint32_t va) {
    switch (va) {
    case 0x5ce445: fn_005ce445(c); return true;
    case 0x5ce455: fn_005ce455(c); return true;
    case 0x5ce46e: fn_005ce46e(c); return true;
    case 0x5ce47b: fn_005ce47b(c); return true;
    case 0x5ce494: fn_005ce494(c); return true;
    case 0x5ce4a4: fn_005ce4a4(c); return true;
    case 0x5ce4bd: fn_005ce4bd(c); return true;
    case 0x5ce4ca: fn_005ce4ca(c); return true;
    case 0x5ce4e3: fn_005ce4e3(c); return true;
    case 0x5ce4f3: fn_005ce4f3(c); return true;
    case 0x5ce50c: fn_005ce50c(c); return true;
    case 0x5ce519: fn_005ce519(c); return true;
    case 0x5ce532: fn_005ce532(c); return true;
    case 0x5ce540: fn_005ce540(c); return true;
    case 0x5ce54c: fn_005ce54c(c); return true;
    case 0x5ce556: fn_005ce556(c); return true;
    case 0x5ce565: fn_005ce565(c); return true;
    case 0x5ce571: fn_005ce571(c); return true;
    case 0x5ce581: fn_005ce581(c); return true;
    case 0x5ce590: fn_005ce590(c); return true;
    case 0x5ce5a8: fn_005ce5a8(c); return true;
    case 0x5ce5b4: fn_005ce5b4(c); return true;
    case 0x5ce5cc: fn_005ce5cc(c); return true;
    case 0x5ce5d7: fn_005ce5d7(c); return true;
    case 0x5ce5db: fn_005ce5db(c); return true;
    case 0x5ce5e7: fn_005ce5e7(c); return true;
    case 0x5ce5ee: fn_005ce5ee(c); return true;
    case 0x5ce5f2: fn_005ce5f2(c); return true;
    case 0x5ce601: fn_005ce601(c); return true;
    case 0x5ce606: fn_005ce606(c); return true;
    case 0x5ce61a: fn_005ce61a(c); return true;
    case 0x5ce627: fn_005ce627(c); return true;
    case 0x5ce640: fn_005ce640(c); return true;
    case 0x5ce64e: fn_005ce64e(c); return true;
    case 0x5ce660: fn_005ce660(c); return true;
    case 0x5ce668: fn_005ce668(c); return true;
    case 0x5ce678: fn_005ce678(c); return true;
    case 0x5ce67c: fn_005ce67c(c); return true;
    case 0x5ce688: fn_005ce688(c); return true;
    case 0x5ce68f: fn_005ce68f(c); return true;
    case 0x5ce693: fn_005ce693(c); return true;
    case 0x5ce694: fn_005ce694(c); return true;
    case 0x5ce69a: fn_005ce69a(c); return true;
    case 0x5ce6b3: fn_005ce6b3(c); return true;
    case 0x5ce6b7: fn_005ce6b7(c); return true;
    case 0x5ce6b8: fn_005ce6b8(c); return true;
    case 0x5ce6c7: fn_005ce6c7(c); return true;
    case 0x5ce6db: fn_005ce6db(c); return true;
    case 0x5ce6f4: fn_005ce6f4(c); return true;
    case 0x5ce705: fn_005ce705(c); return true;
    case 0x5ce70f: fn_005ce70f(c); return true;
    case 0x5ce717: fn_005ce717(c); return true;
    case 0x5ce724: fn_005ce724(c); return true;
    case 0x5ce741: fn_005ce741(c); return true;
    case 0x5ce753: fn_005ce753(c); return true;
    case 0x5ce762: fn_005ce762(c); return true;
    case 0x5ce776: fn_005ce776(c); return true;
    case 0x5ce78f: fn_005ce78f(c); return true;
    case 0x5ce7a0: fn_005ce7a0(c); return true;
    case 0x5ce7aa: fn_005ce7aa(c); return true;
    case 0x5ce7b2: fn_005ce7b2(c); return true;
    case 0x5ce7bf: fn_005ce7bf(c); return true;
    case 0x5ce7dc: fn_005ce7dc(c); return true;
    case 0x5ce7ee: fn_005ce7ee(c); return true;
    case 0x5ce7fd: fn_005ce7fd(c); return true;
    case 0x5ce811: fn_005ce811(c); return true;
    case 0x5ce82a: fn_005ce82a(c); return true;
    case 0x5ce83b: fn_005ce83b(c); return true;
    case 0x5ce845: fn_005ce845(c); return true;
    case 0x5ce84d: fn_005ce84d(c); return true;
    case 0x5ce85a: fn_005ce85a(c); return true;
    case 0x5ce877: fn_005ce877(c); return true;
    case 0x5ce889: fn_005ce889(c); return true;
    case 0x5ce899: fn_005ce899(c); return true;
    case 0x5ce8b2: fn_005ce8b2(c); return true;
    case 0x5ce8bf: fn_005ce8bf(c); return true;
    case 0x5ce8d8: fn_005ce8d8(c); return true;
    case 0x5ce8e8: fn_005ce8e8(c); return true;
    case 0x5ce901: fn_005ce901(c); return true;
    case 0x5ce90e: fn_005ce90e(c); return true;
    case 0x5ce927: fn_005ce927(c); return true;
    case 0x5ce937: fn_005ce937(c); return true;
    case 0x5ce950: fn_005ce950(c); return true;
    case 0x5ce95d: fn_005ce95d(c); return true;
    case 0x5ce976: fn_005ce976(c); return true;
    case 0x5ce986: fn_005ce986(c); return true;
    case 0x5ce99f: fn_005ce99f(c); return true;
    case 0x5ce9ac: fn_005ce9ac(c); return true;
    case 0x5ce9c5: fn_005ce9c5(c); return true;
    case 0x5ce9d5: fn_005ce9d5(c); return true;
    case 0x5ce9ee: fn_005ce9ee(c); return true;
    case 0x5ce9fb: fn_005ce9fb(c); return true;
    case 0x5cea14: fn_005cea14(c); return true;
    case 0x5cea24: fn_005cea24(c); return true;
    case 0x5cea3d: fn_005cea3d(c); return true;
    case 0x5cea4a: fn_005cea4a(c); return true;
    case 0x5cea63: fn_005cea63(c); return true;
    case 0x5cea73: fn_005cea73(c); return true;
    case 0x5cea8c: fn_005cea8c(c); return true;
    case 0x5cea99: fn_005cea99(c); return true;
    case 0x5ceab2: fn_005ceab2(c); return true;
    case 0x5ceac2: fn_005ceac2(c); return true;
    case 0x5ceadb: fn_005ceadb(c); return true;
    case 0x5ceae8: fn_005ceae8(c); return true;
    case 0x5ceb01: fn_005ceb01(c); return true;
    case 0x5ceb10: fn_005ceb10(c); return true;
    case 0x5ceb1c: fn_005ceb1c(c); return true;
    case 0x5ceb26: fn_005ceb26(c); return true;
    case 0x5ceb35: fn_005ceb35(c); return true;
    case 0x5ceb41: fn_005ceb41(c); return true;
    case 0x5ceb51: fn_005ceb51(c); return true;
    case 0x5ceb60: fn_005ceb60(c); return true;
    case 0x5ceb78: fn_005ceb78(c); return true;
    case 0x5ceb84: fn_005ceb84(c); return true;
    case 0x5ceb9c: fn_005ceb9c(c); return true;
    case 0x5ceba7: fn_005ceba7(c); return true;
    case 0x5cebab: fn_005cebab(c); return true;
    case 0x5cebb7: fn_005cebb7(c); return true;
    case 0x5cebbe: fn_005cebbe(c); return true;
    case 0x5cebc2: fn_005cebc2(c); return true;
    case 0x5cebd1: fn_005cebd1(c); return true;
    case 0x5cebd6: fn_005cebd6(c); return true;
    case 0x5cebea: fn_005cebea(c); return true;
    case 0x5cebf7: fn_005cebf7(c); return true;
    case 0x5cebfe: fn_005cebfe(c); return true;
    case 0x5cec05: fn_005cec05(c); return true;
    case 0x5cec20: fn_005cec20(c); return true;
    case 0x5cec2b: fn_005cec2b(c); return true;
    case 0x5cec32: fn_005cec32(c); return true;
    case 0x5cec3a: fn_005cec3a(c); return true;
    case 0x5cec45: fn_005cec45(c); return true;
    case 0x5cec4f: fn_005cec4f(c); return true;
    case 0x5cec60: fn_005cec60(c); return true;
    case 0x5cec69: fn_005cec69(c); return true;
    case 0x5cec73: fn_005cec73(c); return true;
    case 0x5cec7a: fn_005cec7a(c); return true;
    case 0x5cec85: fn_005cec85(c); return true;
    case 0x5cec9b: fn_005cec9b(c); return true;
    case 0x5ceca6: fn_005ceca6(c); return true;
    case 0x5cecba: fn_005cecba(c); return true;
    case 0x5cecc6: fn_005cecc6(c); return true;
    case 0x5ceccf: fn_005ceccf(c); return true;
    case 0x5cecd8: fn_005cecd8(c); return true;
    case 0x5cece4: fn_005cece4(c); return true;
    case 0x5cecf3: fn_005cecf3(c); return true;
    case 0x5cecff: fn_005cecff(c); return true;
    case 0x5ced0e: fn_005ced0e(c); return true;
    case 0x5ced1f: fn_005ced1f(c); return true;
    case 0x5ced30: fn_005ced30(c); return true;
    case 0x5ced41: fn_005ced41(c); return true;
    case 0x5ced50: fn_005ced50(c); return true;
    case 0x5ced55: fn_005ced55(c); return true;
    case 0x5ced5d: fn_005ced5d(c); return true;
    case 0x5ced69: fn_005ced69(c); return true;
    case 0x5ced71: fn_005ced71(c); return true;
    case 0x5ced7a: fn_005ced7a(c); return true;
    case 0x5ced83: fn_005ced83(c); return true;
    case 0x5ced8b: fn_005ced8b(c); return true;
    case 0x5ced95: fn_005ced95(c); return true;
    case 0x5ceda0: fn_005ceda0(c); return true;
    case 0x5ceda7: fn_005ceda7(c); return true;
    case 0x5cedaf: fn_005cedaf(c); return true;
    case 0x5cedc0: fn_005cedc0(c); return true;
    case 0x5cedcb: fn_005cedcb(c); return true;
    case 0x5cedd4: fn_005cedd4(c); return true;
    case 0x5ceddc: fn_005ceddc(c); return true;
    case 0x5cede2: fn_005cede2(c); return true;
    case 0x5cedf3: fn_005cedf3(c); return true;
    case 0x5cedfc: fn_005cedfc(c); return true;
    case 0x5cedfd: fn_005cedfd(c); return true;
    case 0x5cee00: fn_005cee00(c); return true;
    case 0x5cee0e: fn_005cee0e(c); return true;
    case 0x5cee12: fn_005cee12(c); return true;
    case 0x5cee19: fn_005cee19(c); return true;
    case 0x5cee20: fn_005cee20(c); return true;
    case 0x5cee2e: fn_005cee2e(c); return true;
    case 0x5cee40: fn_005cee40(c); return true;
    case 0x5cee4e: fn_005cee4e(c); return true;
    case 0x5cee52: fn_005cee52(c); return true;
    case 0x5cee5e: fn_005cee5e(c); return true;
    case 0x5cee65: fn_005cee65(c); return true;
    case 0x5cee73: fn_005cee73(c); return true;
    case 0x5cee7a: fn_005cee7a(c); return true;
    case 0x5cee90: fn_005cee90(c); return true;
    case 0x5cee98: fn_005cee98(c); return true;
    case 0x5cee9d: fn_005cee9d(c); return true;
    case 0x5ceea0: fn_005ceea0(c); return true;
    case 0x5ceea5: fn_005ceea5(c); return true;
    case 0x5ceea8: fn_005ceea8(c); return true;
    case 0x5ceeab: fn_005ceeab(c); return true;
    case 0x5ceeb0: fn_005ceeb0(c); return true;
    case 0x5ceeb3: fn_005ceeb3(c); return true;
    case 0x5ceebd: fn_005ceebd(c); return true;
    case 0x5ceec8: fn_005ceec8(c); return true;
    case 0x5ceecd: fn_005ceecd(c); return true;
    case 0x5ceed0: fn_005ceed0(c); return true;
    case 0x5ceed8: fn_005ceed8(c); return true;
    case 0x5cef10: fn_005cef10(c); return true;
    case 0x5cef20: fn_005cef20(c); return true;
    case 0x5cef30: fn_005cef30(c); return true;
    case 0x5cef3b: fn_005cef3b(c); return true;
    case 0x5cef44: fn_005cef44(c); return true;
    case 0x5cef4c: fn_005cef4c(c); return true;
    case 0x5cef52: fn_005cef52(c); return true;
    case 0x5cef63: fn_005cef63(c); return true;
    case 0x5cef6a: fn_005cef6a(c); return true;
    case 0x5cef77: fn_005cef77(c); return true;
    case 0x5cef81: fn_005cef81(c); return true;
    case 0x5cef8a: fn_005cef8a(c); return true;
    case 0x5cef91: fn_005cef91(c); return true;
    case 0x5cef9c: fn_005cef9c(c); return true;
    case 0x5cefad: fn_005cefad(c); return true;
    case 0x5cefbd: fn_005cefbd(c); return true;
    case 0x5cefbe: fn_005cefbe(c); return true;
    case 0x5cefc0: fn_005cefc0(c); return true;
    case 0x5cefca: fn_005cefca(c); return true;
    case 0x5cefd1: fn_005cefd1(c); return true;
    case 0x5cefdb: fn_005cefdb(c); return true;
    case 0x5cefe5: fn_005cefe5(c); return true;
    case 0x5cefef: fn_005cefef(c); return true;
    case 0x5ceff9: fn_005ceff9(c); return true;
    case 0x5cf003: fn_005cf003(c); return true;
    case 0x5cf00d: fn_005cf00d(c); return true;
    case 0x5cf017: fn_005cf017(c); return true;
    case 0x5cf021: fn_005cf021(c); return true;
    case 0x5cf02b: fn_005cf02b(c); return true;
    case 0x5cf035: fn_005cf035(c); return true;
    case 0x5cf03c: fn_005cf03c(c); return true;
    case 0x5cf070: fn_005cf070(c); return true;
    case 0x5cf07a: fn_005cf07a(c); return true;
    case 0x5cf085: fn_005cf085(c); return true;
    case 0x5cf08c: fn_005cf08c(c); return true;
    case 0x5cf094: fn_005cf094(c); return true;
    case 0x5cf0a9: fn_005cf0a9(c); return true;
    case 0x5cf0b6: fn_005cf0b6(c); return true;
    case 0x5cf0bf: fn_005cf0bf(c); return true;
    case 0x5cf0ca: fn_005cf0ca(c); return true;
    case 0x5cf0cf: fn_005cf0cf(c); return true;
    case 0x5cf0de: fn_005cf0de(c); return true;
    case 0x5cf0ec: fn_005cf0ec(c); return true;
    case 0x5cf100: fn_005cf100(c); return true;
    case 0x5cf105: fn_005cf105(c); return true;
    case 0x5cf109: fn_005cf109(c); return true;
    case 0x5cf121: fn_005cf121(c); return true;
    case 0x5cf128: fn_005cf128(c); return true;
    case 0x5cf12d: fn_005cf12d(c); return true;
    case 0x5cf134: fn_005cf134(c); return true;
    case 0x5cf13c: fn_005cf13c(c); return true;
    case 0x5cf13d: fn_005cf13d(c); return true;
    case 0x5cf140: fn_005cf140(c); return true;
    case 0x5cf148: fn_005cf148(c); return true;
    case 0x5cf14f: fn_005cf14f(c); return true;
    case 0x5cf155: fn_005cf155(c); return true;
    case 0x5cf158: fn_005cf158(c); return true;
    case 0x5cf160: fn_005cf160(c); return true;
    case 0x5cf17c: fn_005cf17c(c); return true;
    case 0x5cf183: fn_005cf183(c); return true;
    case 0x5cf18b: fn_005cf18b(c); return true;
    case 0x5cf196: fn_005cf196(c); return true;
    case 0x5cf1a0: fn_005cf1a0(c); return true;
    case 0x5cf1b1: fn_005cf1b1(c); return true;
    case 0x5cf1ba: fn_005cf1ba(c); return true;
    case 0x5cf1c8: fn_005cf1c8(c); return true;
    case 0x5cf1cf: fn_005cf1cf(c); return true;
    case 0x5cf1da: fn_005cf1da(c); return true;
    case 0x5cf1ee: fn_005cf1ee(c); return true;
    case 0x5cf1f9: fn_005cf1f9(c); return true;
    case 0x5cf20d: fn_005cf20d(c); return true;
    case 0x5cf21e: fn_005cf21e(c); return true;
    case 0x5cf22d: fn_005cf22d(c); return true;
    case 0x5cf239: fn_005cf239(c); return true;
    case 0x5cf248: fn_005cf248(c); return true;
    case 0x5cf259: fn_005cf259(c); return true;
    case 0x5cf26e: fn_005cf26e(c); return true;
    case 0x5cf278: fn_005cf278(c); return true;
    case 0x5cf280: fn_005cf280(c); return true;
    case 0x5cf28f: fn_005cf28f(c); return true;
    case 0x5cf29b: fn_005cf29b(c); return true;
    case 0x5cf2a5: fn_005cf2a5(c); return true;
    case 0x5cf2bb: fn_005cf2bb(c); return true;
    case 0x5cf2c5: fn_005cf2c5(c); return true;
    case 0x5cf2d2: fn_005cf2d2(c); return true;
    case 0x5cf2dd: fn_005cf2dd(c); return true;
    case 0x5cf2eb: fn_005cf2eb(c); return true;
    case 0x5cf2f0: fn_005cf2f0(c); return true;
    case 0x5cf302: fn_005cf302(c); return true;
    case 0x5cf30b: fn_005cf30b(c); return true;
    case 0x5cf311: fn_005cf311(c); return true;
    case 0x5cf331: fn_005cf331(c); return true;
    case 0x5cf347: fn_005cf347(c); return true;
    case 0x5cf358: fn_005cf358(c); return true;
    case 0x5cf363: fn_005cf363(c); return true;
    case 0x5cf379: fn_005cf379(c); return true;
    case 0x5cf385: fn_005cf385(c); return true;
    case 0x5cf395: fn_005cf395(c); return true;
    case 0x5cf3aa: fn_005cf3aa(c); return true;
    case 0x5cf3b8: fn_005cf3b8(c); return true;
    case 0x5cf3c8: fn_005cf3c8(c); return true;
    case 0x5cf3dd: fn_005cf3dd(c); return true;
    case 0x5cf3ee: fn_005cf3ee(c); return true;
    case 0x5cf3fe: fn_005cf3fe(c); return true;
    case 0x5cf413: fn_005cf413(c); return true;
    case 0x5cf425: fn_005cf425(c); return true;
    case 0x5cf42b: fn_005cf42b(c); return true;
    case 0x5cf43c: fn_005cf43c(c); return true;
    case 0x5cf44c: fn_005cf44c(c); return true;
    case 0x5cf461: fn_005cf461(c); return true;
    case 0x5cf482: fn_005cf482(c); return true;
    case 0x5cf492: fn_005cf492(c); return true;
    case 0x5cf4a7: fn_005cf4a7(c); return true;
    case 0x5cf4ba: fn_005cf4ba(c); return true;
    case 0x5cf4ca: fn_005cf4ca(c); return true;
    case 0x5cf4df: fn_005cf4df(c); return true;
    case 0x5cf4f1: fn_005cf4f1(c); return true;
    case 0x5cf4f6: fn_005cf4f6(c); return true;
    case 0x5cf504: fn_005cf504(c); return true;
    case 0x5cf519: fn_005cf519(c); return true;
    case 0x5cf51e: fn_005cf51e(c); return true;
    case 0x5cf525: fn_005cf525(c); return true;
    case 0x5cf539: fn_005cf539(c); return true;
    case 0x5cf53e: fn_005cf53e(c); return true;
    case 0x5cf54c: fn_005cf54c(c); return true;
    case 0x5cf55e: fn_005cf55e(c); return true;
    case 0x5cf570: fn_005cf570(c); return true;
    case 0x5cf57b: fn_005cf57b(c); return true;
    case 0x5cf589: fn_005cf589(c); return true;
    case 0x5cf592: fn_005cf592(c); return true;
    case 0x5cf5b2: fn_005cf5b2(c); return true;
    case 0x5cf5c4: fn_005cf5c4(c); return true;
    case 0x5cf5cb: fn_005cf5cb(c); return true;
    case 0x5cf5d2: fn_005cf5d2(c); return true;
    case 0x5cf5da: fn_005cf5da(c); return true;
    case 0x5cf5ea: fn_005cf5ea(c); return true;
    case 0x5cf600: fn_005cf600(c); return true;
    case 0x5cf608: fn_005cf608(c); return true;
    case 0x5cf630: fn_005cf630(c); return true;
    case 0x5cf640: fn_005cf640(c); return true;
    case 0x5cf650: fn_005cf650(c); return true;
    case 0x5cf65b: fn_005cf65b(c); return true;
    case 0x5cf664: fn_005cf664(c); return true;
    case 0x5cf66c: fn_005cf66c(c); return true;
    case 0x5cf672: fn_005cf672(c); return true;
    case 0x5cf683: fn_005cf683(c); return true;
    case 0x5cf68c: fn_005cf68c(c); return true;
    case 0x5cf68d: fn_005cf68d(c); return true;
    case 0x5cf690: fn_005cf690(c); return true;
    case 0x5cf699: fn_005cf699(c); return true;
    case 0x5cf6a3: fn_005cf6a3(c); return true;
    case 0x5cf6a8: fn_005cf6a8(c); return true;
    case 0x5cf6b2: fn_005cf6b2(c); return true;
    case 0x5cf6b7: fn_005cf6b7(c); return true;
    case 0x5cf6c1: fn_005cf6c1(c); return true;
    case 0x5cf6c6: fn_005cf6c6(c); return true;
    case 0x5cf6d0: fn_005cf6d0(c); return true;
    case 0x5cf6d5: fn_005cf6d5(c); return true;
    case 0x5cf6df: fn_005cf6df(c); return true;
    case 0x5cf6e4: fn_005cf6e4(c); return true;
    case 0x5cf6ee: fn_005cf6ee(c); return true;
    case 0x5cf6f3: fn_005cf6f3(c); return true;
    case 0x5cf6fd: fn_005cf6fd(c); return true;
    case 0x5cf702: fn_005cf702(c); return true;
    case 0x5cf709: fn_005cf709(c); return true;
    case 0x5cf710: fn_005cf710(c); return true;
    case 0x5cf720: fn_005cf720(c); return true;
    case 0x5cf72a: fn_005cf72a(c); return true;
    case 0x5cf733: fn_005cf733(c); return true;
    case 0x5cf73b: fn_005cf73b(c); return true;
    case 0x5cf741: fn_005cf741(c); return true;
    case 0x5cf752: fn_005cf752(c); return true;
    case 0x5cf759: fn_005cf759(c); return true;
    case 0x5cf75a: fn_005cf75a(c); return true;
    case 0x5cf772: fn_005cf772(c); return true;
    case 0x5cf77a: fn_005cf77a(c); return true;
    case 0x5cf780: fn_005cf780(c); return true;
    case 0x5cf787: fn_005cf787(c); return true;
    case 0x5cf79f: fn_005cf79f(c); return true;
    case 0x5cf7b0: fn_005cf7b0(c); return true;
    case 0x5cf7b7: fn_005cf7b7(c); return true;
    case 0x5cf7cf: fn_005cf7cf(c); return true;
    case 0x5cf7e0: fn_005cf7e0(c); return true;
    case 0x5cf7e8: fn_005cf7e8(c); return true;
    case 0x5cf7ef: fn_005cf7ef(c); return true;
    case 0x5cf7f5: fn_005cf7f5(c); return true;
    case 0x5cf7f8: fn_005cf7f8(c); return true;
    case 0x5cf800: fn_005cf800(c); return true;
    case 0x5cf80d: fn_005cf80d(c); return true;
    case 0x5cf818: fn_005cf818(c); return true;
    case 0x5cf81f: fn_005cf81f(c); return true;
    case 0x5cf827: fn_005cf827(c); return true;
    case 0x5cf83b: fn_005cf83b(c); return true;
    case 0x5cf846: fn_005cf846(c); return true;
    case 0x5cf850: fn_005cf850(c); return true;
    case 0x5cf855: fn_005cf855(c); return true;
    case 0x5cf85a: fn_005cf85a(c); return true;
    case 0x5cf863: fn_005cf863(c); return true;
    case 0x5cf86a: fn_005cf86a(c); return true;
    case 0x5cf87b: fn_005cf87b(c); return true;
    case 0x5cf87f: fn_005cf87f(c); return true;
    case 0x5cf890: fn_005cf890(c); return true;
    case 0x5cf894: fn_005cf894(c); return true;
    case 0x5cf8a5: fn_005cf8a5(c); return true;
    case 0x5cf8a9: fn_005cf8a9(c); return true;
    case 0x5cf8ba: fn_005cf8ba(c); return true;
    case 0x5cf8be: fn_005cf8be(c); return true;
    case 0x5cf8cf: fn_005cf8cf(c); return true;
    case 0x5cfa30: fn_005cfa30(c); return true;
    case 0x5cfa38: fn_005cfa38(c); return true;
    case 0x5cfa3d: fn_005cfa3d(c); return true;
    case 0x5cfa43: fn_005cfa43(c); return true;
    case 0x5cfa48: fn_005cfa48(c); return true;
    case 0x5cfa4d: fn_005cfa4d(c); return true;
    case 0x5cfa5a: fn_005cfa5a(c); return true;
    case 0x5cfa64: fn_005cfa64(c); return true;
    case 0x5cfa70: fn_005cfa70(c); return true;
    case 0x5cfa7c: fn_005cfa7c(c); return true;
    case 0x5cfa81: fn_005cfa81(c); return true;
    case 0x5cfa87: fn_005cfa87(c); return true;
    case 0x5cfa8c: fn_005cfa8c(c); return true;
    case 0x5cfa91: fn_005cfa91(c); return true;
    case 0x5cfa96: fn_005cfa96(c); return true;
    case 0x5cfa9b: fn_005cfa9b(c); return true;
    case 0x5cfaa0: fn_005cfaa0(c); return true;
    case 0x5cfaa5: fn_005cfaa5(c); return true;
    case 0x5cfaaa: fn_005cfaaa(c); return true;
    case 0x5cfaaf: fn_005cfaaf(c); return true;
    case 0x5cfab4: fn_005cfab4(c); return true;
    case 0x5cfab8: fn_005cfab8(c); return true;
    case 0x5cfac1: fn_005cfac1(c); return true;
    case 0x5cfac3: fn_005cfac3(c); return true;
    case 0x5cfac8: fn_005cfac8(c); return true;
    case 0x5cfad0: fn_005cfad0(c); return true;
    case 0x5cfada: fn_005cfada(c); return true;
    case 0x5cfae8: fn_005cfae8(c); return true;
    case 0x5cfaed: fn_005cfaed(c); return true;
    case 0x5cfaf6: fn_005cfaf6(c); return true;
    case 0x5cfb08: fn_005cfb08(c); return true;
    case 0x5cfb1b: fn_005cfb1b(c); return true;
    case 0x5cfb33: fn_005cfb33(c); return true;
    case 0x5cfb39: fn_005cfb39(c); return true;
    case 0x5cfb3e: fn_005cfb3e(c); return true;
    case 0x5cfb4c: fn_005cfb4c(c); return true;
    case 0x5cfb5f: fn_005cfb5f(c); return true;
    case 0x5cfb77: fn_005cfb77(c); return true;
    case 0x5cfb7b: fn_005cfb7b(c); return true;
    case 0x5cfb90: fn_005cfb90(c); return true;
    case 0x5cfb99: fn_005cfb99(c); return true;
    case 0x5cfbb1: fn_005cfbb1(c); return true;
    case 0x5cfbbf: fn_005cfbbf(c); return true;
    case 0x5cfbc0: fn_005cfbc0(c); return true;
    case 0x5cfbd0: fn_005cfbd0(c); return true;
    case 0x5cfbdd: fn_005cfbdd(c); return true;
    case 0x5cfbe5: fn_005cfbe5(c); return true;
    case 0x5cfc15: fn_005cfc15(c); return true;
    case 0x5cfc24: fn_005cfc24(c); return true;
    case 0x5cfc30: fn_005cfc30(c); return true;
    case 0x5cfc3a: fn_005cfc3a(c); return true;
    case 0x5cfc41: fn_005cfc41(c); return true;
    case 0x5cfc48: fn_005cfc48(c); return true;
    case 0x5cfc4c: fn_005cfc4c(c); return true;
    case 0x5cfc53: fn_005cfc53(c); return true;
    case 0x5cfc60: fn_005cfc60(c); return true;
    case 0x5cfc74: fn_005cfc74(c); return true;
    case 0x5cfc78: fn_005cfc78(c); return true;
    case 0x5cfc7a: fn_005cfc7a(c); return true;
    case 0x5cfc88: fn_005cfc88(c); return true;
    case 0x5cfc99: fn_005cfc99(c); return true;
    case 0x5cfc9d: fn_005cfc9d(c); return true;
    case 0x5cfc9f: fn_005cfc9f(c); return true;
    case 0x5cfcb0: fn_005cfcb0(c); return true;
    case 0x5cfcc1: fn_005cfcc1(c); return true;
    case 0x5cfcc5: fn_005cfcc5(c); return true;
    case 0x5cfcc7: fn_005cfcc7(c); return true;
    case 0x5cfcd8: fn_005cfcd8(c); return true;
    case 0x5cfce9: fn_005cfce9(c); return true;
    case 0x5cfced: fn_005cfced(c); return true;
    case 0x5cfcef: fn_005cfcef(c); return true;
    case 0x5cfd00: fn_005cfd00(c); return true;
    case 0x5cfd12: fn_005cfd12(c); return true;
    case 0x5cfd25: fn_005cfd25(c); return true;
    case 0x5cfd2d: fn_005cfd2d(c); return true;
    case 0x5cfd33: fn_005cfd33(c); return true;
    case 0x5cfd44: fn_005cfd44(c); return true;
    case 0x5cfd4c: fn_005cfd4c(c); return true;
    case 0x5cfd5f: fn_005cfd5f(c); return true;
    case 0x5cfd67: fn_005cfd67(c); return true;
    case 0x5cfd6d: fn_005cfd6d(c); return true;
    case 0x5cfd98: fn_005cfd98(c); return true;
    case 0x5cfda7: fn_005cfda7(c); return true;
    case 0x5cfdb9: fn_005cfdb9(c); return true;
    case 0x5cfdcc: fn_005cfdcc(c); return true;
    case 0x5cfdd4: fn_005cfdd4(c); return true;
    case 0x5cfdda: fn_005cfdda(c); return true;
    case 0x5cfdeb: fn_005cfdeb(c); return true;
    case 0x5cfdf3: fn_005cfdf3(c); return true;
    case 0x5cfe06: fn_005cfe06(c); return true;
    case 0x5cfe0e: fn_005cfe0e(c); return true;
    case 0x5cfe14: fn_005cfe14(c); return true;
    case 0x5cfe3f: fn_005cfe3f(c); return true;
    case 0x5cfe4e: fn_005cfe4e(c); return true;
    case 0x5cfe60: fn_005cfe60(c); return true;
    case 0x5cfe73: fn_005cfe73(c); return true;
    case 0x5cfe7b: fn_005cfe7b(c); return true;
    case 0x5cfe81: fn_005cfe81(c); return true;
    case 0x5cfe92: fn_005cfe92(c); return true;
    case 0x5cfe9a: fn_005cfe9a(c); return true;
    case 0x5cfead: fn_005cfead(c); return true;
    case 0x5cfeb5: fn_005cfeb5(c); return true;
    case 0x5cfebb: fn_005cfebb(c); return true;
    case 0x5cfee6: fn_005cfee6(c); return true;
    case 0x5cfef5: fn_005cfef5(c); return true;
    case 0x5cff07: fn_005cff07(c); return true;
    case 0x5cff1a: fn_005cff1a(c); return true;
    case 0x5cff22: fn_005cff22(c); return true;
    case 0x5cff28: fn_005cff28(c); return true;
    case 0x5cff39: fn_005cff39(c); return true;
    case 0x5cff41: fn_005cff41(c); return true;
    case 0x5cff54: fn_005cff54(c); return true;
    case 0x5cff5c: fn_005cff5c(c); return true;
    case 0x5cff62: fn_005cff62(c); return true;
    case 0x5cff8d: fn_005cff8d(c); return true;
    case 0x5cff9c: fn_005cff9c(c); return true;
    case 0x5cffae: fn_005cffae(c); return true;
    case 0x5cffc1: fn_005cffc1(c); return true;
    case 0x5cffd8: fn_005cffd8(c); return true;
    case 0x5cffe0: fn_005cffe0(c); return true;
    case 0x5cfff3: fn_005cfff3(c); return true;
    case 0x5cfffb: fn_005cfffb(c); return true;
    default: return false;
    }
}
