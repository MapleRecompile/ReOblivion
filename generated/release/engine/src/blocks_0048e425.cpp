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
__attribute__((noinline)) void fn_0088e425(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + 0x5cu));  /* 0088e425 MOV EDI,dword ptr [ECX + 0x5c] */
    c->r[0] = (c->r[1] + 0x5cu);  /* 0088e428 LEA EAX,dword ptr [ECX + 0x5c] */
    {   /* 0088e42b DEC EDI */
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
    c->r[2] = c->r[7];  /* 0088e42c MOV EDX,EDI */
    {   /* 0088e42e TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0088e430 MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x88e432u; recomp_jump(c, 0x88e439u); return; }  /* 0088e432 JNE 0x88e439 */
    c->eip = 0x88e432u; recomp_jump(c, 0x88e434u); return;
}
__attribute__((noinline)) void fn_0088e434(X86 *RECOMP_CTX c) {
    {   /* 0088e434 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e439u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x88e434u; recomp_jump(c, 0x88e439u); return;
}
__attribute__((noinline)) void fn_0088e439(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0088e439 MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x88e439u; recomp_jump(c, 0x88e43du); return;
}
__attribute__((noinline)) void fn_0088e43d(X86 *RECOMP_CTX c) {
    {   /* 0088e43d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e43e PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e440 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x88e440u; recomp_jump(c, 0x88e441u); return;
}
__attribute__((noinline)) void fn_0088e441(X86 *RECOMP_CTX c) {
    {   /* 0088e441 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e442 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e447u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x88e442u; recomp_jump(c, 0x88e447u); return;
}
__attribute__((noinline)) void fn_0088e447(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x80u));  /* 0088e447 MOV ECX,dword ptr [ESI + 0x80] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0088e44d MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[1] + 0x14u));  /* 0088e451 MOV EAX,dword ptr [ECX + 0x14] */
    {   /* 0088e454 ADD ESP,0x10 */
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
    {   /* 0088e457 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e458 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e459 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e45eu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x88e459u; recomp_jump(c, 0x88e45eu); return;
}
__attribute__((noinline)) void fn_0088e45e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x80u));  /* 0088e45e MOV EDI,dword ptr [ESI + 0x80] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e464 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e467 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e469u; recomp_jump(c, 0x88e473u); return; }  /* 0088e469 JNE 0x88e473 */
    c->eip = 0x88e469u; recomp_jump(c, 0x88e46bu); return;
}
__attribute__((noinline)) void fn_0088e46b(X86 *RECOMP_CTX c) {
    {   /* 0088e46b CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e470u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e46bu; recomp_jump(c, 0x88e470u); return;
}
__attribute__((noinline)) void fn_0088e470(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e470 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e470u; recomp_jump(c, 0x88e473u); return;
}
__attribute__((noinline)) void fn_0088e473(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e473 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e476 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e478 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e47a PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e47c CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e481u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e47cu; recomp_jump(c, 0x88e481u); return;
}
__attribute__((noinline)) void fn_0088e481(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f240u);  /* 0088e481 MOV EAX,dword ptr [0xb4f240] */
    c->r[7] = rd32((c->r[6] + 0x80u));  /* 0088e486 MOV EDI,dword ptr [ESI + 0x80] */
    {   /* 0088e48c CMP EAX,EBX */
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
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e48e MOV EAX,dword ptr [EDI + 0x30] */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x88e491u; recomp_jump(c, 0x88e563u); return; }  /* 0088e491 JL 0x88e563 */
    c->eip = 0x88e491u; recomp_jump(c, 0x88e497u); return;
}
__attribute__((noinline)) void fn_0088e497(X86 *RECOMP_CTX c) {
    {   /* 0088e497 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e499u; recomp_jump(c, 0x88e4a3u); return; }  /* 0088e499 JNE 0x88e4a3 */
    c->eip = 0x88e499u; recomp_jump(c, 0x88e49bu); return;
}
__attribute__((noinline)) void fn_0088e49b(X86 *RECOMP_CTX c) {
    {   /* 0088e49b CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e4a0u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e49bu; recomp_jump(c, 0x88e4a0u); return;
}
__attribute__((noinline)) void fn_0088e4a0(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e4a0 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e4a0u; recomp_jump(c, 0x88e4a3u); return;
}
__attribute__((noinline)) void fn_0088e4a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e4a3 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e4a6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e4a8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e4aa PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e4ac CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e4b1u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e4acu; recomp_jump(c, 0x88e4b1u); return;
}
__attribute__((noinline)) void fn_0088e4b1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x80u));  /* 0088e4b1 MOV EDI,dword ptr [ESI + 0x80] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e4b7 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e4ba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e4bcu; recomp_jump(c, 0x88e4c6u); return; }  /* 0088e4bc JNE 0x88e4c6 */
    c->eip = 0x88e4bcu; recomp_jump(c, 0x88e4beu); return;
}
__attribute__((noinline)) void fn_0088e4be(X86 *RECOMP_CTX c) {
    {   /* 0088e4be CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e4c3u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e4beu; recomp_jump(c, 0x88e4c3u); return;
}
__attribute__((noinline)) void fn_0088e4c3(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e4c3 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e4c3u; recomp_jump(c, 0x88e4c6u); return;
}
__attribute__((noinline)) void fn_0088e4c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e4c6 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e4c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e4cb PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e4cd PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e4cf CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e4d4u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e4cfu; recomp_jump(c, 0x88e4d4u); return;
}
__attribute__((noinline)) void fn_0088e4d4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x80u));  /* 0088e4d4 MOV EDI,dword ptr [ESI + 0x80] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e4da MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e4dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e4dfu; recomp_jump(c, 0x88e4e9u); return; }  /* 0088e4df JNE 0x88e4e9 */
    c->eip = 0x88e4dfu; recomp_jump(c, 0x88e4e1u); return;
}
__attribute__((noinline)) void fn_0088e4e1(X86 *RECOMP_CTX c) {
    {   /* 0088e4e1 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e4e6u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e4e1u; recomp_jump(c, 0x88e4e6u); return;
}
__attribute__((noinline)) void fn_0088e4e6(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e4e6 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e4e6u; recomp_jump(c, 0x88e4e9u); return;
}
__attribute__((noinline)) void fn_0088e4e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e4e9 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e4ec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e4ee PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e4f0 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e4f2 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e4f7u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e4f2u; recomp_jump(c, 0x88e4f7u); return;
}
__attribute__((noinline)) void fn_0088e4f7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 0088e4f7 MOV AL,byte ptr [0xb4f365] */
    {   /* 0088e4fc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88e4feu; recomp_jump(c, 0x88e57du); return; }  /* 0088e4fe JE 0x88e57d */
    c->eip = 0x88e4feu; recomp_jump(c, 0x88e500u); return;
}
__attribute__((noinline)) void fn_0088e500(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x80u));  /* 0088e500 MOV EDI,dword ptr [ESI + 0x80] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e506 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e509 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e50bu; recomp_jump(c, 0x88e515u); return; }  /* 0088e50b JNE 0x88e515 */
    c->eip = 0x88e50bu; recomp_jump(c, 0x88e50du); return;
}
__attribute__((noinline)) void fn_0088e50d(X86 *RECOMP_CTX c) {
    {   /* 0088e50d CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e512u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e50du; recomp_jump(c, 0x88e512u); return;
}
__attribute__((noinline)) void fn_0088e512(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e512 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e512u; recomp_jump(c, 0x88e515u); return;
}
__attribute__((noinline)) void fn_0088e515(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e515 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e518 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e51a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e51c PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e51e CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e523u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e51eu; recomp_jump(c, 0x88e523u); return;
}
__attribute__((noinline)) void fn_0088e523(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x80u));  /* 0088e523 MOV EDI,dword ptr [ESI + 0x80] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e529 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e52c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e52eu; recomp_jump(c, 0x88e538u); return; }  /* 0088e52e JNE 0x88e538 */
    c->eip = 0x88e52eu; recomp_jump(c, 0x88e530u); return;
}
__attribute__((noinline)) void fn_0088e530(X86 *RECOMP_CTX c) {
    {   /* 0088e530 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e535u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e530u; recomp_jump(c, 0x88e535u); return;
}
__attribute__((noinline)) void fn_0088e535(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e535 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e535u; recomp_jump(c, 0x88e538u); return;
}
__attribute__((noinline)) void fn_0088e538(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e538 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e53b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e53d PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e53f PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e541 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e546u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e541u; recomp_jump(c, 0x88e546u); return;
}
__attribute__((noinline)) void fn_0088e546(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x80u));  /* 0088e546 MOV EDI,dword ptr [ESI + 0x80] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e54c MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e54f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e551u; recomp_jump(c, 0x88e55bu); return; }  /* 0088e551 JNE 0x88e55b */
    c->eip = 0x88e551u; recomp_jump(c, 0x88e553u); return;
}
__attribute__((noinline)) void fn_0088e553(X86 *RECOMP_CTX c) {
    {   /* 0088e553 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e558u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e553u; recomp_jump(c, 0x88e558u); return;
}
__attribute__((noinline)) void fn_0088e558(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e558 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e558u; recomp_jump(c, 0x88e55bu); return;
}
__attribute__((noinline)) void fn_0088e55b(X86 *RECOMP_CTX c) {
    {   /* 0088e55b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e55d PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e55f PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x88e561u; recomp_jump(c, 0x88e575u); return;  /* 0088e561 JMP 0x88e575 */
}
__attribute__((noinline)) void fn_0088e563(X86 *RECOMP_CTX c) {
    {   /* 0088e563 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e565u; recomp_jump(c, 0x88e56fu); return; }  /* 0088e565 JNE 0x88e56f */
    c->eip = 0x88e565u; recomp_jump(c, 0x88e567u); return;
}
__attribute__((noinline)) void fn_0088e567(X86 *RECOMP_CTX c) {
    {   /* 0088e567 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e56cu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e567u; recomp_jump(c, 0x88e56cu); return;
}
__attribute__((noinline)) void fn_0088e56c(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e56c MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e56cu; recomp_jump(c, 0x88e56fu); return;
}
__attribute__((noinline)) void fn_0088e56f(X86 *RECOMP_CTX c) {
    {   /* 0088e56f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e571 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e573 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x88e573u; recomp_jump(c, 0x88e575u); return;
}
__attribute__((noinline)) void fn_0088e575(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e575 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e578 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e57du);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e578u; recomp_jump(c, 0x88e57du); return;
}
__attribute__((noinline)) void fn_0088e57d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x80u));  /* 0088e57d MOV EDI,dword ptr [ESI + 0x80] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e583 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e586 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e588u; recomp_jump(c, 0x88e592u); return; }  /* 0088e588 JNE 0x88e592 */
    c->eip = 0x88e588u; recomp_jump(c, 0x88e58au); return;
}
__attribute__((noinline)) void fn_0088e58a(X86 *RECOMP_CTX c) {
    {   /* 0088e58a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e58fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e58au; recomp_jump(c, 0x88e58fu); return;
}
__attribute__((noinline)) void fn_0088e58f(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e58f MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e58fu; recomp_jump(c, 0x88e592u); return;
}
__attribute__((noinline)) void fn_0088e592(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e592 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e595 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e597 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e599 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e59b CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e5a0u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e59bu; recomp_jump(c, 0x88e5a0u); return;
}
__attribute__((noinline)) void fn_0088e5a0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x80u));  /* 0088e5a0 MOV EDI,dword ptr [ESI + 0x80] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e5a6 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e5a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e5abu; recomp_jump(c, 0x88e5b5u); return; }  /* 0088e5ab JNE 0x88e5b5 */
    c->eip = 0x88e5abu; recomp_jump(c, 0x88e5adu); return;
}
__attribute__((noinline)) void fn_0088e5ad(X86 *RECOMP_CTX c) {
    {   /* 0088e5ad CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e5b2u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e5adu; recomp_jump(c, 0x88e5b2u); return;
}
__attribute__((noinline)) void fn_0088e5b2(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e5b2 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e5b2u; recomp_jump(c, 0x88e5b5u); return;
}
__attribute__((noinline)) void fn_0088e5b5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e5b5 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e5b8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e5ba PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e5bc PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e5be CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e5c3u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e5beu; recomp_jump(c, 0x88e5c3u); return;
}
__attribute__((noinline)) void fn_0088e5c3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x80u));  /* 0088e5c3 MOV EDI,dword ptr [ESI + 0x80] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e5c9 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e5cc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e5ceu; recomp_jump(c, 0x88e5d8u); return; }  /* 0088e5ce JNE 0x88e5d8 */
    c->eip = 0x88e5ceu; recomp_jump(c, 0x88e5d0u); return;
}
__attribute__((noinline)) void fn_0088e5d0(X86 *RECOMP_CTX c) {
    {   /* 0088e5d0 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e5d5u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e5d0u; recomp_jump(c, 0x88e5d5u); return;
}
__attribute__((noinline)) void fn_0088e5d5(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e5d5 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e5d5u; recomp_jump(c, 0x88e5d8u); return;
}
__attribute__((noinline)) void fn_0088e5d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e5d8 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e5db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e5dd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e5df PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e5e1 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e5e6u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e5e1u; recomp_jump(c, 0x88e5e6u); return;
}
__attribute__((noinline)) void fn_0088e5e6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x80u));  /* 0088e5e6 MOV EDI,dword ptr [ESI + 0x80] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e5ec MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e5ef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e5f1u; recomp_jump(c, 0x88e5fbu); return; }  /* 0088e5f1 JNE 0x88e5fb */
    c->eip = 0x88e5f1u; recomp_jump(c, 0x88e5f3u); return;
}
__attribute__((noinline)) void fn_0088e5f3(X86 *RECOMP_CTX c) {
    {   /* 0088e5f3 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e5f8u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e5f3u; recomp_jump(c, 0x88e5f8u); return;
}
__attribute__((noinline)) void fn_0088e5f8(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e5f8 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e5f8u; recomp_jump(c, 0x88e5fbu); return;
}
__attribute__((noinline)) void fn_0088e5fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e5fb MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e5fe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e600 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e602 PUSH 0xa8 */
        uint32_t v_ = 0xa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e607 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e60cu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e607u; recomp_jump(c, 0x88e60cu); return;
}
__attribute__((noinline)) void fn_0088e60c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x80u));  /* 0088e60c MOV EDI,dword ptr [ESI + 0x80] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e612 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e615 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e617u; recomp_jump(c, 0x88e621u); return; }  /* 0088e617 JNE 0x88e621 */
    c->eip = 0x88e617u; recomp_jump(c, 0x88e619u); return;
}
__attribute__((noinline)) void fn_0088e619(X86 *RECOMP_CTX c) {
    {   /* 0088e619 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e61eu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e619u; recomp_jump(c, 0x88e61eu); return;
}
__attribute__((noinline)) void fn_0088e61e(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e61e MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e61eu; recomp_jump(c, 0x88e621u); return;
}
__attribute__((noinline)) void fn_0088e621(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e621 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e624 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e626 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e628 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e62a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e62fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e62au; recomp_jump(c, 0x88e62fu); return;
}
__attribute__((noinline)) void fn_0088e62f(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x80u));  /* 0088e62f MOV EBX,dword ptr [ESI + 0x80] */
    c->r[5] = rd32((c->r[6] + 0xa4u));  /* 0088e635 MOV EBP,dword ptr [ESI + 0xa4] */
    c->r[7] = rd32((c->r[3] + 0x58u));  /* 0088e63b MOV EDI,dword ptr [EBX + 0x58] */
    {   /* 0088e63e CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x88e640u; recomp_jump(c, 0x88e671u); return; }  /* 0088e640 JE 0x88e671 */
    c->eip = 0x88e640u; recomp_jump(c, 0x88e642u); return;
}
__attribute__((noinline)) void fn_0088e642(X86 *RECOMP_CTX c) {
    {   /* 0088e642 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88e644u; recomp_jump(c, 0x88e660u); return; }  /* 0088e644 JE 0x88e660 */
    c->eip = 0x88e644u; recomp_jump(c, 0x88e646u); return;
}
__attribute__((noinline)) void fn_0088e646(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0088e646 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0088e649 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e64a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88e650u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88e64au; recomp_jump(c, 0x88e650u); return;
}
__attribute__((noinline)) void fn_0088e650(X86 *RECOMP_CTX c) {
    {   /* 0088e650 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e652u; recomp_jump(c, 0x88e660u); return; }  /* 0088e652 JNE 0x88e660 */
    c->eip = 0x88e652u; recomp_jump(c, 0x88e654u); return;
}
__attribute__((noinline)) void fn_0088e654(X86 *RECOMP_CTX c) {
    {   /* 0088e654 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88e656u; recomp_jump(c, 0x88e660u); return; }  /* 0088e656 JE 0x88e660 */
    c->eip = 0x88e656u; recomp_jump(c, 0x88e658u); return;
}
__attribute__((noinline)) void fn_0088e658(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0088e658 MOV EDX,dword ptr [EDI] */
    {   /* 0088e65a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0088e65c MOV ECX,EDI */
    {   /* 0088e65e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x88e660u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88e65eu; recomp_jump(c, 0x88e660u); return;
}
__attribute__((noinline)) void fn_0088e660(X86 *RECOMP_CTX c) {
    {   /* 0088e660 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x58u), (uint32_t)(c->r[5]));  /* 0088e662 MOV dword ptr [EBX + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x88e665u; recomp_jump(c, 0x88e671u); return; }  /* 0088e665 JE 0x88e671 */
    c->eip = 0x88e665u; recomp_jump(c, 0x88e667u); return;
}
__attribute__((noinline)) void fn_0088e667(X86 *RECOMP_CTX c) {
    {   /* 0088e667 ADD EBP,0x4 */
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
    {   /* 0088e66a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e66b CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x88e671u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88e66bu; recomp_jump(c, 0x88e671u); return;
}
__attribute__((noinline)) void fn_0088e671(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x80u));  /* 0088e671 MOV EBP,dword ptr [ESI + 0x80] */
    c->r[3] = rd32((c->r[6] + 0x138u));  /* 0088e677 MOV EBX,dword ptr [ESI + 0x138] */
    c->r[7] = rd32((c->r[5] + 0x44u));  /* 0088e67d MOV EDI,dword ptr [EBP + 0x44] */
    {   /* 0088e680 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x88e682u; recomp_jump(c, 0x88e6b3u); return; }  /* 0088e682 JE 0x88e6b3 */
    c->eip = 0x88e682u; recomp_jump(c, 0x88e684u); return;
}
__attribute__((noinline)) void fn_0088e684(X86 *RECOMP_CTX c) {
    {   /* 0088e684 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88e686u; recomp_jump(c, 0x88e6a2u); return; }  /* 0088e686 JE 0x88e6a2 */
    c->eip = 0x88e686u; recomp_jump(c, 0x88e688u); return;
}
__attribute__((noinline)) void fn_0088e688(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0088e688 LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0088e68b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e68c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88e692u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88e68cu; recomp_jump(c, 0x88e692u); return;
}
__attribute__((noinline)) void fn_0088e692(X86 *RECOMP_CTX c) {
    {   /* 0088e692 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e694u; recomp_jump(c, 0x88e6a2u); return; }  /* 0088e694 JNE 0x88e6a2 */
    c->eip = 0x88e694u; recomp_jump(c, 0x88e696u); return;
}
__attribute__((noinline)) void fn_0088e696(X86 *RECOMP_CTX c) {
    {   /* 0088e696 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88e698u; recomp_jump(c, 0x88e6a2u); return; }  /* 0088e698 JE 0x88e6a2 */
    c->eip = 0x88e698u; recomp_jump(c, 0x88e69au); return;
}
__attribute__((noinline)) void fn_0088e69a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0088e69a MOV EDX,dword ptr [EDI] */
    {   /* 0088e69c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0088e69e MOV ECX,EDI */
    {   /* 0088e6a0 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x88e6a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88e6a0u; recomp_jump(c, 0x88e6a2u); return;
}
__attribute__((noinline)) void fn_0088e6a2(X86 *RECOMP_CTX c) {
    {   /* 0088e6a2 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0x44u), (uint32_t)(c->r[3]));  /* 0088e6a4 MOV dword ptr [EBP + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x88e6a7u; recomp_jump(c, 0x88e6b3u); return; }  /* 0088e6a7 JE 0x88e6b3 */
    c->eip = 0x88e6a7u; recomp_jump(c, 0x88e6a9u); return;
}
__attribute__((noinline)) void fn_0088e6a9(X86 *RECOMP_CTX c) {
    {   /* 0088e6a9 ADD EBX,0x4 */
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
    {   /* 0088e6ac PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e6ad CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x88e6b3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88e6adu; recomp_jump(c, 0x88e6b3u); return;
}
__attribute__((noinline)) void fn_0088e6b3(X86 *RECOMP_CTX c) {
    {   /* 0088e6b3 CMP dword ptr [0xb4f240],0x2 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x88e6bau; recomp_jump(c, 0x88e9e6u); return; }  /* 0088e6ba JL 0x88e9e6 */
    c->eip = 0x88e6bau; recomp_jump(c, 0x88e6c0u); return;
}
__attribute__((noinline)) void fn_0088e6c0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x14u);  /* 0088e6c0 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 0088e6c4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e6c5 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e6cau);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x88e6c5u; recomp_jump(c, 0x88e6cau); return;
}
__attribute__((noinline)) void fn_0088e6ca(X86 *RECOMP_CTX c) {
    {   /* 0088e6ca ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 0088e6cd MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0088e6cf MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0088e6d3 CMP EAX,dword ptr [EDI] */
        uint32_t a_ = c->r[0], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x9u));  /* 0088e6d5 MOV byte ptr [ESP + 0x20],0x9 */
    if (c->eflags_zf) { c->eip = 0x88e6dau; recomp_jump(c, 0x88e707u); return; }  /* 0088e6da JE 0x88e707 */
    c->eip = 0x88e6dau; recomp_jump(c, 0x88e6dcu); return;
}
__attribute__((noinline)) void fn_0088e6dc(X86 *RECOMP_CTX c) {
    {   /* 0088e6dc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88e6deu; recomp_jump(c, 0x88e6f6u); return; }  /* 0088e6de JE 0x88e6f6 */
    c->eip = 0x88e6deu; recomp_jump(c, 0x88e6e0u); return;
}
__attribute__((noinline)) void fn_0088e6e0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x5cu));  /* 0088e6e0 MOV EBX,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0088e6e3 MOV ECX,EAX */
    {   /* 0088e6e5 ADD EAX,0x5c */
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
    {   /* 0088e6e8 DEC EBX */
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
    c->r[2] = c->r[3];  /* 0088e6e9 MOV EDX,EBX */
    {   /* 0088e6eb TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0088e6ed MOV dword ptr [EAX],EBX */
    if (!c->eflags_zf) { c->eip = 0x88e6efu; recomp_jump(c, 0x88e6f6u); return; }  /* 0088e6ef JNE 0x88e6f6 */
    c->eip = 0x88e6efu; recomp_jump(c, 0x88e6f1u); return;
}
__attribute__((noinline)) void fn_0088e6f1(X86 *RECOMP_CTX c) {
    {   /* 0088e6f1 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e6f6u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x88e6f1u; recomp_jump(c, 0x88e6f6u); return;
}
__attribute__((noinline)) void fn_0088e6f6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0088e6f6 MOV EAX,dword ptr [EDI] */
    {   /* 0088e6f8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0088e6fa MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x88e6feu; recomp_jump(c, 0x88e707u); return; }  /* 0088e6fe JE 0x88e707 */
    c->eip = 0x88e6feu; recomp_jump(c, 0x88e700u); return;
}
__attribute__((noinline)) void fn_0088e700(X86 *RECOMP_CTX c) {
    {   /* 0088e700 INC dword ptr [EAX + 0x5c] */
        uint32_t ad_ = (c->r[0] + 0x5cu);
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
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0088e703 MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x88e703u; recomp_jump(c, 0x88e707u); return;
}
__attribute__((noinline)) void fn_0088e707(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0088e707 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0088e70b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x0u));  /* 0088e70d MOV byte ptr [ESP + 0x20],0x0 */
    if (c->eflags_zf) { c->eip = 0x88e712u; recomp_jump(c, 0x88e72cu); return; }  /* 0088e712 JE 0x88e72c */
    c->eip = 0x88e712u; recomp_jump(c, 0x88e714u); return;
}
__attribute__((noinline)) void fn_0088e714(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + 0x5cu));  /* 0088e714 MOV EDI,dword ptr [ECX + 0x5c] */
    c->r[0] = (c->r[1] + 0x5cu);  /* 0088e717 LEA EAX,dword ptr [ECX + 0x5c] */
    {   /* 0088e71a DEC EDI */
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
    c->r[2] = c->r[7];  /* 0088e71b MOV EDX,EDI */
    {   /* 0088e71d TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0088e71f MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x88e721u; recomp_jump(c, 0x88e728u); return; }  /* 0088e721 JNE 0x88e728 */
    c->eip = 0x88e721u; recomp_jump(c, 0x88e723u); return;
}
__attribute__((noinline)) void fn_0088e723(X86 *RECOMP_CTX c) {
    {   /* 0088e723 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e728u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x88e723u; recomp_jump(c, 0x88e728u); return;
}
__attribute__((noinline)) void fn_0088e728(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0088e728 MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x88e728u; recomp_jump(c, 0x88e72cu); return;
}
__attribute__((noinline)) void fn_0088e72c(X86 *RECOMP_CTX c) {
    {   /* 0088e72c PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e72e PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e730 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e732 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e733 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e738u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x88e733u; recomp_jump(c, 0x88e738u); return;
}
__attribute__((noinline)) void fn_0088e738(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x84u));  /* 0088e738 MOV ECX,dword ptr [ESI + 0x84] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0088e73e MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[1] + 0x14u));  /* 0088e742 MOV EAX,dword ptr [ECX + 0x14] */
    {   /* 0088e745 ADD ESP,0x10 */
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
    {   /* 0088e748 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e749 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e74a CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e74fu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x88e74au; recomp_jump(c, 0x88e74fu); return;
}
__attribute__((noinline)) void fn_0088e74f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 0088e74f LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0088e753 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e754 CALL 0x6d7460 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e759u);
        recomp_call(c, 0x6d7460u);
    }
    c->eip = 0x88e754u; recomp_jump(c, 0x88e759u); return;
}
__attribute__((noinline)) void fn_0088e759(X86 *RECOMP_CTX c) {
    {   /* 0088e759 ADD ESP,0x4 */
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
    c->r[7] = c->r[0];  /* 0088e75c MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0088e75e MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0088e762 CMP EAX,dword ptr [EDI] */
        uint32_t a_ = c->r[0], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0xau));  /* 0088e764 MOV byte ptr [ESP + 0x20],0xa */
    if (c->eflags_zf) { c->eip = 0x88e769u; recomp_jump(c, 0x88e796u); return; }  /* 0088e769 JE 0x88e796 */
    c->eip = 0x88e769u; recomp_jump(c, 0x88e76bu); return;
}
__attribute__((noinline)) void fn_0088e76b(X86 *RECOMP_CTX c) {
    {   /* 0088e76b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88e76du; recomp_jump(c, 0x88e785u); return; }  /* 0088e76d JE 0x88e785 */
    c->eip = 0x88e76du; recomp_jump(c, 0x88e76fu); return;
}
__attribute__((noinline)) void fn_0088e76f(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x5cu));  /* 0088e76f MOV EBX,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0088e772 MOV ECX,EAX */
    {   /* 0088e774 ADD EAX,0x5c */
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
    {   /* 0088e777 DEC EBX */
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
    c->r[2] = c->r[3];  /* 0088e778 MOV EDX,EBX */
    {   /* 0088e77a TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0088e77c MOV dword ptr [EAX],EBX */
    if (!c->eflags_zf) { c->eip = 0x88e77eu; recomp_jump(c, 0x88e785u); return; }  /* 0088e77e JNE 0x88e785 */
    c->eip = 0x88e77eu; recomp_jump(c, 0x88e780u); return;
}
__attribute__((noinline)) void fn_0088e780(X86 *RECOMP_CTX c) {
    {   /* 0088e780 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e785u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x88e780u; recomp_jump(c, 0x88e785u); return;
}
__attribute__((noinline)) void fn_0088e785(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0088e785 MOV EAX,dword ptr [EDI] */
    {   /* 0088e787 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0088e789 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x88e78du; recomp_jump(c, 0x88e796u); return; }  /* 0088e78d JE 0x88e796 */
    c->eip = 0x88e78du; recomp_jump(c, 0x88e78fu); return;
}
__attribute__((noinline)) void fn_0088e78f(X86 *RECOMP_CTX c) {
    {   /* 0088e78f INC dword ptr [EAX + 0x5c] */
        uint32_t ad_ = (c->r[0] + 0x5cu);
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
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0088e792 MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x88e792u; recomp_jump(c, 0x88e796u); return;
}
__attribute__((noinline)) void fn_0088e796(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0088e796 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0088e79a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)(0x0u));  /* 0088e79c MOV byte ptr [ESP + 0x20],0x0 */
    if (c->eflags_zf) { c->eip = 0x88e7a1u; recomp_jump(c, 0x88e7bbu); return; }  /* 0088e7a1 JE 0x88e7bb */
    c->eip = 0x88e7a1u; recomp_jump(c, 0x88e7a3u); return;
}
__attribute__((noinline)) void fn_0088e7a3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + 0x5cu));  /* 0088e7a3 MOV EDI,dword ptr [ECX + 0x5c] */
    c->r[0] = (c->r[1] + 0x5cu);  /* 0088e7a6 LEA EAX,dword ptr [ECX + 0x5c] */
    {   /* 0088e7a9 DEC EDI */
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
    c->r[2] = c->r[7];  /* 0088e7aa MOV EDX,EDI */
    {   /* 0088e7ac TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0088e7ae MOV dword ptr [EAX],EDI */
    if (!c->eflags_zf) { c->eip = 0x88e7b0u; recomp_jump(c, 0x88e7b7u); return; }  /* 0088e7b0 JNE 0x88e7b7 */
    c->eip = 0x88e7b0u; recomp_jump(c, 0x88e7b2u); return;
}
__attribute__((noinline)) void fn_0088e7b2(X86 *RECOMP_CTX c) {
    {   /* 0088e7b2 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e7b7u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x88e7b2u; recomp_jump(c, 0x88e7b7u); return;
}
__attribute__((noinline)) void fn_0088e7b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0088e7b7 MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x88e7b7u; recomp_jump(c, 0x88e7bbu); return;
}
__attribute__((noinline)) void fn_0088e7bb(X86 *RECOMP_CTX c) {
    {   /* 0088e7bb PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e7bd PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e7bf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e7c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e7c2 CALL 0x8b0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e7c7u);
        recomp_call(c, 0x8b0640u);
    }
    c->eip = 0x88e7c2u; recomp_jump(c, 0x88e7c7u); return;
}
__attribute__((noinline)) void fn_0088e7c7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x84u));  /* 0088e7c7 MOV ECX,dword ptr [ESI + 0x84] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0088e7cd MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[1] + 0x14u));  /* 0088e7d1 MOV EAX,dword ptr [ECX + 0x14] */
    {   /* 0088e7d4 ADD ESP,0x10 */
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
    {   /* 0088e7d7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e7d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e7d9 CALL 0x6c48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e7deu);
        recomp_call(c, 0x6c48e0u);
    }
    c->eip = 0x88e7d9u; recomp_jump(c, 0x88e7deu); return;
}
__attribute__((noinline)) void fn_0088e7de(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x84u));  /* 0088e7de MOV EDI,dword ptr [ESI + 0x84] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e7e4 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e7e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e7e9u; recomp_jump(c, 0x88e7f3u); return; }  /* 0088e7e9 JNE 0x88e7f3 */
    c->eip = 0x88e7e9u; recomp_jump(c, 0x88e7ebu); return;
}
__attribute__((noinline)) void fn_0088e7eb(X86 *RECOMP_CTX c) {
    {   /* 0088e7eb CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e7f0u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e7ebu; recomp_jump(c, 0x88e7f0u); return;
}
__attribute__((noinline)) void fn_0088e7f0(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e7f0 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e7f0u; recomp_jump(c, 0x88e7f3u); return;
}
__attribute__((noinline)) void fn_0088e7f3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e7f3 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e7f6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e7f8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e7fa PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e7fc CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e801u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e7fcu; recomp_jump(c, 0x88e801u); return;
}
__attribute__((noinline)) void fn_0088e801(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x84u));  /* 0088e801 MOV EDI,dword ptr [ESI + 0x84] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e807 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e80a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e80cu; recomp_jump(c, 0x88e816u); return; }  /* 0088e80c JNE 0x88e816 */
    c->eip = 0x88e80cu; recomp_jump(c, 0x88e80eu); return;
}
__attribute__((noinline)) void fn_0088e80e(X86 *RECOMP_CTX c) {
    {   /* 0088e80e CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e813u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e80eu; recomp_jump(c, 0x88e813u); return;
}
__attribute__((noinline)) void fn_0088e813(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e813 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e813u; recomp_jump(c, 0x88e816u); return;
}
__attribute__((noinline)) void fn_0088e816(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e816 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e819 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e81b PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e81d PUSH 0x19 */
        uint32_t v_ = 0x19u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e81f CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e824u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e81fu; recomp_jump(c, 0x88e824u); return;
}
__attribute__((noinline)) void fn_0088e824(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x84u));  /* 0088e824 MOV EDI,dword ptr [ESI + 0x84] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e82a MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e82d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e82fu; recomp_jump(c, 0x88e839u); return; }  /* 0088e82f JNE 0x88e839 */
    c->eip = 0x88e82fu; recomp_jump(c, 0x88e831u); return;
}
__attribute__((noinline)) void fn_0088e831(X86 *RECOMP_CTX c) {
    {   /* 0088e831 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e836u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e831u; recomp_jump(c, 0x88e836u); return;
}
__attribute__((noinline)) void fn_0088e836(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e836 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e836u; recomp_jump(c, 0x88e839u); return;
}
__attribute__((noinline)) void fn_0088e839(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e839 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e83c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e83e PUSH 0xa */
        uint32_t v_ = 0xau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e840 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e842 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e847u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e842u; recomp_jump(c, 0x88e847u); return;
}
__attribute__((noinline)) void fn_0088e847(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x84u));  /* 0088e847 MOV EDI,dword ptr [ESI + 0x84] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e84d MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e850 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e852u; recomp_jump(c, 0x88e85cu); return; }  /* 0088e852 JNE 0x88e85c */
    c->eip = 0x88e852u; recomp_jump(c, 0x88e854u); return;
}
__attribute__((noinline)) void fn_0088e854(X86 *RECOMP_CTX c) {
    {   /* 0088e854 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e859u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e854u; recomp_jump(c, 0x88e859u); return;
}
__attribute__((noinline)) void fn_0088e859(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e859 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e859u; recomp_jump(c, 0x88e85cu); return;
}
__attribute__((noinline)) void fn_0088e85c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e85c MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e85f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e861 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e863 PUSH 0x1b */
        uint32_t v_ = 0x1bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e865 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e86au);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e865u; recomp_jump(c, 0x88e86au); return;
}
__attribute__((noinline)) void fn_0088e86a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x84u));  /* 0088e86a MOV EDI,dword ptr [ESI + 0x84] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e870 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e873 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e875u; recomp_jump(c, 0x88e87fu); return; }  /* 0088e875 JNE 0x88e87f */
    c->eip = 0x88e875u; recomp_jump(c, 0x88e877u); return;
}
__attribute__((noinline)) void fn_0088e877(X86 *RECOMP_CTX c) {
    {   /* 0088e877 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e87cu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e877u; recomp_jump(c, 0x88e87cu); return;
}
__attribute__((noinline)) void fn_0088e87c(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e87c MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e87cu; recomp_jump(c, 0x88e87fu); return;
}
__attribute__((noinline)) void fn_0088e87f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e87f MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e882 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e884 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e886 PUSH 0x13 */
        uint32_t v_ = 0x13u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e888 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e88du);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e888u; recomp_jump(c, 0x88e88du); return;
}
__attribute__((noinline)) void fn_0088e88d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x84u));  /* 0088e88d MOV EDI,dword ptr [ESI + 0x84] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e893 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e896 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e898u; recomp_jump(c, 0x88e8a2u); return; }  /* 0088e898 JNE 0x88e8a2 */
    c->eip = 0x88e898u; recomp_jump(c, 0x88e89au); return;
}
__attribute__((noinline)) void fn_0088e89a(X86 *RECOMP_CTX c) {
    {   /* 0088e89a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e89fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e89au; recomp_jump(c, 0x88e89fu); return;
}
__attribute__((noinline)) void fn_0088e89f(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e89f MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e89fu; recomp_jump(c, 0x88e8a2u); return;
}
__attribute__((noinline)) void fn_0088e8a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e8a2 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e8a5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e8a7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e8a9 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e8ab CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e8b0u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e8abu; recomp_jump(c, 0x88e8b0u); return;
}
__attribute__((noinline)) void fn_0088e8b0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x84u));  /* 0088e8b0 MOV EDI,dword ptr [ESI + 0x84] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e8b6 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e8b9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e8bbu; recomp_jump(c, 0x88e8c5u); return; }  /* 0088e8bb JNE 0x88e8c5 */
    c->eip = 0x88e8bbu; recomp_jump(c, 0x88e8bdu); return;
}
__attribute__((noinline)) void fn_0088e8bd(X86 *RECOMP_CTX c) {
    {   /* 0088e8bd CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e8c2u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e8bdu; recomp_jump(c, 0x88e8c2u); return;
}
__attribute__((noinline)) void fn_0088e8c2(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e8c2 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e8c2u; recomp_jump(c, 0x88e8c5u); return;
}
__attribute__((noinline)) void fn_0088e8c5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e8c5 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e8c8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e8ca PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e8cc PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e8ce CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e8d3u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e8ceu; recomp_jump(c, 0x88e8d3u); return;
}
__attribute__((noinline)) void fn_0088e8d3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x84u));  /* 0088e8d3 MOV EDI,dword ptr [ESI + 0x84] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e8d9 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e8dc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e8deu; recomp_jump(c, 0x88e8e8u); return; }  /* 0088e8de JNE 0x88e8e8 */
    c->eip = 0x88e8deu; recomp_jump(c, 0x88e8e0u); return;
}
__attribute__((noinline)) void fn_0088e8e0(X86 *RECOMP_CTX c) {
    {   /* 0088e8e0 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e8e5u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e8e0u; recomp_jump(c, 0x88e8e5u); return;
}
__attribute__((noinline)) void fn_0088e8e5(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e8e5 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e8e5u; recomp_jump(c, 0x88e8e8u); return;
}
__attribute__((noinline)) void fn_0088e8e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e8e8 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e8eb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e8ed PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e8ef PUSH 0x17 */
        uint32_t v_ = 0x17u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e8f1 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e8f6u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e8f1u; recomp_jump(c, 0x88e8f6u); return;
}
__attribute__((noinline)) void fn_0088e8f6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x84u));  /* 0088e8f6 MOV EDI,dword ptr [ESI + 0x84] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e8fc MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e8ff TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e901u; recomp_jump(c, 0x88e90bu); return; }  /* 0088e901 JNE 0x88e90b */
    c->eip = 0x88e901u; recomp_jump(c, 0x88e903u); return;
}
__attribute__((noinline)) void fn_0088e903(X86 *RECOMP_CTX c) {
    {   /* 0088e903 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e908u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e903u; recomp_jump(c, 0x88e908u); return;
}
__attribute__((noinline)) void fn_0088e908(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e908 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e908u; recomp_jump(c, 0x88e90bu); return;
}
__attribute__((noinline)) void fn_0088e90b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e90b MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e90e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e910 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e912 PUSH 0xe */
        uint32_t v_ = 0xeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e914 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e919u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e914u; recomp_jump(c, 0x88e919u); return;
}
__attribute__((noinline)) void fn_0088e919(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x84u));  /* 0088e919 MOV EDI,dword ptr [ESI + 0x84] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e91f MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e922 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e924u; recomp_jump(c, 0x88e92eu); return; }  /* 0088e924 JNE 0x88e92e */
    c->eip = 0x88e924u; recomp_jump(c, 0x88e926u); return;
}
__attribute__((noinline)) void fn_0088e926(X86 *RECOMP_CTX c) {
    {   /* 0088e926 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e92bu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e926u; recomp_jump(c, 0x88e92bu); return;
}
__attribute__((noinline)) void fn_0088e92b(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e92b MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e92bu; recomp_jump(c, 0x88e92eu); return;
}
__attribute__((noinline)) void fn_0088e92e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e92e MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e931 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e933 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e935 PUSH 0xa8 */
        uint32_t v_ = 0xa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e93a CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e93fu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e93au; recomp_jump(c, 0x88e93fu); return;
}
__attribute__((noinline)) void fn_0088e93f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x84u));  /* 0088e93f MOV EDI,dword ptr [ESI + 0x84] */
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 0088e945 MOV EAX,dword ptr [EDI + 0x30] */
    {   /* 0088e948 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e94au; recomp_jump(c, 0x88e954u); return; }  /* 0088e94a JNE 0x88e954 */
    c->eip = 0x88e94au; recomp_jump(c, 0x88e94cu); return;
}
__attribute__((noinline)) void fn_0088e94c(X86 *RECOMP_CTX c) {
    {   /* 0088e94c CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e951u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88e94cu; recomp_jump(c, 0x88e951u); return;
}
__attribute__((noinline)) void fn_0088e951(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x30u), (uint32_t)(c->r[0]));  /* 0088e951 MOV dword ptr [EDI + 0x30],EAX */
    c->eip = 0x88e951u; recomp_jump(c, 0x88e954u); return;
}
__attribute__((noinline)) void fn_0088e954(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x30u));  /* 0088e954 MOV ECX,dword ptr [EDI + 0x30] */
    {   /* 0088e957 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e959 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e95b PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e95d CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88e962u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88e95du; recomp_jump(c, 0x88e962u); return;
}
__attribute__((noinline)) void fn_0088e962(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x84u));  /* 0088e962 MOV EBX,dword ptr [ESI + 0x84] */
    c->r[5] = rd32((c->r[6] + 0x134u));  /* 0088e968 MOV EBP,dword ptr [ESI + 0x134] */
    c->r[7] = rd32((c->r[3] + 0x58u));  /* 0088e96e MOV EDI,dword ptr [EBX + 0x58] */
    {   /* 0088e971 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x88e973u; recomp_jump(c, 0x88e9a4u); return; }  /* 0088e973 JE 0x88e9a4 */
    c->eip = 0x88e973u; recomp_jump(c, 0x88e975u); return;
}
__attribute__((noinline)) void fn_0088e975(X86 *RECOMP_CTX c) {
    {   /* 0088e975 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88e977u; recomp_jump(c, 0x88e993u); return; }  /* 0088e977 JE 0x88e993 */
    c->eip = 0x88e977u; recomp_jump(c, 0x88e979u); return;
}
__attribute__((noinline)) void fn_0088e979(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0088e979 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0088e97c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e97d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88e983u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88e97du; recomp_jump(c, 0x88e983u); return;
}
__attribute__((noinline)) void fn_0088e983(X86 *RECOMP_CTX c) {
    {   /* 0088e983 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e985u; recomp_jump(c, 0x88e993u); return; }  /* 0088e985 JNE 0x88e993 */
    c->eip = 0x88e985u; recomp_jump(c, 0x88e987u); return;
}
__attribute__((noinline)) void fn_0088e987(X86 *RECOMP_CTX c) {
    {   /* 0088e987 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88e989u; recomp_jump(c, 0x88e993u); return; }  /* 0088e989 JE 0x88e993 */
    c->eip = 0x88e989u; recomp_jump(c, 0x88e98bu); return;
}
__attribute__((noinline)) void fn_0088e98b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0088e98b MOV EDX,dword ptr [EDI] */
    {   /* 0088e98d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0088e98f MOV ECX,EDI */
    {   /* 0088e991 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x88e993u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88e991u; recomp_jump(c, 0x88e993u); return;
}
__attribute__((noinline)) void fn_0088e993(X86 *RECOMP_CTX c) {
    {   /* 0088e993 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x58u), (uint32_t)(c->r[5]));  /* 0088e995 MOV dword ptr [EBX + 0x58],EBP */
    if (c->eflags_zf) { c->eip = 0x88e998u; recomp_jump(c, 0x88e9a4u); return; }  /* 0088e998 JE 0x88e9a4 */
    c->eip = 0x88e998u; recomp_jump(c, 0x88e99au); return;
}
__attribute__((noinline)) void fn_0088e99a(X86 *RECOMP_CTX c) {
    {   /* 0088e99a ADD EBP,0x4 */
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
    {   /* 0088e99d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e99e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x88e9a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88e99eu; recomp_jump(c, 0x88e9a4u); return;
}
__attribute__((noinline)) void fn_0088e9a4(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x14cu));  /* 0088e9a4 MOV EBX,dword ptr [ESI + 0x14c] */
    c->r[6] = rd32((c->r[6] + 0x84u));  /* 0088e9aa MOV ESI,dword ptr [ESI + 0x84] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 0088e9b0 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 0088e9b3 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x88e9b5u; recomp_jump(c, 0x88e9e6u); return; }  /* 0088e9b5 JE 0x88e9e6 */
    c->eip = 0x88e9b5u; recomp_jump(c, 0x88e9b7u); return;
}
__attribute__((noinline)) void fn_0088e9b7(X86 *RECOMP_CTX c) {
    {   /* 0088e9b7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88e9b9u; recomp_jump(c, 0x88e9d5u); return; }  /* 0088e9b9 JE 0x88e9d5 */
    c->eip = 0x88e9b9u; recomp_jump(c, 0x88e9bbu); return;
}
__attribute__((noinline)) void fn_0088e9bb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0x4u);  /* 0088e9bb LEA EAX,dword ptr [EDI + 0x4] */
    {   /* 0088e9be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e9bf CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88e9c5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88e9bfu; recomp_jump(c, 0x88e9c5u); return;
}
__attribute__((noinline)) void fn_0088e9c5(X86 *RECOMP_CTX c) {
    {   /* 0088e9c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88e9c7u; recomp_jump(c, 0x88e9d5u); return; }  /* 0088e9c7 JNE 0x88e9d5 */
    c->eip = 0x88e9c7u; recomp_jump(c, 0x88e9c9u); return;
}
__attribute__((noinline)) void fn_0088e9c9(X86 *RECOMP_CTX c) {
    {   /* 0088e9c9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88e9cbu; recomp_jump(c, 0x88e9d5u); return; }  /* 0088e9cb JE 0x88e9d5 */
    c->eip = 0x88e9cbu; recomp_jump(c, 0x88e9cdu); return;
}
__attribute__((noinline)) void fn_0088e9cd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0088e9cd MOV EDX,dword ptr [EDI] */
    {   /* 0088e9cf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0088e9d1 MOV ECX,EDI */
    {   /* 0088e9d3 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x88e9d5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88e9d3u; recomp_jump(c, 0x88e9d5u); return;
}
__attribute__((noinline)) void fn_0088e9d5(X86 *RECOMP_CTX c) {
    {   /* 0088e9d5 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 0088e9d7 MOV dword ptr [ESI + 0x44],EBX */
    if (c->eflags_zf) { c->eip = 0x88e9dau; recomp_jump(c, 0x88e9e6u); return; }  /* 0088e9da JE 0x88e9e6 */
    c->eip = 0x88e9dau; recomp_jump(c, 0x88e9dcu); return;
}
__attribute__((noinline)) void fn_0088e9dc(X86 *RECOMP_CTX c) {
    {   /* 0088e9dc ADD EBX,0x4 */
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
    {   /* 0088e9df PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088e9e0 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x88e9e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88e9e0u; recomp_jump(c, 0x88e9e6u); return;
}
__attribute__((noinline)) void fn_0088e9e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0088e9e6 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0088e9ea TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 0088e9ec MOV dword ptr [ESP + 0x20],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x88e9f4u; recomp_jump(c, 0x88ea0cu); return; }  /* 0088e9f4 JE 0x88ea0c */
    c->eip = 0x88e9f4u; recomp_jump(c, 0x88e9f6u); return;
}
__attribute__((noinline)) void fn_0088e9f6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x5cu));  /* 0088e9f6 MOV ESI,dword ptr [EAX + 0x5c] */
    c->r[1] = c->r[0];  /* 0088e9f9 MOV ECX,EAX */
    {   /* 0088e9fb ADD EAX,0x5c */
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
    {   /* 0088e9fe DEC ESI */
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
    c->r[2] = c->r[6];  /* 0088e9ff MOV EDX,ESI */
    {   /* 0088ea01 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0088ea03 MOV dword ptr [EAX],ESI */
    if (!c->eflags_zf) { c->eip = 0x88ea05u; recomp_jump(c, 0x88ea0cu); return; }  /* 0088ea05 JNE 0x88ea0c */
    c->eip = 0x88ea05u; recomp_jump(c, 0x88ea07u); return;
}
__attribute__((noinline)) void fn_0088ea07(X86 *RECOMP_CTX c) {
    {   /* 0088ea07 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ea0cu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x88ea07u; recomp_jump(c, 0x88ea0cu); return;
}
__attribute__((noinline)) void fn_0088ea0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0088ea0c MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0088ea10 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0088ea11 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0088ea12 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0088ea13 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0088ea14 MOV dword ptr FS:[0x0],ECX */
    {   /* 0088ea1b ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0088ea1e RET */
}
__attribute__((noinline)) void fn_0088ea20(X86 *RECOMP_CTX c) {
    {   /* 0088ea20 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ea21 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0088ea22 MOV ESI,ECX */
    {   /* 0088ea24 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x7cu);  /* 0088ea25 LEA EDI,dword ptr [ESI + 0x7c] */
    c->r[3] = 0x3u;  /* 0088ea28 MOV EBX,0x3 */
    c->r[1] = c->r[1];  /* 0088ea2d LEA ECX,dword ptr [ECX] */
    c->eip = 0x88ea2du; recomp_jump(c, 0x88ea30u); return;
}
__attribute__((noinline)) void fn_0088ea30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0088ea30 MOV ECX,dword ptr [EDI] */
    c->r[0] = rd32(c->r[6]);  /* 0088ea32 MOV EAX,dword ptr [ESI] */
    {   /* 0088ea34 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0088ea35 MOV ECX,ESI */
    {   /* 0088ea37 CALL dword ptr [EAX + 0x94] */
        uint32_t t_ = rd32((c->r[0] + 0x94u));
        c->r[4] -= 4; wr32(c->r[4], 0x88ea3du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88ea37u; recomp_jump(c, 0x88ea3du); return;
}
__attribute__((noinline)) void fn_0088ea3d(X86 *RECOMP_CTX c) {
    {   /* 0088ea3d ADD EDI,0x4 */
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
    {   /* 0088ea40 DEC EBX */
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
    if (!c->eflags_zf) { c->eip = 0x88ea41u; recomp_jump(c, 0x88ea30u); return; }  /* 0088ea41 JNE 0x88ea30 */
    c->eip = 0x88ea41u; recomp_jump(c, 0x88ea43u); return;
}
__attribute__((noinline)) void fn_0088ea43(X86 *RECOMP_CTX c) {
    {   /* 0088ea43 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0088ea44 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0088ea45 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0088ea46 RET */
}
__attribute__((noinline)) void fn_0088ea50(X86 *RECOMP_CTX c) {
    {   /* 0088ea50 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ea52 PUSH 0x98feee */
        uint32_t v_ = 0x98feeeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0088ea57 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0088ea5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0088ea5e MOV dword ptr FS:[0x0],ESP */
    {   /* 0088ea65 SUB ESP,0x8 */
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
    {   /* 0088ea68 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ea69 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ea6a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0088ea6b MOV ESI,ECX */
    {   /* 0088ea6d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0088ea6e MOV dword ptr [ESP + 0x14],ESI */
    {   /* 0088ea72 CALL 0x8b19e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ea77u);
        recomp_call(c, 0x8b19e0u);
    }
    c->eip = 0x88ea72u; recomp_jump(c, 0x88ea77u); return;
}
__attribute__((noinline)) void fn_0088ea77(X86 *RECOMP_CTX c) {
    {   /* 0088ea77 PUSH 0x401540 */
        uint32_t v_ = 0x401540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ea7c PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ea81 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ea83 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x7cu);  /* 0088ea85 LEA EAX,dword ptr [ESI + 0x7c] */
    {   /* 0088ea88 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0088ea8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 0088ea8b MOV dword ptr [ESP + 0x34],EDI */
    wr32(c->r[6], (uint32_t)(0xa5b138u));  /* 0088ea8f MOV dword ptr [ESI],0xa5b138 */
    {   /* 0088ea95 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x88ea9au);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x88ea95u; recomp_jump(c, 0x88ea9au); return;
}
__attribute__((noinline)) void fn_0088ea9a(X86 *RECOMP_CTX c) {
    {   /* 0088ea9a PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ea9f PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088eaa4 PUSH 0x28 */
        uint32_t v_ = 0x28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088eaa6 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[6] + 0x94u);  /* 0088eaa8 LEA EBP,dword ptr [ESI + 0x94] */
    {   /* 0088eaae PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x34u), (uint8_t)(0x1u));  /* 0088eaaf MOV byte ptr [ESP + 0x34],0x1 */
    {   /* 0088eab4 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x88eab9u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x88eab4u; recomp_jump(c, 0x88eab9u); return;
}
__attribute__((noinline)) void fn_0088eab9(X86 *RECOMP_CTX c) {
    {   /* 0088eab9 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088eabe PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088eac3 PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x134u);  /* 0088eac5 LEA EAX,dword ptr [ESI + 0x134] */
    {   /* 0088eacb PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088eacd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x34u), (uint8_t)(0x2u));  /* 0088eace MOV byte ptr [ESP + 0x34],0x2 */
    {   /* 0088ead3 CALL 0x962f5b */
        c->r[4] -= 4; wr32(c->r[4], 0x88ead8u);
        recomp_call(c, 0x962f5bu);
    }
    c->eip = 0x88ead3u; recomp_jump(c, 0x88ead8u); return;
}
__attribute__((noinline)) void fn_0088ead8(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x164u), (uint32_t)(c->r[7]));  /* 0088ead8 MOV dword ptr [ESI + 0x164],EDI */
    wr32((c->r[6] + 0x168u), (uint32_t)(c->r[7]));  /* 0088eade MOV dword ptr [ESI + 0x168],EDI */
    wr32((c->r[6] + 0x16cu), (uint32_t)(c->r[7]));  /* 0088eae4 MOV dword ptr [ESI + 0x16c],EDI */
    wr32((c->r[6] + 0x170u), (uint32_t)(c->r[7]));  /* 0088eaea MOV dword ptr [ESI + 0x170],EDI */
    wr32((c->r[6] + 0x174u), (uint32_t)(c->r[7]));  /* 0088eaf0 MOV dword ptr [ESI + 0x174],EDI */
    wr32((c->r[6] + 0x178u), (uint32_t)(c->r[7]));  /* 0088eaf6 MOV dword ptr [ESI + 0x178],EDI */
    wr32((c->r[6] + 0x17cu), (uint32_t)(c->r[7]));  /* 0088eafc MOV dword ptr [ESI + 0x17c],EDI */
    wr32((c->r[6] + 0x180u), (uint32_t)(c->r[7]));  /* 0088eb02 MOV dword ptr [ESI + 0x180],EDI */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x3u));  /* 0088eb08 MOV byte ptr [ESP + 0x20],0x3 */
    wr32((c->r[6] + 0x184u), (uint32_t)(c->r[7]));  /* 0088eb0d MOV dword ptr [ESI + 0x184],EDI */
    wr32((c->r[6] + 0x188u), (uint32_t)(c->r[7]));  /* 0088eb13 MOV dword ptr [ESI + 0x188],EDI */
    wr32((c->r[6] + 0x18cu), (uint32_t)(c->r[7]));  /* 0088eb19 MOV dword ptr [ESI + 0x18c],EDI */
    wr32((c->r[6] + 0x190u), (uint32_t)(c->r[7]));  /* 0088eb1f MOV dword ptr [ESI + 0x190],EDI */
    c->r[3] = c->r[5];  /* 0088eb25 MOV EBX,EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x28u));  /* 0088eb27 MOV dword ptr [ESP + 0x10],0x28 */
    ;  /* 0088eb2f NOP */
    c->eip = 0x88eb2fu; recomp_jump(c, 0x88eb30u); return;
}
__attribute__((noinline)) void fn_0088eb30(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[3]);  /* 0088eb30 MOV EBP,dword ptr [EBX] */
    {   /* 0088eb32 CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x88eb34u; recomp_jump(c, 0x88eb53u); return; }  /* 0088eb34 JE 0x88eb53 */
    c->eip = 0x88eb34u; recomp_jump(c, 0x88eb36u); return;
}
__attribute__((noinline)) void fn_0088eb36(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x4u);  /* 0088eb36 LEA ECX,dword ptr [EBP + 0x4] */
    {   /* 0088eb39 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088eb3a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88eb40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88eb3au; recomp_jump(c, 0x88eb40u); return;
}
__attribute__((noinline)) void fn_0088eb40(X86 *RECOMP_CTX c) {
    {   /* 0088eb40 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88eb42u; recomp_jump(c, 0x88eb51u); return; }  /* 0088eb42 JNE 0x88eb51 */
    c->eip = 0x88eb42u; recomp_jump(c, 0x88eb44u); return;
}
__attribute__((noinline)) void fn_0088eb44(X86 *RECOMP_CTX c) {
    {   /* 0088eb44 CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x88eb46u; recomp_jump(c, 0x88eb51u); return; }  /* 0088eb46 JE 0x88eb51 */
    c->eip = 0x88eb46u; recomp_jump(c, 0x88eb48u); return;
}
__attribute__((noinline)) void fn_0088eb48(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0088eb48 MOV EDX,dword ptr [EBP] */
    {   /* 0088eb4b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0088eb4d MOV ECX,EBP */
    {   /* 0088eb4f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x88eb51u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88eb4fu; recomp_jump(c, 0x88eb51u); return;
}
__attribute__((noinline)) void fn_0088eb51(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[7]));  /* 0088eb51 MOV dword ptr [EBX],EDI */
    c->eip = 0x88eb51u; recomp_jump(c, 0x88eb53u); return;
}
__attribute__((noinline)) void fn_0088eb53(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0088eb53 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0088eb57 ADD EBX,0x4 */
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
    {   /* 0088eb5a DEC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0088eb5b MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x88eb5fu; recomp_jump(c, 0x88eb30u); return; }  /* 0088eb5f JNE 0x88eb30 */
    c->eip = 0x88eb5fu; recomp_jump(c, 0x88eb61u); return;
}
__attribute__((noinline)) void fn_0088eb61(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[6] + 0x134u);  /* 0088eb61 LEA EBX,dword ptr [ESI + 0x134] */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x2u));  /* 0088eb67 MOV dword ptr [ESP + 0x10],0x2 */
    ;  /* 0088eb6f NOP */
    c->eip = 0x88eb6fu; recomp_jump(c, 0x88eb70u); return;
}
__attribute__((noinline)) void fn_0088eb70(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[3]);  /* 0088eb70 MOV EBP,dword ptr [EBX] */
    {   /* 0088eb72 CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x88eb74u; recomp_jump(c, 0x88eb93u); return; }  /* 0088eb74 JE 0x88eb93 */
    c->eip = 0x88eb74u; recomp_jump(c, 0x88eb76u); return;
}
__attribute__((noinline)) void fn_0088eb76(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x4u);  /* 0088eb76 LEA EAX,dword ptr [EBP + 0x4] */
    {   /* 0088eb79 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088eb7a CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88eb80u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88eb7au; recomp_jump(c, 0x88eb80u); return;
}
__attribute__((noinline)) void fn_0088eb80(X86 *RECOMP_CTX c) {
    {   /* 0088eb80 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88eb82u; recomp_jump(c, 0x88eb91u); return; }  /* 0088eb82 JNE 0x88eb91 */
    c->eip = 0x88eb82u; recomp_jump(c, 0x88eb84u); return;
}
__attribute__((noinline)) void fn_0088eb84(X86 *RECOMP_CTX c) {
    {   /* 0088eb84 CMP EBP,EDI */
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
    if (c->eflags_zf) { c->eip = 0x88eb86u; recomp_jump(c, 0x88eb91u); return; }  /* 0088eb86 JE 0x88eb91 */
    c->eip = 0x88eb86u; recomp_jump(c, 0x88eb88u); return;
}
__attribute__((noinline)) void fn_0088eb88(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0088eb88 MOV EDX,dword ptr [EBP] */
    {   /* 0088eb8b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0088eb8d MOV ECX,EBP */
    {   /* 0088eb8f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x88eb91u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88eb8fu; recomp_jump(c, 0x88eb91u); return;
}
__attribute__((noinline)) void fn_0088eb91(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(c->r[7]));  /* 0088eb91 MOV dword ptr [EBX],EDI */
    c->eip = 0x88eb91u; recomp_jump(c, 0x88eb93u); return;
}
__attribute__((noinline)) void fn_0088eb93(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0088eb93 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0088eb97 ADD EBX,0x4 */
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
    {   /* 0088eb9a DEC EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0088eb9b MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x88eb9fu; recomp_jump(c, 0x88eb70u); return; }  /* 0088eb9f JNE 0x88eb70 */
    c->eip = 0x88eb9fu; recomp_jump(c, 0x88eba1u); return;
}
__attribute__((noinline)) void fn_0088eba1(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x24u));  /* 0088eba1 MOV EBX,dword ptr [ESI + 0x24] */
    c->r[5] = rd32((c->r[4] + 0x28u));  /* 0088eba4 MOV EBP,dword ptr [ESP + 0x28] */
    {   /* 0088eba8 CMP EBX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x88ebaau; recomp_jump(c, 0x88ebdbu); return; }  /* 0088ebaa JE 0x88ebdb */
    c->eip = 0x88ebaau; recomp_jump(c, 0x88ebacu); return;
}
__attribute__((noinline)) void fn_0088ebac(X86 *RECOMP_CTX c) {
    {   /* 0088ebac CMP EBX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x88ebaeu; recomp_jump(c, 0x88ebcau); return; }  /* 0088ebae JE 0x88ebca */
    c->eip = 0x88ebaeu; recomp_jump(c, 0x88ebb0u); return;
}
__attribute__((noinline)) void fn_0088ebb0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x4u);  /* 0088ebb0 LEA EAX,dword ptr [EBX + 0x4] */
    {   /* 0088ebb3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ebb4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88ebbau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88ebb4u; recomp_jump(c, 0x88ebbau); return;
}
__attribute__((noinline)) void fn_0088ebba(X86 *RECOMP_CTX c) {
    {   /* 0088ebba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88ebbcu; recomp_jump(c, 0x88ebcau); return; }  /* 0088ebbc JNE 0x88ebca */
    c->eip = 0x88ebbcu; recomp_jump(c, 0x88ebbeu); return;
}
__attribute__((noinline)) void fn_0088ebbe(X86 *RECOMP_CTX c) {
    {   /* 0088ebbe CMP EBX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x88ebc0u; recomp_jump(c, 0x88ebcau); return; }  /* 0088ebc0 JE 0x88ebca */
    c->eip = 0x88ebc0u; recomp_jump(c, 0x88ebc2u); return;
}
__attribute__((noinline)) void fn_0088ebc2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0088ebc2 MOV EDX,dword ptr [EBX] */
    {   /* 0088ebc4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0088ebc6 MOV ECX,EBX */
    {   /* 0088ebc8 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x88ebcau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88ebc8u; recomp_jump(c, 0x88ebcau); return;
}
__attribute__((noinline)) void fn_0088ebca(X86 *RECOMP_CTX c) {
    {   /* 0088ebca CMP EBP,EDI */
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
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[5]));  /* 0088ebcc MOV dword ptr [ESI + 0x24],EBP */
    if (c->eflags_zf) { c->eip = 0x88ebcfu; recomp_jump(c, 0x88ebdbu); return; }  /* 0088ebcf JE 0x88ebdb */
    c->eip = 0x88ebcfu; recomp_jump(c, 0x88ebd1u); return;
}
__attribute__((noinline)) void fn_0088ebd1(X86 *RECOMP_CTX c) {
    {   /* 0088ebd1 ADD EBP,0x4 */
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
    {   /* 0088ebd4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ebd5 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x88ebdbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88ebd5u; recomp_jump(c, 0x88ebdbu); return;
}
__attribute__((noinline)) void fn_0088ebdb(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[7]));  /* 0088ebdb MOV dword ptr [ESI + 0x88],EDI */
    c->r[0] = rd32(0xacf820u);  /* 0088ebe1 MOV EAX,dword ptr [0xacf820] */
    c->r[1] = rd32(0xacf824u);  /* 0088ebe6 MOV ECX,dword ptr [0xacf824] */
    c->r[2] = rd32(0xacf828u);  /* 0088ebec MOV EDX,dword ptr [0xacf828] */
    wr32(0xb529d8u, (uint32_t)(c->r[0]));  /* 0088ebf2 MOV dword ptr [0xb529d8],EAX */
    c->r[0] = rd32(0xacf82cu);  /* 0088ebf7 MOV EAX,dword ptr [0xacf82c] */
    wr32(0xb529e4u, (uint32_t)(c->r[0]));  /* 0088ebfc MOV dword ptr [0xb529e4],EAX */
    {   /* 0088ec01 CMP dword ptr [0xb4f240],0x2 */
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
    wr32(0xb529dcu, (uint32_t)(c->r[1]));  /* 0088ec08 MOV dword ptr [0xb529dc],ECX */
    wr32(0xb529e0u, (uint32_t)(c->r[2]));  /* 0088ec0e MOV dword ptr [0xb529e0],EDX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x88ec14u; recomp_jump(c, 0x88ec21u); return; }  /* 0088ec14 JL 0x88ec21 */
    c->eip = 0x88ec14u; recomp_jump(c, 0x88ec16u); return;
}
__attribute__((noinline)) void fn_0088ec16(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0x160u), (uint16_t)(0xe4u));  /* 0088ec16 MOV word ptr [ESI + 0x160],0xe4 */
    c->eip = 0x88ec1fu; recomp_jump(c, 0x88ec2au); return;  /* 0088ec1f JMP 0x88ec2a */
}
__attribute__((noinline)) void fn_0088ec21(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0x160u), (uint16_t)(0x50u));  /* 0088ec21 MOV word ptr [ESI + 0x160],0x50 */
    c->eip = 0x88ec21u; recomp_jump(c, 0x88ec2au); return;
}
__attribute__((noinline)) void fn_0088ec2a(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x160u)));  /* 0088ec2a MOVZX ECX,word ptr [ESI + 0x160] */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 0088ec31 SHL ECX,0x4 */
    {   /* 0088ec34 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ec35 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ec3au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x88ec35u; recomp_jump(c, 0x88ec3au); return;
}
__attribute__((noinline)) void fn_0088ec3a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0088ec3a MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0088ec3e ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x15cu), (uint32_t)(c->r[7]));  /* 0088ec41 MOV dword ptr [ESI + 0x15c],EDI */
    wr32((c->r[6] + 0x158u), (uint32_t)(c->r[0]));  /* 0088ec47 MOV dword ptr [ESI + 0x158],EAX */
    {   /* 0088ec4d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0088ec4e MOV EAX,ESI */
    {   /* 0088ec50 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0088ec51 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0088ec52 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0088ec53 MOV dword ptr FS:[0x0],ECX */
    {   /* 0088ec5a ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0088ec5d RET 0x4 */
}
__attribute__((noinline)) void fn_0088ec60(X86 *RECOMP_CTX c) {
    {   /* 0088ec60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0088ec61 MOV ESI,ECX */
    {   /* 0088ec63 CALL 0x88bac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ec68u);
        recomp_call(c, 0x88bac0u);
    }
    c->eip = 0x88ec63u; recomp_jump(c, 0x88ec68u); return;
}
__attribute__((noinline)) void fn_0088ec68(X86 *RECOMP_CTX c) {
    {   /* 0088ec68 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88ec6du; recomp_jump(c, 0x88ec78u); return; }  /* 0088ec6d JE 0x88ec78 */
    c->eip = 0x88ec6du; recomp_jump(c, 0x88ec6fu); return;
}
__attribute__((noinline)) void fn_0088ec6f(X86 *RECOMP_CTX c) {
    {   /* 0088ec6f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ec70 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ec75u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x88ec70u; recomp_jump(c, 0x88ec75u); return;
}
__attribute__((noinline)) void fn_0088ec75(X86 *RECOMP_CTX c) {
    {   /* 0088ec75 ADD ESP,0x4 */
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
    c->eip = 0x88ec75u; recomp_jump(c, 0x88ec78u); return;
}
__attribute__((noinline)) void fn_0088ec78(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0088ec78 MOV EAX,ESI */
    {   /* 0088ec7a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0088ec7b RET 0x4 */
}
__attribute__((noinline)) void fn_0088ec80(X86 *RECOMP_CTX c) {
    {   /* 0088ec80 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0088ec82 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0088ec88 PUSH 0x98ff80 */
        uint32_t v_ = 0x98ff80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ec8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0088ec8e MOV dword ptr FS:[0x0],ESP */
    {   /* 0088ec95 SUB ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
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
    {   /* 0088ec98 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ec99 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ec9a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ec9b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0088ec9c MOV EDI,ECX */
    c->r[0] = rd32(c->r[7]);  /* 0088ec9e MOV EAX,dword ptr [EDI] */
    {   /* 0088eca0 CALL dword ptr [EAX + 0x80] */
        uint32_t t_ = rd32((c->r[0] + 0x80u));
        c->r[4] -= 4; wr32(c->r[4], 0x88eca6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88eca0u; recomp_jump(c, 0x88eca6u); return;
}
__attribute__((noinline)) void fn_0088eca6(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x5cu));  /* 0088eca6 MOV EBP,dword ptr [ESP + 0x5c] */
    c->r[6] = rd32((c->r[5] + 0x18u));  /* 0088ecaa MOV ESI,dword ptr [EBP + 0x18] */
    {   /* 0088ecad TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88ecafu; recomp_jump(c, 0x88ecb5u); return; }  /* 0088ecaf JNE 0x88ecb5 */
    c->eip = 0x88ecafu; recomp_jump(c, 0x88ecb1u); return;
}
__attribute__((noinline)) void fn_0088ecb1(X86 *RECOMP_CTX c) {
    {   /* 0088ecb1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x88ecb3u; recomp_jump(c, 0x88ecc4u); return;  /* 0088ecb3 JMP 0x88ecc4 */
}
__attribute__((noinline)) void fn_0088ecb5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0088ecb5 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0088ecb7 MOV ECX,ESI */
    {   /* 0088ecb9 CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x88ecbcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88ecb9u; recomp_jump(c, 0x88ecbcu); return;
}
__attribute__((noinline)) void fn_0088ecbc(X86 *RECOMP_CTX c) {
    {   /* 0088ecbc SUB EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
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
    {   /* 0088ecbf NEG EAX */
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
    {   /* 0088ecc1 SBB EAX,EAX */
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
    {   /* 0088ecc3 INC EAX */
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
    c->eip = 0x88ecc3u; recomp_jump(c, 0x88ecc4u); return;
}
__attribute__((noinline)) void fn_0088ecc4(X86 *RECOMP_CTX c) {
    {   /* 0088ecc4 NEG EAX */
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
    {   /* 0088ecc6 SBB EAX,EAX */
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
    {   /* 0088ecc8 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[0];  /* 0088ecca MOV EBX,EAX */
    if (c->eflags_zf) { c->eip = 0x88ecccu; recomp_jump(c, 0x88f697u); return; }  /* 0088eccc JE 0x88f697 */
    c->eip = 0x88ecccu; recomp_jump(c, 0x88ecd2u); return;
}
__attribute__((noinline)) void fn_0088ecd2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f16au)) & 0xffu);  /* 0088ecd2 MOV AL,byte ptr [0xb4f16a] */
    {   /* 0088ecd7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88ecd9u; recomp_jump(c, 0x88ed25u); return; }  /* 0088ecd9 JE 0x88ed25 */
    c->eip = 0x88ecd9u; recomp_jump(c, 0x88ecdbu); return;
}
__attribute__((noinline)) void fn_0088ecdb(X86 *RECOMP_CTX c) {
    {   /* 0088ecdb SUB ESP,0x10 */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(0x3f800000u));  /* 0088ecde MOV dword ptr [ESP + 0x30],0x3f800000 */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0088ece6 MOV ECX,dword ptr [ESP + 0x30] */
    c->r[0] = c->r[4];  /* 0088ecea MOV EAX,ESP */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0088ecec MOV dword ptr [EAX],ECX */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x3f800000u));  /* 0088ecee MOV dword ptr [ESP + 0x34],0x3f800000 */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0088ecf6 MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0088ecfa MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3f800000u));  /* 0088ecfd MOV dword ptr [ESP + 0x38],0x3f800000 */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0088ed05 MOV ECX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x3f800000u));  /* 0088ed09 MOV dword ptr [ESP + 0x3c],0x3f800000 */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0088ed11 MOV EDX,dword ptr [ESP + 0x3c] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0088ed15 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0088ed18 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0088ed1a MOV dword ptr [EAX + 0xc],EDX */
    {   /* 0088ed1d CALL 0x87ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ed22u);
        recomp_call(c, 0x87ea50u);
    }
    c->eip = 0x88ed1du; recomp_jump(c, 0x88ed22u); return;
}
__attribute__((noinline)) void fn_0088ed22(X86 *RECOMP_CTX c) {
    {   /* 0088ed22 ADD ESP,0x14 */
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
    c->eip = 0x88ed22u; recomp_jump(c, 0x88ed25u); return;
}
__attribute__((noinline)) void fn_0088ed25(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f598u);  /* 0088ed25 MOV EAX,dword ptr [0xb4f598] */
    c->r[2] = rd32(0xb4f5a0u);  /* 0088ed2a MOV EDX,dword ptr [0xb4f5a0] */
    c->r[1] = rd32(0xb4f59cu);  /* 0088ed30 MOV ECX,dword ptr [0xb4f59c] */
    wr32(0xb529c8u, (uint32_t)(c->r[0]));  /* 0088ed36 MOV dword ptr [0xb529c8],EAX */
    c->r[0] = rd32(0xb4f5a4u);  /* 0088ed3b MOV EAX,dword ptr [0xb4f5a4] */
    wr32(0xb529d0u, (uint32_t)(c->r[2]));  /* 0088ed40 MOV dword ptr [0xb529d0],EDX */
    wr32(0xb529ccu, (uint32_t)(c->r[1]));  /* 0088ed46 MOV dword ptr [0xb529cc],ECX */
    wr32(0xb529d4u, (uint32_t)(c->r[0]));  /* 0088ed4c MOV dword ptr [0xb529d4],EAX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0088ed51 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0088ed54 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[7] + 0x184u);  /* 0088ed56 LEA EDX,dword ptr [EDI + 0x184] */
    if (c->eflags_zf) { c->eip = 0x88ed5cu; recomp_jump(c, 0x88eda9u); return; }  /* 0088ed5c JE 0x88eda9 */
    c->eip = 0x88ed5cu; recomp_jump(c, 0x88ed5eu); return;
}
__attribute__((noinline)) void fn_0088ed5e(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x102u)));  /* 0088ed5e MOVZX ECX,byte ptr [EAX + 0x102] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0088ed65 MOV dword ptr [ESP + 0x1c],ECX */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0088ed69 MOV dword ptr [ESP + 0x24],0x0 */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0088ed71 MOV ECX,dword ptr [ESP + 0x24] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0088ed75 FILD dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0088ed79 MOV dword ptr [ESP + 0x28],0x0 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0088ed81 MOV dword ptr [ESP + 0x2c],0x0 */
    {   /* 0088ed89 FMUL float ptr [0x9f9bac] */
        double v_ = (double)rdf32(0x9f9bacu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0088ed8f FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0088ed93 MOV EAX,dword ptr [ESP + 0x20] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0088ed97 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0088ed99 MOV EAX,dword ptr [ESP + 0x28] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0088ed9d MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0088eda0 MOV ECX,dword ptr [ESP + 0x2c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0088eda4 MOV dword ptr [EDX + 0x8],EAX */
    c->eip = 0x88eda7u; recomp_jump(c, 0x88edc7u); return;  /* 0088eda7 JMP 0x88edc7 */
}
__attribute__((noinline)) void fn_0088eda9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xacf820u);  /* 0088eda9 MOV EAX,dword ptr [0xacf820] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0088edae MOV dword ptr [EDX],EAX */
    c->r[1] = rd32(0xacf824u);  /* 0088edb0 MOV ECX,dword ptr [0xacf824] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0088edb6 MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32(0xacf828u);  /* 0088edb9 MOV EAX,dword ptr [0xacf828] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0088edbe MOV dword ptr [EDX + 0x8],EAX */
    c->r[1] = rd32(0xacf82cu);  /* 0088edc1 MOV ECX,dword ptr [0xacf82c] */
    c->eip = 0x88edc1u; recomp_jump(c, 0x88edc7u); return;
}
__attribute__((noinline)) void fn_0088edc7(X86 *RECOMP_CTX c) {
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 0088edc7 MOV dword ptr [EDX + 0xc],ECX */
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0088edca MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0088edcd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 0088edcf MOV dword ptr [ESP + 0x3c],0x0 */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 0088edd7 MOV dword ptr [ESP + 0x38],0x0 */
    if (c->eflags_zf) { c->eip = 0x88eddfu; recomp_jump(c, 0x88ee82u); return; }  /* 0088eddf JE 0x88ee82 */
    c->eip = 0x88eddfu; recomp_jump(c, 0x88ede5u); return;
}
__attribute__((noinline)) void fn_0088ede5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x180u));  /* 0088ede5 MOV EDX,dword ptr [EAX + 0x180] */
    fpush(c, (double)rdf32((c->r[0] + 0x184u)));  /* 0088edeb FLD float ptr [EAX + 0x184] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 0088edf1 MOV dword ptr [ESP + 0x1c],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0088edf5 FLD float ptr [ESP + 0x1c] */
    {   /* 0088edf9 ADD EAX,0x108 */
        uint32_t a_ = c->r[0], b_ = 0x108u;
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
    c->r[1] = rd32(c->r[0]);  /* 0088edfe MOV ECX,dword ptr [EAX] */
    fset(c, 0, fx87(c, ST(c, 1) - ST(c, 0)));  /* 0088ee00 FSUBR ST1 */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0088ee02 MOV EDX,dword ptr [EAX + 0x4] */
    fxch(c, 1);  /* 0088ee05 FXCH ST0,ST1 */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0088ee07 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0088ee0a FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0088ee0e MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0088ee12 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0088ee16 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[2]));  /* 0088ee1a MOV dword ptr [ESP + 0x24],EDX */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0088ee1e MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0088ee22 MOV dword ptr [ESP + 0x28],EAX */
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0088ee26 MOV EAX,dword ptr [ESP + 0x38] */
    wr32(0xb52430u, (uint32_t)(c->r[1]));  /* 0088ee2a MOV dword ptr [0xb52430],ECX */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0088ee30 MOV ECX,dword ptr [ESP + 0x3c] */
    wr32(0xb52434u, (uint32_t)(c->r[2]));  /* 0088ee34 MOV dword ptr [0xb52434],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0088ee3a MOV EDX,dword ptr [ESP + 0x20] */
    wr32(0xb52438u, (uint32_t)(c->r[0]));  /* 0088ee3e MOV dword ptr [0xb52438],EAX */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0088ee43 MOV EAX,dword ptr [ESP + 0x24] */
    wr32(0xb5243cu, (uint32_t)(c->r[1]));  /* 0088ee47 MOV dword ptr [0xb5243c],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0088ee4d MOV ECX,dword ptr [ESP + 0x28] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 0088ee51 MOV dword ptr [ESP + 0x30],EDX */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x0u));  /* 0088ee55 MOV dword ptr [ESP + 0x3c],0x0 */
    wr32(0xb52440u, (uint32_t)(c->r[2]));  /* 0088ee5d MOV dword ptr [0xb52440],EDX */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0088ee63 MOV EDX,dword ptr [ESP + 0x3c] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0088ee67 MOV dword ptr [ESP + 0x34],EAX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 0088ee6b MOV dword ptr [ESP + 0x38],ECX */
    wr32(0xb52444u, (uint32_t)(c->r[0]));  /* 0088ee6f MOV dword ptr [0xb52444],EAX */
    wr32(0xb52448u, (uint32_t)(c->r[1]));  /* 0088ee74 MOV dword ptr [0xb52448],ECX */
    wr32(0xb5244cu, (uint32_t)(c->r[2]));  /* 0088ee7a MOV dword ptr [0xb5244c],EDX */
    c->eip = 0x88ee80u; recomp_jump(c, 0x88eee6u); return;  /* 0088ee80 JMP 0x88eee6 */
}
__attribute__((noinline)) void fn_0088ee82(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 0088ee82 MOV EDX,dword ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x49742400u));  /* 0088ee86 MOV dword ptr [ESP + 0x30],0x49742400 */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0088ee8e MOV EAX,dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 0088ee92 MOV dword ptr [ESP + 0x34],0x0 */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0088ee9a MOV ECX,dword ptr [ESP + 0x34] */
    wr32(0xb52430u, (uint32_t)(c->r[0]));  /* 0088ee9e MOV dword ptr [0xb52430],EAX */
    c->r[0] = rd32((c->r[4] + 0x3cu));  /* 0088eea3 MOV EAX,dword ptr [ESP + 0x3c] */
    wr32(0xb52434u, (uint32_t)(c->r[1]));  /* 0088eea7 MOV dword ptr [0xb52434],ECX */
    c->r[1] = rd32(0xacf820u);  /* 0088eead MOV ECX,dword ptr [0xacf820] */
    wr32(0xb52438u, (uint32_t)(c->r[2]));  /* 0088eeb3 MOV dword ptr [0xb52438],EDX */
    c->r[2] = rd32(0xacf824u);  /* 0088eeb9 MOV EDX,dword ptr [0xacf824] */
    wr32(0xb5243cu, (uint32_t)(c->r[0]));  /* 0088eebf MOV dword ptr [0xb5243c],EAX */
    c->r[0] = rd32(0xacf828u);  /* 0088eec4 MOV EAX,dword ptr [0xacf828] */
    wr32(0xb52440u, (uint32_t)(c->r[1]));  /* 0088eec9 MOV dword ptr [0xb52440],ECX */
    c->r[1] = rd32(0xacf82cu);  /* 0088eecf MOV ECX,dword ptr [0xacf82c] */
    wr32(0xb52444u, (uint32_t)(c->r[2]));  /* 0088eed5 MOV dword ptr [0xb52444],EDX */
    wr32(0xb52448u, (uint32_t)(c->r[0]));  /* 0088eedb MOV dword ptr [0xb52448],EAX */
    wr32(0xb5244cu, (uint32_t)(c->r[1]));  /* 0088eee0 MOV dword ptr [0xb5244c],ECX */
    c->eip = 0x88eee0u; recomp_jump(c, 0x88eee6u); return;
}
__attribute__((noinline)) void fn_0088eee6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f1a4u);  /* 0088eee6 MOV EAX,dword ptr [0xb4f1a4] */
    {   /* 0088eeeb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[3] + 0x280u));  /* 0088eeed MOV ESI,dword ptr [EBX + 0x280] */
    if (c->eflags_zf) { c->eip = 0x88eef3u; recomp_jump(c, 0x88ef02u); return; }  /* 0088eef3 JE 0x88ef02 */
    c->eip = 0x88eef3u; recomp_jump(c, 0x88eef5u); return;
}
__attribute__((noinline)) void fn_0088eef5(X86 *RECOMP_CTX c) {
    {   /* 0088eef5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088eef7 CALL dword ptr [0xb4f1a4] */
        uint32_t t_ = rd32(0xb4f1a4u);
        c->r[4] -= 4; wr32(c->r[4], 0x88eefdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88eef7u; recomp_jump(c, 0x88eefdu); return;
}
__attribute__((noinline)) void fn_0088eefd(X86 *RECOMP_CTX c) {
    {   /* 0088eefd ADD ESP,0x4 */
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
    c->eip = 0x88ef00u; recomp_jump(c, 0x88ef08u); return;  /* 0088ef00 JMP 0x88ef08 */
}
__attribute__((noinline)) void fn_0088ef02(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0088ef02 FLD float ptr [0xa60f94] */
    c->eip = 0x88ef02u; recomp_jump(c, 0x88ef08u); return;
}
__attribute__((noinline)) void fn_0088ef08(X86 *RECOMP_CTX c) {
    {   /* 0088ef08 FMUL float ptr [0x9eb4e8] */
        double v_ = (double)rdf32(0x9eb4e8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0088ef0e FMUL float ptr [ESI + 0x30] */
        double v_ = (double)rdf32((c->r[6] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0088ef11 FMUL float ptr [0xa59720] */
        double v_ = (double)rdf32(0xa59720u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fcom(c, ST(c, 0), (double)rdf32(0xa59720u));  /* 0088ef17 FCOM float ptr [0xa59720] */
    wrf32((c->r[7] + 0x88u), fto_float(c, ST(c, 0)));  /* 0088ef1d FST float ptr [EDI + 0x88] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0088ef23 FNSTSW AX */
    {   /* 0088ef25 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88ef28u; recomp_jump(c, 0x88ef41u); return; }  /* 0088ef28 JNE 0x88ef41 */
    c->eip = 0x88ef28u; recomp_jump(c, 0x88ef2au); return;
}
__attribute__((noinline)) void fn_0088ef2a(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));  /* 0088ef2a FST float ptr [ESP + 0x1c] */
    fpush(c, rdf64(0xa5b348u));  /* 0088ef2e FLD double ptr [0xa5b348] */
    {   /* 0088ef34 CALL 0x96133a */
        c->r[4] -= 4; wr32(c->r[4], 0x88ef39u);
        recomp_call(c, 0x96133au);
    }
    c->eip = 0x88ef34u; recomp_jump(c, 0x88ef39u); return;
}
__attribute__((noinline)) void fn_0088ef39(X86 *RECOMP_CTX c) {
    {   /* 0088ef39 FSTP float ptr [EDI + 0x88] */
        wrf32((c->r[7] + 0x88u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x88ef3fu; recomp_jump(c, 0x88ef43u); return;  /* 0088ef3f JMP 0x88ef43 */
}
__attribute__((noinline)) void fn_0088ef41(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0088ef41 FSTP ST0 */
    c->eip = 0x88ef41u; recomp_jump(c, 0x88ef43u); return;
}
__attribute__((noinline)) void fn_0088ef43(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x88u));  /* 0088ef43 MOV EDX,dword ptr [EDI + 0x88] */
    wr32(0xb529c4u, (uint32_t)(c->r[2]));  /* 0088ef49 MOV dword ptr [0xb529c4],EDX */
    {   /* 0088ef4f TEST dword ptr [EBX + 0x180],0x800 */
        uint32_t r_ = (rd32((c->r[3] + 0x180u)) & 0x800u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xb529a0u, (uint32_t)(0x3f800000u));  /* 0088ef59 MOV dword ptr [0xb529a0],0x3f800000 */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x88ef63u; recomp_jump(c, 0x88ef7bu); return; }  /* 0088ef63 JBE 0x88ef7b */
    c->eip = 0x88ef63u; recomp_jump(c, 0x88ef65u); return;
}
__attribute__((noinline)) void fn_0088ef65(X86 *RECOMP_CTX c) {
    wr32(0xb52998u, (uint32_t)(0x3f800000u));  /* 0088ef65 MOV dword ptr [0xb52998],0x3f800000 */
    wr32(0xb5299cu, (uint32_t)(0x3f800000u));  /* 0088ef6f MOV dword ptr [0xb5299c],0x3f800000 */
    c->eip = 0x88ef79u; recomp_jump(c, 0x88ef8fu); return;  /* 0088ef79 JMP 0x88ef8f */
}
__attribute__((noinline)) void fn_0088ef7b(X86 *RECOMP_CTX c) {
    wr32(0xb52998u, (uint32_t)(0x0u));  /* 0088ef7b MOV dword ptr [0xb52998],0x0 */
    wr32(0xb5299cu, (uint32_t)(0x0u));  /* 0088ef85 MOV dword ptr [0xb5299c],0x0 */
    c->eip = 0x88ef85u; recomp_jump(c, 0x88ef8fu); return;
}
__attribute__((noinline)) void fn_0088ef8f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x288u));  /* 0088ef8f MOV EAX,dword ptr [EBX + 0x288] */
    c->r[2] = rd32(c->r[3]);  /* 0088ef95 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0088ef97 MOV ECX,EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0088ef99 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0088ef9d CALL dword ptr [EDX + 0x68] */
        uint32_t t_ = rd32((c->r[2] + 0x68u));
        c->r[4] -= 4; wr32(c->r[4], 0x88efa0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88ef9du; recomp_jump(c, 0x88efa0u); return;
}
__attribute__((noinline)) void fn_0088efa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x180u));  /* 0088efa0 MOV EAX,dword ptr [EBX + 0x180] */
    {   /* 0088efa6 TEST EAX,0x400 */
        uint32_t r_ = (c->r[0] & 0x400u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)(((!c->eflags_cf && !c->eflags_zf)) ? 1u : 0u));  /* 0088efab SETA byte ptr [ESP + 0x13] */
    {   /* 0088efb0 TEST EAX,0x1000 */
        uint32_t r_ = (c->r[0] & 0x1000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x11u), (uint8_t)(((!c->eflags_cf && !c->eflags_zf)) ? 1u : 0u));  /* 0088efb5 SETA byte ptr [ESP + 0x11] */
    {   /* 0088efba TEST EAX,0x2000 */
        uint32_t r_ = (c->r[0] & 0x2000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f369u)) & 0xffu);  /* 0088efbf MOV AL,byte ptr [0xb4f369] */
    wr8((c->r[4] + 0x10u), (uint8_t)(((!c->eflags_cf && !c->eflags_zf)) ? 1u : 0u));  /* 0088efc4 SETA byte ptr [ESP + 0x10] */
    {   /* 0088efc9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = 0x2u;  /* 0088efcb MOV ESI,0x2 */
    if (!c->eflags_zf) { c->eip = 0x88efd0u; recomp_jump(c, 0x88f000u); return; }  /* 0088efd0 JNE 0x88f000 */
    c->eip = 0x88efd0u; recomp_jump(c, 0x88efd2u); return;
}
__attribute__((noinline)) void fn_0088efd2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f414u);  /* 0088efd2 MOV EAX,dword ptr [0xb4f414] */
    {   /* 0088efd7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88efd9u; recomp_jump(c, 0x88f000u); return; }  /* 0088efd9 JE 0x88f000 */
    c->eip = 0x88efd9u; recomp_jump(c, 0x88efdbu); return;
}
__attribute__((noinline)) void fn_0088efdb(X86 *RECOMP_CTX c) {
    {   /* 0088efdb TEST byte ptr [0xb4f234],0x20 */
        uint32_t r_ = (rd8(0xb4f234u) & 0x20u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88efe2u; recomp_jump(c, 0x88f000u); return; }  /* 0088efe2 JE 0x88f000 */
    c->eip = 0x88efe2u; recomp_jump(c, 0x88efe4u); return;
}
__attribute__((noinline)) void fn_0088efe4(X86 *RECOMP_CTX c) {
    {   /* 0088efe4 CMP dword ptr [0xb4f240],ESI */
        uint32_t ad_ = 0xb4f240u;
        uint32_t a_ = rd32(ad_), b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x88efeau; recomp_jump(c, 0x88f000u); return; }  /* 0088efea JL 0x88f000 */
    c->eip = 0x88efeau; recomp_jump(c, 0x88efecu); return;
}
__attribute__((noinline)) void fn_0088efec(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb513e4u));  /* 0088efec FLD float ptr [0xb513e4] */
    {   /* 0088eff2 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x88eff7u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x88eff2u; recomp_jump(c, 0x88eff7u); return;
}
__attribute__((noinline)) void fn_0088eff7(X86 *RECOMP_CTX c) {
    {   /* 0088eff7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x12u), (uint8_t)(0x1u));  /* 0088eff9 MOV byte ptr [ESP + 0x12],0x1 */
    if (!c->eflags_zf) { c->eip = 0x88effeu; recomp_jump(c, 0x88f005u); return; }  /* 0088effe JNE 0x88f005 */
    c->eip = 0x88effeu; recomp_jump(c, 0x88f000u); return;
}
__attribute__((noinline)) void fn_0088f000(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x12u), (uint8_t)(0x0u));  /* 0088f000 MOV byte ptr [ESP + 0x12],0x0 */
    c->eip = 0x88f000u; recomp_jump(c, 0x88f005u); return;
}
__attribute__((noinline)) void fn_0088f005(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 0088f005 MOV EAX,dword ptr [ESP + 0x50] */
    {   /* 0088f009 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f00a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0088f00b MOV ECX,EDI */
    {   /* 0088f00d CALL 0x88c820 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f012u);
        recomp_call(c, 0x88c820u);
    }
    c->eip = 0x88f00du; recomp_jump(c, 0x88f012u); return;
}
__attribute__((noinline)) void fn_0088f012(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 0088f012 MOV AL,byte ptr [0xb4f365] */
    {   /* 0088f017 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f019u; recomp_jump(c, 0x88f027u); return; }  /* 0088f019 JE 0x88f027 */
    c->eip = 0x88f019u; recomp_jump(c, 0x88f01bu); return;
}
__attribute__((noinline)) void fn_0088f01b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f23cu);  /* 0088f01b MOV ECX,dword ptr [0xb4f23c] */
    wr32(0xb529e8u, (uint32_t)(c->r[1]));  /* 0088f021 MOV dword ptr [0xb529e8],ECX */
    c->eip = 0x88f021u; recomp_jump(c, 0x88f027u); return;
}
__attribute__((noinline)) void fn_0088f027(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f240u);  /* 0088f027 MOV EAX,dword ptr [0xb4f240] */
    {   /* 0088f02c XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0088f02e CMP EAX,ESI */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 0088f030 MOV dword ptr [ESP + 0x18],EBP */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x88f034u; recomp_jump(c, 0x88f03fu); return; }  /* 0088f034 JL 0x88f03f */
    c->eip = 0x88f034u; recomp_jump(c, 0x88f036u); return;
}
__attribute__((noinline)) void fn_0088f036(X86 *RECOMP_CTX c) {
    c->r[5] = 0x14u;  /* 0088f036 MOV EBP,0x14 */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0088f03b MOV dword ptr [ESP + 0x18],ESI */
    c->eip = 0x88f03bu; recomp_jump(c, 0x88f03fu); return;
}
__attribute__((noinline)) void fn_0088f03f(X86 *RECOMP_CTX c) {
    {   /* 0088f03f XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0088f041 MOV dword ptr [ESP + 0x14],ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[6]));  /* 0088f045 MOV dword ptr [ESP + 0x48],ESI */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[6]));  /* 0088f049 MOV dword ptr [ESP + 0x50],ESI */
    c->r[2] = rd32(0xb4f1a8u);  /* 0088f04d MOV EDX,dword ptr [0xb4f1a8] */
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 0088f053 MOV EAX,dword ptr [EDX + 0xc] */
    {   /* 0088f056 CMP EAX,ESI */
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
    wr8((c->r[4] + 0x48u), (uint8_t)(0x1u));  /* 0088f058 MOV byte ptr [ESP + 0x48],0x1 */
    if (c->eflags_zf) { c->eip = 0x88f05du; recomp_jump(c, 0x88f166u); return; }  /* 0088f05d JE 0x88f166 */
    c->eip = 0x88f05du; recomp_jump(c, 0x88f063u); return;
}
__attribute__((noinline)) void fn_0088f063(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0088f063 MOV EAX,dword ptr [EAX] */
    {   /* 0088f065 CMP byte ptr [EAX + 0xf4],0x1 */
        uint32_t ad_ = (c->r[0] + 0xf4u);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f06cu; recomp_jump(c, 0x88f166u); return; }  /* 0088f06c JNE 0x88f166 */
    c->eip = 0x88f06cu; recomp_jump(c, 0x88f072u); return;
}
__attribute__((noinline)) void fn_0088f072(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x84u);  /* 0088f072 LEA ECX,dword ptr [EDI + 0x84] */
    {   /* 0088f078 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0088f079 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0088f07d CALL 0x6d1530 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f082u);
        recomp_call(c, 0x6d1530u);
    }
    c->eip = 0x88f07du; recomp_jump(c, 0x88f082u); return;
}
__attribute__((noinline)) void fn_0088f082(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 0088f082 MOV AL,byte ptr [ESP + 0x11] */
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0088f086 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0088f08a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0088f08c MOV AL,byte ptr [ESP + 0x10] */
    c->r[1] = c->r[6];  /* 0088f090 MOV ECX,ESI */
    if (c->eflags_zf) { c->eip = 0x88f092u; recomp_jump(c, 0x88f0a8u); return; }  /* 0088f092 JE 0x88f0a8 */
    c->eip = 0x88f092u; recomp_jump(c, 0x88f094u); return;
}
__attribute__((noinline)) void fn_0088f094(X86 *RECOMP_CTX c) {
    {   /* 0088f094 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f096u; recomp_jump(c, 0x88f0a0u); return; }  /* 0088f096 JE 0x88f0a0 */
    c->eip = 0x88f096u; recomp_jump(c, 0x88f098u); return;
}
__attribute__((noinline)) void fn_0088f098(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x140u));  /* 0088f098 MOV EAX,dword ptr [EDI + 0x140] */
    c->eip = 0x88f09eu; recomp_jump(c, 0x88f0bau); return;  /* 0088f09e JMP 0x88f0ba */
}
__attribute__((noinline)) void fn_0088f0a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x138u));  /* 0088f0a0 MOV EAX,dword ptr [EDI + 0x138] */
    c->eip = 0x88f0a6u; recomp_jump(c, 0x88f0bau); return;  /* 0088f0a6 JMP 0x88f0ba */
}
__attribute__((noinline)) void fn_0088f0a8(X86 *RECOMP_CTX c) {
    {   /* 0088f0a8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f0aau; recomp_jump(c, 0x88f0b4u); return; }  /* 0088f0aa JE 0x88f0b4 */
    c->eip = 0x88f0aau; recomp_jump(c, 0x88f0acu); return;
}
__attribute__((noinline)) void fn_0088f0ac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x13cu));  /* 0088f0ac MOV EAX,dword ptr [EDI + 0x13c] */
    c->eip = 0x88f0b2u; recomp_jump(c, 0x88f0bau); return;  /* 0088f0b2 JMP 0x88f0ba */
}
__attribute__((noinline)) void fn_0088f0b4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x134u));  /* 0088f0b4 MOV EAX,dword ptr [EDI + 0x134] */
    c->eip = 0x88f0b4u; recomp_jump(c, 0x88f0bau); return;
}
__attribute__((noinline)) void fn_0088f0ba(X86 *RECOMP_CTX c) {
    {   /* 0088f0ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f0bb CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f0c0u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x88f0bbu; recomp_jump(c, 0x88f0c0u); return;
}
__attribute__((noinline)) void fn_0088f0c0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f3a0u);  /* 0088f0c0 MOV EDX,dword ptr [0xb4f3a0] */
    c->r[0] = rd32((c->r[7] + c->r[2] * 4u + 0x14cu));  /* 0088f0c6 MOV EAX,dword ptr [EDI + EDX*0x4 + 0x14c] */
    {   /* 0088f0cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0088f0ce MOV ECX,ESI */
    {   /* 0088f0d0 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f0d5u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x88f0d0u; recomp_jump(c, 0x88f0d5u); return;
}
__attribute__((noinline)) void fn_0088f0d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0088f0d5 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0088f0d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f0dau; recomp_jump(c, 0x88f0e4u); return; }  /* 0088f0da JNE 0x88f0e4 */
    c->eip = 0x88f0dau; recomp_jump(c, 0x88f0dcu); return;
}
__attribute__((noinline)) void fn_0088f0dc(X86 *RECOMP_CTX c) {
    {   /* 0088f0dc CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f0e1u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88f0dcu; recomp_jump(c, 0x88f0e1u); return;
}
__attribute__((noinline)) void fn_0088f0e1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0088f0e1 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x88f0e1u; recomp_jump(c, 0x88f0e4u); return;
}
__attribute__((noinline)) void fn_0088f0e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0088f0e4 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0088f0e7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f0e9 PUSH 0x3f */
        uint32_t v_ = 0x3fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f0eb PUSH 0x98 */
        uint32_t v_ = 0x98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f0f0 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f0f5u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88f0f0u; recomp_jump(c, 0x88f0f5u); return;
}
__attribute__((noinline)) void fn_0088f0f5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0088f0f5 MOV EAX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32(c->r[0]);  /* 0088f0f8 MOV EAX,dword ptr [EAX] */
    {   /* 0088f0fa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f0fcu; recomp_jump(c, 0x88f10du); return; }  /* 0088f0fc JE 0x88f10d */
    c->eip = 0x88f0fcu; recomp_jump(c, 0x88f0feu); return;
}
__attribute__((noinline)) void fn_0088f0fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x5cu));  /* 0088f0fe MOV ECX,dword ptr [EAX + 0x5c] */
    c->r[5] = c->r[0];  /* 0088f101 MOV EBP,EAX */
    {   /* 0088f103 INC ECX */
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
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[5]));  /* 0088f104 MOV dword ptr [ESP + 0x50],EBP */
    wr32((c->r[0] + 0x5cu), (uint32_t)(c->r[1]));  /* 0088f108 MOV dword ptr [EAX + 0x5c],ECX */
    c->eip = 0x88f10bu; recomp_jump(c, 0x88f111u); return;  /* 0088f10b JMP 0x88f111 */
}
__attribute__((noinline)) void fn_0088f10d(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x50u));  /* 0088f10d MOV EBP,dword ptr [ESP + 0x50] */
    c->eip = 0x88f10du; recomp_jump(c, 0x88f111u); return;
}
__attribute__((noinline)) void fn_0088f111(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0088f111 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0088f115 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0088f116 MOV ECX,EBP */
    {   /* 0088f118 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f11du);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x88f118u; recomp_jump(c, 0x88f11du); return;
}
__attribute__((noinline)) void fn_0088f11d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 0088f11d MOV EDX,dword ptr [ESI + 0x24] */
    c->r[3] = rd32((c->r[2] + 0x4u));  /* 0088f120 MOV EBX,dword ptr [EDX + 0x4] */
    {   /* 0088f123 CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x88f125u; recomp_jump(c, 0x88f144u); return; }  /* 0088f125 JE 0x88f144 */
    c->eip = 0x88f125u; recomp_jump(c, 0x88f127u); return;
}
__attribute__((noinline)) void fn_0088f127(X86 *RECOMP_CTX c) {
    {   /* 0088f127 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f129u; recomp_jump(c, 0x88f137u); return; }  /* 0088f129 JE 0x88f137 */
    c->eip = 0x88f129u; recomp_jump(c, 0x88f12bu); return;
}
__attribute__((noinline)) void fn_0088f12b(X86 *RECOMP_CTX c) {
    {   /* 0088f12b DEC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x88f12eu; recomp_jump(c, 0x88f137u); return; }  /* 0088f12e JNE 0x88f137 */
    c->eip = 0x88f12eu; recomp_jump(c, 0x88f130u); return;
}
__attribute__((noinline)) void fn_0088f130(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0088f130 MOV ECX,EBP */
    {   /* 0088f132 CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f137u);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x88f132u; recomp_jump(c, 0x88f137u); return;
}
__attribute__((noinline)) void fn_0088f137(X86 *RECOMP_CTX c) {
    {   /* 0088f137 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[3];  /* 0088f139 MOV EBP,EBX */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[5]));  /* 0088f13b MOV dword ptr [ESP + 0x50],EBP */
    if (c->eflags_zf) { c->eip = 0x88f13fu; recomp_jump(c, 0x88f144u); return; }  /* 0088f13f JE 0x88f144 */
    c->eip = 0x88f13fu; recomp_jump(c, 0x88f141u); return;
}
__attribute__((noinline)) void fn_0088f141(X86 *RECOMP_CTX c) {
    {   /* 0088f141 INC dword ptr [EBX + 0x5c] */
        uint32_t ad_ = (c->r[3] + 0x5cu);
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
    c->eip = 0x88f141u; recomp_jump(c, 0x88f144u); return;
}
__attribute__((noinline)) void fn_0088f144(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f1a8u);  /* 0088f144 MOV EAX,dword ptr [0xb4f1a8] */
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 0088f149 MOV ECX,dword ptr [EAX + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 0088f14c MOV EDX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[2] + 0x114u));  /* 0088f14e MOV ECX,dword ptr [EDX + 0x114] */
    {   /* 0088f154 CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f159u);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x88f154u; recomp_jump(c, 0x88f159u); return;
}
__attribute__((noinline)) void fn_0088f159(X86 *RECOMP_CTX c) {
    {   /* 0088f159 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0088f15a MOV ECX,EBP */
    {   /* 0088f15c CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f161u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x88f15cu; recomp_jump(c, 0x88f161u); return;
}
__attribute__((noinline)) void fn_0088f161(X86 *RECOMP_CTX c) {
    c->eip = 0x88f161u; recomp_jump(c, 0x88f46fu); return;  /* 0088f161 JMP 0x88f46f */
}
__attribute__((noinline)) void fn_0088f166(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f5a8u)) & 0xffu);  /* 0088f166 MOV AL,byte ptr [0xb4f5a8] */
    {   /* 0088f16b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f16du; recomp_jump(c, 0x88f17fu); return; }  /* 0088f16d JE 0x88f17f */
    c->eip = 0x88f16du; recomp_jump(c, 0x88f16fu); return;
}
__attribute__((noinline)) void fn_0088f16f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0088f16f MOV ECX,EBX */
    {   /* 0088f171 CALL 0x87f830 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f176u);
        recomp_call(c, 0x87f830u);
    }
    c->eip = 0x88f171u; recomp_jump(c, 0x88f176u); return;
}
__attribute__((noinline)) void fn_0088f176(X86 *RECOMP_CTX c) {
    {   /* 0088f176 TEST AX,AX */
        uint32_t r_ = ((uint16_t)c->r[0] & (uint16_t)c->r[0]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f179u; recomp_jump(c, 0x88f322u); return; }  /* 0088f179 JNE 0x88f322 */
    c->eip = 0x88f179u; recomp_jump(c, 0x88f17fu); return;
}
__attribute__((noinline)) void fn_0088f17f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x7cu));  /* 0088f17f MOV EAX,dword ptr [EDI + 0x7c] */
    {   /* 0088f182 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f184u; recomp_jump(c, 0x88f193u); return; }  /* 0088f184 JE 0x88f193 */
    c->eip = 0x88f184u; recomp_jump(c, 0x88f186u); return;
}
__attribute__((noinline)) void fn_0088f186(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0088f186 MOV ESI,EAX */
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 0088f188 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 0088f18b INC EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0088f18c MOV dword ptr [ESP + 0x14],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 0088f190 MOV dword ptr [ESI + 0x60],EAX */
    c->eip = 0x88f190u; recomp_jump(c, 0x88f193u); return;
}
__attribute__((noinline)) void fn_0088f193(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0088f193 MOV EAX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32(c->r[0]);  /* 0088f196 MOV EAX,dword ptr [EAX] */
    {   /* 0088f198 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f19au; recomp_jump(c, 0x88f1a7u); return; }  /* 0088f19a JE 0x88f1a7 */
    c->eip = 0x88f19au; recomp_jump(c, 0x88f19cu); return;
}
__attribute__((noinline)) void fn_0088f19c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x5cu));  /* 0088f19c MOV ECX,dword ptr [EAX + 0x5c] */
    {   /* 0088f19f INC ECX */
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
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 0088f1a0 MOV dword ptr [ESP + 0x50],EAX */
    wr32((c->r[0] + 0x5cu), (uint32_t)(c->r[1]));  /* 0088f1a4 MOV dword ptr [EAX + 0x5c],ECX */
    c->eip = 0x88f1a4u; recomp_jump(c, 0x88f1a7u); return;
}
__attribute__((noinline)) void fn_0088f1a7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0088f1a7 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0088f1ab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 0088f1ac MOV ECX,dword ptr [ESP + 0x54] */
    {   /* 0088f1b0 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f1b5u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x88f1b0u; recomp_jump(c, 0x88f1b5u); return;
}
__attribute__((noinline)) void fn_0088f1b5(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0088f1b5 MOV BL,byte ptr [ESP + 0x12] */
    {   /* 0088f1b9 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f1bbu; recomp_jump(c, 0x88f1fcu); return; }  /* 0088f1bb JE 0x88f1fc */
    c->eip = 0x88f1bbu; recomp_jump(c, 0x88f1bdu); return;
}
__attribute__((noinline)) void fn_0088f1bd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 0088f1bd MOV EDX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 0088f1c0 MOV EAX,dword ptr [EDX + 0x4] */
    {   /* 0088f1c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 0088f1c4 LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 0088f1c8 CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f1cdu);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x88f1c8u; recomp_jump(c, 0x88f1cdu); return;
}
__attribute__((noinline)) void fn_0088f1cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f414u);  /* 0088f1cd MOV EAX,dword ptr [0xb4f414] */
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 0088f1d2 MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 0088f1d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f1d7 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f1dcu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x88f1d7u; recomp_jump(c, 0x88f1dcu); return;
}
__attribute__((noinline)) void fn_0088f1dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0088f1dc MOV ECX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0088f1df MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0088f1e2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 0088f1e3 LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 0088f1e7 CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f1ecu);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x88f1e7u; recomp_jump(c, 0x88f1ecu); return;
}
__attribute__((noinline)) void fn_0088f1ec(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f3c8u);  /* 0088f1ec MOV EDX,dword ptr [0xb4f3c8] */
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 0088f1f2 MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 0088f1f6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f1f7 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f1fcu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x88f1f7u; recomp_jump(c, 0x88f1fcu); return;
}
__attribute__((noinline)) void fn_0088f1fc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0088f1fc MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0088f200 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 0088f202 MOV AL,byte ptr [ESP + 0x11] */
    if (c->eflags_zf) { c->eip = 0x88f206u; recomp_jump(c, 0x88f260u); return; }  /* 0088f206 JE 0x88f260 */
    c->eip = 0x88f206u; recomp_jump(c, 0x88f208u); return;
}
__attribute__((noinline)) void fn_0088f208(X86 *RECOMP_CTX c) {
    {   /* 0088f208 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f20au; recomp_jump(c, 0x88f242u); return; }  /* 0088f20a JE 0x88f242 */
    c->eip = 0x88f20au; recomp_jump(c, 0x88f20cu); return;
}
__attribute__((noinline)) void fn_0088f20c(X86 *RECOMP_CTX c) {
    {   /* 0088f20c TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f20eu; recomp_jump(c, 0x88f233u); return; }  /* 0088f20e JNE 0x88f233 */
    c->eip = 0x88f20eu; recomp_jump(c, 0x88f210u); return;
}
__attribute__((noinline)) void fn_0088f210(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f210 MOVZX EAX,BP */
    c->r[0] = rd32((c->r[7] + c->r[0] * 4u + 0xa0u));  /* 0088f213 MOV EAX,dword ptr [EDI + EAX*0x4 + 0xa0] */
    c->eip = 0x88f213u; recomp_jump(c, 0x88f21au); return;
}
__attribute__((noinline)) void fn_0088f21a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0088f21a MOV ECX,ESI */
    c->eip = 0x88f21au; recomp_jump(c, 0x88f21cu); return;
}
__attribute__((noinline)) void fn_0088f21c(X86 *RECOMP_CTX c) {
    {   /* 0088f21c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f21d CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f222u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x88f21du; recomp_jump(c, 0x88f222u); return;
}
__attribute__((noinline)) void fn_0088f222(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x18u)));  /* 0088f222 MOVZX EAX,word ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[7] + c->r[0] * 4u + 0x134u));  /* 0088f227 MOV EAX,dword ptr [EDI + EAX*0x4 + 0x134] */
    c->eip = 0x88f22eu; recomp_jump(c, 0x88f443u); return;  /* 0088f22e JMP 0x88f443 */
}
__attribute__((noinline)) void fn_0088f233(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f233 MOVZX ECX,BP */
    c->r[0] = rd32((c->r[7] + c->r[1] * 4u + 0xc0u));  /* 0088f236 MOV EAX,dword ptr [EDI + ECX*0x4 + 0xc0] */
    c->eip = 0x88f23du; recomp_jump(c, 0x88f2c3u); return;  /* 0088f23d JMP 0x88f2c3 */
}
__attribute__((noinline)) void fn_0088f242(X86 *RECOMP_CTX c) {
    {   /* 0088f242 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0088f244 MOV ECX,ESI */
    if (!c->eflags_zf) { c->eip = 0x88f246u; recomp_jump(c, 0x88f254u); return; }  /* 0088f246 JNE 0x88f254 */
    c->eip = 0x88f246u; recomp_jump(c, 0x88f248u); return;
}
__attribute__((noinline)) void fn_0088f248(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f248 MOVZX EDX,BP */
    c->r[0] = rd32((c->r[7] + c->r[2] * 4u + 0x98u));  /* 0088f24b MOV EAX,dword ptr [EDI + EDX*0x4 + 0x98] */
    c->eip = 0x88f252u; recomp_jump(c, 0x88f21cu); return;  /* 0088f252 JMP 0x88f21c */
}
__attribute__((noinline)) void fn_0088f254(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f254 MOVZX EAX,BP */
    c->r[0] = rd32((c->r[7] + c->r[0] * 4u + 0xb8u));  /* 0088f257 MOV EAX,dword ptr [EDI + EAX*0x4 + 0xb8] */
    c->eip = 0x88f25eu; recomp_jump(c, 0x88f2c5u); return;  /* 0088f25e JMP 0x88f2c5 */
}
__attribute__((noinline)) void fn_0088f260(X86 *RECOMP_CTX c) {
    {   /* 0088f260 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0088f262 MOV AL,byte ptr [ESP + 0x10] */
    if (c->eflags_zf) { c->eip = 0x88f266u; recomp_jump(c, 0x88f296u); return; }  /* 0088f266 JE 0x88f296 */
    c->eip = 0x88f266u; recomp_jump(c, 0x88f268u); return;
}
__attribute__((noinline)) void fn_0088f268(X86 *RECOMP_CTX c) {
    {   /* 0088f268 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f26au; recomp_jump(c, 0x88f278u); return; }  /* 0088f26a JE 0x88f278 */
    c->eip = 0x88f26au; recomp_jump(c, 0x88f26cu); return;
}
__attribute__((noinline)) void fn_0088f26c(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f26c MOVZX ECX,BP */
    c->r[0] = rd32((c->r[7] + c->r[1] * 4u + 0xd8u));  /* 0088f26f MOV EAX,dword ptr [EDI + ECX*0x4 + 0xd8] */
    c->eip = 0x88f276u; recomp_jump(c, 0x88f2c3u); return;  /* 0088f276 JMP 0x88f2c3 */
}
__attribute__((noinline)) void fn_0088f278(X86 *RECOMP_CTX c) {
    {   /* 0088f278 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0088f27a MOV ECX,ESI */
    if (!c->eflags_zf) { c->eip = 0x88f27cu; recomp_jump(c, 0x88f28au); return; }  /* 0088f27c JNE 0x88f28a */
    c->eip = 0x88f27cu; recomp_jump(c, 0x88f27eu); return;
}
__attribute__((noinline)) void fn_0088f27e(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f27e MOVZX EDX,BP */
    c->r[0] = rd32((c->r[7] + c->r[2] * 4u + 0x9cu));  /* 0088f281 MOV EAX,dword ptr [EDI + EDX*0x4 + 0x9c] */
    c->eip = 0x88f288u; recomp_jump(c, 0x88f21cu); return;  /* 0088f288 JMP 0x88f21c */
}
__attribute__((noinline)) void fn_0088f28a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f28a MOVZX EAX,BP */
    c->r[0] = rd32((c->r[7] + c->r[0] * 4u + 0xbcu));  /* 0088f28d MOV EAX,dword ptr [EDI + EAX*0x4 + 0xbc] */
    c->eip = 0x88f294u; recomp_jump(c, 0x88f2c5u); return;  /* 0088f294 JMP 0x88f2c5 */
}
__attribute__((noinline)) void fn_0088f296(X86 *RECOMP_CTX c) {
    {   /* 0088f296 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f298u; recomp_jump(c, 0x88f2a6u); return; }  /* 0088f298 JE 0x88f2a6 */
    c->eip = 0x88f298u; recomp_jump(c, 0x88f29au); return;
}
__attribute__((noinline)) void fn_0088f29a(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f29a MOVZX ECX,BP */
    c->r[0] = rd32((c->r[7] + c->r[1] * 4u + 0xd4u));  /* 0088f29d MOV EAX,dword ptr [EDI + ECX*0x4 + 0xd4] */
    c->eip = 0x88f2a4u; recomp_jump(c, 0x88f2c3u); return;  /* 0088f2a4 JMP 0x88f2c3 */
}
__attribute__((noinline)) void fn_0088f2a6(X86 *RECOMP_CTX c) {
    {   /* 0088f2a6 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f2a8u; recomp_jump(c, 0x88f2b9u); return; }  /* 0088f2a8 JNE 0x88f2b9 */
    c->eip = 0x88f2a8u; recomp_jump(c, 0x88f2aau); return;
}
__attribute__((noinline)) void fn_0088f2aa(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f2aa MOVZX EDX,BP */
    c->r[0] = rd32((c->r[7] + c->r[2] * 4u + 0x94u));  /* 0088f2ad MOV EAX,dword ptr [EDI + EDX*0x4 + 0x94] */
    c->eip = 0x88f2b4u; recomp_jump(c, 0x88f21au); return;  /* 0088f2b4 JMP 0x88f21a */
}
__attribute__((noinline)) void fn_0088f2b9(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f2b9 MOVZX EAX,BP */
    c->r[0] = rd32((c->r[7] + c->r[0] * 4u + 0xb4u));  /* 0088f2bc MOV EAX,dword ptr [EDI + EAX*0x4 + 0xb4] */
    c->eip = 0x88f2bcu; recomp_jump(c, 0x88f2c3u); return;
}
__attribute__((noinline)) void fn_0088f2c3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0088f2c3 MOV ECX,ESI */
    c->eip = 0x88f2c3u; recomp_jump(c, 0x88f2c5u); return;
}
__attribute__((noinline)) void fn_0088f2c5(X86 *RECOMP_CTX c) {
    {   /* 0088f2c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f2c6 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f2cbu);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x88f2c6u; recomp_jump(c, 0x88f2cbu); return;
}
__attribute__((noinline)) void fn_0088f2cb(X86 *RECOMP_CTX c) {
    {   /* 0088f2cb TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f2cdu; recomp_jump(c, 0x88f222u); return; }  /* 0088f2cd JE 0x88f222 */
    c->eip = 0x88f2cdu; recomp_jump(c, 0x88f2d3u); return;
}
__attribute__((noinline)) void fn_0088f2d3(X86 *RECOMP_CTX c) {
    {   /* 0088f2d3 CMP word ptr [ESP + 0x18],0x0 */
        uint32_t ad_ = (c->r[4] + 0x18u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f2d9u; recomp_jump(c, 0x88f222u); return; }  /* 0088f2d9 JE 0x88f222 */
    c->eip = 0x88f2d9u; recomp_jump(c, 0x88f2dfu); return;
}
__attribute__((noinline)) void fn_0088f2df(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x144u));  /* 0088f2df MOV EAX,dword ptr [EDI + 0x144] */
    {   /* 0088f2e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0088f2e6 MOV ECX,ESI */
    {   /* 0088f2e8 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f2edu);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x88f2e8u; recomp_jump(c, 0x88f2edu); return;
}
__attribute__((noinline)) void fn_0088f2ed(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb513ccu));  /* 0088f2ed FLD float ptr [0xb513cc] */
    fpush(c, (double)rdf32(0xb513c8u));  /* 0088f2f3 FLD float ptr [0xb513c8] */
    c->r[1] = rd32(0xad252cu);  /* 0088f2f9 MOV ECX,dword ptr [0xad252c] */
    c->r[2] = rd32(0xb513d4u);  /* 0088f2ff MOV EDX,dword ptr [0xb513d4] */
    {   /* 0088f305 FSTP float ptr [0xb529f8] */
        wrf32(0xb529f8u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(0xb52a00u, (uint32_t)(c->r[1]));  /* 0088f30b MOV dword ptr [0xb52a00],ECX */
    {   /* 0088f311 FSTP float ptr [0xb529fc] */
        wrf32(0xb529fcu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(0xb52a04u, (uint32_t)(c->r[2]));  /* 0088f317 MOV dword ptr [0xb52a04],EDX */
    c->eip = 0x88f31du; recomp_jump(c, 0x88f44bu); return;  /* 0088f31d JMP 0x88f44b */
}
__attribute__((noinline)) void fn_0088f322(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x80u));  /* 0088f322 MOV EAX,dword ptr [EDI + 0x80] */
    {   /* 0088f328 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f32au; recomp_jump(c, 0x88f339u); return; }  /* 0088f32a JE 0x88f339 */
    c->eip = 0x88f32au; recomp_jump(c, 0x88f32cu); return;
}
__attribute__((noinline)) void fn_0088f32c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0088f32c MOV ESI,EAX */
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 0088f32e MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 0088f331 INC EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0088f332 MOV dword ptr [ESP + 0x14],ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 0088f336 MOV dword ptr [ESI + 0x60],EAX */
    c->eip = 0x88f336u; recomp_jump(c, 0x88f339u); return;
}
__attribute__((noinline)) void fn_0088f339(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0088f339 MOV ECX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32(c->r[1]);  /* 0088f33c MOV EAX,dword ptr [ECX] */
    {   /* 0088f33e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f340u; recomp_jump(c, 0x88f34du); return; }  /* 0088f340 JE 0x88f34d */
    c->eip = 0x88f340u; recomp_jump(c, 0x88f342u); return;
}
__attribute__((noinline)) void fn_0088f342(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x5cu));  /* 0088f342 MOV ECX,dword ptr [EAX + 0x5c] */
    {   /* 0088f345 INC ECX */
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
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 0088f346 MOV dword ptr [ESP + 0x50],EAX */
    wr32((c->r[0] + 0x5cu), (uint32_t)(c->r[1]));  /* 0088f34a MOV dword ptr [EAX + 0x5c],ECX */
    c->eip = 0x88f34au; recomp_jump(c, 0x88f34du); return;
}
__attribute__((noinline)) void fn_0088f34d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0088f34d MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 0088f351 MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 0088f355 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f356 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f35bu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x88f356u; recomp_jump(c, 0x88f35bu); return;
}
__attribute__((noinline)) void fn_0088f35b(X86 *RECOMP_CTX c) {
    {   /* 0088f35b CMP dword ptr [0xb4f240],0x2 */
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
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0088f362 MOV EAX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0088f365 MOV EAX,dword ptr [EAX + 0x4] */
    c->r[1] = (c->r[4] + 0x50u);  /* 0088f368 LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 0088f36c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x88f36du; recomp_jump(c, 0x88f3cdu); return; }  /* 0088f36d JL 0x88f3cd */
    c->eip = 0x88f36du; recomp_jump(c, 0x88f36fu); return;
}
__attribute__((noinline)) void fn_0088f36f(X86 *RECOMP_CTX c) {
    {   /* 0088f36f CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f374u);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x88f36fu; recomp_jump(c, 0x88f374u); return;
}
__attribute__((noinline)) void fn_0088f374(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f420u);  /* 0088f374 MOV ECX,dword ptr [0xb4f420] */
    {   /* 0088f37a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 0088f37b MOV ECX,dword ptr [ESP + 0x54] */
    {   /* 0088f37f CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f384u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x88f37fu; recomp_jump(c, 0x88f384u); return;
}
__attribute__((noinline)) void fn_0088f384(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0088f384 MOV BL,byte ptr [ESP + 0x12] */
    {   /* 0088f388 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f38au; recomp_jump(c, 0x88f405u); return; }  /* 0088f38a JE 0x88f405 */
    c->eip = 0x88f38au; recomp_jump(c, 0x88f38cu); return;
}
__attribute__((noinline)) void fn_0088f38c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 0088f38c MOV EDX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0088f38f MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 0088f392 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 0088f393 LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 0088f397 CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f39cu);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x88f397u; recomp_jump(c, 0x88f39cu); return;
}
__attribute__((noinline)) void fn_0088f39c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f414u);  /* 0088f39c MOV EAX,dword ptr [0xb4f414] */
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 0088f3a1 MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 0088f3a5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f3a6 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f3abu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x88f3a6u; recomp_jump(c, 0x88f3abu); return;
}
__attribute__((noinline)) void fn_0088f3ab(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0088f3ab MOV ECX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0088f3ae MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0088f3b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 0088f3b2 LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 0088f3b6 CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f3bbu);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x88f3b6u; recomp_jump(c, 0x88f3bbu); return;
}
__attribute__((noinline)) void fn_0088f3bb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4f3c8u);  /* 0088f3bb MOV EDX,dword ptr [0xb4f3c8] */
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 0088f3c1 MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 0088f3c5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f3c6 CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f3cbu);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x88f3c6u; recomp_jump(c, 0x88f3cbu); return;
}
__attribute__((noinline)) void fn_0088f3cb(X86 *RECOMP_CTX c) {
    c->eip = 0x88f3cbu; recomp_jump(c, 0x88f405u); return;  /* 0088f3cb JMP 0x88f405 */
}
__attribute__((noinline)) void fn_0088f3cd(X86 *RECOMP_CTX c) {
    {   /* 0088f3cd CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f3d2u);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x88f3cdu; recomp_jump(c, 0x88f3d2u); return;
}
__attribute__((noinline)) void fn_0088f3d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f420u);  /* 0088f3d2 MOV ECX,dword ptr [0xb4f420] */
    {   /* 0088f3d8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 0088f3d9 MOV ECX,dword ptr [ESP + 0x54] */
    {   /* 0088f3dd CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f3e2u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x88f3ddu; recomp_jump(c, 0x88f3e2u); return;
}
__attribute__((noinline)) void fn_0088f3e2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x24u));  /* 0088f3e2 MOV EDX,dword ptr [ESI + 0x24] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0088f3e5 MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 0088f3e8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 0088f3e9 LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 0088f3ed CALL 0x85d9c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f3f2u);
        recomp_call(c, 0x85d9c0u);
    }
    c->eip = 0x88f3edu; recomp_jump(c, 0x88f3f2u); return;
}
__attribute__((noinline)) void fn_0088f3f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f3e0u);  /* 0088f3f2 MOV EAX,dword ptr [0xb4f3e0] */
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 0088f3f7 MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 0088f3fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f3fc CALL 0x6d15a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f401u);
        recomp_call(c, 0x6d15a0u);
    }
    c->eip = 0x88f3fcu; recomp_jump(c, 0x88f401u); return;
}
__attribute__((noinline)) void fn_0088f401(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[4] + 0x12u))) & 0xffu);  /* 0088f401 MOV BL,byte ptr [ESP + 0x12] */
    c->eip = 0x88f401u; recomp_jump(c, 0x88f405u); return;
}
__attribute__((noinline)) void fn_0088f405(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0088f405 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0088f409 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x11u))) & 0xffu);  /* 0088f40b MOV AL,byte ptr [ESP + 0x11] */
    if (c->eflags_zf) { c->eip = 0x88f40fu; recomp_jump(c, 0x88f539u); return; }  /* 0088f40f JE 0x88f539 */
    c->eip = 0x88f40fu; recomp_jump(c, 0x88f415u); return;
}
__attribute__((noinline)) void fn_0088f415(X86 *RECOMP_CTX c) {
    {   /* 0088f415 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f417u; recomp_jump(c, 0x88f51au); return; }  /* 0088f417 JE 0x88f51a */
    c->eip = 0x88f417u; recomp_jump(c, 0x88f41du); return;
}
__attribute__((noinline)) void fn_0088f41d(X86 *RECOMP_CTX c) {
    {   /* 0088f41d TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f41fu; recomp_jump(c, 0x88f50bu); return; }  /* 0088f41f JNE 0x88f50b */
    c->eip = 0x88f41fu; recomp_jump(c, 0x88f425u); return;
}
__attribute__((noinline)) void fn_0088f425(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f425 MOVZX ECX,BP */
    c->r[0] = rd32((c->r[7] + c->r[1] * 4u + 0xb0u));  /* 0088f428 MOV EAX,dword ptr [EDI + ECX*0x4 + 0xb0] */
    c->eip = 0x88f428u; recomp_jump(c, 0x88f42fu); return;
}
__attribute__((noinline)) void fn_0088f42f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0088f42f MOV ECX,ESI */
    {   /* 0088f431 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f432 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f437u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x88f432u; recomp_jump(c, 0x88f437u); return;
}
__attribute__((noinline)) void fn_0088f437(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x18u)));  /* 0088f437 MOVZX ECX,word ptr [ESP + 0x18] */
    c->r[0] = rd32((c->r[7] + c->r[1] * 4u + 0x138u));  /* 0088f43c MOV EAX,dword ptr [EDI + ECX*0x4 + 0x138] */
    c->eip = 0x88f43cu; recomp_jump(c, 0x88f443u); return;
}
__attribute__((noinline)) void fn_0088f443(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0088f443 MOV ECX,ESI */
    {   /* 0088f445 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f446 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f44bu);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x88f446u; recomp_jump(c, 0x88f44bu); return;
}
__attribute__((noinline)) void fn_0088f44b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0088f44b MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0088f44e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f450u; recomp_jump(c, 0x88f45au); return; }  /* 0088f450 JNE 0x88f45a */
    c->eip = 0x88f450u; recomp_jump(c, 0x88f452u); return;
}
__attribute__((noinline)) void fn_0088f452(X86 *RECOMP_CTX c) {
    {   /* 0088f452 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f457u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88f452u; recomp_jump(c, 0x88f457u); return;
}
__attribute__((noinline)) void fn_0088f457(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0088f457 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x88f457u; recomp_jump(c, 0x88f45au); return;
}
__attribute__((noinline)) void fn_0088f45a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0088f45a MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0088f45d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f45f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f461 PUSH 0x98 */
        uint32_t v_ = 0x98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f466 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f46bu);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88f466u; recomp_jump(c, 0x88f46bu); return;
}
__attribute__((noinline)) void fn_0088f46b(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x50u));  /* 0088f46b MOV EBP,dword ptr [ESP + 0x50] */
    c->eip = 0x88f46bu; recomp_jump(c, 0x88f46fu); return;
}
__attribute__((noinline)) void fn_0088f46f(X86 *RECOMP_CTX c) {
    {   /* 0088f46f CMP word ptr [0xb4f194],0x4 */
        uint32_t ad_ = 0xb4f194u;
        uint32_t a_ = rd16(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0088f477 MOV EAX,dword ptr [ESI + 0x30] */
    if (!c->eflags_zf) { c->eip = 0x88f47au; recomp_jump(c, 0x88f5fau); return; }  /* 0088f47a JNE 0x88f5fa */
    c->eip = 0x88f47au; recomp_jump(c, 0x88f480u); return;
}
__attribute__((noinline)) void fn_0088f480(X86 *RECOMP_CTX c) {
    {   /* 0088f480 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f482u; recomp_jump(c, 0x88f48cu); return; }  /* 0088f482 JNE 0x88f48c */
    c->eip = 0x88f482u; recomp_jump(c, 0x88f484u); return;
}
__attribute__((noinline)) void fn_0088f484(X86 *RECOMP_CTX c) {
    {   /* 0088f484 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f489u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88f484u; recomp_jump(c, 0x88f489u); return;
}
__attribute__((noinline)) void fn_0088f489(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0088f489 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x88f489u; recomp_jump(c, 0x88f48cu); return;
}
__attribute__((noinline)) void fn_0088f48c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0088f48c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0088f48f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f491 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f493 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f495 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f49au);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88f495u; recomp_jump(c, 0x88f49au); return;
}
__attribute__((noinline)) void fn_0088f49a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0088f49a MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0088f49d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f49fu; recomp_jump(c, 0x88f4a9u); return; }  /* 0088f49f JNE 0x88f4a9 */
    c->eip = 0x88f49fu; recomp_jump(c, 0x88f4a1u); return;
}
__attribute__((noinline)) void fn_0088f4a1(X86 *RECOMP_CTX c) {
    {   /* 0088f4a1 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f4a6u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88f4a1u; recomp_jump(c, 0x88f4a6u); return;
}
__attribute__((noinline)) void fn_0088f4a6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0088f4a6 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x88f4a6u; recomp_jump(c, 0x88f4a9u); return;
}
__attribute__((noinline)) void fn_0088f4a9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0088f4a9 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0088f4ac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f4ae PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f4b0 PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f4b2 CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f4b7u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88f4b2u; recomp_jump(c, 0x88f4b7u); return;
}
__attribute__((noinline)) void fn_0088f4b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0088f4b7 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0088f4ba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f4bcu; recomp_jump(c, 0x88f4c6u); return; }  /* 0088f4bc JNE 0x88f4c6 */
    c->eip = 0x88f4bcu; recomp_jump(c, 0x88f4beu); return;
}
__attribute__((noinline)) void fn_0088f4be(X86 *RECOMP_CTX c) {
    {   /* 0088f4be CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f4c3u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88f4beu; recomp_jump(c, 0x88f4c3u); return;
}
__attribute__((noinline)) void fn_0088f4c3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0088f4c3 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x88f4c3u; recomp_jump(c, 0x88f4c6u); return;
}
__attribute__((noinline)) void fn_0088f4c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0088f4c6 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0088f4c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f4cb PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f4cd PUSH 0x37 */
        uint32_t v_ = 0x37u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f4cf CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f4d4u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88f4cfu; recomp_jump(c, 0x88f4d4u); return;
}
__attribute__((noinline)) void fn_0088f4d4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0088f4d4 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0088f4d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f4d9u; recomp_jump(c, 0x88f4e3u); return; }  /* 0088f4d9 JNE 0x88f4e3 */
    c->eip = 0x88f4d9u; recomp_jump(c, 0x88f4dbu); return;
}
__attribute__((noinline)) void fn_0088f4db(X86 *RECOMP_CTX c) {
    {   /* 0088f4db CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f4e0u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88f4dbu; recomp_jump(c, 0x88f4e0u); return;
}
__attribute__((noinline)) void fn_0088f4e0(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0088f4e0 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x88f4e0u; recomp_jump(c, 0x88f4e3u); return;
}
__attribute__((noinline)) void fn_0088f4e3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0088f4e3 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0088f4e6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f4e8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f4ea PUSH 0x35 */
        uint32_t v_ = 0x35u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f4ec CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f4f1u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88f4ecu; recomp_jump(c, 0x88f4f1u); return;
}
__attribute__((noinline)) void fn_0088f4f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0088f4f1 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0088f4f4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f4f6u; recomp_jump(c, 0x88f500u); return; }  /* 0088f4f6 JNE 0x88f500 */
    c->eip = 0x88f4f6u; recomp_jump(c, 0x88f4f8u); return;
}
__attribute__((noinline)) void fn_0088f4f8(X86 *RECOMP_CTX c) {
    {   /* 0088f4f8 CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f4fdu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88f4f8u; recomp_jump(c, 0x88f4fdu); return;
}
__attribute__((noinline)) void fn_0088f4fd(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0088f4fd MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x88f4fdu; recomp_jump(c, 0x88f500u); return;
}
__attribute__((noinline)) void fn_0088f500(X86 *RECOMP_CTX c) {
    {   /* 0088f500 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f502 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f504 PUSH 0x36 */
        uint32_t v_ = 0x36u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x88f506u; recomp_jump(c, 0x88f60cu); return;  /* 0088f506 JMP 0x88f60c */
}
__attribute__((noinline)) void fn_0088f50b(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f50b MOVZX EDX,BP */
    c->r[0] = rd32((c->r[7] + c->r[2] * 4u + 0xd0u));  /* 0088f50e MOV EAX,dword ptr [EDI + EDX*0x4 + 0xd0] */
    c->eip = 0x88f515u; recomp_jump(c, 0x88f59du); return;  /* 0088f515 JMP 0x88f59d */
}
__attribute__((noinline)) void fn_0088f51a(X86 *RECOMP_CTX c) {
    {   /* 0088f51a TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f51cu; recomp_jump(c, 0x88f52du); return; }  /* 0088f51c JNE 0x88f52d */
    c->eip = 0x88f51cu; recomp_jump(c, 0x88f51eu); return;
}
__attribute__((noinline)) void fn_0088f51e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f51e MOVZX EAX,BP */
    c->r[0] = rd32((c->r[7] + c->r[0] * 4u + 0xa8u));  /* 0088f521 MOV EAX,dword ptr [EDI + EAX*0x4 + 0xa8] */
    c->eip = 0x88f528u; recomp_jump(c, 0x88f42fu); return;  /* 0088f528 JMP 0x88f42f */
}
__attribute__((noinline)) void fn_0088f52d(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f52d MOVZX ECX,BP */
    c->r[0] = rd32((c->r[7] + c->r[1] * 4u + 0xc8u));  /* 0088f530 MOV EAX,dword ptr [EDI + ECX*0x4 + 0xc8] */
    c->eip = 0x88f537u; recomp_jump(c, 0x88f59du); return;  /* 0088f537 JMP 0x88f59d */
}
__attribute__((noinline)) void fn_0088f539(X86 *RECOMP_CTX c) {
    {   /* 0088f539 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x10u))) & 0xffu);  /* 0088f53b MOV AL,byte ptr [ESP + 0x10] */
    if (c->eflags_zf) { c->eip = 0x88f53fu; recomp_jump(c, 0x88f570u); return; }  /* 0088f53f JE 0x88f570 */
    c->eip = 0x88f53fu; recomp_jump(c, 0x88f541u); return;
}
__attribute__((noinline)) void fn_0088f541(X86 *RECOMP_CTX c) {
    {   /* 0088f541 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f543u; recomp_jump(c, 0x88f551u); return; }  /* 0088f543 JE 0x88f551 */
    c->eip = 0x88f543u; recomp_jump(c, 0x88f545u); return;
}
__attribute__((noinline)) void fn_0088f545(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f545 MOVZX EDX,BP */
    c->r[0] = rd32((c->r[7] + c->r[2] * 4u + 0xe0u));  /* 0088f548 MOV EAX,dword ptr [EDI + EDX*0x4 + 0xe0] */
    c->eip = 0x88f54fu; recomp_jump(c, 0x88f59du); return;  /* 0088f54f JMP 0x88f59d */
}
__attribute__((noinline)) void fn_0088f551(X86 *RECOMP_CTX c) {
    {   /* 0088f551 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f553u; recomp_jump(c, 0x88f564u); return; }  /* 0088f553 JNE 0x88f564 */
    c->eip = 0x88f553u; recomp_jump(c, 0x88f555u); return;
}
__attribute__((noinline)) void fn_0088f555(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f555 MOVZX EAX,BP */
    c->r[0] = rd32((c->r[7] + c->r[0] * 4u + 0xacu));  /* 0088f558 MOV EAX,dword ptr [EDI + EAX*0x4 + 0xac] */
    c->eip = 0x88f55fu; recomp_jump(c, 0x88f42fu); return;  /* 0088f55f JMP 0x88f42f */
}
__attribute__((noinline)) void fn_0088f564(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f564 MOVZX ECX,BP */
    c->r[0] = rd32((c->r[7] + c->r[1] * 4u + 0xccu));  /* 0088f567 MOV EAX,dword ptr [EDI + ECX*0x4 + 0xcc] */
    c->eip = 0x88f56eu; recomp_jump(c, 0x88f59du); return;  /* 0088f56e JMP 0x88f59d */
}
__attribute__((noinline)) void fn_0088f570(X86 *RECOMP_CTX c) {
    {   /* 0088f570 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f572u; recomp_jump(c, 0x88f580u); return; }  /* 0088f572 JE 0x88f580 */
    c->eip = 0x88f572u; recomp_jump(c, 0x88f574u); return;
}
__attribute__((noinline)) void fn_0088f574(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f574 MOVZX EDX,BP */
    c->r[0] = rd32((c->r[7] + c->r[2] * 4u + 0xdcu));  /* 0088f577 MOV EAX,dword ptr [EDI + EDX*0x4 + 0xdc] */
    c->eip = 0x88f57eu; recomp_jump(c, 0x88f59du); return;  /* 0088f57e JMP 0x88f59d */
}
__attribute__((noinline)) void fn_0088f580(X86 *RECOMP_CTX c) {
    {   /* 0088f580 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f582u; recomp_jump(c, 0x88f593u); return; }  /* 0088f582 JNE 0x88f593 */
    c->eip = 0x88f582u; recomp_jump(c, 0x88f584u); return;
}
__attribute__((noinline)) void fn_0088f584(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f584 MOVZX EAX,BP */
    c->r[0] = rd32((c->r[7] + c->r[0] * 4u + 0xa4u));  /* 0088f587 MOV EAX,dword ptr [EDI + EAX*0x4 + 0xa4] */
    c->eip = 0x88f58eu; recomp_jump(c, 0x88f42fu); return;  /* 0088f58e JMP 0x88f42f */
}
__attribute__((noinline)) void fn_0088f593(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[5]);  /* 0088f593 MOVZX ECX,BP */
    c->r[0] = rd32((c->r[7] + c->r[1] * 4u + 0xc4u));  /* 0088f596 MOV EAX,dword ptr [EDI + ECX*0x4 + 0xc4] */
    c->eip = 0x88f596u; recomp_jump(c, 0x88f59du); return;
}
__attribute__((noinline)) void fn_0088f59d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0088f59d MOV ECX,ESI */
    {   /* 0088f59f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f5a0 CALL 0x852610 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f5a5u);
        recomp_call(c, 0x852610u);
    }
    c->eip = 0x88f5a0u; recomp_jump(c, 0x88f5a5u); return;
}
__attribute__((noinline)) void fn_0088f5a5(X86 *RECOMP_CTX c) {
    {   /* 0088f5a5 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f5a7u; recomp_jump(c, 0x88f437u); return; }  /* 0088f5a7 JE 0x88f437 */
    c->eip = 0x88f5a7u; recomp_jump(c, 0x88f5adu); return;
}
__attribute__((noinline)) void fn_0088f5ad(X86 *RECOMP_CTX c) {
    {   /* 0088f5ad CMP word ptr [ESP + 0x18],0x0 */
        uint32_t ad_ = (c->r[4] + 0x18u);
        uint32_t a_ = rd16(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f5b3u; recomp_jump(c, 0x88f437u); return; }  /* 0088f5b3 JE 0x88f437 */
    c->eip = 0x88f5b3u; recomp_jump(c, 0x88f5b9u); return;
}
__attribute__((noinline)) void fn_0088f5b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x148u));  /* 0088f5b9 MOV EAX,dword ptr [EDI + 0x148] */
    {   /* 0088f5bf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0088f5c0 MOV ECX,ESI */
    {   /* 0088f5c2 CALL 0x8525c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f5c7u);
        recomp_call(c, 0x8525c0u);
    }
    c->eip = 0x88f5c2u; recomp_jump(c, 0x88f5c7u); return;
}
__attribute__((noinline)) void fn_0088f5c7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb513ccu));  /* 0088f5c7 FLD float ptr [0xb513cc] */
    fpush(c, (double)rdf32(0xb513c8u));  /* 0088f5cd FLD float ptr [0xb513c8] */
    c->r[2] = rd32(0xad252cu);  /* 0088f5d3 MOV EDX,dword ptr [0xad252c] */
    c->r[0] = rd32(0xb513d4u);  /* 0088f5d9 MOV EAX,dword ptr [0xb513d4] */
    {   /* 0088f5de FSTP float ptr [0xb529f8] */
        wrf32(0xb529f8u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(0xb52a00u, (uint32_t)(c->r[2]));  /* 0088f5e4 MOV dword ptr [0xb52a00],EDX */
    {   /* 0088f5ea FSTP float ptr [0xb529fc] */
        wrf32(0xb529fcu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(0xb52a04u, (uint32_t)(c->r[0]));  /* 0088f5f0 MOV dword ptr [0xb52a04],EAX */
    c->eip = 0x88f5f5u; recomp_jump(c, 0x88f44bu); return;  /* 0088f5f5 JMP 0x88f44b */
}
__attribute__((noinline)) void fn_0088f5fa(X86 *RECOMP_CTX c) {
    {   /* 0088f5fa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f5fcu; recomp_jump(c, 0x88f606u); return; }  /* 0088f5fc JNE 0x88f606 */
    c->eip = 0x88f5fcu; recomp_jump(c, 0x88f5feu); return;
}
__attribute__((noinline)) void fn_0088f5fe(X86 *RECOMP_CTX c) {
    {   /* 0088f5fe CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f603u);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88f5feu; recomp_jump(c, 0x88f603u); return;
}
__attribute__((noinline)) void fn_0088f603(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0088f603 MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x88f603u; recomp_jump(c, 0x88f606u); return;
}
__attribute__((noinline)) void fn_0088f606(X86 *RECOMP_CTX c) {
    {   /* 0088f606 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f608 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f60a PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x88f60au; recomp_jump(c, 0x88f60cu); return;
}
__attribute__((noinline)) void fn_0088f60c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0088f60c MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0088f60f CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f614u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88f60fu; recomp_jump(c, 0x88f614u); return;
}
__attribute__((noinline)) void fn_0088f614(X86 *RECOMP_CTX c) {
    {   /* 0088f614 CMP dword ptr [0xb4f240],0x2 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x88f61bu; recomp_jump(c, 0x88f626u); return; }  /* 0088f61b JL 0x88f626 */
    c->eip = 0x88f61bu; recomp_jump(c, 0x88f61du); return;
}
__attribute__((noinline)) void fn_0088f61d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f365u)) & 0xffu);  /* 0088f61d MOV AL,byte ptr [0xb4f365] */
    {   /* 0088f622 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f624u; recomp_jump(c, 0x88f652u); return; }  /* 0088f624 JNE 0x88f652 */
    c->eip = 0x88f624u; recomp_jump(c, 0x88f626u); return;
}
__attribute__((noinline)) void fn_0088f626(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x5cu));  /* 0088f626 MOV EDX,dword ptr [ESP + 0x5c] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0088f62a MOV EAX,dword ptr [EDX + 0x8] */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[0] + 0x102u))) & 0xffu);  /* 0088f62d MOV BL,byte ptr [EAX + 0x102] */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0088f633 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0088f636 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f638u; recomp_jump(c, 0x88f642u); return; }  /* 0088f638 JNE 0x88f642 */
    c->eip = 0x88f638u; recomp_jump(c, 0x88f63au); return;
}
__attribute__((noinline)) void fn_0088f63a(X86 *RECOMP_CTX c) {
    {   /* 0088f63a CALL 0x6d7c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f63fu);
        recomp_call(c, 0x6d7c10u);
    }
    c->eip = 0x88f63au; recomp_jump(c, 0x88f63fu); return;
}
__attribute__((noinline)) void fn_0088f63f(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0088f63f MOV dword ptr [ESI + 0x30],EAX */
    c->eip = 0x88f63fu; recomp_jump(c, 0x88f642u); return;
}
__attribute__((noinline)) void fn_0088f642(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0088f642 MOV ECX,dword ptr [ESI + 0x30] */
    c->r[0] = (uint32_t)((uint8_t)c->r[3]);  /* 0088f645 MOVZX EAX,BL */
    {   /* 0088f648 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f64a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f64b PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f64d CALL 0x6d7ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f652u);
        recomp_call(c, 0x6d7ae0u);
    }
    c->eip = 0x88f64du; recomp_jump(c, 0x88f652u); return;
}
__attribute__((noinline)) void fn_0088f652(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x38u));  /* 0088f652 MOV EDX,dword ptr [EDI + 0x38] */
    c->r[1] = (c->r[4] + 0x14u);  /* 0088f655 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0088f659 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f65a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x40u);  /* 0088f65b LEA ECX,dword ptr [EDI + 0x40] */
    {   /* 0088f65e CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f663u);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x88f65eu; recomp_jump(c, 0x88f663u); return;
}
__attribute__((noinline)) void fn_0088f663(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x38u));  /* 0088f663 MOV ECX,dword ptr [EDI + 0x38] */
    {   /* 0088f666 INC ECX */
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
    {   /* 0088f667 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x38u), (uint32_t)(c->r[1]));  /* 0088f669 MOV dword ptr [EDI + 0x38],ECX */
    wr8((c->r[4] + 0x48u), (uint8_t)(0x0u));  /* 0088f66c MOV byte ptr [ESP + 0x48],0x0 */
    if (c->eflags_zf) { c->eip = 0x88f671u; recomp_jump(c, 0x88f67fu); return; }  /* 0088f671 JE 0x88f67f */
    c->eip = 0x88f671u; recomp_jump(c, 0x88f673u); return;
}
__attribute__((noinline)) void fn_0088f673(X86 *RECOMP_CTX c) {
    {   /* 0088f673 DEC dword ptr [EBP + 0x5c] */
        uint32_t ad_ = (c->r[5] + 0x5cu);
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
    if (!c->eflags_zf) { c->eip = 0x88f676u; recomp_jump(c, 0x88f67fu); return; }  /* 0088f676 JNE 0x88f67f */
    c->eip = 0x88f676u; recomp_jump(c, 0x88f678u); return;
}
__attribute__((noinline)) void fn_0088f678(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0088f678 MOV ECX,EBP */
    {   /* 0088f67a CALL 0x6d7390 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f67fu);
        recomp_call(c, 0x6d7390u);
    }
    c->eip = 0x88f67au; recomp_jump(c, 0x88f67fu); return;
}
__attribute__((noinline)) void fn_0088f67f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 0088f67f MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 0088f682 DEC EAX */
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
    wr32((c->r[4] + 0x48u), (uint32_t)(0xffffffffu));  /* 0088f683 MOV dword ptr [ESP + 0x48],0xffffffff */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 0088f68b MOV dword ptr [ESI + 0x60],EAX */
    if (!c->eflags_zf) { c->eip = 0x88f68eu; recomp_jump(c, 0x88f697u); return; }  /* 0088f68e JNE 0x88f697 */
    c->eip = 0x88f68eu; recomp_jump(c, 0x88f690u); return;
}
__attribute__((noinline)) void fn_0088f690(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0088f690 MOV ECX,ESI */
    {   /* 0088f692 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f697u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x88f692u; recomp_jump(c, 0x88f697u); return;
}
__attribute__((noinline)) void fn_0088f697(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 0088f697 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 0088f69b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0088f69c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0088f69d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0088f69e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0088f6a0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0088f6a7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0088f6a8 ADD ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 0088f6ab RET 0x1c */
}
__attribute__((noinline)) void fn_0088f6b0(X86 *RECOMP_CTX c) {
    {   /* 0088f6b0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f6b2 PUSH 0x98ffa6 */
        uint32_t v_ = 0x98ffa6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0088f6b7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0088f6bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0088f6be MOV dword ptr FS:[0x0],ESP */
    {   /* 0088f6c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f6c6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f6c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f6c8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f6c9 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f6cb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f6d0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x88f6cbu; recomp_jump(c, 0x88f6d0u); return;
}
__attribute__((noinline)) void fn_0088f6d0(X86 *RECOMP_CTX c) {
    {   /* 0088f6d0 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0088f6d3 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0088f6d7 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0088f6d9 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0088f6db MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_zf) { c->eip = 0x88f6dfu; recomp_jump(c, 0x88f6eau); return; }  /* 0088f6df JE 0x88f6ea */
    c->eip = 0x88f6dfu; recomp_jump(c, 0x88f6e1u); return;
}
__attribute__((noinline)) void fn_0088f6e1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0088f6e1 MOV ECX,EAX */
    {   /* 0088f6e3 CALL 0x852660 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f6e8u);
        recomp_call(c, 0x852660u);
    }
    c->eip = 0x88f6e3u; recomp_jump(c, 0x88f6e8u); return;
}
__attribute__((noinline)) void fn_0088f6e8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0088f6e8 MOV ESI,EAX */
    c->eip = 0x88f6e8u; recomp_jump(c, 0x88f6eau); return;
}
__attribute__((noinline)) void fn_0088f6ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4f410u);  /* 0088f6ea MOV EAX,dword ptr [0xb4f410] */
    {   /* 0088f6ef PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f6f1 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f6f3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 0088f6f4 MOV dword ptr [ESP + 0x24],0xffffffff */
    {   /* 0088f6fc CALL 0x6d5e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f701u);
        recomp_call(c, 0x6d5e10u);
    }
    c->eip = 0x88f6fcu; recomp_jump(c, 0x88f701u); return;
}
__attribute__((noinline)) void fn_0088f701(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0088f701 MOV EDI,dword ptr [ESI] */
    c->r[3] = c->r[0];  /* 0088f703 MOV EBX,EAX */
    {   /* 0088f705 ADD ESP,0xc */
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
    {   /* 0088f708 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x88f70au; recomp_jump(c, 0x88f73au); return; }  /* 0088f70a JE 0x88f73a */
    c->eip = 0x88f70au; recomp_jump(c, 0x88f70cu); return;
}
__attribute__((noinline)) void fn_0088f70c(X86 *RECOMP_CTX c) {
    {   /* 0088f70c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f70eu; recomp_jump(c, 0x88f72au); return; }  /* 0088f70e JE 0x88f72a */
    c->eip = 0x88f70eu; recomp_jump(c, 0x88f710u); return;
}
__attribute__((noinline)) void fn_0088f710(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x4u);  /* 0088f710 LEA ECX,dword ptr [EDI + 0x4] */
    {   /* 0088f713 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f714 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88f71au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f714u; recomp_jump(c, 0x88f71au); return;
}
__attribute__((noinline)) void fn_0088f71a(X86 *RECOMP_CTX c) {
    {   /* 0088f71a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f71cu; recomp_jump(c, 0x88f72au); return; }  /* 0088f71c JNE 0x88f72a */
    c->eip = 0x88f71cu; recomp_jump(c, 0x88f71eu); return;
}
__attribute__((noinline)) void fn_0088f71e(X86 *RECOMP_CTX c) {
    {   /* 0088f71e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f720u; recomp_jump(c, 0x88f72au); return; }  /* 0088f720 JE 0x88f72a */
    c->eip = 0x88f720u; recomp_jump(c, 0x88f722u); return;
}
__attribute__((noinline)) void fn_0088f722(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0088f722 MOV EDX,dword ptr [EDI] */
    {   /* 0088f724 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0088f726 MOV ECX,EDI */
    {   /* 0088f728 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x88f72au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f728u; recomp_jump(c, 0x88f72au); return;
}
__attribute__((noinline)) void fn_0088f72a(X86 *RECOMP_CTX c) {
    {   /* 0088f72a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0088f72c MOV dword ptr [ESI],EBX */
    if (c->eflags_zf) { c->eip = 0x88f72eu; recomp_jump(c, 0x88f73au); return; }  /* 0088f72e JE 0x88f73a */
    c->eip = 0x88f72eu; recomp_jump(c, 0x88f730u); return;
}
__attribute__((noinline)) void fn_0088f730(X86 *RECOMP_CTX c) {
    {   /* 0088f730 ADD EBX,0x4 */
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
    {   /* 0088f733 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f734 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x88f73au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f734u; recomp_jump(c, 0x88f73au); return;
}
__attribute__((noinline)) void fn_0088f73a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0088f73a MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32(c->r[1]);  /* 0088f73c MOV EAX,dword ptr [ECX] */
    {   /* 0088f73e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f740 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f742 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f744 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f746 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f748 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x88f74bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f748u; recomp_jump(c, 0x88f74bu); return;
}
__attribute__((noinline)) void fn_0088f74b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0088f74b MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32(c->r[1]);  /* 0088f74d MOV EDX,dword ptr [ECX] */
    {   /* 0088f74f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f751 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f753 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f755 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f757 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f759 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x88f75cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f759u; recomp_jump(c, 0x88f75cu); return;
}
__attribute__((noinline)) void fn_0088f75c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0088f75c MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32(c->r[1]);  /* 0088f75e MOV EAX,dword ptr [ECX] */
    {   /* 0088f760 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f762 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f764 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f766 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f768 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f76a CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x88f76du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f76au; recomp_jump(c, 0x88f76du); return;
}
__attribute__((noinline)) void fn_0088f76d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0088f76d MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32(c->r[1]);  /* 0088f76f MOV EDX,dword ptr [ECX] */
    {   /* 0088f771 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f773 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f775 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f777 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f779 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f77b CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x88f77eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f77bu; recomp_jump(c, 0x88f77eu); return;
}
__attribute__((noinline)) void fn_0088f77e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0088f77e MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32(c->r[1]);  /* 0088f780 MOV EAX,dword ptr [ECX] */
    {   /* 0088f782 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f784 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f786 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f788 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f78a PUSH 0x80000000 */
        uint32_t v_ = 0x80000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f78f PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f791 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f793 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f795 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x88f798u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f795u; recomp_jump(c, 0x88f798u); return;
}
__attribute__((noinline)) void fn_0088f798(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0088f798 MOV EDI,dword ptr [ESI] */
    {   /* 0088f79a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f79cu; recomp_jump(c, 0x88f7c8u); return; }  /* 0088f79c JE 0x88f7c8 */
    c->eip = 0x88f79cu; recomp_jump(c, 0x88f79eu); return;
}
__attribute__((noinline)) void fn_0088f79e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0088f79e MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0088f7a0 MOV ECX,EDI */
    {   /* 0088f7a2 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x88f7a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f7a2u; recomp_jump(c, 0x88f7a5u); return;
}
__attribute__((noinline)) void fn_0088f7a5(X86 *RECOMP_CTX c) {
    {   /* 0088f7a5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f7a7u; recomp_jump(c, 0x88f7beu); return; }  /* 0088f7a7 JE 0x88f7be */
    c->eip = 0x88f7a7u; recomp_jump(c, 0x88f7a9u); return;
}
__attribute__((noinline)) void fn_0088f7a9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0088f7a9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x88f7a9u; recomp_jump(c, 0x88f7b0u); return;
}
__attribute__((noinline)) void fn_0088f7b0(X86 *RECOMP_CTX c) {
    {   /* 0088f7b0 CMP EAX,0xae7d38 */
        uint32_t a_ = c->r[0], b_ = 0xae7d38u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f7b5u; recomp_jump(c, 0x88f7f1u); return; }  /* 0088f7b5 JE 0x88f7f1 */
    c->eip = 0x88f7b5u; recomp_jump(c, 0x88f7b7u); return;
}
__attribute__((noinline)) void fn_0088f7b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0088f7b7 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0088f7ba TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f7bcu; recomp_jump(c, 0x88f7b0u); return; }  /* 0088f7bc JNE 0x88f7b0 */
    c->eip = 0x88f7bcu; recomp_jump(c, 0x88f7beu); return;
}
__attribute__((noinline)) void fn_0088f7be(X86 *RECOMP_CTX c) {
    {   /* 0088f7be XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x88f7beu; recomp_jump(c, 0x88f7c0u); return;
}
__attribute__((noinline)) void fn_0088f7c0(X86 *RECOMP_CTX c) {
    {   /* 0088f7c0 NEG AL */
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
    {   /* 0088f7c2 SBB EAX,EAX */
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
    {   /* 0088f7c4 AND EAX,EDI */
        uint32_t r_ = (c->r[0] & c->r[7]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0088f7c6 MOV EDI,EAX */
    c->eip = 0x88f7c6u; recomp_jump(c, 0x88f7c8u); return;
}
__attribute__((noinline)) void fn_0088f7c8(X86 *RECOMP_CTX c) {
    {   /* 0088f7c8 PUSH 0x194 */
        uint32_t v_ = 0x194u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f7cd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f7d2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x88f7cdu; recomp_jump(c, 0x88f7d2u); return;
}
__attribute__((noinline)) void fn_0088f7d2(X86 *RECOMP_CTX c) {
    {   /* 0088f7d2 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0088f7d5 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0088f7d9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 0088f7db MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x88f7e3u; recomp_jump(c, 0x88f7f5u); return; }  /* 0088f7e3 JE 0x88f7f5 */
    c->eip = 0x88f7e3u; recomp_jump(c, 0x88f7e5u); return;
}
__attribute__((noinline)) void fn_0088f7e5(X86 *RECOMP_CTX c) {
    {   /* 0088f7e5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0088f7e6 MOV ECX,EAX */
    {   /* 0088f7e8 CALL 0x88ea50 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f7edu);
        recomp_call(c, 0x88ea50u);
    }
    c->eip = 0x88f7e8u; recomp_jump(c, 0x88f7edu); return;
}
__attribute__((noinline)) void fn_0088f7ed(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0088f7ed MOV EDI,EAX */
    c->eip = 0x88f7efu; recomp_jump(c, 0x88f7f7u); return;  /* 0088f7ef JMP 0x88f7f7 */
}
__attribute__((noinline)) void fn_0088f7f1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0088f7f1 MOV AL,0x1 */
    c->eip = 0x88f7f3u; recomp_jump(c, 0x88f7c0u); return;  /* 0088f7f3 JMP 0x88f7c0 */
}
__attribute__((noinline)) void fn_0088f7f5(X86 *RECOMP_CTX c) {
    {   /* 0088f7f5 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x88f7f5u; recomp_jump(c, 0x88f7f7u); return;
}
__attribute__((noinline)) void fn_0088f7f7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0088f7f7 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0088f7f9 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0088f7fb MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 0088f803 CALL dword ptr [EAX + 0x84] */
        uint32_t t_ = rd32((c->r[0] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x88f809u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f803u; recomp_jump(c, 0x88f809u); return;
}
__attribute__((noinline)) void fn_0088f809(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0088f809 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0088f80b MOV ECX,EDI */
    {   /* 0088f80d CALL dword ptr [EDX + 0xa8] */
        uint32_t t_ = rd32((c->r[2] + 0xa8u));
        c->r[4] -= 4; wr32(c->r[4], 0x88f813u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f80du; recomp_jump(c, 0x88f813u); return;
}
__attribute__((noinline)) void fn_0088f813(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0088f813 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0088f815 MOV ECX,EDI */
    {   /* 0088f817 CALL dword ptr [EAX + 0xac] */
        uint32_t t_ = rd32((c->r[0] + 0xacu));
        c->r[4] -= 4; wr32(c->r[4], 0x88f81du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f817u; recomp_jump(c, 0x88f81du); return;
}
__attribute__((noinline)) void fn_0088f81d(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 0088f81d MOV EBX,dword ptr [ESI + 0x4] */
    {   /* 0088f820 CMP EBX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x88f822u; recomp_jump(c, 0x88f84fu); return; }  /* 0088f822 JE 0x88f84f */
    c->eip = 0x88f822u; recomp_jump(c, 0x88f824u); return;
}
__attribute__((noinline)) void fn_0088f824(X86 *RECOMP_CTX c) {
    {   /* 0088f824 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f826u; recomp_jump(c, 0x88f842u); return; }  /* 0088f826 JE 0x88f842 */
    c->eip = 0x88f826u; recomp_jump(c, 0x88f828u); return;
}
__attribute__((noinline)) void fn_0088f828(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x4u);  /* 0088f828 LEA ECX,dword ptr [EBX + 0x4] */
    {   /* 0088f82b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f82c CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88f832u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f82cu; recomp_jump(c, 0x88f832u); return;
}
__attribute__((noinline)) void fn_0088f832(X86 *RECOMP_CTX c) {
    {   /* 0088f832 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f834u; recomp_jump(c, 0x88f842u); return; }  /* 0088f834 JNE 0x88f842 */
    c->eip = 0x88f834u; recomp_jump(c, 0x88f836u); return;
}
__attribute__((noinline)) void fn_0088f836(X86 *RECOMP_CTX c) {
    {   /* 0088f836 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f838u; recomp_jump(c, 0x88f842u); return; }  /* 0088f838 JE 0x88f842 */
    c->eip = 0x88f838u; recomp_jump(c, 0x88f83au); return;
}
__attribute__((noinline)) void fn_0088f83a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0088f83a MOV EDX,dword ptr [EBX] */
    {   /* 0088f83c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0088f83e MOV ECX,EBX */
    {   /* 0088f840 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x88f842u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f840u; recomp_jump(c, 0x88f842u); return;
}
__attribute__((noinline)) void fn_0088f842(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0088f842 MOV dword ptr [ESI + 0x4],EDI */
    {   /* 0088f845 ADD EDI,0x4 */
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
    {   /* 0088f848 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f849 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x88f84fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f849u; recomp_jump(c, 0x88f84fu); return;
}
__attribute__((noinline)) void fn_0088f84f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0088f84f MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[6]);  /* 0088f852 MOV EDX,dword ptr [ESI] */
    c->r[0] = rd32(c->r[1]);  /* 0088f854 MOV EAX,dword ptr [ECX] */
    {   /* 0088f856 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f857 CALL dword ptr [EAX + 0x54] */
        uint32_t t_ = rd32((c->r[0] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x88f85au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f857u; recomp_jump(c, 0x88f85au); return;
}
__attribute__((noinline)) void fn_0088f85a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0088f85a MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0088f85e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0088f85f MOV EAX,ESI */
    {   /* 0088f861 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0088f862 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0088f863 MOV dword ptr FS:[0x0],ECX */
    {   /* 0088f86a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0088f86d RET */
}
__attribute__((noinline)) void fn_0088f870(X86 *RECOMP_CTX c) {
    {   /* 0088f870 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f872 PUSH 0x98ffb8 */
        uint32_t v_ = 0x98ffb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0088f877 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0088f87d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0088f87e MOV dword ptr FS:[0x0],ESP */
    {   /* 0088f885 SUB ESP,0x8 */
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
    {   /* 0088f888 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f889 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f88a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0088f88b MOV dword ptr [ESP + 0x10],ECX */
    c->r[7] = (c->r[1] + 0x7cu);  /* 0088f88f LEA EDI,dword ptr [ECX + 0x7c] */
    c->r[5] = 0x3u;  /* 0088f892 MOV EBP,0x3 */
    c->eip = 0x88f897u; recomp_jump(c, 0x88f8a0u); return;  /* 0088f897 JMP 0x88f8a0 */
}
__attribute__((noinline)) void fn_0088f8a0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 0088f8a0 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0088f8a4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f8a5 CALL 0x6c4f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f8aau);
        recomp_call(c, 0x6c4f50u);
    }
    c->eip = 0x88f8a5u; recomp_jump(c, 0x88f8aau); return;
}
__attribute__((noinline)) void fn_0088f8aa(X86 *RECOMP_CTX c) {
    {   /* 0088f8aa ADD ESP,0x4 */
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
    c->r[6] = c->r[0];  /* 0088f8ad MOV ESI,EAX */
    c->r[1] = rd32(c->r[7]);  /* 0088f8af MOV ECX,dword ptr [EDI] */
    {   /* 0088f8b1 CMP ECX,dword ptr [ESI] */
        uint32_t a_ = c->r[1], b_ = rd32(c->r[6]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0088f8b3 MOV dword ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x88f8bbu; recomp_jump(c, 0x88f8d6u); return; }  /* 0088f8bb JE 0x88f8d6 */
    c->eip = 0x88f8bbu; recomp_jump(c, 0x88f8bdu); return;
}
__attribute__((noinline)) void fn_0088f8bd(X86 *RECOMP_CTX c) {
    {   /* 0088f8bd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f8bfu; recomp_jump(c, 0x88f8cbu); return; }  /* 0088f8bf JE 0x88f8cb */
    c->eip = 0x88f8bfu; recomp_jump(c, 0x88f8c1u); return;
}
__attribute__((noinline)) void fn_0088f8c1(X86 *RECOMP_CTX c) {
    {   /* 0088f8c1 DEC dword ptr [ECX + 0x60] */
        uint32_t ad_ = (c->r[1] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x88f8c4u; recomp_jump(c, 0x88f8cbu); return; }  /* 0088f8c4 JNE 0x88f8cb */
    c->eip = 0x88f8c4u; recomp_jump(c, 0x88f8c6u); return;
}
__attribute__((noinline)) void fn_0088f8c6(X86 *RECOMP_CTX c) {
    {   /* 0088f8c6 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f8cbu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x88f8c6u; recomp_jump(c, 0x88f8cbu); return;
}
__attribute__((noinline)) void fn_0088f8cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0088f8cb MOV EAX,dword ptr [ESI] */
    {   /* 0088f8cd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0088f8cf MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x88f8d1u; recomp_jump(c, 0x88f8d6u); return; }  /* 0088f8d1 JE 0x88f8d6 */
    c->eip = 0x88f8d1u; recomp_jump(c, 0x88f8d3u); return;
}
__attribute__((noinline)) void fn_0088f8d3(X86 *RECOMP_CTX c) {
    {   /* 0088f8d3 INC dword ptr [EAX + 0x60] */
        uint32_t ad_ = (c->r[0] + 0x60u);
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
    c->eip = 0x88f8d3u; recomp_jump(c, 0x88f8d6u); return;
}
__attribute__((noinline)) void fn_0088f8d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0088f8d6 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0088f8da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0088f8dc MOV dword ptr [ESP + 0x1c],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x88f8e4u; recomp_jump(c, 0x88f8fcu); return; }  /* 0088f8e4 JE 0x88f8fc */
    c->eip = 0x88f8e4u; recomp_jump(c, 0x88f8e6u); return;
}
__attribute__((noinline)) void fn_0088f8e6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x60u));  /* 0088f8e6 MOV ESI,dword ptr [EAX + 0x60] */
    c->r[1] = c->r[0];  /* 0088f8e9 MOV ECX,EAX */
    {   /* 0088f8eb ADD EAX,0x60 */
        uint32_t a_ = c->r[0], b_ = 0x60u;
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
    {   /* 0088f8ee DEC ESI */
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
    c->r[2] = c->r[6];  /* 0088f8ef MOV EDX,ESI */
    {   /* 0088f8f1 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0088f8f3 MOV dword ptr [EAX],ESI */
    if (!c->eflags_zf) { c->eip = 0x88f8f5u; recomp_jump(c, 0x88f8fcu); return; }  /* 0088f8f5 JNE 0x88f8fc */
    c->eip = 0x88f8f5u; recomp_jump(c, 0x88f8f7u); return;
}
__attribute__((noinline)) void fn_0088f8f7(X86 *RECOMP_CTX c) {
    {   /* 0088f8f7 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f8fcu);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x88f8f7u; recomp_jump(c, 0x88f8fcu); return;
}
__attribute__((noinline)) void fn_0088f8fc(X86 *RECOMP_CTX c) {
    {   /* 0088f8fc ADD EDI,0x4 */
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
    {   /* 0088f8ff DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f900u; recomp_jump(c, 0x88f8a0u); return; }  /* 0088f900 JNE 0x88f8a0 */
    c->eip = 0x88f900u; recomp_jump(c, 0x88f902u); return;
}
__attribute__((noinline)) void fn_0088f902(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0088f902 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0088f906 CALL 0x88dd80 */
        c->r[4] -= 4; wr32(c->r[4], 0x88f90bu);
        recomp_call(c, 0x88dd80u);
    }
    c->eip = 0x88f906u; recomp_jump(c, 0x88f90bu); return;
}
__attribute__((noinline)) void fn_0088f90b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0088f90b MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0088f90f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0088f910 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0088f911 MOV AL,0x1 */
    {   /* 0088f913 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0088f914 MOV dword ptr FS:[0x0],ECX */
    {   /* 0088f91b ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0088f91e RET */
}
__attribute__((noinline)) void fn_0088f920(X86 *RECOMP_CTX c) {
L_0088f920: ;
    c->r[0] = rd32(c->r[1]);  /* 0088f920 MOV EAX,dword ptr [ECX] */
L_0088f922: ;
    {   /* 0088f922 JMP dword ptr [EAX + 0xb0] */
        uint32_t t_ = rd32((c->r[0] + 0xb0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0088f930(X86 *RECOMP_CTX c) {
    {   /* 0088f930 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f932 PUSH 0x990008 */
        uint32_t v_ = 0x990008u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0088f937 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0088f93d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0088f93e MOV dword ptr FS:[0x0],ESP */
    {   /* 0088f945 SUB ESP,0x8 */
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
    {   /* 0088f948 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0088f949 MOV EBP,ECX */
    {   /* 0088f94b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f94c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0088f94d MOV dword ptr [ESP + 0x10],EBP */
    wr32(c->r[5], (uint32_t)(0xa5b360u));  /* 0088f951 MOV dword ptr [EBP],0xa5b360 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x2u));  /* 0088f958 MOV dword ptr [ESP + 0x1c],0x2 */
    c->r[7] = (c->r[5] + 0xa8u);  /* 0088f960 LEA EDI,dword ptr [EBP + 0xa8] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x5u));  /* 0088f966 MOV dword ptr [ESP + 0xc],0x5 */
    c->r[7] = c->r[7];  /* 0088f96e MOV EDI,EDI */
    c->eip = 0x88f96eu; recomp_jump(c, 0x88f970u); return;
}
__attribute__((noinline)) void fn_0088f970(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0xffffffecu));  /* 0088f970 MOV ESI,dword ptr [EDI + -0x14] */
    {   /* 0088f973 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f975u; recomp_jump(c, 0x88f998u); return; }  /* 0088f975 JE 0x88f998 */
    c->eip = 0x88f975u; recomp_jump(c, 0x88f977u); return;
}
__attribute__((noinline)) void fn_0088f977(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0088f977 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0088f97a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f97b CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88f981u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f97bu; recomp_jump(c, 0x88f981u); return;
}
__attribute__((noinline)) void fn_0088f981(X86 *RECOMP_CTX c) {
    {   /* 0088f981 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f983u; recomp_jump(c, 0x88f991u); return; }  /* 0088f983 JNE 0x88f991 */
    c->eip = 0x88f983u; recomp_jump(c, 0x88f985u); return;
}
__attribute__((noinline)) void fn_0088f985(X86 *RECOMP_CTX c) {
    {   /* 0088f985 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f987u; recomp_jump(c, 0x88f991u); return; }  /* 0088f987 JE 0x88f991 */
    c->eip = 0x88f987u; recomp_jump(c, 0x88f989u); return;
}
__attribute__((noinline)) void fn_0088f989(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0088f989 MOV EDX,dword ptr [ESI] */
    {   /* 0088f98b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0088f98d MOV ECX,ESI */
    {   /* 0088f98f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x88f991u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f98fu; recomp_jump(c, 0x88f991u); return;
}
__attribute__((noinline)) void fn_0088f991(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0xffffffecu), (uint32_t)(0x0u));  /* 0088f991 MOV dword ptr [EDI + -0x14],0x0 */
    c->eip = 0x88f991u; recomp_jump(c, 0x88f998u); return;
}
__attribute__((noinline)) void fn_0088f998(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0088f998 MOV ESI,dword ptr [EDI] */
    {   /* 0088f99a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f99cu; recomp_jump(c, 0x88f9beu); return; }  /* 0088f99c JE 0x88f9be */
    c->eip = 0x88f99cu; recomp_jump(c, 0x88f99eu); return;
}
__attribute__((noinline)) void fn_0088f99e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0088f99e LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0088f9a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f9a2 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88f9a8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f9a2u; recomp_jump(c, 0x88f9a8u); return;
}
__attribute__((noinline)) void fn_0088f9a8(X86 *RECOMP_CTX c) {
    {   /* 0088f9a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88f9aau; recomp_jump(c, 0x88f9b8u); return; }  /* 0088f9aa JNE 0x88f9b8 */
    c->eip = 0x88f9aau; recomp_jump(c, 0x88f9acu); return;
}
__attribute__((noinline)) void fn_0088f9ac(X86 *RECOMP_CTX c) {
    {   /* 0088f9ac TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88f9aeu; recomp_jump(c, 0x88f9b8u); return; }  /* 0088f9ae JE 0x88f9b8 */
    c->eip = 0x88f9aeu; recomp_jump(c, 0x88f9b0u); return;
}
__attribute__((noinline)) void fn_0088f9b0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0088f9b0 MOV EDX,dword ptr [ESI] */
    {   /* 0088f9b2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0088f9b4 MOV ECX,ESI */
    {   /* 0088f9b6 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x88f9b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88f9b6u; recomp_jump(c, 0x88f9b8u); return;
}
__attribute__((noinline)) void fn_0088f9b8(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(0x0u));  /* 0088f9b8 MOV dword ptr [EDI],0x0 */
    c->eip = 0x88f9b8u; recomp_jump(c, 0x88f9beu); return;
}
__attribute__((noinline)) void fn_0088f9be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0088f9be MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0088f9c2 ADD EDI,0x4 */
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
    {   /* 0088f9c5 DEC EAX */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0088f9c6 MOV dword ptr [ESP + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x88f9cau; recomp_jump(c, 0x88f970u); return; }  /* 0088f9ca JNE 0x88f970 */
    c->eip = 0x88f9cau; recomp_jump(c, 0x88f9ccu); return;
}
__attribute__((noinline)) void fn_0088f9cc(X86 *RECOMP_CTX c) {
    {   /* 0088f9cc PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f9d1 PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f9d3 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xa8u);  /* 0088f9d5 LEA EAX,dword ptr [EBP + 0xa8] */
    {   /* 0088f9db PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x1u));  /* 0088f9dc MOV byte ptr [ESP + 0x2c],0x1 */
    {   /* 0088f9e1 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x88f9e6u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x88f9e1u; recomp_jump(c, 0x88f9e6u); return;
}
__attribute__((noinline)) void fn_0088f9e6(X86 *RECOMP_CTX c) {
    {   /* 0088f9e6 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f9eb PUSH 0x5 */
        uint32_t v_ = 0x5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088f9ed PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0x94u);  /* 0088f9ef LEA EAX,dword ptr [EBP + 0x94] */
    {   /* 0088f9f5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x2cu), (uint8_t)(0x0u));  /* 0088f9f6 MOV byte ptr [ESP + 0x2c],0x0 */
    {   /* 0088f9fb CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x88fa00u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x88f9fbu; recomp_jump(c, 0x88fa00u); return;
}
__attribute__((noinline)) void fn_0088fa00(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0088fa00 MOV ECX,EBP */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 0088fa02 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 0088fa0a CALL 0x8bc510 */
        c->r[4] -= 4; wr32(c->r[4], 0x88fa0fu);
        recomp_call(c, 0x8bc510u);
    }
    c->eip = 0x88fa0au; recomp_jump(c, 0x88fa0fu); return;
}
__attribute__((noinline)) void fn_0088fa0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0088fa0f MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0088fa13 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0088fa14 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0088fa15 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0088fa16 MOV dword ptr FS:[0x0],ECX */
    {   /* 0088fa1d ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0088fa20 RET */
}
__attribute__((noinline)) void fn_0088fa30(X86 *RECOMP_CTX c) {
    {   /* 0088fa30 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fa32 PUSH 0x990086 */
        uint32_t v_ = 0x990086u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0088fa37 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0088fa3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0088fa3e MOV dword ptr FS:[0x0],ESP */
    {   /* 0088fa45 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fa46 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fa47 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0088fa48 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 0088fa4a MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 0088fa4d XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0088fa4f CMP EAX,EBX */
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
    {   /* 0088fa51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x88fa52u; recomp_jump(c, 0x88fb33u); return; }  /* 0088fa52 JNE 0x88fb33 */
    c->eip = 0x88fa52u; recomp_jump(c, 0x88fa58u); return;
}
__attribute__((noinline)) void fn_0088fa58(X86 *RECOMP_CTX c) {
    {   /* 0088fa58 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fa5a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88fa5fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x88fa5au; recomp_jump(c, 0x88fa5fu); return;
}
__attribute__((noinline)) void fn_0088fa5f(X86 *RECOMP_CTX c) {
    {   /* 0088fa5f ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0088fa62 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0088fa66 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0088fa68 MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x88fa6cu; recomp_jump(c, 0x88fa7bu); return; }  /* 0088fa6c JE 0x88fa7b */
    c->eip = 0x88fa6cu; recomp_jump(c, 0x88fa6eu); return;
}
__attribute__((noinline)) void fn_0088fa6e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0088fa6e MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0088fa71 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0088fa72 MOV ECX,EAX */
    {   /* 0088fa74 CALL 0x8b7b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x88fa79u);
        recomp_call(c, 0x8b7b30u);
    }
    c->eip = 0x88fa74u; recomp_jump(c, 0x88fa79u); return;
}
__attribute__((noinline)) void fn_0088fa79(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0088fa79 MOV EBX,EAX */
    c->eip = 0x88fa79u; recomp_jump(c, 0x88fa7bu); return;
}
__attribute__((noinline)) void fn_0088fa7b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x2cu));  /* 0088fa7b MOV EDI,dword ptr [ESI + 0x2c] */
    {   /* 0088fa7e CMP EDI,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0088fa80 MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x88fa88u; recomp_jump(c, 0x88fab9u); return; }  /* 0088fa88 JE 0x88fab9 */
    c->eip = 0x88fa88u; recomp_jump(c, 0x88fa8au); return;
}
__attribute__((noinline)) void fn_0088fa8a(X86 *RECOMP_CTX c) {
    {   /* 0088fa8a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88fa8cu; recomp_jump(c, 0x88faa8u); return; }  /* 0088fa8c JE 0x88faa8 */
    c->eip = 0x88fa8cu; recomp_jump(c, 0x88fa8eu); return;
}
__attribute__((noinline)) void fn_0088fa8e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0088fa8e LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0088fa91 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fa92 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88fa98u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fa92u; recomp_jump(c, 0x88fa98u); return;
}
__attribute__((noinline)) void fn_0088fa98(X86 *RECOMP_CTX c) {
    {   /* 0088fa98 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88fa9au; recomp_jump(c, 0x88faa8u); return; }  /* 0088fa9a JNE 0x88faa8 */
    c->eip = 0x88fa9au; recomp_jump(c, 0x88fa9cu); return;
}
__attribute__((noinline)) void fn_0088fa9c(X86 *RECOMP_CTX c) {
    {   /* 0088fa9c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88fa9eu; recomp_jump(c, 0x88faa8u); return; }  /* 0088fa9e JE 0x88faa8 */
    c->eip = 0x88fa9eu; recomp_jump(c, 0x88faa0u); return;
}
__attribute__((noinline)) void fn_0088faa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0088faa0 MOV EAX,dword ptr [EDI] */
    {   /* 0088faa2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0088faa4 MOV ECX,EDI */
    {   /* 0088faa6 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x88faa8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88faa6u; recomp_jump(c, 0x88faa8u); return;
}
__attribute__((noinline)) void fn_0088faa8(X86 *RECOMP_CTX c) {
    {   /* 0088faa8 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[3]));  /* 0088faaa MOV dword ptr [ESI + 0x2c],EBX */
    if (c->eflags_zf) { c->eip = 0x88faadu; recomp_jump(c, 0x88fab9u); return; }  /* 0088faad JE 0x88fab9 */
    c->eip = 0x88faadu; recomp_jump(c, 0x88faafu); return;
}
__attribute__((noinline)) void fn_0088faaf(X86 *RECOMP_CTX c) {
    {   /* 0088faaf ADD EBX,0x4 */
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
    {   /* 0088fab2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fab3 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x88fab9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fab3u; recomp_jump(c, 0x88fab9u); return;
}
__attribute__((noinline)) void fn_0088fab9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0088fab9 MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 0088fabc MOV EDX,dword ptr [ECX] */
    {   /* 0088fabe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fac0 PUSH 0xad2530 */
        uint32_t v_ = 0xad2530u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fac5 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fac7 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fac9 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088face PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fad0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fad2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fad4 PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fad9 PUSH 0xa58878 */
        uint32_t v_ = 0xa58878u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fade CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x88fae1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fadeu; recomp_jump(c, 0x88fae1u); return;
}
__attribute__((noinline)) void fn_0088fae1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0088fae1 MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[0] = rd32(c->r[1]);  /* 0088fae4 MOV EAX,dword ptr [ECX] */
    {   /* 0088fae6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fae8 PUSH 0xad2560 */
        uint32_t v_ = 0xad2560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088faed PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088faef PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088faf1 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088faf6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088faf8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fafa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fafc PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb01 PUSH 0xa5b418 */
        uint32_t v_ = 0xa5b418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb06 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x88fb09u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fb06u; recomp_jump(c, 0x88fb09u); return;
}
__attribute__((noinline)) void fn_0088fb09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0088fb09 MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 0088fb0c MOV EDX,dword ptr [ECX] */
    {   /* 0088fb0e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0xc0u);  /* 0088fb10 LEA EAX,dword ptr [ESI + 0xc0] */
    {   /* 0088fb16 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb17 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb19 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb1b PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb22 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb24 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb26 PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb2b PUSH 0xa5886c */
        uint32_t v_ = 0xa5886cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb30 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x88fb33u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fb30u; recomp_jump(c, 0x88fb33u); return;
}
__attribute__((noinline)) void fn_0088fb33(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0088fb33 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0088fb36 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88fb38u; recomp_jump(c, 0x88fbf7u); return; }  /* 0088fb38 JNE 0x88fbf7 */
    c->eip = 0x88fb38u; recomp_jump(c, 0x88fb3eu); return;
}
__attribute__((noinline)) void fn_0088fb3e(X86 *RECOMP_CTX c) {
    {   /* 0088fb3e PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb40 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88fb45u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x88fb40u; recomp_jump(c, 0x88fb45u); return;
}
__attribute__((noinline)) void fn_0088fb45(X86 *RECOMP_CTX c) {
    {   /* 0088fb45 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0088fb48 MOV dword ptr [ESP + 0xc],EAX */
    {   /* 0088fb4c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0x1u));  /* 0088fb4e MOV dword ptr [ESP + 0x18],0x1 */
    if (c->eflags_zf) { c->eip = 0x88fb56u; recomp_jump(c, 0x88fb67u); return; }  /* 0088fb56 JE 0x88fb67 */
    c->eip = 0x88fb56u; recomp_jump(c, 0x88fb58u); return;
}
__attribute__((noinline)) void fn_0088fb58(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0088fb58 MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0088fb5b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0088fb5c MOV ECX,EAX */
    {   /* 0088fb5e CALL 0x8b5ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88fb63u);
        recomp_call(c, 0x8b5ec0u);
    }
    c->eip = 0x88fb5eu; recomp_jump(c, 0x88fb63u); return;
}
__attribute__((noinline)) void fn_0088fb63(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0088fb63 MOV EBX,EAX */
    c->eip = 0x88fb65u; recomp_jump(c, 0x88fb69u); return;  /* 0088fb65 JMP 0x88fb69 */
}
__attribute__((noinline)) void fn_0088fb67(X86 *RECOMP_CTX c) {
    {   /* 0088fb67 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x88fb67u; recomp_jump(c, 0x88fb69u); return;
}
__attribute__((noinline)) void fn_0088fb69(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x30u));  /* 0088fb69 MOV EDI,dword ptr [ESI + 0x30] */
    {   /* 0088fb6c CMP EDI,EBX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0088fb6e MOV dword ptr [ESP + 0x18],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x88fb76u; recomp_jump(c, 0x88fba7u); return; }  /* 0088fb76 JE 0x88fba7 */
    c->eip = 0x88fb76u; recomp_jump(c, 0x88fb78u); return;
}
__attribute__((noinline)) void fn_0088fb78(X86 *RECOMP_CTX c) {
    {   /* 0088fb78 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88fb7au; recomp_jump(c, 0x88fb96u); return; }  /* 0088fb7a JE 0x88fb96 */
    c->eip = 0x88fb7au; recomp_jump(c, 0x88fb7cu); return;
}
__attribute__((noinline)) void fn_0088fb7c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x4u);  /* 0088fb7c LEA EDX,dword ptr [EDI + 0x4] */
    {   /* 0088fb7f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fb80 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88fb86u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fb80u; recomp_jump(c, 0x88fb86u); return;
}
__attribute__((noinline)) void fn_0088fb86(X86 *RECOMP_CTX c) {
    {   /* 0088fb86 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88fb88u; recomp_jump(c, 0x88fb96u); return; }  /* 0088fb88 JNE 0x88fb96 */
    c->eip = 0x88fb88u; recomp_jump(c, 0x88fb8au); return;
}
__attribute__((noinline)) void fn_0088fb8a(X86 *RECOMP_CTX c) {
    {   /* 0088fb8a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88fb8cu; recomp_jump(c, 0x88fb96u); return; }  /* 0088fb8c JE 0x88fb96 */
    c->eip = 0x88fb8cu; recomp_jump(c, 0x88fb8eu); return;
}
__attribute__((noinline)) void fn_0088fb8e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0088fb8e MOV EAX,dword ptr [EDI] */
    {   /* 0088fb90 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0088fb92 MOV ECX,EDI */
    {   /* 0088fb94 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x88fb96u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fb94u; recomp_jump(c, 0x88fb96u); return;
}
__attribute__((noinline)) void fn_0088fb96(X86 *RECOMP_CTX c) {
    {   /* 0088fb96 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[3]));  /* 0088fb98 MOV dword ptr [ESI + 0x30],EBX */
    if (c->eflags_zf) { c->eip = 0x88fb9bu; recomp_jump(c, 0x88fba7u); return; }  /* 0088fb9b JE 0x88fba7 */
    c->eip = 0x88fb9bu; recomp_jump(c, 0x88fb9du); return;
}
__attribute__((noinline)) void fn_0088fb9d(X86 *RECOMP_CTX c) {
    {   /* 0088fb9d ADD EBX,0x4 */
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
    {   /* 0088fba0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fba1 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x88fba7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fba1u; recomp_jump(c, 0x88fba7u); return;
}
__attribute__((noinline)) void fn_0088fba7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0088fba7 MOV ECX,dword ptr [ESI + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 0088fbaa MOV EDX,dword ptr [ECX] */
    {   /* 0088fbac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbae PUSH 0xad2540 */
        uint32_t v_ = 0xad2540u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbb3 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbb5 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbb7 PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbbc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbbe PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbc0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbc2 PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbc7 PUSH 0xa58720 */
        uint32_t v_ = 0xa58720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbcc CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x88fbcfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fbccu; recomp_jump(c, 0x88fbcfu); return;
}
__attribute__((noinline)) void fn_0088fbcf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0088fbcf MOV ECX,dword ptr [ESI + 0x30] */
    c->r[0] = rd32(c->r[1]);  /* 0088fbd2 MOV EAX,dword ptr [ECX] */
    {   /* 0088fbd4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbd6 PUSH 0xad2550 */
        uint32_t v_ = 0xad2550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbdb PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbdd PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbdf PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbe4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbe6 PUSH 0x7 */
        uint32_t v_ = 0x7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbe8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbea PUSH 0x10000007 */
        uint32_t v_ = 0x10000007u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbef PUSH 0xa58838 */
        uint32_t v_ = 0xa58838u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fbf4 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x88fbf7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fbf4u; recomp_jump(c, 0x88fbf7u); return;
}
__attribute__((noinline)) void fn_0088fbf7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0088fbf7 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0088fbfb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0088fbfc MOV ECX,ESI */
    {   /* 0088fbfe CALL 0x6df8a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88fc03u);
        recomp_call(c, 0x6df8a0u);
    }
    c->eip = 0x88fbfeu; recomp_jump(c, 0x88fc03u); return;
}
__attribute__((noinline)) void fn_0088fc03(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0088fc03 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0088fc07 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0088fc08 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0088fc09 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0088fc0a MOV dword ptr FS:[0x0],ECX */
    {   /* 0088fc11 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0088fc14 RET 0x4 */
}
__attribute__((noinline)) void fn_0088fc20(X86 *RECOMP_CTX c) {
    {   /* 0088fc20 SUB ESP,0x34 */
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
    c->r[0] = rd32(0xb4f410u);  /* 0088fc23 MOV EAX,dword ptr [0xb4f410] */
    {   /* 0088fc28 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fc29 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fc2a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fc2b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fc2c PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0088fc2e MOV ESI,ECX */
    c->r[1] = rd32(0xb4f248u);  /* 0088fc30 MOV ECX,dword ptr [0xb4f248] */
    {   /* 0088fc36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fc37 CALL 0x86d150 */
        c->r[4] -= 4; wr32(c->r[4], 0x88fc3cu);
        recomp_call(c, 0x86d150u);
    }
    c->eip = 0x88fc37u; recomp_jump(c, 0x88fc3cu); return;
}
__attribute__((noinline)) void fn_0088fc3c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xb4f36au)) & 0xffu);  /* 0088fc3c MOV CL,byte ptr [0xb4f36a] */
    {   /* 0088fc42 NEG CL */
        uint32_t b_ = (uint8_t)c->r[1], a_ = 0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 0088fc44 MOV EDI,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f19cu)) & 0xffu);  /* 0088fc46 MOV AL,byte ptr [0xb4f19c] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0088fc4b MOV dword ptr [ESP + 0x10],EDI */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 0088fc4f MOV dword ptr [ESP + 0x34],0x0 */
    wr32((c->r[4] + 0x38u), (uint32_t)(0x3f800000u));  /* 0088fc57 MOV dword ptr [ESP + 0x38],0x3f800000 */
    wr32((c->r[4] + 0x3cu), (uint32_t)(0x3f800000u));  /* 0088fc5f MOV dword ptr [ESP + 0x3c],0x3f800000 */
    {   /* 0088fc67 SBB ECX,ECX */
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
    {   /* 0088fc69 AND ECX,0x7 */
        uint32_t r_ = (c->r[1] & 0x7u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0088fc6c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0088fc6e MOV dword ptr [ESP + 0x40],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 0088fc76 MOV dword ptr [ESP + 0x28],ECX */
    if (c->eflags_zf) { c->eip = 0x88fc7au; recomp_jump(c, 0x88fc95u); return; }  /* 0088fc7a JE 0x88fc95 */
    c->eip = 0x88fc7au; recomp_jump(c, 0x88fc7cu); return;
}
__attribute__((noinline)) void fn_0088fc7c(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x4cu));  /* 0088fc7c MOV EBP,dword ptr [ESP + 0x4c] */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x3f800000u));  /* 0088fc80 MOV dword ptr [ESP + 0x14],0x3f800000 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x3f800000u));  /* 0088fc88 MOV dword ptr [ESP + 0x18],0x3f800000 */
    c->eip = 0x88fc90u; recomp_jump(c, 0x88fd47u); return;  /* 0088fc90 JMP 0x88fd47 */
}
__attribute__((noinline)) void fn_0088fc95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0088fc95 MOV ECX,dword ptr [0xae8000] */
    c->r[2] = rd32(c->r[1]);  /* 0088fc9b MOV EDX,dword ptr [ECX] */
    {   /* 0088fc9d CALL dword ptr [EDX + 0x7c] */
        uint32_t t_ = rd32((c->r[2] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x88fca0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fc9du; recomp_jump(c, 0x88fca0u); return;
}
__attribute__((noinline)) void fn_0088fca0(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x4cu));  /* 0088fca0 MOV EBP,dword ptr [ESP + 0x4c] */
    c->r[7] = c->r[0];  /* 0088fca4 MOV EDI,EAX */
    c->r[0] = rd32(c->r[5]);  /* 0088fca6 MOV EAX,dword ptr [EBP] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0088fca9 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0088fcac TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88fcaeu; recomp_jump(c, 0x88fcb9u); return; }  /* 0088fcae JE 0x88fcb9 */
    c->eip = 0x88fcaeu; recomp_jump(c, 0x88fcb0u); return;
}
__attribute__((noinline)) void fn_0088fcb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0088fcb0 MOV EAX,dword ptr [ECX] */
    {   /* 0088fcb2 CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x88fcb5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fcb2u; recomp_jump(c, 0x88fcb5u); return;
}
__attribute__((noinline)) void fn_0088fcb5(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0088fcb5 MOV EBX,EAX */
    c->eip = 0x88fcb7u; recomp_jump(c, 0x88fcbbu); return;  /* 0088fcb7 JMP 0x88fcbb */
}
__attribute__((noinline)) void fn_0088fcb9(X86 *RECOMP_CTX c) {
    {   /* 0088fcb9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x88fcb9u; recomp_jump(c, 0x88fcbbu); return;
}
__attribute__((noinline)) void fn_0088fcbb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0088fcbb MOV EDX,dword ptr [EDI] */
    {   /* 0088fcbd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0088fcbf MOV ECX,EDI */
    {   /* 0088fcc1 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x88fcc4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fcc1u; recomp_jump(c, 0x88fcc4u); return;
}
__attribute__((noinline)) void fn_0088fcc4(X86 *RECOMP_CTX c) {
    {   /* 0088fcc4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0088fcc6 MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0088fcca FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x88fcceu; recomp_jump(c, 0x88fcd6u); return; }  /* 0088fcce JGE 0x88fcd6 */
    c->eip = 0x88fcceu; recomp_jump(c, 0x88fcd0u); return;
}
__attribute__((noinline)) void fn_0088fcd0(X86 *RECOMP_CTX c) {
    {   /* 0088fcd0 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x88fcd0u; recomp_jump(c, 0x88fcd6u); return;
}
__attribute__((noinline)) void fn_0088fcd6(X86 *RECOMP_CTX c) {
    {   /* 0088fcd6 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 0088fcd8 MOV dword ptr [ESP + 0x30],EBX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0088fcdc FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x88fce0u; recomp_jump(c, 0x88fce8u); return; }  /* 0088fce0 JGE 0x88fce8 */
    c->eip = 0x88fce0u; recomp_jump(c, 0x88fce2u); return;
}
__attribute__((noinline)) void fn_0088fce2(X86 *RECOMP_CTX c) {
    {   /* 0088fce2 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x88fce2u; recomp_jump(c, 0x88fce8u); return;
}
__attribute__((noinline)) void fn_0088fce8(X86 *RECOMP_CTX c) {
    {   /* 0088fce8 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->r[1] = rd32(0xae8000u);  /* 0088fcea MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32(c->r[1]);  /* 0088fcf0 MOV EAX,dword ptr [ECX] */
    {   /* 0088fcf2 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0088fcf6 CALL dword ptr [EAX + 0x7c] */
        uint32_t t_ = rd32((c->r[0] + 0x7cu));
        c->r[4] -= 4; wr32(c->r[4], 0x88fcf9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fcf6u; recomp_jump(c, 0x88fcf9u); return;
}
__attribute__((noinline)) void fn_0088fcf9(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0088fcf9 MOV EDI,EAX */
    c->r[0] = rd32(c->r[5]);  /* 0088fcfb MOV EAX,dword ptr [EBP] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0088fcfe MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0088fd01 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88fd03u; recomp_jump(c, 0x88fd0eu); return; }  /* 0088fd03 JE 0x88fd0e */
    c->eip = 0x88fd03u; recomp_jump(c, 0x88fd05u); return;
}
__attribute__((noinline)) void fn_0088fd05(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0088fd05 MOV EDX,dword ptr [ECX] */
    {   /* 0088fd07 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x88fd0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fd07u; recomp_jump(c, 0x88fd0au); return;
}
__attribute__((noinline)) void fn_0088fd0a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0088fd0a MOV EBX,EAX */
    c->eip = 0x88fd0cu; recomp_jump(c, 0x88fd10u); return;  /* 0088fd0c JMP 0x88fd10 */
}
__attribute__((noinline)) void fn_0088fd0e(X86 *RECOMP_CTX c) {
    {   /* 0088fd0e XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x88fd0eu; recomp_jump(c, 0x88fd10u); return;
}
__attribute__((noinline)) void fn_0088fd10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0088fd10 MOV EAX,dword ptr [EDI] */
    {   /* 0088fd12 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0088fd14 MOV ECX,EDI */
    {   /* 0088fd16 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x88fd19u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fd16u; recomp_jump(c, 0x88fd19u); return;
}
__attribute__((noinline)) void fn_0088fd19(X86 *RECOMP_CTX c) {
    {   /* 0088fd19 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0088fd1b MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0088fd1f FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x88fd23u; recomp_jump(c, 0x88fd2bu); return; }  /* 0088fd23 JGE 0x88fd2b */
    c->eip = 0x88fd23u; recomp_jump(c, 0x88fd25u); return;
}
__attribute__((noinline)) void fn_0088fd25(X86 *RECOMP_CTX c) {
    {   /* 0088fd25 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x88fd25u; recomp_jump(c, 0x88fd2bu); return;
}
__attribute__((noinline)) void fn_0088fd2b(X86 *RECOMP_CTX c) {
    {   /* 0088fd2b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 0088fd2d MOV dword ptr [ESP + 0x30],EBX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0088fd31 FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x88fd35u; recomp_jump(c, 0x88fd3du); return; }  /* 0088fd35 JGE 0x88fd3d */
    c->eip = 0x88fd35u; recomp_jump(c, 0x88fd37u); return;
}
__attribute__((noinline)) void fn_0088fd37(X86 *RECOMP_CTX c) {
    {   /* 0088fd37 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x88fd37u; recomp_jump(c, 0x88fd3du); return;
}
__attribute__((noinline)) void fn_0088fd3d(X86 *RECOMP_CTX c) {
    {   /* 0088fd3d FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0088fd3f MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0088fd43 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x88fd43u; recomp_jump(c, 0x88fd47u); return;
}
__attribute__((noinline)) void fn_0088fd47(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0088fd47 MOV EAX,dword ptr [EBP] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0088fd4a MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0088fd4d XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0088fd4f CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x88fd51u; recomp_jump(c, 0x88fd5au); return; }  /* 0088fd51 JE 0x88fd5a */
    c->eip = 0x88fd51u; recomp_jump(c, 0x88fd53u); return;
}
__attribute__((noinline)) void fn_0088fd53(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0088fd53 MOV EDX,dword ptr [ECX] */
    {   /* 0088fd55 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x88fd58u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fd55u; recomp_jump(c, 0x88fd58u); return;
}
__attribute__((noinline)) void fn_0088fd58(X86 *RECOMP_CTX c) {
    c->eip = 0x88fd58u; recomp_jump(c, 0x88fd5cu); return;  /* 0088fd58 JMP 0x88fd5c */
}
__attribute__((noinline)) void fn_0088fd5a(X86 *RECOMP_CTX c) {
    {   /* 0088fd5a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x88fd5au; recomp_jump(c, 0x88fd5cu); return;
}
__attribute__((noinline)) void fn_0088fd5c(X86 *RECOMP_CTX c) {
    {   /* 0088fd5c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0088fd5e MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0088fd62 FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x88fd66u; recomp_jump(c, 0x88fd6eu); return; }  /* 0088fd66 JGE 0x88fd6e */
    c->eip = 0x88fd66u; recomp_jump(c, 0x88fd68u); return;
}
__attribute__((noinline)) void fn_0088fd68(X86 *RECOMP_CTX c) {
    {   /* 0088fd68 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x88fd68u; recomp_jump(c, 0x88fd6eu); return;
}
__attribute__((noinline)) void fn_0088fd6e(X86 *RECOMP_CTX c) {
    {   /* 0088fd6e FDIVR float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[5] = rd32(c->r[5]);  /* 0088fd74 MOV EBP,dword ptr [EBP] */
    c->r[1] = rd32((c->r[5] + 0x20u));  /* 0088fd77 MOV ECX,dword ptr [EBP + 0x20] */
    {   /* 0088fd7a CMP ECX,EBX */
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
    {   /* 0088fd7c FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x88fd80u; recomp_jump(c, 0x88fd89u); return; }  /* 0088fd80 JE 0x88fd89 */
    c->eip = 0x88fd80u; recomp_jump(c, 0x88fd82u); return;
}
__attribute__((noinline)) void fn_0088fd82(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0088fd82 MOV EAX,dword ptr [ECX] */
    {   /* 0088fd84 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x88fd87u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fd84u; recomp_jump(c, 0x88fd87u); return;
}
__attribute__((noinline)) void fn_0088fd87(X86 *RECOMP_CTX c) {
    c->eip = 0x88fd87u; recomp_jump(c, 0x88fd8bu); return;  /* 0088fd87 JMP 0x88fd8b */
}
__attribute__((noinline)) void fn_0088fd89(X86 *RECOMP_CTX c) {
    {   /* 0088fd89 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x88fd89u; recomp_jump(c, 0x88fd8bu); return;
}
__attribute__((noinline)) void fn_0088fd8b(X86 *RECOMP_CTX c) {
    {   /* 0088fd8b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0088fd8d MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0088fd91 FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x88fd95u; recomp_jump(c, 0x88fd9du); return; }  /* 0088fd95 JGE 0x88fd9d */
    c->eip = 0x88fd95u; recomp_jump(c, 0x88fd97u); return;
}
__attribute__((noinline)) void fn_0088fd97(X86 *RECOMP_CTX c) {
    {   /* 0088fd97 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x88fd97u; recomp_jump(c, 0x88fd9du); return;
}
__attribute__((noinline)) void fn_0088fd9d(X86 *RECOMP_CTX c) {
    {   /* 0088fd9d FDIVR float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 0088fda3 MOV ECX,dword ptr [EDI + 0x20] */
    {   /* 0088fda6 CMP ECX,EBX */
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
    {   /* 0088fda8 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x88fdacu; recomp_jump(c, 0x88fdb5u); return; }  /* 0088fdac JE 0x88fdb5 */
    c->eip = 0x88fdacu; recomp_jump(c, 0x88fdaeu); return;
}
__attribute__((noinline)) void fn_0088fdae(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0088fdae MOV EDX,dword ptr [ECX] */
    {   /* 0088fdb0 CALL dword ptr [EDX + 0x4c] */
        uint32_t t_ = rd32((c->r[2] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x88fdb3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fdb0u; recomp_jump(c, 0x88fdb3u); return;
}
__attribute__((noinline)) void fn_0088fdb3(X86 *RECOMP_CTX c) {
    c->eip = 0x88fdb3u; recomp_jump(c, 0x88fdb7u); return;  /* 0088fdb3 JMP 0x88fdb7 */
}
__attribute__((noinline)) void fn_0088fdb5(X86 *RECOMP_CTX c) {
    {   /* 0088fdb5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x88fdb5u; recomp_jump(c, 0x88fdb7u); return;
}
__attribute__((noinline)) void fn_0088fdb7(X86 *RECOMP_CTX c) {
    {   /* 0088fdb7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0088fdb9 MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0088fdbd FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x88fdc1u; recomp_jump(c, 0x88fdc9u); return; }  /* 0088fdc1 JGE 0x88fdc9 */
    c->eip = 0x88fdc1u; recomp_jump(c, 0x88fdc3u); return;
}
__attribute__((noinline)) void fn_0088fdc3(X86 *RECOMP_CTX c) {
    {   /* 0088fdc3 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x88fdc3u; recomp_jump(c, 0x88fdc9u); return;
}
__attribute__((noinline)) void fn_0088fdc9(X86 *RECOMP_CTX c) {
    {   /* 0088fdc9 FDIVR float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[1] = rd32((c->r[7] + 0x20u));  /* 0088fdcf MOV ECX,dword ptr [EDI + 0x20] */
    {   /* 0088fdd2 CMP ECX,EBX */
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
    {   /* 0088fdd4 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x88fdd8u; recomp_jump(c, 0x88fde1u); return; }  /* 0088fdd8 JE 0x88fde1 */
    c->eip = 0x88fdd8u; recomp_jump(c, 0x88fddau); return;
}
__attribute__((noinline)) void fn_0088fdda(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0088fdda MOV EAX,dword ptr [ECX] */
    {   /* 0088fddc CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x88fddfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fddcu; recomp_jump(c, 0x88fddfu); return;
}
__attribute__((noinline)) void fn_0088fddf(X86 *RECOMP_CTX c) {
    c->eip = 0x88fddfu; recomp_jump(c, 0x88fde3u); return;  /* 0088fddf JMP 0x88fde3 */
}
__attribute__((noinline)) void fn_0088fde1(X86 *RECOMP_CTX c) {
    {   /* 0088fde1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x88fde1u; recomp_jump(c, 0x88fde3u); return;
}
__attribute__((noinline)) void fn_0088fde3(X86 *RECOMP_CTX c) {
    {   /* 0088fde3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0088fde5 MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0088fde9 FILD dword ptr [ESP + 0x30] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x88fdedu; recomp_jump(c, 0x88fdf5u); return; }  /* 0088fded JGE 0x88fdf5 */
    c->eip = 0x88fdedu; recomp_jump(c, 0x88fdefu); return;
}
__attribute__((noinline)) void fn_0088fdef(X86 *RECOMP_CTX c) {
    {   /* 0088fdef FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x88fdefu; recomp_jump(c, 0x88fdf5u); return;
}
__attribute__((noinline)) void fn_0088fdf5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0088fdf5 MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 0088fdf8 FDIVR float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    wr32((c->r[6] + 0xc8u), (uint32_t)(c->r[3]));  /* 0088fdfe MOV dword ptr [ESI + 0xc8],EBX */
    wr32((c->r[6] + 0xc4u), (uint32_t)(c->r[3]));  /* 0088fe04 MOV dword ptr [ESI + 0xc4],EBX */
    wr32((c->r[6] + 0xccu), (uint32_t)(c->r[3]));  /* 0088fe0a MOV dword ptr [ESI + 0xcc],EBX */
    wr32((c->r[6] + 0xc0u), (uint32_t)(c->r[3]));  /* 0088fe10 MOV dword ptr [ESI + 0xc0],EBX */
    c->r[1] = rd32(0xad2120u);  /* 0088fe16 MOV ECX,dword ptr [0xad2120] */
    wr32((c->r[6] + 0xc4u), (uint32_t)(c->r[1]));  /* 0088fe1c MOV dword ptr [ESI + 0xc4],ECX */
    c->r[2] = rd32(0xad2124u);  /* 0088fe22 MOV EDX,dword ptr [0xad2124] */
    wr32((c->r[6] + 0xc8u), (uint32_t)(c->r[2]));  /* 0088fe28 MOV dword ptr [ESI + 0xc8],EDX */
    c->r[1] = rd32((c->r[0] + 0x24u));  /* 0088fe2e MOV ECX,dword ptr [EAX + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x4u));  /* 0088fe31 MOV EDI,dword ptr [ECX + 0x4] */
    c->r[5] = rd32((c->r[7] + 0x4u));  /* 0088fe34 MOV EBP,dword ptr [EDI + 0x4] */
    {   /* 0088fe37 ADD EDI,0x4 */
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
    {   /* 0088fe3a CMP EBP,EBX */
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
    {   /* 0088fe3c FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x88fe40u; recomp_jump(c, 0x88fe72u); return; }  /* 0088fe40 JE 0x88fe72 */
    c->eip = 0x88fe40u; recomp_jump(c, 0x88fe42u); return;
}
__attribute__((noinline)) void fn_0088fe42(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x4u);  /* 0088fe42 LEA EDX,dword ptr [EBP + 0x4] */
    {   /* 0088fe45 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fe46 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x88fe4cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fe46u; recomp_jump(c, 0x88fe4cu); return;
}
__attribute__((noinline)) void fn_0088fe4c(X86 *RECOMP_CTX c) {
    {   /* 0088fe4c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88fe4eu; recomp_jump(c, 0x88fe67u); return; }  /* 0088fe4e JNE 0x88fe67 */
    c->eip = 0x88fe4eu; recomp_jump(c, 0x88fe50u); return;
}
__attribute__((noinline)) void fn_0088fe50(X86 *RECOMP_CTX c) {
    {   /* 0088fe50 CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x88fe52u; recomp_jump(c, 0x88fe67u); return; }  /* 0088fe52 JE 0x88fe67 */
    c->eip = 0x88fe52u; recomp_jump(c, 0x88fe54u); return;
}
__attribute__((noinline)) void fn_0088fe54(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 0088fe54 MOV EAX,dword ptr [EBP] */
    c->r[3] = 0x1u;  /* 0088fe57 MOV EBX,0x1 */
    {   /* 0088fe5c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0088fe5d MOV ECX,EBP */
    {   /* 0088fe5f CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x88fe61u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88fe5fu; recomp_jump(c, 0x88fe61u); return;
}
__attribute__((noinline)) void fn_0088fe61(X86 *RECOMP_CTX c) {
    {   /* 0088fe61 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[5]));  /* 0088fe63 MOV dword ptr [EDI],EBP */
    c->eip = 0x88fe65u; recomp_jump(c, 0x88fe79u); return;  /* 0088fe65 JMP 0x88fe79 */
}
__attribute__((noinline)) void fn_0088fe67(X86 *RECOMP_CTX c) {
    {   /* 0088fe67 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = 0x1u;  /* 0088fe69 MOV EBX,0x1 */
    wr32(c->r[7], (uint32_t)(c->r[5]));  /* 0088fe6e MOV dword ptr [EDI],EBP */
    c->eip = 0x88fe70u; recomp_jump(c, 0x88fe79u); return;  /* 0088fe70 JMP 0x88fe79 */
}
__attribute__((noinline)) void fn_0088fe72(X86 *RECOMP_CTX c) {
    c->r[3] = 0x1u;  /* 0088fe72 MOV EBX,0x1 */
    {   /* 0088fe77 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x88fe77u; recomp_jump(c, 0x88fe79u); return;
}
__attribute__((noinline)) void fn_0088fe79(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb52a10u)) & 0xffu);  /* 0088fe79 MOV AL,byte ptr [0xb52a10] */
    {   /* 0088fe7e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x88fe80u; recomp_jump(c, 0x88ff61u); return; }  /* 0088fe80 JE 0x88ff61 */
    c->eip = 0x88fe80u; recomp_jump(c, 0x88fe86u); return;
}
__attribute__((noinline)) void fn_0088fe86(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f410u);  /* 0088fe86 MOV ECX,dword ptr [0xb4f410] */
    {   /* 0088fe8c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fe8d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fe8e PUSH 0x6 */
        uint32_t v_ = 0x6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fe90 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fe91 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb4f248u);  /* 0088fe92 MOV ECX,dword ptr [0xb4f248] */
    {   /* 0088fe98 CALL 0x86d1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88fe9du);
        recomp_call(c, 0x86d1b0u);
    }
    c->eip = 0x88fe98u; recomp_jump(c, 0x88fe9du); return;
}
__attribute__((noinline)) void fn_0088fe9d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0088fe9d MOV EDX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0088fea1 MOV ECX,dword ptr [ESP + 0x1c] */
    wr32(0xad2540u, (uint32_t)(c->r[2]));  /* 0088fea5 MOV dword ptr [0xad2540],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0088feab MOV EDX,dword ptr [ESP + 0x20] */
    c->r[7] = c->r[0];  /* 0088feaf MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0088feb1 MOV EAX,dword ptr [ESP + 0x18] */
    wr32(0xad2544u, (uint32_t)(c->r[0]));  /* 0088feb5 MOV dword ptr [0xad2544],EAX */
    c->r[0] = rd32((c->r[4] + 0x4cu));  /* 0088feba MOV EAX,dword ptr [ESP + 0x4c] */
    wr32(0xad2548u, (uint32_t)(c->r[1]));  /* 0088febe MOV dword ptr [0xad2548],ECX */
    wr32(0xad254cu, (uint32_t)(c->r[2]));  /* 0088fec4 MOV dword ptr [0xad254c],EDX */
    wr32((c->r[6] + 0xbcu), (uint32_t)(c->r[5]));  /* 0088feca MOV dword ptr [ESI + 0xbc],EBP */
    wr32((c->r[6] + 0x90u), (uint32_t)(0x4u));  /* 0088fed0 MOV dword ptr [ESI + 0x90],0x4 */
    c->r[1] = rd32(c->r[0]);  /* 0088feda MOV ECX,dword ptr [EAX] */
    {   /* 0088fedc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0088fedd MOV ECX,ESI */
    {   /* 0088fedf CALL 0x8bc620 */
        c->r[4] -= 4; wr32(c->r[4], 0x88fee4u);
        recomp_call(c, 0x8bc620u);
    }
    c->eip = 0x88fedfu; recomp_jump(c, 0x88fee4u); return;
}
__attribute__((noinline)) void fn_0088fee4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0088fee4 MOV ECX,EDI */
    {   /* 0088fee6 CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x88feebu);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x88fee6u; recomp_jump(c, 0x88feebu); return;
}
__attribute__((noinline)) void fn_0088feeb(X86 *RECOMP_CTX c) {
    {   /* 0088feeb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088feec PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088feed CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x88fef2u);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x88feedu; recomp_jump(c, 0x88fef2u); return;
}
__attribute__((noinline)) void fn_0088fef2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0088fef2 MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32((c->r[1] + 0x200u));  /* 0088fef8 MOV EAX,dword ptr [ECX + 0x200] */
    {   /* 0088fefe ADD ESP,0x8 */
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
    {   /* 0088ff01 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x88ff03u; recomp_jump(c, 0x88ff0du); return; }  /* 0088ff03 JE 0x88ff0d */
    c->eip = 0x88ff03u; recomp_jump(c, 0x88ff05u); return;
}
__attribute__((noinline)) void fn_0088ff05(X86 *RECOMP_CTX c) {
    {   /* 0088ff05 CMP dword ptr [ECX + 0x204],EBX */
        uint32_t ad_ = (c->r[1] + 0x204u);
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
    if (!c->eflags_zf) { c->eip = 0x88ff0bu; recomp_jump(c, 0x88ff25u); return; }  /* 0088ff0b JNE 0x88ff25 */
    c->eip = 0x88ff0bu; recomp_jump(c, 0x88ff0du); return;
}
__attribute__((noinline)) void fn_0088ff0d(X86 *RECOMP_CTX c) {
    {   /* 0088ff0d CMP byte ptr [ECX + 0x20c],0x1 */
        uint32_t ad_ = (c->r[1] + 0x20cu);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88ff14u; recomp_jump(c, 0x88ff25u); return; }  /* 0088ff14 JNE 0x88ff25 */
    c->eip = 0x88ff14u; recomp_jump(c, 0x88ff16u); return;
}
__attribute__((noinline)) void fn_0088ff16(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0088ff16 MOV EDX,dword ptr [ECX] */
    {   /* 0088ff18 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ff19 CALL dword ptr [EDX + 0x144] */
        uint32_t t_ = rd32((c->r[2] + 0x144u));
        c->r[4] -= 4; wr32(c->r[4], 0x88ff1fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88ff19u; recomp_jump(c, 0x88ff1fu); return;
}
__attribute__((noinline)) void fn_0088ff1f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0088ff1f MOV ECX,dword ptr [0xae8000] */
    c->eip = 0x88ff1fu; recomp_jump(c, 0x88ff25u); return;
}
__attribute__((noinline)) void fn_0088ff25(X86 *RECOMP_CTX c) {
    {   /* 0088ff25 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0088ff26 MOV ECX,dword ptr [ESP + 0x4c] */
    {   /* 0088ff2a CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ff2fu);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x88ff2au; recomp_jump(c, 0x88ff2fu); return;
}
__attribute__((noinline)) void fn_0088ff2f(X86 *RECOMP_CTX c) {
    {   /* 0088ff2f CALL 0x87b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ff34u);
        recomp_call(c, 0x87b250u);
    }
    c->eip = 0x88ff2fu; recomp_jump(c, 0x88ff34u); return;
}
__attribute__((noinline)) void fn_0088ff34(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0088ff34 MOV ECX,EDI */
    {   /* 0088ff36 CALL 0x4053a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ff3bu);
        recomp_call(c, 0x4053a0u);
    }
    c->eip = 0x88ff36u; recomp_jump(c, 0x88ff3bu); return;
}
__attribute__((noinline)) void fn_0088ff3b(X86 *RECOMP_CTX c) {
    {   /* 0088ff3b PUSH 0x9 */
        uint32_t v_ = 0x9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[0];  /* 0088ff3d MOV EBP,EAX */
    {   /* 0088ff3f CALL 0x84cb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ff44u);
        recomp_call(c, 0x84cb80u);
    }
    c->eip = 0x88ff3fu; recomp_jump(c, 0x88ff44u); return;
}
__attribute__((noinline)) void fn_0088ff44(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0088ff44 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0088ff47 ADD ESP,0x4 */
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
    {   /* 0088ff4a ADD EAX,0x4 */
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
    {   /* 0088ff4d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ff4e CALL 0x8ab730 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ff53u);
        recomp_call(c, 0x8ab730u);
    }
    c->eip = 0x88ff4eu; recomp_jump(c, 0x88ff53u); return;
}
__attribute__((noinline)) void fn_0088ff53(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f248u);  /* 0088ff53 MOV ECX,dword ptr [0xb4f248] */
    {   /* 0088ff59 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ff5a CALL 0x86cc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ff5fu);
        recomp_call(c, 0x86cc30u);
    }
    c->eip = 0x88ff5au; recomp_jump(c, 0x88ff5fu); return;
}
__attribute__((noinline)) void fn_0088ff5f(X86 *RECOMP_CTX c) {
    {   /* 0088ff5f XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x88ff5fu; recomp_jump(c, 0x88ff61u); return;
}
__attribute__((noinline)) void fn_0088ff61(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0088ff61 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0088ff65 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0088ff69 MOV EDX,dword ptr [ESP + 0x1c] */
    wr32(0xad2540u, (uint32_t)(c->r[0]));  /* 0088ff6d MOV dword ptr [0xad2540],EAX */
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0088ff72 MOV EAX,dword ptr [ESP + 0x20] */
    wr32(0xad2544u, (uint32_t)(c->r[1]));  /* 0088ff76 MOV dword ptr [0xad2544],ECX */
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0088ff7c MOV ECX,dword ptr [ESP + 0x4c] */
    wr32(0xad2548u, (uint32_t)(c->r[2]));  /* 0088ff80 MOV dword ptr [0xad2548],EDX */
    wr32(0xad254cu, (uint32_t)(c->r[0]));  /* 0088ff86 MOV dword ptr [0xad254c],EAX */
    wr32((c->r[6] + 0xbcu), (uint32_t)(c->r[5]));  /* 0088ff8b MOV dword ptr [ESI + 0xbc],EBP */
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[5]));  /* 0088ff91 MOV dword ptr [ESI + 0x90],EBP */
    c->r[2] = rd32(c->r[1]);  /* 0088ff97 MOV EDX,dword ptr [ECX] */
    {   /* 0088ff99 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0088ff9a MOV ECX,ESI */
    {   /* 0088ff9c CALL 0x8bc620 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ffa1u);
        recomp_call(c, 0x8bc620u);
    }
    c->eip = 0x88ff9cu; recomp_jump(c, 0x88ffa1u); return;
}
__attribute__((noinline)) void fn_0088ffa1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0088ffa1 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0088ffa5 CALL 0x87af00 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ffaau);
        recomp_call(c, 0x87af00u);
    }
    c->eip = 0x88ffa5u; recomp_jump(c, 0x88ffaau); return;
}
__attribute__((noinline)) void fn_0088ffaa(X86 *RECOMP_CTX c) {
    {   /* 0088ffaa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ffab PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ffac CALL 0x87b200 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ffb1u);
        recomp_call(c, 0x87b200u);
    }
    c->eip = 0x88ffacu; recomp_jump(c, 0x88ffb1u); return;
}
__attribute__((noinline)) void fn_0088ffb1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0088ffb1 MOV ECX,dword ptr [0xae8000] */
    c->r[0] = rd32((c->r[1] + 0x200u));  /* 0088ffb7 MOV EAX,dword ptr [ECX + 0x200] */
    {   /* 0088ffbd ADD ESP,0x8 */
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
    {   /* 0088ffc0 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x88ffc2u; recomp_jump(c, 0x88ffccu); return; }  /* 0088ffc2 JE 0x88ffcc */
    c->eip = 0x88ffc2u; recomp_jump(c, 0x88ffc4u); return;
}
__attribute__((noinline)) void fn_0088ffc4(X86 *RECOMP_CTX c) {
    {   /* 0088ffc4 CMP dword ptr [ECX + 0x204],EBX */
        uint32_t ad_ = (c->r[1] + 0x204u);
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
    if (!c->eflags_zf) { c->eip = 0x88ffcau; recomp_jump(c, 0x88ffe4u); return; }  /* 0088ffca JNE 0x88ffe4 */
    c->eip = 0x88ffcau; recomp_jump(c, 0x88ffccu); return;
}
__attribute__((noinline)) void fn_0088ffcc(X86 *RECOMP_CTX c) {
    {   /* 0088ffcc CMP byte ptr [ECX + 0x20c],0x1 */
        uint32_t ad_ = (c->r[1] + 0x20cu);
        uint32_t a_ = rd8(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x88ffd3u; recomp_jump(c, 0x88ffe4u); return; }  /* 0088ffd3 JNE 0x88ffe4 */
    c->eip = 0x88ffd3u; recomp_jump(c, 0x88ffd5u); return;
}
__attribute__((noinline)) void fn_0088ffd5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0088ffd5 MOV EAX,dword ptr [ECX] */
    {   /* 0088ffd7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088ffd8 CALL dword ptr [EAX + 0x144] */
        uint32_t t_ = rd32((c->r[0] + 0x144u));
        c->r[4] -= 4; wr32(c->r[4], 0x88ffdeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x88ffd8u; recomp_jump(c, 0x88ffdeu); return;
}
__attribute__((noinline)) void fn_0088ffde(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae8000u);  /* 0088ffde MOV ECX,dword ptr [0xae8000] */
    c->eip = 0x88ffdeu; recomp_jump(c, 0x88ffe4u); return;
}
__attribute__((noinline)) void fn_0088ffe4(X86 *RECOMP_CTX c) {
    {   /* 0088ffe4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x4cu));  /* 0088ffe5 MOV ECX,dword ptr [ESP + 0x4c] */
    {   /* 0088ffe9 CALL 0x7004f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x88ffeeu);
        recomp_call(c, 0x7004f0u);
    }
    c->eip = 0x88ffe9u; recomp_jump(c, 0x88ffeeu); return;
}
__attribute__((noinline)) void fn_0088ffee(X86 *RECOMP_CTX c) {
    {   /* 0088ffee CALL 0x87b250 */
        c->r[4] -= 4; wr32(c->r[4], 0x88fff3u);
        recomp_call(c, 0x87b250u);
    }
    c->eip = 0x88ffeeu; recomp_jump(c, 0x88fff3u); return;
}
__attribute__((noinline)) void fn_0088fff3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4f410u);  /* 0088fff3 MOV ECX,dword ptr [0xb4f410] */
    {   /* 0088fff9 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0088fffb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xb4f248u);  /* 0088fffc MOV ECX,dword ptr [0xb4f248] */
    {   /* 00890002 CALL 0x86d150 */
        c->r[4] -= 4; wr32(c->r[4], 0x890007u);
        recomp_call(c, 0x86d150u);
    }
    c->eip = 0x890002u; recomp_jump(c, 0x890007u); return;
}
bool unit_0088e425(X86* c, uint32_t va) {
    switch (va) {
    case 0x88e425: fn_0088e425(c); return true;
    case 0x88e434: fn_0088e434(c); return true;
    case 0x88e439: fn_0088e439(c); return true;
    case 0x88e43d: fn_0088e43d(c); return true;
    case 0x88e441: fn_0088e441(c); return true;
    case 0x88e447: fn_0088e447(c); return true;
    case 0x88e45e: fn_0088e45e(c); return true;
    case 0x88e46b: fn_0088e46b(c); return true;
    case 0x88e470: fn_0088e470(c); return true;
    case 0x88e473: fn_0088e473(c); return true;
    case 0x88e481: fn_0088e481(c); return true;
    case 0x88e497: fn_0088e497(c); return true;
    case 0x88e49b: fn_0088e49b(c); return true;
    case 0x88e4a0: fn_0088e4a0(c); return true;
    case 0x88e4a3: fn_0088e4a3(c); return true;
    case 0x88e4b1: fn_0088e4b1(c); return true;
    case 0x88e4be: fn_0088e4be(c); return true;
    case 0x88e4c3: fn_0088e4c3(c); return true;
    case 0x88e4c6: fn_0088e4c6(c); return true;
    case 0x88e4d4: fn_0088e4d4(c); return true;
    case 0x88e4e1: fn_0088e4e1(c); return true;
    case 0x88e4e6: fn_0088e4e6(c); return true;
    case 0x88e4e9: fn_0088e4e9(c); return true;
    case 0x88e4f7: fn_0088e4f7(c); return true;
    case 0x88e500: fn_0088e500(c); return true;
    case 0x88e50d: fn_0088e50d(c); return true;
    case 0x88e512: fn_0088e512(c); return true;
    case 0x88e515: fn_0088e515(c); return true;
    case 0x88e523: fn_0088e523(c); return true;
    case 0x88e530: fn_0088e530(c); return true;
    case 0x88e535: fn_0088e535(c); return true;
    case 0x88e538: fn_0088e538(c); return true;
    case 0x88e546: fn_0088e546(c); return true;
    case 0x88e553: fn_0088e553(c); return true;
    case 0x88e558: fn_0088e558(c); return true;
    case 0x88e55b: fn_0088e55b(c); return true;
    case 0x88e563: fn_0088e563(c); return true;
    case 0x88e567: fn_0088e567(c); return true;
    case 0x88e56c: fn_0088e56c(c); return true;
    case 0x88e56f: fn_0088e56f(c); return true;
    case 0x88e575: fn_0088e575(c); return true;
    case 0x88e57d: fn_0088e57d(c); return true;
    case 0x88e58a: fn_0088e58a(c); return true;
    case 0x88e58f: fn_0088e58f(c); return true;
    case 0x88e592: fn_0088e592(c); return true;
    case 0x88e5a0: fn_0088e5a0(c); return true;
    case 0x88e5ad: fn_0088e5ad(c); return true;
    case 0x88e5b2: fn_0088e5b2(c); return true;
    case 0x88e5b5: fn_0088e5b5(c); return true;
    case 0x88e5c3: fn_0088e5c3(c); return true;
    case 0x88e5d0: fn_0088e5d0(c); return true;
    case 0x88e5d5: fn_0088e5d5(c); return true;
    case 0x88e5d8: fn_0088e5d8(c); return true;
    case 0x88e5e6: fn_0088e5e6(c); return true;
    case 0x88e5f3: fn_0088e5f3(c); return true;
    case 0x88e5f8: fn_0088e5f8(c); return true;
    case 0x88e5fb: fn_0088e5fb(c); return true;
    case 0x88e60c: fn_0088e60c(c); return true;
    case 0x88e619: fn_0088e619(c); return true;
    case 0x88e61e: fn_0088e61e(c); return true;
    case 0x88e621: fn_0088e621(c); return true;
    case 0x88e62f: fn_0088e62f(c); return true;
    case 0x88e642: fn_0088e642(c); return true;
    case 0x88e646: fn_0088e646(c); return true;
    case 0x88e650: fn_0088e650(c); return true;
    case 0x88e654: fn_0088e654(c); return true;
    case 0x88e658: fn_0088e658(c); return true;
    case 0x88e660: fn_0088e660(c); return true;
    case 0x88e667: fn_0088e667(c); return true;
    case 0x88e671: fn_0088e671(c); return true;
    case 0x88e684: fn_0088e684(c); return true;
    case 0x88e688: fn_0088e688(c); return true;
    case 0x88e692: fn_0088e692(c); return true;
    case 0x88e696: fn_0088e696(c); return true;
    case 0x88e69a: fn_0088e69a(c); return true;
    case 0x88e6a2: fn_0088e6a2(c); return true;
    case 0x88e6a9: fn_0088e6a9(c); return true;
    case 0x88e6b3: fn_0088e6b3(c); return true;
    case 0x88e6c0: fn_0088e6c0(c); return true;
    case 0x88e6ca: fn_0088e6ca(c); return true;
    case 0x88e6dc: fn_0088e6dc(c); return true;
    case 0x88e6e0: fn_0088e6e0(c); return true;
    case 0x88e6f1: fn_0088e6f1(c); return true;
    case 0x88e6f6: fn_0088e6f6(c); return true;
    case 0x88e700: fn_0088e700(c); return true;
    case 0x88e707: fn_0088e707(c); return true;
    case 0x88e714: fn_0088e714(c); return true;
    case 0x88e723: fn_0088e723(c); return true;
    case 0x88e728: fn_0088e728(c); return true;
    case 0x88e72c: fn_0088e72c(c); return true;
    case 0x88e738: fn_0088e738(c); return true;
    case 0x88e74f: fn_0088e74f(c); return true;
    case 0x88e759: fn_0088e759(c); return true;
    case 0x88e76b: fn_0088e76b(c); return true;
    case 0x88e76f: fn_0088e76f(c); return true;
    case 0x88e780: fn_0088e780(c); return true;
    case 0x88e785: fn_0088e785(c); return true;
    case 0x88e78f: fn_0088e78f(c); return true;
    case 0x88e796: fn_0088e796(c); return true;
    case 0x88e7a3: fn_0088e7a3(c); return true;
    case 0x88e7b2: fn_0088e7b2(c); return true;
    case 0x88e7b7: fn_0088e7b7(c); return true;
    case 0x88e7bb: fn_0088e7bb(c); return true;
    case 0x88e7c7: fn_0088e7c7(c); return true;
    case 0x88e7de: fn_0088e7de(c); return true;
    case 0x88e7eb: fn_0088e7eb(c); return true;
    case 0x88e7f0: fn_0088e7f0(c); return true;
    case 0x88e7f3: fn_0088e7f3(c); return true;
    case 0x88e801: fn_0088e801(c); return true;
    case 0x88e80e: fn_0088e80e(c); return true;
    case 0x88e813: fn_0088e813(c); return true;
    case 0x88e816: fn_0088e816(c); return true;
    case 0x88e824: fn_0088e824(c); return true;
    case 0x88e831: fn_0088e831(c); return true;
    case 0x88e836: fn_0088e836(c); return true;
    case 0x88e839: fn_0088e839(c); return true;
    case 0x88e847: fn_0088e847(c); return true;
    case 0x88e854: fn_0088e854(c); return true;
    case 0x88e859: fn_0088e859(c); return true;
    case 0x88e85c: fn_0088e85c(c); return true;
    case 0x88e86a: fn_0088e86a(c); return true;
    case 0x88e877: fn_0088e877(c); return true;
    case 0x88e87c: fn_0088e87c(c); return true;
    case 0x88e87f: fn_0088e87f(c); return true;
    case 0x88e88d: fn_0088e88d(c); return true;
    case 0x88e89a: fn_0088e89a(c); return true;
    case 0x88e89f: fn_0088e89f(c); return true;
    case 0x88e8a2: fn_0088e8a2(c); return true;
    case 0x88e8b0: fn_0088e8b0(c); return true;
    case 0x88e8bd: fn_0088e8bd(c); return true;
    case 0x88e8c2: fn_0088e8c2(c); return true;
    case 0x88e8c5: fn_0088e8c5(c); return true;
    case 0x88e8d3: fn_0088e8d3(c); return true;
    case 0x88e8e0: fn_0088e8e0(c); return true;
    case 0x88e8e5: fn_0088e8e5(c); return true;
    case 0x88e8e8: fn_0088e8e8(c); return true;
    case 0x88e8f6: fn_0088e8f6(c); return true;
    case 0x88e903: fn_0088e903(c); return true;
    case 0x88e908: fn_0088e908(c); return true;
    case 0x88e90b: fn_0088e90b(c); return true;
    case 0x88e919: fn_0088e919(c); return true;
    case 0x88e926: fn_0088e926(c); return true;
    case 0x88e92b: fn_0088e92b(c); return true;
    case 0x88e92e: fn_0088e92e(c); return true;
    case 0x88e93f: fn_0088e93f(c); return true;
    case 0x88e94c: fn_0088e94c(c); return true;
    case 0x88e951: fn_0088e951(c); return true;
    case 0x88e954: fn_0088e954(c); return true;
    case 0x88e962: fn_0088e962(c); return true;
    case 0x88e975: fn_0088e975(c); return true;
    case 0x88e979: fn_0088e979(c); return true;
    case 0x88e983: fn_0088e983(c); return true;
    case 0x88e987: fn_0088e987(c); return true;
    case 0x88e98b: fn_0088e98b(c); return true;
    case 0x88e993: fn_0088e993(c); return true;
    case 0x88e99a: fn_0088e99a(c); return true;
    case 0x88e9a4: fn_0088e9a4(c); return true;
    case 0x88e9b7: fn_0088e9b7(c); return true;
    case 0x88e9bb: fn_0088e9bb(c); return true;
    case 0x88e9c5: fn_0088e9c5(c); return true;
    case 0x88e9c9: fn_0088e9c9(c); return true;
    case 0x88e9cd: fn_0088e9cd(c); return true;
    case 0x88e9d5: fn_0088e9d5(c); return true;
    case 0x88e9dc: fn_0088e9dc(c); return true;
    case 0x88e9e6: fn_0088e9e6(c); return true;
    case 0x88e9f6: fn_0088e9f6(c); return true;
    case 0x88ea07: fn_0088ea07(c); return true;
    case 0x88ea0c: fn_0088ea0c(c); return true;
    case 0x88ea20: fn_0088ea20(c); return true;
    case 0x88ea30: fn_0088ea30(c); return true;
    case 0x88ea3d: fn_0088ea3d(c); return true;
    case 0x88ea43: fn_0088ea43(c); return true;
    case 0x88ea50: fn_0088ea50(c); return true;
    case 0x88ea77: fn_0088ea77(c); return true;
    case 0x88ea9a: fn_0088ea9a(c); return true;
    case 0x88eab9: fn_0088eab9(c); return true;
    case 0x88ead8: fn_0088ead8(c); return true;
    case 0x88eb30: fn_0088eb30(c); return true;
    case 0x88eb36: fn_0088eb36(c); return true;
    case 0x88eb40: fn_0088eb40(c); return true;
    case 0x88eb44: fn_0088eb44(c); return true;
    case 0x88eb48: fn_0088eb48(c); return true;
    case 0x88eb51: fn_0088eb51(c); return true;
    case 0x88eb53: fn_0088eb53(c); return true;
    case 0x88eb61: fn_0088eb61(c); return true;
    case 0x88eb70: fn_0088eb70(c); return true;
    case 0x88eb76: fn_0088eb76(c); return true;
    case 0x88eb80: fn_0088eb80(c); return true;
    case 0x88eb84: fn_0088eb84(c); return true;
    case 0x88eb88: fn_0088eb88(c); return true;
    case 0x88eb91: fn_0088eb91(c); return true;
    case 0x88eb93: fn_0088eb93(c); return true;
    case 0x88eba1: fn_0088eba1(c); return true;
    case 0x88ebac: fn_0088ebac(c); return true;
    case 0x88ebb0: fn_0088ebb0(c); return true;
    case 0x88ebba: fn_0088ebba(c); return true;
    case 0x88ebbe: fn_0088ebbe(c); return true;
    case 0x88ebc2: fn_0088ebc2(c); return true;
    case 0x88ebca: fn_0088ebca(c); return true;
    case 0x88ebd1: fn_0088ebd1(c); return true;
    case 0x88ebdb: fn_0088ebdb(c); return true;
    case 0x88ec16: fn_0088ec16(c); return true;
    case 0x88ec21: fn_0088ec21(c); return true;
    case 0x88ec2a: fn_0088ec2a(c); return true;
    case 0x88ec3a: fn_0088ec3a(c); return true;
    case 0x88ec60: fn_0088ec60(c); return true;
    case 0x88ec68: fn_0088ec68(c); return true;
    case 0x88ec6f: fn_0088ec6f(c); return true;
    case 0x88ec75: fn_0088ec75(c); return true;
    case 0x88ec78: fn_0088ec78(c); return true;
    case 0x88ec80: fn_0088ec80(c); return true;
    case 0x88eca6: fn_0088eca6(c); return true;
    case 0x88ecb1: fn_0088ecb1(c); return true;
    case 0x88ecb5: fn_0088ecb5(c); return true;
    case 0x88ecbc: fn_0088ecbc(c); return true;
    case 0x88ecc4: fn_0088ecc4(c); return true;
    case 0x88ecd2: fn_0088ecd2(c); return true;
    case 0x88ecdb: fn_0088ecdb(c); return true;
    case 0x88ed22: fn_0088ed22(c); return true;
    case 0x88ed25: fn_0088ed25(c); return true;
    case 0x88ed5e: fn_0088ed5e(c); return true;
    case 0x88eda9: fn_0088eda9(c); return true;
    case 0x88edc7: fn_0088edc7(c); return true;
    case 0x88ede5: fn_0088ede5(c); return true;
    case 0x88ee82: fn_0088ee82(c); return true;
    case 0x88eee6: fn_0088eee6(c); return true;
    case 0x88eef5: fn_0088eef5(c); return true;
    case 0x88eefd: fn_0088eefd(c); return true;
    case 0x88ef02: fn_0088ef02(c); return true;
    case 0x88ef08: fn_0088ef08(c); return true;
    case 0x88ef2a: fn_0088ef2a(c); return true;
    case 0x88ef39: fn_0088ef39(c); return true;
    case 0x88ef41: fn_0088ef41(c); return true;
    case 0x88ef43: fn_0088ef43(c); return true;
    case 0x88ef65: fn_0088ef65(c); return true;
    case 0x88ef7b: fn_0088ef7b(c); return true;
    case 0x88ef8f: fn_0088ef8f(c); return true;
    case 0x88efa0: fn_0088efa0(c); return true;
    case 0x88efd2: fn_0088efd2(c); return true;
    case 0x88efdb: fn_0088efdb(c); return true;
    case 0x88efe4: fn_0088efe4(c); return true;
    case 0x88efec: fn_0088efec(c); return true;
    case 0x88eff7: fn_0088eff7(c); return true;
    case 0x88f000: fn_0088f000(c); return true;
    case 0x88f005: fn_0088f005(c); return true;
    case 0x88f012: fn_0088f012(c); return true;
    case 0x88f01b: fn_0088f01b(c); return true;
    case 0x88f027: fn_0088f027(c); return true;
    case 0x88f036: fn_0088f036(c); return true;
    case 0x88f03f: fn_0088f03f(c); return true;
    case 0x88f063: fn_0088f063(c); return true;
    case 0x88f072: fn_0088f072(c); return true;
    case 0x88f082: fn_0088f082(c); return true;
    case 0x88f094: fn_0088f094(c); return true;
    case 0x88f098: fn_0088f098(c); return true;
    case 0x88f0a0: fn_0088f0a0(c); return true;
    case 0x88f0a8: fn_0088f0a8(c); return true;
    case 0x88f0ac: fn_0088f0ac(c); return true;
    case 0x88f0b4: fn_0088f0b4(c); return true;
    case 0x88f0ba: fn_0088f0ba(c); return true;
    case 0x88f0c0: fn_0088f0c0(c); return true;
    case 0x88f0d5: fn_0088f0d5(c); return true;
    case 0x88f0dc: fn_0088f0dc(c); return true;
    case 0x88f0e1: fn_0088f0e1(c); return true;
    case 0x88f0e4: fn_0088f0e4(c); return true;
    case 0x88f0f5: fn_0088f0f5(c); return true;
    case 0x88f0fe: fn_0088f0fe(c); return true;
    case 0x88f10d: fn_0088f10d(c); return true;
    case 0x88f111: fn_0088f111(c); return true;
    case 0x88f11d: fn_0088f11d(c); return true;
    case 0x88f127: fn_0088f127(c); return true;
    case 0x88f12b: fn_0088f12b(c); return true;
    case 0x88f130: fn_0088f130(c); return true;
    case 0x88f137: fn_0088f137(c); return true;
    case 0x88f141: fn_0088f141(c); return true;
    case 0x88f144: fn_0088f144(c); return true;
    case 0x88f159: fn_0088f159(c); return true;
    case 0x88f161: fn_0088f161(c); return true;
    case 0x88f166: fn_0088f166(c); return true;
    case 0x88f16f: fn_0088f16f(c); return true;
    case 0x88f176: fn_0088f176(c); return true;
    case 0x88f17f: fn_0088f17f(c); return true;
    case 0x88f186: fn_0088f186(c); return true;
    case 0x88f193: fn_0088f193(c); return true;
    case 0x88f19c: fn_0088f19c(c); return true;
    case 0x88f1a7: fn_0088f1a7(c); return true;
    case 0x88f1b5: fn_0088f1b5(c); return true;
    case 0x88f1bd: fn_0088f1bd(c); return true;
    case 0x88f1cd: fn_0088f1cd(c); return true;
    case 0x88f1dc: fn_0088f1dc(c); return true;
    case 0x88f1ec: fn_0088f1ec(c); return true;
    case 0x88f1fc: fn_0088f1fc(c); return true;
    case 0x88f208: fn_0088f208(c); return true;
    case 0x88f20c: fn_0088f20c(c); return true;
    case 0x88f210: fn_0088f210(c); return true;
    case 0x88f21a: fn_0088f21a(c); return true;
    case 0x88f21c: fn_0088f21c(c); return true;
    case 0x88f222: fn_0088f222(c); return true;
    case 0x88f233: fn_0088f233(c); return true;
    case 0x88f242: fn_0088f242(c); return true;
    case 0x88f248: fn_0088f248(c); return true;
    case 0x88f254: fn_0088f254(c); return true;
    case 0x88f260: fn_0088f260(c); return true;
    case 0x88f268: fn_0088f268(c); return true;
    case 0x88f26c: fn_0088f26c(c); return true;
    case 0x88f278: fn_0088f278(c); return true;
    case 0x88f27e: fn_0088f27e(c); return true;
    case 0x88f28a: fn_0088f28a(c); return true;
    case 0x88f296: fn_0088f296(c); return true;
    case 0x88f29a: fn_0088f29a(c); return true;
    case 0x88f2a6: fn_0088f2a6(c); return true;
    case 0x88f2aa: fn_0088f2aa(c); return true;
    case 0x88f2b9: fn_0088f2b9(c); return true;
    case 0x88f2c3: fn_0088f2c3(c); return true;
    case 0x88f2c5: fn_0088f2c5(c); return true;
    case 0x88f2cb: fn_0088f2cb(c); return true;
    case 0x88f2d3: fn_0088f2d3(c); return true;
    case 0x88f2df: fn_0088f2df(c); return true;
    case 0x88f2ed: fn_0088f2ed(c); return true;
    case 0x88f322: fn_0088f322(c); return true;
    case 0x88f32c: fn_0088f32c(c); return true;
    case 0x88f339: fn_0088f339(c); return true;
    case 0x88f342: fn_0088f342(c); return true;
    case 0x88f34d: fn_0088f34d(c); return true;
    case 0x88f35b: fn_0088f35b(c); return true;
    case 0x88f36f: fn_0088f36f(c); return true;
    case 0x88f374: fn_0088f374(c); return true;
    case 0x88f384: fn_0088f384(c); return true;
    case 0x88f38c: fn_0088f38c(c); return true;
    case 0x88f39c: fn_0088f39c(c); return true;
    case 0x88f3ab: fn_0088f3ab(c); return true;
    case 0x88f3bb: fn_0088f3bb(c); return true;
    case 0x88f3cb: fn_0088f3cb(c); return true;
    case 0x88f3cd: fn_0088f3cd(c); return true;
    case 0x88f3d2: fn_0088f3d2(c); return true;
    case 0x88f3e2: fn_0088f3e2(c); return true;
    case 0x88f3f2: fn_0088f3f2(c); return true;
    case 0x88f401: fn_0088f401(c); return true;
    case 0x88f405: fn_0088f405(c); return true;
    case 0x88f415: fn_0088f415(c); return true;
    case 0x88f41d: fn_0088f41d(c); return true;
    case 0x88f425: fn_0088f425(c); return true;
    case 0x88f42f: fn_0088f42f(c); return true;
    case 0x88f437: fn_0088f437(c); return true;
    case 0x88f443: fn_0088f443(c); return true;
    case 0x88f44b: fn_0088f44b(c); return true;
    case 0x88f452: fn_0088f452(c); return true;
    case 0x88f457: fn_0088f457(c); return true;
    case 0x88f45a: fn_0088f45a(c); return true;
    case 0x88f46b: fn_0088f46b(c); return true;
    case 0x88f46f: fn_0088f46f(c); return true;
    case 0x88f480: fn_0088f480(c); return true;
    case 0x88f484: fn_0088f484(c); return true;
    case 0x88f489: fn_0088f489(c); return true;
    case 0x88f48c: fn_0088f48c(c); return true;
    case 0x88f49a: fn_0088f49a(c); return true;
    case 0x88f4a1: fn_0088f4a1(c); return true;
    case 0x88f4a6: fn_0088f4a6(c); return true;
    case 0x88f4a9: fn_0088f4a9(c); return true;
    case 0x88f4b7: fn_0088f4b7(c); return true;
    case 0x88f4be: fn_0088f4be(c); return true;
    case 0x88f4c3: fn_0088f4c3(c); return true;
    case 0x88f4c6: fn_0088f4c6(c); return true;
    case 0x88f4d4: fn_0088f4d4(c); return true;
    case 0x88f4db: fn_0088f4db(c); return true;
    case 0x88f4e0: fn_0088f4e0(c); return true;
    case 0x88f4e3: fn_0088f4e3(c); return true;
    case 0x88f4f1: fn_0088f4f1(c); return true;
    case 0x88f4f8: fn_0088f4f8(c); return true;
    case 0x88f4fd: fn_0088f4fd(c); return true;
    case 0x88f500: fn_0088f500(c); return true;
    case 0x88f50b: fn_0088f50b(c); return true;
    case 0x88f51a: fn_0088f51a(c); return true;
    case 0x88f51e: fn_0088f51e(c); return true;
    case 0x88f52d: fn_0088f52d(c); return true;
    case 0x88f539: fn_0088f539(c); return true;
    case 0x88f541: fn_0088f541(c); return true;
    case 0x88f545: fn_0088f545(c); return true;
    case 0x88f551: fn_0088f551(c); return true;
    case 0x88f555: fn_0088f555(c); return true;
    case 0x88f564: fn_0088f564(c); return true;
    case 0x88f570: fn_0088f570(c); return true;
    case 0x88f574: fn_0088f574(c); return true;
    case 0x88f580: fn_0088f580(c); return true;
    case 0x88f584: fn_0088f584(c); return true;
    case 0x88f593: fn_0088f593(c); return true;
    case 0x88f59d: fn_0088f59d(c); return true;
    case 0x88f5a5: fn_0088f5a5(c); return true;
    case 0x88f5ad: fn_0088f5ad(c); return true;
    case 0x88f5b9: fn_0088f5b9(c); return true;
    case 0x88f5c7: fn_0088f5c7(c); return true;
    case 0x88f5fa: fn_0088f5fa(c); return true;
    case 0x88f5fe: fn_0088f5fe(c); return true;
    case 0x88f603: fn_0088f603(c); return true;
    case 0x88f606: fn_0088f606(c); return true;
    case 0x88f60c: fn_0088f60c(c); return true;
    case 0x88f614: fn_0088f614(c); return true;
    case 0x88f61d: fn_0088f61d(c); return true;
    case 0x88f626: fn_0088f626(c); return true;
    case 0x88f63a: fn_0088f63a(c); return true;
    case 0x88f63f: fn_0088f63f(c); return true;
    case 0x88f642: fn_0088f642(c); return true;
    case 0x88f652: fn_0088f652(c); return true;
    case 0x88f663: fn_0088f663(c); return true;
    case 0x88f673: fn_0088f673(c); return true;
    case 0x88f678: fn_0088f678(c); return true;
    case 0x88f67f: fn_0088f67f(c); return true;
    case 0x88f690: fn_0088f690(c); return true;
    case 0x88f697: fn_0088f697(c); return true;
    case 0x88f6b0: fn_0088f6b0(c); return true;
    case 0x88f6d0: fn_0088f6d0(c); return true;
    case 0x88f6e1: fn_0088f6e1(c); return true;
    case 0x88f6e8: fn_0088f6e8(c); return true;
    case 0x88f6ea: fn_0088f6ea(c); return true;
    case 0x88f701: fn_0088f701(c); return true;
    case 0x88f70c: fn_0088f70c(c); return true;
    case 0x88f710: fn_0088f710(c); return true;
    case 0x88f71a: fn_0088f71a(c); return true;
    case 0x88f71e: fn_0088f71e(c); return true;
    case 0x88f722: fn_0088f722(c); return true;
    case 0x88f72a: fn_0088f72a(c); return true;
    case 0x88f730: fn_0088f730(c); return true;
    case 0x88f73a: fn_0088f73a(c); return true;
    case 0x88f74b: fn_0088f74b(c); return true;
    case 0x88f75c: fn_0088f75c(c); return true;
    case 0x88f76d: fn_0088f76d(c); return true;
    case 0x88f77e: fn_0088f77e(c); return true;
    case 0x88f798: fn_0088f798(c); return true;
    case 0x88f79e: fn_0088f79e(c); return true;
    case 0x88f7a5: fn_0088f7a5(c); return true;
    case 0x88f7a9: fn_0088f7a9(c); return true;
    case 0x88f7b0: fn_0088f7b0(c); return true;
    case 0x88f7b7: fn_0088f7b7(c); return true;
    case 0x88f7be: fn_0088f7be(c); return true;
    case 0x88f7c0: fn_0088f7c0(c); return true;
    case 0x88f7c8: fn_0088f7c8(c); return true;
    case 0x88f7d2: fn_0088f7d2(c); return true;
    case 0x88f7e5: fn_0088f7e5(c); return true;
    case 0x88f7ed: fn_0088f7ed(c); return true;
    case 0x88f7f1: fn_0088f7f1(c); return true;
    case 0x88f7f5: fn_0088f7f5(c); return true;
    case 0x88f7f7: fn_0088f7f7(c); return true;
    case 0x88f809: fn_0088f809(c); return true;
    case 0x88f813: fn_0088f813(c); return true;
    case 0x88f81d: fn_0088f81d(c); return true;
    case 0x88f824: fn_0088f824(c); return true;
    case 0x88f828: fn_0088f828(c); return true;
    case 0x88f832: fn_0088f832(c); return true;
    case 0x88f836: fn_0088f836(c); return true;
    case 0x88f83a: fn_0088f83a(c); return true;
    case 0x88f842: fn_0088f842(c); return true;
    case 0x88f84f: fn_0088f84f(c); return true;
    case 0x88f85a: fn_0088f85a(c); return true;
    case 0x88f870: fn_0088f870(c); return true;
    case 0x88f8a0: fn_0088f8a0(c); return true;
    case 0x88f8aa: fn_0088f8aa(c); return true;
    case 0x88f8bd: fn_0088f8bd(c); return true;
    case 0x88f8c1: fn_0088f8c1(c); return true;
    case 0x88f8c6: fn_0088f8c6(c); return true;
    case 0x88f8cb: fn_0088f8cb(c); return true;
    case 0x88f8d3: fn_0088f8d3(c); return true;
    case 0x88f8d6: fn_0088f8d6(c); return true;
    case 0x88f8e6: fn_0088f8e6(c); return true;
    case 0x88f8f7: fn_0088f8f7(c); return true;
    case 0x88f8fc: fn_0088f8fc(c); return true;
    case 0x88f902: fn_0088f902(c); return true;
    case 0x88f90b: fn_0088f90b(c); return true;
    case 0x88f920: fn_0088f920(c); return true;
    case 0x88f930: fn_0088f930(c); return true;
    case 0x88f970: fn_0088f970(c); return true;
    case 0x88f977: fn_0088f977(c); return true;
    case 0x88f981: fn_0088f981(c); return true;
    case 0x88f985: fn_0088f985(c); return true;
    case 0x88f989: fn_0088f989(c); return true;
    case 0x88f991: fn_0088f991(c); return true;
    case 0x88f998: fn_0088f998(c); return true;
    case 0x88f99e: fn_0088f99e(c); return true;
    case 0x88f9a8: fn_0088f9a8(c); return true;
    case 0x88f9ac: fn_0088f9ac(c); return true;
    case 0x88f9b0: fn_0088f9b0(c); return true;
    case 0x88f9b8: fn_0088f9b8(c); return true;
    case 0x88f9be: fn_0088f9be(c); return true;
    case 0x88f9cc: fn_0088f9cc(c); return true;
    case 0x88f9e6: fn_0088f9e6(c); return true;
    case 0x88fa00: fn_0088fa00(c); return true;
    case 0x88fa0f: fn_0088fa0f(c); return true;
    case 0x88fa30: fn_0088fa30(c); return true;
    case 0x88fa58: fn_0088fa58(c); return true;
    case 0x88fa5f: fn_0088fa5f(c); return true;
    case 0x88fa6e: fn_0088fa6e(c); return true;
    case 0x88fa79: fn_0088fa79(c); return true;
    case 0x88fa7b: fn_0088fa7b(c); return true;
    case 0x88fa8a: fn_0088fa8a(c); return true;
    case 0x88fa8e: fn_0088fa8e(c); return true;
    case 0x88fa98: fn_0088fa98(c); return true;
    case 0x88fa9c: fn_0088fa9c(c); return true;
    case 0x88faa0: fn_0088faa0(c); return true;
    case 0x88faa8: fn_0088faa8(c); return true;
    case 0x88faaf: fn_0088faaf(c); return true;
    case 0x88fab9: fn_0088fab9(c); return true;
    case 0x88fae1: fn_0088fae1(c); return true;
    case 0x88fb09: fn_0088fb09(c); return true;
    case 0x88fb33: fn_0088fb33(c); return true;
    case 0x88fb3e: fn_0088fb3e(c); return true;
    case 0x88fb45: fn_0088fb45(c); return true;
    case 0x88fb58: fn_0088fb58(c); return true;
    case 0x88fb63: fn_0088fb63(c); return true;
    case 0x88fb67: fn_0088fb67(c); return true;
    case 0x88fb69: fn_0088fb69(c); return true;
    case 0x88fb78: fn_0088fb78(c); return true;
    case 0x88fb7c: fn_0088fb7c(c); return true;
    case 0x88fb86: fn_0088fb86(c); return true;
    case 0x88fb8a: fn_0088fb8a(c); return true;
    case 0x88fb8e: fn_0088fb8e(c); return true;
    case 0x88fb96: fn_0088fb96(c); return true;
    case 0x88fb9d: fn_0088fb9d(c); return true;
    case 0x88fba7: fn_0088fba7(c); return true;
    case 0x88fbcf: fn_0088fbcf(c); return true;
    case 0x88fbf7: fn_0088fbf7(c); return true;
    case 0x88fc03: fn_0088fc03(c); return true;
    case 0x88fc20: fn_0088fc20(c); return true;
    case 0x88fc3c: fn_0088fc3c(c); return true;
    case 0x88fc7c: fn_0088fc7c(c); return true;
    case 0x88fc95: fn_0088fc95(c); return true;
    case 0x88fca0: fn_0088fca0(c); return true;
    case 0x88fcb0: fn_0088fcb0(c); return true;
    case 0x88fcb5: fn_0088fcb5(c); return true;
    case 0x88fcb9: fn_0088fcb9(c); return true;
    case 0x88fcbb: fn_0088fcbb(c); return true;
    case 0x88fcc4: fn_0088fcc4(c); return true;
    case 0x88fcd0: fn_0088fcd0(c); return true;
    case 0x88fcd6: fn_0088fcd6(c); return true;
    case 0x88fce2: fn_0088fce2(c); return true;
    case 0x88fce8: fn_0088fce8(c); return true;
    case 0x88fcf9: fn_0088fcf9(c); return true;
    case 0x88fd05: fn_0088fd05(c); return true;
    case 0x88fd0a: fn_0088fd0a(c); return true;
    case 0x88fd0e: fn_0088fd0e(c); return true;
    case 0x88fd10: fn_0088fd10(c); return true;
    case 0x88fd19: fn_0088fd19(c); return true;
    case 0x88fd25: fn_0088fd25(c); return true;
    case 0x88fd2b: fn_0088fd2b(c); return true;
    case 0x88fd37: fn_0088fd37(c); return true;
    case 0x88fd3d: fn_0088fd3d(c); return true;
    case 0x88fd47: fn_0088fd47(c); return true;
    case 0x88fd53: fn_0088fd53(c); return true;
    case 0x88fd58: fn_0088fd58(c); return true;
    case 0x88fd5a: fn_0088fd5a(c); return true;
    case 0x88fd5c: fn_0088fd5c(c); return true;
    case 0x88fd68: fn_0088fd68(c); return true;
    case 0x88fd6e: fn_0088fd6e(c); return true;
    case 0x88fd82: fn_0088fd82(c); return true;
    case 0x88fd87: fn_0088fd87(c); return true;
    case 0x88fd89: fn_0088fd89(c); return true;
    case 0x88fd8b: fn_0088fd8b(c); return true;
    case 0x88fd97: fn_0088fd97(c); return true;
    case 0x88fd9d: fn_0088fd9d(c); return true;
    case 0x88fdae: fn_0088fdae(c); return true;
    case 0x88fdb3: fn_0088fdb3(c); return true;
    case 0x88fdb5: fn_0088fdb5(c); return true;
    case 0x88fdb7: fn_0088fdb7(c); return true;
    case 0x88fdc3: fn_0088fdc3(c); return true;
    case 0x88fdc9: fn_0088fdc9(c); return true;
    case 0x88fdda: fn_0088fdda(c); return true;
    case 0x88fddf: fn_0088fddf(c); return true;
    case 0x88fde1: fn_0088fde1(c); return true;
    case 0x88fde3: fn_0088fde3(c); return true;
    case 0x88fdef: fn_0088fdef(c); return true;
    case 0x88fdf5: fn_0088fdf5(c); return true;
    case 0x88fe42: fn_0088fe42(c); return true;
    case 0x88fe4c: fn_0088fe4c(c); return true;
    case 0x88fe50: fn_0088fe50(c); return true;
    case 0x88fe54: fn_0088fe54(c); return true;
    case 0x88fe61: fn_0088fe61(c); return true;
    case 0x88fe67: fn_0088fe67(c); return true;
    case 0x88fe72: fn_0088fe72(c); return true;
    case 0x88fe79: fn_0088fe79(c); return true;
    case 0x88fe86: fn_0088fe86(c); return true;
    case 0x88fe9d: fn_0088fe9d(c); return true;
    case 0x88fee4: fn_0088fee4(c); return true;
    case 0x88feeb: fn_0088feeb(c); return true;
    case 0x88fef2: fn_0088fef2(c); return true;
    case 0x88ff05: fn_0088ff05(c); return true;
    case 0x88ff0d: fn_0088ff0d(c); return true;
    case 0x88ff16: fn_0088ff16(c); return true;
    case 0x88ff1f: fn_0088ff1f(c); return true;
    case 0x88ff25: fn_0088ff25(c); return true;
    case 0x88ff2f: fn_0088ff2f(c); return true;
    case 0x88ff34: fn_0088ff34(c); return true;
    case 0x88ff3b: fn_0088ff3b(c); return true;
    case 0x88ff44: fn_0088ff44(c); return true;
    case 0x88ff53: fn_0088ff53(c); return true;
    case 0x88ff5f: fn_0088ff5f(c); return true;
    case 0x88ff61: fn_0088ff61(c); return true;
    case 0x88ffa1: fn_0088ffa1(c); return true;
    case 0x88ffaa: fn_0088ffaa(c); return true;
    case 0x88ffb1: fn_0088ffb1(c); return true;
    case 0x88ffc4: fn_0088ffc4(c); return true;
    case 0x88ffcc: fn_0088ffcc(c); return true;
    case 0x88ffd5: fn_0088ffd5(c); return true;
    case 0x88ffde: fn_0088ffde(c); return true;
    case 0x88ffe4: fn_0088ffe4(c); return true;
    case 0x88ffee: fn_0088ffee(c); return true;
    case 0x88fff3: fn_0088fff3(c); return true;
    default: return false;
    }
}
