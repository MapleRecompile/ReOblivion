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
__attribute__((noinline)) void fn_009c4335(X86 *RECOMP_CTX c) {
    wr32(0xae5ab0u, (uint32_t)(c->r[0]));  /* 009c4335 MOV dword ptr [0xae5ab0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c433a RET */
}
__attribute__((noinline)) void fn_009c4340(X86 *RECOMP_CTX c) {
    {   /* 009c4340 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4345u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c4340u; recomp_jump(c, 0x9c4345u); return;
}
__attribute__((noinline)) void fn_009c4345(X86 *RECOMP_CTX c) {
    wr32(0xae5af0u, (uint32_t)(c->r[0]));  /* 009c4345 MOV dword ptr [0xae5af0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c434a RET */
}
__attribute__((noinline)) void fn_009c4350(X86 *RECOMP_CTX c) {
    {   /* 009c4350 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4355u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c4350u; recomp_jump(c, 0x9c4355u); return;
}
__attribute__((noinline)) void fn_009c4355(X86 *RECOMP_CTX c) {
    wr32(0xae5ad8u, (uint32_t)(c->r[0]));  /* 009c4355 MOV dword ptr [0xae5ad8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c435a RET */
}
__attribute__((noinline)) void fn_009c4360(X86 *RECOMP_CTX c) {
    {   /* 009c4360 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4365u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c4360u; recomp_jump(c, 0x9c4365u); return;
}
__attribute__((noinline)) void fn_009c4365(X86 *RECOMP_CTX c) {
    wr32(0xae5aacu, (uint32_t)(c->r[0]));  /* 009c4365 MOV dword ptr [0xae5aac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c436a RET */
}
__attribute__((noinline)) void fn_009c4370(X86 *RECOMP_CTX c) {
    {   /* 009c4370 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4375u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c4370u; recomp_jump(c, 0x9c4375u); return;
}
__attribute__((noinline)) void fn_009c4375(X86 *RECOMP_CTX c) {
    wr32(0xae5ae8u, (uint32_t)(c->r[0]));  /* 009c4375 MOV dword ptr [0xae5ae8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c437a RET */
}
__attribute__((noinline)) void fn_009c4380(X86 *RECOMP_CTX c) {
    {   /* 009c4380 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4385u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c4380u; recomp_jump(c, 0x9c4385u); return;
}
__attribute__((noinline)) void fn_009c4385(X86 *RECOMP_CTX c) {
    wr32(0xae5aa4u, (uint32_t)(c->r[0]));  /* 009c4385 MOV dword ptr [0xae5aa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c438a RET */
}
__attribute__((noinline)) void fn_009c4390(X86 *RECOMP_CTX c) {
    {   /* 009c4390 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4395u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c4390u; recomp_jump(c, 0x9c4395u); return;
}
__attribute__((noinline)) void fn_009c4395(X86 *RECOMP_CTX c) {
    wr32(0xae5ac0u, (uint32_t)(c->r[0]));  /* 009c4395 MOV dword ptr [0xae5ac0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c439a RET */
}
__attribute__((noinline)) void fn_009c43a0(X86 *RECOMP_CTX c) {
    {   /* 009c43a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c43a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c43a0u; recomp_jump(c, 0x9c43a5u); return;
}
__attribute__((noinline)) void fn_009c43a5(X86 *RECOMP_CTX c) {
    wr32(0xae5ad0u, (uint32_t)(c->r[0]));  /* 009c43a5 MOV dword ptr [0xae5ad0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c43aa RET */
}
__attribute__((noinline)) void fn_009c43b0(X86 *RECOMP_CTX c) {
    {   /* 009c43b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c43b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c43b0u; recomp_jump(c, 0x9c43b5u); return;
}
__attribute__((noinline)) void fn_009c43b5(X86 *RECOMP_CTX c) {
    wr32(0xae5accu, (uint32_t)(c->r[0]));  /* 009c43b5 MOV dword ptr [0xae5acc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c43ba RET */
}
__attribute__((noinline)) void fn_009c43c0(X86 *RECOMP_CTX c) {
    {   /* 009c43c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c43c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c43c0u; recomp_jump(c, 0x9c43c5u); return;
}
__attribute__((noinline)) void fn_009c43c5(X86 *RECOMP_CTX c) {
    wr32(0xae5ad4u, (uint32_t)(c->r[0]));  /* 009c43c5 MOV dword ptr [0xae5ad4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c43ca RET */
}
__attribute__((noinline)) void fn_009c43d0(X86 *RECOMP_CTX c) {
    {   /* 009c43d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c43d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c43d0u; recomp_jump(c, 0x9c43d5u); return;
}
__attribute__((noinline)) void fn_009c43d5(X86 *RECOMP_CTX c) {
    wr32(0xae5ac8u, (uint32_t)(c->r[0]));  /* 009c43d5 MOV dword ptr [0xae5ac8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c43da RET */
}
__attribute__((noinline)) void fn_009c43e0(X86 *RECOMP_CTX c) {
    {   /* 009c43e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c43e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c43e0u; recomp_jump(c, 0x9c43e5u); return;
}
__attribute__((noinline)) void fn_009c43e5(X86 *RECOMP_CTX c) {
    wr32(0xae5ab4u, (uint32_t)(c->r[0]));  /* 009c43e5 MOV dword ptr [0xae5ab4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c43ea RET */
}
__attribute__((noinline)) void fn_009c43f0(X86 *RECOMP_CTX c) {
    {   /* 009c43f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c43f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c43f0u; recomp_jump(c, 0x9c43f5u); return;
}
__attribute__((noinline)) void fn_009c43f5(X86 *RECOMP_CTX c) {
    wr32(0xae5adcu, (uint32_t)(c->r[0]));  /* 009c43f5 MOV dword ptr [0xae5adc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c43fa RET */
}
__attribute__((noinline)) void fn_009c4400(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5ae4u;  /* 009c4400 MOV ECX,0xae5ae4 */
    c->eip = 0x9c4405u; recomp_jump(c, 0x6f0c20u); return;  /* 009c4405 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c4410(X86 *RECOMP_CTX c) {
    {   /* 009c4410 PUSH 0x67d680 */
        uint32_t v_ = 0x67d680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c4415 PUSH 0x49564e49 */
        uint32_t v_ = 0x49564e49u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c441a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c441fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c441au; recomp_jump(c, 0x9c441fu); return;
}
__attribute__((noinline)) void fn_009c441f(X86 *RECOMP_CTX c) {
    {   /* 009c441f ADD ESP,0x8 */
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
    wr8(0xae5a98u, (uint8_t)((uint8_t)c->r[0]));  /* 009c4422 MOV byte ptr [0xae5a98],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4427 RET */
}
__attribute__((noinline)) void fn_009c4430(X86 *RECOMP_CTX c) {
    {   /* 009c4430 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4435u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c4430u; recomp_jump(c, 0x9c4435u); return;
}
__attribute__((noinline)) void fn_009c4435(X86 *RECOMP_CTX c) {
    wr32(0xae5b1cu, (uint32_t)(c->r[0]));  /* 009c4435 MOV dword ptr [0xae5b1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c443a RET */
}
__attribute__((noinline)) void fn_009c4440(X86 *RECOMP_CTX c) {
    {   /* 009c4440 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4445u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c4440u; recomp_jump(c, 0x9c4445u); return;
}
__attribute__((noinline)) void fn_009c4445(X86 *RECOMP_CTX c) {
    wr32(0xae5b00u, (uint32_t)(c->r[0]));  /* 009c4445 MOV dword ptr [0xae5b00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c444a RET */
}
__attribute__((noinline)) void fn_009c4450(X86 *RECOMP_CTX c) {
    {   /* 009c4450 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4455u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c4450u; recomp_jump(c, 0x9c4455u); return;
}
__attribute__((noinline)) void fn_009c4455(X86 *RECOMP_CTX c) {
    wr32(0xae5b18u, (uint32_t)(c->r[0]));  /* 009c4455 MOV dword ptr [0xae5b18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c445a RET */
}
__attribute__((noinline)) void fn_009c4460(X86 *RECOMP_CTX c) {
    {   /* 009c4460 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4465u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c4460u; recomp_jump(c, 0x9c4465u); return;
}
__attribute__((noinline)) void fn_009c4465(X86 *RECOMP_CTX c) {
    wr32(0xae5b40u, (uint32_t)(c->r[0]));  /* 009c4465 MOV dword ptr [0xae5b40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c446a RET */
}
__attribute__((noinline)) void fn_009c4470(X86 *RECOMP_CTX c) {
    {   /* 009c4470 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4475u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c4470u; recomp_jump(c, 0x9c4475u); return;
}
__attribute__((noinline)) void fn_009c4475(X86 *RECOMP_CTX c) {
    wr32(0xae5b24u, (uint32_t)(c->r[0]));  /* 009c4475 MOV dword ptr [0xae5b24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c447a RET */
}
__attribute__((noinline)) void fn_009c4480(X86 *RECOMP_CTX c) {
    {   /* 009c4480 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4485u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c4480u; recomp_jump(c, 0x9c4485u); return;
}
__attribute__((noinline)) void fn_009c4485(X86 *RECOMP_CTX c) {
    wr32(0xae5afcu, (uint32_t)(c->r[0]));  /* 009c4485 MOV dword ptr [0xae5afc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c448a RET */
}
__attribute__((noinline)) void fn_009c4490(X86 *RECOMP_CTX c) {
    {   /* 009c4490 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4495u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c4490u; recomp_jump(c, 0x9c4495u); return;
}
__attribute__((noinline)) void fn_009c4495(X86 *RECOMP_CTX c) {
    wr32(0xae5b4cu, (uint32_t)(c->r[0]));  /* 009c4495 MOV dword ptr [0xae5b4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c449a RET */
}
__attribute__((noinline)) void fn_009c44a0(X86 *RECOMP_CTX c) {
    {   /* 009c44a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c44a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c44a0u; recomp_jump(c, 0x9c44a5u); return;
}
__attribute__((noinline)) void fn_009c44a5(X86 *RECOMP_CTX c) {
    wr32(0xae5b08u, (uint32_t)(c->r[0]));  /* 009c44a5 MOV dword ptr [0xae5b08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c44aa RET */
}
__attribute__((noinline)) void fn_009c44b0(X86 *RECOMP_CTX c) {
    {   /* 009c44b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c44b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c44b0u; recomp_jump(c, 0x9c44b5u); return;
}
__attribute__((noinline)) void fn_009c44b5(X86 *RECOMP_CTX c) {
    wr32(0xae5b10u, (uint32_t)(c->r[0]));  /* 009c44b5 MOV dword ptr [0xae5b10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c44ba RET */
}
__attribute__((noinline)) void fn_009c44c0(X86 *RECOMP_CTX c) {
    {   /* 009c44c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c44c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c44c0u; recomp_jump(c, 0x9c44c5u); return;
}
__attribute__((noinline)) void fn_009c44c5(X86 *RECOMP_CTX c) {
    wr32(0xae5b50u, (uint32_t)(c->r[0]));  /* 009c44c5 MOV dword ptr [0xae5b50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c44ca RET */
}
__attribute__((noinline)) void fn_009c44d0(X86 *RECOMP_CTX c) {
    {   /* 009c44d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c44d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c44d0u; recomp_jump(c, 0x9c44d5u); return;
}
__attribute__((noinline)) void fn_009c44d5(X86 *RECOMP_CTX c) {
    wr32(0xae5b38u, (uint32_t)(c->r[0]));  /* 009c44d5 MOV dword ptr [0xae5b38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c44da RET */
}
__attribute__((noinline)) void fn_009c44e0(X86 *RECOMP_CTX c) {
    {   /* 009c44e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c44e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c44e0u; recomp_jump(c, 0x9c44e5u); return;
}
__attribute__((noinline)) void fn_009c44e5(X86 *RECOMP_CTX c) {
    wr32(0xae5b0cu, (uint32_t)(c->r[0]));  /* 009c44e5 MOV dword ptr [0xae5b0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c44ea RET */
}
__attribute__((noinline)) void fn_009c44f0(X86 *RECOMP_CTX c) {
    {   /* 009c44f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c44f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c44f0u; recomp_jump(c, 0x9c44f5u); return;
}
__attribute__((noinline)) void fn_009c44f5(X86 *RECOMP_CTX c) {
    wr32(0xae5b48u, (uint32_t)(c->r[0]));  /* 009c44f5 MOV dword ptr [0xae5b48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c44fa RET */
}
__attribute__((noinline)) void fn_009c4500(X86 *RECOMP_CTX c) {
    {   /* 009c4500 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4505u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c4500u; recomp_jump(c, 0x9c4505u); return;
}
__attribute__((noinline)) void fn_009c4505(X86 *RECOMP_CTX c) {
    wr32(0xae5b04u, (uint32_t)(c->r[0]));  /* 009c4505 MOV dword ptr [0xae5b04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c450a RET */
}
__attribute__((noinline)) void fn_009c4510(X86 *RECOMP_CTX c) {
    {   /* 009c4510 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4515u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c4510u; recomp_jump(c, 0x9c4515u); return;
}
__attribute__((noinline)) void fn_009c4515(X86 *RECOMP_CTX c) {
    wr32(0xae5b20u, (uint32_t)(c->r[0]));  /* 009c4515 MOV dword ptr [0xae5b20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c451a RET */
}
__attribute__((noinline)) void fn_009c4520(X86 *RECOMP_CTX c) {
    {   /* 009c4520 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4525u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c4520u; recomp_jump(c, 0x9c4525u); return;
}
__attribute__((noinline)) void fn_009c4525(X86 *RECOMP_CTX c) {
    wr32(0xae5b30u, (uint32_t)(c->r[0]));  /* 009c4525 MOV dword ptr [0xae5b30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c452a RET */
}
__attribute__((noinline)) void fn_009c4530(X86 *RECOMP_CTX c) {
    {   /* 009c4530 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4535u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c4530u; recomp_jump(c, 0x9c4535u); return;
}
__attribute__((noinline)) void fn_009c4535(X86 *RECOMP_CTX c) {
    wr32(0xae5b2cu, (uint32_t)(c->r[0]));  /* 009c4535 MOV dword ptr [0xae5b2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c453a RET */
}
__attribute__((noinline)) void fn_009c4540(X86 *RECOMP_CTX c) {
    {   /* 009c4540 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4545u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c4540u; recomp_jump(c, 0x9c4545u); return;
}
__attribute__((noinline)) void fn_009c4545(X86 *RECOMP_CTX c) {
    wr32(0xae5b34u, (uint32_t)(c->r[0]));  /* 009c4545 MOV dword ptr [0xae5b34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c454a RET */
}
__attribute__((noinline)) void fn_009c4550(X86 *RECOMP_CTX c) {
    {   /* 009c4550 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4555u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c4550u; recomp_jump(c, 0x9c4555u); return;
}
__attribute__((noinline)) void fn_009c4555(X86 *RECOMP_CTX c) {
    wr32(0xae5b28u, (uint32_t)(c->r[0]));  /* 009c4555 MOV dword ptr [0xae5b28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c455a RET */
}
__attribute__((noinline)) void fn_009c4560(X86 *RECOMP_CTX c) {
    {   /* 009c4560 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4565u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c4560u; recomp_jump(c, 0x9c4565u); return;
}
__attribute__((noinline)) void fn_009c4565(X86 *RECOMP_CTX c) {
    wr32(0xae5b14u, (uint32_t)(c->r[0]));  /* 009c4565 MOV dword ptr [0xae5b14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c456a RET */
}
__attribute__((noinline)) void fn_009c4570(X86 *RECOMP_CTX c) {
    {   /* 009c4570 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4575u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c4570u; recomp_jump(c, 0x9c4575u); return;
}
__attribute__((noinline)) void fn_009c4575(X86 *RECOMP_CTX c) {
    wr32(0xae5b3cu, (uint32_t)(c->r[0]));  /* 009c4575 MOV dword ptr [0xae5b3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c457a RET */
}
__attribute__((noinline)) void fn_009c4580(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5b44u;  /* 009c4580 MOV ECX,0xae5b44 */
    c->eip = 0x9c4585u; recomp_jump(c, 0x6f0c20u); return;  /* 009c4585 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c4590(X86 *RECOMP_CTX c) {
    {   /* 009c4590 PUSH 0x67dc70 */
        uint32_t v_ = 0x67dc70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c4595 PUSH 0x5448474c */
        uint32_t v_ = 0x5448474cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c459a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c459fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c459au; recomp_jump(c, 0x9c459fu); return;
}
__attribute__((noinline)) void fn_009c459f(X86 *RECOMP_CTX c) {
    {   /* 009c459f ADD ESP,0x8 */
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
    wr8(0xae5af8u, (uint8_t)((uint8_t)c->r[0]));  /* 009c45a2 MOV byte ptr [0xae5af8],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c45a7 RET */
}
__attribute__((noinline)) void fn_009c45b0(X86 *RECOMP_CTX c) {
    {   /* 009c45b0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c45b5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c45b0u; recomp_jump(c, 0x9c45b5u); return;
}
__attribute__((noinline)) void fn_009c45b5(X86 *RECOMP_CTX c) {
    wr32(0xae5b74u, (uint32_t)(c->r[0]));  /* 009c45b5 MOV dword ptr [0xae5b74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c45ba RET */
}
__attribute__((noinline)) void fn_009c45c0(X86 *RECOMP_CTX c) {
    {   /* 009c45c0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c45c5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c45c0u; recomp_jump(c, 0x9c45c5u); return;
}
__attribute__((noinline)) void fn_009c45c5(X86 *RECOMP_CTX c) {
    wr32(0xae5b58u, (uint32_t)(c->r[0]));  /* 009c45c5 MOV dword ptr [0xae5b58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c45ca RET */
}
__attribute__((noinline)) void fn_009c45d0(X86 *RECOMP_CTX c) {
    {   /* 009c45d0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c45d5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c45d0u; recomp_jump(c, 0x9c45d5u); return;
}
__attribute__((noinline)) void fn_009c45d5(X86 *RECOMP_CTX c) {
    wr32(0xae5b70u, (uint32_t)(c->r[0]));  /* 009c45d5 MOV dword ptr [0xae5b70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c45da RET */
}
__attribute__((noinline)) void fn_009c45e0(X86 *RECOMP_CTX c) {
    {   /* 009c45e0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c45e5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c45e0u; recomp_jump(c, 0x9c45e5u); return;
}
__attribute__((noinline)) void fn_009c45e5(X86 *RECOMP_CTX c) {
    wr32(0xae5b98u, (uint32_t)(c->r[0]));  /* 009c45e5 MOV dword ptr [0xae5b98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c45ea RET */
}
__attribute__((noinline)) void fn_009c45f0(X86 *RECOMP_CTX c) {
    {   /* 009c45f0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c45f5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c45f0u; recomp_jump(c, 0x9c45f5u); return;
}
__attribute__((noinline)) void fn_009c45f5(X86 *RECOMP_CTX c) {
    wr32(0xae5b7cu, (uint32_t)(c->r[0]));  /* 009c45f5 MOV dword ptr [0xae5b7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c45fa RET */
}
__attribute__((noinline)) void fn_009c4600(X86 *RECOMP_CTX c) {
    {   /* 009c4600 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4605u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c4600u; recomp_jump(c, 0x9c4605u); return;
}
__attribute__((noinline)) void fn_009c4605(X86 *RECOMP_CTX c) {
    wr32(0xae5b54u, (uint32_t)(c->r[0]));  /* 009c4605 MOV dword ptr [0xae5b54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c460a RET */
}
__attribute__((noinline)) void fn_009c4610(X86 *RECOMP_CTX c) {
    {   /* 009c4610 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4615u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c4610u; recomp_jump(c, 0x9c4615u); return;
}
__attribute__((noinline)) void fn_009c4615(X86 *RECOMP_CTX c) {
    wr32(0xae5ba4u, (uint32_t)(c->r[0]));  /* 009c4615 MOV dword ptr [0xae5ba4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c461a RET */
}
__attribute__((noinline)) void fn_009c4620(X86 *RECOMP_CTX c) {
    {   /* 009c4620 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4625u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c4620u; recomp_jump(c, 0x9c4625u); return;
}
__attribute__((noinline)) void fn_009c4625(X86 *RECOMP_CTX c) {
    wr32(0xae5b60u, (uint32_t)(c->r[0]));  /* 009c4625 MOV dword ptr [0xae5b60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c462a RET */
}
__attribute__((noinline)) void fn_009c4630(X86 *RECOMP_CTX c) {
    {   /* 009c4630 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4635u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c4630u; recomp_jump(c, 0x9c4635u); return;
}
__attribute__((noinline)) void fn_009c4635(X86 *RECOMP_CTX c) {
    wr32(0xae5b68u, (uint32_t)(c->r[0]));  /* 009c4635 MOV dword ptr [0xae5b68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c463a RET */
}
__attribute__((noinline)) void fn_009c4640(X86 *RECOMP_CTX c) {
    {   /* 009c4640 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4645u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c4640u; recomp_jump(c, 0x9c4645u); return;
}
__attribute__((noinline)) void fn_009c4645(X86 *RECOMP_CTX c) {
    wr32(0xae5bacu, (uint32_t)(c->r[0]));  /* 009c4645 MOV dword ptr [0xae5bac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c464a RET */
}
__attribute__((noinline)) void fn_009c4650(X86 *RECOMP_CTX c) {
    {   /* 009c4650 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4655u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c4650u; recomp_jump(c, 0x9c4655u); return;
}
__attribute__((noinline)) void fn_009c4655(X86 *RECOMP_CTX c) {
    wr32(0xae5b90u, (uint32_t)(c->r[0]));  /* 009c4655 MOV dword ptr [0xae5b90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c465a RET */
}
__attribute__((noinline)) void fn_009c4660(X86 *RECOMP_CTX c) {
    {   /* 009c4660 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4665u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c4660u; recomp_jump(c, 0x9c4665u); return;
}
__attribute__((noinline)) void fn_009c4665(X86 *RECOMP_CTX c) {
    wr32(0xae5b64u, (uint32_t)(c->r[0]));  /* 009c4665 MOV dword ptr [0xae5b64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c466a RET */
}
__attribute__((noinline)) void fn_009c4670(X86 *RECOMP_CTX c) {
    {   /* 009c4670 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4675u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c4670u; recomp_jump(c, 0x9c4675u); return;
}
__attribute__((noinline)) void fn_009c4675(X86 *RECOMP_CTX c) {
    wr32(0xae5ba0u, (uint32_t)(c->r[0]));  /* 009c4675 MOV dword ptr [0xae5ba0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c467a RET */
}
__attribute__((noinline)) void fn_009c4680(X86 *RECOMP_CTX c) {
    {   /* 009c4680 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4685u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c4680u; recomp_jump(c, 0x9c4685u); return;
}
__attribute__((noinline)) void fn_009c4685(X86 *RECOMP_CTX c) {
    wr32(0xae5b5cu, (uint32_t)(c->r[0]));  /* 009c4685 MOV dword ptr [0xae5b5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c468a RET */
}
__attribute__((noinline)) void fn_009c4690(X86 *RECOMP_CTX c) {
    {   /* 009c4690 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4695u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c4690u; recomp_jump(c, 0x9c4695u); return;
}
__attribute__((noinline)) void fn_009c4695(X86 *RECOMP_CTX c) {
    wr32(0xae5b78u, (uint32_t)(c->r[0]));  /* 009c4695 MOV dword ptr [0xae5b78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c469a RET */
}
__attribute__((noinline)) void fn_009c46a0(X86 *RECOMP_CTX c) {
    {   /* 009c46a0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c46a5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c46a0u; recomp_jump(c, 0x9c46a5u); return;
}
__attribute__((noinline)) void fn_009c46a5(X86 *RECOMP_CTX c) {
    wr32(0xae5b88u, (uint32_t)(c->r[0]));  /* 009c46a5 MOV dword ptr [0xae5b88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c46aa RET */
}
__attribute__((noinline)) void fn_009c46b0(X86 *RECOMP_CTX c) {
    {   /* 009c46b0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c46b5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c46b0u; recomp_jump(c, 0x9c46b5u); return;
}
__attribute__((noinline)) void fn_009c46b5(X86 *RECOMP_CTX c) {
    wr32(0xae5b84u, (uint32_t)(c->r[0]));  /* 009c46b5 MOV dword ptr [0xae5b84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c46ba RET */
}
__attribute__((noinline)) void fn_009c46c0(X86 *RECOMP_CTX c) {
    {   /* 009c46c0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c46c5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c46c0u; recomp_jump(c, 0x9c46c5u); return;
}
__attribute__((noinline)) void fn_009c46c5(X86 *RECOMP_CTX c) {
    wr32(0xae5b8cu, (uint32_t)(c->r[0]));  /* 009c46c5 MOV dword ptr [0xae5b8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c46ca RET */
}
__attribute__((noinline)) void fn_009c46d0(X86 *RECOMP_CTX c) {
    {   /* 009c46d0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c46d5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c46d0u; recomp_jump(c, 0x9c46d5u); return;
}
__attribute__((noinline)) void fn_009c46d5(X86 *RECOMP_CTX c) {
    wr32(0xae5b80u, (uint32_t)(c->r[0]));  /* 009c46d5 MOV dword ptr [0xae5b80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c46da RET */
}
__attribute__((noinline)) void fn_009c46e0(X86 *RECOMP_CTX c) {
    {   /* 009c46e0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c46e5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c46e0u; recomp_jump(c, 0x9c46e5u); return;
}
__attribute__((noinline)) void fn_009c46e5(X86 *RECOMP_CTX c) {
    wr32(0xae5b6cu, (uint32_t)(c->r[0]));  /* 009c46e5 MOV dword ptr [0xae5b6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c46ea RET */
}
__attribute__((noinline)) void fn_009c46f0(X86 *RECOMP_CTX c) {
    {   /* 009c46f0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c46f5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c46f0u; recomp_jump(c, 0x9c46f5u); return;
}
__attribute__((noinline)) void fn_009c46f5(X86 *RECOMP_CTX c) {
    wr32(0xae5b94u, (uint32_t)(c->r[0]));  /* 009c46f5 MOV dword ptr [0xae5b94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c46fa RET */
}
__attribute__((noinline)) void fn_009c4700(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5b9cu;  /* 009c4700 MOV ECX,0xae5b9c */
    c->eip = 0x9c4705u; recomp_jump(c, 0x6f0c20u); return;  /* 009c4705 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c4710(X86 *RECOMP_CTX c) {
    {   /* 009c4710 PUSH 0x67dfa0 */
        uint32_t v_ = 0x67dfa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c4715 PUSH 0x4b434f4c */
        uint32_t v_ = 0x4b434f4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c471a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c471fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c471au; recomp_jump(c, 0x9c471fu); return;
}
__attribute__((noinline)) void fn_009c471f(X86 *RECOMP_CTX c) {
    {   /* 009c471f ADD ESP,0x8 */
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
    wr8(0xae5ba8u, (uint8_t)((uint8_t)c->r[0]));  /* 009c4722 MOV byte ptr [0xae5ba8],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4727 RET */
}
__attribute__((noinline)) void fn_009c4730(X86 *RECOMP_CTX c) {
    {   /* 009c4730 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4735u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c4730u; recomp_jump(c, 0x9c4735u); return;
}
__attribute__((noinline)) void fn_009c4735(X86 *RECOMP_CTX c) {
    wr32(0xae5bd0u, (uint32_t)(c->r[0]));  /* 009c4735 MOV dword ptr [0xae5bd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c473a RET */
}
__attribute__((noinline)) void fn_009c4740(X86 *RECOMP_CTX c) {
    {   /* 009c4740 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4745u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c4740u; recomp_jump(c, 0x9c4745u); return;
}
__attribute__((noinline)) void fn_009c4745(X86 *RECOMP_CTX c) {
    wr32(0xae5bb4u, (uint32_t)(c->r[0]));  /* 009c4745 MOV dword ptr [0xae5bb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c474a RET */
}
__attribute__((noinline)) void fn_009c4750(X86 *RECOMP_CTX c) {
    {   /* 009c4750 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4755u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c4750u; recomp_jump(c, 0x9c4755u); return;
}
__attribute__((noinline)) void fn_009c4755(X86 *RECOMP_CTX c) {
    wr32(0xae5bccu, (uint32_t)(c->r[0]));  /* 009c4755 MOV dword ptr [0xae5bcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c475a RET */
}
__attribute__((noinline)) void fn_009c4760(X86 *RECOMP_CTX c) {
    {   /* 009c4760 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4765u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c4760u; recomp_jump(c, 0x9c4765u); return;
}
__attribute__((noinline)) void fn_009c4765(X86 *RECOMP_CTX c) {
    wr32(0xae5bf4u, (uint32_t)(c->r[0]));  /* 009c4765 MOV dword ptr [0xae5bf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c476a RET */
}
__attribute__((noinline)) void fn_009c4770(X86 *RECOMP_CTX c) {
    {   /* 009c4770 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4775u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c4770u; recomp_jump(c, 0x9c4775u); return;
}
__attribute__((noinline)) void fn_009c4775(X86 *RECOMP_CTX c) {
    wr32(0xae5bd8u, (uint32_t)(c->r[0]));  /* 009c4775 MOV dword ptr [0xae5bd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c477a RET */
}
__attribute__((noinline)) void fn_009c4780(X86 *RECOMP_CTX c) {
    {   /* 009c4780 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4785u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c4780u; recomp_jump(c, 0x9c4785u); return;
}
__attribute__((noinline)) void fn_009c4785(X86 *RECOMP_CTX c) {
    wr32(0xae5bb0u, (uint32_t)(c->r[0]));  /* 009c4785 MOV dword ptr [0xae5bb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c478a RET */
}
__attribute__((noinline)) void fn_009c4790(X86 *RECOMP_CTX c) {
    {   /* 009c4790 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4795u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c4790u; recomp_jump(c, 0x9c4795u); return;
}
__attribute__((noinline)) void fn_009c4795(X86 *RECOMP_CTX c) {
    wr32(0xae5c00u, (uint32_t)(c->r[0]));  /* 009c4795 MOV dword ptr [0xae5c00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c479a RET */
}
__attribute__((noinline)) void fn_009c47a0(X86 *RECOMP_CTX c) {
    {   /* 009c47a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c47a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c47a0u; recomp_jump(c, 0x9c47a5u); return;
}
__attribute__((noinline)) void fn_009c47a5(X86 *RECOMP_CTX c) {
    wr32(0xae5bbcu, (uint32_t)(c->r[0]));  /* 009c47a5 MOV dword ptr [0xae5bbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c47aa RET */
}
__attribute__((noinline)) void fn_009c47b0(X86 *RECOMP_CTX c) {
    {   /* 009c47b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c47b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c47b0u; recomp_jump(c, 0x9c47b5u); return;
}
__attribute__((noinline)) void fn_009c47b5(X86 *RECOMP_CTX c) {
    wr32(0xae5bc4u, (uint32_t)(c->r[0]));  /* 009c47b5 MOV dword ptr [0xae5bc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c47ba RET */
}
__attribute__((noinline)) void fn_009c47c0(X86 *RECOMP_CTX c) {
    {   /* 009c47c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c47c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c47c0u; recomp_jump(c, 0x9c47c5u); return;
}
__attribute__((noinline)) void fn_009c47c5(X86 *RECOMP_CTX c) {
    wr32(0xae5c04u, (uint32_t)(c->r[0]));  /* 009c47c5 MOV dword ptr [0xae5c04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c47ca RET */
}
__attribute__((noinline)) void fn_009c47d0(X86 *RECOMP_CTX c) {
    {   /* 009c47d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c47d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c47d0u; recomp_jump(c, 0x9c47d5u); return;
}
__attribute__((noinline)) void fn_009c47d5(X86 *RECOMP_CTX c) {
    wr32(0xae5becu, (uint32_t)(c->r[0]));  /* 009c47d5 MOV dword ptr [0xae5bec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c47da RET */
}
__attribute__((noinline)) void fn_009c47e0(X86 *RECOMP_CTX c) {
    {   /* 009c47e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c47e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c47e0u; recomp_jump(c, 0x9c47e5u); return;
}
__attribute__((noinline)) void fn_009c47e5(X86 *RECOMP_CTX c) {
    wr32(0xae5bc0u, (uint32_t)(c->r[0]));  /* 009c47e5 MOV dword ptr [0xae5bc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c47ea RET */
}
__attribute__((noinline)) void fn_009c47f0(X86 *RECOMP_CTX c) {
    {   /* 009c47f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c47f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c47f0u; recomp_jump(c, 0x9c47f5u); return;
}
__attribute__((noinline)) void fn_009c47f5(X86 *RECOMP_CTX c) {
    wr32(0xae5bfcu, (uint32_t)(c->r[0]));  /* 009c47f5 MOV dword ptr [0xae5bfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c47fa RET */
}
__attribute__((noinline)) void fn_009c4800(X86 *RECOMP_CTX c) {
    {   /* 009c4800 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4805u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c4800u; recomp_jump(c, 0x9c4805u); return;
}
__attribute__((noinline)) void fn_009c4805(X86 *RECOMP_CTX c) {
    wr32(0xae5bb8u, (uint32_t)(c->r[0]));  /* 009c4805 MOV dword ptr [0xae5bb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c480a RET */
}
__attribute__((noinline)) void fn_009c4810(X86 *RECOMP_CTX c) {
    {   /* 009c4810 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4815u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c4810u; recomp_jump(c, 0x9c4815u); return;
}
__attribute__((noinline)) void fn_009c4815(X86 *RECOMP_CTX c) {
    wr32(0xae5bd4u, (uint32_t)(c->r[0]));  /* 009c4815 MOV dword ptr [0xae5bd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c481a RET */
}
__attribute__((noinline)) void fn_009c4820(X86 *RECOMP_CTX c) {
    {   /* 009c4820 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4825u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c4820u; recomp_jump(c, 0x9c4825u); return;
}
__attribute__((noinline)) void fn_009c4825(X86 *RECOMP_CTX c) {
    wr32(0xae5be4u, (uint32_t)(c->r[0]));  /* 009c4825 MOV dword ptr [0xae5be4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c482a RET */
}
__attribute__((noinline)) void fn_009c4830(X86 *RECOMP_CTX c) {
    {   /* 009c4830 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4835u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c4830u; recomp_jump(c, 0x9c4835u); return;
}
__attribute__((noinline)) void fn_009c4835(X86 *RECOMP_CTX c) {
    wr32(0xae5be0u, (uint32_t)(c->r[0]));  /* 009c4835 MOV dword ptr [0xae5be0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c483a RET */
}
__attribute__((noinline)) void fn_009c4840(X86 *RECOMP_CTX c) {
    {   /* 009c4840 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4845u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c4840u; recomp_jump(c, 0x9c4845u); return;
}
__attribute__((noinline)) void fn_009c4845(X86 *RECOMP_CTX c) {
    wr32(0xae5be8u, (uint32_t)(c->r[0]));  /* 009c4845 MOV dword ptr [0xae5be8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c484a RET */
}
__attribute__((noinline)) void fn_009c4850(X86 *RECOMP_CTX c) {
    {   /* 009c4850 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4855u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c4850u; recomp_jump(c, 0x9c4855u); return;
}
__attribute__((noinline)) void fn_009c4855(X86 *RECOMP_CTX c) {
    wr32(0xae5bdcu, (uint32_t)(c->r[0]));  /* 009c4855 MOV dword ptr [0xae5bdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c485a RET */
}
__attribute__((noinline)) void fn_009c4860(X86 *RECOMP_CTX c) {
    {   /* 009c4860 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4865u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c4860u; recomp_jump(c, 0x9c4865u); return;
}
__attribute__((noinline)) void fn_009c4865(X86 *RECOMP_CTX c) {
    wr32(0xae5bc8u, (uint32_t)(c->r[0]));  /* 009c4865 MOV dword ptr [0xae5bc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c486a RET */
}
__attribute__((noinline)) void fn_009c4870(X86 *RECOMP_CTX c) {
    {   /* 009c4870 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4875u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c4870u; recomp_jump(c, 0x9c4875u); return;
}
__attribute__((noinline)) void fn_009c4875(X86 *RECOMP_CTX c) {
    wr32(0xae5bf0u, (uint32_t)(c->r[0]));  /* 009c4875 MOV dword ptr [0xae5bf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c487a RET */
}
__attribute__((noinline)) void fn_009c4880(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5bf8u;  /* 009c4880 MOV ECX,0xae5bf8 */
    c->eip = 0x9c4885u; recomp_jump(c, 0x6f0c20u); return;  /* 009c4885 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c4890(X86 *RECOMP_CTX c) {
    {   /* 009c4890 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4895u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c4890u; recomp_jump(c, 0x9c4895u); return;
}
__attribute__((noinline)) void fn_009c4895(X86 *RECOMP_CTX c) {
    wr32(0xae5c2cu, (uint32_t)(c->r[0]));  /* 009c4895 MOV dword ptr [0xae5c2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c489a RET */
}
__attribute__((noinline)) void fn_009c48a0(X86 *RECOMP_CTX c) {
    {   /* 009c48a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c48a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c48a0u; recomp_jump(c, 0x9c48a5u); return;
}
__attribute__((noinline)) void fn_009c48a5(X86 *RECOMP_CTX c) {
    wr32(0xae5c10u, (uint32_t)(c->r[0]));  /* 009c48a5 MOV dword ptr [0xae5c10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c48aa RET */
}
__attribute__((noinline)) void fn_009c48b0(X86 *RECOMP_CTX c) {
    {   /* 009c48b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c48b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c48b0u; recomp_jump(c, 0x9c48b5u); return;
}
__attribute__((noinline)) void fn_009c48b5(X86 *RECOMP_CTX c) {
    wr32(0xae5c28u, (uint32_t)(c->r[0]));  /* 009c48b5 MOV dword ptr [0xae5c28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c48ba RET */
}
__attribute__((noinline)) void fn_009c48c0(X86 *RECOMP_CTX c) {
    {   /* 009c48c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c48c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c48c0u; recomp_jump(c, 0x9c48c5u); return;
}
__attribute__((noinline)) void fn_009c48c5(X86 *RECOMP_CTX c) {
    wr32(0xae5c50u, (uint32_t)(c->r[0]));  /* 009c48c5 MOV dword ptr [0xae5c50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c48ca RET */
}
__attribute__((noinline)) void fn_009c48d0(X86 *RECOMP_CTX c) {
    {   /* 009c48d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c48d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c48d0u; recomp_jump(c, 0x9c48d5u); return;
}
__attribute__((noinline)) void fn_009c48d5(X86 *RECOMP_CTX c) {
    wr32(0xae5c34u, (uint32_t)(c->r[0]));  /* 009c48d5 MOV dword ptr [0xae5c34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c48da RET */
}
__attribute__((noinline)) void fn_009c48e0(X86 *RECOMP_CTX c) {
    {   /* 009c48e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c48e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c48e0u; recomp_jump(c, 0x9c48e5u); return;
}
__attribute__((noinline)) void fn_009c48e5(X86 *RECOMP_CTX c) {
    wr32(0xae5c0cu, (uint32_t)(c->r[0]));  /* 009c48e5 MOV dword ptr [0xae5c0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c48ea RET */
}
__attribute__((noinline)) void fn_009c48f0(X86 *RECOMP_CTX c) {
    {   /* 009c48f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c48f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c48f0u; recomp_jump(c, 0x9c48f5u); return;
}
__attribute__((noinline)) void fn_009c48f5(X86 *RECOMP_CTX c) {
    wr32(0xae5c5cu, (uint32_t)(c->r[0]));  /* 009c48f5 MOV dword ptr [0xae5c5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c48fa RET */
}
__attribute__((noinline)) void fn_009c4900(X86 *RECOMP_CTX c) {
    {   /* 009c4900 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4905u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c4900u; recomp_jump(c, 0x9c4905u); return;
}
__attribute__((noinline)) void fn_009c4905(X86 *RECOMP_CTX c) {
    wr32(0xae5c18u, (uint32_t)(c->r[0]));  /* 009c4905 MOV dword ptr [0xae5c18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c490a RET */
}
__attribute__((noinline)) void fn_009c4910(X86 *RECOMP_CTX c) {
    {   /* 009c4910 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4915u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c4910u; recomp_jump(c, 0x9c4915u); return;
}
__attribute__((noinline)) void fn_009c4915(X86 *RECOMP_CTX c) {
    wr32(0xae5c20u, (uint32_t)(c->r[0]));  /* 009c4915 MOV dword ptr [0xae5c20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c491a RET */
}
__attribute__((noinline)) void fn_009c4920(X86 *RECOMP_CTX c) {
    {   /* 009c4920 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4925u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c4920u; recomp_jump(c, 0x9c4925u); return;
}
__attribute__((noinline)) void fn_009c4925(X86 *RECOMP_CTX c) {
    wr32(0xae5c60u, (uint32_t)(c->r[0]));  /* 009c4925 MOV dword ptr [0xae5c60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c492a RET */
}
__attribute__((noinline)) void fn_009c4930(X86 *RECOMP_CTX c) {
    {   /* 009c4930 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4935u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c4930u; recomp_jump(c, 0x9c4935u); return;
}
__attribute__((noinline)) void fn_009c4935(X86 *RECOMP_CTX c) {
    wr32(0xae5c48u, (uint32_t)(c->r[0]));  /* 009c4935 MOV dword ptr [0xae5c48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c493a RET */
}
__attribute__((noinline)) void fn_009c4940(X86 *RECOMP_CTX c) {
    {   /* 009c4940 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4945u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c4940u; recomp_jump(c, 0x9c4945u); return;
}
__attribute__((noinline)) void fn_009c4945(X86 *RECOMP_CTX c) {
    wr32(0xae5c1cu, (uint32_t)(c->r[0]));  /* 009c4945 MOV dword ptr [0xae5c1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c494a RET */
}
__attribute__((noinline)) void fn_009c4950(X86 *RECOMP_CTX c) {
    {   /* 009c4950 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4955u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c4950u; recomp_jump(c, 0x9c4955u); return;
}
__attribute__((noinline)) void fn_009c4955(X86 *RECOMP_CTX c) {
    wr32(0xae5c58u, (uint32_t)(c->r[0]));  /* 009c4955 MOV dword ptr [0xae5c58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c495a RET */
}
__attribute__((noinline)) void fn_009c4960(X86 *RECOMP_CTX c) {
    {   /* 009c4960 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4965u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c4960u; recomp_jump(c, 0x9c4965u); return;
}
__attribute__((noinline)) void fn_009c4965(X86 *RECOMP_CTX c) {
    wr32(0xae5c14u, (uint32_t)(c->r[0]));  /* 009c4965 MOV dword ptr [0xae5c14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c496a RET */
}
__attribute__((noinline)) void fn_009c4970(X86 *RECOMP_CTX c) {
    {   /* 009c4970 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4975u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c4970u; recomp_jump(c, 0x9c4975u); return;
}
__attribute__((noinline)) void fn_009c4975(X86 *RECOMP_CTX c) {
    wr32(0xae5c30u, (uint32_t)(c->r[0]));  /* 009c4975 MOV dword ptr [0xae5c30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c497a RET */
}
__attribute__((noinline)) void fn_009c4980(X86 *RECOMP_CTX c) {
    {   /* 009c4980 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4985u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c4980u; recomp_jump(c, 0x9c4985u); return;
}
__attribute__((noinline)) void fn_009c4985(X86 *RECOMP_CTX c) {
    wr32(0xae5c40u, (uint32_t)(c->r[0]));  /* 009c4985 MOV dword ptr [0xae5c40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c498a RET */
}
__attribute__((noinline)) void fn_009c4990(X86 *RECOMP_CTX c) {
    {   /* 009c4990 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4995u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c4990u; recomp_jump(c, 0x9c4995u); return;
}
__attribute__((noinline)) void fn_009c4995(X86 *RECOMP_CTX c) {
    wr32(0xae5c3cu, (uint32_t)(c->r[0]));  /* 009c4995 MOV dword ptr [0xae5c3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c499a RET */
}
__attribute__((noinline)) void fn_009c49a0(X86 *RECOMP_CTX c) {
    {   /* 009c49a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c49a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c49a0u; recomp_jump(c, 0x9c49a5u); return;
}
__attribute__((noinline)) void fn_009c49a5(X86 *RECOMP_CTX c) {
    wr32(0xae5c44u, (uint32_t)(c->r[0]));  /* 009c49a5 MOV dword ptr [0xae5c44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c49aa RET */
}
__attribute__((noinline)) void fn_009c49b0(X86 *RECOMP_CTX c) {
    {   /* 009c49b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c49b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c49b0u; recomp_jump(c, 0x9c49b5u); return;
}
__attribute__((noinline)) void fn_009c49b5(X86 *RECOMP_CTX c) {
    wr32(0xae5c38u, (uint32_t)(c->r[0]));  /* 009c49b5 MOV dword ptr [0xae5c38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c49ba RET */
}
__attribute__((noinline)) void fn_009c49c0(X86 *RECOMP_CTX c) {
    {   /* 009c49c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c49c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c49c0u; recomp_jump(c, 0x9c49c5u); return;
}
__attribute__((noinline)) void fn_009c49c5(X86 *RECOMP_CTX c) {
    wr32(0xae5c24u, (uint32_t)(c->r[0]));  /* 009c49c5 MOV dword ptr [0xae5c24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c49ca RET */
}
__attribute__((noinline)) void fn_009c49d0(X86 *RECOMP_CTX c) {
    {   /* 009c49d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c49d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c49d0u; recomp_jump(c, 0x9c49d5u); return;
}
__attribute__((noinline)) void fn_009c49d5(X86 *RECOMP_CTX c) {
    wr32(0xae5c4cu, (uint32_t)(c->r[0]));  /* 009c49d5 MOV dword ptr [0xae5c4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c49da RET */
}
__attribute__((noinline)) void fn_009c49e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5c54u;  /* 009c49e0 MOV ECX,0xae5c54 */
    c->eip = 0x9c49e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c49e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c49f0(X86 *RECOMP_CTX c) {
    {   /* 009c49f0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c49f5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c49f0u; recomp_jump(c, 0x9c49f5u); return;
}
__attribute__((noinline)) void fn_009c49f5(X86 *RECOMP_CTX c) {
    wr32(0xae5c84u, (uint32_t)(c->r[0]));  /* 009c49f5 MOV dword ptr [0xae5c84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c49fa RET */
}
__attribute__((noinline)) void fn_009c4a00(X86 *RECOMP_CTX c) {
    {   /* 009c4a00 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4a05u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c4a00u; recomp_jump(c, 0x9c4a05u); return;
}
__attribute__((noinline)) void fn_009c4a05(X86 *RECOMP_CTX c) {
    wr32(0xae5c68u, (uint32_t)(c->r[0]));  /* 009c4a05 MOV dword ptr [0xae5c68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4a0a RET */
}
__attribute__((noinline)) void fn_009c4a10(X86 *RECOMP_CTX c) {
    {   /* 009c4a10 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4a15u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c4a10u; recomp_jump(c, 0x9c4a15u); return;
}
__attribute__((noinline)) void fn_009c4a15(X86 *RECOMP_CTX c) {
    wr32(0xae5c80u, (uint32_t)(c->r[0]));  /* 009c4a15 MOV dword ptr [0xae5c80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4a1a RET */
}
__attribute__((noinline)) void fn_009c4a20(X86 *RECOMP_CTX c) {
    {   /* 009c4a20 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4a25u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c4a20u; recomp_jump(c, 0x9c4a25u); return;
}
__attribute__((noinline)) void fn_009c4a25(X86 *RECOMP_CTX c) {
    wr32(0xae5ca8u, (uint32_t)(c->r[0]));  /* 009c4a25 MOV dword ptr [0xae5ca8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4a2a RET */
}
__attribute__((noinline)) void fn_009c4a30(X86 *RECOMP_CTX c) {
    {   /* 009c4a30 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4a35u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c4a30u; recomp_jump(c, 0x9c4a35u); return;
}
__attribute__((noinline)) void fn_009c4a35(X86 *RECOMP_CTX c) {
    wr32(0xae5c8cu, (uint32_t)(c->r[0]));  /* 009c4a35 MOV dword ptr [0xae5c8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4a3a RET */
}
__attribute__((noinline)) void fn_009c4a40(X86 *RECOMP_CTX c) {
    {   /* 009c4a40 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4a45u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c4a40u; recomp_jump(c, 0x9c4a45u); return;
}
__attribute__((noinline)) void fn_009c4a45(X86 *RECOMP_CTX c) {
    wr32(0xae5c64u, (uint32_t)(c->r[0]));  /* 009c4a45 MOV dword ptr [0xae5c64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4a4a RET */
}
__attribute__((noinline)) void fn_009c4a50(X86 *RECOMP_CTX c) {
    {   /* 009c4a50 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4a55u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c4a50u; recomp_jump(c, 0x9c4a55u); return;
}
__attribute__((noinline)) void fn_009c4a55(X86 *RECOMP_CTX c) {
    wr32(0xae5cb4u, (uint32_t)(c->r[0]));  /* 009c4a55 MOV dword ptr [0xae5cb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4a5a RET */
}
__attribute__((noinline)) void fn_009c4a60(X86 *RECOMP_CTX c) {
    {   /* 009c4a60 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4a65u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c4a60u; recomp_jump(c, 0x9c4a65u); return;
}
__attribute__((noinline)) void fn_009c4a65(X86 *RECOMP_CTX c) {
    wr32(0xae5c70u, (uint32_t)(c->r[0]));  /* 009c4a65 MOV dword ptr [0xae5c70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4a6a RET */
}
__attribute__((noinline)) void fn_009c4a70(X86 *RECOMP_CTX c) {
    {   /* 009c4a70 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4a75u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c4a70u; recomp_jump(c, 0x9c4a75u); return;
}
__attribute__((noinline)) void fn_009c4a75(X86 *RECOMP_CTX c) {
    wr32(0xae5c78u, (uint32_t)(c->r[0]));  /* 009c4a75 MOV dword ptr [0xae5c78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4a7a RET */
}
__attribute__((noinline)) void fn_009c4a80(X86 *RECOMP_CTX c) {
    {   /* 009c4a80 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4a85u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c4a80u; recomp_jump(c, 0x9c4a85u); return;
}
__attribute__((noinline)) void fn_009c4a85(X86 *RECOMP_CTX c) {
    wr32(0xae5cb8u, (uint32_t)(c->r[0]));  /* 009c4a85 MOV dword ptr [0xae5cb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4a8a RET */
}
__attribute__((noinline)) void fn_009c4a90(X86 *RECOMP_CTX c) {
    {   /* 009c4a90 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4a95u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c4a90u; recomp_jump(c, 0x9c4a95u); return;
}
__attribute__((noinline)) void fn_009c4a95(X86 *RECOMP_CTX c) {
    wr32(0xae5ca0u, (uint32_t)(c->r[0]));  /* 009c4a95 MOV dword ptr [0xae5ca0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4a9a RET */
}
__attribute__((noinline)) void fn_009c4aa0(X86 *RECOMP_CTX c) {
    {   /* 009c4aa0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4aa5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c4aa0u; recomp_jump(c, 0x9c4aa5u); return;
}
__attribute__((noinline)) void fn_009c4aa5(X86 *RECOMP_CTX c) {
    wr32(0xae5c74u, (uint32_t)(c->r[0]));  /* 009c4aa5 MOV dword ptr [0xae5c74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4aaa RET */
}
__attribute__((noinline)) void fn_009c4ab0(X86 *RECOMP_CTX c) {
    {   /* 009c4ab0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4ab5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c4ab0u; recomp_jump(c, 0x9c4ab5u); return;
}
__attribute__((noinline)) void fn_009c4ab5(X86 *RECOMP_CTX c) {
    wr32(0xae5cb0u, (uint32_t)(c->r[0]));  /* 009c4ab5 MOV dword ptr [0xae5cb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4aba RET */
}
__attribute__((noinline)) void fn_009c4ac0(X86 *RECOMP_CTX c) {
    {   /* 009c4ac0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4ac5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c4ac0u; recomp_jump(c, 0x9c4ac5u); return;
}
__attribute__((noinline)) void fn_009c4ac5(X86 *RECOMP_CTX c) {
    wr32(0xae5c6cu, (uint32_t)(c->r[0]));  /* 009c4ac5 MOV dword ptr [0xae5c6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4aca RET */
}
__attribute__((noinline)) void fn_009c4ad0(X86 *RECOMP_CTX c) {
    {   /* 009c4ad0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4ad5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c4ad0u; recomp_jump(c, 0x9c4ad5u); return;
}
__attribute__((noinline)) void fn_009c4ad5(X86 *RECOMP_CTX c) {
    wr32(0xae5c88u, (uint32_t)(c->r[0]));  /* 009c4ad5 MOV dword ptr [0xae5c88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4ada RET */
}
__attribute__((noinline)) void fn_009c4ae0(X86 *RECOMP_CTX c) {
    {   /* 009c4ae0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4ae5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c4ae0u; recomp_jump(c, 0x9c4ae5u); return;
}
__attribute__((noinline)) void fn_009c4ae5(X86 *RECOMP_CTX c) {
    wr32(0xae5c98u, (uint32_t)(c->r[0]));  /* 009c4ae5 MOV dword ptr [0xae5c98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4aea RET */
}
__attribute__((noinline)) void fn_009c4af0(X86 *RECOMP_CTX c) {
    {   /* 009c4af0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4af5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c4af0u; recomp_jump(c, 0x9c4af5u); return;
}
__attribute__((noinline)) void fn_009c4af5(X86 *RECOMP_CTX c) {
    wr32(0xae5c94u, (uint32_t)(c->r[0]));  /* 009c4af5 MOV dword ptr [0xae5c94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4afa RET */
}
__attribute__((noinline)) void fn_009c4b00(X86 *RECOMP_CTX c) {
    {   /* 009c4b00 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4b05u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c4b00u; recomp_jump(c, 0x9c4b05u); return;
}
__attribute__((noinline)) void fn_009c4b05(X86 *RECOMP_CTX c) {
    wr32(0xae5c9cu, (uint32_t)(c->r[0]));  /* 009c4b05 MOV dword ptr [0xae5c9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4b0a RET */
}
__attribute__((noinline)) void fn_009c4b10(X86 *RECOMP_CTX c) {
    {   /* 009c4b10 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4b15u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c4b10u; recomp_jump(c, 0x9c4b15u); return;
}
__attribute__((noinline)) void fn_009c4b15(X86 *RECOMP_CTX c) {
    wr32(0xae5c90u, (uint32_t)(c->r[0]));  /* 009c4b15 MOV dword ptr [0xae5c90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4b1a RET */
}
__attribute__((noinline)) void fn_009c4b20(X86 *RECOMP_CTX c) {
    {   /* 009c4b20 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4b25u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c4b20u; recomp_jump(c, 0x9c4b25u); return;
}
__attribute__((noinline)) void fn_009c4b25(X86 *RECOMP_CTX c) {
    wr32(0xae5c7cu, (uint32_t)(c->r[0]));  /* 009c4b25 MOV dword ptr [0xae5c7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4b2a RET */
}
__attribute__((noinline)) void fn_009c4b30(X86 *RECOMP_CTX c) {
    {   /* 009c4b30 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4b35u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c4b30u; recomp_jump(c, 0x9c4b35u); return;
}
__attribute__((noinline)) void fn_009c4b35(X86 *RECOMP_CTX c) {
    wr32(0xae5ca4u, (uint32_t)(c->r[0]));  /* 009c4b35 MOV dword ptr [0xae5ca4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4b3a RET */
}
__attribute__((noinline)) void fn_009c4b40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5cacu;  /* 009c4b40 MOV ECX,0xae5cac */
    c->eip = 0x9c4b45u; recomp_jump(c, 0x6f0c20u); return;  /* 009c4b45 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c4b50(X86 *RECOMP_CTX c) {
    {   /* 009c4b50 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4b55u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c4b50u; recomp_jump(c, 0x9c4b55u); return;
}
__attribute__((noinline)) void fn_009c4b55(X86 *RECOMP_CTX c) {
    wr32(0xae5ce0u, (uint32_t)(c->r[0]));  /* 009c4b55 MOV dword ptr [0xae5ce0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4b5a RET */
}
__attribute__((noinline)) void fn_009c4b60(X86 *RECOMP_CTX c) {
    {   /* 009c4b60 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4b65u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c4b60u; recomp_jump(c, 0x9c4b65u); return;
}
__attribute__((noinline)) void fn_009c4b65(X86 *RECOMP_CTX c) {
    wr32(0xae5cc4u, (uint32_t)(c->r[0]));  /* 009c4b65 MOV dword ptr [0xae5cc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4b6a RET */
}
__attribute__((noinline)) void fn_009c4b70(X86 *RECOMP_CTX c) {
    {   /* 009c4b70 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4b75u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c4b70u; recomp_jump(c, 0x9c4b75u); return;
}
__attribute__((noinline)) void fn_009c4b75(X86 *RECOMP_CTX c) {
    wr32(0xae5cdcu, (uint32_t)(c->r[0]));  /* 009c4b75 MOV dword ptr [0xae5cdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4b7a RET */
}
__attribute__((noinline)) void fn_009c4b80(X86 *RECOMP_CTX c) {
    {   /* 009c4b80 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4b85u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c4b80u; recomp_jump(c, 0x9c4b85u); return;
}
__attribute__((noinline)) void fn_009c4b85(X86 *RECOMP_CTX c) {
    wr32(0xae5d04u, (uint32_t)(c->r[0]));  /* 009c4b85 MOV dword ptr [0xae5d04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4b8a RET */
}
__attribute__((noinline)) void fn_009c4b90(X86 *RECOMP_CTX c) {
    {   /* 009c4b90 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4b95u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c4b90u; recomp_jump(c, 0x9c4b95u); return;
}
__attribute__((noinline)) void fn_009c4b95(X86 *RECOMP_CTX c) {
    wr32(0xae5ce8u, (uint32_t)(c->r[0]));  /* 009c4b95 MOV dword ptr [0xae5ce8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4b9a RET */
}
__attribute__((noinline)) void fn_009c4ba0(X86 *RECOMP_CTX c) {
    {   /* 009c4ba0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4ba5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c4ba0u; recomp_jump(c, 0x9c4ba5u); return;
}
__attribute__((noinline)) void fn_009c4ba5(X86 *RECOMP_CTX c) {
    wr32(0xae5cc0u, (uint32_t)(c->r[0]));  /* 009c4ba5 MOV dword ptr [0xae5cc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4baa RET */
}
__attribute__((noinline)) void fn_009c4bb0(X86 *RECOMP_CTX c) {
    {   /* 009c4bb0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4bb5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c4bb0u; recomp_jump(c, 0x9c4bb5u); return;
}
__attribute__((noinline)) void fn_009c4bb5(X86 *RECOMP_CTX c) {
    wr32(0xae5d10u, (uint32_t)(c->r[0]));  /* 009c4bb5 MOV dword ptr [0xae5d10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4bba RET */
}
__attribute__((noinline)) void fn_009c4bc0(X86 *RECOMP_CTX c) {
    {   /* 009c4bc0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4bc5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c4bc0u; recomp_jump(c, 0x9c4bc5u); return;
}
__attribute__((noinline)) void fn_009c4bc5(X86 *RECOMP_CTX c) {
    wr32(0xae5cccu, (uint32_t)(c->r[0]));  /* 009c4bc5 MOV dword ptr [0xae5ccc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4bca RET */
}
__attribute__((noinline)) void fn_009c4bd0(X86 *RECOMP_CTX c) {
    {   /* 009c4bd0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4bd5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c4bd0u; recomp_jump(c, 0x9c4bd5u); return;
}
__attribute__((noinline)) void fn_009c4bd5(X86 *RECOMP_CTX c) {
    wr32(0xae5cd4u, (uint32_t)(c->r[0]));  /* 009c4bd5 MOV dword ptr [0xae5cd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4bda RET */
}
__attribute__((noinline)) void fn_009c4be0(X86 *RECOMP_CTX c) {
    {   /* 009c4be0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4be5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c4be0u; recomp_jump(c, 0x9c4be5u); return;
}
__attribute__((noinline)) void fn_009c4be5(X86 *RECOMP_CTX c) {
    wr32(0xae5d14u, (uint32_t)(c->r[0]));  /* 009c4be5 MOV dword ptr [0xae5d14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4bea RET */
}
__attribute__((noinline)) void fn_009c4bf0(X86 *RECOMP_CTX c) {
    {   /* 009c4bf0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4bf5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c4bf0u; recomp_jump(c, 0x9c4bf5u); return;
}
__attribute__((noinline)) void fn_009c4bf5(X86 *RECOMP_CTX c) {
    wr32(0xae5cfcu, (uint32_t)(c->r[0]));  /* 009c4bf5 MOV dword ptr [0xae5cfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4bfa RET */
}
__attribute__((noinline)) void fn_009c4c00(X86 *RECOMP_CTX c) {
    {   /* 009c4c00 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4c05u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c4c00u; recomp_jump(c, 0x9c4c05u); return;
}
__attribute__((noinline)) void fn_009c4c05(X86 *RECOMP_CTX c) {
    wr32(0xae5cd0u, (uint32_t)(c->r[0]));  /* 009c4c05 MOV dword ptr [0xae5cd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4c0a RET */
}
__attribute__((noinline)) void fn_009c4c10(X86 *RECOMP_CTX c) {
    {   /* 009c4c10 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4c15u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c4c10u; recomp_jump(c, 0x9c4c15u); return;
}
__attribute__((noinline)) void fn_009c4c15(X86 *RECOMP_CTX c) {
    wr32(0xae5d0cu, (uint32_t)(c->r[0]));  /* 009c4c15 MOV dword ptr [0xae5d0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4c1a RET */
}
__attribute__((noinline)) void fn_009c4c20(X86 *RECOMP_CTX c) {
    {   /* 009c4c20 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4c25u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c4c20u; recomp_jump(c, 0x9c4c25u); return;
}
__attribute__((noinline)) void fn_009c4c25(X86 *RECOMP_CTX c) {
    wr32(0xae5cc8u, (uint32_t)(c->r[0]));  /* 009c4c25 MOV dword ptr [0xae5cc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4c2a RET */
}
__attribute__((noinline)) void fn_009c4c30(X86 *RECOMP_CTX c) {
    {   /* 009c4c30 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4c35u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c4c30u; recomp_jump(c, 0x9c4c35u); return;
}
__attribute__((noinline)) void fn_009c4c35(X86 *RECOMP_CTX c) {
    wr32(0xae5ce4u, (uint32_t)(c->r[0]));  /* 009c4c35 MOV dword ptr [0xae5ce4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4c3a RET */
}
__attribute__((noinline)) void fn_009c4c40(X86 *RECOMP_CTX c) {
    {   /* 009c4c40 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4c45u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c4c40u; recomp_jump(c, 0x9c4c45u); return;
}
__attribute__((noinline)) void fn_009c4c45(X86 *RECOMP_CTX c) {
    wr32(0xae5cf4u, (uint32_t)(c->r[0]));  /* 009c4c45 MOV dword ptr [0xae5cf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4c4a RET */
}
__attribute__((noinline)) void fn_009c4c50(X86 *RECOMP_CTX c) {
    {   /* 009c4c50 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4c55u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c4c50u; recomp_jump(c, 0x9c4c55u); return;
}
__attribute__((noinline)) void fn_009c4c55(X86 *RECOMP_CTX c) {
    wr32(0xae5cf0u, (uint32_t)(c->r[0]));  /* 009c4c55 MOV dword ptr [0xae5cf0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4c5a RET */
}
__attribute__((noinline)) void fn_009c4c60(X86 *RECOMP_CTX c) {
    {   /* 009c4c60 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4c65u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c4c60u; recomp_jump(c, 0x9c4c65u); return;
}
__attribute__((noinline)) void fn_009c4c65(X86 *RECOMP_CTX c) {
    wr32(0xae5cf8u, (uint32_t)(c->r[0]));  /* 009c4c65 MOV dword ptr [0xae5cf8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4c6a RET */
}
__attribute__((noinline)) void fn_009c4c70(X86 *RECOMP_CTX c) {
    {   /* 009c4c70 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4c75u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c4c70u; recomp_jump(c, 0x9c4c75u); return;
}
__attribute__((noinline)) void fn_009c4c75(X86 *RECOMP_CTX c) {
    wr32(0xae5cecu, (uint32_t)(c->r[0]));  /* 009c4c75 MOV dword ptr [0xae5cec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4c7a RET */
}
__attribute__((noinline)) void fn_009c4c80(X86 *RECOMP_CTX c) {
    {   /* 009c4c80 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4c85u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c4c80u; recomp_jump(c, 0x9c4c85u); return;
}
__attribute__((noinline)) void fn_009c4c85(X86 *RECOMP_CTX c) {
    wr32(0xae5cd8u, (uint32_t)(c->r[0]));  /* 009c4c85 MOV dword ptr [0xae5cd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4c8a RET */
}
__attribute__((noinline)) void fn_009c4c90(X86 *RECOMP_CTX c) {
    {   /* 009c4c90 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4c95u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c4c90u; recomp_jump(c, 0x9c4c95u); return;
}
__attribute__((noinline)) void fn_009c4c95(X86 *RECOMP_CTX c) {
    wr32(0xae5d00u, (uint32_t)(c->r[0]));  /* 009c4c95 MOV dword ptr [0xae5d00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4c9a RET */
}
__attribute__((noinline)) void fn_009c4ca0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5d08u;  /* 009c4ca0 MOV ECX,0xae5d08 */
    c->eip = 0x9c4ca5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c4ca5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c4cb0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5cbcu;  /* 009c4cb0 MOV ECX,0xae5cbc */
    c->eip = 0x9c4cb5u; recomp_jump(c, 0x721d00u); return;  /* 009c4cb5 JMP 0x721d00 */
}
__attribute__((noinline)) void fn_009c4cc0(X86 *RECOMP_CTX c) {
    {   /* 009c4cc0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4cc5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c4cc0u; recomp_jump(c, 0x9c4cc5u); return;
}
__attribute__((noinline)) void fn_009c4cc5(X86 *RECOMP_CTX c) {
    wr32(0xae5d40u, (uint32_t)(c->r[0]));  /* 009c4cc5 MOV dword ptr [0xae5d40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4cca RET */
}
__attribute__((noinline)) void fn_009c4cd0(X86 *RECOMP_CTX c) {
    {   /* 009c4cd0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4cd5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c4cd0u; recomp_jump(c, 0x9c4cd5u); return;
}
__attribute__((noinline)) void fn_009c4cd5(X86 *RECOMP_CTX c) {
    wr32(0xae5d24u, (uint32_t)(c->r[0]));  /* 009c4cd5 MOV dword ptr [0xae5d24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4cda RET */
}
__attribute__((noinline)) void fn_009c4ce0(X86 *RECOMP_CTX c) {
    {   /* 009c4ce0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4ce5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c4ce0u; recomp_jump(c, 0x9c4ce5u); return;
}
__attribute__((noinline)) void fn_009c4ce5(X86 *RECOMP_CTX c) {
    wr32(0xae5d3cu, (uint32_t)(c->r[0]));  /* 009c4ce5 MOV dword ptr [0xae5d3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4cea RET */
}
__attribute__((noinline)) void fn_009c4cf0(X86 *RECOMP_CTX c) {
    {   /* 009c4cf0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4cf5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c4cf0u; recomp_jump(c, 0x9c4cf5u); return;
}
__attribute__((noinline)) void fn_009c4cf5(X86 *RECOMP_CTX c) {
    wr32(0xae5d64u, (uint32_t)(c->r[0]));  /* 009c4cf5 MOV dword ptr [0xae5d64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4cfa RET */
}
__attribute__((noinline)) void fn_009c4d00(X86 *RECOMP_CTX c) {
    {   /* 009c4d00 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4d05u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c4d00u; recomp_jump(c, 0x9c4d05u); return;
}
__attribute__((noinline)) void fn_009c4d05(X86 *RECOMP_CTX c) {
    wr32(0xae5d48u, (uint32_t)(c->r[0]));  /* 009c4d05 MOV dword ptr [0xae5d48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4d0a RET */
}
__attribute__((noinline)) void fn_009c4d10(X86 *RECOMP_CTX c) {
    {   /* 009c4d10 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4d15u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c4d10u; recomp_jump(c, 0x9c4d15u); return;
}
__attribute__((noinline)) void fn_009c4d15(X86 *RECOMP_CTX c) {
    wr32(0xae5d20u, (uint32_t)(c->r[0]));  /* 009c4d15 MOV dword ptr [0xae5d20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4d1a RET */
}
__attribute__((noinline)) void fn_009c4d20(X86 *RECOMP_CTX c) {
    {   /* 009c4d20 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4d25u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c4d20u; recomp_jump(c, 0x9c4d25u); return;
}
__attribute__((noinline)) void fn_009c4d25(X86 *RECOMP_CTX c) {
    wr32(0xae5d70u, (uint32_t)(c->r[0]));  /* 009c4d25 MOV dword ptr [0xae5d70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4d2a RET */
}
__attribute__((noinline)) void fn_009c4d30(X86 *RECOMP_CTX c) {
    {   /* 009c4d30 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4d35u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c4d30u; recomp_jump(c, 0x9c4d35u); return;
}
__attribute__((noinline)) void fn_009c4d35(X86 *RECOMP_CTX c) {
    wr32(0xae5d2cu, (uint32_t)(c->r[0]));  /* 009c4d35 MOV dword ptr [0xae5d2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4d3a RET */
}
__attribute__((noinline)) void fn_009c4d40(X86 *RECOMP_CTX c) {
    {   /* 009c4d40 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4d45u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c4d40u; recomp_jump(c, 0x9c4d45u); return;
}
__attribute__((noinline)) void fn_009c4d45(X86 *RECOMP_CTX c) {
    wr32(0xae5d34u, (uint32_t)(c->r[0]));  /* 009c4d45 MOV dword ptr [0xae5d34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4d4a RET */
}
__attribute__((noinline)) void fn_009c4d50(X86 *RECOMP_CTX c) {
    {   /* 009c4d50 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4d55u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c4d50u; recomp_jump(c, 0x9c4d55u); return;
}
__attribute__((noinline)) void fn_009c4d55(X86 *RECOMP_CTX c) {
    wr32(0xae5d74u, (uint32_t)(c->r[0]));  /* 009c4d55 MOV dword ptr [0xae5d74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4d5a RET */
}
__attribute__((noinline)) void fn_009c4d60(X86 *RECOMP_CTX c) {
    {   /* 009c4d60 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4d65u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c4d60u; recomp_jump(c, 0x9c4d65u); return;
}
__attribute__((noinline)) void fn_009c4d65(X86 *RECOMP_CTX c) {
    wr32(0xae5d5cu, (uint32_t)(c->r[0]));  /* 009c4d65 MOV dword ptr [0xae5d5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4d6a RET */
}
__attribute__((noinline)) void fn_009c4d70(X86 *RECOMP_CTX c) {
    {   /* 009c4d70 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4d75u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c4d70u; recomp_jump(c, 0x9c4d75u); return;
}
__attribute__((noinline)) void fn_009c4d75(X86 *RECOMP_CTX c) {
    wr32(0xae5d30u, (uint32_t)(c->r[0]));  /* 009c4d75 MOV dword ptr [0xae5d30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4d7a RET */
}
__attribute__((noinline)) void fn_009c4d80(X86 *RECOMP_CTX c) {
    {   /* 009c4d80 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4d85u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c4d80u; recomp_jump(c, 0x9c4d85u); return;
}
__attribute__((noinline)) void fn_009c4d85(X86 *RECOMP_CTX c) {
    wr32(0xae5d6cu, (uint32_t)(c->r[0]));  /* 009c4d85 MOV dword ptr [0xae5d6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4d8a RET */
}
__attribute__((noinline)) void fn_009c4d90(X86 *RECOMP_CTX c) {
    {   /* 009c4d90 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4d95u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c4d90u; recomp_jump(c, 0x9c4d95u); return;
}
__attribute__((noinline)) void fn_009c4d95(X86 *RECOMP_CTX c) {
    wr32(0xae5d28u, (uint32_t)(c->r[0]));  /* 009c4d95 MOV dword ptr [0xae5d28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4d9a RET */
}
__attribute__((noinline)) void fn_009c4da0(X86 *RECOMP_CTX c) {
    {   /* 009c4da0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4da5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c4da0u; recomp_jump(c, 0x9c4da5u); return;
}
__attribute__((noinline)) void fn_009c4da5(X86 *RECOMP_CTX c) {
    wr32(0xae5d44u, (uint32_t)(c->r[0]));  /* 009c4da5 MOV dword ptr [0xae5d44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4daa RET */
}
__attribute__((noinline)) void fn_009c4db0(X86 *RECOMP_CTX c) {
    {   /* 009c4db0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4db5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c4db0u; recomp_jump(c, 0x9c4db5u); return;
}
__attribute__((noinline)) void fn_009c4db5(X86 *RECOMP_CTX c) {
    wr32(0xae5d54u, (uint32_t)(c->r[0]));  /* 009c4db5 MOV dword ptr [0xae5d54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4dba RET */
}
__attribute__((noinline)) void fn_009c4dc0(X86 *RECOMP_CTX c) {
    {   /* 009c4dc0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4dc5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c4dc0u; recomp_jump(c, 0x9c4dc5u); return;
}
__attribute__((noinline)) void fn_009c4dc5(X86 *RECOMP_CTX c) {
    wr32(0xae5d50u, (uint32_t)(c->r[0]));  /* 009c4dc5 MOV dword ptr [0xae5d50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4dca RET */
}
__attribute__((noinline)) void fn_009c4dd0(X86 *RECOMP_CTX c) {
    {   /* 009c4dd0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4dd5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c4dd0u; recomp_jump(c, 0x9c4dd5u); return;
}
__attribute__((noinline)) void fn_009c4dd5(X86 *RECOMP_CTX c) {
    wr32(0xae5d58u, (uint32_t)(c->r[0]));  /* 009c4dd5 MOV dword ptr [0xae5d58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4dda RET */
}
__attribute__((noinline)) void fn_009c4de0(X86 *RECOMP_CTX c) {
    {   /* 009c4de0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4de5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c4de0u; recomp_jump(c, 0x9c4de5u); return;
}
__attribute__((noinline)) void fn_009c4de5(X86 *RECOMP_CTX c) {
    wr32(0xae5d4cu, (uint32_t)(c->r[0]));  /* 009c4de5 MOV dword ptr [0xae5d4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4dea RET */
}
__attribute__((noinline)) void fn_009c4df0(X86 *RECOMP_CTX c) {
    {   /* 009c4df0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4df5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c4df0u; recomp_jump(c, 0x9c4df5u); return;
}
__attribute__((noinline)) void fn_009c4df5(X86 *RECOMP_CTX c) {
    wr32(0xae5d38u, (uint32_t)(c->r[0]));  /* 009c4df5 MOV dword ptr [0xae5d38],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4dfa RET */
}
__attribute__((noinline)) void fn_009c4e00(X86 *RECOMP_CTX c) {
    {   /* 009c4e00 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4e05u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c4e00u; recomp_jump(c, 0x9c4e05u); return;
}
__attribute__((noinline)) void fn_009c4e05(X86 *RECOMP_CTX c) {
    wr32(0xae5d60u, (uint32_t)(c->r[0]));  /* 009c4e05 MOV dword ptr [0xae5d60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4e0a RET */
}
__attribute__((noinline)) void fn_009c4e10(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5d68u;  /* 009c4e10 MOV ECX,0xae5d68 */
    c->eip = 0x9c4e15u; recomp_jump(c, 0x6f0c20u); return;  /* 009c4e15 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c4e20(X86 *RECOMP_CTX c) {
    {   /* 009c4e20 PUSH 0xae1208 */
        uint32_t v_ = 0xae1208u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c4e25 PUSH 0xa32d7c */
        uint32_t v_ = 0xa32d7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae5d18u;  /* 009c4e2a MOV ECX,0xae5d18 */
    {   /* 009c4e2f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4e34u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c4e2fu; recomp_jump(c, 0x9c4e34u); return;
}
__attribute__((noinline)) void fn_009c4e34(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4e34 RET */
}
__attribute__((noinline)) void fn_009c4e40(X86 *RECOMP_CTX c) {
    {   /* 009c4e40 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4e45u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c4e40u; recomp_jump(c, 0x9c4e45u); return;
}
__attribute__((noinline)) void fn_009c4e45(X86 *RECOMP_CTX c) {
    wr32(0xae5da0u, (uint32_t)(c->r[0]));  /* 009c4e45 MOV dword ptr [0xae5da0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4e4a RET */
}
__attribute__((noinline)) void fn_009c4e50(X86 *RECOMP_CTX c) {
    {   /* 009c4e50 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4e55u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c4e50u; recomp_jump(c, 0x9c4e55u); return;
}
__attribute__((noinline)) void fn_009c4e55(X86 *RECOMP_CTX c) {
    wr32(0xae5d84u, (uint32_t)(c->r[0]));  /* 009c4e55 MOV dword ptr [0xae5d84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4e5a RET */
}
__attribute__((noinline)) void fn_009c4e60(X86 *RECOMP_CTX c) {
    {   /* 009c4e60 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4e65u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c4e60u; recomp_jump(c, 0x9c4e65u); return;
}
__attribute__((noinline)) void fn_009c4e65(X86 *RECOMP_CTX c) {
    wr32(0xae5d9cu, (uint32_t)(c->r[0]));  /* 009c4e65 MOV dword ptr [0xae5d9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4e6a RET */
}
__attribute__((noinline)) void fn_009c4e70(X86 *RECOMP_CTX c) {
    {   /* 009c4e70 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4e75u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c4e70u; recomp_jump(c, 0x9c4e75u); return;
}
__attribute__((noinline)) void fn_009c4e75(X86 *RECOMP_CTX c) {
    wr32(0xae5dc4u, (uint32_t)(c->r[0]));  /* 009c4e75 MOV dword ptr [0xae5dc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4e7a RET */
}
__attribute__((noinline)) void fn_009c4e80(X86 *RECOMP_CTX c) {
    {   /* 009c4e80 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4e85u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c4e80u; recomp_jump(c, 0x9c4e85u); return;
}
__attribute__((noinline)) void fn_009c4e85(X86 *RECOMP_CTX c) {
    wr32(0xae5da8u, (uint32_t)(c->r[0]));  /* 009c4e85 MOV dword ptr [0xae5da8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4e8a RET */
}
__attribute__((noinline)) void fn_009c4e90(X86 *RECOMP_CTX c) {
    {   /* 009c4e90 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4e95u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c4e90u; recomp_jump(c, 0x9c4e95u); return;
}
__attribute__((noinline)) void fn_009c4e95(X86 *RECOMP_CTX c) {
    wr32(0xae5d78u, (uint32_t)(c->r[0]));  /* 009c4e95 MOV dword ptr [0xae5d78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4e9a RET */
}
__attribute__((noinline)) void fn_009c4ea0(X86 *RECOMP_CTX c) {
    {   /* 009c4ea0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4ea5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c4ea0u; recomp_jump(c, 0x9c4ea5u); return;
}
__attribute__((noinline)) void fn_009c4ea5(X86 *RECOMP_CTX c) {
    wr32(0xae5dd0u, (uint32_t)(c->r[0]));  /* 009c4ea5 MOV dword ptr [0xae5dd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4eaa RET */
}
__attribute__((noinline)) void fn_009c4eb0(X86 *RECOMP_CTX c) {
    {   /* 009c4eb0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4eb5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c4eb0u; recomp_jump(c, 0x9c4eb5u); return;
}
__attribute__((noinline)) void fn_009c4eb5(X86 *RECOMP_CTX c) {
    wr32(0xae5d8cu, (uint32_t)(c->r[0]));  /* 009c4eb5 MOV dword ptr [0xae5d8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4eba RET */
}
__attribute__((noinline)) void fn_009c4ec0(X86 *RECOMP_CTX c) {
    {   /* 009c4ec0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4ec5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c4ec0u; recomp_jump(c, 0x9c4ec5u); return;
}
__attribute__((noinline)) void fn_009c4ec5(X86 *RECOMP_CTX c) {
    wr32(0xae5d94u, (uint32_t)(c->r[0]));  /* 009c4ec5 MOV dword ptr [0xae5d94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4eca RET */
}
__attribute__((noinline)) void fn_009c4ed0(X86 *RECOMP_CTX c) {
    {   /* 009c4ed0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4ed5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c4ed0u; recomp_jump(c, 0x9c4ed5u); return;
}
__attribute__((noinline)) void fn_009c4ed5(X86 *RECOMP_CTX c) {
    wr32(0xae5dd4u, (uint32_t)(c->r[0]));  /* 009c4ed5 MOV dword ptr [0xae5dd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4eda RET */
}
__attribute__((noinline)) void fn_009c4ee0(X86 *RECOMP_CTX c) {
    {   /* 009c4ee0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4ee5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c4ee0u; recomp_jump(c, 0x9c4ee5u); return;
}
__attribute__((noinline)) void fn_009c4ee5(X86 *RECOMP_CTX c) {
    wr32(0xae5dbcu, (uint32_t)(c->r[0]));  /* 009c4ee5 MOV dword ptr [0xae5dbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4eea RET */
}
__attribute__((noinline)) void fn_009c4ef0(X86 *RECOMP_CTX c) {
    {   /* 009c4ef0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4ef5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c4ef0u; recomp_jump(c, 0x9c4ef5u); return;
}
__attribute__((noinline)) void fn_009c4ef5(X86 *RECOMP_CTX c) {
    wr32(0xae5d90u, (uint32_t)(c->r[0]));  /* 009c4ef5 MOV dword ptr [0xae5d90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4efa RET */
}
__attribute__((noinline)) void fn_009c4f00(X86 *RECOMP_CTX c) {
    {   /* 009c4f00 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4f05u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c4f00u; recomp_jump(c, 0x9c4f05u); return;
}
__attribute__((noinline)) void fn_009c4f05(X86 *RECOMP_CTX c) {
    wr32(0xae5dccu, (uint32_t)(c->r[0]));  /* 009c4f05 MOV dword ptr [0xae5dcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4f0a RET */
}
__attribute__((noinline)) void fn_009c4f10(X86 *RECOMP_CTX c) {
    {   /* 009c4f10 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4f15u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c4f10u; recomp_jump(c, 0x9c4f15u); return;
}
__attribute__((noinline)) void fn_009c4f15(X86 *RECOMP_CTX c) {
    wr32(0xae5d88u, (uint32_t)(c->r[0]));  /* 009c4f15 MOV dword ptr [0xae5d88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4f1a RET */
}
__attribute__((noinline)) void fn_009c4f20(X86 *RECOMP_CTX c) {
    {   /* 009c4f20 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4f25u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c4f20u; recomp_jump(c, 0x9c4f25u); return;
}
__attribute__((noinline)) void fn_009c4f25(X86 *RECOMP_CTX c) {
    wr32(0xae5da4u, (uint32_t)(c->r[0]));  /* 009c4f25 MOV dword ptr [0xae5da4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4f2a RET */
}
__attribute__((noinline)) void fn_009c4f30(X86 *RECOMP_CTX c) {
    {   /* 009c4f30 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4f35u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c4f30u; recomp_jump(c, 0x9c4f35u); return;
}
__attribute__((noinline)) void fn_009c4f35(X86 *RECOMP_CTX c) {
    wr32(0xae5db4u, (uint32_t)(c->r[0]));  /* 009c4f35 MOV dword ptr [0xae5db4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4f3a RET */
}
__attribute__((noinline)) void fn_009c4f40(X86 *RECOMP_CTX c) {
    {   /* 009c4f40 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4f45u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c4f40u; recomp_jump(c, 0x9c4f45u); return;
}
__attribute__((noinline)) void fn_009c4f45(X86 *RECOMP_CTX c) {
    wr32(0xae5db0u, (uint32_t)(c->r[0]));  /* 009c4f45 MOV dword ptr [0xae5db0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4f4a RET */
}
__attribute__((noinline)) void fn_009c4f50(X86 *RECOMP_CTX c) {
    {   /* 009c4f50 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4f55u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c4f50u; recomp_jump(c, 0x9c4f55u); return;
}
__attribute__((noinline)) void fn_009c4f55(X86 *RECOMP_CTX c) {
    wr32(0xae5db8u, (uint32_t)(c->r[0]));  /* 009c4f55 MOV dword ptr [0xae5db8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4f5a RET */
}
__attribute__((noinline)) void fn_009c4f60(X86 *RECOMP_CTX c) {
    {   /* 009c4f60 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4f65u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c4f60u; recomp_jump(c, 0x9c4f65u); return;
}
__attribute__((noinline)) void fn_009c4f65(X86 *RECOMP_CTX c) {
    wr32(0xae5dacu, (uint32_t)(c->r[0]));  /* 009c4f65 MOV dword ptr [0xae5dac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4f6a RET */
}
__attribute__((noinline)) void fn_009c4f70(X86 *RECOMP_CTX c) {
    {   /* 009c4f70 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4f75u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c4f70u; recomp_jump(c, 0x9c4f75u); return;
}
__attribute__((noinline)) void fn_009c4f75(X86 *RECOMP_CTX c) {
    wr32(0xae5d98u, (uint32_t)(c->r[0]));  /* 009c4f75 MOV dword ptr [0xae5d98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4f7a RET */
}
__attribute__((noinline)) void fn_009c4f80(X86 *RECOMP_CTX c) {
    {   /* 009c4f80 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4f85u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c4f80u; recomp_jump(c, 0x9c4f85u); return;
}
__attribute__((noinline)) void fn_009c4f85(X86 *RECOMP_CTX c) {
    wr32(0xae5dc0u, (uint32_t)(c->r[0]));  /* 009c4f85 MOV dword ptr [0xae5dc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4f8a RET */
}
__attribute__((noinline)) void fn_009c4f90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5dc8u;  /* 009c4f90 MOV ECX,0xae5dc8 */
    c->eip = 0x9c4f95u; recomp_jump(c, 0x6f0c20u); return;  /* 009c4f95 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c4fa0(X86 *RECOMP_CTX c) {
    {   /* 009c4fa0 PUSH 0xae5d18 */
        uint32_t v_ = 0xae5d18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c4fa5 PUSH 0xa32e34 */
        uint32_t v_ = 0xa32e34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae5d7cu;  /* 009c4faa MOV ECX,0xae5d7c */
    {   /* 009c4faf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4fb4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c4fafu; recomp_jump(c, 0x9c4fb4u); return;
}
__attribute__((noinline)) void fn_009c4fb4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4fb4 RET */
}
__attribute__((noinline)) void fn_009c4fc0(X86 *RECOMP_CTX c) {
    {   /* 009c4fc0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4fc5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c4fc0u; recomp_jump(c, 0x9c4fc5u); return;
}
__attribute__((noinline)) void fn_009c4fc5(X86 *RECOMP_CTX c) {
    wr32(0xae5e00u, (uint32_t)(c->r[0]));  /* 009c4fc5 MOV dword ptr [0xae5e00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4fca RET */
}
__attribute__((noinline)) void fn_009c4fd0(X86 *RECOMP_CTX c) {
    {   /* 009c4fd0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4fd5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c4fd0u; recomp_jump(c, 0x9c4fd5u); return;
}
__attribute__((noinline)) void fn_009c4fd5(X86 *RECOMP_CTX c) {
    wr32(0xae5de4u, (uint32_t)(c->r[0]));  /* 009c4fd5 MOV dword ptr [0xae5de4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4fda RET */
}
__attribute__((noinline)) void fn_009c4fe0(X86 *RECOMP_CTX c) {
    {   /* 009c4fe0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4fe5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c4fe0u; recomp_jump(c, 0x9c4fe5u); return;
}
__attribute__((noinline)) void fn_009c4fe5(X86 *RECOMP_CTX c) {
    wr32(0xae5dfcu, (uint32_t)(c->r[0]));  /* 009c4fe5 MOV dword ptr [0xae5dfc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4fea RET */
}
__attribute__((noinline)) void fn_009c4ff0(X86 *RECOMP_CTX c) {
    {   /* 009c4ff0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c4ff5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c4ff0u; recomp_jump(c, 0x9c4ff5u); return;
}
__attribute__((noinline)) void fn_009c4ff5(X86 *RECOMP_CTX c) {
    wr32(0xae5e24u, (uint32_t)(c->r[0]));  /* 009c4ff5 MOV dword ptr [0xae5e24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c4ffa RET */
}
__attribute__((noinline)) void fn_009c5000(X86 *RECOMP_CTX c) {
    {   /* 009c5000 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5005u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c5000u; recomp_jump(c, 0x9c5005u); return;
}
__attribute__((noinline)) void fn_009c5005(X86 *RECOMP_CTX c) {
    wr32(0xae5e08u, (uint32_t)(c->r[0]));  /* 009c5005 MOV dword ptr [0xae5e08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c500a RET */
}
__attribute__((noinline)) void fn_009c5010(X86 *RECOMP_CTX c) {
    {   /* 009c5010 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5015u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c5010u; recomp_jump(c, 0x9c5015u); return;
}
__attribute__((noinline)) void fn_009c5015(X86 *RECOMP_CTX c) {
    wr32(0xae5de0u, (uint32_t)(c->r[0]));  /* 009c5015 MOV dword ptr [0xae5de0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c501a RET */
}
__attribute__((noinline)) void fn_009c5020(X86 *RECOMP_CTX c) {
    {   /* 009c5020 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5025u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c5020u; recomp_jump(c, 0x9c5025u); return;
}
__attribute__((noinline)) void fn_009c5025(X86 *RECOMP_CTX c) {
    wr32(0xae5e30u, (uint32_t)(c->r[0]));  /* 009c5025 MOV dword ptr [0xae5e30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c502a RET */
}
__attribute__((noinline)) void fn_009c5030(X86 *RECOMP_CTX c) {
    {   /* 009c5030 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5035u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c5030u; recomp_jump(c, 0x9c5035u); return;
}
__attribute__((noinline)) void fn_009c5035(X86 *RECOMP_CTX c) {
    wr32(0xae5decu, (uint32_t)(c->r[0]));  /* 009c5035 MOV dword ptr [0xae5dec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c503a RET */
}
__attribute__((noinline)) void fn_009c5040(X86 *RECOMP_CTX c) {
    {   /* 009c5040 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5045u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c5040u; recomp_jump(c, 0x9c5045u); return;
}
__attribute__((noinline)) void fn_009c5045(X86 *RECOMP_CTX c) {
    wr32(0xae5df4u, (uint32_t)(c->r[0]));  /* 009c5045 MOV dword ptr [0xae5df4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c504a RET */
}
__attribute__((noinline)) void fn_009c5050(X86 *RECOMP_CTX c) {
    {   /* 009c5050 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5055u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c5050u; recomp_jump(c, 0x9c5055u); return;
}
__attribute__((noinline)) void fn_009c5055(X86 *RECOMP_CTX c) {
    wr32(0xae5e34u, (uint32_t)(c->r[0]));  /* 009c5055 MOV dword ptr [0xae5e34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c505a RET */
}
__attribute__((noinline)) void fn_009c5060(X86 *RECOMP_CTX c) {
    {   /* 009c5060 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5065u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c5060u; recomp_jump(c, 0x9c5065u); return;
}
__attribute__((noinline)) void fn_009c5065(X86 *RECOMP_CTX c) {
    wr32(0xae5e1cu, (uint32_t)(c->r[0]));  /* 009c5065 MOV dword ptr [0xae5e1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c506a RET */
}
__attribute__((noinline)) void fn_009c5070(X86 *RECOMP_CTX c) {
    {   /* 009c5070 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5075u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c5070u; recomp_jump(c, 0x9c5075u); return;
}
__attribute__((noinline)) void fn_009c5075(X86 *RECOMP_CTX c) {
    wr32(0xae5df0u, (uint32_t)(c->r[0]));  /* 009c5075 MOV dword ptr [0xae5df0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c507a RET */
}
__attribute__((noinline)) void fn_009c5080(X86 *RECOMP_CTX c) {
    {   /* 009c5080 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5085u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c5080u; recomp_jump(c, 0x9c5085u); return;
}
__attribute__((noinline)) void fn_009c5085(X86 *RECOMP_CTX c) {
    wr32(0xae5e2cu, (uint32_t)(c->r[0]));  /* 009c5085 MOV dword ptr [0xae5e2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c508a RET */
}
__attribute__((noinline)) void fn_009c5090(X86 *RECOMP_CTX c) {
    {   /* 009c5090 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5095u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c5090u; recomp_jump(c, 0x9c5095u); return;
}
__attribute__((noinline)) void fn_009c5095(X86 *RECOMP_CTX c) {
    wr32(0xae5de8u, (uint32_t)(c->r[0]));  /* 009c5095 MOV dword ptr [0xae5de8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c509a RET */
}
__attribute__((noinline)) void fn_009c50a0(X86 *RECOMP_CTX c) {
    {   /* 009c50a0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c50a5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c50a0u; recomp_jump(c, 0x9c50a5u); return;
}
__attribute__((noinline)) void fn_009c50a5(X86 *RECOMP_CTX c) {
    wr32(0xae5e04u, (uint32_t)(c->r[0]));  /* 009c50a5 MOV dword ptr [0xae5e04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c50aa RET */
}
__attribute__((noinline)) void fn_009c50b0(X86 *RECOMP_CTX c) {
    {   /* 009c50b0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c50b5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c50b0u; recomp_jump(c, 0x9c50b5u); return;
}
__attribute__((noinline)) void fn_009c50b5(X86 *RECOMP_CTX c) {
    wr32(0xae5e14u, (uint32_t)(c->r[0]));  /* 009c50b5 MOV dword ptr [0xae5e14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c50ba RET */
}
__attribute__((noinline)) void fn_009c50c0(X86 *RECOMP_CTX c) {
    {   /* 009c50c0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c50c5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c50c0u; recomp_jump(c, 0x9c50c5u); return;
}
__attribute__((noinline)) void fn_009c50c5(X86 *RECOMP_CTX c) {
    wr32(0xae5e10u, (uint32_t)(c->r[0]));  /* 009c50c5 MOV dword ptr [0xae5e10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c50ca RET */
}
__attribute__((noinline)) void fn_009c50d0(X86 *RECOMP_CTX c) {
    {   /* 009c50d0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c50d5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c50d0u; recomp_jump(c, 0x9c50d5u); return;
}
__attribute__((noinline)) void fn_009c50d5(X86 *RECOMP_CTX c) {
    wr32(0xae5e18u, (uint32_t)(c->r[0]));  /* 009c50d5 MOV dword ptr [0xae5e18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c50da RET */
}
__attribute__((noinline)) void fn_009c50e0(X86 *RECOMP_CTX c) {
    {   /* 009c50e0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c50e5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c50e0u; recomp_jump(c, 0x9c50e5u); return;
}
__attribute__((noinline)) void fn_009c50e5(X86 *RECOMP_CTX c) {
    wr32(0xae5e0cu, (uint32_t)(c->r[0]));  /* 009c50e5 MOV dword ptr [0xae5e0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c50ea RET */
}
__attribute__((noinline)) void fn_009c50f0(X86 *RECOMP_CTX c) {
    {   /* 009c50f0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c50f5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c50f0u; recomp_jump(c, 0x9c50f5u); return;
}
__attribute__((noinline)) void fn_009c50f5(X86 *RECOMP_CTX c) {
    wr32(0xae5df8u, (uint32_t)(c->r[0]));  /* 009c50f5 MOV dword ptr [0xae5df8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c50fa RET */
}
__attribute__((noinline)) void fn_009c5100(X86 *RECOMP_CTX c) {
    {   /* 009c5100 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5105u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c5100u; recomp_jump(c, 0x9c5105u); return;
}
__attribute__((noinline)) void fn_009c5105(X86 *RECOMP_CTX c) {
    wr32(0xae5e20u, (uint32_t)(c->r[0]));  /* 009c5105 MOV dword ptr [0xae5e20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c510a RET */
}
__attribute__((noinline)) void fn_009c5110(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5e28u;  /* 009c5110 MOV ECX,0xae5e28 */
    c->eip = 0x9c5115u; recomp_jump(c, 0x6f0c20u); return;  /* 009c5115 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c5120(X86 *RECOMP_CTX c) {
    {   /* 009c5120 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5125u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c5120u; recomp_jump(c, 0x9c5125u); return;
}
__attribute__((noinline)) void fn_009c5125(X86 *RECOMP_CTX c) {
    wr32(0xae5e60u, (uint32_t)(c->r[0]));  /* 009c5125 MOV dword ptr [0xae5e60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c512a RET */
}
__attribute__((noinline)) void fn_009c5130(X86 *RECOMP_CTX c) {
    {   /* 009c5130 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5135u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c5130u; recomp_jump(c, 0x9c5135u); return;
}
__attribute__((noinline)) void fn_009c5135(X86 *RECOMP_CTX c) {
    wr32(0xae5e44u, (uint32_t)(c->r[0]));  /* 009c5135 MOV dword ptr [0xae5e44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c513a RET */
}
__attribute__((noinline)) void fn_009c5140(X86 *RECOMP_CTX c) {
    {   /* 009c5140 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5145u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c5140u; recomp_jump(c, 0x9c5145u); return;
}
__attribute__((noinline)) void fn_009c5145(X86 *RECOMP_CTX c) {
    wr32(0xae5e5cu, (uint32_t)(c->r[0]));  /* 009c5145 MOV dword ptr [0xae5e5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c514a RET */
}
__attribute__((noinline)) void fn_009c5150(X86 *RECOMP_CTX c) {
    {   /* 009c5150 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5155u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c5150u; recomp_jump(c, 0x9c5155u); return;
}
__attribute__((noinline)) void fn_009c5155(X86 *RECOMP_CTX c) {
    wr32(0xae5e84u, (uint32_t)(c->r[0]));  /* 009c5155 MOV dword ptr [0xae5e84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c515a RET */
}
__attribute__((noinline)) void fn_009c5160(X86 *RECOMP_CTX c) {
    {   /* 009c5160 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5165u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c5160u; recomp_jump(c, 0x9c5165u); return;
}
__attribute__((noinline)) void fn_009c5165(X86 *RECOMP_CTX c) {
    wr32(0xae5e68u, (uint32_t)(c->r[0]));  /* 009c5165 MOV dword ptr [0xae5e68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c516a RET */
}
__attribute__((noinline)) void fn_009c5170(X86 *RECOMP_CTX c) {
    {   /* 009c5170 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5175u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c5170u; recomp_jump(c, 0x9c5175u); return;
}
__attribute__((noinline)) void fn_009c5175(X86 *RECOMP_CTX c) {
    wr32(0xae5e40u, (uint32_t)(c->r[0]));  /* 009c5175 MOV dword ptr [0xae5e40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c517a RET */
}
__attribute__((noinline)) void fn_009c5180(X86 *RECOMP_CTX c) {
    {   /* 009c5180 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5185u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c5180u; recomp_jump(c, 0x9c5185u); return;
}
__attribute__((noinline)) void fn_009c5185(X86 *RECOMP_CTX c) {
    wr32(0xae5e90u, (uint32_t)(c->r[0]));  /* 009c5185 MOV dword ptr [0xae5e90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c518a RET */
}
__attribute__((noinline)) void fn_009c5190(X86 *RECOMP_CTX c) {
    {   /* 009c5190 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5195u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c5190u; recomp_jump(c, 0x9c5195u); return;
}
__attribute__((noinline)) void fn_009c5195(X86 *RECOMP_CTX c) {
    wr32(0xae5e4cu, (uint32_t)(c->r[0]));  /* 009c5195 MOV dword ptr [0xae5e4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c519a RET */
}
__attribute__((noinline)) void fn_009c51a0(X86 *RECOMP_CTX c) {
    {   /* 009c51a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c51a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c51a0u; recomp_jump(c, 0x9c51a5u); return;
}
__attribute__((noinline)) void fn_009c51a5(X86 *RECOMP_CTX c) {
    wr32(0xae5e54u, (uint32_t)(c->r[0]));  /* 009c51a5 MOV dword ptr [0xae5e54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c51aa RET */
}
__attribute__((noinline)) void fn_009c51b0(X86 *RECOMP_CTX c) {
    {   /* 009c51b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c51b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c51b0u; recomp_jump(c, 0x9c51b5u); return;
}
__attribute__((noinline)) void fn_009c51b5(X86 *RECOMP_CTX c) {
    wr32(0xae5e94u, (uint32_t)(c->r[0]));  /* 009c51b5 MOV dword ptr [0xae5e94],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c51ba RET */
}
__attribute__((noinline)) void fn_009c51c0(X86 *RECOMP_CTX c) {
    {   /* 009c51c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c51c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c51c0u; recomp_jump(c, 0x9c51c5u); return;
}
__attribute__((noinline)) void fn_009c51c5(X86 *RECOMP_CTX c) {
    wr32(0xae5e7cu, (uint32_t)(c->r[0]));  /* 009c51c5 MOV dword ptr [0xae5e7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c51ca RET */
}
__attribute__((noinline)) void fn_009c51d0(X86 *RECOMP_CTX c) {
    {   /* 009c51d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c51d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c51d0u; recomp_jump(c, 0x9c51d5u); return;
}
__attribute__((noinline)) void fn_009c51d5(X86 *RECOMP_CTX c) {
    wr32(0xae5e50u, (uint32_t)(c->r[0]));  /* 009c51d5 MOV dword ptr [0xae5e50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c51da RET */
}
__attribute__((noinline)) void fn_009c51e0(X86 *RECOMP_CTX c) {
    {   /* 009c51e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c51e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c51e0u; recomp_jump(c, 0x9c51e5u); return;
}
__attribute__((noinline)) void fn_009c51e5(X86 *RECOMP_CTX c) {
    wr32(0xae5e8cu, (uint32_t)(c->r[0]));  /* 009c51e5 MOV dword ptr [0xae5e8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c51ea RET */
}
__attribute__((noinline)) void fn_009c51f0(X86 *RECOMP_CTX c) {
    {   /* 009c51f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c51f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c51f0u; recomp_jump(c, 0x9c51f5u); return;
}
__attribute__((noinline)) void fn_009c51f5(X86 *RECOMP_CTX c) {
    wr32(0xae5e48u, (uint32_t)(c->r[0]));  /* 009c51f5 MOV dword ptr [0xae5e48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c51fa RET */
}
__attribute__((noinline)) void fn_009c5200(X86 *RECOMP_CTX c) {
    {   /* 009c5200 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5205u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c5200u; recomp_jump(c, 0x9c5205u); return;
}
__attribute__((noinline)) void fn_009c5205(X86 *RECOMP_CTX c) {
    wr32(0xae5e64u, (uint32_t)(c->r[0]));  /* 009c5205 MOV dword ptr [0xae5e64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c520a RET */
}
__attribute__((noinline)) void fn_009c5210(X86 *RECOMP_CTX c) {
    {   /* 009c5210 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5215u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c5210u; recomp_jump(c, 0x9c5215u); return;
}
__attribute__((noinline)) void fn_009c5215(X86 *RECOMP_CTX c) {
    wr32(0xae5e74u, (uint32_t)(c->r[0]));  /* 009c5215 MOV dword ptr [0xae5e74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c521a RET */
}
__attribute__((noinline)) void fn_009c5220(X86 *RECOMP_CTX c) {
    {   /* 009c5220 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5225u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c5220u; recomp_jump(c, 0x9c5225u); return;
}
__attribute__((noinline)) void fn_009c5225(X86 *RECOMP_CTX c) {
    wr32(0xae5e70u, (uint32_t)(c->r[0]));  /* 009c5225 MOV dword ptr [0xae5e70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c522a RET */
}
__attribute__((noinline)) void fn_009c5230(X86 *RECOMP_CTX c) {
    {   /* 009c5230 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5235u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c5230u; recomp_jump(c, 0x9c5235u); return;
}
__attribute__((noinline)) void fn_009c5235(X86 *RECOMP_CTX c) {
    wr32(0xae5e78u, (uint32_t)(c->r[0]));  /* 009c5235 MOV dword ptr [0xae5e78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c523a RET */
}
__attribute__((noinline)) void fn_009c5240(X86 *RECOMP_CTX c) {
    {   /* 009c5240 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5245u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c5240u; recomp_jump(c, 0x9c5245u); return;
}
__attribute__((noinline)) void fn_009c5245(X86 *RECOMP_CTX c) {
    wr32(0xae5e6cu, (uint32_t)(c->r[0]));  /* 009c5245 MOV dword ptr [0xae5e6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c524a RET */
}
__attribute__((noinline)) void fn_009c5250(X86 *RECOMP_CTX c) {
    {   /* 009c5250 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5255u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c5250u; recomp_jump(c, 0x9c5255u); return;
}
__attribute__((noinline)) void fn_009c5255(X86 *RECOMP_CTX c) {
    wr32(0xae5e58u, (uint32_t)(c->r[0]));  /* 009c5255 MOV dword ptr [0xae5e58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c525a RET */
}
__attribute__((noinline)) void fn_009c5260(X86 *RECOMP_CTX c) {
    {   /* 009c5260 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5265u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c5260u; recomp_jump(c, 0x9c5265u); return;
}
__attribute__((noinline)) void fn_009c5265(X86 *RECOMP_CTX c) {
    wr32(0xae5e80u, (uint32_t)(c->r[0]));  /* 009c5265 MOV dword ptr [0xae5e80],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c526a RET */
}
__attribute__((noinline)) void fn_009c5270(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5e88u;  /* 009c5270 MOV ECX,0xae5e88 */
    c->eip = 0x9c5275u; recomp_jump(c, 0x6f0c20u); return;  /* 009c5275 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c5280(X86 *RECOMP_CTX c) {
    {   /* 009c5280 PUSH 0xae5d18 */
        uint32_t v_ = 0xae5d18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c5285 PUSH 0xa33168 */
        uint32_t v_ = 0xa33168u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae5e38u;  /* 009c528a MOV ECX,0xae5e38 */
    {   /* 009c528f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5294u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c528fu; recomp_jump(c, 0x9c5294u); return;
}
__attribute__((noinline)) void fn_009c5294(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5294 RET */
}
__attribute__((noinline)) void fn_009c52a0(X86 *RECOMP_CTX c) {
    {   /* 009c52a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c52a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c52a0u; recomp_jump(c, 0x9c52a5u); return;
}
__attribute__((noinline)) void fn_009c52a5(X86 *RECOMP_CTX c) {
    wr32(0xae5eb8u, (uint32_t)(c->r[0]));  /* 009c52a5 MOV dword ptr [0xae5eb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c52aa RET */
}
__attribute__((noinline)) void fn_009c52b0(X86 *RECOMP_CTX c) {
    {   /* 009c52b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c52b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c52b0u; recomp_jump(c, 0x9c52b5u); return;
}
__attribute__((noinline)) void fn_009c52b5(X86 *RECOMP_CTX c) {
    wr32(0xae5e9cu, (uint32_t)(c->r[0]));  /* 009c52b5 MOV dword ptr [0xae5e9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c52ba RET */
}
__attribute__((noinline)) void fn_009c52c0(X86 *RECOMP_CTX c) {
    {   /* 009c52c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c52c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c52c0u; recomp_jump(c, 0x9c52c5u); return;
}
__attribute__((noinline)) void fn_009c52c5(X86 *RECOMP_CTX c) {
    wr32(0xae5eb4u, (uint32_t)(c->r[0]));  /* 009c52c5 MOV dword ptr [0xae5eb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c52ca RET */
}
__attribute__((noinline)) void fn_009c52d0(X86 *RECOMP_CTX c) {
    {   /* 009c52d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c52d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c52d0u; recomp_jump(c, 0x9c52d5u); return;
}
__attribute__((noinline)) void fn_009c52d5(X86 *RECOMP_CTX c) {
    wr32(0xae5edcu, (uint32_t)(c->r[0]));  /* 009c52d5 MOV dword ptr [0xae5edc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c52da RET */
}
__attribute__((noinline)) void fn_009c52e0(X86 *RECOMP_CTX c) {
    {   /* 009c52e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c52e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c52e0u; recomp_jump(c, 0x9c52e5u); return;
}
__attribute__((noinline)) void fn_009c52e5(X86 *RECOMP_CTX c) {
    wr32(0xae5ec0u, (uint32_t)(c->r[0]));  /* 009c52e5 MOV dword ptr [0xae5ec0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c52ea RET */
}
__attribute__((noinline)) void fn_009c52f0(X86 *RECOMP_CTX c) {
    {   /* 009c52f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c52f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c52f0u; recomp_jump(c, 0x9c52f5u); return;
}
__attribute__((noinline)) void fn_009c52f5(X86 *RECOMP_CTX c) {
    wr32(0xae5e98u, (uint32_t)(c->r[0]));  /* 009c52f5 MOV dword ptr [0xae5e98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c52fa RET */
}
__attribute__((noinline)) void fn_009c5300(X86 *RECOMP_CTX c) {
    {   /* 009c5300 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5305u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c5300u; recomp_jump(c, 0x9c5305u); return;
}
__attribute__((noinline)) void fn_009c5305(X86 *RECOMP_CTX c) {
    wr32(0xae5ee8u, (uint32_t)(c->r[0]));  /* 009c5305 MOV dword ptr [0xae5ee8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c530a RET */
}
__attribute__((noinline)) void fn_009c5310(X86 *RECOMP_CTX c) {
    {   /* 009c5310 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5315u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c5310u; recomp_jump(c, 0x9c5315u); return;
}
__attribute__((noinline)) void fn_009c5315(X86 *RECOMP_CTX c) {
    wr32(0xae5ea4u, (uint32_t)(c->r[0]));  /* 009c5315 MOV dword ptr [0xae5ea4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c531a RET */
}
__attribute__((noinline)) void fn_009c5320(X86 *RECOMP_CTX c) {
    {   /* 009c5320 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5325u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c5320u; recomp_jump(c, 0x9c5325u); return;
}
__attribute__((noinline)) void fn_009c5325(X86 *RECOMP_CTX c) {
    wr32(0xae5eacu, (uint32_t)(c->r[0]));  /* 009c5325 MOV dword ptr [0xae5eac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c532a RET */
}
__attribute__((noinline)) void fn_009c5330(X86 *RECOMP_CTX c) {
    {   /* 009c5330 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5335u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c5330u; recomp_jump(c, 0x9c5335u); return;
}
__attribute__((noinline)) void fn_009c5335(X86 *RECOMP_CTX c) {
    wr32(0xae5eecu, (uint32_t)(c->r[0]));  /* 009c5335 MOV dword ptr [0xae5eec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c533a RET */
}
__attribute__((noinline)) void fn_009c5340(X86 *RECOMP_CTX c) {
    {   /* 009c5340 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5345u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c5340u; recomp_jump(c, 0x9c5345u); return;
}
__attribute__((noinline)) void fn_009c5345(X86 *RECOMP_CTX c) {
    wr32(0xae5ed4u, (uint32_t)(c->r[0]));  /* 009c5345 MOV dword ptr [0xae5ed4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c534a RET */
}
__attribute__((noinline)) void fn_009c5350(X86 *RECOMP_CTX c) {
    {   /* 009c5350 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5355u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c5350u; recomp_jump(c, 0x9c5355u); return;
}
__attribute__((noinline)) void fn_009c5355(X86 *RECOMP_CTX c) {
    wr32(0xae5ea8u, (uint32_t)(c->r[0]));  /* 009c5355 MOV dword ptr [0xae5ea8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c535a RET */
}
__attribute__((noinline)) void fn_009c5360(X86 *RECOMP_CTX c) {
    {   /* 009c5360 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5365u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c5360u; recomp_jump(c, 0x9c5365u); return;
}
__attribute__((noinline)) void fn_009c5365(X86 *RECOMP_CTX c) {
    wr32(0xae5ee4u, (uint32_t)(c->r[0]));  /* 009c5365 MOV dword ptr [0xae5ee4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c536a RET */
}
__attribute__((noinline)) void fn_009c5370(X86 *RECOMP_CTX c) {
    {   /* 009c5370 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5375u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c5370u; recomp_jump(c, 0x9c5375u); return;
}
__attribute__((noinline)) void fn_009c5375(X86 *RECOMP_CTX c) {
    wr32(0xae5ea0u, (uint32_t)(c->r[0]));  /* 009c5375 MOV dword ptr [0xae5ea0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c537a RET */
}
__attribute__((noinline)) void fn_009c5380(X86 *RECOMP_CTX c) {
    {   /* 009c5380 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5385u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c5380u; recomp_jump(c, 0x9c5385u); return;
}
__attribute__((noinline)) void fn_009c5385(X86 *RECOMP_CTX c) {
    wr32(0xae5ebcu, (uint32_t)(c->r[0]));  /* 009c5385 MOV dword ptr [0xae5ebc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c538a RET */
}
__attribute__((noinline)) void fn_009c5390(X86 *RECOMP_CTX c) {
    {   /* 009c5390 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5395u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c5390u; recomp_jump(c, 0x9c5395u); return;
}
__attribute__((noinline)) void fn_009c5395(X86 *RECOMP_CTX c) {
    wr32(0xae5eccu, (uint32_t)(c->r[0]));  /* 009c5395 MOV dword ptr [0xae5ecc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c539a RET */
}
__attribute__((noinline)) void fn_009c53a0(X86 *RECOMP_CTX c) {
    {   /* 009c53a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c53a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c53a0u; recomp_jump(c, 0x9c53a5u); return;
}
__attribute__((noinline)) void fn_009c53a5(X86 *RECOMP_CTX c) {
    wr32(0xae5ec8u, (uint32_t)(c->r[0]));  /* 009c53a5 MOV dword ptr [0xae5ec8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c53aa RET */
}
__attribute__((noinline)) void fn_009c53b0(X86 *RECOMP_CTX c) {
    {   /* 009c53b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c53b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c53b0u; recomp_jump(c, 0x9c53b5u); return;
}
__attribute__((noinline)) void fn_009c53b5(X86 *RECOMP_CTX c) {
    wr32(0xae5ed0u, (uint32_t)(c->r[0]));  /* 009c53b5 MOV dword ptr [0xae5ed0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c53ba RET */
}
__attribute__((noinline)) void fn_009c53c0(X86 *RECOMP_CTX c) {
    {   /* 009c53c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c53c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c53c0u; recomp_jump(c, 0x9c53c5u); return;
}
__attribute__((noinline)) void fn_009c53c5(X86 *RECOMP_CTX c) {
    wr32(0xae5ec4u, (uint32_t)(c->r[0]));  /* 009c53c5 MOV dword ptr [0xae5ec4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c53ca RET */
}
__attribute__((noinline)) void fn_009c53d0(X86 *RECOMP_CTX c) {
    {   /* 009c53d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c53d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c53d0u; recomp_jump(c, 0x9c53d5u); return;
}
__attribute__((noinline)) void fn_009c53d5(X86 *RECOMP_CTX c) {
    wr32(0xae5eb0u, (uint32_t)(c->r[0]));  /* 009c53d5 MOV dword ptr [0xae5eb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c53da RET */
}
__attribute__((noinline)) void fn_009c53e0(X86 *RECOMP_CTX c) {
    {   /* 009c53e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c53e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c53e0u; recomp_jump(c, 0x9c53e5u); return;
}
__attribute__((noinline)) void fn_009c53e5(X86 *RECOMP_CTX c) {
    wr32(0xae5ed8u, (uint32_t)(c->r[0]));  /* 009c53e5 MOV dword ptr [0xae5ed8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c53ea RET */
}
__attribute__((noinline)) void fn_009c53f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5ee0u;  /* 009c53f0 MOV ECX,0xae5ee0 */
    c->eip = 0x9c53f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c53f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c5400(X86 *RECOMP_CTX c) {
    {   /* 009c5400 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5405u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c5400u; recomp_jump(c, 0x9c5405u); return;
}
__attribute__((noinline)) void fn_009c5405(X86 *RECOMP_CTX c) {
    wr32(0xae5f10u, (uint32_t)(c->r[0]));  /* 009c5405 MOV dword ptr [0xae5f10],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c540a RET */
}
__attribute__((noinline)) void fn_009c5410(X86 *RECOMP_CTX c) {
    {   /* 009c5410 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5415u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c5410u; recomp_jump(c, 0x9c5415u); return;
}
__attribute__((noinline)) void fn_009c5415(X86 *RECOMP_CTX c) {
    wr32(0xae5ef4u, (uint32_t)(c->r[0]));  /* 009c5415 MOV dword ptr [0xae5ef4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c541a RET */
}
__attribute__((noinline)) void fn_009c5420(X86 *RECOMP_CTX c) {
    {   /* 009c5420 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5425u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c5420u; recomp_jump(c, 0x9c5425u); return;
}
__attribute__((noinline)) void fn_009c5425(X86 *RECOMP_CTX c) {
    wr32(0xae5f0cu, (uint32_t)(c->r[0]));  /* 009c5425 MOV dword ptr [0xae5f0c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c542a RET */
}
__attribute__((noinline)) void fn_009c5430(X86 *RECOMP_CTX c) {
    {   /* 009c5430 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5435u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c5430u; recomp_jump(c, 0x9c5435u); return;
}
__attribute__((noinline)) void fn_009c5435(X86 *RECOMP_CTX c) {
    wr32(0xae5f34u, (uint32_t)(c->r[0]));  /* 009c5435 MOV dword ptr [0xae5f34],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c543a RET */
}
__attribute__((noinline)) void fn_009c5440(X86 *RECOMP_CTX c) {
    {   /* 009c5440 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5445u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c5440u; recomp_jump(c, 0x9c5445u); return;
}
__attribute__((noinline)) void fn_009c5445(X86 *RECOMP_CTX c) {
    wr32(0xae5f18u, (uint32_t)(c->r[0]));  /* 009c5445 MOV dword ptr [0xae5f18],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c544a RET */
}
__attribute__((noinline)) void fn_009c5450(X86 *RECOMP_CTX c) {
    {   /* 009c5450 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5455u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c5450u; recomp_jump(c, 0x9c5455u); return;
}
__attribute__((noinline)) void fn_009c5455(X86 *RECOMP_CTX c) {
    wr32(0xae5ef0u, (uint32_t)(c->r[0]));  /* 009c5455 MOV dword ptr [0xae5ef0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c545a RET */
}
__attribute__((noinline)) void fn_009c5460(X86 *RECOMP_CTX c) {
    {   /* 009c5460 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5465u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c5460u; recomp_jump(c, 0x9c5465u); return;
}
__attribute__((noinline)) void fn_009c5465(X86 *RECOMP_CTX c) {
    wr32(0xae5f40u, (uint32_t)(c->r[0]));  /* 009c5465 MOV dword ptr [0xae5f40],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c546a RET */
}
__attribute__((noinline)) void fn_009c5470(X86 *RECOMP_CTX c) {
    {   /* 009c5470 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5475u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c5470u; recomp_jump(c, 0x9c5475u); return;
}
__attribute__((noinline)) void fn_009c5475(X86 *RECOMP_CTX c) {
    wr32(0xae5efcu, (uint32_t)(c->r[0]));  /* 009c5475 MOV dword ptr [0xae5efc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c547a RET */
}
__attribute__((noinline)) void fn_009c5480(X86 *RECOMP_CTX c) {
    {   /* 009c5480 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5485u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c5480u; recomp_jump(c, 0x9c5485u); return;
}
__attribute__((noinline)) void fn_009c5485(X86 *RECOMP_CTX c) {
    wr32(0xae5f04u, (uint32_t)(c->r[0]));  /* 009c5485 MOV dword ptr [0xae5f04],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c548a RET */
}
__attribute__((noinline)) void fn_009c5490(X86 *RECOMP_CTX c) {
    {   /* 009c5490 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5495u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c5490u; recomp_jump(c, 0x9c5495u); return;
}
__attribute__((noinline)) void fn_009c5495(X86 *RECOMP_CTX c) {
    wr32(0xae5f44u, (uint32_t)(c->r[0]));  /* 009c5495 MOV dword ptr [0xae5f44],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c549a RET */
}
__attribute__((noinline)) void fn_009c54a0(X86 *RECOMP_CTX c) {
    {   /* 009c54a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c54a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c54a0u; recomp_jump(c, 0x9c54a5u); return;
}
__attribute__((noinline)) void fn_009c54a5(X86 *RECOMP_CTX c) {
    wr32(0xae5f2cu, (uint32_t)(c->r[0]));  /* 009c54a5 MOV dword ptr [0xae5f2c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c54aa RET */
}
__attribute__((noinline)) void fn_009c54b0(X86 *RECOMP_CTX c) {
    {   /* 009c54b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c54b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c54b0u; recomp_jump(c, 0x9c54b5u); return;
}
__attribute__((noinline)) void fn_009c54b5(X86 *RECOMP_CTX c) {
    wr32(0xae5f00u, (uint32_t)(c->r[0]));  /* 009c54b5 MOV dword ptr [0xae5f00],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c54ba RET */
}
__attribute__((noinline)) void fn_009c54c0(X86 *RECOMP_CTX c) {
    {   /* 009c54c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c54c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c54c0u; recomp_jump(c, 0x9c54c5u); return;
}
__attribute__((noinline)) void fn_009c54c5(X86 *RECOMP_CTX c) {
    wr32(0xae5f3cu, (uint32_t)(c->r[0]));  /* 009c54c5 MOV dword ptr [0xae5f3c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c54ca RET */
}
__attribute__((noinline)) void fn_009c54d0(X86 *RECOMP_CTX c) {
    {   /* 009c54d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c54d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c54d0u; recomp_jump(c, 0x9c54d5u); return;
}
__attribute__((noinline)) void fn_009c54d5(X86 *RECOMP_CTX c) {
    wr32(0xae5ef8u, (uint32_t)(c->r[0]));  /* 009c54d5 MOV dword ptr [0xae5ef8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c54da RET */
}
__attribute__((noinline)) void fn_009c54e0(X86 *RECOMP_CTX c) {
    {   /* 009c54e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c54e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c54e0u; recomp_jump(c, 0x9c54e5u); return;
}
__attribute__((noinline)) void fn_009c54e5(X86 *RECOMP_CTX c) {
    wr32(0xae5f14u, (uint32_t)(c->r[0]));  /* 009c54e5 MOV dword ptr [0xae5f14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c54ea RET */
}
__attribute__((noinline)) void fn_009c54f0(X86 *RECOMP_CTX c) {
    {   /* 009c54f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c54f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c54f0u; recomp_jump(c, 0x9c54f5u); return;
}
__attribute__((noinline)) void fn_009c54f5(X86 *RECOMP_CTX c) {
    wr32(0xae5f24u, (uint32_t)(c->r[0]));  /* 009c54f5 MOV dword ptr [0xae5f24],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c54fa RET */
}
__attribute__((noinline)) void fn_009c5500(X86 *RECOMP_CTX c) {
    {   /* 009c5500 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5505u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c5500u; recomp_jump(c, 0x9c5505u); return;
}
__attribute__((noinline)) void fn_009c5505(X86 *RECOMP_CTX c) {
    wr32(0xae5f20u, (uint32_t)(c->r[0]));  /* 009c5505 MOV dword ptr [0xae5f20],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c550a RET */
}
__attribute__((noinline)) void fn_009c5510(X86 *RECOMP_CTX c) {
    {   /* 009c5510 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5515u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c5510u; recomp_jump(c, 0x9c5515u); return;
}
__attribute__((noinline)) void fn_009c5515(X86 *RECOMP_CTX c) {
    wr32(0xae5f28u, (uint32_t)(c->r[0]));  /* 009c5515 MOV dword ptr [0xae5f28],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c551a RET */
}
__attribute__((noinline)) void fn_009c5520(X86 *RECOMP_CTX c) {
    {   /* 009c5520 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5525u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c5520u; recomp_jump(c, 0x9c5525u); return;
}
__attribute__((noinline)) void fn_009c5525(X86 *RECOMP_CTX c) {
    wr32(0xae5f1cu, (uint32_t)(c->r[0]));  /* 009c5525 MOV dword ptr [0xae5f1c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c552a RET */
}
__attribute__((noinline)) void fn_009c5530(X86 *RECOMP_CTX c) {
    {   /* 009c5530 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5535u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c5530u; recomp_jump(c, 0x9c5535u); return;
}
__attribute__((noinline)) void fn_009c5535(X86 *RECOMP_CTX c) {
    wr32(0xae5f08u, (uint32_t)(c->r[0]));  /* 009c5535 MOV dword ptr [0xae5f08],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c553a RET */
}
__attribute__((noinline)) void fn_009c5540(X86 *RECOMP_CTX c) {
    {   /* 009c5540 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5545u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c5540u; recomp_jump(c, 0x9c5545u); return;
}
__attribute__((noinline)) void fn_009c5545(X86 *RECOMP_CTX c) {
    wr32(0xae5f30u, (uint32_t)(c->r[0]));  /* 009c5545 MOV dword ptr [0xae5f30],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c554a RET */
}
__attribute__((noinline)) void fn_009c5550(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5f38u;  /* 009c5550 MOV ECX,0xae5f38 */
    c->eip = 0x9c5555u; recomp_jump(c, 0x6f0c20u); return;  /* 009c5555 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c5560(X86 *RECOMP_CTX c) {
    {   /* 009c5560 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5565u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c5560u; recomp_jump(c, 0x9c5565u); return;
}
__attribute__((noinline)) void fn_009c5565(X86 *RECOMP_CTX c) {
    wr32(0xae5f68u, (uint32_t)(c->r[0]));  /* 009c5565 MOV dword ptr [0xae5f68],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c556a RET */
}
__attribute__((noinline)) void fn_009c5570(X86 *RECOMP_CTX c) {
    {   /* 009c5570 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5575u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c5570u; recomp_jump(c, 0x9c5575u); return;
}
__attribute__((noinline)) void fn_009c5575(X86 *RECOMP_CTX c) {
    wr32(0xae5f4cu, (uint32_t)(c->r[0]));  /* 009c5575 MOV dword ptr [0xae5f4c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c557a RET */
}
__attribute__((noinline)) void fn_009c5580(X86 *RECOMP_CTX c) {
    {   /* 009c5580 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5585u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c5580u; recomp_jump(c, 0x9c5585u); return;
}
__attribute__((noinline)) void fn_009c5585(X86 *RECOMP_CTX c) {
    wr32(0xae5f64u, (uint32_t)(c->r[0]));  /* 009c5585 MOV dword ptr [0xae5f64],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c558a RET */
}
__attribute__((noinline)) void fn_009c5590(X86 *RECOMP_CTX c) {
    {   /* 009c5590 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5595u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c5590u; recomp_jump(c, 0x9c5595u); return;
}
__attribute__((noinline)) void fn_009c5595(X86 *RECOMP_CTX c) {
    wr32(0xae5f90u, (uint32_t)(c->r[0]));  /* 009c5595 MOV dword ptr [0xae5f90],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c559a RET */
}
__attribute__((noinline)) void fn_009c55a0(X86 *RECOMP_CTX c) {
    {   /* 009c55a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c55a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c55a0u; recomp_jump(c, 0x9c55a5u); return;
}
__attribute__((noinline)) void fn_009c55a5(X86 *RECOMP_CTX c) {
    wr32(0xae5f70u, (uint32_t)(c->r[0]));  /* 009c55a5 MOV dword ptr [0xae5f70],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c55aa RET */
}
__attribute__((noinline)) void fn_009c55b0(X86 *RECOMP_CTX c) {
    {   /* 009c55b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c55b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c55b0u; recomp_jump(c, 0x9c55b5u); return;
}
__attribute__((noinline)) void fn_009c55b5(X86 *RECOMP_CTX c) {
    wr32(0xae5f48u, (uint32_t)(c->r[0]));  /* 009c55b5 MOV dword ptr [0xae5f48],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c55ba RET */
}
__attribute__((noinline)) void fn_009c55c0(X86 *RECOMP_CTX c) {
    {   /* 009c55c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c55c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c55c0u; recomp_jump(c, 0x9c55c5u); return;
}
__attribute__((noinline)) void fn_009c55c5(X86 *RECOMP_CTX c) {
    wr32(0xae5f9cu, (uint32_t)(c->r[0]));  /* 009c55c5 MOV dword ptr [0xae5f9c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c55ca RET */
}
__attribute__((noinline)) void fn_009c55d0(X86 *RECOMP_CTX c) {
    {   /* 009c55d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c55d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c55d0u; recomp_jump(c, 0x9c55d5u); return;
}
__attribute__((noinline)) void fn_009c55d5(X86 *RECOMP_CTX c) {
    wr32(0xae5f54u, (uint32_t)(c->r[0]));  /* 009c55d5 MOV dword ptr [0xae5f54],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c55da RET */
}
__attribute__((noinline)) void fn_009c55e0(X86 *RECOMP_CTX c) {
    {   /* 009c55e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c55e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c55e0u; recomp_jump(c, 0x9c55e5u); return;
}
__attribute__((noinline)) void fn_009c55e5(X86 *RECOMP_CTX c) {
    wr32(0xae5f5cu, (uint32_t)(c->r[0]));  /* 009c55e5 MOV dword ptr [0xae5f5c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c55ea RET */
}
__attribute__((noinline)) void fn_009c55f0(X86 *RECOMP_CTX c) {
    {   /* 009c55f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c55f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c55f0u; recomp_jump(c, 0x9c55f5u); return;
}
__attribute__((noinline)) void fn_009c55f5(X86 *RECOMP_CTX c) {
    wr32(0xae5fa0u, (uint32_t)(c->r[0]));  /* 009c55f5 MOV dword ptr [0xae5fa0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c55fa RET */
}
__attribute__((noinline)) void fn_009c5600(X86 *RECOMP_CTX c) {
    {   /* 009c5600 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5605u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c5600u; recomp_jump(c, 0x9c5605u); return;
}
__attribute__((noinline)) void fn_009c5605(X86 *RECOMP_CTX c) {
    wr32(0xae5f88u, (uint32_t)(c->r[0]));  /* 009c5605 MOV dword ptr [0xae5f88],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c560a RET */
}
__attribute__((noinline)) void fn_009c5610(X86 *RECOMP_CTX c) {
    {   /* 009c5610 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5615u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c5610u; recomp_jump(c, 0x9c5615u); return;
}
__attribute__((noinline)) void fn_009c5615(X86 *RECOMP_CTX c) {
    wr32(0xae5f58u, (uint32_t)(c->r[0]));  /* 009c5615 MOV dword ptr [0xae5f58],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c561a RET */
}
__attribute__((noinline)) void fn_009c5620(X86 *RECOMP_CTX c) {
    {   /* 009c5620 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5625u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c5620u; recomp_jump(c, 0x9c5625u); return;
}
__attribute__((noinline)) void fn_009c5625(X86 *RECOMP_CTX c) {
    wr32(0xae5f98u, (uint32_t)(c->r[0]));  /* 009c5625 MOV dword ptr [0xae5f98],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c562a RET */
}
__attribute__((noinline)) void fn_009c5630(X86 *RECOMP_CTX c) {
    {   /* 009c5630 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5635u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c5630u; recomp_jump(c, 0x9c5635u); return;
}
__attribute__((noinline)) void fn_009c5635(X86 *RECOMP_CTX c) {
    wr32(0xae5f50u, (uint32_t)(c->r[0]));  /* 009c5635 MOV dword ptr [0xae5f50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c563a RET */
}
__attribute__((noinline)) void fn_009c5640(X86 *RECOMP_CTX c) {
    {   /* 009c5640 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5645u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c5640u; recomp_jump(c, 0x9c5645u); return;
}
__attribute__((noinline)) void fn_009c5645(X86 *RECOMP_CTX c) {
    wr32(0xae5f6cu, (uint32_t)(c->r[0]));  /* 009c5645 MOV dword ptr [0xae5f6c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c564a RET */
}
__attribute__((noinline)) void fn_009c5650(X86 *RECOMP_CTX c) {
    {   /* 009c5650 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5655u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c5650u; recomp_jump(c, 0x9c5655u); return;
}
__attribute__((noinline)) void fn_009c5655(X86 *RECOMP_CTX c) {
    wr32(0xae5f7cu, (uint32_t)(c->r[0]));  /* 009c5655 MOV dword ptr [0xae5f7c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c565a RET */
}
__attribute__((noinline)) void fn_009c5660(X86 *RECOMP_CTX c) {
    {   /* 009c5660 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5665u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c5660u; recomp_jump(c, 0x9c5665u); return;
}
__attribute__((noinline)) void fn_009c5665(X86 *RECOMP_CTX c) {
    wr32(0xae5f78u, (uint32_t)(c->r[0]));  /* 009c5665 MOV dword ptr [0xae5f78],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c566a RET */
}
__attribute__((noinline)) void fn_009c5670(X86 *RECOMP_CTX c) {
    {   /* 009c5670 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5675u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c5670u; recomp_jump(c, 0x9c5675u); return;
}
__attribute__((noinline)) void fn_009c5675(X86 *RECOMP_CTX c) {
    wr32(0xae5f84u, (uint32_t)(c->r[0]));  /* 009c5675 MOV dword ptr [0xae5f84],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c567a RET */
}
__attribute__((noinline)) void fn_009c5680(X86 *RECOMP_CTX c) {
    {   /* 009c5680 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5685u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c5680u; recomp_jump(c, 0x9c5685u); return;
}
__attribute__((noinline)) void fn_009c5685(X86 *RECOMP_CTX c) {
    wr32(0xae5f74u, (uint32_t)(c->r[0]));  /* 009c5685 MOV dword ptr [0xae5f74],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c568a RET */
}
__attribute__((noinline)) void fn_009c5690(X86 *RECOMP_CTX c) {
    {   /* 009c5690 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5695u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c5690u; recomp_jump(c, 0x9c5695u); return;
}
__attribute__((noinline)) void fn_009c5695(X86 *RECOMP_CTX c) {
    wr32(0xae5f60u, (uint32_t)(c->r[0]));  /* 009c5695 MOV dword ptr [0xae5f60],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c569a RET */
}
__attribute__((noinline)) void fn_009c56a0(X86 *RECOMP_CTX c) {
    {   /* 009c56a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c56a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c56a0u; recomp_jump(c, 0x9c56a5u); return;
}
__attribute__((noinline)) void fn_009c56a5(X86 *RECOMP_CTX c) {
    wr32(0xae5f8cu, (uint32_t)(c->r[0]));  /* 009c56a5 MOV dword ptr [0xae5f8c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c56aa RET */
}
__attribute__((noinline)) void fn_009c56b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5f94u;  /* 009c56b0 MOV ECX,0xae5f94 */
    c->eip = 0x9c56b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c56b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c56c0(X86 *RECOMP_CTX c) {
    {   /* 009c56c0 PUSH 0x68b4b0 */
        uint32_t v_ = 0x68b4b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c56c5 PUSH 0x4559454e */
        uint32_t v_ = 0x4559454eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c56ca CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c56cfu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c56cau; recomp_jump(c, 0x9c56cfu); return;
}
__attribute__((noinline)) void fn_009c56cf(X86 *RECOMP_CTX c) {
    {   /* 009c56cf ADD ESP,0x8 */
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
    wr8(0xae5f80u, (uint8_t)((uint8_t)c->r[0]));  /* 009c56d2 MOV byte ptr [0xae5f80],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c56d7 RET */
}
__attribute__((noinline)) void fn_009c56e0(X86 *RECOMP_CTX c) {
    {   /* 009c56e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c56e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c56e0u; recomp_jump(c, 0x9c56e5u); return;
}
__attribute__((noinline)) void fn_009c56e5(X86 *RECOMP_CTX c) {
    wr32(0xae5fc4u, (uint32_t)(c->r[0]));  /* 009c56e5 MOV dword ptr [0xae5fc4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c56ea RET */
}
__attribute__((noinline)) void fn_009c56f0(X86 *RECOMP_CTX c) {
    {   /* 009c56f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c56f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c56f0u; recomp_jump(c, 0x9c56f5u); return;
}
__attribute__((noinline)) void fn_009c56f5(X86 *RECOMP_CTX c) {
    wr32(0xae5fa8u, (uint32_t)(c->r[0]));  /* 009c56f5 MOV dword ptr [0xae5fa8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c56fa RET */
}
__attribute__((noinline)) void fn_009c5700(X86 *RECOMP_CTX c) {
    {   /* 009c5700 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5705u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c5700u; recomp_jump(c, 0x9c5705u); return;
}
__attribute__((noinline)) void fn_009c5705(X86 *RECOMP_CTX c) {
    wr32(0xae5fc0u, (uint32_t)(c->r[0]));  /* 009c5705 MOV dword ptr [0xae5fc0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c570a RET */
}
__attribute__((noinline)) void fn_009c5710(X86 *RECOMP_CTX c) {
    {   /* 009c5710 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5715u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c5710u; recomp_jump(c, 0x9c5715u); return;
}
__attribute__((noinline)) void fn_009c5715(X86 *RECOMP_CTX c) {
    wr32(0xae5fe8u, (uint32_t)(c->r[0]));  /* 009c5715 MOV dword ptr [0xae5fe8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c571a RET */
}
__attribute__((noinline)) void fn_009c5720(X86 *RECOMP_CTX c) {
    {   /* 009c5720 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5725u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c5720u; recomp_jump(c, 0x9c5725u); return;
}
__attribute__((noinline)) void fn_009c5725(X86 *RECOMP_CTX c) {
    wr32(0xae5fccu, (uint32_t)(c->r[0]));  /* 009c5725 MOV dword ptr [0xae5fcc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c572a RET */
}
__attribute__((noinline)) void fn_009c5730(X86 *RECOMP_CTX c) {
    {   /* 009c5730 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5735u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c5730u; recomp_jump(c, 0x9c5735u); return;
}
__attribute__((noinline)) void fn_009c5735(X86 *RECOMP_CTX c) {
    wr32(0xae5fa4u, (uint32_t)(c->r[0]));  /* 009c5735 MOV dword ptr [0xae5fa4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c573a RET */
}
__attribute__((noinline)) void fn_009c5740(X86 *RECOMP_CTX c) {
    {   /* 009c5740 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5745u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c5740u; recomp_jump(c, 0x9c5745u); return;
}
__attribute__((noinline)) void fn_009c5745(X86 *RECOMP_CTX c) {
    wr32(0xae5ff4u, (uint32_t)(c->r[0]));  /* 009c5745 MOV dword ptr [0xae5ff4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c574a RET */
}
__attribute__((noinline)) void fn_009c5750(X86 *RECOMP_CTX c) {
    {   /* 009c5750 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5755u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c5750u; recomp_jump(c, 0x9c5755u); return;
}
__attribute__((noinline)) void fn_009c5755(X86 *RECOMP_CTX c) {
    wr32(0xae5fb0u, (uint32_t)(c->r[0]));  /* 009c5755 MOV dword ptr [0xae5fb0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c575a RET */
}
__attribute__((noinline)) void fn_009c5760(X86 *RECOMP_CTX c) {
    {   /* 009c5760 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5765u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c5760u; recomp_jump(c, 0x9c5765u); return;
}
__attribute__((noinline)) void fn_009c5765(X86 *RECOMP_CTX c) {
    wr32(0xae5fb8u, (uint32_t)(c->r[0]));  /* 009c5765 MOV dword ptr [0xae5fb8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c576a RET */
}
__attribute__((noinline)) void fn_009c5770(X86 *RECOMP_CTX c) {
    {   /* 009c5770 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5775u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c5770u; recomp_jump(c, 0x9c5775u); return;
}
__attribute__((noinline)) void fn_009c5775(X86 *RECOMP_CTX c) {
    wr32(0xae5ff8u, (uint32_t)(c->r[0]));  /* 009c5775 MOV dword ptr [0xae5ff8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c577a RET */
}
__attribute__((noinline)) void fn_009c5780(X86 *RECOMP_CTX c) {
    {   /* 009c5780 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5785u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c5780u; recomp_jump(c, 0x9c5785u); return;
}
__attribute__((noinline)) void fn_009c5785(X86 *RECOMP_CTX c) {
    wr32(0xae5fe0u, (uint32_t)(c->r[0]));  /* 009c5785 MOV dword ptr [0xae5fe0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c578a RET */
}
__attribute__((noinline)) void fn_009c5790(X86 *RECOMP_CTX c) {
    {   /* 009c5790 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5795u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c5790u; recomp_jump(c, 0x9c5795u); return;
}
__attribute__((noinline)) void fn_009c5795(X86 *RECOMP_CTX c) {
    wr32(0xae5fb4u, (uint32_t)(c->r[0]));  /* 009c5795 MOV dword ptr [0xae5fb4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c579a RET */
}
__attribute__((noinline)) void fn_009c57a0(X86 *RECOMP_CTX c) {
    {   /* 009c57a0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c57a5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c57a0u; recomp_jump(c, 0x9c57a5u); return;
}
__attribute__((noinline)) void fn_009c57a5(X86 *RECOMP_CTX c) {
    wr32(0xae5ff0u, (uint32_t)(c->r[0]));  /* 009c57a5 MOV dword ptr [0xae5ff0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c57aa RET */
}
__attribute__((noinline)) void fn_009c57b0(X86 *RECOMP_CTX c) {
    {   /* 009c57b0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c57b5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c57b0u; recomp_jump(c, 0x9c57b5u); return;
}
__attribute__((noinline)) void fn_009c57b5(X86 *RECOMP_CTX c) {
    wr32(0xae5facu, (uint32_t)(c->r[0]));  /* 009c57b5 MOV dword ptr [0xae5fac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c57ba RET */
}
__attribute__((noinline)) void fn_009c57c0(X86 *RECOMP_CTX c) {
    {   /* 009c57c0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c57c5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c57c0u; recomp_jump(c, 0x9c57c5u); return;
}
__attribute__((noinline)) void fn_009c57c5(X86 *RECOMP_CTX c) {
    wr32(0xae5fc8u, (uint32_t)(c->r[0]));  /* 009c57c5 MOV dword ptr [0xae5fc8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c57ca RET */
}
__attribute__((noinline)) void fn_009c57d0(X86 *RECOMP_CTX c) {
    {   /* 009c57d0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c57d5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c57d0u; recomp_jump(c, 0x9c57d5u); return;
}
__attribute__((noinline)) void fn_009c57d5(X86 *RECOMP_CTX c) {
    wr32(0xae5fd8u, (uint32_t)(c->r[0]));  /* 009c57d5 MOV dword ptr [0xae5fd8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c57da RET */
}
__attribute__((noinline)) void fn_009c57e0(X86 *RECOMP_CTX c) {
    {   /* 009c57e0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c57e5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c57e0u; recomp_jump(c, 0x9c57e5u); return;
}
__attribute__((noinline)) void fn_009c57e5(X86 *RECOMP_CTX c) {
    wr32(0xae5fd4u, (uint32_t)(c->r[0]));  /* 009c57e5 MOV dword ptr [0xae5fd4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c57ea RET */
}
__attribute__((noinline)) void fn_009c57f0(X86 *RECOMP_CTX c) {
    {   /* 009c57f0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c57f5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c57f0u; recomp_jump(c, 0x9c57f5u); return;
}
__attribute__((noinline)) void fn_009c57f5(X86 *RECOMP_CTX c) {
    wr32(0xae5fdcu, (uint32_t)(c->r[0]));  /* 009c57f5 MOV dword ptr [0xae5fdc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c57fa RET */
}
__attribute__((noinline)) void fn_009c5800(X86 *RECOMP_CTX c) {
    {   /* 009c5800 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5805u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c5800u; recomp_jump(c, 0x9c5805u); return;
}
__attribute__((noinline)) void fn_009c5805(X86 *RECOMP_CTX c) {
    wr32(0xae5fd0u, (uint32_t)(c->r[0]));  /* 009c5805 MOV dword ptr [0xae5fd0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c580a RET */
}
__attribute__((noinline)) void fn_009c5810(X86 *RECOMP_CTX c) {
    {   /* 009c5810 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5815u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c5810u; recomp_jump(c, 0x9c5815u); return;
}
__attribute__((noinline)) void fn_009c5815(X86 *RECOMP_CTX c) {
    wr32(0xae5fbcu, (uint32_t)(c->r[0]));  /* 009c5815 MOV dword ptr [0xae5fbc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c581a RET */
}
__attribute__((noinline)) void fn_009c5820(X86 *RECOMP_CTX c) {
    {   /* 009c5820 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5825u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c5820u; recomp_jump(c, 0x9c5825u); return;
}
__attribute__((noinline)) void fn_009c5825(X86 *RECOMP_CTX c) {
    wr32(0xae5fe4u, (uint32_t)(c->r[0]));  /* 009c5825 MOV dword ptr [0xae5fe4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c582a RET */
}
__attribute__((noinline)) void fn_009c5830(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae5fecu;  /* 009c5830 MOV ECX,0xae5fec */
    c->eip = 0x9c5835u; recomp_jump(c, 0x6f0c20u); return;  /* 009c5835 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c5840(X86 *RECOMP_CTX c) {
    {   /* 009c5840 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5845u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c5840u; recomp_jump(c, 0x9c5845u); return;
}
__attribute__((noinline)) void fn_009c5845(X86 *RECOMP_CTX c) {
    wr32(0xae6020u, (uint32_t)(c->r[0]));  /* 009c5845 MOV dword ptr [0xae6020],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c584a RET */
}
__attribute__((noinline)) void fn_009c5850(X86 *RECOMP_CTX c) {
    {   /* 009c5850 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5855u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c5850u; recomp_jump(c, 0x9c5855u); return;
}
__attribute__((noinline)) void fn_009c5855(X86 *RECOMP_CTX c) {
    wr32(0xae6000u, (uint32_t)(c->r[0]));  /* 009c5855 MOV dword ptr [0xae6000],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c585a RET */
}
__attribute__((noinline)) void fn_009c5860(X86 *RECOMP_CTX c) {
    {   /* 009c5860 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5865u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c5860u; recomp_jump(c, 0x9c5865u); return;
}
__attribute__((noinline)) void fn_009c5865(X86 *RECOMP_CTX c) {
    wr32(0xae601cu, (uint32_t)(c->r[0]));  /* 009c5865 MOV dword ptr [0xae601c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c586a RET */
}
__attribute__((noinline)) void fn_009c5870(X86 *RECOMP_CTX c) {
    {   /* 009c5870 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5875u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c5870u; recomp_jump(c, 0x9c5875u); return;
}
__attribute__((noinline)) void fn_009c5875(X86 *RECOMP_CTX c) {
    wr32(0xae6044u, (uint32_t)(c->r[0]));  /* 009c5875 MOV dword ptr [0xae6044],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c587a RET */
}
__attribute__((noinline)) void fn_009c5880(X86 *RECOMP_CTX c) {
    {   /* 009c5880 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5885u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c5880u; recomp_jump(c, 0x9c5885u); return;
}
__attribute__((noinline)) void fn_009c5885(X86 *RECOMP_CTX c) {
    wr32(0xae6028u, (uint32_t)(c->r[0]));  /* 009c5885 MOV dword ptr [0xae6028],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c588a RET */
}
__attribute__((noinline)) void fn_009c5890(X86 *RECOMP_CTX c) {
    {   /* 009c5890 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5895u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c5890u; recomp_jump(c, 0x9c5895u); return;
}
__attribute__((noinline)) void fn_009c5895(X86 *RECOMP_CTX c) {
    wr32(0xae5ffcu, (uint32_t)(c->r[0]));  /* 009c5895 MOV dword ptr [0xae5ffc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c589a RET */
}
__attribute__((noinline)) void fn_009c58a0(X86 *RECOMP_CTX c) {
    {   /* 009c58a0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c58a5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c58a0u; recomp_jump(c, 0x9c58a5u); return;
}
__attribute__((noinline)) void fn_009c58a5(X86 *RECOMP_CTX c) {
    wr32(0xae6050u, (uint32_t)(c->r[0]));  /* 009c58a5 MOV dword ptr [0xae6050],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c58aa RET */
}
__attribute__((noinline)) void fn_009c58b0(X86 *RECOMP_CTX c) {
    {   /* 009c58b0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c58b5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c58b0u; recomp_jump(c, 0x9c58b5u); return;
}
__attribute__((noinline)) void fn_009c58b5(X86 *RECOMP_CTX c) {
    wr32(0xae6008u, (uint32_t)(c->r[0]));  /* 009c58b5 MOV dword ptr [0xae6008],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c58ba RET */
}
__attribute__((noinline)) void fn_009c58c0(X86 *RECOMP_CTX c) {
    {   /* 009c58c0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c58c5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c58c0u; recomp_jump(c, 0x9c58c5u); return;
}
__attribute__((noinline)) void fn_009c58c5(X86 *RECOMP_CTX c) {
    wr32(0xae6010u, (uint32_t)(c->r[0]));  /* 009c58c5 MOV dword ptr [0xae6010],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c58ca RET */
}
__attribute__((noinline)) void fn_009c58d0(X86 *RECOMP_CTX c) {
    {   /* 009c58d0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c58d5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c58d0u; recomp_jump(c, 0x9c58d5u); return;
}
__attribute__((noinline)) void fn_009c58d5(X86 *RECOMP_CTX c) {
    wr32(0xae6054u, (uint32_t)(c->r[0]));  /* 009c58d5 MOV dword ptr [0xae6054],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c58da RET */
}
__attribute__((noinline)) void fn_009c58e0(X86 *RECOMP_CTX c) {
    {   /* 009c58e0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c58e5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c58e0u; recomp_jump(c, 0x9c58e5u); return;
}
__attribute__((noinline)) void fn_009c58e5(X86 *RECOMP_CTX c) {
    wr32(0xae603cu, (uint32_t)(c->r[0]));  /* 009c58e5 MOV dword ptr [0xae603c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c58ea RET */
}
__attribute__((noinline)) void fn_009c58f0(X86 *RECOMP_CTX c) {
    {   /* 009c58f0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c58f5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c58f0u; recomp_jump(c, 0x9c58f5u); return;
}
__attribute__((noinline)) void fn_009c58f5(X86 *RECOMP_CTX c) {
    wr32(0xae600cu, (uint32_t)(c->r[0]));  /* 009c58f5 MOV dword ptr [0xae600c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c58fa RET */
}
__attribute__((noinline)) void fn_009c5900(X86 *RECOMP_CTX c) {
    {   /* 009c5900 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5905u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c5900u; recomp_jump(c, 0x9c5905u); return;
}
__attribute__((noinline)) void fn_009c5905(X86 *RECOMP_CTX c) {
    wr32(0xae604cu, (uint32_t)(c->r[0]));  /* 009c5905 MOV dword ptr [0xae604c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c590a RET */
}
__attribute__((noinline)) void fn_009c5910(X86 *RECOMP_CTX c) {
    {   /* 009c5910 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5915u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c5910u; recomp_jump(c, 0x9c5915u); return;
}
__attribute__((noinline)) void fn_009c5915(X86 *RECOMP_CTX c) {
    wr32(0xae6004u, (uint32_t)(c->r[0]));  /* 009c5915 MOV dword ptr [0xae6004],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c591a RET */
}
__attribute__((noinline)) void fn_009c5920(X86 *RECOMP_CTX c) {
    {   /* 009c5920 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5925u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c5920u; recomp_jump(c, 0x9c5925u); return;
}
__attribute__((noinline)) void fn_009c5925(X86 *RECOMP_CTX c) {
    wr32(0xae6024u, (uint32_t)(c->r[0]));  /* 009c5925 MOV dword ptr [0xae6024],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c592a RET */
}
__attribute__((noinline)) void fn_009c5930(X86 *RECOMP_CTX c) {
    {   /* 009c5930 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5935u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c5930u; recomp_jump(c, 0x9c5935u); return;
}
__attribute__((noinline)) void fn_009c5935(X86 *RECOMP_CTX c) {
    wr32(0xae6034u, (uint32_t)(c->r[0]));  /* 009c5935 MOV dword ptr [0xae6034],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c593a RET */
}
__attribute__((noinline)) void fn_009c5940(X86 *RECOMP_CTX c) {
    {   /* 009c5940 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5945u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c5940u; recomp_jump(c, 0x9c5945u); return;
}
__attribute__((noinline)) void fn_009c5945(X86 *RECOMP_CTX c) {
    wr32(0xae6030u, (uint32_t)(c->r[0]));  /* 009c5945 MOV dword ptr [0xae6030],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c594a RET */
}
__attribute__((noinline)) void fn_009c5950(X86 *RECOMP_CTX c) {
    {   /* 009c5950 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5955u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c5950u; recomp_jump(c, 0x9c5955u); return;
}
__attribute__((noinline)) void fn_009c5955(X86 *RECOMP_CTX c) {
    wr32(0xae6038u, (uint32_t)(c->r[0]));  /* 009c5955 MOV dword ptr [0xae6038],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c595a RET */
}
__attribute__((noinline)) void fn_009c5960(X86 *RECOMP_CTX c) {
    {   /* 009c5960 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5965u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c5960u; recomp_jump(c, 0x9c5965u); return;
}
__attribute__((noinline)) void fn_009c5965(X86 *RECOMP_CTX c) {
    wr32(0xae602cu, (uint32_t)(c->r[0]));  /* 009c5965 MOV dword ptr [0xae602c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c596a RET */
}
__attribute__((noinline)) void fn_009c5970(X86 *RECOMP_CTX c) {
    {   /* 009c5970 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5975u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c5970u; recomp_jump(c, 0x9c5975u); return;
}
__attribute__((noinline)) void fn_009c5975(X86 *RECOMP_CTX c) {
    wr32(0xae6014u, (uint32_t)(c->r[0]));  /* 009c5975 MOV dword ptr [0xae6014],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c597a RET */
}
__attribute__((noinline)) void fn_009c5980(X86 *RECOMP_CTX c) {
    {   /* 009c5980 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5985u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c5980u; recomp_jump(c, 0x9c5985u); return;
}
__attribute__((noinline)) void fn_009c5985(X86 *RECOMP_CTX c) {
    wr32(0xae6040u, (uint32_t)(c->r[0]));  /* 009c5985 MOV dword ptr [0xae6040],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c598a RET */
}
__attribute__((noinline)) void fn_009c5990(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae6048u;  /* 009c5990 MOV ECX,0xae6048 */
    c->eip = 0x9c5995u; recomp_jump(c, 0x6f0c20u); return;  /* 009c5995 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c59a0(X86 *RECOMP_CTX c) {
    {   /* 009c59a0 PUSH 0x68ba50 */
        uint32_t v_ = 0x68ba50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c59a5 PUSH 0x4e45504f */
        uint32_t v_ = 0x4e45504fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c59aa CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c59afu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c59aau; recomp_jump(c, 0x9c59afu); return;
}
__attribute__((noinline)) void fn_009c59af(X86 *RECOMP_CTX c) {
    {   /* 009c59af ADD ESP,0x8 */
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
    wr8(0xae6018u, (uint8_t)((uint8_t)c->r[0]));  /* 009c59b2 MOV byte ptr [0xae6018],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c59b7 RET */
}
__attribute__((noinline)) void fn_009c59c0(X86 *RECOMP_CTX c) {
    {   /* 009c59c0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c59c5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c59c0u; recomp_jump(c, 0x9c59c5u); return;
}
__attribute__((noinline)) void fn_009c59c5(X86 *RECOMP_CTX c) {
    wr32(0xae6078u, (uint32_t)(c->r[0]));  /* 009c59c5 MOV dword ptr [0xae6078],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c59ca RET */
}
__attribute__((noinline)) void fn_009c59d0(X86 *RECOMP_CTX c) {
    {   /* 009c59d0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c59d5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c59d0u; recomp_jump(c, 0x9c59d5u); return;
}
__attribute__((noinline)) void fn_009c59d5(X86 *RECOMP_CTX c) {
    wr32(0xae605cu, (uint32_t)(c->r[0]));  /* 009c59d5 MOV dword ptr [0xae605c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c59da RET */
}
__attribute__((noinline)) void fn_009c59e0(X86 *RECOMP_CTX c) {
    {   /* 009c59e0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c59e5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c59e0u; recomp_jump(c, 0x9c59e5u); return;
}
__attribute__((noinline)) void fn_009c59e5(X86 *RECOMP_CTX c) {
    wr32(0xae6074u, (uint32_t)(c->r[0]));  /* 009c59e5 MOV dword ptr [0xae6074],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c59ea RET */
}
__attribute__((noinline)) void fn_009c59f0(X86 *RECOMP_CTX c) {
    {   /* 009c59f0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c59f5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c59f0u; recomp_jump(c, 0x9c59f5u); return;
}
__attribute__((noinline)) void fn_009c59f5(X86 *RECOMP_CTX c) {
    wr32(0xae60a0u, (uint32_t)(c->r[0]));  /* 009c59f5 MOV dword ptr [0xae60a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c59fa RET */
}
__attribute__((noinline)) void fn_009c5a00(X86 *RECOMP_CTX c) {
    {   /* 009c5a00 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5a05u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c5a00u; recomp_jump(c, 0x9c5a05u); return;
}
__attribute__((noinline)) void fn_009c5a05(X86 *RECOMP_CTX c) {
    wr32(0xae6084u, (uint32_t)(c->r[0]));  /* 009c5a05 MOV dword ptr [0xae6084],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5a0a RET */
}
__attribute__((noinline)) void fn_009c5a10(X86 *RECOMP_CTX c) {
    {   /* 009c5a10 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5a15u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c5a10u; recomp_jump(c, 0x9c5a15u); return;
}
__attribute__((noinline)) void fn_009c5a15(X86 *RECOMP_CTX c) {
    wr32(0xae6058u, (uint32_t)(c->r[0]));  /* 009c5a15 MOV dword ptr [0xae6058],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5a1a RET */
}
__attribute__((noinline)) void fn_009c5a20(X86 *RECOMP_CTX c) {
    {   /* 009c5a20 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5a25u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c5a20u; recomp_jump(c, 0x9c5a25u); return;
}
__attribute__((noinline)) void fn_009c5a25(X86 *RECOMP_CTX c) {
    wr32(0xae60acu, (uint32_t)(c->r[0]));  /* 009c5a25 MOV dword ptr [0xae60ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5a2a RET */
}
__attribute__((noinline)) void fn_009c5a30(X86 *RECOMP_CTX c) {
    {   /* 009c5a30 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5a35u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c5a30u; recomp_jump(c, 0x9c5a35u); return;
}
__attribute__((noinline)) void fn_009c5a35(X86 *RECOMP_CTX c) {
    wr32(0xae6064u, (uint32_t)(c->r[0]));  /* 009c5a35 MOV dword ptr [0xae6064],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5a3a RET */
}
__attribute__((noinline)) void fn_009c5a40(X86 *RECOMP_CTX c) {
    {   /* 009c5a40 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5a45u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c5a40u; recomp_jump(c, 0x9c5a45u); return;
}
__attribute__((noinline)) void fn_009c5a45(X86 *RECOMP_CTX c) {
    wr32(0xae606cu, (uint32_t)(c->r[0]));  /* 009c5a45 MOV dword ptr [0xae606c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5a4a RET */
}
__attribute__((noinline)) void fn_009c5a50(X86 *RECOMP_CTX c) {
    {   /* 009c5a50 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5a55u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c5a50u; recomp_jump(c, 0x9c5a55u); return;
}
__attribute__((noinline)) void fn_009c5a55(X86 *RECOMP_CTX c) {
    wr32(0xae60b0u, (uint32_t)(c->r[0]));  /* 009c5a55 MOV dword ptr [0xae60b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5a5a RET */
}
__attribute__((noinline)) void fn_009c5a60(X86 *RECOMP_CTX c) {
    {   /* 009c5a60 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5a65u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c5a60u; recomp_jump(c, 0x9c5a65u); return;
}
__attribute__((noinline)) void fn_009c5a65(X86 *RECOMP_CTX c) {
    wr32(0xae6098u, (uint32_t)(c->r[0]));  /* 009c5a65 MOV dword ptr [0xae6098],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5a6a RET */
}
__attribute__((noinline)) void fn_009c5a70(X86 *RECOMP_CTX c) {
    {   /* 009c5a70 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5a75u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c5a70u; recomp_jump(c, 0x9c5a75u); return;
}
__attribute__((noinline)) void fn_009c5a75(X86 *RECOMP_CTX c) {
    wr32(0xae6068u, (uint32_t)(c->r[0]));  /* 009c5a75 MOV dword ptr [0xae6068],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5a7a RET */
}
__attribute__((noinline)) void fn_009c5a80(X86 *RECOMP_CTX c) {
    {   /* 009c5a80 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5a85u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c5a80u; recomp_jump(c, 0x9c5a85u); return;
}
__attribute__((noinline)) void fn_009c5a85(X86 *RECOMP_CTX c) {
    wr32(0xae60a8u, (uint32_t)(c->r[0]));  /* 009c5a85 MOV dword ptr [0xae60a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5a8a RET */
}
__attribute__((noinline)) void fn_009c5a90(X86 *RECOMP_CTX c) {
    {   /* 009c5a90 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5a95u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c5a90u; recomp_jump(c, 0x9c5a95u); return;
}
__attribute__((noinline)) void fn_009c5a95(X86 *RECOMP_CTX c) {
    wr32(0xae6060u, (uint32_t)(c->r[0]));  /* 009c5a95 MOV dword ptr [0xae6060],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5a9a RET */
}
__attribute__((noinline)) void fn_009c5aa0(X86 *RECOMP_CTX c) {
    {   /* 009c5aa0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5aa5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c5aa0u; recomp_jump(c, 0x9c5aa5u); return;
}
__attribute__((noinline)) void fn_009c5aa5(X86 *RECOMP_CTX c) {
    wr32(0xae607cu, (uint32_t)(c->r[0]));  /* 009c5aa5 MOV dword ptr [0xae607c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5aaa RET */
}
__attribute__((noinline)) void fn_009c5ab0(X86 *RECOMP_CTX c) {
    {   /* 009c5ab0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5ab5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c5ab0u; recomp_jump(c, 0x9c5ab5u); return;
}
__attribute__((noinline)) void fn_009c5ab5(X86 *RECOMP_CTX c) {
    wr32(0xae6090u, (uint32_t)(c->r[0]));  /* 009c5ab5 MOV dword ptr [0xae6090],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5aba RET */
}
__attribute__((noinline)) void fn_009c5ac0(X86 *RECOMP_CTX c) {
    {   /* 009c5ac0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5ac5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c5ac0u; recomp_jump(c, 0x9c5ac5u); return;
}
__attribute__((noinline)) void fn_009c5ac5(X86 *RECOMP_CTX c) {
    wr32(0xae608cu, (uint32_t)(c->r[0]));  /* 009c5ac5 MOV dword ptr [0xae608c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5aca RET */
}
__attribute__((noinline)) void fn_009c5ad0(X86 *RECOMP_CTX c) {
    {   /* 009c5ad0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5ad5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c5ad0u; recomp_jump(c, 0x9c5ad5u); return;
}
__attribute__((noinline)) void fn_009c5ad5(X86 *RECOMP_CTX c) {
    wr32(0xae6094u, (uint32_t)(c->r[0]));  /* 009c5ad5 MOV dword ptr [0xae6094],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5ada RET */
}
__attribute__((noinline)) void fn_009c5ae0(X86 *RECOMP_CTX c) {
    {   /* 009c5ae0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5ae5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c5ae0u; recomp_jump(c, 0x9c5ae5u); return;
}
__attribute__((noinline)) void fn_009c5ae5(X86 *RECOMP_CTX c) {
    wr32(0xae6088u, (uint32_t)(c->r[0]));  /* 009c5ae5 MOV dword ptr [0xae6088],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5aea RET */
}
__attribute__((noinline)) void fn_009c5af0(X86 *RECOMP_CTX c) {
    {   /* 009c5af0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5af5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c5af0u; recomp_jump(c, 0x9c5af5u); return;
}
__attribute__((noinline)) void fn_009c5af5(X86 *RECOMP_CTX c) {
    wr32(0xae6070u, (uint32_t)(c->r[0]));  /* 009c5af5 MOV dword ptr [0xae6070],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5afa RET */
}
__attribute__((noinline)) void fn_009c5b00(X86 *RECOMP_CTX c) {
    {   /* 009c5b00 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5b05u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c5b00u; recomp_jump(c, 0x9c5b05u); return;
}
__attribute__((noinline)) void fn_009c5b05(X86 *RECOMP_CTX c) {
    wr32(0xae609cu, (uint32_t)(c->r[0]));  /* 009c5b05 MOV dword ptr [0xae609c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5b0a RET */
}
__attribute__((noinline)) void fn_009c5b10(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae60a4u;  /* 009c5b10 MOV ECX,0xae60a4 */
    c->eip = 0x9c5b15u; recomp_jump(c, 0x6f0c20u); return;  /* 009c5b15 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c5b20(X86 *RECOMP_CTX c) {
    {   /* 009c5b20 PUSH 0x68bbd0 */
        uint32_t v_ = 0x68bbd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c5b25 PUSH 0x41524150 */
        uint32_t v_ = 0x41524150u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c5b2a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5b2fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c5b2au; recomp_jump(c, 0x9c5b2fu); return;
}
__attribute__((noinline)) void fn_009c5b2f(X86 *RECOMP_CTX c) {
    {   /* 009c5b2f ADD ESP,0x8 */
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
    wr8(0xae6080u, (uint8_t)((uint8_t)c->r[0]));  /* 009c5b32 MOV byte ptr [0xae6080],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5b37 RET */
}
__attribute__((noinline)) void fn_009c5b40(X86 *RECOMP_CTX c) {
    {   /* 009c5b40 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5b45u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c5b40u; recomp_jump(c, 0x9c5b45u); return;
}
__attribute__((noinline)) void fn_009c5b45(X86 *RECOMP_CTX c) {
    wr32(0xae60d4u, (uint32_t)(c->r[0]));  /* 009c5b45 MOV dword ptr [0xae60d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5b4a RET */
}
__attribute__((noinline)) void fn_009c5b50(X86 *RECOMP_CTX c) {
    {   /* 009c5b50 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5b55u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c5b50u; recomp_jump(c, 0x9c5b55u); return;
}
__attribute__((noinline)) void fn_009c5b55(X86 *RECOMP_CTX c) {
    wr32(0xae60b8u, (uint32_t)(c->r[0]));  /* 009c5b55 MOV dword ptr [0xae60b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5b5a RET */
}
__attribute__((noinline)) void fn_009c5b60(X86 *RECOMP_CTX c) {
    {   /* 009c5b60 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5b65u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c5b60u; recomp_jump(c, 0x9c5b65u); return;
}
__attribute__((noinline)) void fn_009c5b65(X86 *RECOMP_CTX c) {
    wr32(0xae60d0u, (uint32_t)(c->r[0]));  /* 009c5b65 MOV dword ptr [0xae60d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5b6a RET */
}
__attribute__((noinline)) void fn_009c5b70(X86 *RECOMP_CTX c) {
    {   /* 009c5b70 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5b75u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c5b70u; recomp_jump(c, 0x9c5b75u); return;
}
__attribute__((noinline)) void fn_009c5b75(X86 *RECOMP_CTX c) {
    wr32(0xae60fcu, (uint32_t)(c->r[0]));  /* 009c5b75 MOV dword ptr [0xae60fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5b7a RET */
}
__attribute__((noinline)) void fn_009c5b80(X86 *RECOMP_CTX c) {
    {   /* 009c5b80 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5b85u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c5b80u; recomp_jump(c, 0x9c5b85u); return;
}
__attribute__((noinline)) void fn_009c5b85(X86 *RECOMP_CTX c) {
    wr32(0xae60e0u, (uint32_t)(c->r[0]));  /* 009c5b85 MOV dword ptr [0xae60e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5b8a RET */
}
__attribute__((noinline)) void fn_009c5b90(X86 *RECOMP_CTX c) {
    {   /* 009c5b90 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5b95u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c5b90u; recomp_jump(c, 0x9c5b95u); return;
}
__attribute__((noinline)) void fn_009c5b95(X86 *RECOMP_CTX c) {
    wr32(0xae60b4u, (uint32_t)(c->r[0]));  /* 009c5b95 MOV dword ptr [0xae60b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5b9a RET */
}
__attribute__((noinline)) void fn_009c5ba0(X86 *RECOMP_CTX c) {
    {   /* 009c5ba0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5ba5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c5ba0u; recomp_jump(c, 0x9c5ba5u); return;
}
__attribute__((noinline)) void fn_009c5ba5(X86 *RECOMP_CTX c) {
    wr32(0xae6108u, (uint32_t)(c->r[0]));  /* 009c5ba5 MOV dword ptr [0xae6108],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5baa RET */
}
__attribute__((noinline)) void fn_009c5bb0(X86 *RECOMP_CTX c) {
    {   /* 009c5bb0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5bb5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c5bb0u; recomp_jump(c, 0x9c5bb5u); return;
}
__attribute__((noinline)) void fn_009c5bb5(X86 *RECOMP_CTX c) {
    wr32(0xae60c0u, (uint32_t)(c->r[0]));  /* 009c5bb5 MOV dword ptr [0xae60c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5bba RET */
}
__attribute__((noinline)) void fn_009c5bc0(X86 *RECOMP_CTX c) {
    {   /* 009c5bc0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5bc5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c5bc0u; recomp_jump(c, 0x9c5bc5u); return;
}
__attribute__((noinline)) void fn_009c5bc5(X86 *RECOMP_CTX c) {
    wr32(0xae60c8u, (uint32_t)(c->r[0]));  /* 009c5bc5 MOV dword ptr [0xae60c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5bca RET */
}
__attribute__((noinline)) void fn_009c5bd0(X86 *RECOMP_CTX c) {
    {   /* 009c5bd0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5bd5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c5bd0u; recomp_jump(c, 0x9c5bd5u); return;
}
__attribute__((noinline)) void fn_009c5bd5(X86 *RECOMP_CTX c) {
    wr32(0xae610cu, (uint32_t)(c->r[0]));  /* 009c5bd5 MOV dword ptr [0xae610c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5bda RET */
}
__attribute__((noinline)) void fn_009c5be0(X86 *RECOMP_CTX c) {
    {   /* 009c5be0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5be5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c5be0u; recomp_jump(c, 0x9c5be5u); return;
}
__attribute__((noinline)) void fn_009c5be5(X86 *RECOMP_CTX c) {
    wr32(0xae60f4u, (uint32_t)(c->r[0]));  /* 009c5be5 MOV dword ptr [0xae60f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5bea RET */
}
__attribute__((noinline)) void fn_009c5bf0(X86 *RECOMP_CTX c) {
    {   /* 009c5bf0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5bf5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c5bf0u; recomp_jump(c, 0x9c5bf5u); return;
}
__attribute__((noinline)) void fn_009c5bf5(X86 *RECOMP_CTX c) {
    wr32(0xae60c4u, (uint32_t)(c->r[0]));  /* 009c5bf5 MOV dword ptr [0xae60c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5bfa RET */
}
__attribute__((noinline)) void fn_009c5c00(X86 *RECOMP_CTX c) {
    {   /* 009c5c00 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5c05u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c5c00u; recomp_jump(c, 0x9c5c05u); return;
}
__attribute__((noinline)) void fn_009c5c05(X86 *RECOMP_CTX c) {
    wr32(0xae6104u, (uint32_t)(c->r[0]));  /* 009c5c05 MOV dword ptr [0xae6104],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5c0a RET */
}
__attribute__((noinline)) void fn_009c5c10(X86 *RECOMP_CTX c) {
    {   /* 009c5c10 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5c15u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c5c10u; recomp_jump(c, 0x9c5c15u); return;
}
__attribute__((noinline)) void fn_009c5c15(X86 *RECOMP_CTX c) {
    wr32(0xae60bcu, (uint32_t)(c->r[0]));  /* 009c5c15 MOV dword ptr [0xae60bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5c1a RET */
}
__attribute__((noinline)) void fn_009c5c20(X86 *RECOMP_CTX c) {
    {   /* 009c5c20 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5c25u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c5c20u; recomp_jump(c, 0x9c5c25u); return;
}
__attribute__((noinline)) void fn_009c5c25(X86 *RECOMP_CTX c) {
    wr32(0xae60d8u, (uint32_t)(c->r[0]));  /* 009c5c25 MOV dword ptr [0xae60d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5c2a RET */
}
__attribute__((noinline)) void fn_009c5c30(X86 *RECOMP_CTX c) {
    {   /* 009c5c30 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5c35u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c5c30u; recomp_jump(c, 0x9c5c35u); return;
}
__attribute__((noinline)) void fn_009c5c35(X86 *RECOMP_CTX c) {
    wr32(0xae60ecu, (uint32_t)(c->r[0]));  /* 009c5c35 MOV dword ptr [0xae60ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5c3a RET */
}
__attribute__((noinline)) void fn_009c5c40(X86 *RECOMP_CTX c) {
    {   /* 009c5c40 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5c45u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c5c40u; recomp_jump(c, 0x9c5c45u); return;
}
__attribute__((noinline)) void fn_009c5c45(X86 *RECOMP_CTX c) {
    wr32(0xae60e8u, (uint32_t)(c->r[0]));  /* 009c5c45 MOV dword ptr [0xae60e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5c4a RET */
}
__attribute__((noinline)) void fn_009c5c50(X86 *RECOMP_CTX c) {
    {   /* 009c5c50 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5c55u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c5c50u; recomp_jump(c, 0x9c5c55u); return;
}
__attribute__((noinline)) void fn_009c5c55(X86 *RECOMP_CTX c) {
    wr32(0xae60f0u, (uint32_t)(c->r[0]));  /* 009c5c55 MOV dword ptr [0xae60f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5c5a RET */
}
__attribute__((noinline)) void fn_009c5c60(X86 *RECOMP_CTX c) {
    {   /* 009c5c60 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5c65u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c5c60u; recomp_jump(c, 0x9c5c65u); return;
}
__attribute__((noinline)) void fn_009c5c65(X86 *RECOMP_CTX c) {
    wr32(0xae60e4u, (uint32_t)(c->r[0]));  /* 009c5c65 MOV dword ptr [0xae60e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5c6a RET */
}
__attribute__((noinline)) void fn_009c5c70(X86 *RECOMP_CTX c) {
    {   /* 009c5c70 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5c75u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c5c70u; recomp_jump(c, 0x9c5c75u); return;
}
__attribute__((noinline)) void fn_009c5c75(X86 *RECOMP_CTX c) {
    wr32(0xae60ccu, (uint32_t)(c->r[0]));  /* 009c5c75 MOV dword ptr [0xae60cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5c7a RET */
}
__attribute__((noinline)) void fn_009c5c80(X86 *RECOMP_CTX c) {
    {   /* 009c5c80 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5c85u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c5c80u; recomp_jump(c, 0x9c5c85u); return;
}
__attribute__((noinline)) void fn_009c5c85(X86 *RECOMP_CTX c) {
    wr32(0xae60f8u, (uint32_t)(c->r[0]));  /* 009c5c85 MOV dword ptr [0xae60f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5c8a RET */
}
__attribute__((noinline)) void fn_009c5c90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae6100u;  /* 009c5c90 MOV ECX,0xae6100 */
    c->eip = 0x9c5c95u; recomp_jump(c, 0x6f0c20u); return;  /* 009c5c95 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c5ca0(X86 *RECOMP_CTX c) {
    {   /* 009c5ca0 PUSH 0x68c240 */
        uint32_t v_ = 0x68c240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c5ca5 PUSH 0x4e414552 */
        uint32_t v_ = 0x4e414552u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c5caa CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5cafu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c5caau; recomp_jump(c, 0x9c5cafu); return;
}
__attribute__((noinline)) void fn_009c5caf(X86 *RECOMP_CTX c) {
    {   /* 009c5caf ADD ESP,0x8 */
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
    wr8(0xae60dcu, (uint8_t)((uint8_t)c->r[0]));  /* 009c5cb2 MOV byte ptr [0xae60dc],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5cb7 RET */
}
__attribute__((noinline)) void fn_009c5cc0(X86 *RECOMP_CTX c) {
    {   /* 009c5cc0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5cc5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c5cc0u; recomp_jump(c, 0x9c5cc5u); return;
}
__attribute__((noinline)) void fn_009c5cc5(X86 *RECOMP_CTX c) {
    wr32(0xae6130u, (uint32_t)(c->r[0]));  /* 009c5cc5 MOV dword ptr [0xae6130],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5cca RET */
}
__attribute__((noinline)) void fn_009c5cd0(X86 *RECOMP_CTX c) {
    {   /* 009c5cd0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5cd5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c5cd0u; recomp_jump(c, 0x9c5cd5u); return;
}
__attribute__((noinline)) void fn_009c5cd5(X86 *RECOMP_CTX c) {
    wr32(0xae6114u, (uint32_t)(c->r[0]));  /* 009c5cd5 MOV dword ptr [0xae6114],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5cda RET */
}
__attribute__((noinline)) void fn_009c5ce0(X86 *RECOMP_CTX c) {
    {   /* 009c5ce0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5ce5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c5ce0u; recomp_jump(c, 0x9c5ce5u); return;
}
__attribute__((noinline)) void fn_009c5ce5(X86 *RECOMP_CTX c) {
    wr32(0xae612cu, (uint32_t)(c->r[0]));  /* 009c5ce5 MOV dword ptr [0xae612c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5cea RET */
}
__attribute__((noinline)) void fn_009c5cf0(X86 *RECOMP_CTX c) {
    {   /* 009c5cf0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5cf5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c5cf0u; recomp_jump(c, 0x9c5cf5u); return;
}
__attribute__((noinline)) void fn_009c5cf5(X86 *RECOMP_CTX c) {
    wr32(0xae6154u, (uint32_t)(c->r[0]));  /* 009c5cf5 MOV dword ptr [0xae6154],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5cfa RET */
}
__attribute__((noinline)) void fn_009c5d00(X86 *RECOMP_CTX c) {
    {   /* 009c5d00 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5d05u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c5d00u; recomp_jump(c, 0x9c5d05u); return;
}
__attribute__((noinline)) void fn_009c5d05(X86 *RECOMP_CTX c) {
    wr32(0xae6138u, (uint32_t)(c->r[0]));  /* 009c5d05 MOV dword ptr [0xae6138],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5d0a RET */
}
__attribute__((noinline)) void fn_009c5d10(X86 *RECOMP_CTX c) {
    {   /* 009c5d10 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5d15u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c5d10u; recomp_jump(c, 0x9c5d15u); return;
}
__attribute__((noinline)) void fn_009c5d15(X86 *RECOMP_CTX c) {
    wr32(0xae6110u, (uint32_t)(c->r[0]));  /* 009c5d15 MOV dword ptr [0xae6110],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5d1a RET */
}
__attribute__((noinline)) void fn_009c5d20(X86 *RECOMP_CTX c) {
    {   /* 009c5d20 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5d25u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c5d20u; recomp_jump(c, 0x9c5d25u); return;
}
__attribute__((noinline)) void fn_009c5d25(X86 *RECOMP_CTX c) {
    wr32(0xae6160u, (uint32_t)(c->r[0]));  /* 009c5d25 MOV dword ptr [0xae6160],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5d2a RET */
}
__attribute__((noinline)) void fn_009c5d30(X86 *RECOMP_CTX c) {
    {   /* 009c5d30 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5d35u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c5d30u; recomp_jump(c, 0x9c5d35u); return;
}
__attribute__((noinline)) void fn_009c5d35(X86 *RECOMP_CTX c) {
    wr32(0xae611cu, (uint32_t)(c->r[0]));  /* 009c5d35 MOV dword ptr [0xae611c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5d3a RET */
}
__attribute__((noinline)) void fn_009c5d40(X86 *RECOMP_CTX c) {
    {   /* 009c5d40 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5d45u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c5d40u; recomp_jump(c, 0x9c5d45u); return;
}
__attribute__((noinline)) void fn_009c5d45(X86 *RECOMP_CTX c) {
    wr32(0xae6124u, (uint32_t)(c->r[0]));  /* 009c5d45 MOV dword ptr [0xae6124],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5d4a RET */
}
__attribute__((noinline)) void fn_009c5d50(X86 *RECOMP_CTX c) {
    {   /* 009c5d50 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5d55u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c5d50u; recomp_jump(c, 0x9c5d55u); return;
}
__attribute__((noinline)) void fn_009c5d55(X86 *RECOMP_CTX c) {
    wr32(0xae6164u, (uint32_t)(c->r[0]));  /* 009c5d55 MOV dword ptr [0xae6164],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5d5a RET */
}
__attribute__((noinline)) void fn_009c5d60(X86 *RECOMP_CTX c) {
    {   /* 009c5d60 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5d65u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c5d60u; recomp_jump(c, 0x9c5d65u); return;
}
__attribute__((noinline)) void fn_009c5d65(X86 *RECOMP_CTX c) {
    wr32(0xae614cu, (uint32_t)(c->r[0]));  /* 009c5d65 MOV dword ptr [0xae614c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5d6a RET */
}
__attribute__((noinline)) void fn_009c5d70(X86 *RECOMP_CTX c) {
    {   /* 009c5d70 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5d75u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c5d70u; recomp_jump(c, 0x9c5d75u); return;
}
__attribute__((noinline)) void fn_009c5d75(X86 *RECOMP_CTX c) {
    wr32(0xae6120u, (uint32_t)(c->r[0]));  /* 009c5d75 MOV dword ptr [0xae6120],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5d7a RET */
}
__attribute__((noinline)) void fn_009c5d80(X86 *RECOMP_CTX c) {
    {   /* 009c5d80 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5d85u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c5d80u; recomp_jump(c, 0x9c5d85u); return;
}
__attribute__((noinline)) void fn_009c5d85(X86 *RECOMP_CTX c) {
    wr32(0xae615cu, (uint32_t)(c->r[0]));  /* 009c5d85 MOV dword ptr [0xae615c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5d8a RET */
}
__attribute__((noinline)) void fn_009c5d90(X86 *RECOMP_CTX c) {
    {   /* 009c5d90 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5d95u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c5d90u; recomp_jump(c, 0x9c5d95u); return;
}
__attribute__((noinline)) void fn_009c5d95(X86 *RECOMP_CTX c) {
    wr32(0xae6118u, (uint32_t)(c->r[0]));  /* 009c5d95 MOV dword ptr [0xae6118],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5d9a RET */
}
__attribute__((noinline)) void fn_009c5da0(X86 *RECOMP_CTX c) {
    {   /* 009c5da0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5da5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c5da0u; recomp_jump(c, 0x9c5da5u); return;
}
__attribute__((noinline)) void fn_009c5da5(X86 *RECOMP_CTX c) {
    wr32(0xae6134u, (uint32_t)(c->r[0]));  /* 009c5da5 MOV dword ptr [0xae6134],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5daa RET */
}
__attribute__((noinline)) void fn_009c5db0(X86 *RECOMP_CTX c) {
    {   /* 009c5db0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5db5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c5db0u; recomp_jump(c, 0x9c5db5u); return;
}
__attribute__((noinline)) void fn_009c5db5(X86 *RECOMP_CTX c) {
    wr32(0xae6144u, (uint32_t)(c->r[0]));  /* 009c5db5 MOV dword ptr [0xae6144],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5dba RET */
}
__attribute__((noinline)) void fn_009c5dc0(X86 *RECOMP_CTX c) {
    {   /* 009c5dc0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5dc5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c5dc0u; recomp_jump(c, 0x9c5dc5u); return;
}
__attribute__((noinline)) void fn_009c5dc5(X86 *RECOMP_CTX c) {
    wr32(0xae6140u, (uint32_t)(c->r[0]));  /* 009c5dc5 MOV dword ptr [0xae6140],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5dca RET */
}
__attribute__((noinline)) void fn_009c5dd0(X86 *RECOMP_CTX c) {
    {   /* 009c5dd0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5dd5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c5dd0u; recomp_jump(c, 0x9c5dd5u); return;
}
__attribute__((noinline)) void fn_009c5dd5(X86 *RECOMP_CTX c) {
    wr32(0xae6148u, (uint32_t)(c->r[0]));  /* 009c5dd5 MOV dword ptr [0xae6148],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5dda RET */
}
__attribute__((noinline)) void fn_009c5de0(X86 *RECOMP_CTX c) {
    {   /* 009c5de0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5de5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c5de0u; recomp_jump(c, 0x9c5de5u); return;
}
__attribute__((noinline)) void fn_009c5de5(X86 *RECOMP_CTX c) {
    wr32(0xae613cu, (uint32_t)(c->r[0]));  /* 009c5de5 MOV dword ptr [0xae613c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5dea RET */
}
__attribute__((noinline)) void fn_009c5df0(X86 *RECOMP_CTX c) {
    {   /* 009c5df0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5df5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c5df0u; recomp_jump(c, 0x9c5df5u); return;
}
__attribute__((noinline)) void fn_009c5df5(X86 *RECOMP_CTX c) {
    wr32(0xae6128u, (uint32_t)(c->r[0]));  /* 009c5df5 MOV dword ptr [0xae6128],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5dfa RET */
}
__attribute__((noinline)) void fn_009c5e00(X86 *RECOMP_CTX c) {
    {   /* 009c5e00 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5e05u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c5e00u; recomp_jump(c, 0x9c5e05u); return;
}
__attribute__((noinline)) void fn_009c5e05(X86 *RECOMP_CTX c) {
    wr32(0xae6150u, (uint32_t)(c->r[0]));  /* 009c5e05 MOV dword ptr [0xae6150],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5e0a RET */
}
__attribute__((noinline)) void fn_009c5e10(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae6158u;  /* 009c5e10 MOV ECX,0xae6158 */
    c->eip = 0x9c5e15u; recomp_jump(c, 0x6f0c20u); return;  /* 009c5e15 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c5e20(X86 *RECOMP_CTX c) {
    {   /* 009c5e20 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5e25u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c5e20u; recomp_jump(c, 0x9c5e25u); return;
}
__attribute__((noinline)) void fn_009c5e25(X86 *RECOMP_CTX c) {
    wr32(0xae618cu, (uint32_t)(c->r[0]));  /* 009c5e25 MOV dword ptr [0xae618c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5e2a RET */
}
__attribute__((noinline)) void fn_009c5e30(X86 *RECOMP_CTX c) {
    {   /* 009c5e30 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5e35u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c5e30u; recomp_jump(c, 0x9c5e35u); return;
}
__attribute__((noinline)) void fn_009c5e35(X86 *RECOMP_CTX c) {
    wr32(0xae6170u, (uint32_t)(c->r[0]));  /* 009c5e35 MOV dword ptr [0xae6170],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5e3a RET */
}
__attribute__((noinline)) void fn_009c5e40(X86 *RECOMP_CTX c) {
    {   /* 009c5e40 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5e45u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c5e40u; recomp_jump(c, 0x9c5e45u); return;
}
__attribute__((noinline)) void fn_009c5e45(X86 *RECOMP_CTX c) {
    wr32(0xae6188u, (uint32_t)(c->r[0]));  /* 009c5e45 MOV dword ptr [0xae6188],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5e4a RET */
}
__attribute__((noinline)) void fn_009c5e50(X86 *RECOMP_CTX c) {
    {   /* 009c5e50 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5e55u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c5e50u; recomp_jump(c, 0x9c5e55u); return;
}
__attribute__((noinline)) void fn_009c5e55(X86 *RECOMP_CTX c) {
    wr32(0xae61b0u, (uint32_t)(c->r[0]));  /* 009c5e55 MOV dword ptr [0xae61b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5e5a RET */
}
__attribute__((noinline)) void fn_009c5e60(X86 *RECOMP_CTX c) {
    {   /* 009c5e60 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5e65u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c5e60u; recomp_jump(c, 0x9c5e65u); return;
}
__attribute__((noinline)) void fn_009c5e65(X86 *RECOMP_CTX c) {
    wr32(0xae6194u, (uint32_t)(c->r[0]));  /* 009c5e65 MOV dword ptr [0xae6194],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5e6a RET */
}
__attribute__((noinline)) void fn_009c5e70(X86 *RECOMP_CTX c) {
    {   /* 009c5e70 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5e75u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c5e70u; recomp_jump(c, 0x9c5e75u); return;
}
__attribute__((noinline)) void fn_009c5e75(X86 *RECOMP_CTX c) {
    wr32(0xae616cu, (uint32_t)(c->r[0]));  /* 009c5e75 MOV dword ptr [0xae616c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5e7a RET */
}
__attribute__((noinline)) void fn_009c5e80(X86 *RECOMP_CTX c) {
    {   /* 009c5e80 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5e85u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c5e80u; recomp_jump(c, 0x9c5e85u); return;
}
__attribute__((noinline)) void fn_009c5e85(X86 *RECOMP_CTX c) {
    wr32(0xae61bcu, (uint32_t)(c->r[0]));  /* 009c5e85 MOV dword ptr [0xae61bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5e8a RET */
}
__attribute__((noinline)) void fn_009c5e90(X86 *RECOMP_CTX c) {
    {   /* 009c5e90 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5e95u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c5e90u; recomp_jump(c, 0x9c5e95u); return;
}
__attribute__((noinline)) void fn_009c5e95(X86 *RECOMP_CTX c) {
    wr32(0xae6178u, (uint32_t)(c->r[0]));  /* 009c5e95 MOV dword ptr [0xae6178],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5e9a RET */
}
__attribute__((noinline)) void fn_009c5ea0(X86 *RECOMP_CTX c) {
    {   /* 009c5ea0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5ea5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c5ea0u; recomp_jump(c, 0x9c5ea5u); return;
}
__attribute__((noinline)) void fn_009c5ea5(X86 *RECOMP_CTX c) {
    wr32(0xae6180u, (uint32_t)(c->r[0]));  /* 009c5ea5 MOV dword ptr [0xae6180],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5eaa RET */
}
__attribute__((noinline)) void fn_009c5eb0(X86 *RECOMP_CTX c) {
    {   /* 009c5eb0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5eb5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c5eb0u; recomp_jump(c, 0x9c5eb5u); return;
}
__attribute__((noinline)) void fn_009c5eb5(X86 *RECOMP_CTX c) {
    wr32(0xae61c0u, (uint32_t)(c->r[0]));  /* 009c5eb5 MOV dword ptr [0xae61c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5eba RET */
}
__attribute__((noinline)) void fn_009c5ec0(X86 *RECOMP_CTX c) {
    {   /* 009c5ec0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5ec5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c5ec0u; recomp_jump(c, 0x9c5ec5u); return;
}
__attribute__((noinline)) void fn_009c5ec5(X86 *RECOMP_CTX c) {
    wr32(0xae61a8u, (uint32_t)(c->r[0]));  /* 009c5ec5 MOV dword ptr [0xae61a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5eca RET */
}
__attribute__((noinline)) void fn_009c5ed0(X86 *RECOMP_CTX c) {
    {   /* 009c5ed0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5ed5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c5ed0u; recomp_jump(c, 0x9c5ed5u); return;
}
__attribute__((noinline)) void fn_009c5ed5(X86 *RECOMP_CTX c) {
    wr32(0xae617cu, (uint32_t)(c->r[0]));  /* 009c5ed5 MOV dword ptr [0xae617c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5eda RET */
}
__attribute__((noinline)) void fn_009c5ee0(X86 *RECOMP_CTX c) {
    {   /* 009c5ee0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5ee5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c5ee0u; recomp_jump(c, 0x9c5ee5u); return;
}
__attribute__((noinline)) void fn_009c5ee5(X86 *RECOMP_CTX c) {
    wr32(0xae61b8u, (uint32_t)(c->r[0]));  /* 009c5ee5 MOV dword ptr [0xae61b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5eea RET */
}
__attribute__((noinline)) void fn_009c5ef0(X86 *RECOMP_CTX c) {
    {   /* 009c5ef0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5ef5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c5ef0u; recomp_jump(c, 0x9c5ef5u); return;
}
__attribute__((noinline)) void fn_009c5ef5(X86 *RECOMP_CTX c) {
    wr32(0xae6174u, (uint32_t)(c->r[0]));  /* 009c5ef5 MOV dword ptr [0xae6174],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5efa RET */
}
__attribute__((noinline)) void fn_009c5f00(X86 *RECOMP_CTX c) {
    {   /* 009c5f00 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5f05u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c5f00u; recomp_jump(c, 0x9c5f05u); return;
}
__attribute__((noinline)) void fn_009c5f05(X86 *RECOMP_CTX c) {
    wr32(0xae6190u, (uint32_t)(c->r[0]));  /* 009c5f05 MOV dword ptr [0xae6190],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5f0a RET */
}
__attribute__((noinline)) void fn_009c5f10(X86 *RECOMP_CTX c) {
    {   /* 009c5f10 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5f15u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c5f10u; recomp_jump(c, 0x9c5f15u); return;
}
__attribute__((noinline)) void fn_009c5f15(X86 *RECOMP_CTX c) {
    wr32(0xae61a0u, (uint32_t)(c->r[0]));  /* 009c5f15 MOV dword ptr [0xae61a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5f1a RET */
}
__attribute__((noinline)) void fn_009c5f20(X86 *RECOMP_CTX c) {
    {   /* 009c5f20 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5f25u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c5f20u; recomp_jump(c, 0x9c5f25u); return;
}
__attribute__((noinline)) void fn_009c5f25(X86 *RECOMP_CTX c) {
    wr32(0xae619cu, (uint32_t)(c->r[0]));  /* 009c5f25 MOV dword ptr [0xae619c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5f2a RET */
}
__attribute__((noinline)) void fn_009c5f30(X86 *RECOMP_CTX c) {
    {   /* 009c5f30 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5f35u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c5f30u; recomp_jump(c, 0x9c5f35u); return;
}
__attribute__((noinline)) void fn_009c5f35(X86 *RECOMP_CTX c) {
    wr32(0xae61a4u, (uint32_t)(c->r[0]));  /* 009c5f35 MOV dword ptr [0xae61a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5f3a RET */
}
__attribute__((noinline)) void fn_009c5f40(X86 *RECOMP_CTX c) {
    {   /* 009c5f40 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5f45u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c5f40u; recomp_jump(c, 0x9c5f45u); return;
}
__attribute__((noinline)) void fn_009c5f45(X86 *RECOMP_CTX c) {
    wr32(0xae6198u, (uint32_t)(c->r[0]));  /* 009c5f45 MOV dword ptr [0xae6198],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5f4a RET */
}
__attribute__((noinline)) void fn_009c5f50(X86 *RECOMP_CTX c) {
    {   /* 009c5f50 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5f55u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c5f50u; recomp_jump(c, 0x9c5f55u); return;
}
__attribute__((noinline)) void fn_009c5f55(X86 *RECOMP_CTX c) {
    wr32(0xae6184u, (uint32_t)(c->r[0]));  /* 009c5f55 MOV dword ptr [0xae6184],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5f5a RET */
}
__attribute__((noinline)) void fn_009c5f60(X86 *RECOMP_CTX c) {
    {   /* 009c5f60 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5f65u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c5f60u; recomp_jump(c, 0x9c5f65u); return;
}
__attribute__((noinline)) void fn_009c5f65(X86 *RECOMP_CTX c) {
    wr32(0xae61acu, (uint32_t)(c->r[0]));  /* 009c5f65 MOV dword ptr [0xae61ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5f6a RET */
}
__attribute__((noinline)) void fn_009c5f70(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae61b4u;  /* 009c5f70 MOV ECX,0xae61b4 */
    c->eip = 0x9c5f75u; recomp_jump(c, 0x6f0c20u); return;  /* 009c5f75 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c5f80(X86 *RECOMP_CTX c) {
    {   /* 009c5f80 PUSH 0x68cfd0 */
        uint32_t v_ = 0x68cfd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c5f85 PUSH 0x50525453 */
        uint32_t v_ = 0x50525453u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c5f8a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5f8fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c5f8au; recomp_jump(c, 0x9c5f8fu); return;
}
__attribute__((noinline)) void fn_009c5f8f(X86 *RECOMP_CTX c) {
    {   /* 009c5f8f ADD ESP,0x8 */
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
    wr8(0xae6168u, (uint8_t)((uint8_t)c->r[0]));  /* 009c5f92 MOV byte ptr [0xae6168],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5f97 RET */
}
__attribute__((noinline)) void fn_009c5fa0(X86 *RECOMP_CTX c) {
    {   /* 009c5fa0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5fa5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c5fa0u; recomp_jump(c, 0x9c5fa5u); return;
}
__attribute__((noinline)) void fn_009c5fa5(X86 *RECOMP_CTX c) {
    wr32(0xae61e8u, (uint32_t)(c->r[0]));  /* 009c5fa5 MOV dword ptr [0xae61e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5faa RET */
}
__attribute__((noinline)) void fn_009c5fb0(X86 *RECOMP_CTX c) {
    {   /* 009c5fb0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5fb5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c5fb0u; recomp_jump(c, 0x9c5fb5u); return;
}
__attribute__((noinline)) void fn_009c5fb5(X86 *RECOMP_CTX c) {
    wr32(0xae61ccu, (uint32_t)(c->r[0]));  /* 009c5fb5 MOV dword ptr [0xae61cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5fba RET */
}
__attribute__((noinline)) void fn_009c5fc0(X86 *RECOMP_CTX c) {
    {   /* 009c5fc0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5fc5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c5fc0u; recomp_jump(c, 0x9c5fc5u); return;
}
__attribute__((noinline)) void fn_009c5fc5(X86 *RECOMP_CTX c) {
    wr32(0xae61e4u, (uint32_t)(c->r[0]));  /* 009c5fc5 MOV dword ptr [0xae61e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5fca RET */
}
__attribute__((noinline)) void fn_009c5fd0(X86 *RECOMP_CTX c) {
    {   /* 009c5fd0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5fd5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c5fd0u; recomp_jump(c, 0x9c5fd5u); return;
}
__attribute__((noinline)) void fn_009c5fd5(X86 *RECOMP_CTX c) {
    wr32(0xae620cu, (uint32_t)(c->r[0]));  /* 009c5fd5 MOV dword ptr [0xae620c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5fda RET */
}
__attribute__((noinline)) void fn_009c5fe0(X86 *RECOMP_CTX c) {
    {   /* 009c5fe0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5fe5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c5fe0u; recomp_jump(c, 0x9c5fe5u); return;
}
__attribute__((noinline)) void fn_009c5fe5(X86 *RECOMP_CTX c) {
    wr32(0xae61f0u, (uint32_t)(c->r[0]));  /* 009c5fe5 MOV dword ptr [0xae61f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5fea RET */
}
__attribute__((noinline)) void fn_009c5ff0(X86 *RECOMP_CTX c) {
    {   /* 009c5ff0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c5ff5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c5ff0u; recomp_jump(c, 0x9c5ff5u); return;
}
__attribute__((noinline)) void fn_009c5ff5(X86 *RECOMP_CTX c) {
    wr32(0xae61c8u, (uint32_t)(c->r[0]));  /* 009c5ff5 MOV dword ptr [0xae61c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c5ffa RET */
}
__attribute__((noinline)) void fn_009c6000(X86 *RECOMP_CTX c) {
    {   /* 009c6000 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6005u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c6000u; recomp_jump(c, 0x9c6005u); return;
}
__attribute__((noinline)) void fn_009c6005(X86 *RECOMP_CTX c) {
    wr32(0xae6218u, (uint32_t)(c->r[0]));  /* 009c6005 MOV dword ptr [0xae6218],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c600a RET */
}
__attribute__((noinline)) void fn_009c6010(X86 *RECOMP_CTX c) {
    {   /* 009c6010 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6015u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c6010u; recomp_jump(c, 0x9c6015u); return;
}
__attribute__((noinline)) void fn_009c6015(X86 *RECOMP_CTX c) {
    wr32(0xae61d4u, (uint32_t)(c->r[0]));  /* 009c6015 MOV dword ptr [0xae61d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c601a RET */
}
__attribute__((noinline)) void fn_009c6020(X86 *RECOMP_CTX c) {
    {   /* 009c6020 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6025u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c6020u; recomp_jump(c, 0x9c6025u); return;
}
__attribute__((noinline)) void fn_009c6025(X86 *RECOMP_CTX c) {
    wr32(0xae61dcu, (uint32_t)(c->r[0]));  /* 009c6025 MOV dword ptr [0xae61dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c602a RET */
}
__attribute__((noinline)) void fn_009c6030(X86 *RECOMP_CTX c) {
    {   /* 009c6030 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6035u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c6030u; recomp_jump(c, 0x9c6035u); return;
}
__attribute__((noinline)) void fn_009c6035(X86 *RECOMP_CTX c) {
    wr32(0xae621cu, (uint32_t)(c->r[0]));  /* 009c6035 MOV dword ptr [0xae621c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c603a RET */
}
__attribute__((noinline)) void fn_009c6040(X86 *RECOMP_CTX c) {
    {   /* 009c6040 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6045u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c6040u; recomp_jump(c, 0x9c6045u); return;
}
__attribute__((noinline)) void fn_009c6045(X86 *RECOMP_CTX c) {
    wr32(0xae6204u, (uint32_t)(c->r[0]));  /* 009c6045 MOV dword ptr [0xae6204],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c604a RET */
}
__attribute__((noinline)) void fn_009c6050(X86 *RECOMP_CTX c) {
    {   /* 009c6050 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6055u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c6050u; recomp_jump(c, 0x9c6055u); return;
}
__attribute__((noinline)) void fn_009c6055(X86 *RECOMP_CTX c) {
    wr32(0xae61d8u, (uint32_t)(c->r[0]));  /* 009c6055 MOV dword ptr [0xae61d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c605a RET */
}
__attribute__((noinline)) void fn_009c6060(X86 *RECOMP_CTX c) {
    {   /* 009c6060 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6065u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c6060u; recomp_jump(c, 0x9c6065u); return;
}
__attribute__((noinline)) void fn_009c6065(X86 *RECOMP_CTX c) {
    wr32(0xae6214u, (uint32_t)(c->r[0]));  /* 009c6065 MOV dword ptr [0xae6214],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c606a RET */
}
__attribute__((noinline)) void fn_009c6070(X86 *RECOMP_CTX c) {
    {   /* 009c6070 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6075u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c6070u; recomp_jump(c, 0x9c6075u); return;
}
__attribute__((noinline)) void fn_009c6075(X86 *RECOMP_CTX c) {
    wr32(0xae61d0u, (uint32_t)(c->r[0]));  /* 009c6075 MOV dword ptr [0xae61d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c607a RET */
}
__attribute__((noinline)) void fn_009c6080(X86 *RECOMP_CTX c) {
    {   /* 009c6080 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6085u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c6080u; recomp_jump(c, 0x9c6085u); return;
}
__attribute__((noinline)) void fn_009c6085(X86 *RECOMP_CTX c) {
    wr32(0xae61ecu, (uint32_t)(c->r[0]));  /* 009c6085 MOV dword ptr [0xae61ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c608a RET */
}
__attribute__((noinline)) void fn_009c6090(X86 *RECOMP_CTX c) {
    {   /* 009c6090 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6095u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c6090u; recomp_jump(c, 0x9c6095u); return;
}
__attribute__((noinline)) void fn_009c6095(X86 *RECOMP_CTX c) {
    wr32(0xae61fcu, (uint32_t)(c->r[0]));  /* 009c6095 MOV dword ptr [0xae61fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c609a RET */
}
__attribute__((noinline)) void fn_009c60a0(X86 *RECOMP_CTX c) {
    {   /* 009c60a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c60a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c60a0u; recomp_jump(c, 0x9c60a5u); return;
}
__attribute__((noinline)) void fn_009c60a5(X86 *RECOMP_CTX c) {
    wr32(0xae61f8u, (uint32_t)(c->r[0]));  /* 009c60a5 MOV dword ptr [0xae61f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c60aa RET */
}
__attribute__((noinline)) void fn_009c60b0(X86 *RECOMP_CTX c) {
    {   /* 009c60b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c60b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c60b0u; recomp_jump(c, 0x9c60b5u); return;
}
__attribute__((noinline)) void fn_009c60b5(X86 *RECOMP_CTX c) {
    wr32(0xae6200u, (uint32_t)(c->r[0]));  /* 009c60b5 MOV dword ptr [0xae6200],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c60ba RET */
}
__attribute__((noinline)) void fn_009c60c0(X86 *RECOMP_CTX c) {
    {   /* 009c60c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c60c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c60c0u; recomp_jump(c, 0x9c60c5u); return;
}
__attribute__((noinline)) void fn_009c60c5(X86 *RECOMP_CTX c) {
    wr32(0xae61f4u, (uint32_t)(c->r[0]));  /* 009c60c5 MOV dword ptr [0xae61f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c60ca RET */
}
__attribute__((noinline)) void fn_009c60d0(X86 *RECOMP_CTX c) {
    {   /* 009c60d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c60d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c60d0u; recomp_jump(c, 0x9c60d5u); return;
}
__attribute__((noinline)) void fn_009c60d5(X86 *RECOMP_CTX c) {
    wr32(0xae61e0u, (uint32_t)(c->r[0]));  /* 009c60d5 MOV dword ptr [0xae61e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c60da RET */
}
__attribute__((noinline)) void fn_009c60e0(X86 *RECOMP_CTX c) {
    {   /* 009c60e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c60e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c60e0u; recomp_jump(c, 0x9c60e5u); return;
}
__attribute__((noinline)) void fn_009c60e5(X86 *RECOMP_CTX c) {
    wr32(0xae6208u, (uint32_t)(c->r[0]));  /* 009c60e5 MOV dword ptr [0xae6208],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c60ea RET */
}
__attribute__((noinline)) void fn_009c60f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae6210u;  /* 009c60f0 MOV ECX,0xae6210 */
    c->eip = 0x9c60f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c60f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c6100(X86 *RECOMP_CTX c) {
    {   /* 009c6100 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6105u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c6100u; recomp_jump(c, 0x9c6105u); return;
}
__attribute__((noinline)) void fn_009c6105(X86 *RECOMP_CTX c) {
    wr32(0xae6244u, (uint32_t)(c->r[0]));  /* 009c6105 MOV dword ptr [0xae6244],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c610a RET */
}
__attribute__((noinline)) void fn_009c6110(X86 *RECOMP_CTX c) {
    {   /* 009c6110 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6115u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c6110u; recomp_jump(c, 0x9c6115u); return;
}
__attribute__((noinline)) void fn_009c6115(X86 *RECOMP_CTX c) {
    wr32(0xae6228u, (uint32_t)(c->r[0]));  /* 009c6115 MOV dword ptr [0xae6228],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c611a RET */
}
__attribute__((noinline)) void fn_009c6120(X86 *RECOMP_CTX c) {
    {   /* 009c6120 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6125u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c6120u; recomp_jump(c, 0x9c6125u); return;
}
__attribute__((noinline)) void fn_009c6125(X86 *RECOMP_CTX c) {
    wr32(0xae6240u, (uint32_t)(c->r[0]));  /* 009c6125 MOV dword ptr [0xae6240],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c612a RET */
}
__attribute__((noinline)) void fn_009c6130(X86 *RECOMP_CTX c) {
    {   /* 009c6130 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6135u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c6130u; recomp_jump(c, 0x9c6135u); return;
}
__attribute__((noinline)) void fn_009c6135(X86 *RECOMP_CTX c) {
    wr32(0xae6268u, (uint32_t)(c->r[0]));  /* 009c6135 MOV dword ptr [0xae6268],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c613a RET */
}
__attribute__((noinline)) void fn_009c6140(X86 *RECOMP_CTX c) {
    {   /* 009c6140 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6145u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c6140u; recomp_jump(c, 0x9c6145u); return;
}
__attribute__((noinline)) void fn_009c6145(X86 *RECOMP_CTX c) {
    wr32(0xae624cu, (uint32_t)(c->r[0]));  /* 009c6145 MOV dword ptr [0xae624c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c614a RET */
}
__attribute__((noinline)) void fn_009c6150(X86 *RECOMP_CTX c) {
    {   /* 009c6150 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6155u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c6150u; recomp_jump(c, 0x9c6155u); return;
}
__attribute__((noinline)) void fn_009c6155(X86 *RECOMP_CTX c) {
    wr32(0xae6220u, (uint32_t)(c->r[0]));  /* 009c6155 MOV dword ptr [0xae6220],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c615a RET */
}
__attribute__((noinline)) void fn_009c6160(X86 *RECOMP_CTX c) {
    {   /* 009c6160 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6165u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c6160u; recomp_jump(c, 0x9c6165u); return;
}
__attribute__((noinline)) void fn_009c6165(X86 *RECOMP_CTX c) {
    wr32(0xae6274u, (uint32_t)(c->r[0]));  /* 009c6165 MOV dword ptr [0xae6274],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c616a RET */
}
__attribute__((noinline)) void fn_009c6170(X86 *RECOMP_CTX c) {
    {   /* 009c6170 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6175u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c6170u; recomp_jump(c, 0x9c6175u); return;
}
__attribute__((noinline)) void fn_009c6175(X86 *RECOMP_CTX c) {
    wr32(0xae6230u, (uint32_t)(c->r[0]));  /* 009c6175 MOV dword ptr [0xae6230],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c617a RET */
}
__attribute__((noinline)) void fn_009c6180(X86 *RECOMP_CTX c) {
    {   /* 009c6180 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6185u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c6180u; recomp_jump(c, 0x9c6185u); return;
}
__attribute__((noinline)) void fn_009c6185(X86 *RECOMP_CTX c) {
    wr32(0xae6238u, (uint32_t)(c->r[0]));  /* 009c6185 MOV dword ptr [0xae6238],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c618a RET */
}
__attribute__((noinline)) void fn_009c6190(X86 *RECOMP_CTX c) {
    {   /* 009c6190 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6195u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c6190u; recomp_jump(c, 0x9c6195u); return;
}
__attribute__((noinline)) void fn_009c6195(X86 *RECOMP_CTX c) {
    wr32(0xae6278u, (uint32_t)(c->r[0]));  /* 009c6195 MOV dword ptr [0xae6278],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c619a RET */
}
__attribute__((noinline)) void fn_009c61a0(X86 *RECOMP_CTX c) {
    {   /* 009c61a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c61a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c61a0u; recomp_jump(c, 0x9c61a5u); return;
}
__attribute__((noinline)) void fn_009c61a5(X86 *RECOMP_CTX c) {
    wr32(0xae6260u, (uint32_t)(c->r[0]));  /* 009c61a5 MOV dword ptr [0xae6260],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c61aa RET */
}
__attribute__((noinline)) void fn_009c61b0(X86 *RECOMP_CTX c) {
    {   /* 009c61b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c61b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c61b0u; recomp_jump(c, 0x9c61b5u); return;
}
__attribute__((noinline)) void fn_009c61b5(X86 *RECOMP_CTX c) {
    wr32(0xae6234u, (uint32_t)(c->r[0]));  /* 009c61b5 MOV dword ptr [0xae6234],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c61ba RET */
}
__attribute__((noinline)) void fn_009c61c0(X86 *RECOMP_CTX c) {
    {   /* 009c61c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c61c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c61c0u; recomp_jump(c, 0x9c61c5u); return;
}
__attribute__((noinline)) void fn_009c61c5(X86 *RECOMP_CTX c) {
    wr32(0xae6270u, (uint32_t)(c->r[0]));  /* 009c61c5 MOV dword ptr [0xae6270],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c61ca RET */
}
__attribute__((noinline)) void fn_009c61d0(X86 *RECOMP_CTX c) {
    {   /* 009c61d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c61d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c61d0u; recomp_jump(c, 0x9c61d5u); return;
}
__attribute__((noinline)) void fn_009c61d5(X86 *RECOMP_CTX c) {
    wr32(0xae622cu, (uint32_t)(c->r[0]));  /* 009c61d5 MOV dword ptr [0xae622c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c61da RET */
}
__attribute__((noinline)) void fn_009c61e0(X86 *RECOMP_CTX c) {
    {   /* 009c61e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c61e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c61e0u; recomp_jump(c, 0x9c61e5u); return;
}
__attribute__((noinline)) void fn_009c61e5(X86 *RECOMP_CTX c) {
    wr32(0xae6248u, (uint32_t)(c->r[0]));  /* 009c61e5 MOV dword ptr [0xae6248],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c61ea RET */
}
__attribute__((noinline)) void fn_009c61f0(X86 *RECOMP_CTX c) {
    {   /* 009c61f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c61f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c61f0u; recomp_jump(c, 0x9c61f5u); return;
}
__attribute__((noinline)) void fn_009c61f5(X86 *RECOMP_CTX c) {
    wr32(0xae6258u, (uint32_t)(c->r[0]));  /* 009c61f5 MOV dword ptr [0xae6258],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c61fa RET */
}
__attribute__((noinline)) void fn_009c6200(X86 *RECOMP_CTX c) {
    {   /* 009c6200 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6205u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c6200u; recomp_jump(c, 0x9c6205u); return;
}
__attribute__((noinline)) void fn_009c6205(X86 *RECOMP_CTX c) {
    wr32(0xae6254u, (uint32_t)(c->r[0]));  /* 009c6205 MOV dword ptr [0xae6254],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c620a RET */
}
__attribute__((noinline)) void fn_009c6210(X86 *RECOMP_CTX c) {
    {   /* 009c6210 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6215u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c6210u; recomp_jump(c, 0x9c6215u); return;
}
__attribute__((noinline)) void fn_009c6215(X86 *RECOMP_CTX c) {
    wr32(0xae625cu, (uint32_t)(c->r[0]));  /* 009c6215 MOV dword ptr [0xae625c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c621a RET */
}
__attribute__((noinline)) void fn_009c6220(X86 *RECOMP_CTX c) {
    {   /* 009c6220 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6225u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c6220u; recomp_jump(c, 0x9c6225u); return;
}
__attribute__((noinline)) void fn_009c6225(X86 *RECOMP_CTX c) {
    wr32(0xae6250u, (uint32_t)(c->r[0]));  /* 009c6225 MOV dword ptr [0xae6250],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c622a RET */
}
__attribute__((noinline)) void fn_009c6230(X86 *RECOMP_CTX c) {
    {   /* 009c6230 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6235u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c6230u; recomp_jump(c, 0x9c6235u); return;
}
__attribute__((noinline)) void fn_009c6235(X86 *RECOMP_CTX c) {
    wr32(0xae623cu, (uint32_t)(c->r[0]));  /* 009c6235 MOV dword ptr [0xae623c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c623a RET */
}
__attribute__((noinline)) void fn_009c6240(X86 *RECOMP_CTX c) {
    {   /* 009c6240 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6245u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c6240u; recomp_jump(c, 0x9c6245u); return;
}
__attribute__((noinline)) void fn_009c6245(X86 *RECOMP_CTX c) {
    wr32(0xae6264u, (uint32_t)(c->r[0]));  /* 009c6245 MOV dword ptr [0xae6264],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c624a RET */
}
__attribute__((noinline)) void fn_009c6250(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae626cu;  /* 009c6250 MOV ECX,0xae626c */
    c->eip = 0x9c6255u; recomp_jump(c, 0x6f0c20u); return;  /* 009c6255 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c6260(X86 *RECOMP_CTX c) {
    {   /* 009c6260 PUSH 0x68e8d0 */
        uint32_t v_ = 0x68e8d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6265 PUSH 0x47445553 */
        uint32_t v_ = 0x47445553u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c626a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c626fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c626au; recomp_jump(c, 0x9c626fu); return;
}
__attribute__((noinline)) void fn_009c626f(X86 *RECOMP_CTX c) {
    {   /* 009c626f ADD ESP,0x8 */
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
    wr8(0xae6224u, (uint8_t)((uint8_t)c->r[0]));  /* 009c6272 MOV byte ptr [0xae6224],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6277 RET */
}
__attribute__((noinline)) void fn_009c6280(X86 *RECOMP_CTX c) {
    {   /* 009c6280 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6285u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c6280u; recomp_jump(c, 0x9c6285u); return;
}
__attribute__((noinline)) void fn_009c6285(X86 *RECOMP_CTX c) {
    wr32(0xae629cu, (uint32_t)(c->r[0]));  /* 009c6285 MOV dword ptr [0xae629c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c628a RET */
}
__attribute__((noinline)) void fn_009c6290(X86 *RECOMP_CTX c) {
    {   /* 009c6290 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6295u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c6290u; recomp_jump(c, 0x9c6295u); return;
}
__attribute__((noinline)) void fn_009c6295(X86 *RECOMP_CTX c) {
    wr32(0xae6280u, (uint32_t)(c->r[0]));  /* 009c6295 MOV dword ptr [0xae6280],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c629a RET */
}
__attribute__((noinline)) void fn_009c62a0(X86 *RECOMP_CTX c) {
    {   /* 009c62a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c62a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c62a0u; recomp_jump(c, 0x9c62a5u); return;
}
__attribute__((noinline)) void fn_009c62a5(X86 *RECOMP_CTX c) {
    wr32(0xae6298u, (uint32_t)(c->r[0]));  /* 009c62a5 MOV dword ptr [0xae6298],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c62aa RET */
}
__attribute__((noinline)) void fn_009c62b0(X86 *RECOMP_CTX c) {
    {   /* 009c62b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c62b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c62b0u; recomp_jump(c, 0x9c62b5u); return;
}
__attribute__((noinline)) void fn_009c62b5(X86 *RECOMP_CTX c) {
    wr32(0xae62c4u, (uint32_t)(c->r[0]));  /* 009c62b5 MOV dword ptr [0xae62c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c62ba RET */
}
__attribute__((noinline)) void fn_009c62c0(X86 *RECOMP_CTX c) {
    {   /* 009c62c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c62c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c62c0u; recomp_jump(c, 0x9c62c5u); return;
}
__attribute__((noinline)) void fn_009c62c5(X86 *RECOMP_CTX c) {
    wr32(0xae62a4u, (uint32_t)(c->r[0]));  /* 009c62c5 MOV dword ptr [0xae62a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c62ca RET */
}
__attribute__((noinline)) void fn_009c62d0(X86 *RECOMP_CTX c) {
    {   /* 009c62d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c62d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c62d0u; recomp_jump(c, 0x9c62d5u); return;
}
__attribute__((noinline)) void fn_009c62d5(X86 *RECOMP_CTX c) {
    wr32(0xae627cu, (uint32_t)(c->r[0]));  /* 009c62d5 MOV dword ptr [0xae627c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c62da RET */
}
__attribute__((noinline)) void fn_009c62e0(X86 *RECOMP_CTX c) {
    {   /* 009c62e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c62e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c62e0u; recomp_jump(c, 0x9c62e5u); return;
}
__attribute__((noinline)) void fn_009c62e5(X86 *RECOMP_CTX c) {
    wr32(0xae62d0u, (uint32_t)(c->r[0]));  /* 009c62e5 MOV dword ptr [0xae62d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c62ea RET */
}
__attribute__((noinline)) void fn_009c62f0(X86 *RECOMP_CTX c) {
    {   /* 009c62f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c62f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c62f0u; recomp_jump(c, 0x9c62f5u); return;
}
__attribute__((noinline)) void fn_009c62f5(X86 *RECOMP_CTX c) {
    wr32(0xae6288u, (uint32_t)(c->r[0]));  /* 009c62f5 MOV dword ptr [0xae6288],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c62fa RET */
}
__attribute__((noinline)) void fn_009c6300(X86 *RECOMP_CTX c) {
    {   /* 009c6300 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6305u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c6300u; recomp_jump(c, 0x9c6305u); return;
}
__attribute__((noinline)) void fn_009c6305(X86 *RECOMP_CTX c) {
    wr32(0xae6290u, (uint32_t)(c->r[0]));  /* 009c6305 MOV dword ptr [0xae6290],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c630a RET */
}
__attribute__((noinline)) void fn_009c6310(X86 *RECOMP_CTX c) {
    {   /* 009c6310 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6315u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c6310u; recomp_jump(c, 0x9c6315u); return;
}
__attribute__((noinline)) void fn_009c6315(X86 *RECOMP_CTX c) {
    wr32(0xae62d4u, (uint32_t)(c->r[0]));  /* 009c6315 MOV dword ptr [0xae62d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c631a RET */
}
__attribute__((noinline)) void fn_009c6320(X86 *RECOMP_CTX c) {
    {   /* 009c6320 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6325u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c6320u; recomp_jump(c, 0x9c6325u); return;
}
__attribute__((noinline)) void fn_009c6325(X86 *RECOMP_CTX c) {
    wr32(0xae62bcu, (uint32_t)(c->r[0]));  /* 009c6325 MOV dword ptr [0xae62bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c632a RET */
}
__attribute__((noinline)) void fn_009c6330(X86 *RECOMP_CTX c) {
    {   /* 009c6330 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6335u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c6330u; recomp_jump(c, 0x9c6335u); return;
}
__attribute__((noinline)) void fn_009c6335(X86 *RECOMP_CTX c) {
    wr32(0xae628cu, (uint32_t)(c->r[0]));  /* 009c6335 MOV dword ptr [0xae628c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c633a RET */
}
__attribute__((noinline)) void fn_009c6340(X86 *RECOMP_CTX c) {
    {   /* 009c6340 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6345u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c6340u; recomp_jump(c, 0x9c6345u); return;
}
__attribute__((noinline)) void fn_009c6345(X86 *RECOMP_CTX c) {
    wr32(0xae62ccu, (uint32_t)(c->r[0]));  /* 009c6345 MOV dword ptr [0xae62cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c634a RET */
}
__attribute__((noinline)) void fn_009c6350(X86 *RECOMP_CTX c) {
    {   /* 009c6350 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6355u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c6350u; recomp_jump(c, 0x9c6355u); return;
}
__attribute__((noinline)) void fn_009c6355(X86 *RECOMP_CTX c) {
    wr32(0xae6284u, (uint32_t)(c->r[0]));  /* 009c6355 MOV dword ptr [0xae6284],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c635a RET */
}
__attribute__((noinline)) void fn_009c6360(X86 *RECOMP_CTX c) {
    {   /* 009c6360 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6365u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c6360u; recomp_jump(c, 0x9c6365u); return;
}
__attribute__((noinline)) void fn_009c6365(X86 *RECOMP_CTX c) {
    wr32(0xae62a0u, (uint32_t)(c->r[0]));  /* 009c6365 MOV dword ptr [0xae62a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c636a RET */
}
__attribute__((noinline)) void fn_009c6370(X86 *RECOMP_CTX c) {
    {   /* 009c6370 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6375u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c6370u; recomp_jump(c, 0x9c6375u); return;
}
__attribute__((noinline)) void fn_009c6375(X86 *RECOMP_CTX c) {
    wr32(0xae62b0u, (uint32_t)(c->r[0]));  /* 009c6375 MOV dword ptr [0xae62b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c637a RET */
}
__attribute__((noinline)) void fn_009c6380(X86 *RECOMP_CTX c) {
    {   /* 009c6380 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6385u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c6380u; recomp_jump(c, 0x9c6385u); return;
}
__attribute__((noinline)) void fn_009c6385(X86 *RECOMP_CTX c) {
    wr32(0xae62acu, (uint32_t)(c->r[0]));  /* 009c6385 MOV dword ptr [0xae62ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c638a RET */
}
__attribute__((noinline)) void fn_009c6390(X86 *RECOMP_CTX c) {
    {   /* 009c6390 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6395u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c6390u; recomp_jump(c, 0x9c6395u); return;
}
__attribute__((noinline)) void fn_009c6395(X86 *RECOMP_CTX c) {
    wr32(0xae62b8u, (uint32_t)(c->r[0]));  /* 009c6395 MOV dword ptr [0xae62b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c639a RET */
}
__attribute__((noinline)) void fn_009c63a0(X86 *RECOMP_CTX c) {
    {   /* 009c63a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c63a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c63a0u; recomp_jump(c, 0x9c63a5u); return;
}
__attribute__((noinline)) void fn_009c63a5(X86 *RECOMP_CTX c) {
    wr32(0xae62a8u, (uint32_t)(c->r[0]));  /* 009c63a5 MOV dword ptr [0xae62a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c63aa RET */
}
__attribute__((noinline)) void fn_009c63b0(X86 *RECOMP_CTX c) {
    {   /* 009c63b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c63b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c63b0u; recomp_jump(c, 0x9c63b5u); return;
}
__attribute__((noinline)) void fn_009c63b5(X86 *RECOMP_CTX c) {
    wr32(0xae6294u, (uint32_t)(c->r[0]));  /* 009c63b5 MOV dword ptr [0xae6294],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c63ba RET */
}
__attribute__((noinline)) void fn_009c63c0(X86 *RECOMP_CTX c) {
    {   /* 009c63c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c63c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c63c0u; recomp_jump(c, 0x9c63c5u); return;
}
__attribute__((noinline)) void fn_009c63c5(X86 *RECOMP_CTX c) {
    wr32(0xae62c0u, (uint32_t)(c->r[0]));  /* 009c63c5 MOV dword ptr [0xae62c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c63ca RET */
}
__attribute__((noinline)) void fn_009c63d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae62c8u;  /* 009c63d0 MOV ECX,0xae62c8 */
    c->eip = 0x9c63d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c63d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c63e0(X86 *RECOMP_CTX c) {
    {   /* 009c63e0 PUSH 0x68f5c0 */
        uint32_t v_ = 0x68f5c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c63e5 PUSH 0x454c4554 */
        uint32_t v_ = 0x454c4554u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c63ea CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c63efu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c63eau; recomp_jump(c, 0x9c63efu); return;
}
__attribute__((noinline)) void fn_009c63ef(X86 *RECOMP_CTX c) {
    {   /* 009c63ef ADD ESP,0x8 */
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
    wr8(0xae62b4u, (uint8_t)((uint8_t)c->r[0]));  /* 009c63f2 MOV byte ptr [0xae62b4],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c63f7 RET */
}
__attribute__((noinline)) void fn_009c6400(X86 *RECOMP_CTX c) {
    {   /* 009c6400 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6405u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c6400u; recomp_jump(c, 0x9c6405u); return;
}
__attribute__((noinline)) void fn_009c6405(X86 *RECOMP_CTX c) {
    wr32(0xae62f8u, (uint32_t)(c->r[0]));  /* 009c6405 MOV dword ptr [0xae62f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c640a RET */
}
__attribute__((noinline)) void fn_009c6410(X86 *RECOMP_CTX c) {
    {   /* 009c6410 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6415u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c6410u; recomp_jump(c, 0x9c6415u); return;
}
__attribute__((noinline)) void fn_009c6415(X86 *RECOMP_CTX c) {
    wr32(0xae62dcu, (uint32_t)(c->r[0]));  /* 009c6415 MOV dword ptr [0xae62dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c641a RET */
}
__attribute__((noinline)) void fn_009c6420(X86 *RECOMP_CTX c) {
    {   /* 009c6420 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6425u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c6420u; recomp_jump(c, 0x9c6425u); return;
}
__attribute__((noinline)) void fn_009c6425(X86 *RECOMP_CTX c) {
    wr32(0xae62f4u, (uint32_t)(c->r[0]));  /* 009c6425 MOV dword ptr [0xae62f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c642a RET */
}
__attribute__((noinline)) void fn_009c6430(X86 *RECOMP_CTX c) {
    {   /* 009c6430 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6435u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c6430u; recomp_jump(c, 0x9c6435u); return;
}
__attribute__((noinline)) void fn_009c6435(X86 *RECOMP_CTX c) {
    wr32(0xae631cu, (uint32_t)(c->r[0]));  /* 009c6435 MOV dword ptr [0xae631c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c643a RET */
}
__attribute__((noinline)) void fn_009c6440(X86 *RECOMP_CTX c) {
    {   /* 009c6440 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6445u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c6440u; recomp_jump(c, 0x9c6445u); return;
}
__attribute__((noinline)) void fn_009c6445(X86 *RECOMP_CTX c) {
    wr32(0xae6300u, (uint32_t)(c->r[0]));  /* 009c6445 MOV dword ptr [0xae6300],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c644a RET */
}
__attribute__((noinline)) void fn_009c6450(X86 *RECOMP_CTX c) {
    {   /* 009c6450 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6455u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c6450u; recomp_jump(c, 0x9c6455u); return;
}
__attribute__((noinline)) void fn_009c6455(X86 *RECOMP_CTX c) {
    wr32(0xae62d8u, (uint32_t)(c->r[0]));  /* 009c6455 MOV dword ptr [0xae62d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c645a RET */
}
__attribute__((noinline)) void fn_009c6460(X86 *RECOMP_CTX c) {
    {   /* 009c6460 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6465u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c6460u; recomp_jump(c, 0x9c6465u); return;
}
__attribute__((noinline)) void fn_009c6465(X86 *RECOMP_CTX c) {
    wr32(0xae6328u, (uint32_t)(c->r[0]));  /* 009c6465 MOV dword ptr [0xae6328],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c646a RET */
}
__attribute__((noinline)) void fn_009c6470(X86 *RECOMP_CTX c) {
    {   /* 009c6470 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6475u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c6470u; recomp_jump(c, 0x9c6475u); return;
}
__attribute__((noinline)) void fn_009c6475(X86 *RECOMP_CTX c) {
    wr32(0xae62e4u, (uint32_t)(c->r[0]));  /* 009c6475 MOV dword ptr [0xae62e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c647a RET */
}
__attribute__((noinline)) void fn_009c6480(X86 *RECOMP_CTX c) {
    {   /* 009c6480 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6485u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c6480u; recomp_jump(c, 0x9c6485u); return;
}
__attribute__((noinline)) void fn_009c6485(X86 *RECOMP_CTX c) {
    wr32(0xae62ecu, (uint32_t)(c->r[0]));  /* 009c6485 MOV dword ptr [0xae62ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c648a RET */
}
__attribute__((noinline)) void fn_009c6490(X86 *RECOMP_CTX c) {
    {   /* 009c6490 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6495u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c6490u; recomp_jump(c, 0x9c6495u); return;
}
__attribute__((noinline)) void fn_009c6495(X86 *RECOMP_CTX c) {
    wr32(0xae632cu, (uint32_t)(c->r[0]));  /* 009c6495 MOV dword ptr [0xae632c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c649a RET */
}
__attribute__((noinline)) void fn_009c64a0(X86 *RECOMP_CTX c) {
    {   /* 009c64a0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c64a5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c64a0u; recomp_jump(c, 0x9c64a5u); return;
}
__attribute__((noinline)) void fn_009c64a5(X86 *RECOMP_CTX c) {
    wr32(0xae6314u, (uint32_t)(c->r[0]));  /* 009c64a5 MOV dword ptr [0xae6314],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c64aa RET */
}
__attribute__((noinline)) void fn_009c64b0(X86 *RECOMP_CTX c) {
    {   /* 009c64b0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c64b5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c64b0u; recomp_jump(c, 0x9c64b5u); return;
}
__attribute__((noinline)) void fn_009c64b5(X86 *RECOMP_CTX c) {
    wr32(0xae62e8u, (uint32_t)(c->r[0]));  /* 009c64b5 MOV dword ptr [0xae62e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c64ba RET */
}
__attribute__((noinline)) void fn_009c64c0(X86 *RECOMP_CTX c) {
    {   /* 009c64c0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c64c5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c64c0u; recomp_jump(c, 0x9c64c5u); return;
}
__attribute__((noinline)) void fn_009c64c5(X86 *RECOMP_CTX c) {
    wr32(0xae6324u, (uint32_t)(c->r[0]));  /* 009c64c5 MOV dword ptr [0xae6324],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c64ca RET */
}
__attribute__((noinline)) void fn_009c64d0(X86 *RECOMP_CTX c) {
    {   /* 009c64d0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c64d5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c64d0u; recomp_jump(c, 0x9c64d5u); return;
}
__attribute__((noinline)) void fn_009c64d5(X86 *RECOMP_CTX c) {
    wr32(0xae62e0u, (uint32_t)(c->r[0]));  /* 009c64d5 MOV dword ptr [0xae62e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c64da RET */
}
__attribute__((noinline)) void fn_009c64e0(X86 *RECOMP_CTX c) {
    {   /* 009c64e0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c64e5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c64e0u; recomp_jump(c, 0x9c64e5u); return;
}
__attribute__((noinline)) void fn_009c64e5(X86 *RECOMP_CTX c) {
    wr32(0xae62fcu, (uint32_t)(c->r[0]));  /* 009c64e5 MOV dword ptr [0xae62fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c64ea RET */
}
__attribute__((noinline)) void fn_009c64f0(X86 *RECOMP_CTX c) {
    {   /* 009c64f0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c64f5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c64f0u; recomp_jump(c, 0x9c64f5u); return;
}
__attribute__((noinline)) void fn_009c64f5(X86 *RECOMP_CTX c) {
    wr32(0xae630cu, (uint32_t)(c->r[0]));  /* 009c64f5 MOV dword ptr [0xae630c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c64fa RET */
}
__attribute__((noinline)) void fn_009c6500(X86 *RECOMP_CTX c) {
    {   /* 009c6500 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6505u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c6500u; recomp_jump(c, 0x9c6505u); return;
}
__attribute__((noinline)) void fn_009c6505(X86 *RECOMP_CTX c) {
    wr32(0xae6308u, (uint32_t)(c->r[0]));  /* 009c6505 MOV dword ptr [0xae6308],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c650a RET */
}
__attribute__((noinline)) void fn_009c6510(X86 *RECOMP_CTX c) {
    {   /* 009c6510 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6515u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c6510u; recomp_jump(c, 0x9c6515u); return;
}
__attribute__((noinline)) void fn_009c6515(X86 *RECOMP_CTX c) {
    wr32(0xae6310u, (uint32_t)(c->r[0]));  /* 009c6515 MOV dword ptr [0xae6310],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c651a RET */
}
__attribute__((noinline)) void fn_009c6520(X86 *RECOMP_CTX c) {
    {   /* 009c6520 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6525u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c6520u; recomp_jump(c, 0x9c6525u); return;
}
__attribute__((noinline)) void fn_009c6525(X86 *RECOMP_CTX c) {
    wr32(0xae6304u, (uint32_t)(c->r[0]));  /* 009c6525 MOV dword ptr [0xae6304],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c652a RET */
}
__attribute__((noinline)) void fn_009c6530(X86 *RECOMP_CTX c) {
    {   /* 009c6530 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6535u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c6530u; recomp_jump(c, 0x9c6535u); return;
}
__attribute__((noinline)) void fn_009c6535(X86 *RECOMP_CTX c) {
    wr32(0xae62f0u, (uint32_t)(c->r[0]));  /* 009c6535 MOV dword ptr [0xae62f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c653a RET */
}
__attribute__((noinline)) void fn_009c6540(X86 *RECOMP_CTX c) {
    {   /* 009c6540 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6545u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c6540u; recomp_jump(c, 0x9c6545u); return;
}
__attribute__((noinline)) void fn_009c6545(X86 *RECOMP_CTX c) {
    wr32(0xae6318u, (uint32_t)(c->r[0]));  /* 009c6545 MOV dword ptr [0xae6318],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c654a RET */
}
__attribute__((noinline)) void fn_009c6550(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae6320u;  /* 009c6550 MOV ECX,0xae6320 */
    c->eip = 0x9c6555u; recomp_jump(c, 0x6f0c20u); return;  /* 009c6555 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c6560(X86 *RECOMP_CTX c) {
    {   /* 009c6560 PUSH 0x68fc30 */
        uint32_t v_ = 0x68fc30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6565 PUSH 0x4e525554 */
        uint32_t v_ = 0x4e525554u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c656a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c656fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c656au; recomp_jump(c, 0x9c656fu); return;
}
__attribute__((noinline)) void fn_009c656f(X86 *RECOMP_CTX c) {
    {   /* 009c656f ADD ESP,0x8 */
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
    wr8(0xae6330u, (uint8_t)((uint8_t)c->r[0]));  /* 009c6572 MOV byte ptr [0xae6330],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6577 RET */
}
__attribute__((noinline)) void fn_009c6580(X86 *RECOMP_CTX c) {
    {   /* 009c6580 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6585u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c6580u; recomp_jump(c, 0x9c6585u); return;
}
__attribute__((noinline)) void fn_009c6585(X86 *RECOMP_CTX c) {
    wr32(0xae6354u, (uint32_t)(c->r[0]));  /* 009c6585 MOV dword ptr [0xae6354],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c658a RET */
}
__attribute__((noinline)) void fn_009c6590(X86 *RECOMP_CTX c) {
    {   /* 009c6590 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6595u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c6590u; recomp_jump(c, 0x9c6595u); return;
}
__attribute__((noinline)) void fn_009c6595(X86 *RECOMP_CTX c) {
    wr32(0xae6338u, (uint32_t)(c->r[0]));  /* 009c6595 MOV dword ptr [0xae6338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c659a RET */
}
__attribute__((noinline)) void fn_009c65a0(X86 *RECOMP_CTX c) {
    {   /* 009c65a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c65a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c65a0u; recomp_jump(c, 0x9c65a5u); return;
}
__attribute__((noinline)) void fn_009c65a5(X86 *RECOMP_CTX c) {
    wr32(0xae6350u, (uint32_t)(c->r[0]));  /* 009c65a5 MOV dword ptr [0xae6350],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c65aa RET */
}
__attribute__((noinline)) void fn_009c65b0(X86 *RECOMP_CTX c) {
    {   /* 009c65b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c65b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c65b0u; recomp_jump(c, 0x9c65b5u); return;
}
__attribute__((noinline)) void fn_009c65b5(X86 *RECOMP_CTX c) {
    wr32(0xae6378u, (uint32_t)(c->r[0]));  /* 009c65b5 MOV dword ptr [0xae6378],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c65ba RET */
}
__attribute__((noinline)) void fn_009c65c0(X86 *RECOMP_CTX c) {
    {   /* 009c65c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c65c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c65c0u; recomp_jump(c, 0x9c65c5u); return;
}
__attribute__((noinline)) void fn_009c65c5(X86 *RECOMP_CTX c) {
    wr32(0xae635cu, (uint32_t)(c->r[0]));  /* 009c65c5 MOV dword ptr [0xae635c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c65ca RET */
}
__attribute__((noinline)) void fn_009c65d0(X86 *RECOMP_CTX c) {
    {   /* 009c65d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c65d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c65d0u; recomp_jump(c, 0x9c65d5u); return;
}
__attribute__((noinline)) void fn_009c65d5(X86 *RECOMP_CTX c) {
    wr32(0xae6334u, (uint32_t)(c->r[0]));  /* 009c65d5 MOV dword ptr [0xae6334],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c65da RET */
}
__attribute__((noinline)) void fn_009c65e0(X86 *RECOMP_CTX c) {
    {   /* 009c65e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c65e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c65e0u; recomp_jump(c, 0x9c65e5u); return;
}
__attribute__((noinline)) void fn_009c65e5(X86 *RECOMP_CTX c) {
    wr32(0xae6384u, (uint32_t)(c->r[0]));  /* 009c65e5 MOV dword ptr [0xae6384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c65ea RET */
}
__attribute__((noinline)) void fn_009c65f0(X86 *RECOMP_CTX c) {
    {   /* 009c65f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c65f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c65f0u; recomp_jump(c, 0x9c65f5u); return;
}
__attribute__((noinline)) void fn_009c65f5(X86 *RECOMP_CTX c) {
    wr32(0xae6340u, (uint32_t)(c->r[0]));  /* 009c65f5 MOV dword ptr [0xae6340],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c65fa RET */
}
__attribute__((noinline)) void fn_009c6600(X86 *RECOMP_CTX c) {
    {   /* 009c6600 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6605u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c6600u; recomp_jump(c, 0x9c6605u); return;
}
__attribute__((noinline)) void fn_009c6605(X86 *RECOMP_CTX c) {
    wr32(0xae6348u, (uint32_t)(c->r[0]));  /* 009c6605 MOV dword ptr [0xae6348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c660a RET */
}
__attribute__((noinline)) void fn_009c6610(X86 *RECOMP_CTX c) {
    {   /* 009c6610 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6615u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c6610u; recomp_jump(c, 0x9c6615u); return;
}
__attribute__((noinline)) void fn_009c6615(X86 *RECOMP_CTX c) {
    wr32(0xae6388u, (uint32_t)(c->r[0]));  /* 009c6615 MOV dword ptr [0xae6388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c661a RET */
}
__attribute__((noinline)) void fn_009c6620(X86 *RECOMP_CTX c) {
    {   /* 009c6620 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6625u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c6620u; recomp_jump(c, 0x9c6625u); return;
}
__attribute__((noinline)) void fn_009c6625(X86 *RECOMP_CTX c) {
    wr32(0xae6370u, (uint32_t)(c->r[0]));  /* 009c6625 MOV dword ptr [0xae6370],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c662a RET */
}
__attribute__((noinline)) void fn_009c6630(X86 *RECOMP_CTX c) {
    {   /* 009c6630 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6635u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c6630u; recomp_jump(c, 0x9c6635u); return;
}
__attribute__((noinline)) void fn_009c6635(X86 *RECOMP_CTX c) {
    wr32(0xae6344u, (uint32_t)(c->r[0]));  /* 009c6635 MOV dword ptr [0xae6344],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c663a RET */
}
__attribute__((noinline)) void fn_009c6640(X86 *RECOMP_CTX c) {
    {   /* 009c6640 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6645u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c6640u; recomp_jump(c, 0x9c6645u); return;
}
__attribute__((noinline)) void fn_009c6645(X86 *RECOMP_CTX c) {
    wr32(0xae6380u, (uint32_t)(c->r[0]));  /* 009c6645 MOV dword ptr [0xae6380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c664a RET */
}
__attribute__((noinline)) void fn_009c6650(X86 *RECOMP_CTX c) {
    {   /* 009c6650 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6655u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c6650u; recomp_jump(c, 0x9c6655u); return;
}
__attribute__((noinline)) void fn_009c6655(X86 *RECOMP_CTX c) {
    wr32(0xae633cu, (uint32_t)(c->r[0]));  /* 009c6655 MOV dword ptr [0xae633c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c665a RET */
}
__attribute__((noinline)) void fn_009c6660(X86 *RECOMP_CTX c) {
    {   /* 009c6660 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6665u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c6660u; recomp_jump(c, 0x9c6665u); return;
}
__attribute__((noinline)) void fn_009c6665(X86 *RECOMP_CTX c) {
    wr32(0xae6358u, (uint32_t)(c->r[0]));  /* 009c6665 MOV dword ptr [0xae6358],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c666a RET */
}
__attribute__((noinline)) void fn_009c6670(X86 *RECOMP_CTX c) {
    {   /* 009c6670 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6675u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c6670u; recomp_jump(c, 0x9c6675u); return;
}
__attribute__((noinline)) void fn_009c6675(X86 *RECOMP_CTX c) {
    wr32(0xae6368u, (uint32_t)(c->r[0]));  /* 009c6675 MOV dword ptr [0xae6368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c667a RET */
}
__attribute__((noinline)) void fn_009c6680(X86 *RECOMP_CTX c) {
    {   /* 009c6680 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6685u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c6680u; recomp_jump(c, 0x9c6685u); return;
}
__attribute__((noinline)) void fn_009c6685(X86 *RECOMP_CTX c) {
    wr32(0xae6364u, (uint32_t)(c->r[0]));  /* 009c6685 MOV dword ptr [0xae6364],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c668a RET */
}
__attribute__((noinline)) void fn_009c6690(X86 *RECOMP_CTX c) {
    {   /* 009c6690 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6695u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c6690u; recomp_jump(c, 0x9c6695u); return;
}
__attribute__((noinline)) void fn_009c6695(X86 *RECOMP_CTX c) {
    wr32(0xae636cu, (uint32_t)(c->r[0]));  /* 009c6695 MOV dword ptr [0xae636c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c669a RET */
}
__attribute__((noinline)) void fn_009c66a0(X86 *RECOMP_CTX c) {
    {   /* 009c66a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c66a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c66a0u; recomp_jump(c, 0x9c66a5u); return;
}
__attribute__((noinline)) void fn_009c66a5(X86 *RECOMP_CTX c) {
    wr32(0xae6360u, (uint32_t)(c->r[0]));  /* 009c66a5 MOV dword ptr [0xae6360],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c66aa RET */
}
__attribute__((noinline)) void fn_009c66b0(X86 *RECOMP_CTX c) {
    {   /* 009c66b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c66b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c66b0u; recomp_jump(c, 0x9c66b5u); return;
}
__attribute__((noinline)) void fn_009c66b5(X86 *RECOMP_CTX c) {
    wr32(0xae634cu, (uint32_t)(c->r[0]));  /* 009c66b5 MOV dword ptr [0xae634c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c66ba RET */
}
__attribute__((noinline)) void fn_009c66c0(X86 *RECOMP_CTX c) {
    {   /* 009c66c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c66c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c66c0u; recomp_jump(c, 0x9c66c5u); return;
}
__attribute__((noinline)) void fn_009c66c5(X86 *RECOMP_CTX c) {
    wr32(0xae6374u, (uint32_t)(c->r[0]));  /* 009c66c5 MOV dword ptr [0xae6374],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c66ca RET */
}
__attribute__((noinline)) void fn_009c66d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae637cu;  /* 009c66d0 MOV ECX,0xae637c */
    c->eip = 0x9c66d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c66d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c66e0(X86 *RECOMP_CTX c) {
    {   /* 009c66e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c66e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c66e0u; recomp_jump(c, 0x9c66e5u); return;
}
__attribute__((noinline)) void fn_009c66e5(X86 *RECOMP_CTX c) {
    wr32(0xae63acu, (uint32_t)(c->r[0]));  /* 009c66e5 MOV dword ptr [0xae63ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c66ea RET */
}
__attribute__((noinline)) void fn_009c66f0(X86 *RECOMP_CTX c) {
    {   /* 009c66f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c66f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c66f0u; recomp_jump(c, 0x9c66f5u); return;
}
__attribute__((noinline)) void fn_009c66f5(X86 *RECOMP_CTX c) {
    wr32(0xae6390u, (uint32_t)(c->r[0]));  /* 009c66f5 MOV dword ptr [0xae6390],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c66fa RET */
}
__attribute__((noinline)) void fn_009c6700(X86 *RECOMP_CTX c) {
    {   /* 009c6700 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6705u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c6700u; recomp_jump(c, 0x9c6705u); return;
}
__attribute__((noinline)) void fn_009c6705(X86 *RECOMP_CTX c) {
    wr32(0xae63a8u, (uint32_t)(c->r[0]));  /* 009c6705 MOV dword ptr [0xae63a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c670a RET */
}
__attribute__((noinline)) void fn_009c6710(X86 *RECOMP_CTX c) {
    {   /* 009c6710 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6715u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c6710u; recomp_jump(c, 0x9c6715u); return;
}
__attribute__((noinline)) void fn_009c6715(X86 *RECOMP_CTX c) {
    wr32(0xae63d4u, (uint32_t)(c->r[0]));  /* 009c6715 MOV dword ptr [0xae63d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c671a RET */
}
__attribute__((noinline)) void fn_009c6720(X86 *RECOMP_CTX c) {
    {   /* 009c6720 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6725u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c6720u; recomp_jump(c, 0x9c6725u); return;
}
__attribute__((noinline)) void fn_009c6725(X86 *RECOMP_CTX c) {
    wr32(0xae63b8u, (uint32_t)(c->r[0]));  /* 009c6725 MOV dword ptr [0xae63b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c672a RET */
}
__attribute__((noinline)) void fn_009c6730(X86 *RECOMP_CTX c) {
    {   /* 009c6730 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6735u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c6730u; recomp_jump(c, 0x9c6735u); return;
}
__attribute__((noinline)) void fn_009c6735(X86 *RECOMP_CTX c) {
    wr32(0xae638cu, (uint32_t)(c->r[0]));  /* 009c6735 MOV dword ptr [0xae638c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c673a RET */
}
__attribute__((noinline)) void fn_009c6740(X86 *RECOMP_CTX c) {
    {   /* 009c6740 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6745u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c6740u; recomp_jump(c, 0x9c6745u); return;
}
__attribute__((noinline)) void fn_009c6745(X86 *RECOMP_CTX c) {
    wr32(0xae63e0u, (uint32_t)(c->r[0]));  /* 009c6745 MOV dword ptr [0xae63e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c674a RET */
}
__attribute__((noinline)) void fn_009c6750(X86 *RECOMP_CTX c) {
    {   /* 009c6750 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6755u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c6750u; recomp_jump(c, 0x9c6755u); return;
}
__attribute__((noinline)) void fn_009c6755(X86 *RECOMP_CTX c) {
    wr32(0xae6398u, (uint32_t)(c->r[0]));  /* 009c6755 MOV dword ptr [0xae6398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c675a RET */
}
__attribute__((noinline)) void fn_009c6760(X86 *RECOMP_CTX c) {
    {   /* 009c6760 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6765u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c6760u; recomp_jump(c, 0x9c6765u); return;
}
__attribute__((noinline)) void fn_009c6765(X86 *RECOMP_CTX c) {
    wr32(0xae63a0u, (uint32_t)(c->r[0]));  /* 009c6765 MOV dword ptr [0xae63a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c676a RET */
}
__attribute__((noinline)) void fn_009c6770(X86 *RECOMP_CTX c) {
    {   /* 009c6770 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6775u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c6770u; recomp_jump(c, 0x9c6775u); return;
}
__attribute__((noinline)) void fn_009c6775(X86 *RECOMP_CTX c) {
    wr32(0xae63e4u, (uint32_t)(c->r[0]));  /* 009c6775 MOV dword ptr [0xae63e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c677a RET */
}
__attribute__((noinline)) void fn_009c6780(X86 *RECOMP_CTX c) {
    {   /* 009c6780 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6785u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c6780u; recomp_jump(c, 0x9c6785u); return;
}
__attribute__((noinline)) void fn_009c6785(X86 *RECOMP_CTX c) {
    wr32(0xae63ccu, (uint32_t)(c->r[0]));  /* 009c6785 MOV dword ptr [0xae63cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c678a RET */
}
__attribute__((noinline)) void fn_009c6790(X86 *RECOMP_CTX c) {
    {   /* 009c6790 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6795u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c6790u; recomp_jump(c, 0x9c6795u); return;
}
__attribute__((noinline)) void fn_009c6795(X86 *RECOMP_CTX c) {
    wr32(0xae639cu, (uint32_t)(c->r[0]));  /* 009c6795 MOV dword ptr [0xae639c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c679a RET */
}
__attribute__((noinline)) void fn_009c67a0(X86 *RECOMP_CTX c) {
    {   /* 009c67a0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c67a5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c67a0u; recomp_jump(c, 0x9c67a5u); return;
}
__attribute__((noinline)) void fn_009c67a5(X86 *RECOMP_CTX c) {
    wr32(0xae63dcu, (uint32_t)(c->r[0]));  /* 009c67a5 MOV dword ptr [0xae63dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c67aa RET */
}
__attribute__((noinline)) void fn_009c67b0(X86 *RECOMP_CTX c) {
    {   /* 009c67b0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c67b5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c67b0u; recomp_jump(c, 0x9c67b5u); return;
}
__attribute__((noinline)) void fn_009c67b5(X86 *RECOMP_CTX c) {
    wr32(0xae6394u, (uint32_t)(c->r[0]));  /* 009c67b5 MOV dword ptr [0xae6394],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c67ba RET */
}
__attribute__((noinline)) void fn_009c67c0(X86 *RECOMP_CTX c) {
    {   /* 009c67c0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c67c5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c67c0u; recomp_jump(c, 0x9c67c5u); return;
}
__attribute__((noinline)) void fn_009c67c5(X86 *RECOMP_CTX c) {
    wr32(0xae63b0u, (uint32_t)(c->r[0]));  /* 009c67c5 MOV dword ptr [0xae63b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c67ca RET */
}
__attribute__((noinline)) void fn_009c67d0(X86 *RECOMP_CTX c) {
    {   /* 009c67d0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c67d5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c67d0u; recomp_jump(c, 0x9c67d5u); return;
}
__attribute__((noinline)) void fn_009c67d5(X86 *RECOMP_CTX c) {
    wr32(0xae63c4u, (uint32_t)(c->r[0]));  /* 009c67d5 MOV dword ptr [0xae63c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c67da RET */
}
__attribute__((noinline)) void fn_009c67e0(X86 *RECOMP_CTX c) {
    {   /* 009c67e0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c67e5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c67e0u; recomp_jump(c, 0x9c67e5u); return;
}
__attribute__((noinline)) void fn_009c67e5(X86 *RECOMP_CTX c) {
    wr32(0xae63c0u, (uint32_t)(c->r[0]));  /* 009c67e5 MOV dword ptr [0xae63c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c67ea RET */
}
__attribute__((noinline)) void fn_009c67f0(X86 *RECOMP_CTX c) {
    {   /* 009c67f0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c67f5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c67f0u; recomp_jump(c, 0x9c67f5u); return;
}
__attribute__((noinline)) void fn_009c67f5(X86 *RECOMP_CTX c) {
    wr32(0xae63c8u, (uint32_t)(c->r[0]));  /* 009c67f5 MOV dword ptr [0xae63c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c67fa RET */
}
__attribute__((noinline)) void fn_009c6800(X86 *RECOMP_CTX c) {
    {   /* 009c6800 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6805u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c6800u; recomp_jump(c, 0x9c6805u); return;
}
__attribute__((noinline)) void fn_009c6805(X86 *RECOMP_CTX c) {
    wr32(0xae63bcu, (uint32_t)(c->r[0]));  /* 009c6805 MOV dword ptr [0xae63bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c680a RET */
}
__attribute__((noinline)) void fn_009c6810(X86 *RECOMP_CTX c) {
    {   /* 009c6810 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6815u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c6810u; recomp_jump(c, 0x9c6815u); return;
}
__attribute__((noinline)) void fn_009c6815(X86 *RECOMP_CTX c) {
    wr32(0xae63a4u, (uint32_t)(c->r[0]));  /* 009c6815 MOV dword ptr [0xae63a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c681a RET */
}
__attribute__((noinline)) void fn_009c6820(X86 *RECOMP_CTX c) {
    {   /* 009c6820 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6825u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c6820u; recomp_jump(c, 0x9c6825u); return;
}
__attribute__((noinline)) void fn_009c6825(X86 *RECOMP_CTX c) {
    wr32(0xae63d0u, (uint32_t)(c->r[0]));  /* 009c6825 MOV dword ptr [0xae63d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c682a RET */
}
__attribute__((noinline)) void fn_009c6830(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae63d8u;  /* 009c6830 MOV ECX,0xae63d8 */
    c->eip = 0x9c6835u; recomp_jump(c, 0x6f0c20u); return;  /* 009c6835 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c6840(X86 *RECOMP_CTX c) {
    {   /* 009c6840 PUSH 0x6905d0 */
        uint32_t v_ = 0x6905d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6845 PUSH 0x504d4156 */
        uint32_t v_ = 0x504d4156u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c684a CALL 0x677370 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c684fu);
        recomp_call(c, 0x677370u);
    }
    c->eip = 0x9c684au; recomp_jump(c, 0x9c684fu); return;
}
__attribute__((noinline)) void fn_009c684f(X86 *RECOMP_CTX c) {
    {   /* 009c684f ADD ESP,0x8 */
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
    wr8(0xae63b4u, (uint8_t)((uint8_t)c->r[0]));  /* 009c6852 MOV byte ptr [0xae63b4],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6857 RET */
}
__attribute__((noinline)) void fn_009c6860(X86 *RECOMP_CTX c) {
    {   /* 009c6860 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6865u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c6860u; recomp_jump(c, 0x9c6865u); return;
}
__attribute__((noinline)) void fn_009c6865(X86 *RECOMP_CTX c) {
    wr32(0xae6434u, (uint32_t)(c->r[0]));  /* 009c6865 MOV dword ptr [0xae6434],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c686a RET */
}
__attribute__((noinline)) void fn_009c6870(X86 *RECOMP_CTX c) {
    {   /* 009c6870 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6875u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c6870u; recomp_jump(c, 0x9c6875u); return;
}
__attribute__((noinline)) void fn_009c6875(X86 *RECOMP_CTX c) {
    wr32(0xae6408u, (uint32_t)(c->r[0]));  /* 009c6875 MOV dword ptr [0xae6408],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c687a RET */
}
__attribute__((noinline)) void fn_009c6880(X86 *RECOMP_CTX c) {
    {   /* 009c6880 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6885u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c6880u; recomp_jump(c, 0x9c6885u); return;
}
__attribute__((noinline)) void fn_009c6885(X86 *RECOMP_CTX c) {
    wr32(0xae6430u, (uint32_t)(c->r[0]));  /* 009c6885 MOV dword ptr [0xae6430],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c688a RET */
}
__attribute__((noinline)) void fn_009c6890(X86 *RECOMP_CTX c) {
    {   /* 009c6890 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6895u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c6890u; recomp_jump(c, 0x9c6895u); return;
}
__attribute__((noinline)) void fn_009c6895(X86 *RECOMP_CTX c) {
    wr32(0xae64a8u, (uint32_t)(c->r[0]));  /* 009c6895 MOV dword ptr [0xae64a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c689a RET */
}
__attribute__((noinline)) void fn_009c68a0(X86 *RECOMP_CTX c) {
    {   /* 009c68a0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c68a5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c68a0u; recomp_jump(c, 0x9c68a5u); return;
}
__attribute__((noinline)) void fn_009c68a5(X86 *RECOMP_CTX c) {
    wr32(0xae645cu, (uint32_t)(c->r[0]));  /* 009c68a5 MOV dword ptr [0xae645c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c68aa RET */
}
__attribute__((noinline)) void fn_009c68b0(X86 *RECOMP_CTX c) {
    {   /* 009c68b0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c68b5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c68b0u; recomp_jump(c, 0x9c68b5u); return;
}
__attribute__((noinline)) void fn_009c68b5(X86 *RECOMP_CTX c) {
    wr32(0xae6404u, (uint32_t)(c->r[0]));  /* 009c68b5 MOV dword ptr [0xae6404],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c68ba RET */
}
__attribute__((noinline)) void fn_009c68c0(X86 *RECOMP_CTX c) {
    {   /* 009c68c0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c68c5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c68c0u; recomp_jump(c, 0x9c68c5u); return;
}
__attribute__((noinline)) void fn_009c68c5(X86 *RECOMP_CTX c) {
    wr32(0xae64b4u, (uint32_t)(c->r[0]));  /* 009c68c5 MOV dword ptr [0xae64b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c68ca RET */
}
__attribute__((noinline)) void fn_009c68d0(X86 *RECOMP_CTX c) {
    {   /* 009c68d0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c68d5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c68d0u; recomp_jump(c, 0x9c68d5u); return;
}
__attribute__((noinline)) void fn_009c68d5(X86 *RECOMP_CTX c) {
    wr32(0xae6420u, (uint32_t)(c->r[0]));  /* 009c68d5 MOV dword ptr [0xae6420],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c68da RET */
}
__attribute__((noinline)) void fn_009c68e0(X86 *RECOMP_CTX c) {
    {   /* 009c68e0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c68e5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c68e0u; recomp_jump(c, 0x9c68e5u); return;
}
__attribute__((noinline)) void fn_009c68e5(X86 *RECOMP_CTX c) {
    wr32(0xae6428u, (uint32_t)(c->r[0]));  /* 009c68e5 MOV dword ptr [0xae6428],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c68ea RET */
}
__attribute__((noinline)) void fn_009c68f0(X86 *RECOMP_CTX c) {
    {   /* 009c68f0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c68f5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c68f0u; recomp_jump(c, 0x9c68f5u); return;
}
__attribute__((noinline)) void fn_009c68f5(X86 *RECOMP_CTX c) {
    wr32(0xae64b8u, (uint32_t)(c->r[0]));  /* 009c68f5 MOV dword ptr [0xae64b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c68fa RET */
}
__attribute__((noinline)) void fn_009c6900(X86 *RECOMP_CTX c) {
    {   /* 009c6900 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6905u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c6900u; recomp_jump(c, 0x9c6905u); return;
}
__attribute__((noinline)) void fn_009c6905(X86 *RECOMP_CTX c) {
    wr32(0xae64a0u, (uint32_t)(c->r[0]));  /* 009c6905 MOV dword ptr [0xae64a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c690a RET */
}
__attribute__((noinline)) void fn_009c6910(X86 *RECOMP_CTX c) {
    {   /* 009c6910 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6915u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c6910u; recomp_jump(c, 0x9c6915u); return;
}
__attribute__((noinline)) void fn_009c6915(X86 *RECOMP_CTX c) {
    wr32(0xae6424u, (uint32_t)(c->r[0]));  /* 009c6915 MOV dword ptr [0xae6424],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c691a RET */
}
__attribute__((noinline)) void fn_009c6920(X86 *RECOMP_CTX c) {
    {   /* 009c6920 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6925u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c6920u; recomp_jump(c, 0x9c6925u); return;
}
__attribute__((noinline)) void fn_009c6925(X86 *RECOMP_CTX c) {
    wr32(0xae64b0u, (uint32_t)(c->r[0]));  /* 009c6925 MOV dword ptr [0xae64b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c692a RET */
}
__attribute__((noinline)) void fn_009c6930(X86 *RECOMP_CTX c) {
    {   /* 009c6930 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6935u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c6930u; recomp_jump(c, 0x9c6935u); return;
}
__attribute__((noinline)) void fn_009c6935(X86 *RECOMP_CTX c) {
    wr32(0xae640cu, (uint32_t)(c->r[0]));  /* 009c6935 MOV dword ptr [0xae640c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c693a RET */
}
__attribute__((noinline)) void fn_009c6940(X86 *RECOMP_CTX c) {
    {   /* 009c6940 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6945u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c6940u; recomp_jump(c, 0x9c6945u); return;
}
__attribute__((noinline)) void fn_009c6945(X86 *RECOMP_CTX c) {
    wr32(0xae6448u, (uint32_t)(c->r[0]));  /* 009c6945 MOV dword ptr [0xae6448],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c694a RET */
}
__attribute__((noinline)) void fn_009c6950(X86 *RECOMP_CTX c) {
    {   /* 009c6950 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6955u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c6950u; recomp_jump(c, 0x9c6955u); return;
}
__attribute__((noinline)) void fn_009c6955(X86 *RECOMP_CTX c) {
    wr32(0xae6478u, (uint32_t)(c->r[0]));  /* 009c6955 MOV dword ptr [0xae6478],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c695a RET */
}
__attribute__((noinline)) void fn_009c6960(X86 *RECOMP_CTX c) {
    {   /* 009c6960 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6965u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c6960u; recomp_jump(c, 0x9c6965u); return;
}
__attribute__((noinline)) void fn_009c6965(X86 *RECOMP_CTX c) {
    wr32(0xae6474u, (uint32_t)(c->r[0]));  /* 009c6965 MOV dword ptr [0xae6474],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c696a RET */
}
__attribute__((noinline)) void fn_009c6970(X86 *RECOMP_CTX c) {
    {   /* 009c6970 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6975u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c6970u; recomp_jump(c, 0x9c6975u); return;
}
__attribute__((noinline)) void fn_009c6975(X86 *RECOMP_CTX c) {
    wr32(0xae649cu, (uint32_t)(c->r[0]));  /* 009c6975 MOV dword ptr [0xae649c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c697a RET */
}
__attribute__((noinline)) void fn_009c6980(X86 *RECOMP_CTX c) {
    {   /* 009c6980 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6985u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c6980u; recomp_jump(c, 0x9c6985u); return;
}
__attribute__((noinline)) void fn_009c6985(X86 *RECOMP_CTX c) {
    wr32(0xae6468u, (uint32_t)(c->r[0]));  /* 009c6985 MOV dword ptr [0xae6468],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c698a RET */
}
__attribute__((noinline)) void fn_009c6990(X86 *RECOMP_CTX c) {
    {   /* 009c6990 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6995u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c6990u; recomp_jump(c, 0x9c6995u); return;
}
__attribute__((noinline)) void fn_009c6995(X86 *RECOMP_CTX c) {
    wr32(0xae642cu, (uint32_t)(c->r[0]));  /* 009c6995 MOV dword ptr [0xae642c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c699a RET */
}
__attribute__((noinline)) void fn_009c69a0(X86 *RECOMP_CTX c) {
    {   /* 009c69a0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c69a5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c69a0u; recomp_jump(c, 0x9c69a5u); return;
}
__attribute__((noinline)) void fn_009c69a5(X86 *RECOMP_CTX c) {
    wr32(0xae64a4u, (uint32_t)(c->r[0]));  /* 009c69a5 MOV dword ptr [0xae64a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c69aa RET */
}
__attribute__((noinline)) void fn_009c69b0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae64acu;  /* 009c69b0 MOV ECX,0xae64ac */
    c->eip = 0x9c69b5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c69b5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c69c0(X86 *RECOMP_CTX c) {
    {   /* 009c69c0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c69c2 PUSH 0xa33ecc */
        uint32_t v_ = 0xa33eccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6484u;  /* 009c69c7 MOV ECX,0xae6484 */
    {   /* 009c69cc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c69d1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c69ccu; recomp_jump(c, 0x9c69d1u); return;
}
__attribute__((noinline)) void fn_009c69d1(X86 *RECOMP_CTX c) {
    {   /* 009c69d1 PUSH 0x9e8ae0 */
        uint32_t v_ = 0x9e8ae0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c69d6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c69dbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c69d6u; recomp_jump(c, 0x9c69dbu); return;
}
__attribute__((noinline)) void fn_009c69db(X86 *RECOMP_CTX c) {
    {   /* 009c69db POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c69dc RET */
}
__attribute__((noinline)) void fn_009c69e0(X86 *RECOMP_CTX c) {
    {   /* 009c69e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c69e2 PUSH 0xa33ee0 */
        uint32_t v_ = 0xa33ee0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6454u;  /* 009c69e7 MOV ECX,0xae6454 */
    {   /* 009c69ec CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c69f1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c69ecu; recomp_jump(c, 0x9c69f1u); return;
}
__attribute__((noinline)) void fn_009c69f1(X86 *RECOMP_CTX c) {
    {   /* 009c69f1 PUSH 0x9e8af0 */
        uint32_t v_ = 0x9e8af0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c69f6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c69fbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c69f6u; recomp_jump(c, 0x9c69fbu); return;
}
__attribute__((noinline)) void fn_009c69fb(X86 *RECOMP_CTX c) {
    {   /* 009c69fb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c69fc RET */
}
__attribute__((noinline)) void fn_009c6a00(X86 *RECOMP_CTX c) {
    {   /* 009c6a00 PUSH 0x3f19999a */
        uint32_t v_ = 0x3f19999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6a05 PUSH 0xa33ef4 */
        uint32_t v_ = 0xa33ef4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6460u;  /* 009c6a0a MOV ECX,0xae6460 */
    {   /* 009c6a0f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6a14u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6a0fu; recomp_jump(c, 0x9c6a14u); return;
}
__attribute__((noinline)) void fn_009c6a14(X86 *RECOMP_CTX c) {
    {   /* 009c6a14 PUSH 0x9e8b00 */
        uint32_t v_ = 0x9e8b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6a19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6a1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6a19u; recomp_jump(c, 0x9c6a1eu); return;
}
__attribute__((noinline)) void fn_009c6a1e(X86 *RECOMP_CTX c) {
    {   /* 009c6a1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6a1f RET */
}
__attribute__((noinline)) void fn_009c6a20(X86 *RECOMP_CTX c) {
    {   /* 009c6a20 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6a25 PUSH 0xa33f10 */
        uint32_t v_ = 0xa33f10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae63fcu;  /* 009c6a2a MOV ECX,0xae63fc */
    {   /* 009c6a2f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6a34u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6a2fu; recomp_jump(c, 0x9c6a34u); return;
}
__attribute__((noinline)) void fn_009c6a34(X86 *RECOMP_CTX c) {
    {   /* 009c6a34 PUSH 0x9e8b10 */
        uint32_t v_ = 0x9e8b10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6a39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6a3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6a39u; recomp_jump(c, 0x9c6a3eu); return;
}
__attribute__((noinline)) void fn_009c6a3e(X86 *RECOMP_CTX c) {
    {   /* 009c6a3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6a3f RET */
}
__attribute__((noinline)) void fn_009c6a40(X86 *RECOMP_CTX c) {
    {   /* 009c6a40 PUSH 0x3f4ccccd */
        uint32_t v_ = 0x3f4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6a45 PUSH 0xa33f2c */
        uint32_t v_ = 0xa33f2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae63ecu;  /* 009c6a4a MOV ECX,0xae63ec */
    {   /* 009c6a4f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6a54u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6a4fu; recomp_jump(c, 0x9c6a54u); return;
}
__attribute__((noinline)) void fn_009c6a54(X86 *RECOMP_CTX c) {
    {   /* 009c6a54 PUSH 0x9e8b20 */
        uint32_t v_ = 0x9e8b20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6a59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6a5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6a59u; recomp_jump(c, 0x9c6a5eu); return;
}
__attribute__((noinline)) void fn_009c6a5e(X86 *RECOMP_CTX c) {
    {   /* 009c6a5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6a5f RET */
}
__attribute__((noinline)) void fn_009c6a60(X86 *RECOMP_CTX c) {
    {   /* 009c6a60 PUSH 0x3e99999a */
        uint32_t v_ = 0x3e99999au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6a65 PUSH 0xa33f48 */
        uint32_t v_ = 0xa33f48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae647cu;  /* 009c6a6a MOV ECX,0xae647c */
    {   /* 009c6a6f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6a74u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6a6fu; recomp_jump(c, 0x9c6a74u); return;
}
__attribute__((noinline)) void fn_009c6a74(X86 *RECOMP_CTX c) {
    {   /* 009c6a74 PUSH 0x9e8b30 */
        uint32_t v_ = 0x9e8b30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6a79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6a7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6a79u; recomp_jump(c, 0x9c6a7eu); return;
}
__attribute__((noinline)) void fn_009c6a7e(X86 *RECOMP_CTX c) {
    {   /* 009c6a7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6a7f RET */
}
__attribute__((noinline)) void fn_009c6a80(X86 *RECOMP_CTX c) {
    {   /* 009c6a80 PUSH 0x3f4ccccd */
        uint32_t v_ = 0x3f4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6a85 PUSH 0xa33f64 */
        uint32_t v_ = 0xa33f64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6440u;  /* 009c6a8a MOV ECX,0xae6440 */
    {   /* 009c6a8f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6a94u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6a8fu; recomp_jump(c, 0x9c6a94u); return;
}
__attribute__((noinline)) void fn_009c6a94(X86 *RECOMP_CTX c) {
    {   /* 009c6a94 PUSH 0x9e8b40 */
        uint32_t v_ = 0x9e8b40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6a99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6a9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6a99u; recomp_jump(c, 0x9c6a9eu); return;
}
__attribute__((noinline)) void fn_009c6a9e(X86 *RECOMP_CTX c) {
    {   /* 009c6a9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6a9f RET */
}
__attribute__((noinline)) void fn_009c6aa0(X86 *RECOMP_CTX c) {
    {   /* 009c6aa0 PUSH 0x3f4ccccd */
        uint32_t v_ = 0x3f4ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6aa5 PUSH 0xa33f80 */
        uint32_t v_ = 0xa33f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae646cu;  /* 009c6aaa MOV ECX,0xae646c */
    {   /* 009c6aaf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6ab4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6aafu; recomp_jump(c, 0x9c6ab4u); return;
}
__attribute__((noinline)) void fn_009c6ab4(X86 *RECOMP_CTX c) {
    {   /* 009c6ab4 PUSH 0x9e8b50 */
        uint32_t v_ = 0x9e8b50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6ab9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6abeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6ab9u; recomp_jump(c, 0x9c6abeu); return;
}
__attribute__((noinline)) void fn_009c6abe(X86 *RECOMP_CTX c) {
    {   /* 009c6abe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6abf RET */
}
__attribute__((noinline)) void fn_009c6ac0(X86 *RECOMP_CTX c) {
    {   /* 009c6ac0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6ac2 PUSH 0xa33f9c */
        uint32_t v_ = 0xa33f9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6494u;  /* 009c6ac7 MOV ECX,0xae6494 */
    {   /* 009c6acc CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6ad1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c6accu; recomp_jump(c, 0x9c6ad1u); return;
}
__attribute__((noinline)) void fn_009c6ad1(X86 *RECOMP_CTX c) {
    {   /* 009c6ad1 PUSH 0x9e8b60 */
        uint32_t v_ = 0x9e8b60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6ad6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6adbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6ad6u; recomp_jump(c, 0x9c6adbu); return;
}
__attribute__((noinline)) void fn_009c6adb(X86 *RECOMP_CTX c) {
    {   /* 009c6adb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6adc RET */
}
__attribute__((noinline)) void fn_009c6ae0(X86 *RECOMP_CTX c) {
    {   /* 009c6ae0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6ae2 PUSH 0xa33fb8 */
        uint32_t v_ = 0xa33fb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6438u;  /* 009c6ae7 MOV ECX,0xae6438 */
    {   /* 009c6aec CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6af1u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6aecu; recomp_jump(c, 0x9c6af1u); return;
}
__attribute__((noinline)) void fn_009c6af1(X86 *RECOMP_CTX c) {
    {   /* 009c6af1 PUSH 0x9e8b70 */
        uint32_t v_ = 0x9e8b70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6af6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6afbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6af6u; recomp_jump(c, 0x9c6afbu); return;
}
__attribute__((noinline)) void fn_009c6afb(X86 *RECOMP_CTX c) {
    {   /* 009c6afb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6afc RET */
}
__attribute__((noinline)) void fn_009c6b00(X86 *RECOMP_CTX c) {
    {   /* 009c6b00 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6b02 PUSH 0xa33fd8 */
        uint32_t v_ = 0xa33fd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6418u;  /* 009c6b07 MOV ECX,0xae6418 */
    {   /* 009c6b0c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6b11u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c6b0cu; recomp_jump(c, 0x9c6b11u); return;
}
__attribute__((noinline)) void fn_009c6b11(X86 *RECOMP_CTX c) {
    {   /* 009c6b11 PUSH 0x9e8b80 */
        uint32_t v_ = 0x9e8b80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6b16 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6b1bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6b16u; recomp_jump(c, 0x9c6b1bu); return;
}
__attribute__((noinline)) void fn_009c6b1b(X86 *RECOMP_CTX c) {
    {   /* 009c6b1b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6b1c RET */
}
__attribute__((noinline)) void fn_009c6b20(X86 *RECOMP_CTX c) {
    {   /* 009c6b20 PUSH 0x40f80000 */
        uint32_t v_ = 0x40f80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6b25 PUSH 0xa33ff4 */
        uint32_t v_ = 0xa33ff4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae648cu;  /* 009c6b2a MOV ECX,0xae648c */
    {   /* 009c6b2f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6b34u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6b2fu; recomp_jump(c, 0x9c6b34u); return;
}
__attribute__((noinline)) void fn_009c6b34(X86 *RECOMP_CTX c) {
    {   /* 009c6b34 PUSH 0x9e8b90 */
        uint32_t v_ = 0x9e8b90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6b39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6b3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6b39u; recomp_jump(c, 0x9c6b3eu); return;
}
__attribute__((noinline)) void fn_009c6b3e(X86 *RECOMP_CTX c) {
    {   /* 009c6b3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6b3f RET */
}
__attribute__((noinline)) void fn_009c6b40(X86 *RECOMP_CTX c) {
    {   /* 009c6b40 PUSH 0x420c0000 */
        uint32_t v_ = 0x420c0000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6b45 PUSH 0xa34010 */
        uint32_t v_ = 0xa34010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6410u;  /* 009c6b4a MOV ECX,0xae6410 */
    {   /* 009c6b4f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6b54u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6b4fu; recomp_jump(c, 0x9c6b54u); return;
}
__attribute__((noinline)) void fn_009c6b54(X86 *RECOMP_CTX c) {
    {   /* 009c6b54 PUSH 0x9e8ba0 */
        uint32_t v_ = 0x9e8ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6b59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6b5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6b59u; recomp_jump(c, 0x9c6b5eu); return;
}
__attribute__((noinline)) void fn_009c6b5e(X86 *RECOMP_CTX c) {
    {   /* 009c6b5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6b5f RET */
}
__attribute__((noinline)) void fn_009c6b60(X86 *RECOMP_CTX c) {
    {   /* 009c6b60 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6b65 PUSH 0xa3402c */
        uint32_t v_ = 0xa3402cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae644cu;  /* 009c6b6a MOV ECX,0xae644c */
    {   /* 009c6b6f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6b74u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6b6fu; recomp_jump(c, 0x9c6b74u); return;
}
__attribute__((noinline)) void fn_009c6b74(X86 *RECOMP_CTX c) {
    {   /* 009c6b74 PUSH 0x9e8bb0 */
        uint32_t v_ = 0x9e8bb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6b79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6b7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6b79u; recomp_jump(c, 0x9c6b7eu); return;
}
__attribute__((noinline)) void fn_009c6b7e(X86 *RECOMP_CTX c) {
    {   /* 009c6b7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6b7f RET */
}
__attribute__((noinline)) void fn_009c6b80(X86 *RECOMP_CTX c) {
    {   /* 009c6b80 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6b82 PUSH 0xa34048 */
        uint32_t v_ = 0xa34048u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae63f4u;  /* 009c6b87 MOV ECX,0xae63f4 */
    {   /* 009c6b8c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6b91u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6b8cu; recomp_jump(c, 0x9c6b91u); return;
}
__attribute__((noinline)) void fn_009c6b91(X86 *RECOMP_CTX c) {
    {   /* 009c6b91 PUSH 0x9e8bc0 */
        uint32_t v_ = 0x9e8bc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6b96 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6b9bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6b96u; recomp_jump(c, 0x9c6b9bu); return;
}
__attribute__((noinline)) void fn_009c6b9b(X86 *RECOMP_CTX c) {
    {   /* 009c6b9b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6b9c RET */
}
__attribute__((noinline)) void fn_009c6ba0(X86 *RECOMP_CTX c) {
    {   /* 009c6ba0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6ba5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c6ba0u; recomp_jump(c, 0x9c6ba5u); return;
}
__attribute__((noinline)) void fn_009c6ba5(X86 *RECOMP_CTX c) {
    wr32(0xae6528u, (uint32_t)(c->r[0]));  /* 009c6ba5 MOV dword ptr [0xae6528],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6baa RET */
}
__attribute__((noinline)) void fn_009c6bb0(X86 *RECOMP_CTX c) {
    {   /* 009c6bb0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6bb5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c6bb0u; recomp_jump(c, 0x9c6bb5u); return;
}
__attribute__((noinline)) void fn_009c6bb5(X86 *RECOMP_CTX c) {
    wr32(0xae64ecu, (uint32_t)(c->r[0]));  /* 009c6bb5 MOV dword ptr [0xae64ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6bba RET */
}
__attribute__((noinline)) void fn_009c6bc0(X86 *RECOMP_CTX c) {
    {   /* 009c6bc0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6bc5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c6bc0u; recomp_jump(c, 0x9c6bc5u); return;
}
__attribute__((noinline)) void fn_009c6bc5(X86 *RECOMP_CTX c) {
    wr32(0xae651cu, (uint32_t)(c->r[0]));  /* 009c6bc5 MOV dword ptr [0xae651c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6bca RET */
}
__attribute__((noinline)) void fn_009c6bd0(X86 *RECOMP_CTX c) {
    {   /* 009c6bd0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6bd5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c6bd0u; recomp_jump(c, 0x9c6bd5u); return;
}
__attribute__((noinline)) void fn_009c6bd5(X86 *RECOMP_CTX c) {
    wr32(0xae65d8u, (uint32_t)(c->r[0]));  /* 009c6bd5 MOV dword ptr [0xae65d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6bda RET */
}
__attribute__((noinline)) void fn_009c6be0(X86 *RECOMP_CTX c) {
    {   /* 009c6be0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6be5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c6be0u; recomp_jump(c, 0x9c6be5u); return;
}
__attribute__((noinline)) void fn_009c6be5(X86 *RECOMP_CTX c) {
    wr32(0xae6564u, (uint32_t)(c->r[0]));  /* 009c6be5 MOV dword ptr [0xae6564],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6bea RET */
}
__attribute__((noinline)) void fn_009c6bf0(X86 *RECOMP_CTX c) {
    {   /* 009c6bf0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6bf5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c6bf0u; recomp_jump(c, 0x9c6bf5u); return;
}
__attribute__((noinline)) void fn_009c6bf5(X86 *RECOMP_CTX c) {
    wr32(0xae64e8u, (uint32_t)(c->r[0]));  /* 009c6bf5 MOV dword ptr [0xae64e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6bfa RET */
}
__attribute__((noinline)) void fn_009c6c00(X86 *RECOMP_CTX c) {
    {   /* 009c6c00 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6c05u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c6c00u; recomp_jump(c, 0x9c6c05u); return;
}
__attribute__((noinline)) void fn_009c6c05(X86 *RECOMP_CTX c) {
    wr32(0xae65ecu, (uint32_t)(c->r[0]));  /* 009c6c05 MOV dword ptr [0xae65ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6c0a RET */
}
__attribute__((noinline)) void fn_009c6c10(X86 *RECOMP_CTX c) {
    {   /* 009c6c10 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6c15u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c6c10u; recomp_jump(c, 0x9c6c15u); return;
}
__attribute__((noinline)) void fn_009c6c15(X86 *RECOMP_CTX c) {
    wr32(0xae64fcu, (uint32_t)(c->r[0]));  /* 009c6c15 MOV dword ptr [0xae64fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6c1a RET */
}
__attribute__((noinline)) void fn_009c6c20(X86 *RECOMP_CTX c) {
    {   /* 009c6c20 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6c25u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c6c20u; recomp_jump(c, 0x9c6c25u); return;
}
__attribute__((noinline)) void fn_009c6c25(X86 *RECOMP_CTX c) {
    wr32(0xae650cu, (uint32_t)(c->r[0]));  /* 009c6c25 MOV dword ptr [0xae650c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6c2a RET */
}
__attribute__((noinline)) void fn_009c6c30(X86 *RECOMP_CTX c) {
    {   /* 009c6c30 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6c35u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c6c30u; recomp_jump(c, 0x9c6c35u); return;
}
__attribute__((noinline)) void fn_009c6c35(X86 *RECOMP_CTX c) {
    wr32(0xae65f0u, (uint32_t)(c->r[0]));  /* 009c6c35 MOV dword ptr [0xae65f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6c3a RET */
}
__attribute__((noinline)) void fn_009c6c40(X86 *RECOMP_CTX c) {
    {   /* 009c6c40 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6c45u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c6c40u; recomp_jump(c, 0x9c6c45u); return;
}
__attribute__((noinline)) void fn_009c6c45(X86 *RECOMP_CTX c) {
    wr32(0xae65b0u, (uint32_t)(c->r[0]));  /* 009c6c45 MOV dword ptr [0xae65b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6c4a RET */
}
__attribute__((noinline)) void fn_009c6c50(X86 *RECOMP_CTX c) {
    {   /* 009c6c50 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6c55u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c6c50u; recomp_jump(c, 0x9c6c55u); return;
}
__attribute__((noinline)) void fn_009c6c55(X86 *RECOMP_CTX c) {
    wr32(0xae6500u, (uint32_t)(c->r[0]));  /* 009c6c55 MOV dword ptr [0xae6500],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6c5a RET */
}
__attribute__((noinline)) void fn_009c6c60(X86 *RECOMP_CTX c) {
    {   /* 009c6c60 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6c65u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c6c60u; recomp_jump(c, 0x9c6c65u); return;
}
__attribute__((noinline)) void fn_009c6c65(X86 *RECOMP_CTX c) {
    wr32(0xae65e0u, (uint32_t)(c->r[0]));  /* 009c6c65 MOV dword ptr [0xae65e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6c6a RET */
}
__attribute__((noinline)) void fn_009c6c70(X86 *RECOMP_CTX c) {
    {   /* 009c6c70 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6c75u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c6c70u; recomp_jump(c, 0x9c6c75u); return;
}
__attribute__((noinline)) void fn_009c6c75(X86 *RECOMP_CTX c) {
    wr32(0xae64f0u, (uint32_t)(c->r[0]));  /* 009c6c75 MOV dword ptr [0xae64f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6c7a RET */
}
__attribute__((noinline)) void fn_009c6c80(X86 *RECOMP_CTX c) {
    {   /* 009c6c80 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6c85u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c6c80u; recomp_jump(c, 0x9c6c85u); return;
}
__attribute__((noinline)) void fn_009c6c85(X86 *RECOMP_CTX c) {
    wr32(0xae6550u, (uint32_t)(c->r[0]));  /* 009c6c85 MOV dword ptr [0xae6550],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6c8a RET */
}
__attribute__((noinline)) void fn_009c6c90(X86 *RECOMP_CTX c) {
    {   /* 009c6c90 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6c95u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c6c90u; recomp_jump(c, 0x9c6c95u); return;
}
__attribute__((noinline)) void fn_009c6c95(X86 *RECOMP_CTX c) {
    wr32(0xae6570u, (uint32_t)(c->r[0]));  /* 009c6c95 MOV dword ptr [0xae6570],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6c9a RET */
}
__attribute__((noinline)) void fn_009c6ca0(X86 *RECOMP_CTX c) {
    {   /* 009c6ca0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6ca5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c6ca0u; recomp_jump(c, 0x9c6ca5u); return;
}
__attribute__((noinline)) void fn_009c6ca5(X86 *RECOMP_CTX c) {
    wr32(0xae656cu, (uint32_t)(c->r[0]));  /* 009c6ca5 MOV dword ptr [0xae656c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6caa RET */
}
__attribute__((noinline)) void fn_009c6cb0(X86 *RECOMP_CTX c) {
    {   /* 009c6cb0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6cb5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c6cb0u; recomp_jump(c, 0x9c6cb5u); return;
}
__attribute__((noinline)) void fn_009c6cb5(X86 *RECOMP_CTX c) {
    wr32(0xae65acu, (uint32_t)(c->r[0]));  /* 009c6cb5 MOV dword ptr [0xae65ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6cba RET */
}
__attribute__((noinline)) void fn_009c6cc0(X86 *RECOMP_CTX c) {
    {   /* 009c6cc0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6cc5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c6cc0u; recomp_jump(c, 0x9c6cc5u); return;
}
__attribute__((noinline)) void fn_009c6cc5(X86 *RECOMP_CTX c) {
    wr32(0xae6568u, (uint32_t)(c->r[0]));  /* 009c6cc5 MOV dword ptr [0xae6568],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6cca RET */
}
__attribute__((noinline)) void fn_009c6cd0(X86 *RECOMP_CTX c) {
    {   /* 009c6cd0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6cd5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c6cd0u; recomp_jump(c, 0x9c6cd5u); return;
}
__attribute__((noinline)) void fn_009c6cd5(X86 *RECOMP_CTX c) {
    wr32(0xae6510u, (uint32_t)(c->r[0]));  /* 009c6cd5 MOV dword ptr [0xae6510],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6cda RET */
}
__attribute__((noinline)) void fn_009c6ce0(X86 *RECOMP_CTX c) {
    {   /* 009c6ce0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6ce5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c6ce0u; recomp_jump(c, 0x9c6ce5u); return;
}
__attribute__((noinline)) void fn_009c6ce5(X86 *RECOMP_CTX c) {
    wr32(0xae65bcu, (uint32_t)(c->r[0]));  /* 009c6ce5 MOV dword ptr [0xae65bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6cea RET */
}
__attribute__((noinline)) void fn_009c6cf0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae65dcu;  /* 009c6cf0 MOV ECX,0xae65dc */
    c->eip = 0x9c6cf5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c6cf5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c6d00(X86 *RECOMP_CTX c) {
    {   /* 009c6d00 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6d02 PUSH 0xa344d8 */
        uint32_t v_ = 0xa344d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6554u;  /* 009c6d07 MOV ECX,0xae6554 */
    {   /* 009c6d0c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6d11u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6d0cu; recomp_jump(c, 0x9c6d11u); return;
}
__attribute__((noinline)) void fn_009c6d11(X86 *RECOMP_CTX c) {
    {   /* 009c6d11 PUSH 0x9e8bf0 */
        uint32_t v_ = 0x9e8bf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6d16 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6d1bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6d16u; recomp_jump(c, 0x9c6d1bu); return;
}
__attribute__((noinline)) void fn_009c6d1b(X86 *RECOMP_CTX c) {
    {   /* 009c6d1b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6d1c RET */
}
__attribute__((noinline)) void fn_009c6d20(X86 *RECOMP_CTX c) {
    {   /* 009c6d20 PUSH 0x40e00000 */
        uint32_t v_ = 0x40e00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6d25 PUSH 0xa344f8 */
        uint32_t v_ = 0xa344f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae64f4u;  /* 009c6d2a MOV ECX,0xae64f4 */
    {   /* 009c6d2f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6d34u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6d2fu; recomp_jump(c, 0x9c6d34u); return;
}
__attribute__((noinline)) void fn_009c6d34(X86 *RECOMP_CTX c) {
    {   /* 009c6d34 PUSH 0x9e8c00 */
        uint32_t v_ = 0x9e8c00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6d39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6d3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6d39u; recomp_jump(c, 0x9c6d3eu); return;
}
__attribute__((noinline)) void fn_009c6d3e(X86 *RECOMP_CTX c) {
    {   /* 009c6d3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6d3f RET */
}
__attribute__((noinline)) void fn_009c6d40(X86 *RECOMP_CTX c) {
    {   /* 009c6d40 PUSH 0x41700000 */
        uint32_t v_ = 0x41700000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6d45 PUSH 0xa34514 */
        uint32_t v_ = 0xa34514u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae655cu;  /* 009c6d4a MOV ECX,0xae655c */
    {   /* 009c6d4f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6d54u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6d4fu; recomp_jump(c, 0x9c6d54u); return;
}
__attribute__((noinline)) void fn_009c6d54(X86 *RECOMP_CTX c) {
    {   /* 009c6d54 PUSH 0x9e8c10 */
        uint32_t v_ = 0x9e8c10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6d59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6d5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6d59u; recomp_jump(c, 0x9c6d5eu); return;
}
__attribute__((noinline)) void fn_009c6d5e(X86 *RECOMP_CTX c) {
    {   /* 009c6d5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6d5f RET */
}
__attribute__((noinline)) void fn_009c6d60(X86 *RECOMP_CTX c) {
    {   /* 009c6d60 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6d65 PUSH 0xa3452c */
        uint32_t v_ = 0xa3452cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae65a4u;  /* 009c6d6a MOV ECX,0xae65a4 */
    {   /* 009c6d6f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6d74u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6d6fu; recomp_jump(c, 0x9c6d74u); return;
}
__attribute__((noinline)) void fn_009c6d74(X86 *RECOMP_CTX c) {
    {   /* 009c6d74 PUSH 0x9e8c20 */
        uint32_t v_ = 0x9e8c20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6d79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6d7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6d79u; recomp_jump(c, 0x9c6d7eu); return;
}
__attribute__((noinline)) void fn_009c6d7e(X86 *RECOMP_CTX c) {
    {   /* 009c6d7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6d7f RET */
}
__attribute__((noinline)) void fn_009c6d80(X86 *RECOMP_CTX c) {
    {   /* 009c6d80 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6d85 PUSH 0xa34548 */
        uint32_t v_ = 0xa34548u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6514u;  /* 009c6d8a MOV ECX,0xae6514 */
    {   /* 009c6d8f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6d94u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6d8fu; recomp_jump(c, 0x9c6d94u); return;
}
__attribute__((noinline)) void fn_009c6d94(X86 *RECOMP_CTX c) {
    {   /* 009c6d94 PUSH 0x9e8c30 */
        uint32_t v_ = 0x9e8c30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6d99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6d9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6d99u; recomp_jump(c, 0x9c6d9eu); return;
}
__attribute__((noinline)) void fn_009c6d9e(X86 *RECOMP_CTX c) {
    {   /* 009c6d9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6d9f RET */
}
__attribute__((noinline)) void fn_009c6da0(X86 *RECOMP_CTX c) {
    {   /* 009c6da0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6da5 PUSH 0xa34564 */
        uint32_t v_ = 0xa34564u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae652cu;  /* 009c6daa MOV ECX,0xae652c */
    {   /* 009c6daf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6db4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6dafu; recomp_jump(c, 0x9c6db4u); return;
}
__attribute__((noinline)) void fn_009c6db4(X86 *RECOMP_CTX c) {
    {   /* 009c6db4 PUSH 0x9e8c40 */
        uint32_t v_ = 0x9e8c40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6db9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6dbeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6db9u; recomp_jump(c, 0x9c6dbeu); return;
}
__attribute__((noinline)) void fn_009c6dbe(X86 *RECOMP_CTX c) {
    {   /* 009c6dbe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6dbf RET */
}
__attribute__((noinline)) void fn_009c6dc0(X86 *RECOMP_CTX c) {
    {   /* 009c6dc0 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6dc5 PUSH 0xa34580 */
        uint32_t v_ = 0xa34580u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae659cu;  /* 009c6dca MOV ECX,0xae659c */
    {   /* 009c6dcf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6dd4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6dcfu; recomp_jump(c, 0x9c6dd4u); return;
}
__attribute__((noinline)) void fn_009c6dd4(X86 *RECOMP_CTX c) {
    {   /* 009c6dd4 PUSH 0x9e8c50 */
        uint32_t v_ = 0x9e8c50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6dd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6ddeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6dd9u; recomp_jump(c, 0x9c6ddeu); return;
}
__attribute__((noinline)) void fn_009c6dde(X86 *RECOMP_CTX c) {
    {   /* 009c6dde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6ddf RET */
}
__attribute__((noinline)) void fn_009c6de0(X86 *RECOMP_CTX c) {
    {   /* 009c6de0 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6de5 PUSH 0xa3459c */
        uint32_t v_ = 0xa3459cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae658cu;  /* 009c6dea MOV ECX,0xae658c */
    {   /* 009c6def CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6df4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6defu; recomp_jump(c, 0x9c6df4u); return;
}
__attribute__((noinline)) void fn_009c6df4(X86 *RECOMP_CTX c) {
    {   /* 009c6df4 PUSH 0x9e8c60 */
        uint32_t v_ = 0x9e8c60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6df9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6dfeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6df9u; recomp_jump(c, 0x9c6dfeu); return;
}
__attribute__((noinline)) void fn_009c6dfe(X86 *RECOMP_CTX c) {
    {   /* 009c6dfe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6dff RET */
}
__attribute__((noinline)) void fn_009c6e00(X86 *RECOMP_CTX c) {
    {   /* 009c6e00 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6e05 PUSH 0xa345b8 */
        uint32_t v_ = 0xa345b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae64d0u;  /* 009c6e0a MOV ECX,0xae64d0 */
    {   /* 009c6e0f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6e14u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6e0fu; recomp_jump(c, 0x9c6e14u); return;
}
__attribute__((noinline)) void fn_009c6e14(X86 *RECOMP_CTX c) {
    {   /* 009c6e14 PUSH 0x9e8c70 */
        uint32_t v_ = 0x9e8c70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6e19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6e1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6e19u; recomp_jump(c, 0x9c6e1eu); return;
}
__attribute__((noinline)) void fn_009c6e1e(X86 *RECOMP_CTX c) {
    {   /* 009c6e1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6e1f RET */
}
__attribute__((noinline)) void fn_009c6e20(X86 *RECOMP_CTX c) {
    {   /* 009c6e20 PUSH 0x40a00000 */
        uint32_t v_ = 0x40a00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6e25 PUSH 0xa345d0 */
        uint32_t v_ = 0xa345d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae65d0u;  /* 009c6e2a MOV ECX,0xae65d0 */
    {   /* 009c6e2f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6e34u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6e2fu; recomp_jump(c, 0x9c6e34u); return;
}
__attribute__((noinline)) void fn_009c6e34(X86 *RECOMP_CTX c) {
    {   /* 009c6e34 PUSH 0x9e8c80 */
        uint32_t v_ = 0x9e8c80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6e39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6e3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6e39u; recomp_jump(c, 0x9c6e3eu); return;
}
__attribute__((noinline)) void fn_009c6e3e(X86 *RECOMP_CTX c) {
    {   /* 009c6e3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6e3f RET */
}
__attribute__((noinline)) void fn_009c6e40(X86 *RECOMP_CTX c) {
    {   /* 009c6e40 PUSH 0x41f00000 */
        uint32_t v_ = 0x41f00000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6e45 PUSH 0xa345ec */
        uint32_t v_ = 0xa345ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae65e4u;  /* 009c6e4a MOV ECX,0xae65e4 */
    {   /* 009c6e4f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6e54u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6e4fu; recomp_jump(c, 0x9c6e54u); return;
}
__attribute__((noinline)) void fn_009c6e54(X86 *RECOMP_CTX c) {
    {   /* 009c6e54 PUSH 0x9e8c90 */
        uint32_t v_ = 0x9e8c90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6e59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6e5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6e59u; recomp_jump(c, 0x9c6e5eu); return;
}
__attribute__((noinline)) void fn_009c6e5e(X86 *RECOMP_CTX c) {
    {   /* 009c6e5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6e5f RET */
}
__attribute__((noinline)) void fn_009c6e60(X86 *RECOMP_CTX c) {
    {   /* 009c6e60 PUSH 0x41000000 */
        uint32_t v_ = 0x41000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6e65 PUSH 0xa34608 */
        uint32_t v_ = 0xa34608u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6520u;  /* 009c6e6a MOV ECX,0xae6520 */
    {   /* 009c6e6f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6e74u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6e6fu; recomp_jump(c, 0x9c6e74u); return;
}
__attribute__((noinline)) void fn_009c6e74(X86 *RECOMP_CTX c) {
    {   /* 009c6e74 PUSH 0x9e8ca0 */
        uint32_t v_ = 0x9e8ca0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6e79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6e7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6e79u; recomp_jump(c, 0x9c6e7eu); return;
}
__attribute__((noinline)) void fn_009c6e7e(X86 *RECOMP_CTX c) {
    {   /* 009c6e7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6e7f RET */
}
__attribute__((noinline)) void fn_009c6e80(X86 *RECOMP_CTX c) {
    {   /* 009c6e80 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6e85 PUSH 0xa34624 */
        uint32_t v_ = 0xa34624u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6594u;  /* 009c6e8a MOV ECX,0xae6594 */
    {   /* 009c6e8f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6e94u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6e8fu; recomp_jump(c, 0x9c6e94u); return;
}
__attribute__((noinline)) void fn_009c6e94(X86 *RECOMP_CTX c) {
    {   /* 009c6e94 PUSH 0x9e8cb0 */
        uint32_t v_ = 0x9e8cb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6e99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6e9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6e99u; recomp_jump(c, 0x9c6e9eu); return;
}
__attribute__((noinline)) void fn_009c6e9e(X86 *RECOMP_CTX c) {
    {   /* 009c6e9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6e9f RET */
}
__attribute__((noinline)) void fn_009c6ea0(X86 *RECOMP_CTX c) {
    {   /* 009c6ea0 PUSH 0x41000000 */
        uint32_t v_ = 0x41000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6ea5 PUSH 0xa34640 */
        uint32_t v_ = 0xa34640u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6534u;  /* 009c6eaa MOV ECX,0xae6534 */
    {   /* 009c6eaf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6eb4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6eafu; recomp_jump(c, 0x9c6eb4u); return;
}
__attribute__((noinline)) void fn_009c6eb4(X86 *RECOMP_CTX c) {
    {   /* 009c6eb4 PUSH 0x9e8cc0 */
        uint32_t v_ = 0x9e8cc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6eb9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6ebeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6eb9u; recomp_jump(c, 0x9c6ebeu); return;
}
__attribute__((noinline)) void fn_009c6ebe(X86 *RECOMP_CTX c) {
    {   /* 009c6ebe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6ebf RET */
}
__attribute__((noinline)) void fn_009c6ec0(X86 *RECOMP_CTX c) {
    {   /* 009c6ec0 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6ec5 PUSH 0xa3465c */
        uint32_t v_ = 0xa3465cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae64d8u;  /* 009c6eca MOV ECX,0xae64d8 */
    {   /* 009c6ecf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6ed4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6ecfu; recomp_jump(c, 0x9c6ed4u); return;
}
__attribute__((noinline)) void fn_009c6ed4(X86 *RECOMP_CTX c) {
    {   /* 009c6ed4 PUSH 0x9e8cd0 */
        uint32_t v_ = 0x9e8cd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6ed9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6edeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6ed9u; recomp_jump(c, 0x9c6edeu); return;
}
__attribute__((noinline)) void fn_009c6ede(X86 *RECOMP_CTX c) {
    {   /* 009c6ede POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6edf RET */
}
__attribute__((noinline)) void fn_009c6ee0(X86 *RECOMP_CTX c) {
    {   /* 009c6ee0 PUSH 0x41000000 */
        uint32_t v_ = 0x41000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6ee5 PUSH 0xa34678 */
        uint32_t v_ = 0xa34678u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae64e0u;  /* 009c6eea MOV ECX,0xae64e0 */
    {   /* 009c6eef CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6ef4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6eefu; recomp_jump(c, 0x9c6ef4u); return;
}
__attribute__((noinline)) void fn_009c6ef4(X86 *RECOMP_CTX c) {
    {   /* 009c6ef4 PUSH 0x9e8ce0 */
        uint32_t v_ = 0x9e8ce0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6ef9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6efeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6ef9u; recomp_jump(c, 0x9c6efeu); return;
}
__attribute__((noinline)) void fn_009c6efe(X86 *RECOMP_CTX c) {
    {   /* 009c6efe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6eff RET */
}
__attribute__((noinline)) void fn_009c6f00(X86 *RECOMP_CTX c) {
    {   /* 009c6f00 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6f05 PUSH 0xa34694 */
        uint32_t v_ = 0xa34694u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae65f4u;  /* 009c6f0a MOV ECX,0xae65f4 */
    {   /* 009c6f0f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6f14u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6f0fu; recomp_jump(c, 0x9c6f14u); return;
}
__attribute__((noinline)) void fn_009c6f14(X86 *RECOMP_CTX c) {
    {   /* 009c6f14 PUSH 0x9e8cf0 */
        uint32_t v_ = 0x9e8cf0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6f19 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6f1eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6f19u; recomp_jump(c, 0x9c6f1eu); return;
}
__attribute__((noinline)) void fn_009c6f1e(X86 *RECOMP_CTX c) {
    {   /* 009c6f1e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6f1f RET */
}
__attribute__((noinline)) void fn_009c6f20(X86 *RECOMP_CTX c) {
    {   /* 009c6f20 PUSH 0x41000000 */
        uint32_t v_ = 0x41000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6f25 PUSH 0xa346b0 */
        uint32_t v_ = 0xa346b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae65b4u;  /* 009c6f2a MOV ECX,0xae65b4 */
    {   /* 009c6f2f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6f34u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6f2fu; recomp_jump(c, 0x9c6f34u); return;
}
__attribute__((noinline)) void fn_009c6f34(X86 *RECOMP_CTX c) {
    {   /* 009c6f34 PUSH 0x9e8d00 */
        uint32_t v_ = 0x9e8d00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6f39 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6f3eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6f39u; recomp_jump(c, 0x9c6f3eu); return;
}
__attribute__((noinline)) void fn_009c6f3e(X86 *RECOMP_CTX c) {
    {   /* 009c6f3e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6f3f RET */
}
__attribute__((noinline)) void fn_009c6f40(X86 *RECOMP_CTX c) {
    {   /* 009c6f40 PUSH 0x41c80000 */
        uint32_t v_ = 0x41c80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6f45 PUSH 0xa346d0 */
        uint32_t v_ = 0xa346d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae65c0u;  /* 009c6f4a MOV ECX,0xae65c0 */
    {   /* 009c6f4f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6f54u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6f4fu; recomp_jump(c, 0x9c6f54u); return;
}
__attribute__((noinline)) void fn_009c6f54(X86 *RECOMP_CTX c) {
    {   /* 009c6f54 PUSH 0x9e8d10 */
        uint32_t v_ = 0x9e8d10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6f59 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6f5eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6f59u; recomp_jump(c, 0x9c6f5eu); return;
}
__attribute__((noinline)) void fn_009c6f5e(X86 *RECOMP_CTX c) {
    {   /* 009c6f5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6f5f RET */
}
__attribute__((noinline)) void fn_009c6f60(X86 *RECOMP_CTX c) {
    {   /* 009c6f60 PUSH 0x3f8ccccd */
        uint32_t v_ = 0x3f8ccccdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6f65 PUSH 0xa346ec */
        uint32_t v_ = 0xa346ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6548u;  /* 009c6f6a MOV ECX,0xae6548 */
    {   /* 009c6f6f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6f74u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6f6fu; recomp_jump(c, 0x9c6f74u); return;
}
__attribute__((noinline)) void fn_009c6f74(X86 *RECOMP_CTX c) {
    {   /* 009c6f74 PUSH 0x9e8d20 */
        uint32_t v_ = 0x9e8d20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6f79 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6f7eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6f79u; recomp_jump(c, 0x9c6f7eu); return;
}
__attribute__((noinline)) void fn_009c6f7e(X86 *RECOMP_CTX c) {
    {   /* 009c6f7e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6f7f RET */
}
__attribute__((noinline)) void fn_009c6f80(X86 *RECOMP_CTX c) {
    {   /* 009c6f80 PUSH 0x3f733333 */
        uint32_t v_ = 0x3f733333u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6f85 PUSH 0xa34708 */
        uint32_t v_ = 0xa34708u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae657cu;  /* 009c6f8a MOV ECX,0xae657c */
    {   /* 009c6f8f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6f94u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6f8fu; recomp_jump(c, 0x9c6f94u); return;
}
__attribute__((noinline)) void fn_009c6f94(X86 *RECOMP_CTX c) {
    {   /* 009c6f94 PUSH 0x9e8d30 */
        uint32_t v_ = 0x9e8d30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6f99 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6f9eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6f99u; recomp_jump(c, 0x9c6f9eu); return;
}
__attribute__((noinline)) void fn_009c6f9e(X86 *RECOMP_CTX c) {
    {   /* 009c6f9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6f9f RET */
}
__attribute__((noinline)) void fn_009c6fa0(X86 *RECOMP_CTX c) {
    {   /* 009c6fa0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6fa2 PUSH 0xa34724 */
        uint32_t v_ = 0xa34724u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6574u;  /* 009c6fa7 MOV ECX,0xae6574 */
    {   /* 009c6fac CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6fb1u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c6facu; recomp_jump(c, 0x9c6fb1u); return;
}
__attribute__((noinline)) void fn_009c6fb1(X86 *RECOMP_CTX c) {
    {   /* 009c6fb1 PUSH 0x9e8d40 */
        uint32_t v_ = 0x9e8d40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6fb6 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6fbbu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6fb6u; recomp_jump(c, 0x9c6fbbu); return;
}
__attribute__((noinline)) void fn_009c6fbb(X86 *RECOMP_CTX c) {
    {   /* 009c6fbb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6fbc RET */
}
__attribute__((noinline)) void fn_009c6fc0(X86 *RECOMP_CTX c) {
    {   /* 009c6fc0 PUSH 0x3f666666 */
        uint32_t v_ = 0x3f666666u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6fc5 PUSH 0xa34744 */
        uint32_t v_ = 0xa34744u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6584u;  /* 009c6fca MOV ECX,0xae6584 */
    {   /* 009c6fcf CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6fd4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6fcfu; recomp_jump(c, 0x9c6fd4u); return;
}
__attribute__((noinline)) void fn_009c6fd4(X86 *RECOMP_CTX c) {
    {   /* 009c6fd4 PUSH 0x9e8d50 */
        uint32_t v_ = 0x9e8d50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6fd9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6fdeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6fd9u; recomp_jump(c, 0x9c6fdeu); return;
}
__attribute__((noinline)) void fn_009c6fde(X86 *RECOMP_CTX c) {
    {   /* 009c6fde POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6fdf RET */
}
__attribute__((noinline)) void fn_009c6fe0(X86 *RECOMP_CTX c) {
    {   /* 009c6fe0 PUSH 0x44898000 */
        uint32_t v_ = 0x44898000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6fe5 PUSH 0xa3475c */
        uint32_t v_ = 0xa3475cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6504u;  /* 009c6fea MOV ECX,0xae6504 */
    {   /* 009c6fef CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6ff4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c6fefu; recomp_jump(c, 0x9c6ff4u); return;
}
__attribute__((noinline)) void fn_009c6ff4(X86 *RECOMP_CTX c) {
    {   /* 009c6ff4 PUSH 0x9e8d60 */
        uint32_t v_ = 0x9e8d60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c6ff9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c6ffeu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c6ff9u; recomp_jump(c, 0x9c6ffeu); return;
}
__attribute__((noinline)) void fn_009c6ffe(X86 *RECOMP_CTX c) {
    {   /* 009c6ffe POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c6fff RET */
}
__attribute__((noinline)) void fn_009c7000(X86 *RECOMP_CTX c) {
    {   /* 009c7000 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7002 PUSH 0xa34778 */
        uint32_t v_ = 0xa34778u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae65c8u;  /* 009c7007 MOV ECX,0xae65c8 */
    {   /* 009c700c CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7011u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c700cu; recomp_jump(c, 0x9c7011u); return;
}
__attribute__((noinline)) void fn_009c7011(X86 *RECOMP_CTX c) {
    {   /* 009c7011 PUSH 0x9e8d70 */
        uint32_t v_ = 0x9e8d70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7016 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c701bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c7016u; recomp_jump(c, 0x9c701bu); return;
}
__attribute__((noinline)) void fn_009c701b(X86 *RECOMP_CTX c) {
    {   /* 009c701b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c701c RET */
}
__attribute__((noinline)) void fn_009c7020(X86 *RECOMP_CTX c) {
    {   /* 009c7020 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae64c0u;  /* 009c7022 MOV ECX,0xae64c0 */
    {   /* 009c7027 CALL 0x698eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c702cu);
        recomp_call(c, 0x698eb0u);
    }
    c->eip = 0x9c7027u; recomp_jump(c, 0x9c702cu); return;
}
__attribute__((noinline)) void fn_009c702c(X86 *RECOMP_CTX c) {
    {   /* 009c702c PUSH 0x9e8be0 */
        uint32_t v_ = 0x9e8be0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7031 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7036u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c7031u; recomp_jump(c, 0x9c7036u); return;
}
__attribute__((noinline)) void fn_009c7036(X86 *RECOMP_CTX c) {
    {   /* 009c7036 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7037 RET */
}
__attribute__((noinline)) void fn_009c7040(X86 *RECOMP_CTX c) {
    {   /* 009c7040 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7045u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c7040u; recomp_jump(c, 0x9c7045u); return;
}
__attribute__((noinline)) void fn_009c7045(X86 *RECOMP_CTX c) {
    wr32(0xae66b0u, (uint32_t)(c->r[0]));  /* 009c7045 MOV dword ptr [0xae66b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c704a RET */
}
__attribute__((noinline)) void fn_009c7050(X86 *RECOMP_CTX c) {
    {   /* 009c7050 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7055u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c7050u; recomp_jump(c, 0x9c7055u); return;
}
__attribute__((noinline)) void fn_009c7055(X86 *RECOMP_CTX c) {
    wr32(0xae6694u, (uint32_t)(c->r[0]));  /* 009c7055 MOV dword ptr [0xae6694],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c705a RET */
}
__attribute__((noinline)) void fn_009c7060(X86 *RECOMP_CTX c) {
    {   /* 009c7060 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7065u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c7060u; recomp_jump(c, 0x9c7065u); return;
}
__attribute__((noinline)) void fn_009c7065(X86 *RECOMP_CTX c) {
    wr32(0xae66acu, (uint32_t)(c->r[0]));  /* 009c7065 MOV dword ptr [0xae66ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c706a RET */
}
__attribute__((noinline)) void fn_009c7070(X86 *RECOMP_CTX c) {
    {   /* 009c7070 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7075u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c7070u; recomp_jump(c, 0x9c7075u); return;
}
__attribute__((noinline)) void fn_009c7075(X86 *RECOMP_CTX c) {
    wr32(0xae66dcu, (uint32_t)(c->r[0]));  /* 009c7075 MOV dword ptr [0xae66dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c707a RET */
}
__attribute__((noinline)) void fn_009c7080(X86 *RECOMP_CTX c) {
    {   /* 009c7080 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7085u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c7080u; recomp_jump(c, 0x9c7085u); return;
}
__attribute__((noinline)) void fn_009c7085(X86 *RECOMP_CTX c) {
    wr32(0xae66b8u, (uint32_t)(c->r[0]));  /* 009c7085 MOV dword ptr [0xae66b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c708a RET */
}
__attribute__((noinline)) void fn_009c7090(X86 *RECOMP_CTX c) {
    {   /* 009c7090 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7095u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c7090u; recomp_jump(c, 0x9c7095u); return;
}
__attribute__((noinline)) void fn_009c7095(X86 *RECOMP_CTX c) {
    wr32(0xae6690u, (uint32_t)(c->r[0]));  /* 009c7095 MOV dword ptr [0xae6690],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c709a RET */
}
__attribute__((noinline)) void fn_009c70a0(X86 *RECOMP_CTX c) {
    {   /* 009c70a0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c70a5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c70a0u; recomp_jump(c, 0x9c70a5u); return;
}
__attribute__((noinline)) void fn_009c70a5(X86 *RECOMP_CTX c) {
    wr32(0xae66e8u, (uint32_t)(c->r[0]));  /* 009c70a5 MOV dword ptr [0xae66e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c70aa RET */
}
__attribute__((noinline)) void fn_009c70b0(X86 *RECOMP_CTX c) {
    {   /* 009c70b0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c70b5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c70b0u; recomp_jump(c, 0x9c70b5u); return;
}
__attribute__((noinline)) void fn_009c70b5(X86 *RECOMP_CTX c) {
    wr32(0xae669cu, (uint32_t)(c->r[0]));  /* 009c70b5 MOV dword ptr [0xae669c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c70ba RET */
}
__attribute__((noinline)) void fn_009c70c0(X86 *RECOMP_CTX c) {
    {   /* 009c70c0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c70c5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c70c0u; recomp_jump(c, 0x9c70c5u); return;
}
__attribute__((noinline)) void fn_009c70c5(X86 *RECOMP_CTX c) {
    wr32(0xae66a4u, (uint32_t)(c->r[0]));  /* 009c70c5 MOV dword ptr [0xae66a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c70ca RET */
}
__attribute__((noinline)) void fn_009c70d0(X86 *RECOMP_CTX c) {
    {   /* 009c70d0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c70d5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c70d0u; recomp_jump(c, 0x9c70d5u); return;
}
__attribute__((noinline)) void fn_009c70d5(X86 *RECOMP_CTX c) {
    wr32(0xae66ecu, (uint32_t)(c->r[0]));  /* 009c70d5 MOV dword ptr [0xae66ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c70da RET */
}
__attribute__((noinline)) void fn_009c70e0(X86 *RECOMP_CTX c) {
    {   /* 009c70e0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c70e5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c70e0u; recomp_jump(c, 0x9c70e5u); return;
}
__attribute__((noinline)) void fn_009c70e5(X86 *RECOMP_CTX c) {
    wr32(0xae66d4u, (uint32_t)(c->r[0]));  /* 009c70e5 MOV dword ptr [0xae66d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c70ea RET */
}
__attribute__((noinline)) void fn_009c70f0(X86 *RECOMP_CTX c) {
    {   /* 009c70f0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c70f5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c70f0u; recomp_jump(c, 0x9c70f5u); return;
}
__attribute__((noinline)) void fn_009c70f5(X86 *RECOMP_CTX c) {
    wr32(0xae66a0u, (uint32_t)(c->r[0]));  /* 009c70f5 MOV dword ptr [0xae66a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c70fa RET */
}
__attribute__((noinline)) void fn_009c7100(X86 *RECOMP_CTX c) {
    {   /* 009c7100 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7105u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c7100u; recomp_jump(c, 0x9c7105u); return;
}
__attribute__((noinline)) void fn_009c7105(X86 *RECOMP_CTX c) {
    wr32(0xae66e4u, (uint32_t)(c->r[0]));  /* 009c7105 MOV dword ptr [0xae66e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c710a RET */
}
__attribute__((noinline)) void fn_009c7110(X86 *RECOMP_CTX c) {
    {   /* 009c7110 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7115u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c7110u; recomp_jump(c, 0x9c7115u); return;
}
__attribute__((noinline)) void fn_009c7115(X86 *RECOMP_CTX c) {
    wr32(0xae6698u, (uint32_t)(c->r[0]));  /* 009c7115 MOV dword ptr [0xae6698],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c711a RET */
}
__attribute__((noinline)) void fn_009c7120(X86 *RECOMP_CTX c) {
    {   /* 009c7120 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7125u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c7120u; recomp_jump(c, 0x9c7125u); return;
}
__attribute__((noinline)) void fn_009c7125(X86 *RECOMP_CTX c) {
    wr32(0xae66b4u, (uint32_t)(c->r[0]));  /* 009c7125 MOV dword ptr [0xae66b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c712a RET */
}
__attribute__((noinline)) void fn_009c7130(X86 *RECOMP_CTX c) {
    {   /* 009c7130 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7135u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c7130u; recomp_jump(c, 0x9c7135u); return;
}
__attribute__((noinline)) void fn_009c7135(X86 *RECOMP_CTX c) {
    wr32(0xae66c4u, (uint32_t)(c->r[0]));  /* 009c7135 MOV dword ptr [0xae66c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c713a RET */
}
__attribute__((noinline)) void fn_009c7140(X86 *RECOMP_CTX c) {
    {   /* 009c7140 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7145u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c7140u; recomp_jump(c, 0x9c7145u); return;
}
__attribute__((noinline)) void fn_009c7145(X86 *RECOMP_CTX c) {
    wr32(0xae66c0u, (uint32_t)(c->r[0]));  /* 009c7145 MOV dword ptr [0xae66c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c714a RET */
}
__attribute__((noinline)) void fn_009c7150(X86 *RECOMP_CTX c) {
    {   /* 009c7150 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7155u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c7150u; recomp_jump(c, 0x9c7155u); return;
}
__attribute__((noinline)) void fn_009c7155(X86 *RECOMP_CTX c) {
    wr32(0xae66d0u, (uint32_t)(c->r[0]));  /* 009c7155 MOV dword ptr [0xae66d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c715a RET */
}
__attribute__((noinline)) void fn_009c7160(X86 *RECOMP_CTX c) {
    {   /* 009c7160 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7165u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c7160u; recomp_jump(c, 0x9c7165u); return;
}
__attribute__((noinline)) void fn_009c7165(X86 *RECOMP_CTX c) {
    wr32(0xae66bcu, (uint32_t)(c->r[0]));  /* 009c7165 MOV dword ptr [0xae66bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c716a RET */
}
__attribute__((noinline)) void fn_009c7170(X86 *RECOMP_CTX c) {
    {   /* 009c7170 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7175u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c7170u; recomp_jump(c, 0x9c7175u); return;
}
__attribute__((noinline)) void fn_009c7175(X86 *RECOMP_CTX c) {
    wr32(0xae66a8u, (uint32_t)(c->r[0]));  /* 009c7175 MOV dword ptr [0xae66a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c717a RET */
}
__attribute__((noinline)) void fn_009c7180(X86 *RECOMP_CTX c) {
    {   /* 009c7180 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7185u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c7180u; recomp_jump(c, 0x9c7185u); return;
}
__attribute__((noinline)) void fn_009c7185(X86 *RECOMP_CTX c) {
    wr32(0xae66d8u, (uint32_t)(c->r[0]));  /* 009c7185 MOV dword ptr [0xae66d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c718a RET */
}
__attribute__((noinline)) void fn_009c7190(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae66e0u;  /* 009c7190 MOV ECX,0xae66e0 */
    c->eip = 0x9c7195u; recomp_jump(c, 0x6f0c20u); return;  /* 009c7195 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c71a0(X86 *RECOMP_CTX c) {
    {   /* 009c71a0 PUSH 0x41200000 */
        uint32_t v_ = 0x41200000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c71a5 PUSH 0xa3482c */
        uint32_t v_ = 0xa3482cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae66c8u;  /* 009c71aa MOV ECX,0xae66c8 */
    {   /* 009c71af CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c71b4u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c71afu; recomp_jump(c, 0x9c71b4u); return;
}
__attribute__((noinline)) void fn_009c71b4(X86 *RECOMP_CTX c) {
    {   /* 009c71b4 PUSH 0x9e8d80 */
        uint32_t v_ = 0x9e8d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c71b9 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c71beu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c71b9u; recomp_jump(c, 0x9c71beu); return;
}
__attribute__((noinline)) void fn_009c71be(X86 *RECOMP_CTX c) {
    {   /* 009c71be POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c71bf RET */
}
__attribute__((noinline)) void fn_009c71c0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35048u));  /* 009c71c0 FLD double ptr [0xa35048] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c71c6 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c71c8 FADD ST0,ST0 */
    {   /* 009c71ca FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c71d0 FSTP float ptr [0xae6754] */
        wrf32(0xae6754u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c71d6 RET */
}
__attribute__((noinline)) void fn_009c71e0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35050u));  /* 009c71e0 FLD double ptr [0xa35050] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c71e6 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c71e8 FADD ST0,ST0 */
    {   /* 009c71ea FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c71f0 FSTP float ptr [0xae6700] */
        wrf32(0xae6700u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c71f6 RET */
}
__attribute__((noinline)) void fn_009c7200(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35058u));  /* 009c7200 FLD double ptr [0xa35058] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7206 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7208 FADD ST0,ST0 */
    {   /* 009c720a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7210 FSTP float ptr [0xae671c] */
        wrf32(0xae671cu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7216 RET */
}
__attribute__((noinline)) void fn_009c7220(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35060u));  /* 009c7220 FLD double ptr [0xa35060] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7226 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7228 FADD ST0,ST0 */
    {   /* 009c722a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7230 FSTP float ptr [0xae6718] */
        wrf32(0xae6718u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7236 RET */
}
__attribute__((noinline)) void fn_009c7240(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35068u));  /* 009c7240 FLD double ptr [0xa35068] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7246 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7248 FADD ST0,ST0 */
    {   /* 009c724a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7250 FSTP float ptr [0xae6720] */
        wrf32(0xae6720u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7256 RET */
}
__attribute__((noinline)) void fn_009c7260(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35070u));  /* 009c7260 FLD double ptr [0xa35070] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7266 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7268 FADD ST0,ST0 */
    {   /* 009c726a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7270 FSTP float ptr [0xae66f4] */
        wrf32(0xae66f4u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7276 RET */
}
__attribute__((noinline)) void fn_009c7280(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35078u));  /* 009c7280 FLD double ptr [0xa35078] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7286 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7288 FADD ST0,ST0 */
    {   /* 009c728a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7290 FSTP float ptr [0xae6768] */
        wrf32(0xae6768u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7296 RET */
}
__attribute__((noinline)) void fn_009c72a0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35080u));  /* 009c72a0 FLD double ptr [0xa35080] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c72a6 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c72a8 FADD ST0,ST0 */
    {   /* 009c72aa FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c72b0 FSTP float ptr [0xae675c] */
        wrf32(0xae675cu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c72b6 RET */
}
__attribute__((noinline)) void fn_009c72c0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35088u));  /* 009c72c0 FLD double ptr [0xa35088] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c72c6 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c72c8 FADD ST0,ST0 */
    {   /* 009c72ca FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c72d0 FSTP float ptr [0xae66f8] */
        wrf32(0xae66f8u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c72d6 RET */
}
__attribute__((noinline)) void fn_009c72e0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35090u));  /* 009c72e0 FLD double ptr [0xa35090] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c72e6 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c72e8 FADD ST0,ST0 */
    {   /* 009c72ea FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c72f0 FSTP float ptr [0xae6738] */
        wrf32(0xae6738u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c72f6 RET */
}
__attribute__((noinline)) void fn_009c7300(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35098u));  /* 009c7300 FLD double ptr [0xa35098] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7306 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7308 FADD ST0,ST0 */
    {   /* 009c730a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7310 FSTP float ptr [0xae6750] */
        wrf32(0xae6750u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7316 RET */
}
__attribute__((noinline)) void fn_009c7320(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa350a0u));  /* 009c7320 FLD double ptr [0xa350a0] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7326 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7328 FADD ST0,ST0 */
    {   /* 009c732a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7330 FSTP float ptr [0xae672c] */
        wrf32(0xae672cu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7336 RET */
}
__attribute__((noinline)) void fn_009c7340(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa350a8u));  /* 009c7340 FLD double ptr [0xa350a8] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7346 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7348 FADD ST0,ST0 */
    {   /* 009c734a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7350 FSTP float ptr [0xae66fc] */
        wrf32(0xae66fcu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7356 RET */
}
__attribute__((noinline)) void fn_009c7360(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa350b0u));  /* 009c7360 FLD double ptr [0xa350b0] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7366 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7368 FADD ST0,ST0 */
    {   /* 009c736a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7370 FSTP float ptr [0xae6760] */
        wrf32(0xae6760u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7376 RET */
}
__attribute__((noinline)) void fn_009c7380(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa350b8u));  /* 009c7380 FLD double ptr [0xa350b8] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7386 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7388 FADD ST0,ST0 */
    {   /* 009c738a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7390 FSTP float ptr [0xae66f0] */
        wrf32(0xae66f0u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7396 RET */
}
__attribute__((noinline)) void fn_009c73a0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa350c0u));  /* 009c73a0 FLD double ptr [0xa350c0] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c73a6 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c73a8 FADD ST0,ST0 */
    {   /* 009c73aa FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c73b0 FSTP float ptr [0xae6728] */
        wrf32(0xae6728u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c73b6 RET */
}
__attribute__((noinline)) void fn_009c73c0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa350c8u));  /* 009c73c0 FLD double ptr [0xa350c8] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c73c6 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c73c8 FADD ST0,ST0 */
    {   /* 009c73ca FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c73d0 FSTP float ptr [0xae6748] */
        wrf32(0xae6748u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c73d6 RET */
}
__attribute__((noinline)) void fn_009c73e0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa350d0u));  /* 009c73e0 FLD double ptr [0xa350d0] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c73e6 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c73e8 FADD ST0,ST0 */
    {   /* 009c73ea FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c73f0 FSTP float ptr [0xae674c] */
        wrf32(0xae674cu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c73f6 RET */
}
__attribute__((noinline)) void fn_009c7400(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa350d8u));  /* 009c7400 FLD double ptr [0xa350d8] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7406 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7408 FADD ST0,ST0 */
    {   /* 009c740a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7410 FSTP float ptr [0xae6724] */
        wrf32(0xae6724u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7416 RET */
}
__attribute__((noinline)) void fn_009c7420(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa350e0u));  /* 009c7420 FLD double ptr [0xa350e0] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7426 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7428 FADD ST0,ST0 */
    {   /* 009c742a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7430 FSTP float ptr [0xae6764] */
        wrf32(0xae6764u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7436 RET */
}
__attribute__((noinline)) void fn_009c7440(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa350e8u));  /* 009c7440 FLD double ptr [0xa350e8] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7446 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7448 FADD ST0,ST0 */
    {   /* 009c744a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7450 FSTP float ptr [0xae6740] */
        wrf32(0xae6740u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7456 RET */
}
__attribute__((noinline)) void fn_009c7460(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa350f0u));  /* 009c7460 FLD double ptr [0xa350f0] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7466 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7468 FADD ST0,ST0 */
    {   /* 009c746a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7470 FSTP float ptr [0xae6730] */
        wrf32(0xae6730u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7476 RET */
}
__attribute__((noinline)) void fn_009c7480(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa350f8u));  /* 009c7480 FLD double ptr [0xa350f8] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7486 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7488 FADD ST0,ST0 */
    {   /* 009c748a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7490 FSTP float ptr [0xae6710] */
        wrf32(0xae6710u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7496 RET */
}
__attribute__((noinline)) void fn_009c74a0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35100u));  /* 009c74a0 FLD double ptr [0xa35100] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c74a6 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c74a8 FADD ST0,ST0 */
    {   /* 009c74aa FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c74b0 FSTP float ptr [0xae6758] */
        wrf32(0xae6758u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c74b6 RET */
}
__attribute__((noinline)) void fn_009c74c0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35108u));  /* 009c74c0 FLD double ptr [0xa35108] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c74c6 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c74c8 FADD ST0,ST0 */
    {   /* 009c74ca FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c74d0 FSTP float ptr [0xae6714] */
        wrf32(0xae6714u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c74d6 RET */
}
__attribute__((noinline)) void fn_009c74e0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35110u));  /* 009c74e0 FLD double ptr [0xa35110] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c74e6 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c74e8 FADD ST0,ST0 */
    {   /* 009c74ea FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c74f0 FSTP float ptr [0xae6708] */
        wrf32(0xae6708u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c74f6 RET */
}
__attribute__((noinline)) void fn_009c7500(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35118u));  /* 009c7500 FLD double ptr [0xa35118] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7506 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7508 FADD ST0,ST0 */
    {   /* 009c750a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7510 FSTP float ptr [0xae6734] */
        wrf32(0xae6734u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7516 RET */
}
__attribute__((noinline)) void fn_009c7520(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35120u));  /* 009c7520 FLD double ptr [0xa35120] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7526 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7528 FADD ST0,ST0 */
    {   /* 009c752a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7530 FSTP float ptr [0xae6704] */
        wrf32(0xae6704u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7536 RET */
}
__attribute__((noinline)) void fn_009c7540(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35128u));  /* 009c7540 FLD double ptr [0xa35128] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7546 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7548 FADD ST0,ST0 */
    {   /* 009c754a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7550 FSTP float ptr [0xae670c] */
        wrf32(0xae670cu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7556 RET */
}
__attribute__((noinline)) void fn_009c7560(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35130u));  /* 009c7560 FLD double ptr [0xa35130] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7566 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7568 FADD ST0,ST0 */
    {   /* 009c756a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7570 FSTP float ptr [0xae6744] */
        wrf32(0xae6744u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7576 RET */
}
__attribute__((noinline)) void fn_009c7580(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa35138u));  /* 009c7580 FLD double ptr [0xa35138] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 009c7586 FCOS */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 009c7588 FADD ST0,ST0 */
    {   /* 009c758a FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c7590 FSTP float ptr [0xae673c] */
        wrf32(0xae673cu, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7596 RET */
}
__attribute__((noinline)) void fn_009c75a0(X86 *RECOMP_CTX c) {
    {   /* 009c75a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c75a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c75a0u; recomp_jump(c, 0x9c75a5u); return;
}
__attribute__((noinline)) void fn_009c75a5(X86 *RECOMP_CTX c) {
    wr32(0xae6794u, (uint32_t)(c->r[0]));  /* 009c75a5 MOV dword ptr [0xae6794],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c75aa RET */
}
__attribute__((noinline)) void fn_009c75b0(X86 *RECOMP_CTX c) {
    {   /* 009c75b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c75b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c75b0u; recomp_jump(c, 0x9c75b5u); return;
}
__attribute__((noinline)) void fn_009c75b5(X86 *RECOMP_CTX c) {
    wr32(0xae6778u, (uint32_t)(c->r[0]));  /* 009c75b5 MOV dword ptr [0xae6778],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c75ba RET */
}
__attribute__((noinline)) void fn_009c75c0(X86 *RECOMP_CTX c) {
    {   /* 009c75c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c75c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c75c0u; recomp_jump(c, 0x9c75c5u); return;
}
__attribute__((noinline)) void fn_009c75c5(X86 *RECOMP_CTX c) {
    wr32(0xae6790u, (uint32_t)(c->r[0]));  /* 009c75c5 MOV dword ptr [0xae6790],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c75ca RET */
}
__attribute__((noinline)) void fn_009c75d0(X86 *RECOMP_CTX c) {
    {   /* 009c75d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c75d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c75d0u; recomp_jump(c, 0x9c75d5u); return;
}
__attribute__((noinline)) void fn_009c75d5(X86 *RECOMP_CTX c) {
    wr32(0xae67c0u, (uint32_t)(c->r[0]));  /* 009c75d5 MOV dword ptr [0xae67c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c75da RET */
}
__attribute__((noinline)) void fn_009c75e0(X86 *RECOMP_CTX c) {
    {   /* 009c75e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c75e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c75e0u; recomp_jump(c, 0x9c75e5u); return;
}
__attribute__((noinline)) void fn_009c75e5(X86 *RECOMP_CTX c) {
    wr32(0xae679cu, (uint32_t)(c->r[0]));  /* 009c75e5 MOV dword ptr [0xae679c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c75ea RET */
}
__attribute__((noinline)) void fn_009c75f0(X86 *RECOMP_CTX c) {
    {   /* 009c75f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c75f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c75f0u; recomp_jump(c, 0x9c75f5u); return;
}
__attribute__((noinline)) void fn_009c75f5(X86 *RECOMP_CTX c) {
    wr32(0xae6774u, (uint32_t)(c->r[0]));  /* 009c75f5 MOV dword ptr [0xae6774],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c75fa RET */
}
__attribute__((noinline)) void fn_009c7600(X86 *RECOMP_CTX c) {
    {   /* 009c7600 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7605u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c7600u; recomp_jump(c, 0x9c7605u); return;
}
__attribute__((noinline)) void fn_009c7605(X86 *RECOMP_CTX c) {
    wr32(0xae67ccu, (uint32_t)(c->r[0]));  /* 009c7605 MOV dword ptr [0xae67cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c760a RET */
}
__attribute__((noinline)) void fn_009c7610(X86 *RECOMP_CTX c) {
    {   /* 009c7610 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7615u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c7610u; recomp_jump(c, 0x9c7615u); return;
}
__attribute__((noinline)) void fn_009c7615(X86 *RECOMP_CTX c) {
    wr32(0xae6780u, (uint32_t)(c->r[0]));  /* 009c7615 MOV dword ptr [0xae6780],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c761a RET */
}
__attribute__((noinline)) void fn_009c7620(X86 *RECOMP_CTX c) {
    {   /* 009c7620 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7625u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c7620u; recomp_jump(c, 0x9c7625u); return;
}
__attribute__((noinline)) void fn_009c7625(X86 *RECOMP_CTX c) {
    wr32(0xae6788u, (uint32_t)(c->r[0]));  /* 009c7625 MOV dword ptr [0xae6788],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c762a RET */
}
__attribute__((noinline)) void fn_009c7630(X86 *RECOMP_CTX c) {
    {   /* 009c7630 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7635u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c7630u; recomp_jump(c, 0x9c7635u); return;
}
__attribute__((noinline)) void fn_009c7635(X86 *RECOMP_CTX c) {
    wr32(0xae67d0u, (uint32_t)(c->r[0]));  /* 009c7635 MOV dword ptr [0xae67d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c763a RET */
}
__attribute__((noinline)) void fn_009c7640(X86 *RECOMP_CTX c) {
    {   /* 009c7640 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7645u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c7640u; recomp_jump(c, 0x9c7645u); return;
}
__attribute__((noinline)) void fn_009c7645(X86 *RECOMP_CTX c) {
    wr32(0xae67b8u, (uint32_t)(c->r[0]));  /* 009c7645 MOV dword ptr [0xae67b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c764a RET */
}
__attribute__((noinline)) void fn_009c7650(X86 *RECOMP_CTX c) {
    {   /* 009c7650 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7655u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c7650u; recomp_jump(c, 0x9c7655u); return;
}
__attribute__((noinline)) void fn_009c7655(X86 *RECOMP_CTX c) {
    wr32(0xae6784u, (uint32_t)(c->r[0]));  /* 009c7655 MOV dword ptr [0xae6784],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c765a RET */
}
__attribute__((noinline)) void fn_009c7660(X86 *RECOMP_CTX c) {
    {   /* 009c7660 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7665u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c7660u; recomp_jump(c, 0x9c7665u); return;
}
__attribute__((noinline)) void fn_009c7665(X86 *RECOMP_CTX c) {
    wr32(0xae67c8u, (uint32_t)(c->r[0]));  /* 009c7665 MOV dword ptr [0xae67c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c766a RET */
}
__attribute__((noinline)) void fn_009c7670(X86 *RECOMP_CTX c) {
    {   /* 009c7670 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7675u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c7670u; recomp_jump(c, 0x9c7675u); return;
}
__attribute__((noinline)) void fn_009c7675(X86 *RECOMP_CTX c) {
    wr32(0xae677cu, (uint32_t)(c->r[0]));  /* 009c7675 MOV dword ptr [0xae677c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c767a RET */
}
__attribute__((noinline)) void fn_009c7680(X86 *RECOMP_CTX c) {
    {   /* 009c7680 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7685u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c7680u; recomp_jump(c, 0x9c7685u); return;
}
__attribute__((noinline)) void fn_009c7685(X86 *RECOMP_CTX c) {
    wr32(0xae6798u, (uint32_t)(c->r[0]));  /* 009c7685 MOV dword ptr [0xae6798],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c768a RET */
}
__attribute__((noinline)) void fn_009c7690(X86 *RECOMP_CTX c) {
    {   /* 009c7690 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7695u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c7690u; recomp_jump(c, 0x9c7695u); return;
}
__attribute__((noinline)) void fn_009c7695(X86 *RECOMP_CTX c) {
    wr32(0xae67a8u, (uint32_t)(c->r[0]));  /* 009c7695 MOV dword ptr [0xae67a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c769a RET */
}
__attribute__((noinline)) void fn_009c76a0(X86 *RECOMP_CTX c) {
    {   /* 009c76a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c76a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c76a0u; recomp_jump(c, 0x9c76a5u); return;
}
__attribute__((noinline)) void fn_009c76a5(X86 *RECOMP_CTX c) {
    wr32(0xae67a4u, (uint32_t)(c->r[0]));  /* 009c76a5 MOV dword ptr [0xae67a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c76aa RET */
}
__attribute__((noinline)) void fn_009c76b0(X86 *RECOMP_CTX c) {
    {   /* 009c76b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c76b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c76b0u; recomp_jump(c, 0x9c76b5u); return;
}
__attribute__((noinline)) void fn_009c76b5(X86 *RECOMP_CTX c) {
    wr32(0xae67b4u, (uint32_t)(c->r[0]));  /* 009c76b5 MOV dword ptr [0xae67b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c76ba RET */
}
__attribute__((noinline)) void fn_009c76c0(X86 *RECOMP_CTX c) {
    {   /* 009c76c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c76c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c76c0u; recomp_jump(c, 0x9c76c5u); return;
}
__attribute__((noinline)) void fn_009c76c5(X86 *RECOMP_CTX c) {
    wr32(0xae67a0u, (uint32_t)(c->r[0]));  /* 009c76c5 MOV dword ptr [0xae67a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c76ca RET */
}
__attribute__((noinline)) void fn_009c76d0(X86 *RECOMP_CTX c) {
    {   /* 009c76d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c76d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c76d0u; recomp_jump(c, 0x9c76d5u); return;
}
__attribute__((noinline)) void fn_009c76d5(X86 *RECOMP_CTX c) {
    wr32(0xae678cu, (uint32_t)(c->r[0]));  /* 009c76d5 MOV dword ptr [0xae678c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c76da RET */
}
__attribute__((noinline)) void fn_009c76e0(X86 *RECOMP_CTX c) {
    {   /* 009c76e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c76e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c76e0u; recomp_jump(c, 0x9c76e5u); return;
}
__attribute__((noinline)) void fn_009c76e5(X86 *RECOMP_CTX c) {
    wr32(0xae67bcu, (uint32_t)(c->r[0]));  /* 009c76e5 MOV dword ptr [0xae67bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c76ea RET */
}
__attribute__((noinline)) void fn_009c76f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae67c4u;  /* 009c76f0 MOV ECX,0xae67c4 */
    c->eip = 0x9c76f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c76f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c7700(X86 *RECOMP_CTX c) {
    {   /* 009c7700 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7705 PUSH 0xa35230 */
        uint32_t v_ = 0xa35230u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae67acu;  /* 009c770a MOV ECX,0xae67ac */
    {   /* 009c770f CALL 0x404290 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7714u);
        recomp_call(c, 0x404290u);
    }
    c->eip = 0x9c770fu; recomp_jump(c, 0x9c7714u); return;
}
__attribute__((noinline)) void fn_009c7714(X86 *RECOMP_CTX c) {
    {   /* 009c7714 PUSH 0x9e8d90 */
        uint32_t v_ = 0x9e8d90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7719 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c771eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c7719u; recomp_jump(c, 0x9c771eu); return;
}
__attribute__((noinline)) void fn_009c771e(X86 *RECOMP_CTX c) {
    {   /* 009c771e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c771f RET */
}
__attribute__((noinline)) void fn_009c7720(X86 *RECOMP_CTX c) {
    {   /* 009c7720 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7725u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c7720u; recomp_jump(c, 0x9c7725u); return;
}
__attribute__((noinline)) void fn_009c7725(X86 *RECOMP_CTX c) {
    wr32(0xae67f8u, (uint32_t)(c->r[0]));  /* 009c7725 MOV dword ptr [0xae67f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c772a RET */
}
__attribute__((noinline)) void fn_009c7730(X86 *RECOMP_CTX c) {
    {   /* 009c7730 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7735u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c7730u; recomp_jump(c, 0x9c7735u); return;
}
__attribute__((noinline)) void fn_009c7735(X86 *RECOMP_CTX c) {
    wr32(0xae67dcu, (uint32_t)(c->r[0]));  /* 009c7735 MOV dword ptr [0xae67dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c773a RET */
}
__attribute__((noinline)) void fn_009c7740(X86 *RECOMP_CTX c) {
    {   /* 009c7740 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7745u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c7740u; recomp_jump(c, 0x9c7745u); return;
}
__attribute__((noinline)) void fn_009c7745(X86 *RECOMP_CTX c) {
    wr32(0xae67f4u, (uint32_t)(c->r[0]));  /* 009c7745 MOV dword ptr [0xae67f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c774a RET */
}
__attribute__((noinline)) void fn_009c7750(X86 *RECOMP_CTX c) {
    {   /* 009c7750 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7755u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c7750u; recomp_jump(c, 0x9c7755u); return;
}
__attribute__((noinline)) void fn_009c7755(X86 *RECOMP_CTX c) {
    wr32(0xae681cu, (uint32_t)(c->r[0]));  /* 009c7755 MOV dword ptr [0xae681c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c775a RET */
}
__attribute__((noinline)) void fn_009c7760(X86 *RECOMP_CTX c) {
    {   /* 009c7760 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7765u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c7760u; recomp_jump(c, 0x9c7765u); return;
}
__attribute__((noinline)) void fn_009c7765(X86 *RECOMP_CTX c) {
    wr32(0xae6800u, (uint32_t)(c->r[0]));  /* 009c7765 MOV dword ptr [0xae6800],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c776a RET */
}
__attribute__((noinline)) void fn_009c7770(X86 *RECOMP_CTX c) {
    {   /* 009c7770 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7775u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c7770u; recomp_jump(c, 0x9c7775u); return;
}
__attribute__((noinline)) void fn_009c7775(X86 *RECOMP_CTX c) {
    wr32(0xae67d8u, (uint32_t)(c->r[0]));  /* 009c7775 MOV dword ptr [0xae67d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c777a RET */
}
__attribute__((noinline)) void fn_009c7780(X86 *RECOMP_CTX c) {
    {   /* 009c7780 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7785u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c7780u; recomp_jump(c, 0x9c7785u); return;
}
__attribute__((noinline)) void fn_009c7785(X86 *RECOMP_CTX c) {
    wr32(0xae6828u, (uint32_t)(c->r[0]));  /* 009c7785 MOV dword ptr [0xae6828],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c778a RET */
}
__attribute__((noinline)) void fn_009c7790(X86 *RECOMP_CTX c) {
    {   /* 009c7790 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7795u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c7790u; recomp_jump(c, 0x9c7795u); return;
}
__attribute__((noinline)) void fn_009c7795(X86 *RECOMP_CTX c) {
    wr32(0xae67e4u, (uint32_t)(c->r[0]));  /* 009c7795 MOV dword ptr [0xae67e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c779a RET */
}
__attribute__((noinline)) void fn_009c77a0(X86 *RECOMP_CTX c) {
    {   /* 009c77a0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c77a5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c77a0u; recomp_jump(c, 0x9c77a5u); return;
}
__attribute__((noinline)) void fn_009c77a5(X86 *RECOMP_CTX c) {
    wr32(0xae67ecu, (uint32_t)(c->r[0]));  /* 009c77a5 MOV dword ptr [0xae67ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c77aa RET */
}
__attribute__((noinline)) void fn_009c77b0(X86 *RECOMP_CTX c) {
    {   /* 009c77b0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c77b5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c77b0u; recomp_jump(c, 0x9c77b5u); return;
}
__attribute__((noinline)) void fn_009c77b5(X86 *RECOMP_CTX c) {
    wr32(0xae682cu, (uint32_t)(c->r[0]));  /* 009c77b5 MOV dword ptr [0xae682c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c77ba RET */
}
__attribute__((noinline)) void fn_009c77c0(X86 *RECOMP_CTX c) {
    {   /* 009c77c0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c77c5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c77c0u; recomp_jump(c, 0x9c77c5u); return;
}
__attribute__((noinline)) void fn_009c77c5(X86 *RECOMP_CTX c) {
    wr32(0xae6814u, (uint32_t)(c->r[0]));  /* 009c77c5 MOV dword ptr [0xae6814],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c77ca RET */
}
__attribute__((noinline)) void fn_009c77d0(X86 *RECOMP_CTX c) {
    {   /* 009c77d0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c77d5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c77d0u; recomp_jump(c, 0x9c77d5u); return;
}
__attribute__((noinline)) void fn_009c77d5(X86 *RECOMP_CTX c) {
    wr32(0xae67e8u, (uint32_t)(c->r[0]));  /* 009c77d5 MOV dword ptr [0xae67e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c77da RET */
}
__attribute__((noinline)) void fn_009c77e0(X86 *RECOMP_CTX c) {
    {   /* 009c77e0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c77e5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c77e0u; recomp_jump(c, 0x9c77e5u); return;
}
__attribute__((noinline)) void fn_009c77e5(X86 *RECOMP_CTX c) {
    wr32(0xae6824u, (uint32_t)(c->r[0]));  /* 009c77e5 MOV dword ptr [0xae6824],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c77ea RET */
}
__attribute__((noinline)) void fn_009c77f0(X86 *RECOMP_CTX c) {
    {   /* 009c77f0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c77f5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c77f0u; recomp_jump(c, 0x9c77f5u); return;
}
__attribute__((noinline)) void fn_009c77f5(X86 *RECOMP_CTX c) {
    wr32(0xae67e0u, (uint32_t)(c->r[0]));  /* 009c77f5 MOV dword ptr [0xae67e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c77fa RET */
}
__attribute__((noinline)) void fn_009c7800(X86 *RECOMP_CTX c) {
    {   /* 009c7800 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7805u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c7800u; recomp_jump(c, 0x9c7805u); return;
}
__attribute__((noinline)) void fn_009c7805(X86 *RECOMP_CTX c) {
    wr32(0xae67fcu, (uint32_t)(c->r[0]));  /* 009c7805 MOV dword ptr [0xae67fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c780a RET */
}
__attribute__((noinline)) void fn_009c7810(X86 *RECOMP_CTX c) {
    {   /* 009c7810 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7815u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c7810u; recomp_jump(c, 0x9c7815u); return;
}
__attribute__((noinline)) void fn_009c7815(X86 *RECOMP_CTX c) {
    wr32(0xae680cu, (uint32_t)(c->r[0]));  /* 009c7815 MOV dword ptr [0xae680c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c781a RET */
}
__attribute__((noinline)) void fn_009c7820(X86 *RECOMP_CTX c) {
    {   /* 009c7820 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7825u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c7820u; recomp_jump(c, 0x9c7825u); return;
}
__attribute__((noinline)) void fn_009c7825(X86 *RECOMP_CTX c) {
    wr32(0xae6808u, (uint32_t)(c->r[0]));  /* 009c7825 MOV dword ptr [0xae6808],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c782a RET */
}
__attribute__((noinline)) void fn_009c7830(X86 *RECOMP_CTX c) {
    {   /* 009c7830 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7835u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c7830u; recomp_jump(c, 0x9c7835u); return;
}
__attribute__((noinline)) void fn_009c7835(X86 *RECOMP_CTX c) {
    wr32(0xae6810u, (uint32_t)(c->r[0]));  /* 009c7835 MOV dword ptr [0xae6810],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c783a RET */
}
__attribute__((noinline)) void fn_009c7840(X86 *RECOMP_CTX c) {
    {   /* 009c7840 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7845u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c7840u; recomp_jump(c, 0x9c7845u); return;
}
__attribute__((noinline)) void fn_009c7845(X86 *RECOMP_CTX c) {
    wr32(0xae6804u, (uint32_t)(c->r[0]));  /* 009c7845 MOV dword ptr [0xae6804],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c784a RET */
}
__attribute__((noinline)) void fn_009c7850(X86 *RECOMP_CTX c) {
    {   /* 009c7850 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7855u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c7850u; recomp_jump(c, 0x9c7855u); return;
}
__attribute__((noinline)) void fn_009c7855(X86 *RECOMP_CTX c) {
    wr32(0xae67f0u, (uint32_t)(c->r[0]));  /* 009c7855 MOV dword ptr [0xae67f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c785a RET */
}
__attribute__((noinline)) void fn_009c7860(X86 *RECOMP_CTX c) {
    {   /* 009c7860 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7865u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c7860u; recomp_jump(c, 0x9c7865u); return;
}
__attribute__((noinline)) void fn_009c7865(X86 *RECOMP_CTX c) {
    wr32(0xae6818u, (uint32_t)(c->r[0]));  /* 009c7865 MOV dword ptr [0xae6818],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c786a RET */
}
__attribute__((noinline)) void fn_009c7870(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae6820u;  /* 009c7870 MOV ECX,0xae6820 */
    c->eip = 0x9c7875u; recomp_jump(c, 0x6f0c20u); return;  /* 009c7875 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c7880(X86 *RECOMP_CTX c) {
    {   /* 009c7880 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7885u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c7880u; recomp_jump(c, 0x9c7885u); return;
}
__attribute__((noinline)) void fn_009c7885(X86 *RECOMP_CTX c) {
    wr32(0xae6850u, (uint32_t)(c->r[0]));  /* 009c7885 MOV dword ptr [0xae6850],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c788a RET */
}
__attribute__((noinline)) void fn_009c7890(X86 *RECOMP_CTX c) {
    {   /* 009c7890 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7895u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c7890u; recomp_jump(c, 0x9c7895u); return;
}
__attribute__((noinline)) void fn_009c7895(X86 *RECOMP_CTX c) {
    wr32(0xae6834u, (uint32_t)(c->r[0]));  /* 009c7895 MOV dword ptr [0xae6834],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c789a RET */
}
__attribute__((noinline)) void fn_009c78a0(X86 *RECOMP_CTX c) {
    {   /* 009c78a0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c78a5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c78a0u; recomp_jump(c, 0x9c78a5u); return;
}
__attribute__((noinline)) void fn_009c78a5(X86 *RECOMP_CTX c) {
    wr32(0xae684cu, (uint32_t)(c->r[0]));  /* 009c78a5 MOV dword ptr [0xae684c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c78aa RET */
}
__attribute__((noinline)) void fn_009c78b0(X86 *RECOMP_CTX c) {
    {   /* 009c78b0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c78b5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c78b0u; recomp_jump(c, 0x9c78b5u); return;
}
__attribute__((noinline)) void fn_009c78b5(X86 *RECOMP_CTX c) {
    wr32(0xae6874u, (uint32_t)(c->r[0]));  /* 009c78b5 MOV dword ptr [0xae6874],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c78ba RET */
}
__attribute__((noinline)) void fn_009c78c0(X86 *RECOMP_CTX c) {
    {   /* 009c78c0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c78c5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c78c0u; recomp_jump(c, 0x9c78c5u); return;
}
__attribute__((noinline)) void fn_009c78c5(X86 *RECOMP_CTX c) {
    wr32(0xae6858u, (uint32_t)(c->r[0]));  /* 009c78c5 MOV dword ptr [0xae6858],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c78ca RET */
}
__attribute__((noinline)) void fn_009c78d0(X86 *RECOMP_CTX c) {
    {   /* 009c78d0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c78d5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c78d0u; recomp_jump(c, 0x9c78d5u); return;
}
__attribute__((noinline)) void fn_009c78d5(X86 *RECOMP_CTX c) {
    wr32(0xae6830u, (uint32_t)(c->r[0]));  /* 009c78d5 MOV dword ptr [0xae6830],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c78da RET */
}
__attribute__((noinline)) void fn_009c78e0(X86 *RECOMP_CTX c) {
    {   /* 009c78e0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c78e5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c78e0u; recomp_jump(c, 0x9c78e5u); return;
}
__attribute__((noinline)) void fn_009c78e5(X86 *RECOMP_CTX c) {
    wr32(0xae6880u, (uint32_t)(c->r[0]));  /* 009c78e5 MOV dword ptr [0xae6880],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c78ea RET */
}
__attribute__((noinline)) void fn_009c78f0(X86 *RECOMP_CTX c) {
    {   /* 009c78f0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c78f5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c78f0u; recomp_jump(c, 0x9c78f5u); return;
}
__attribute__((noinline)) void fn_009c78f5(X86 *RECOMP_CTX c) {
    wr32(0xae683cu, (uint32_t)(c->r[0]));  /* 009c78f5 MOV dword ptr [0xae683c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c78fa RET */
}
__attribute__((noinline)) void fn_009c7900(X86 *RECOMP_CTX c) {
    {   /* 009c7900 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7905u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c7900u; recomp_jump(c, 0x9c7905u); return;
}
__attribute__((noinline)) void fn_009c7905(X86 *RECOMP_CTX c) {
    wr32(0xae6844u, (uint32_t)(c->r[0]));  /* 009c7905 MOV dword ptr [0xae6844],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c790a RET */
}
__attribute__((noinline)) void fn_009c7910(X86 *RECOMP_CTX c) {
    {   /* 009c7910 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7915u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c7910u; recomp_jump(c, 0x9c7915u); return;
}
__attribute__((noinline)) void fn_009c7915(X86 *RECOMP_CTX c) {
    wr32(0xae6884u, (uint32_t)(c->r[0]));  /* 009c7915 MOV dword ptr [0xae6884],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c791a RET */
}
__attribute__((noinline)) void fn_009c7920(X86 *RECOMP_CTX c) {
    {   /* 009c7920 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7925u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c7920u; recomp_jump(c, 0x9c7925u); return;
}
__attribute__((noinline)) void fn_009c7925(X86 *RECOMP_CTX c) {
    wr32(0xae686cu, (uint32_t)(c->r[0]));  /* 009c7925 MOV dword ptr [0xae686c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c792a RET */
}
__attribute__((noinline)) void fn_009c7930(X86 *RECOMP_CTX c) {
    {   /* 009c7930 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7935u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c7930u; recomp_jump(c, 0x9c7935u); return;
}
__attribute__((noinline)) void fn_009c7935(X86 *RECOMP_CTX c) {
    wr32(0xae6840u, (uint32_t)(c->r[0]));  /* 009c7935 MOV dword ptr [0xae6840],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c793a RET */
}
__attribute__((noinline)) void fn_009c7940(X86 *RECOMP_CTX c) {
    {   /* 009c7940 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7945u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c7940u; recomp_jump(c, 0x9c7945u); return;
}
__attribute__((noinline)) void fn_009c7945(X86 *RECOMP_CTX c) {
    wr32(0xae687cu, (uint32_t)(c->r[0]));  /* 009c7945 MOV dword ptr [0xae687c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c794a RET */
}
__attribute__((noinline)) void fn_009c7950(X86 *RECOMP_CTX c) {
    {   /* 009c7950 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7955u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c7950u; recomp_jump(c, 0x9c7955u); return;
}
__attribute__((noinline)) void fn_009c7955(X86 *RECOMP_CTX c) {
    wr32(0xae6838u, (uint32_t)(c->r[0]));  /* 009c7955 MOV dword ptr [0xae6838],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c795a RET */
}
__attribute__((noinline)) void fn_009c7960(X86 *RECOMP_CTX c) {
    {   /* 009c7960 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7965u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c7960u; recomp_jump(c, 0x9c7965u); return;
}
__attribute__((noinline)) void fn_009c7965(X86 *RECOMP_CTX c) {
    wr32(0xae6854u, (uint32_t)(c->r[0]));  /* 009c7965 MOV dword ptr [0xae6854],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c796a RET */
}
__attribute__((noinline)) void fn_009c7970(X86 *RECOMP_CTX c) {
    {   /* 009c7970 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7975u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c7970u; recomp_jump(c, 0x9c7975u); return;
}
__attribute__((noinline)) void fn_009c7975(X86 *RECOMP_CTX c) {
    wr32(0xae6864u, (uint32_t)(c->r[0]));  /* 009c7975 MOV dword ptr [0xae6864],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c797a RET */
}
__attribute__((noinline)) void fn_009c7980(X86 *RECOMP_CTX c) {
    {   /* 009c7980 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7985u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c7980u; recomp_jump(c, 0x9c7985u); return;
}
__attribute__((noinline)) void fn_009c7985(X86 *RECOMP_CTX c) {
    wr32(0xae6860u, (uint32_t)(c->r[0]));  /* 009c7985 MOV dword ptr [0xae6860],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c798a RET */
}
__attribute__((noinline)) void fn_009c7990(X86 *RECOMP_CTX c) {
    {   /* 009c7990 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7995u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c7990u; recomp_jump(c, 0x9c7995u); return;
}
__attribute__((noinline)) void fn_009c7995(X86 *RECOMP_CTX c) {
    wr32(0xae6868u, (uint32_t)(c->r[0]));  /* 009c7995 MOV dword ptr [0xae6868],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c799a RET */
}
__attribute__((noinline)) void fn_009c79a0(X86 *RECOMP_CTX c) {
    {   /* 009c79a0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c79a5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c79a0u; recomp_jump(c, 0x9c79a5u); return;
}
__attribute__((noinline)) void fn_009c79a5(X86 *RECOMP_CTX c) {
    wr32(0xae685cu, (uint32_t)(c->r[0]));  /* 009c79a5 MOV dword ptr [0xae685c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c79aa RET */
}
__attribute__((noinline)) void fn_009c79b0(X86 *RECOMP_CTX c) {
    {   /* 009c79b0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c79b5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c79b0u; recomp_jump(c, 0x9c79b5u); return;
}
__attribute__((noinline)) void fn_009c79b5(X86 *RECOMP_CTX c) {
    wr32(0xae6848u, (uint32_t)(c->r[0]));  /* 009c79b5 MOV dword ptr [0xae6848],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c79ba RET */
}
__attribute__((noinline)) void fn_009c79c0(X86 *RECOMP_CTX c) {
    {   /* 009c79c0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c79c5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c79c0u; recomp_jump(c, 0x9c79c5u); return;
}
__attribute__((noinline)) void fn_009c79c5(X86 *RECOMP_CTX c) {
    wr32(0xae6870u, (uint32_t)(c->r[0]));  /* 009c79c5 MOV dword ptr [0xae6870],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c79ca RET */
}
__attribute__((noinline)) void fn_009c79d0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae6878u;  /* 009c79d0 MOV ECX,0xae6878 */
    c->eip = 0x9c79d5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c79d5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c79e0(X86 *RECOMP_CTX c) {
    {   /* 009c79e0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c79e5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c79e0u; recomp_jump(c, 0x9c79e5u); return;
}
__attribute__((noinline)) void fn_009c79e5(X86 *RECOMP_CTX c) {
    wr32(0xae68acu, (uint32_t)(c->r[0]));  /* 009c79e5 MOV dword ptr [0xae68ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c79ea RET */
}
__attribute__((noinline)) void fn_009c79f0(X86 *RECOMP_CTX c) {
    {   /* 009c79f0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c79f5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c79f0u; recomp_jump(c, 0x9c79f5u); return;
}
__attribute__((noinline)) void fn_009c79f5(X86 *RECOMP_CTX c) {
    wr32(0xae6890u, (uint32_t)(c->r[0]));  /* 009c79f5 MOV dword ptr [0xae6890],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c79fa RET */
}
__attribute__((noinline)) void fn_009c7a00(X86 *RECOMP_CTX c) {
    {   /* 009c7a00 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7a05u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c7a00u; recomp_jump(c, 0x9c7a05u); return;
}
__attribute__((noinline)) void fn_009c7a05(X86 *RECOMP_CTX c) {
    wr32(0xae68a8u, (uint32_t)(c->r[0]));  /* 009c7a05 MOV dword ptr [0xae68a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7a0a RET */
}
__attribute__((noinline)) void fn_009c7a10(X86 *RECOMP_CTX c) {
    {   /* 009c7a10 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7a15u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c7a10u; recomp_jump(c, 0x9c7a15u); return;
}
__attribute__((noinline)) void fn_009c7a15(X86 *RECOMP_CTX c) {
    wr32(0xae68d0u, (uint32_t)(c->r[0]));  /* 009c7a15 MOV dword ptr [0xae68d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7a1a RET */
}
__attribute__((noinline)) void fn_009c7a20(X86 *RECOMP_CTX c) {
    {   /* 009c7a20 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7a25u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c7a20u; recomp_jump(c, 0x9c7a25u); return;
}
__attribute__((noinline)) void fn_009c7a25(X86 *RECOMP_CTX c) {
    wr32(0xae68b4u, (uint32_t)(c->r[0]));  /* 009c7a25 MOV dword ptr [0xae68b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7a2a RET */
}
__attribute__((noinline)) void fn_009c7a30(X86 *RECOMP_CTX c) {
    {   /* 009c7a30 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7a35u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c7a30u; recomp_jump(c, 0x9c7a35u); return;
}
__attribute__((noinline)) void fn_009c7a35(X86 *RECOMP_CTX c) {
    wr32(0xae688cu, (uint32_t)(c->r[0]));  /* 009c7a35 MOV dword ptr [0xae688c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7a3a RET */
}
__attribute__((noinline)) void fn_009c7a40(X86 *RECOMP_CTX c) {
    {   /* 009c7a40 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7a45u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c7a40u; recomp_jump(c, 0x9c7a45u); return;
}
__attribute__((noinline)) void fn_009c7a45(X86 *RECOMP_CTX c) {
    wr32(0xae68dcu, (uint32_t)(c->r[0]));  /* 009c7a45 MOV dword ptr [0xae68dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7a4a RET */
}
__attribute__((noinline)) void fn_009c7a50(X86 *RECOMP_CTX c) {
    {   /* 009c7a50 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7a55u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c7a50u; recomp_jump(c, 0x9c7a55u); return;
}
__attribute__((noinline)) void fn_009c7a55(X86 *RECOMP_CTX c) {
    wr32(0xae6898u, (uint32_t)(c->r[0]));  /* 009c7a55 MOV dword ptr [0xae6898],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7a5a RET */
}
__attribute__((noinline)) void fn_009c7a60(X86 *RECOMP_CTX c) {
    {   /* 009c7a60 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7a65u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c7a60u; recomp_jump(c, 0x9c7a65u); return;
}
__attribute__((noinline)) void fn_009c7a65(X86 *RECOMP_CTX c) {
    wr32(0xae68a0u, (uint32_t)(c->r[0]));  /* 009c7a65 MOV dword ptr [0xae68a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7a6a RET */
}
__attribute__((noinline)) void fn_009c7a70(X86 *RECOMP_CTX c) {
    {   /* 009c7a70 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7a75u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c7a70u; recomp_jump(c, 0x9c7a75u); return;
}
__attribute__((noinline)) void fn_009c7a75(X86 *RECOMP_CTX c) {
    wr32(0xae68e0u, (uint32_t)(c->r[0]));  /* 009c7a75 MOV dword ptr [0xae68e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7a7a RET */
}
__attribute__((noinline)) void fn_009c7a80(X86 *RECOMP_CTX c) {
    {   /* 009c7a80 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7a85u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c7a80u; recomp_jump(c, 0x9c7a85u); return;
}
__attribute__((noinline)) void fn_009c7a85(X86 *RECOMP_CTX c) {
    wr32(0xae68c8u, (uint32_t)(c->r[0]));  /* 009c7a85 MOV dword ptr [0xae68c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7a8a RET */
}
__attribute__((noinline)) void fn_009c7a90(X86 *RECOMP_CTX c) {
    {   /* 009c7a90 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7a95u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c7a90u; recomp_jump(c, 0x9c7a95u); return;
}
__attribute__((noinline)) void fn_009c7a95(X86 *RECOMP_CTX c) {
    wr32(0xae689cu, (uint32_t)(c->r[0]));  /* 009c7a95 MOV dword ptr [0xae689c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7a9a RET */
}
__attribute__((noinline)) void fn_009c7aa0(X86 *RECOMP_CTX c) {
    {   /* 009c7aa0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7aa5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c7aa0u; recomp_jump(c, 0x9c7aa5u); return;
}
__attribute__((noinline)) void fn_009c7aa5(X86 *RECOMP_CTX c) {
    wr32(0xae68d8u, (uint32_t)(c->r[0]));  /* 009c7aa5 MOV dword ptr [0xae68d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7aaa RET */
}
__attribute__((noinline)) void fn_009c7ab0(X86 *RECOMP_CTX c) {
    {   /* 009c7ab0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7ab5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c7ab0u; recomp_jump(c, 0x9c7ab5u); return;
}
__attribute__((noinline)) void fn_009c7ab5(X86 *RECOMP_CTX c) {
    wr32(0xae6894u, (uint32_t)(c->r[0]));  /* 009c7ab5 MOV dword ptr [0xae6894],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7aba RET */
}
__attribute__((noinline)) void fn_009c7ac0(X86 *RECOMP_CTX c) {
    {   /* 009c7ac0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7ac5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c7ac0u; recomp_jump(c, 0x9c7ac5u); return;
}
__attribute__((noinline)) void fn_009c7ac5(X86 *RECOMP_CTX c) {
    wr32(0xae68b0u, (uint32_t)(c->r[0]));  /* 009c7ac5 MOV dword ptr [0xae68b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7aca RET */
}
__attribute__((noinline)) void fn_009c7ad0(X86 *RECOMP_CTX c) {
    {   /* 009c7ad0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7ad5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c7ad0u; recomp_jump(c, 0x9c7ad5u); return;
}
__attribute__((noinline)) void fn_009c7ad5(X86 *RECOMP_CTX c) {
    wr32(0xae68c0u, (uint32_t)(c->r[0]));  /* 009c7ad5 MOV dword ptr [0xae68c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7ada RET */
}
__attribute__((noinline)) void fn_009c7ae0(X86 *RECOMP_CTX c) {
    {   /* 009c7ae0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7ae5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c7ae0u; recomp_jump(c, 0x9c7ae5u); return;
}
__attribute__((noinline)) void fn_009c7ae5(X86 *RECOMP_CTX c) {
    wr32(0xae68bcu, (uint32_t)(c->r[0]));  /* 009c7ae5 MOV dword ptr [0xae68bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7aea RET */
}
__attribute__((noinline)) void fn_009c7af0(X86 *RECOMP_CTX c) {
    {   /* 009c7af0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7af5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c7af0u; recomp_jump(c, 0x9c7af5u); return;
}
__attribute__((noinline)) void fn_009c7af5(X86 *RECOMP_CTX c) {
    wr32(0xae68c4u, (uint32_t)(c->r[0]));  /* 009c7af5 MOV dword ptr [0xae68c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7afa RET */
}
__attribute__((noinline)) void fn_009c7b00(X86 *RECOMP_CTX c) {
    {   /* 009c7b00 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7b05u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c7b00u; recomp_jump(c, 0x9c7b05u); return;
}
__attribute__((noinline)) void fn_009c7b05(X86 *RECOMP_CTX c) {
    wr32(0xae68b8u, (uint32_t)(c->r[0]));  /* 009c7b05 MOV dword ptr [0xae68b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7b0a RET */
}
__attribute__((noinline)) void fn_009c7b10(X86 *RECOMP_CTX c) {
    {   /* 009c7b10 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7b15u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c7b10u; recomp_jump(c, 0x9c7b15u); return;
}
__attribute__((noinline)) void fn_009c7b15(X86 *RECOMP_CTX c) {
    wr32(0xae68a4u, (uint32_t)(c->r[0]));  /* 009c7b15 MOV dword ptr [0xae68a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7b1a RET */
}
__attribute__((noinline)) void fn_009c7b20(X86 *RECOMP_CTX c) {
    {   /* 009c7b20 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7b25u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c7b20u; recomp_jump(c, 0x9c7b25u); return;
}
__attribute__((noinline)) void fn_009c7b25(X86 *RECOMP_CTX c) {
    wr32(0xae68ccu, (uint32_t)(c->r[0]));  /* 009c7b25 MOV dword ptr [0xae68cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7b2a RET */
}
__attribute__((noinline)) void fn_009c7b30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae68d4u;  /* 009c7b30 MOV ECX,0xae68d4 */
    c->eip = 0x9c7b35u; recomp_jump(c, 0x6f0c20u); return;  /* 009c7b35 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c7b40(X86 *RECOMP_CTX c) {
    {   /* 009c7b40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7b42 PUSH 0xa354a0 */
        uint32_t v_ = 0xa354a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae68e8u;  /* 009c7b47 MOV ECX,0xae68e8 */
    {   /* 009c7b4c CALL 0x4042f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7b51u);
        recomp_call(c, 0x4042f0u);
    }
    c->eip = 0x9c7b4cu; recomp_jump(c, 0x9c7b51u); return;
}
__attribute__((noinline)) void fn_009c7b51(X86 *RECOMP_CTX c) {
    {   /* 009c7b51 PUSH 0x9e8da0 */
        uint32_t v_ = 0x9e8da0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7b56 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7b5bu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c7b56u; recomp_jump(c, 0x9c7b5bu); return;
}
__attribute__((noinline)) void fn_009c7b5b(X86 *RECOMP_CTX c) {
    {   /* 009c7b5b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7b5c RET */
}
__attribute__((noinline)) void fn_009c7b60(X86 *RECOMP_CTX c) {
    {   /* 009c7b60 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7b65u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c7b60u; recomp_jump(c, 0x9c7b65u); return;
}
__attribute__((noinline)) void fn_009c7b65(X86 *RECOMP_CTX c) {
    wr32(0xae6910u, (uint32_t)(c->r[0]));  /* 009c7b65 MOV dword ptr [0xae6910],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7b6a RET */
}
__attribute__((noinline)) void fn_009c7b70(X86 *RECOMP_CTX c) {
    {   /* 009c7b70 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7b75u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c7b70u; recomp_jump(c, 0x9c7b75u); return;
}
__attribute__((noinline)) void fn_009c7b75(X86 *RECOMP_CTX c) {
    wr32(0xae68f4u, (uint32_t)(c->r[0]));  /* 009c7b75 MOV dword ptr [0xae68f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7b7a RET */
}
__attribute__((noinline)) void fn_009c7b80(X86 *RECOMP_CTX c) {
    {   /* 009c7b80 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7b85u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c7b80u; recomp_jump(c, 0x9c7b85u); return;
}
__attribute__((noinline)) void fn_009c7b85(X86 *RECOMP_CTX c) {
    wr32(0xae690cu, (uint32_t)(c->r[0]));  /* 009c7b85 MOV dword ptr [0xae690c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7b8a RET */
}
__attribute__((noinline)) void fn_009c7b90(X86 *RECOMP_CTX c) {
    {   /* 009c7b90 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7b95u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c7b90u; recomp_jump(c, 0x9c7b95u); return;
}
__attribute__((noinline)) void fn_009c7b95(X86 *RECOMP_CTX c) {
    wr32(0xae6934u, (uint32_t)(c->r[0]));  /* 009c7b95 MOV dword ptr [0xae6934],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7b9a RET */
}
__attribute__((noinline)) void fn_009c7ba0(X86 *RECOMP_CTX c) {
    {   /* 009c7ba0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7ba5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c7ba0u; recomp_jump(c, 0x9c7ba5u); return;
}
__attribute__((noinline)) void fn_009c7ba5(X86 *RECOMP_CTX c) {
    wr32(0xae6918u, (uint32_t)(c->r[0]));  /* 009c7ba5 MOV dword ptr [0xae6918],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7baa RET */
}
__attribute__((noinline)) void fn_009c7bb0(X86 *RECOMP_CTX c) {
    {   /* 009c7bb0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7bb5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c7bb0u; recomp_jump(c, 0x9c7bb5u); return;
}
__attribute__((noinline)) void fn_009c7bb5(X86 *RECOMP_CTX c) {
    wr32(0xae68f0u, (uint32_t)(c->r[0]));  /* 009c7bb5 MOV dword ptr [0xae68f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7bba RET */
}
__attribute__((noinline)) void fn_009c7bc0(X86 *RECOMP_CTX c) {
    {   /* 009c7bc0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7bc5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c7bc0u; recomp_jump(c, 0x9c7bc5u); return;
}
__attribute__((noinline)) void fn_009c7bc5(X86 *RECOMP_CTX c) {
    wr32(0xae6940u, (uint32_t)(c->r[0]));  /* 009c7bc5 MOV dword ptr [0xae6940],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7bca RET */
}
__attribute__((noinline)) void fn_009c7bd0(X86 *RECOMP_CTX c) {
    {   /* 009c7bd0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7bd5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c7bd0u; recomp_jump(c, 0x9c7bd5u); return;
}
__attribute__((noinline)) void fn_009c7bd5(X86 *RECOMP_CTX c) {
    wr32(0xae68fcu, (uint32_t)(c->r[0]));  /* 009c7bd5 MOV dword ptr [0xae68fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7bda RET */
}
__attribute__((noinline)) void fn_009c7be0(X86 *RECOMP_CTX c) {
    {   /* 009c7be0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7be5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c7be0u; recomp_jump(c, 0x9c7be5u); return;
}
__attribute__((noinline)) void fn_009c7be5(X86 *RECOMP_CTX c) {
    wr32(0xae6904u, (uint32_t)(c->r[0]));  /* 009c7be5 MOV dword ptr [0xae6904],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7bea RET */
}
__attribute__((noinline)) void fn_009c7bf0(X86 *RECOMP_CTX c) {
    {   /* 009c7bf0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7bf5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c7bf0u; recomp_jump(c, 0x9c7bf5u); return;
}
__attribute__((noinline)) void fn_009c7bf5(X86 *RECOMP_CTX c) {
    wr32(0xae6944u, (uint32_t)(c->r[0]));  /* 009c7bf5 MOV dword ptr [0xae6944],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7bfa RET */
}
__attribute__((noinline)) void fn_009c7c00(X86 *RECOMP_CTX c) {
    {   /* 009c7c00 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7c05u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c7c00u; recomp_jump(c, 0x9c7c05u); return;
}
__attribute__((noinline)) void fn_009c7c05(X86 *RECOMP_CTX c) {
    wr32(0xae692cu, (uint32_t)(c->r[0]));  /* 009c7c05 MOV dword ptr [0xae692c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7c0a RET */
}
__attribute__((noinline)) void fn_009c7c10(X86 *RECOMP_CTX c) {
    {   /* 009c7c10 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7c15u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c7c10u; recomp_jump(c, 0x9c7c15u); return;
}
__attribute__((noinline)) void fn_009c7c15(X86 *RECOMP_CTX c) {
    wr32(0xae6900u, (uint32_t)(c->r[0]));  /* 009c7c15 MOV dword ptr [0xae6900],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7c1a RET */
}
__attribute__((noinline)) void fn_009c7c20(X86 *RECOMP_CTX c) {
    {   /* 009c7c20 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7c25u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c7c20u; recomp_jump(c, 0x9c7c25u); return;
}
__attribute__((noinline)) void fn_009c7c25(X86 *RECOMP_CTX c) {
    wr32(0xae693cu, (uint32_t)(c->r[0]));  /* 009c7c25 MOV dword ptr [0xae693c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7c2a RET */
}
__attribute__((noinline)) void fn_009c7c30(X86 *RECOMP_CTX c) {
    {   /* 009c7c30 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7c35u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c7c30u; recomp_jump(c, 0x9c7c35u); return;
}
__attribute__((noinline)) void fn_009c7c35(X86 *RECOMP_CTX c) {
    wr32(0xae68f8u, (uint32_t)(c->r[0]));  /* 009c7c35 MOV dword ptr [0xae68f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7c3a RET */
}
__attribute__((noinline)) void fn_009c7c40(X86 *RECOMP_CTX c) {
    {   /* 009c7c40 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7c45u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c7c40u; recomp_jump(c, 0x9c7c45u); return;
}
__attribute__((noinline)) void fn_009c7c45(X86 *RECOMP_CTX c) {
    wr32(0xae6914u, (uint32_t)(c->r[0]));  /* 009c7c45 MOV dword ptr [0xae6914],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7c4a RET */
}
__attribute__((noinline)) void fn_009c7c50(X86 *RECOMP_CTX c) {
    {   /* 009c7c50 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7c55u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c7c50u; recomp_jump(c, 0x9c7c55u); return;
}
__attribute__((noinline)) void fn_009c7c55(X86 *RECOMP_CTX c) {
    wr32(0xae6924u, (uint32_t)(c->r[0]));  /* 009c7c55 MOV dword ptr [0xae6924],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7c5a RET */
}
__attribute__((noinline)) void fn_009c7c60(X86 *RECOMP_CTX c) {
    {   /* 009c7c60 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7c65u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c7c60u; recomp_jump(c, 0x9c7c65u); return;
}
__attribute__((noinline)) void fn_009c7c65(X86 *RECOMP_CTX c) {
    wr32(0xae6920u, (uint32_t)(c->r[0]));  /* 009c7c65 MOV dword ptr [0xae6920],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7c6a RET */
}
__attribute__((noinline)) void fn_009c7c70(X86 *RECOMP_CTX c) {
    {   /* 009c7c70 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7c75u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c7c70u; recomp_jump(c, 0x9c7c75u); return;
}
__attribute__((noinline)) void fn_009c7c75(X86 *RECOMP_CTX c) {
    wr32(0xae6928u, (uint32_t)(c->r[0]));  /* 009c7c75 MOV dword ptr [0xae6928],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7c7a RET */
}
__attribute__((noinline)) void fn_009c7c80(X86 *RECOMP_CTX c) {
    {   /* 009c7c80 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7c85u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c7c80u; recomp_jump(c, 0x9c7c85u); return;
}
__attribute__((noinline)) void fn_009c7c85(X86 *RECOMP_CTX c) {
    wr32(0xae691cu, (uint32_t)(c->r[0]));  /* 009c7c85 MOV dword ptr [0xae691c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7c8a RET */
}
__attribute__((noinline)) void fn_009c7c90(X86 *RECOMP_CTX c) {
    {   /* 009c7c90 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7c95u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c7c90u; recomp_jump(c, 0x9c7c95u); return;
}
__attribute__((noinline)) void fn_009c7c95(X86 *RECOMP_CTX c) {
    wr32(0xae6908u, (uint32_t)(c->r[0]));  /* 009c7c95 MOV dword ptr [0xae6908],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7c9a RET */
}
__attribute__((noinline)) void fn_009c7ca0(X86 *RECOMP_CTX c) {
    {   /* 009c7ca0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7ca5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c7ca0u; recomp_jump(c, 0x9c7ca5u); return;
}
__attribute__((noinline)) void fn_009c7ca5(X86 *RECOMP_CTX c) {
    wr32(0xae6930u, (uint32_t)(c->r[0]));  /* 009c7ca5 MOV dword ptr [0xae6930],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7caa RET */
}
__attribute__((noinline)) void fn_009c7cb0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae6938u;  /* 009c7cb0 MOV ECX,0xae6938 */
    c->eip = 0x9c7cb5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c7cb5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c7cc0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae6948u;  /* 009c7cc0 MOV ECX,0xae6948 */
    c->eip = 0x9c7cc5u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7cc5 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7cd0(X86 *RECOMP_CTX c) {
    {   /* 009c7cd0 PUSH 0x6a2410 */
        uint32_t v_ = 0x6a2410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7cd5 PUSH 0x6a21a0 */
        uint32_t v_ = 0x6a21a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xae694cu, (uint32_t)(0x1u));  /* 009c7cda MOV dword ptr [0xae694c],0x1 */
    {   /* 009c7ce4 CALL 0x705fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7ce9u);
        recomp_call(c, 0x705fe0u);
    }
    c->eip = 0x9c7ce4u; recomp_jump(c, 0x9c7ce9u); return;
}
__attribute__((noinline)) void fn_009c7ce9(X86 *RECOMP_CTX c) {
    {   /* 009c7ce9 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7cec RET */
}
__attribute__((noinline)) void fn_009c7cf0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae6951u;  /* 009c7cf0 MOV ECX,0xae6951 */
    c->eip = 0x9c7cf5u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7cf5 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7d00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae6968u;  /* 009c7d00 MOV ECX,0xae6968 */
    c->eip = 0x9c7d05u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7d05 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7d10(X86 *RECOMP_CTX c) {
    {   /* 009c7d10 PUSH 0xb482d0 */
        uint32_t v_ = 0xb482d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7d15 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6954u;  /* 009c7d1a MOV ECX,0xae6954 */
    {   /* 009c7d1f CALL 0x6b2f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7d24u);
        recomp_call(c, 0x6b2f70u);
    }
    c->eip = 0x9c7d1fu; recomp_jump(c, 0x9c7d24u); return;
}
__attribute__((noinline)) void fn_009c7d24(X86 *RECOMP_CTX c) {
    {   /* 009c7d24 PUSH 0x9e8db0 */
        uint32_t v_ = 0x9e8db0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7d29 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7d2eu);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c7d29u; recomp_jump(c, 0x9c7d2eu); return;
}
__attribute__((noinline)) void fn_009c7d2e(X86 *RECOMP_CTX c) {
    {   /* 009c7d2e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7d2f RET */
}
__attribute__((noinline)) void fn_009c7d30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69a0u;  /* 009c7d30 MOV ECX,0xae69a0 */
    c->eip = 0x9c7d35u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7d35 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7d40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69a1u;  /* 009c7d40 MOV ECX,0xae69a1 */
    c->eip = 0x9c7d45u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7d45 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7d50(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69a2u;  /* 009c7d50 MOV ECX,0xae69a2 */
    c->eip = 0x9c7d55u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7d55 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7d60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69a3u;  /* 009c7d60 MOV ECX,0xae69a3 */
    c->eip = 0x9c7d65u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7d65 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7d70(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69a4u;  /* 009c7d70 MOV ECX,0xae69a4 */
    c->eip = 0x9c7d75u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7d75 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7d80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69a5u;  /* 009c7d80 MOV ECX,0xae69a5 */
    c->eip = 0x9c7d85u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7d85 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7d90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69a9u;  /* 009c7d90 MOV ECX,0xae69a9 */
    c->eip = 0x9c7d95u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7d95 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7da0(X86 *RECOMP_CTX c) {
    {   /* 009c7da0 PUSH 0xb48554 */
        uint32_t v_ = 0xb48554u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7da5 PUSH 0xa35c78 */
        uint32_t v_ = 0xa35c78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae69acu;  /* 009c7daa MOV ECX,0xae69ac */
    {   /* 009c7daf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7db4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c7dafu; recomp_jump(c, 0x9c7db4u); return;
}
__attribute__((noinline)) void fn_009c7db4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7db4 RET */
}
__attribute__((noinline)) void fn_009c7dc0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69b4u;  /* 009c7dc0 MOV ECX,0xae69b4 */
    c->eip = 0x9c7dc5u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7dc5 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7dd0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69b5u;  /* 009c7dd0 MOV ECX,0xae69b5 */
    c->eip = 0x9c7dd5u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7dd5 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7de0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69b6u;  /* 009c7de0 MOV ECX,0xae69b6 */
    c->eip = 0x9c7de5u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7de5 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7df0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69b7u;  /* 009c7df0 MOV ECX,0xae69b7 */
    c->eip = 0x9c7df5u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7df5 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7e00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69b8u;  /* 009c7e00 MOV ECX,0xae69b8 */
    c->eip = 0x9c7e05u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7e05 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7e10(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69b9u;  /* 009c7e10 MOV ECX,0xae69b9 */
    c->eip = 0x9c7e15u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7e15 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7e20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69bau;  /* 009c7e20 MOV ECX,0xae69ba */
    c->eip = 0x9c7e25u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7e25 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7e30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69bbu;  /* 009c7e30 MOV ECX,0xae69bb */
    c->eip = 0x9c7e35u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7e35 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7e40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69bcu;  /* 009c7e40 MOV ECX,0xae69bc */
    c->eip = 0x9c7e45u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7e45 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7e50(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69bdu;  /* 009c7e50 MOV ECX,0xae69bd */
    c->eip = 0x9c7e55u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7e55 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7e60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69beu;  /* 009c7e60 MOV ECX,0xae69be */
    c->eip = 0x9c7e65u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7e65 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7e70(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69bfu;  /* 009c7e70 MOV ECX,0xae69bf */
    c->eip = 0x9c7e75u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7e75 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7e80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69c0u;  /* 009c7e80 MOV ECX,0xae69c0 */
    c->eip = 0x9c7e85u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7e85 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7e90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69c1u;  /* 009c7e90 MOV ECX,0xae69c1 */
    c->eip = 0x9c7e95u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7e95 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7ea0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69c2u;  /* 009c7ea0 MOV ECX,0xae69c2 */
    c->eip = 0x9c7ea5u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7ea5 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7eb0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69c3u;  /* 009c7eb0 MOV ECX,0xae69c3 */
    c->eip = 0x9c7eb5u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7eb5 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7ec0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69c4u;  /* 009c7ec0 MOV ECX,0xae69c4 */
    c->eip = 0x9c7ec5u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7ec5 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7ed0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69c5u;  /* 009c7ed0 MOV ECX,0xae69c5 */
    c->eip = 0x9c7ed5u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7ed5 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7ee0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69c6u;  /* 009c7ee0 MOV ECX,0xae69c6 */
    c->eip = 0x9c7ee5u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7ee5 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7ef0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69c7u;  /* 009c7ef0 MOV ECX,0xae69c7 */
    c->eip = 0x9c7ef5u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7ef5 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7f00(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69c8u;  /* 009c7f00 MOV ECX,0xae69c8 */
    c->eip = 0x9c7f05u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7f05 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7f10(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69c9u;  /* 009c7f10 MOV ECX,0xae69c9 */
    c->eip = 0x9c7f15u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7f15 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7f20(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69cau;  /* 009c7f20 MOV ECX,0xae69ca */
    c->eip = 0x9c7f25u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7f25 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7f30(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69cbu;  /* 009c7f30 MOV ECX,0xae69cb */
    c->eip = 0x9c7f35u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7f35 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7f40(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69ccu;  /* 009c7f40 MOV ECX,0xae69cc */
    c->eip = 0x9c7f45u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7f45 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7f50(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69cdu;  /* 009c7f50 MOV ECX,0xae69cd */
    c->eip = 0x9c7f55u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7f55 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7f60(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae69ceu;  /* 009c7f60 MOV ECX,0xae69ce */
    c->eip = 0x9c7f65u; recomp_jump(c, 0x6a24c0u); return;  /* 009c7f65 JMP 0x6a24c0 */
}
__attribute__((noinline)) void fn_009c7f70(X86 *RECOMP_CTX c) {
    {   /* 009c7f70 PUSH 0xae8010 */
        uint32_t v_ = 0xae8010u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7f75 PUSH 0xa3741c */
        uint32_t v_ = 0xa3741cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6b0cu;  /* 009c7f7a MOV ECX,0xae6b0c */
    {   /* 009c7f7f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7f84u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c7f7fu; recomp_jump(c, 0x9c7f84u); return;
}
__attribute__((noinline)) void fn_009c7f84(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7f84 RET */
}
__attribute__((noinline)) void fn_009c7f90(X86 *RECOMP_CTX c) {
    {   /* 009c7f90 PUSH 0x9e8e20 */
        uint32_t v_ = 0x9e8e20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7f95 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7f9au);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c7f95u; recomp_jump(c, 0x9c7f9au); return;
}
__attribute__((noinline)) void fn_009c7f9a(X86 *RECOMP_CTX c) {
    {   /* 009c7f9a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7f9b RET */
}
__attribute__((noinline)) void fn_009c7fa0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae6f18u;  /* 009c7fa0 MOV ECX,0xae6f18 */
    c->eip = 0x9c7fa5u; recomp_jump(c, 0x6e0cf0u); return;  /* 009c7fa5 JMP 0x6e0cf0 */
}
__attribute__((noinline)) void fn_009c7fb0(X86 *RECOMP_CTX c) {
    {   /* 009c7fb0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7fb1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x100u;  /* 009c7fb3 MOV ECX,0x100 */
    c->r[7] = 0xae6b18u;  /* 009c7fb8 MOV EDI,0xae6b18 */
    {   /* 009c7fbd PUSH 0x9e8de0 */
        uint32_t v_ = 0x9e8de0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    rep_stosd(c);  /* 009c7fc2 STOSD.REP */
    {   /* 009c7fc4 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7fc9u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c7fc4u; recomp_jump(c, 0x9c7fc9u); return;
}
__attribute__((noinline)) void fn_009c7fc9(X86 *RECOMP_CTX c) {
    {   /* 009c7fc9 ADD ESP,0x4 */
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
    {   /* 009c7fcc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7fcd RET */
}
__attribute__((noinline)) void fn_009c7fd0(X86 *RECOMP_CTX c) {
    {   /* 009c7fd0 PUSH 0xae7224 */
        uint32_t v_ = 0xae7224u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7fd5 PUSH 0xa3753c */
        uint32_t v_ = 0xa3753cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6f24u;  /* 009c7fda MOV ECX,0xae6f24 */
    {   /* 009c7fdf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c7fe4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c7fdfu; recomp_jump(c, 0x9c7fe4u); return;
}
__attribute__((noinline)) void fn_009c7fe4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c7fe4 RET */
}
__attribute__((noinline)) void fn_009c7ff0(X86 *RECOMP_CTX c) {
    {   /* 009c7ff0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c7ff2 PUSH 0xa377d4 */
        uint32_t v_ = 0xa377d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6fbcu;  /* 009c7ff7 MOV ECX,0xae6fbc */
    {   /* 009c7ffc CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8001u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c7ffcu; recomp_jump(c, 0x9c8001u); return;
}
__attribute__((noinline)) void fn_009c8001(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8001 RET */
}
__attribute__((noinline)) void fn_009c8010(X86 *RECOMP_CTX c) {
    {   /* 009c8010 PUSH 0xae6fbc */
        uint32_t v_ = 0xae6fbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c8015 PUSH 0xa377e8 */
        uint32_t v_ = 0xa377e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae7088u;  /* 009c801a MOV ECX,0xae7088 */
    {   /* 009c801f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8024u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c801fu; recomp_jump(c, 0x9c8024u); return;
}
__attribute__((noinline)) void fn_009c8024(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8024 RET */
}
__attribute__((noinline)) void fn_009c8030(X86 *RECOMP_CTX c) {
    {   /* 009c8030 PUSH 0xae6fbc */
        uint32_t v_ = 0xae6fbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c8035 PUSH 0xa37800 */
        uint32_t v_ = 0xa37800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6fa4u;  /* 009c803a MOV ECX,0xae6fa4 */
    {   /* 009c803f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8044u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c803fu; recomp_jump(c, 0x9c8044u); return;
}
__attribute__((noinline)) void fn_009c8044(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8044 RET */
}
__attribute__((noinline)) void fn_009c8050(X86 *RECOMP_CTX c) {
    {   /* 009c8050 PUSH 0xae6fa4 */
        uint32_t v_ = 0xae6fa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c8055 PUSH 0xa3781c */
        uint32_t v_ = 0xa3781cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6fb4u;  /* 009c805a MOV ECX,0xae6fb4 */
    {   /* 009c805f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8064u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c805fu; recomp_jump(c, 0x9c8064u); return;
}
__attribute__((noinline)) void fn_009c8064(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8064 RET */
}
__attribute__((noinline)) void fn_009c8070(X86 *RECOMP_CTX c) {
    {   /* 009c8070 PUSH 0xae6fa4 */
        uint32_t v_ = 0xae6fa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c8075 PUSH 0xa37840 */
        uint32_t v_ = 0xa37840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae7080u;  /* 009c807a MOV ECX,0xae7080 */
    {   /* 009c807f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8084u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c807fu; recomp_jump(c, 0x9c8084u); return;
}
__attribute__((noinline)) void fn_009c8084(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8084 RET */
}
__attribute__((noinline)) void fn_009c8090(X86 *RECOMP_CTX c) {
    {   /* 009c8090 PUSH 0xae7000 */
        uint32_t v_ = 0xae7000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c8095 CALL dword ptr [0x9eb064] */
        uint32_t t_ = rd32(0x9eb064u);
        c->r[4] -= 4; wr32(c->r[4], 0x9c809bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x9c8095u; recomp_jump(c, 0x9c809bu); return;
}
__attribute__((noinline)) void fn_009c809b(X86 *RECOMP_CTX c) {
    {   /* 009c809b PUSH 0x9e8e60 */
        uint32_t v_ = 0x9e8e60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c80a0 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c80a5u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c80a0u; recomp_jump(c, 0x9c80a5u); return;
}
__attribute__((noinline)) void fn_009c80a5(X86 *RECOMP_CTX c) {
    {   /* 009c80a5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c80a6 RET */
}
__attribute__((noinline)) void fn_009c80b0(X86 *RECOMP_CTX c) {
    {   /* 009c80b0 PUSH 0x9e8e70 */
        uint32_t v_ = 0x9e8e70u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c80b5 CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x9c80bau);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x9c80b5u; recomp_jump(c, 0x9c80bau); return;
}
__attribute__((noinline)) void fn_009c80ba(X86 *RECOMP_CTX c) {
    {   /* 009c80ba POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c80bb RET */
}
__attribute__((noinline)) void fn_009c80c0(X86 *RECOMP_CTX c) {
    {   /* 009c80c0 PUSH 0xae6fbc */
        uint32_t v_ = 0xae6fbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c80c5 PUSH 0xa37868 */
        uint32_t v_ = 0xa37868u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae7098u;  /* 009c80ca MOV ECX,0xae7098 */
    {   /* 009c80cf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c80d4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c80cfu; recomp_jump(c, 0x9c80d4u); return;
}
__attribute__((noinline)) void fn_009c80d4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c80d4 RET */
}
__attribute__((noinline)) void fn_009c80e0(X86 *RECOMP_CTX c) {
    {   /* 009c80e0 PUSH 0xae7098 */
        uint32_t v_ = 0xae7098u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c80e5 PUSH 0xa37880 */
        uint32_t v_ = 0xa37880u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae7090u;  /* 009c80ea MOV ECX,0xae7090 */
    {   /* 009c80ef CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c80f4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c80efu; recomp_jump(c, 0x9c80f4u); return;
}
__attribute__((noinline)) void fn_009c80f4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c80f4 RET */
}
__attribute__((noinline)) void fn_009c8100(X86 *RECOMP_CTX c) {
    {   /* 009c8100 PUSH 0xae7098 */
        uint32_t v_ = 0xae7098u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c8105 PUSH 0xa37898 */
        uint32_t v_ = 0xa37898u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6facu;  /* 009c810a MOV ECX,0xae6fac */
    {   /* 009c810f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8114u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c810fu; recomp_jump(c, 0x9c8114u); return;
}
__attribute__((noinline)) void fn_009c8114(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8114 RET */
}
__attribute__((noinline)) void fn_009c8120(X86 *RECOMP_CTX c) {
    {   /* 009c8120 PUSH 0xae6fa4 */
        uint32_t v_ = 0xae6fa4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c8125 PUSH 0xa378b4 */
        uint32_t v_ = 0xa378b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae6f9cu;  /* 009c812a MOV ECX,0xae6f9c */
    {   /* 009c812f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8134u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c812fu; recomp_jump(c, 0x9c8134u); return;
}
__attribute__((noinline)) void fn_009c8134(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8134 RET */
}
__attribute__((noinline)) void fn_009c8140(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa381d0u));  /* 009c8140 FLD double ptr [0xa381d0] */
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 009c8146 FSQRT */
    {   /* 009c8148 FSTP float ptr [0xae71e4] */
        wrf32(0xae71e4u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c814e RET */
}
__attribute__((noinline)) void fn_009c8150(X86 *RECOMP_CTX c) {
    {   /* 009c8150 PUSH 0xb48a0c */
        uint32_t v_ = 0xb48a0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c8155 PUSH 0xa38250 */
        uint32_t v_ = 0xa38250u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae71f0u;  /* 009c815a MOV ECX,0xae71f0 */
    {   /* 009c815f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8164u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c815fu; recomp_jump(c, 0x9c8164u); return;
}
__attribute__((noinline)) void fn_009c8164(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8164 RET */
}
__attribute__((noinline)) void fn_009c8170(X86 *RECOMP_CTX c) {
    {   /* 009c8170 PUSH 0xb49eec */
        uint32_t v_ = 0xb49eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c8175 PUSH 0xa384d8 */
        uint32_t v_ = 0xa384d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae71f8u;  /* 009c817a MOV ECX,0xae71f8 */
    {   /* 009c817f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8184u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c817fu; recomp_jump(c, 0x9c8184u); return;
}
__attribute__((noinline)) void fn_009c8184(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8184 RET */
}
__attribute__((noinline)) void fn_009c8190(X86 *RECOMP_CTX c) {
    {   /* 009c8190 PUSH 0xae7db4 */
        uint32_t v_ = 0xae7db4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c8195 PUSH 0xa38684 */
        uint32_t v_ = 0xa38684u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae7208u;  /* 009c819a MOV ECX,0xae7208 */
    {   /* 009c819f CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c81a4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c819fu; recomp_jump(c, 0x9c81a4u); return;
}
__attribute__((noinline)) void fn_009c81a4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c81a4 RET */
}
__attribute__((noinline)) void fn_009c81b0(X86 *RECOMP_CTX c) {
    {   /* 009c81b0 PUSH 0xae71f8 */
        uint32_t v_ = 0xae71f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 009c81b5 PUSH 0xa386ac */
        uint32_t v_ = 0xa386acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae7224u;  /* 009c81ba MOV ECX,0xae7224 */
    {   /* 009c81bf CALL 0x708b40 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c81c4u);
        recomp_call(c, 0x708b40u);
    }
    c->eip = 0x9c81bfu; recomp_jump(c, 0x9c81c4u); return;
}
__attribute__((noinline)) void fn_009c81c4(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c81c4 RET */
}
__attribute__((noinline)) void fn_009c81d0(X86 *RECOMP_CTX c) {
    {   /* 009c81d0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c81d5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c81d0u; recomp_jump(c, 0x9c81d5u); return;
}
__attribute__((noinline)) void fn_009c81d5(X86 *RECOMP_CTX c) {
    wr32(0xae7324u, (uint32_t)(c->r[0]));  /* 009c81d5 MOV dword ptr [0xae7324],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c81da RET */
}
__attribute__((noinline)) void fn_009c81e0(X86 *RECOMP_CTX c) {
    {   /* 009c81e0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c81e5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c81e0u; recomp_jump(c, 0x9c81e5u); return;
}
__attribute__((noinline)) void fn_009c81e5(X86 *RECOMP_CTX c) {
    wr32(0xae7308u, (uint32_t)(c->r[0]));  /* 009c81e5 MOV dword ptr [0xae7308],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c81ea RET */
}
__attribute__((noinline)) void fn_009c81f0(X86 *RECOMP_CTX c) {
    {   /* 009c81f0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c81f5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c81f0u; recomp_jump(c, 0x9c81f5u); return;
}
__attribute__((noinline)) void fn_009c81f5(X86 *RECOMP_CTX c) {
    wr32(0xae7320u, (uint32_t)(c->r[0]));  /* 009c81f5 MOV dword ptr [0xae7320],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c81fa RET */
}
__attribute__((noinline)) void fn_009c8200(X86 *RECOMP_CTX c) {
    {   /* 009c8200 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8205u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c8200u; recomp_jump(c, 0x9c8205u); return;
}
__attribute__((noinline)) void fn_009c8205(X86 *RECOMP_CTX c) {
    wr32(0xae7348u, (uint32_t)(c->r[0]));  /* 009c8205 MOV dword ptr [0xae7348],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c820a RET */
}
__attribute__((noinline)) void fn_009c8210(X86 *RECOMP_CTX c) {
    {   /* 009c8210 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8215u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c8210u; recomp_jump(c, 0x9c8215u); return;
}
__attribute__((noinline)) void fn_009c8215(X86 *RECOMP_CTX c) {
    wr32(0xae732cu, (uint32_t)(c->r[0]));  /* 009c8215 MOV dword ptr [0xae732c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c821a RET */
}
__attribute__((noinline)) void fn_009c8220(X86 *RECOMP_CTX c) {
    {   /* 009c8220 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8225u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c8220u; recomp_jump(c, 0x9c8225u); return;
}
__attribute__((noinline)) void fn_009c8225(X86 *RECOMP_CTX c) {
    wr32(0xae7304u, (uint32_t)(c->r[0]));  /* 009c8225 MOV dword ptr [0xae7304],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c822a RET */
}
__attribute__((noinline)) void fn_009c8230(X86 *RECOMP_CTX c) {
    {   /* 009c8230 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8235u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c8230u; recomp_jump(c, 0x9c8235u); return;
}
__attribute__((noinline)) void fn_009c8235(X86 *RECOMP_CTX c) {
    wr32(0xae7354u, (uint32_t)(c->r[0]));  /* 009c8235 MOV dword ptr [0xae7354],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c823a RET */
}
__attribute__((noinline)) void fn_009c8240(X86 *RECOMP_CTX c) {
    {   /* 009c8240 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8245u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c8240u; recomp_jump(c, 0x9c8245u); return;
}
__attribute__((noinline)) void fn_009c8245(X86 *RECOMP_CTX c) {
    wr32(0xae7310u, (uint32_t)(c->r[0]));  /* 009c8245 MOV dword ptr [0xae7310],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c824a RET */
}
__attribute__((noinline)) void fn_009c8250(X86 *RECOMP_CTX c) {
    {   /* 009c8250 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8255u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c8250u; recomp_jump(c, 0x9c8255u); return;
}
__attribute__((noinline)) void fn_009c8255(X86 *RECOMP_CTX c) {
    wr32(0xae7318u, (uint32_t)(c->r[0]));  /* 009c8255 MOV dword ptr [0xae7318],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c825a RET */
}
__attribute__((noinline)) void fn_009c8260(X86 *RECOMP_CTX c) {
    {   /* 009c8260 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8265u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c8260u; recomp_jump(c, 0x9c8265u); return;
}
__attribute__((noinline)) void fn_009c8265(X86 *RECOMP_CTX c) {
    wr32(0xae7358u, (uint32_t)(c->r[0]));  /* 009c8265 MOV dword ptr [0xae7358],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c826a RET */
}
__attribute__((noinline)) void fn_009c8270(X86 *RECOMP_CTX c) {
    {   /* 009c8270 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8275u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c8270u; recomp_jump(c, 0x9c8275u); return;
}
__attribute__((noinline)) void fn_009c8275(X86 *RECOMP_CTX c) {
    wr32(0xae7340u, (uint32_t)(c->r[0]));  /* 009c8275 MOV dword ptr [0xae7340],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c827a RET */
}
__attribute__((noinline)) void fn_009c8280(X86 *RECOMP_CTX c) {
    {   /* 009c8280 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8285u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c8280u; recomp_jump(c, 0x9c8285u); return;
}
__attribute__((noinline)) void fn_009c8285(X86 *RECOMP_CTX c) {
    wr32(0xae7314u, (uint32_t)(c->r[0]));  /* 009c8285 MOV dword ptr [0xae7314],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c828a RET */
}
__attribute__((noinline)) void fn_009c8290(X86 *RECOMP_CTX c) {
    {   /* 009c8290 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8295u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c8290u; recomp_jump(c, 0x9c8295u); return;
}
__attribute__((noinline)) void fn_009c8295(X86 *RECOMP_CTX c) {
    wr32(0xae7350u, (uint32_t)(c->r[0]));  /* 009c8295 MOV dword ptr [0xae7350],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c829a RET */
}
__attribute__((noinline)) void fn_009c82a0(X86 *RECOMP_CTX c) {
    {   /* 009c82a0 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c82a5u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c82a0u; recomp_jump(c, 0x9c82a5u); return;
}
__attribute__((noinline)) void fn_009c82a5(X86 *RECOMP_CTX c) {
    wr32(0xae730cu, (uint32_t)(c->r[0]));  /* 009c82a5 MOV dword ptr [0xae730c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c82aa RET */
}
__attribute__((noinline)) void fn_009c82b0(X86 *RECOMP_CTX c) {
    {   /* 009c82b0 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c82b5u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c82b0u; recomp_jump(c, 0x9c82b5u); return;
}
__attribute__((noinline)) void fn_009c82b5(X86 *RECOMP_CTX c) {
    wr32(0xae7328u, (uint32_t)(c->r[0]));  /* 009c82b5 MOV dword ptr [0xae7328],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c82ba RET */
}
__attribute__((noinline)) void fn_009c82c0(X86 *RECOMP_CTX c) {
    {   /* 009c82c0 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c82c5u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c82c0u; recomp_jump(c, 0x9c82c5u); return;
}
__attribute__((noinline)) void fn_009c82c5(X86 *RECOMP_CTX c) {
    wr32(0xae7338u, (uint32_t)(c->r[0]));  /* 009c82c5 MOV dword ptr [0xae7338],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c82ca RET */
}
__attribute__((noinline)) void fn_009c82d0(X86 *RECOMP_CTX c) {
    {   /* 009c82d0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c82d5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c82d0u; recomp_jump(c, 0x9c82d5u); return;
}
__attribute__((noinline)) void fn_009c82d5(X86 *RECOMP_CTX c) {
    wr32(0xae7334u, (uint32_t)(c->r[0]));  /* 009c82d5 MOV dword ptr [0xae7334],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c82da RET */
}
__attribute__((noinline)) void fn_009c82e0(X86 *RECOMP_CTX c) {
    {   /* 009c82e0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c82e5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c82e0u; recomp_jump(c, 0x9c82e5u); return;
}
__attribute__((noinline)) void fn_009c82e5(X86 *RECOMP_CTX c) {
    wr32(0xae733cu, (uint32_t)(c->r[0]));  /* 009c82e5 MOV dword ptr [0xae733c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c82ea RET */
}
__attribute__((noinline)) void fn_009c82f0(X86 *RECOMP_CTX c) {
    {   /* 009c82f0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c82f5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c82f0u; recomp_jump(c, 0x9c82f5u); return;
}
__attribute__((noinline)) void fn_009c82f5(X86 *RECOMP_CTX c) {
    wr32(0xae7330u, (uint32_t)(c->r[0]));  /* 009c82f5 MOV dword ptr [0xae7330],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c82fa RET */
}
__attribute__((noinline)) void fn_009c8300(X86 *RECOMP_CTX c) {
    {   /* 009c8300 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8305u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c8300u; recomp_jump(c, 0x9c8305u); return;
}
__attribute__((noinline)) void fn_009c8305(X86 *RECOMP_CTX c) {
    wr32(0xae731cu, (uint32_t)(c->r[0]));  /* 009c8305 MOV dword ptr [0xae731c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c830a RET */
}
__attribute__((noinline)) void fn_009c8310(X86 *RECOMP_CTX c) {
    {   /* 009c8310 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8315u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c8310u; recomp_jump(c, 0x9c8315u); return;
}
__attribute__((noinline)) void fn_009c8315(X86 *RECOMP_CTX c) {
    wr32(0xae7344u, (uint32_t)(c->r[0]));  /* 009c8315 MOV dword ptr [0xae7344],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c831a RET */
}
__attribute__((noinline)) void fn_009c8320(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae734cu;  /* 009c8320 MOV ECX,0xae734c */
    c->eip = 0x9c8325u; recomp_jump(c, 0x6f0c20u); return;  /* 009c8325 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c8330(X86 *RECOMP_CTX c) {
    {   /* 009c8330 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8335u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c8330u; recomp_jump(c, 0x9c8335u); return;
}
__attribute__((noinline)) void fn_009c8335(X86 *RECOMP_CTX c) {
    wr32(0xae7380u, (uint32_t)(c->r[0]));  /* 009c8335 MOV dword ptr [0xae7380],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c833a RET */
}
__attribute__((noinline)) void fn_009c8340(X86 *RECOMP_CTX c) {
    {   /* 009c8340 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8345u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c8340u; recomp_jump(c, 0x9c8345u); return;
}
__attribute__((noinline)) void fn_009c8345(X86 *RECOMP_CTX c) {
    wr32(0xae7364u, (uint32_t)(c->r[0]));  /* 009c8345 MOV dword ptr [0xae7364],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c834a RET */
}
__attribute__((noinline)) void fn_009c8350(X86 *RECOMP_CTX c) {
    {   /* 009c8350 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8355u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c8350u; recomp_jump(c, 0x9c8355u); return;
}
__attribute__((noinline)) void fn_009c8355(X86 *RECOMP_CTX c) {
    wr32(0xae737cu, (uint32_t)(c->r[0]));  /* 009c8355 MOV dword ptr [0xae737c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c835a RET */
}
__attribute__((noinline)) void fn_009c8360(X86 *RECOMP_CTX c) {
    {   /* 009c8360 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8365u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c8360u; recomp_jump(c, 0x9c8365u); return;
}
__attribute__((noinline)) void fn_009c8365(X86 *RECOMP_CTX c) {
    wr32(0xae73a4u, (uint32_t)(c->r[0]));  /* 009c8365 MOV dword ptr [0xae73a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c836a RET */
}
__attribute__((noinline)) void fn_009c8370(X86 *RECOMP_CTX c) {
    {   /* 009c8370 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8375u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c8370u; recomp_jump(c, 0x9c8375u); return;
}
__attribute__((noinline)) void fn_009c8375(X86 *RECOMP_CTX c) {
    wr32(0xae7388u, (uint32_t)(c->r[0]));  /* 009c8375 MOV dword ptr [0xae7388],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c837a RET */
}
__attribute__((noinline)) void fn_009c8380(X86 *RECOMP_CTX c) {
    {   /* 009c8380 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8385u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c8380u; recomp_jump(c, 0x9c8385u); return;
}
__attribute__((noinline)) void fn_009c8385(X86 *RECOMP_CTX c) {
    wr32(0xae7360u, (uint32_t)(c->r[0]));  /* 009c8385 MOV dword ptr [0xae7360],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c838a RET */
}
__attribute__((noinline)) void fn_009c8390(X86 *RECOMP_CTX c) {
    {   /* 009c8390 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8395u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c8390u; recomp_jump(c, 0x9c8395u); return;
}
__attribute__((noinline)) void fn_009c8395(X86 *RECOMP_CTX c) {
    wr32(0xae73b0u, (uint32_t)(c->r[0]));  /* 009c8395 MOV dword ptr [0xae73b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c839a RET */
}
__attribute__((noinline)) void fn_009c83a0(X86 *RECOMP_CTX c) {
    {   /* 009c83a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c83a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c83a0u; recomp_jump(c, 0x9c83a5u); return;
}
__attribute__((noinline)) void fn_009c83a5(X86 *RECOMP_CTX c) {
    wr32(0xae736cu, (uint32_t)(c->r[0]));  /* 009c83a5 MOV dword ptr [0xae736c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c83aa RET */
}
__attribute__((noinline)) void fn_009c83b0(X86 *RECOMP_CTX c) {
    {   /* 009c83b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c83b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c83b0u; recomp_jump(c, 0x9c83b5u); return;
}
__attribute__((noinline)) void fn_009c83b5(X86 *RECOMP_CTX c) {
    wr32(0xae7374u, (uint32_t)(c->r[0]));  /* 009c83b5 MOV dword ptr [0xae7374],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c83ba RET */
}
__attribute__((noinline)) void fn_009c83c0(X86 *RECOMP_CTX c) {
    {   /* 009c83c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c83c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c83c0u; recomp_jump(c, 0x9c83c5u); return;
}
__attribute__((noinline)) void fn_009c83c5(X86 *RECOMP_CTX c) {
    wr32(0xae73b4u, (uint32_t)(c->r[0]));  /* 009c83c5 MOV dword ptr [0xae73b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c83ca RET */
}
__attribute__((noinline)) void fn_009c83d0(X86 *RECOMP_CTX c) {
    {   /* 009c83d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c83d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c83d0u; recomp_jump(c, 0x9c83d5u); return;
}
__attribute__((noinline)) void fn_009c83d5(X86 *RECOMP_CTX c) {
    wr32(0xae739cu, (uint32_t)(c->r[0]));  /* 009c83d5 MOV dword ptr [0xae739c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c83da RET */
}
__attribute__((noinline)) void fn_009c83e0(X86 *RECOMP_CTX c) {
    {   /* 009c83e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c83e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c83e0u; recomp_jump(c, 0x9c83e5u); return;
}
__attribute__((noinline)) void fn_009c83e5(X86 *RECOMP_CTX c) {
    wr32(0xae7370u, (uint32_t)(c->r[0]));  /* 009c83e5 MOV dword ptr [0xae7370],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c83ea RET */
}
__attribute__((noinline)) void fn_009c83f0(X86 *RECOMP_CTX c) {
    {   /* 009c83f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c83f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c83f0u; recomp_jump(c, 0x9c83f5u); return;
}
__attribute__((noinline)) void fn_009c83f5(X86 *RECOMP_CTX c) {
    wr32(0xae73acu, (uint32_t)(c->r[0]));  /* 009c83f5 MOV dword ptr [0xae73ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c83fa RET */
}
__attribute__((noinline)) void fn_009c8400(X86 *RECOMP_CTX c) {
    {   /* 009c8400 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8405u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c8400u; recomp_jump(c, 0x9c8405u); return;
}
__attribute__((noinline)) void fn_009c8405(X86 *RECOMP_CTX c) {
    wr32(0xae7368u, (uint32_t)(c->r[0]));  /* 009c8405 MOV dword ptr [0xae7368],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c840a RET */
}
__attribute__((noinline)) void fn_009c8410(X86 *RECOMP_CTX c) {
    {   /* 009c8410 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8415u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c8410u; recomp_jump(c, 0x9c8415u); return;
}
__attribute__((noinline)) void fn_009c8415(X86 *RECOMP_CTX c) {
    wr32(0xae7384u, (uint32_t)(c->r[0]));  /* 009c8415 MOV dword ptr [0xae7384],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c841a RET */
}
__attribute__((noinline)) void fn_009c8420(X86 *RECOMP_CTX c) {
    {   /* 009c8420 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8425u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c8420u; recomp_jump(c, 0x9c8425u); return;
}
__attribute__((noinline)) void fn_009c8425(X86 *RECOMP_CTX c) {
    wr32(0xae7394u, (uint32_t)(c->r[0]));  /* 009c8425 MOV dword ptr [0xae7394],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c842a RET */
}
__attribute__((noinline)) void fn_009c8430(X86 *RECOMP_CTX c) {
    {   /* 009c8430 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8435u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c8430u; recomp_jump(c, 0x9c8435u); return;
}
__attribute__((noinline)) void fn_009c8435(X86 *RECOMP_CTX c) {
    wr32(0xae7390u, (uint32_t)(c->r[0]));  /* 009c8435 MOV dword ptr [0xae7390],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c843a RET */
}
__attribute__((noinline)) void fn_009c8440(X86 *RECOMP_CTX c) {
    {   /* 009c8440 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8445u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c8440u; recomp_jump(c, 0x9c8445u); return;
}
__attribute__((noinline)) void fn_009c8445(X86 *RECOMP_CTX c) {
    wr32(0xae7398u, (uint32_t)(c->r[0]));  /* 009c8445 MOV dword ptr [0xae7398],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c844a RET */
}
__attribute__((noinline)) void fn_009c8450(X86 *RECOMP_CTX c) {
    {   /* 009c8450 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8455u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c8450u; recomp_jump(c, 0x9c8455u); return;
}
__attribute__((noinline)) void fn_009c8455(X86 *RECOMP_CTX c) {
    wr32(0xae738cu, (uint32_t)(c->r[0]));  /* 009c8455 MOV dword ptr [0xae738c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c845a RET */
}
__attribute__((noinline)) void fn_009c8460(X86 *RECOMP_CTX c) {
    {   /* 009c8460 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8465u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c8460u; recomp_jump(c, 0x9c8465u); return;
}
__attribute__((noinline)) void fn_009c8465(X86 *RECOMP_CTX c) {
    wr32(0xae7378u, (uint32_t)(c->r[0]));  /* 009c8465 MOV dword ptr [0xae7378],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c846a RET */
}
__attribute__((noinline)) void fn_009c8470(X86 *RECOMP_CTX c) {
    {   /* 009c8470 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8475u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c8470u; recomp_jump(c, 0x9c8475u); return;
}
__attribute__((noinline)) void fn_009c8475(X86 *RECOMP_CTX c) {
    wr32(0xae73a0u, (uint32_t)(c->r[0]));  /* 009c8475 MOV dword ptr [0xae73a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c847a RET */
}
__attribute__((noinline)) void fn_009c8480(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae73a8u;  /* 009c8480 MOV ECX,0xae73a8 */
    c->eip = 0x9c8485u; recomp_jump(c, 0x6f0c20u); return;  /* 009c8485 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c8490(X86 *RECOMP_CTX c) {
    {   /* 009c8490 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8495u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c8490u; recomp_jump(c, 0x9c8495u); return;
}
__attribute__((noinline)) void fn_009c8495(X86 *RECOMP_CTX c) {
    wr32(0xae73e0u, (uint32_t)(c->r[0]));  /* 009c8495 MOV dword ptr [0xae73e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c849a RET */
}
__attribute__((noinline)) void fn_009c84a0(X86 *RECOMP_CTX c) {
    {   /* 009c84a0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c84a5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c84a0u; recomp_jump(c, 0x9c84a5u); return;
}
__attribute__((noinline)) void fn_009c84a5(X86 *RECOMP_CTX c) {
    wr32(0xae73c4u, (uint32_t)(c->r[0]));  /* 009c84a5 MOV dword ptr [0xae73c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c84aa RET */
}
__attribute__((noinline)) void fn_009c84b0(X86 *RECOMP_CTX c) {
    {   /* 009c84b0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c84b5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c84b0u; recomp_jump(c, 0x9c84b5u); return;
}
__attribute__((noinline)) void fn_009c84b5(X86 *RECOMP_CTX c) {
    wr32(0xae73dcu, (uint32_t)(c->r[0]));  /* 009c84b5 MOV dword ptr [0xae73dc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c84ba RET */
}
__attribute__((noinline)) void fn_009c84c0(X86 *RECOMP_CTX c) {
    {   /* 009c84c0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c84c5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c84c0u; recomp_jump(c, 0x9c84c5u); return;
}
__attribute__((noinline)) void fn_009c84c5(X86 *RECOMP_CTX c) {
    wr32(0xae7410u, (uint32_t)(c->r[0]));  /* 009c84c5 MOV dword ptr [0xae7410],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c84ca RET */
}
__attribute__((noinline)) void fn_009c84d0(X86 *RECOMP_CTX c) {
    {   /* 009c84d0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c84d5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c84d0u; recomp_jump(c, 0x9c84d5u); return;
}
__attribute__((noinline)) void fn_009c84d5(X86 *RECOMP_CTX c) {
    wr32(0xae73e8u, (uint32_t)(c->r[0]));  /* 009c84d5 MOV dword ptr [0xae73e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c84da RET */
}
__attribute__((noinline)) void fn_009c84e0(X86 *RECOMP_CTX c) {
    {   /* 009c84e0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c84e5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c84e0u; recomp_jump(c, 0x9c84e5u); return;
}
__attribute__((noinline)) void fn_009c84e5(X86 *RECOMP_CTX c) {
    wr32(0xae73bcu, (uint32_t)(c->r[0]));  /* 009c84e5 MOV dword ptr [0xae73bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c84ea RET */
}
__attribute__((noinline)) void fn_009c84f0(X86 *RECOMP_CTX c) {
    {   /* 009c84f0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c84f5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c84f0u; recomp_jump(c, 0x9c84f5u); return;
}
__attribute__((noinline)) void fn_009c84f5(X86 *RECOMP_CTX c) {
    wr32(0xae741cu, (uint32_t)(c->r[0]));  /* 009c84f5 MOV dword ptr [0xae741c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c84fa RET */
}
__attribute__((noinline)) void fn_009c8500(X86 *RECOMP_CTX c) {
    {   /* 009c8500 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8505u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c8500u; recomp_jump(c, 0x9c8505u); return;
}
__attribute__((noinline)) void fn_009c8505(X86 *RECOMP_CTX c) {
    wr32(0xae73ccu, (uint32_t)(c->r[0]));  /* 009c8505 MOV dword ptr [0xae73cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c850a RET */
}
__attribute__((noinline)) void fn_009c8510(X86 *RECOMP_CTX c) {
    {   /* 009c8510 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8515u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c8510u; recomp_jump(c, 0x9c8515u); return;
}
__attribute__((noinline)) void fn_009c8515(X86 *RECOMP_CTX c) {
    wr32(0xae73d4u, (uint32_t)(c->r[0]));  /* 009c8515 MOV dword ptr [0xae73d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c851a RET */
}
__attribute__((noinline)) void fn_009c8520(X86 *RECOMP_CTX c) {
    {   /* 009c8520 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8525u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c8520u; recomp_jump(c, 0x9c8525u); return;
}
__attribute__((noinline)) void fn_009c8525(X86 *RECOMP_CTX c) {
    wr32(0xae7420u, (uint32_t)(c->r[0]));  /* 009c8525 MOV dword ptr [0xae7420],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c852a RET */
}
__attribute__((noinline)) void fn_009c8530(X86 *RECOMP_CTX c) {
    {   /* 009c8530 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8535u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c8530u; recomp_jump(c, 0x9c8535u); return;
}
__attribute__((noinline)) void fn_009c8535(X86 *RECOMP_CTX c) {
    wr32(0xae73fcu, (uint32_t)(c->r[0]));  /* 009c8535 MOV dword ptr [0xae73fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c853a RET */
}
__attribute__((noinline)) void fn_009c8540(X86 *RECOMP_CTX c) {
    {   /* 009c8540 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8545u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c8540u; recomp_jump(c, 0x9c8545u); return;
}
__attribute__((noinline)) void fn_009c8545(X86 *RECOMP_CTX c) {
    wr32(0xae73d0u, (uint32_t)(c->r[0]));  /* 009c8545 MOV dword ptr [0xae73d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c854a RET */
}
__attribute__((noinline)) void fn_009c8550(X86 *RECOMP_CTX c) {
    {   /* 009c8550 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8555u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c8550u; recomp_jump(c, 0x9c8555u); return;
}
__attribute__((noinline)) void fn_009c8555(X86 *RECOMP_CTX c) {
    wr32(0xae7418u, (uint32_t)(c->r[0]));  /* 009c8555 MOV dword ptr [0xae7418],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c855a RET */
}
__attribute__((noinline)) void fn_009c8560(X86 *RECOMP_CTX c) {
    {   /* 009c8560 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8565u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c8560u; recomp_jump(c, 0x9c8565u); return;
}
__attribute__((noinline)) void fn_009c8565(X86 *RECOMP_CTX c) {
    wr32(0xae73c8u, (uint32_t)(c->r[0]));  /* 009c8565 MOV dword ptr [0xae73c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c856a RET */
}
__attribute__((noinline)) void fn_009c8570(X86 *RECOMP_CTX c) {
    {   /* 009c8570 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8575u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c8570u; recomp_jump(c, 0x9c8575u); return;
}
__attribute__((noinline)) void fn_009c8575(X86 *RECOMP_CTX c) {
    wr32(0xae73e4u, (uint32_t)(c->r[0]));  /* 009c8575 MOV dword ptr [0xae73e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c857a RET */
}
__attribute__((noinline)) void fn_009c8580(X86 *RECOMP_CTX c) {
    {   /* 009c8580 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8585u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c8580u; recomp_jump(c, 0x9c8585u); return;
}
__attribute__((noinline)) void fn_009c8585(X86 *RECOMP_CTX c) {
    wr32(0xae73f4u, (uint32_t)(c->r[0]));  /* 009c8585 MOV dword ptr [0xae73f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c858a RET */
}
__attribute__((noinline)) void fn_009c8590(X86 *RECOMP_CTX c) {
    {   /* 009c8590 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8595u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c8590u; recomp_jump(c, 0x9c8595u); return;
}
__attribute__((noinline)) void fn_009c8595(X86 *RECOMP_CTX c) {
    wr32(0xae73f0u, (uint32_t)(c->r[0]));  /* 009c8595 MOV dword ptr [0xae73f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c859a RET */
}
__attribute__((noinline)) void fn_009c85a0(X86 *RECOMP_CTX c) {
    {   /* 009c85a0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c85a5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c85a0u; recomp_jump(c, 0x9c85a5u); return;
}
__attribute__((noinline)) void fn_009c85a5(X86 *RECOMP_CTX c) {
    wr32(0xae73f8u, (uint32_t)(c->r[0]));  /* 009c85a5 MOV dword ptr [0xae73f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c85aa RET */
}
__attribute__((noinline)) void fn_009c85b0(X86 *RECOMP_CTX c) {
    {   /* 009c85b0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c85b5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c85b0u; recomp_jump(c, 0x9c85b5u); return;
}
__attribute__((noinline)) void fn_009c85b5(X86 *RECOMP_CTX c) {
    wr32(0xae73ecu, (uint32_t)(c->r[0]));  /* 009c85b5 MOV dword ptr [0xae73ec],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c85ba RET */
}
__attribute__((noinline)) void fn_009c85c0(X86 *RECOMP_CTX c) {
    {   /* 009c85c0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c85c5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c85c0u; recomp_jump(c, 0x9c85c5u); return;
}
__attribute__((noinline)) void fn_009c85c5(X86 *RECOMP_CTX c) {
    wr32(0xae73d8u, (uint32_t)(c->r[0]));  /* 009c85c5 MOV dword ptr [0xae73d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c85ca RET */
}
__attribute__((noinline)) void fn_009c85d0(X86 *RECOMP_CTX c) {
    {   /* 009c85d0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c85d5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c85d0u; recomp_jump(c, 0x9c85d5u); return;
}
__attribute__((noinline)) void fn_009c85d5(X86 *RECOMP_CTX c) {
    wr32(0xae7400u, (uint32_t)(c->r[0]));  /* 009c85d5 MOV dword ptr [0xae7400],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c85da RET */
}
__attribute__((noinline)) void fn_009c85e0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7414u;  /* 009c85e0 MOV ECX,0xae7414 */
    c->eip = 0x9c85e5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c85e5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c85f0(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(0xacf710u));  /* 009c85f0 FILD dword ptr [0xacf710] */
    {   /* 009c85f6 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    {   /* 009c85fc FSTP float ptr [0xae73c0] */
        wrf32(0xae73c0u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8602 RET */
}
__attribute__((noinline)) void fn_009c8610(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482d0u);  /* 009c8610 MOV EAX,dword ptr [0xb482d0] */
    c->r[1] = rd32(0xb482d4u);  /* 009c8615 MOV ECX,dword ptr [0xb482d4] */
    c->r[2] = rd32(0xb482d8u);  /* 009c861b MOV EDX,dword ptr [0xb482d8] */
    wr32(0xae7404u, (uint32_t)(c->r[0]));  /* 009c8621 MOV dword ptr [0xae7404],EAX */
    wr32(0xae7408u, (uint32_t)(c->r[1]));  /* 009c8626 MOV dword ptr [0xae7408],ECX */
    wr32(0xae740cu, (uint32_t)(c->r[2]));  /* 009c862c MOV dword ptr [0xae740c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8632 RET */
}
__attribute__((noinline)) void fn_009c8640(X86 *RECOMP_CTX c) {
    {   /* 009c8640 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8645u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c8640u; recomp_jump(c, 0x9c8645u); return;
}
__attribute__((noinline)) void fn_009c8645(X86 *RECOMP_CTX c) {
    wr32(0xae7448u, (uint32_t)(c->r[0]));  /* 009c8645 MOV dword ptr [0xae7448],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c864a RET */
}
__attribute__((noinline)) void fn_009c8650(X86 *RECOMP_CTX c) {
    {   /* 009c8650 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8655u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c8650u; recomp_jump(c, 0x9c8655u); return;
}
__attribute__((noinline)) void fn_009c8655(X86 *RECOMP_CTX c) {
    wr32(0xae742cu, (uint32_t)(c->r[0]));  /* 009c8655 MOV dword ptr [0xae742c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c865a RET */
}
__attribute__((noinline)) void fn_009c8660(X86 *RECOMP_CTX c) {
    {   /* 009c8660 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8665u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c8660u; recomp_jump(c, 0x9c8665u); return;
}
__attribute__((noinline)) void fn_009c8665(X86 *RECOMP_CTX c) {
    wr32(0xae7444u, (uint32_t)(c->r[0]));  /* 009c8665 MOV dword ptr [0xae7444],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c866a RET */
}
__attribute__((noinline)) void fn_009c8670(X86 *RECOMP_CTX c) {
    {   /* 009c8670 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8675u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c8670u; recomp_jump(c, 0x9c8675u); return;
}
__attribute__((noinline)) void fn_009c8675(X86 *RECOMP_CTX c) {
    wr32(0xae746cu, (uint32_t)(c->r[0]));  /* 009c8675 MOV dword ptr [0xae746c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c867a RET */
}
__attribute__((noinline)) void fn_009c8680(X86 *RECOMP_CTX c) {
    {   /* 009c8680 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8685u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c8680u; recomp_jump(c, 0x9c8685u); return;
}
__attribute__((noinline)) void fn_009c8685(X86 *RECOMP_CTX c) {
    wr32(0xae7450u, (uint32_t)(c->r[0]));  /* 009c8685 MOV dword ptr [0xae7450],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c868a RET */
}
__attribute__((noinline)) void fn_009c8690(X86 *RECOMP_CTX c) {
    {   /* 009c8690 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8695u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c8690u; recomp_jump(c, 0x9c8695u); return;
}
__attribute__((noinline)) void fn_009c8695(X86 *RECOMP_CTX c) {
    wr32(0xae7428u, (uint32_t)(c->r[0]));  /* 009c8695 MOV dword ptr [0xae7428],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c869a RET */
}
__attribute__((noinline)) void fn_009c86a0(X86 *RECOMP_CTX c) {
    {   /* 009c86a0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c86a5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c86a0u; recomp_jump(c, 0x9c86a5u); return;
}
__attribute__((noinline)) void fn_009c86a5(X86 *RECOMP_CTX c) {
    wr32(0xae7478u, (uint32_t)(c->r[0]));  /* 009c86a5 MOV dword ptr [0xae7478],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c86aa RET */
}
__attribute__((noinline)) void fn_009c86b0(X86 *RECOMP_CTX c) {
    {   /* 009c86b0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c86b5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c86b0u; recomp_jump(c, 0x9c86b5u); return;
}
__attribute__((noinline)) void fn_009c86b5(X86 *RECOMP_CTX c) {
    wr32(0xae7434u, (uint32_t)(c->r[0]));  /* 009c86b5 MOV dword ptr [0xae7434],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c86ba RET */
}
__attribute__((noinline)) void fn_009c86c0(X86 *RECOMP_CTX c) {
    {   /* 009c86c0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c86c5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c86c0u; recomp_jump(c, 0x9c86c5u); return;
}
__attribute__((noinline)) void fn_009c86c5(X86 *RECOMP_CTX c) {
    wr32(0xae743cu, (uint32_t)(c->r[0]));  /* 009c86c5 MOV dword ptr [0xae743c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c86ca RET */
}
__attribute__((noinline)) void fn_009c86d0(X86 *RECOMP_CTX c) {
    {   /* 009c86d0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c86d5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c86d0u; recomp_jump(c, 0x9c86d5u); return;
}
__attribute__((noinline)) void fn_009c86d5(X86 *RECOMP_CTX c) {
    wr32(0xae747cu, (uint32_t)(c->r[0]));  /* 009c86d5 MOV dword ptr [0xae747c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c86da RET */
}
__attribute__((noinline)) void fn_009c86e0(X86 *RECOMP_CTX c) {
    {   /* 009c86e0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c86e5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c86e0u; recomp_jump(c, 0x9c86e5u); return;
}
__attribute__((noinline)) void fn_009c86e5(X86 *RECOMP_CTX c) {
    wr32(0xae7464u, (uint32_t)(c->r[0]));  /* 009c86e5 MOV dword ptr [0xae7464],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c86ea RET */
}
__attribute__((noinline)) void fn_009c86f0(X86 *RECOMP_CTX c) {
    {   /* 009c86f0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c86f5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c86f0u; recomp_jump(c, 0x9c86f5u); return;
}
__attribute__((noinline)) void fn_009c86f5(X86 *RECOMP_CTX c) {
    wr32(0xae7438u, (uint32_t)(c->r[0]));  /* 009c86f5 MOV dword ptr [0xae7438],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c86fa RET */
}
__attribute__((noinline)) void fn_009c8700(X86 *RECOMP_CTX c) {
    {   /* 009c8700 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8705u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c8700u; recomp_jump(c, 0x9c8705u); return;
}
__attribute__((noinline)) void fn_009c8705(X86 *RECOMP_CTX c) {
    wr32(0xae7474u, (uint32_t)(c->r[0]));  /* 009c8705 MOV dword ptr [0xae7474],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c870a RET */
}
__attribute__((noinline)) void fn_009c8710(X86 *RECOMP_CTX c) {
    {   /* 009c8710 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8715u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c8710u; recomp_jump(c, 0x9c8715u); return;
}
__attribute__((noinline)) void fn_009c8715(X86 *RECOMP_CTX c) {
    wr32(0xae7430u, (uint32_t)(c->r[0]));  /* 009c8715 MOV dword ptr [0xae7430],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c871a RET */
}
__attribute__((noinline)) void fn_009c8720(X86 *RECOMP_CTX c) {
    {   /* 009c8720 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8725u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c8720u; recomp_jump(c, 0x9c8725u); return;
}
__attribute__((noinline)) void fn_009c8725(X86 *RECOMP_CTX c) {
    wr32(0xae744cu, (uint32_t)(c->r[0]));  /* 009c8725 MOV dword ptr [0xae744c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c872a RET */
}
__attribute__((noinline)) void fn_009c8730(X86 *RECOMP_CTX c) {
    {   /* 009c8730 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8735u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c8730u; recomp_jump(c, 0x9c8735u); return;
}
__attribute__((noinline)) void fn_009c8735(X86 *RECOMP_CTX c) {
    wr32(0xae745cu, (uint32_t)(c->r[0]));  /* 009c8735 MOV dword ptr [0xae745c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c873a RET */
}
__attribute__((noinline)) void fn_009c8740(X86 *RECOMP_CTX c) {
    {   /* 009c8740 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8745u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c8740u; recomp_jump(c, 0x9c8745u); return;
}
__attribute__((noinline)) void fn_009c8745(X86 *RECOMP_CTX c) {
    wr32(0xae7458u, (uint32_t)(c->r[0]));  /* 009c8745 MOV dword ptr [0xae7458],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c874a RET */
}
__attribute__((noinline)) void fn_009c8750(X86 *RECOMP_CTX c) {
    {   /* 009c8750 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8755u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c8750u; recomp_jump(c, 0x9c8755u); return;
}
__attribute__((noinline)) void fn_009c8755(X86 *RECOMP_CTX c) {
    wr32(0xae7460u, (uint32_t)(c->r[0]));  /* 009c8755 MOV dword ptr [0xae7460],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c875a RET */
}
__attribute__((noinline)) void fn_009c8760(X86 *RECOMP_CTX c) {
    {   /* 009c8760 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8765u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c8760u; recomp_jump(c, 0x9c8765u); return;
}
__attribute__((noinline)) void fn_009c8765(X86 *RECOMP_CTX c) {
    wr32(0xae7454u, (uint32_t)(c->r[0]));  /* 009c8765 MOV dword ptr [0xae7454],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c876a RET */
}
__attribute__((noinline)) void fn_009c8770(X86 *RECOMP_CTX c) {
    {   /* 009c8770 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8775u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c8770u; recomp_jump(c, 0x9c8775u); return;
}
__attribute__((noinline)) void fn_009c8775(X86 *RECOMP_CTX c) {
    wr32(0xae7440u, (uint32_t)(c->r[0]));  /* 009c8775 MOV dword ptr [0xae7440],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c877a RET */
}
__attribute__((noinline)) void fn_009c8780(X86 *RECOMP_CTX c) {
    {   /* 009c8780 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8785u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c8780u; recomp_jump(c, 0x9c8785u); return;
}
__attribute__((noinline)) void fn_009c8785(X86 *RECOMP_CTX c) {
    wr32(0xae7468u, (uint32_t)(c->r[0]));  /* 009c8785 MOV dword ptr [0xae7468],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c878a RET */
}
__attribute__((noinline)) void fn_009c8790(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7470u;  /* 009c8790 MOV ECX,0xae7470 */
    c->eip = 0x9c8795u; recomp_jump(c, 0x6f0c20u); return;  /* 009c8795 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c87a0(X86 *RECOMP_CTX c) {
    {   /* 009c87a0 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c87a5u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c87a0u; recomp_jump(c, 0x9c87a5u); return;
}
__attribute__((noinline)) void fn_009c87a5(X86 *RECOMP_CTX c) {
    wr32(0xae74b4u, (uint32_t)(c->r[0]));  /* 009c87a5 MOV dword ptr [0xae74b4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c87aa RET */
}
__attribute__((noinline)) void fn_009c87b0(X86 *RECOMP_CTX c) {
    {   /* 009c87b0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c87b5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c87b0u; recomp_jump(c, 0x9c87b5u); return;
}
__attribute__((noinline)) void fn_009c87b5(X86 *RECOMP_CTX c) {
    wr32(0xae7498u, (uint32_t)(c->r[0]));  /* 009c87b5 MOV dword ptr [0xae7498],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c87ba RET */
}
__attribute__((noinline)) void fn_009c87c0(X86 *RECOMP_CTX c) {
    {   /* 009c87c0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c87c5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c87c0u; recomp_jump(c, 0x9c87c5u); return;
}
__attribute__((noinline)) void fn_009c87c5(X86 *RECOMP_CTX c) {
    wr32(0xae74b0u, (uint32_t)(c->r[0]));  /* 009c87c5 MOV dword ptr [0xae74b0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c87ca RET */
}
__attribute__((noinline)) void fn_009c87d0(X86 *RECOMP_CTX c) {
    {   /* 009c87d0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c87d5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c87d0u; recomp_jump(c, 0x9c87d5u); return;
}
__attribute__((noinline)) void fn_009c87d5(X86 *RECOMP_CTX c) {
    wr32(0xae74d8u, (uint32_t)(c->r[0]));  /* 009c87d5 MOV dword ptr [0xae74d8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c87da RET */
}
__attribute__((noinline)) void fn_009c87e0(X86 *RECOMP_CTX c) {
    {   /* 009c87e0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c87e5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c87e0u; recomp_jump(c, 0x9c87e5u); return;
}
__attribute__((noinline)) void fn_009c87e5(X86 *RECOMP_CTX c) {
    wr32(0xae74bcu, (uint32_t)(c->r[0]));  /* 009c87e5 MOV dword ptr [0xae74bc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c87ea RET */
}
__attribute__((noinline)) void fn_009c87f0(X86 *RECOMP_CTX c) {
    {   /* 009c87f0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c87f5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c87f0u; recomp_jump(c, 0x9c87f5u); return;
}
__attribute__((noinline)) void fn_009c87f5(X86 *RECOMP_CTX c) {
    wr32(0xae7494u, (uint32_t)(c->r[0]));  /* 009c87f5 MOV dword ptr [0xae7494],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c87fa RET */
}
__attribute__((noinline)) void fn_009c8800(X86 *RECOMP_CTX c) {
    {   /* 009c8800 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8805u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c8800u; recomp_jump(c, 0x9c8805u); return;
}
__attribute__((noinline)) void fn_009c8805(X86 *RECOMP_CTX c) {
    wr32(0xae74e4u, (uint32_t)(c->r[0]));  /* 009c8805 MOV dword ptr [0xae74e4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c880a RET */
}
__attribute__((noinline)) void fn_009c8810(X86 *RECOMP_CTX c) {
    {   /* 009c8810 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8815u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c8810u; recomp_jump(c, 0x9c8815u); return;
}
__attribute__((noinline)) void fn_009c8815(X86 *RECOMP_CTX c) {
    wr32(0xae74a0u, (uint32_t)(c->r[0]));  /* 009c8815 MOV dword ptr [0xae74a0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c881a RET */
}
__attribute__((noinline)) void fn_009c8820(X86 *RECOMP_CTX c) {
    {   /* 009c8820 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8825u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c8820u; recomp_jump(c, 0x9c8825u); return;
}
__attribute__((noinline)) void fn_009c8825(X86 *RECOMP_CTX c) {
    wr32(0xae74a8u, (uint32_t)(c->r[0]));  /* 009c8825 MOV dword ptr [0xae74a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c882a RET */
}
__attribute__((noinline)) void fn_009c8830(X86 *RECOMP_CTX c) {
    {   /* 009c8830 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8835u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c8830u; recomp_jump(c, 0x9c8835u); return;
}
__attribute__((noinline)) void fn_009c8835(X86 *RECOMP_CTX c) {
    wr32(0xae74e8u, (uint32_t)(c->r[0]));  /* 009c8835 MOV dword ptr [0xae74e8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c883a RET */
}
__attribute__((noinline)) void fn_009c8840(X86 *RECOMP_CTX c) {
    {   /* 009c8840 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8845u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c8840u; recomp_jump(c, 0x9c8845u); return;
}
__attribute__((noinline)) void fn_009c8845(X86 *RECOMP_CTX c) {
    wr32(0xae74d0u, (uint32_t)(c->r[0]));  /* 009c8845 MOV dword ptr [0xae74d0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c884a RET */
}
__attribute__((noinline)) void fn_009c8850(X86 *RECOMP_CTX c) {
    {   /* 009c8850 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8855u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c8850u; recomp_jump(c, 0x9c8855u); return;
}
__attribute__((noinline)) void fn_009c8855(X86 *RECOMP_CTX c) {
    wr32(0xae74a4u, (uint32_t)(c->r[0]));  /* 009c8855 MOV dword ptr [0xae74a4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c885a RET */
}
__attribute__((noinline)) void fn_009c8860(X86 *RECOMP_CTX c) {
    {   /* 009c8860 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8865u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c8860u; recomp_jump(c, 0x9c8865u); return;
}
__attribute__((noinline)) void fn_009c8865(X86 *RECOMP_CTX c) {
    wr32(0xae74e0u, (uint32_t)(c->r[0]));  /* 009c8865 MOV dword ptr [0xae74e0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c886a RET */
}
__attribute__((noinline)) void fn_009c8870(X86 *RECOMP_CTX c) {
    {   /* 009c8870 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8875u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c8870u; recomp_jump(c, 0x9c8875u); return;
}
__attribute__((noinline)) void fn_009c8875(X86 *RECOMP_CTX c) {
    wr32(0xae749cu, (uint32_t)(c->r[0]));  /* 009c8875 MOV dword ptr [0xae749c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c887a RET */
}
__attribute__((noinline)) void fn_009c8880(X86 *RECOMP_CTX c) {
    {   /* 009c8880 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8885u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c8880u; recomp_jump(c, 0x9c8885u); return;
}
__attribute__((noinline)) void fn_009c8885(X86 *RECOMP_CTX c) {
    wr32(0xae74b8u, (uint32_t)(c->r[0]));  /* 009c8885 MOV dword ptr [0xae74b8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c888a RET */
}
__attribute__((noinline)) void fn_009c8890(X86 *RECOMP_CTX c) {
    {   /* 009c8890 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8895u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c8890u; recomp_jump(c, 0x9c8895u); return;
}
__attribute__((noinline)) void fn_009c8895(X86 *RECOMP_CTX c) {
    wr32(0xae74c8u, (uint32_t)(c->r[0]));  /* 009c8895 MOV dword ptr [0xae74c8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c889a RET */
}
__attribute__((noinline)) void fn_009c88a0(X86 *RECOMP_CTX c) {
    {   /* 009c88a0 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c88a5u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c88a0u; recomp_jump(c, 0x9c88a5u); return;
}
__attribute__((noinline)) void fn_009c88a5(X86 *RECOMP_CTX c) {
    wr32(0xae74c4u, (uint32_t)(c->r[0]));  /* 009c88a5 MOV dword ptr [0xae74c4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c88aa RET */
}
__attribute__((noinline)) void fn_009c88b0(X86 *RECOMP_CTX c) {
    {   /* 009c88b0 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c88b5u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c88b0u; recomp_jump(c, 0x9c88b5u); return;
}
__attribute__((noinline)) void fn_009c88b5(X86 *RECOMP_CTX c) {
    wr32(0xae74ccu, (uint32_t)(c->r[0]));  /* 009c88b5 MOV dword ptr [0xae74cc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c88ba RET */
}
__attribute__((noinline)) void fn_009c88c0(X86 *RECOMP_CTX c) {
    {   /* 009c88c0 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c88c5u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c88c0u; recomp_jump(c, 0x9c88c5u); return;
}
__attribute__((noinline)) void fn_009c88c5(X86 *RECOMP_CTX c) {
    wr32(0xae74c0u, (uint32_t)(c->r[0]));  /* 009c88c5 MOV dword ptr [0xae74c0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c88ca RET */
}
__attribute__((noinline)) void fn_009c88d0(X86 *RECOMP_CTX c) {
    {   /* 009c88d0 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c88d5u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c88d0u; recomp_jump(c, 0x9c88d5u); return;
}
__attribute__((noinline)) void fn_009c88d5(X86 *RECOMP_CTX c) {
    wr32(0xae74acu, (uint32_t)(c->r[0]));  /* 009c88d5 MOV dword ptr [0xae74ac],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c88da RET */
}
__attribute__((noinline)) void fn_009c88e0(X86 *RECOMP_CTX c) {
    {   /* 009c88e0 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c88e5u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c88e0u; recomp_jump(c, 0x9c88e5u); return;
}
__attribute__((noinline)) void fn_009c88e5(X86 *RECOMP_CTX c) {
    wr32(0xae74d4u, (uint32_t)(c->r[0]));  /* 009c88e5 MOV dword ptr [0xae74d4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c88ea RET */
}
__attribute__((noinline)) void fn_009c88f0(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae74dcu;  /* 009c88f0 MOV ECX,0xae74dc */
    c->eip = 0x9c88f5u; recomp_jump(c, 0x6f0c20u); return;  /* 009c88f5 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c8900(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad0bbcu);  /* 009c8900 MOV EAX,dword ptr [0xad0bbc] */
    c->r[1] = rd32(0xad0bc0u);  /* 009c8905 MOV ECX,dword ptr [0xad0bc0] */
    c->r[2] = rd32(0xad0bc4u);  /* 009c890b MOV EDX,dword ptr [0xad0bc4] */
    wr32(0xae7484u, (uint32_t)(c->r[0]));  /* 009c8911 MOV dword ptr [0xae7484],EAX */
    c->r[0] = rd32(0xad0bc8u);  /* 009c8916 MOV EAX,dword ptr [0xad0bc8] */
    wr32(0xae7488u, (uint32_t)(c->r[1]));  /* 009c891b MOV dword ptr [0xae7488],ECX */
    wr32(0xae748cu, (uint32_t)(c->r[2]));  /* 009c8921 MOV dword ptr [0xae748c],EDX */
    wr32(0xae7490u, (uint32_t)(c->r[0]));  /* 009c8927 MOV dword ptr [0xae7490],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c892c RET */
}
__attribute__((noinline)) void fn_009c8930(X86 *RECOMP_CTX c) {
    {   /* 009c8930 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8935u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c8930u; recomp_jump(c, 0x9c8935u); return;
}
__attribute__((noinline)) void fn_009c8935(X86 *RECOMP_CTX c) {
    wr32(0xae7510u, (uint32_t)(c->r[0]));  /* 009c8935 MOV dword ptr [0xae7510],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c893a RET */
}
__attribute__((noinline)) void fn_009c8940(X86 *RECOMP_CTX c) {
    {   /* 009c8940 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8945u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c8940u; recomp_jump(c, 0x9c8945u); return;
}
__attribute__((noinline)) void fn_009c8945(X86 *RECOMP_CTX c) {
    wr32(0xae74f4u, (uint32_t)(c->r[0]));  /* 009c8945 MOV dword ptr [0xae74f4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c894a RET */
}
__attribute__((noinline)) void fn_009c8950(X86 *RECOMP_CTX c) {
    {   /* 009c8950 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8955u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c8950u; recomp_jump(c, 0x9c8955u); return;
}
__attribute__((noinline)) void fn_009c8955(X86 *RECOMP_CTX c) {
    wr32(0xae750cu, (uint32_t)(c->r[0]));  /* 009c8955 MOV dword ptr [0xae750c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c895a RET */
}
__attribute__((noinline)) void fn_009c8960(X86 *RECOMP_CTX c) {
    {   /* 009c8960 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8965u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c8960u; recomp_jump(c, 0x9c8965u); return;
}
__attribute__((noinline)) void fn_009c8965(X86 *RECOMP_CTX c) {
    wr32(0xae7534u, (uint32_t)(c->r[0]));  /* 009c8965 MOV dword ptr [0xae7534],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c896a RET */
}
__attribute__((noinline)) void fn_009c8970(X86 *RECOMP_CTX c) {
    {   /* 009c8970 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8975u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c8970u; recomp_jump(c, 0x9c8975u); return;
}
__attribute__((noinline)) void fn_009c8975(X86 *RECOMP_CTX c) {
    wr32(0xae7518u, (uint32_t)(c->r[0]));  /* 009c8975 MOV dword ptr [0xae7518],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c897a RET */
}
__attribute__((noinline)) void fn_009c8980(X86 *RECOMP_CTX c) {
    {   /* 009c8980 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8985u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c8980u; recomp_jump(c, 0x9c8985u); return;
}
__attribute__((noinline)) void fn_009c8985(X86 *RECOMP_CTX c) {
    wr32(0xae74f0u, (uint32_t)(c->r[0]));  /* 009c8985 MOV dword ptr [0xae74f0],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c898a RET */
}
__attribute__((noinline)) void fn_009c8990(X86 *RECOMP_CTX c) {
    {   /* 009c8990 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8995u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c8990u; recomp_jump(c, 0x9c8995u); return;
}
__attribute__((noinline)) void fn_009c8995(X86 *RECOMP_CTX c) {
    wr32(0xae7540u, (uint32_t)(c->r[0]));  /* 009c8995 MOV dword ptr [0xae7540],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c899a RET */
}
__attribute__((noinline)) void fn_009c89a0(X86 *RECOMP_CTX c) {
    {   /* 009c89a0 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c89a5u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c89a0u; recomp_jump(c, 0x9c89a5u); return;
}
__attribute__((noinline)) void fn_009c89a5(X86 *RECOMP_CTX c) {
    wr32(0xae74fcu, (uint32_t)(c->r[0]));  /* 009c89a5 MOV dword ptr [0xae74fc],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c89aa RET */
}
__attribute__((noinline)) void fn_009c89b0(X86 *RECOMP_CTX c) {
    {   /* 009c89b0 CALL 0x6ec400 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c89b5u);
        recomp_call(c, 0x6ec400u);
    }
    c->eip = 0x9c89b0u; recomp_jump(c, 0x9c89b5u); return;
}
__attribute__((noinline)) void fn_009c89b5(X86 *RECOMP_CTX c) {
    wr32(0xae7504u, (uint32_t)(c->r[0]));  /* 009c89b5 MOV dword ptr [0xae7504],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c89ba RET */
}
__attribute__((noinline)) void fn_009c89c0(X86 *RECOMP_CTX c) {
    {   /* 009c89c0 CALL 0x6ec870 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c89c5u);
        recomp_call(c, 0x6ec870u);
    }
    c->eip = 0x9c89c0u; recomp_jump(c, 0x9c89c5u); return;
}
__attribute__((noinline)) void fn_009c89c5(X86 *RECOMP_CTX c) {
    wr32(0xae7544u, (uint32_t)(c->r[0]));  /* 009c89c5 MOV dword ptr [0xae7544],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c89ca RET */
}
__attribute__((noinline)) void fn_009c89d0(X86 *RECOMP_CTX c) {
    {   /* 009c89d0 CALL 0x6ecbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c89d5u);
        recomp_call(c, 0x6ecbc0u);
    }
    c->eip = 0x9c89d0u; recomp_jump(c, 0x9c89d5u); return;
}
__attribute__((noinline)) void fn_009c89d5(X86 *RECOMP_CTX c) {
    wr32(0xae752cu, (uint32_t)(c->r[0]));  /* 009c89d5 MOV dword ptr [0xae752c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c89da RET */
}
__attribute__((noinline)) void fn_009c89e0(X86 *RECOMP_CTX c) {
    {   /* 009c89e0 CALL 0x6ed070 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c89e5u);
        recomp_call(c, 0x6ed070u);
    }
    c->eip = 0x9c89e0u; recomp_jump(c, 0x9c89e5u); return;
}
__attribute__((noinline)) void fn_009c89e5(X86 *RECOMP_CTX c) {
    wr32(0xae7500u, (uint32_t)(c->r[0]));  /* 009c89e5 MOV dword ptr [0xae7500],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c89ea RET */
}
__attribute__((noinline)) void fn_009c89f0(X86 *RECOMP_CTX c) {
    {   /* 009c89f0 CALL 0x6ed3d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c89f5u);
        recomp_call(c, 0x6ed3d0u);
    }
    c->eip = 0x9c89f0u; recomp_jump(c, 0x9c89f5u); return;
}
__attribute__((noinline)) void fn_009c89f5(X86 *RECOMP_CTX c) {
    wr32(0xae753cu, (uint32_t)(c->r[0]));  /* 009c89f5 MOV dword ptr [0xae753c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c89fa RET */
}
__attribute__((noinline)) void fn_009c8a00(X86 *RECOMP_CTX c) {
    {   /* 009c8a00 CALL 0x6ee190 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8a05u);
        recomp_call(c, 0x6ee190u);
    }
    c->eip = 0x9c8a00u; recomp_jump(c, 0x9c8a05u); return;
}
__attribute__((noinline)) void fn_009c8a05(X86 *RECOMP_CTX c) {
    wr32(0xae74f8u, (uint32_t)(c->r[0]));  /* 009c8a05 MOV dword ptr [0xae74f8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8a0a RET */
}
__attribute__((noinline)) void fn_009c8a10(X86 *RECOMP_CTX c) {
    {   /* 009c8a10 CALL 0x6eea30 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8a15u);
        recomp_call(c, 0x6eea30u);
    }
    c->eip = 0x9c8a10u; recomp_jump(c, 0x9c8a15u); return;
}
__attribute__((noinline)) void fn_009c8a15(X86 *RECOMP_CTX c) {
    wr32(0xae7514u, (uint32_t)(c->r[0]));  /* 009c8a15 MOV dword ptr [0xae7514],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8a1a RET */
}
__attribute__((noinline)) void fn_009c8a20(X86 *RECOMP_CTX c) {
    {   /* 009c8a20 CALL 0x6ef120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8a25u);
        recomp_call(c, 0x6ef120u);
    }
    c->eip = 0x9c8a20u; recomp_jump(c, 0x9c8a25u); return;
}
__attribute__((noinline)) void fn_009c8a25(X86 *RECOMP_CTX c) {
    wr32(0xae7524u, (uint32_t)(c->r[0]));  /* 009c8a25 MOV dword ptr [0xae7524],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8a2a RET */
}
__attribute__((noinline)) void fn_009c8a30(X86 *RECOMP_CTX c) {
    {   /* 009c8a30 CALL 0x6ef4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8a35u);
        recomp_call(c, 0x6ef4d0u);
    }
    c->eip = 0x9c8a30u; recomp_jump(c, 0x9c8a35u); return;
}
__attribute__((noinline)) void fn_009c8a35(X86 *RECOMP_CTX c) {
    wr32(0xae7520u, (uint32_t)(c->r[0]));  /* 009c8a35 MOV dword ptr [0xae7520],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8a3a RET */
}
__attribute__((noinline)) void fn_009c8a40(X86 *RECOMP_CTX c) {
    {   /* 009c8a40 CALL 0x6ef890 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8a45u);
        recomp_call(c, 0x6ef890u);
    }
    c->eip = 0x9c8a40u; recomp_jump(c, 0x9c8a45u); return;
}
__attribute__((noinline)) void fn_009c8a45(X86 *RECOMP_CTX c) {
    wr32(0xae7528u, (uint32_t)(c->r[0]));  /* 009c8a45 MOV dword ptr [0xae7528],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8a4a RET */
}
__attribute__((noinline)) void fn_009c8a50(X86 *RECOMP_CTX c) {
    {   /* 009c8a50 CALL 0x6efc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8a55u);
        recomp_call(c, 0x6efc70u);
    }
    c->eip = 0x9c8a50u; recomp_jump(c, 0x9c8a55u); return;
}
__attribute__((noinline)) void fn_009c8a55(X86 *RECOMP_CTX c) {
    wr32(0xae751cu, (uint32_t)(c->r[0]));  /* 009c8a55 MOV dword ptr [0xae751c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8a5a RET */
}
__attribute__((noinline)) void fn_009c8a60(X86 *RECOMP_CTX c) {
    {   /* 009c8a60 CALL 0x6f0120 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8a65u);
        recomp_call(c, 0x6f0120u);
    }
    c->eip = 0x9c8a60u; recomp_jump(c, 0x9c8a65u); return;
}
__attribute__((noinline)) void fn_009c8a65(X86 *RECOMP_CTX c) {
    wr32(0xae7508u, (uint32_t)(c->r[0]));  /* 009c8a65 MOV dword ptr [0xae7508],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8a6a RET */
}
__attribute__((noinline)) void fn_009c8a70(X86 *RECOMP_CTX c) {
    {   /* 009c8a70 CALL 0x6f04a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8a75u);
        recomp_call(c, 0x6f04a0u);
    }
    c->eip = 0x9c8a70u; recomp_jump(c, 0x9c8a75u); return;
}
__attribute__((noinline)) void fn_009c8a75(X86 *RECOMP_CTX c) {
    wr32(0xae7530u, (uint32_t)(c->r[0]));  /* 009c8a75 MOV dword ptr [0xae7530],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8a7a RET */
}
__attribute__((noinline)) void fn_009c8a80(X86 *RECOMP_CTX c) {
    c->r[1] = 0xae7538u;  /* 009c8a80 MOV ECX,0xae7538 */
    c->eip = 0x9c8a85u; recomp_jump(c, 0x6f0c20u); return;  /* 009c8a85 JMP 0x6f0c20 */
}
__attribute__((noinline)) void fn_009c8a90(X86 *RECOMP_CTX c) {
    {   /* 009c8a90 CALL 0x6e8fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8a95u);
        recomp_call(c, 0x6e8fc0u);
    }
    c->eip = 0x9c8a90u; recomp_jump(c, 0x9c8a95u); return;
}
__attribute__((noinline)) void fn_009c8a95(X86 *RECOMP_CTX c) {
    wr32(0xae756cu, (uint32_t)(c->r[0]));  /* 009c8a95 MOV dword ptr [0xae756c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8a9a RET */
}
__attribute__((noinline)) void fn_009c8aa0(X86 *RECOMP_CTX c) {
    {   /* 009c8aa0 CALL 0x6e9580 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8aa5u);
        recomp_call(c, 0x6e9580u);
    }
    c->eip = 0x9c8aa0u; recomp_jump(c, 0x9c8aa5u); return;
}
__attribute__((noinline)) void fn_009c8aa5(X86 *RECOMP_CTX c) {
    wr32(0xae7550u, (uint32_t)(c->r[0]));  /* 009c8aa5 MOV dword ptr [0xae7550],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8aaa RET */
}
__attribute__((noinline)) void fn_009c8ab0(X86 *RECOMP_CTX c) {
    {   /* 009c8ab0 CALL 0x6e9c50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8ab5u);
        recomp_call(c, 0x6e9c50u);
    }
    c->eip = 0x9c8ab0u; recomp_jump(c, 0x9c8ab5u); return;
}
__attribute__((noinline)) void fn_009c8ab5(X86 *RECOMP_CTX c) {
    wr32(0xae7568u, (uint32_t)(c->r[0]));  /* 009c8ab5 MOV dword ptr [0xae7568],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8aba RET */
}
__attribute__((noinline)) void fn_009c8ac0(X86 *RECOMP_CTX c) {
    {   /* 009c8ac0 CALL 0x6ea820 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8ac5u);
        recomp_call(c, 0x6ea820u);
    }
    c->eip = 0x9c8ac0u; recomp_jump(c, 0x9c8ac5u); return;
}
__attribute__((noinline)) void fn_009c8ac5(X86 *RECOMP_CTX c) {
    wr32(0xae7590u, (uint32_t)(c->r[0]));  /* 009c8ac5 MOV dword ptr [0xae7590],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8aca RET */
}
__attribute__((noinline)) void fn_009c8ad0(X86 *RECOMP_CTX c) {
    {   /* 009c8ad0 CALL 0x6eae50 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8ad5u);
        recomp_call(c, 0x6eae50u);
    }
    c->eip = 0x9c8ad0u; recomp_jump(c, 0x9c8ad5u); return;
}
__attribute__((noinline)) void fn_009c8ad5(X86 *RECOMP_CTX c) {
    wr32(0xae7574u, (uint32_t)(c->r[0]));  /* 009c8ad5 MOV dword ptr [0xae7574],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8ada RET */
}
__attribute__((noinline)) void fn_009c8ae0(X86 *RECOMP_CTX c) {
    {   /* 009c8ae0 CALL 0x6eb3f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8ae5u);
        recomp_call(c, 0x6eb3f0u);
    }
    c->eip = 0x9c8ae0u; recomp_jump(c, 0x9c8ae5u); return;
}
__attribute__((noinline)) void fn_009c8ae5(X86 *RECOMP_CTX c) {
    wr32(0xae754cu, (uint32_t)(c->r[0]));  /* 009c8ae5 MOV dword ptr [0xae754c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8aea RET */
}
__attribute__((noinline)) void fn_009c8af0(X86 *RECOMP_CTX c) {
    {   /* 009c8af0 CALL 0x6eb790 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8af5u);
        recomp_call(c, 0x6eb790u);
    }
    c->eip = 0x9c8af0u; recomp_jump(c, 0x9c8af5u); return;
}
__attribute__((noinline)) void fn_009c8af5(X86 *RECOMP_CTX c) {
    wr32(0xae759cu, (uint32_t)(c->r[0]));  /* 009c8af5 MOV dword ptr [0xae759c],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 009c8afa RET */
}
__attribute__((noinline)) void fn_009c8b00(X86 *RECOMP_CTX c) {
    {   /* 009c8b00 CALL 0x6ebc20 */
        c->r[4] -= 4; wr32(c->r[4], 0x9c8b05u);
        recomp_call(c, 0x6ebc20u);
    }
    c->eip = 0x9c8b00u; recomp_jump(c, 0x9c8b05u); return;
}
bool unit_009c4335(X86* c, uint32_t va) {
    switch (va) {
    case 0x9c4335: fn_009c4335(c); return true;
    case 0x9c4340: fn_009c4340(c); return true;
    case 0x9c4345: fn_009c4345(c); return true;
    case 0x9c4350: fn_009c4350(c); return true;
    case 0x9c4355: fn_009c4355(c); return true;
    case 0x9c4360: fn_009c4360(c); return true;
    case 0x9c4365: fn_009c4365(c); return true;
    case 0x9c4370: fn_009c4370(c); return true;
    case 0x9c4375: fn_009c4375(c); return true;
    case 0x9c4380: fn_009c4380(c); return true;
    case 0x9c4385: fn_009c4385(c); return true;
    case 0x9c4390: fn_009c4390(c); return true;
    case 0x9c4395: fn_009c4395(c); return true;
    case 0x9c43a0: fn_009c43a0(c); return true;
    case 0x9c43a5: fn_009c43a5(c); return true;
    case 0x9c43b0: fn_009c43b0(c); return true;
    case 0x9c43b5: fn_009c43b5(c); return true;
    case 0x9c43c0: fn_009c43c0(c); return true;
    case 0x9c43c5: fn_009c43c5(c); return true;
    case 0x9c43d0: fn_009c43d0(c); return true;
    case 0x9c43d5: fn_009c43d5(c); return true;
    case 0x9c43e0: fn_009c43e0(c); return true;
    case 0x9c43e5: fn_009c43e5(c); return true;
    case 0x9c43f0: fn_009c43f0(c); return true;
    case 0x9c43f5: fn_009c43f5(c); return true;
    case 0x9c4400: fn_009c4400(c); return true;
    case 0x9c4410: fn_009c4410(c); return true;
    case 0x9c441f: fn_009c441f(c); return true;
    case 0x9c4430: fn_009c4430(c); return true;
    case 0x9c4435: fn_009c4435(c); return true;
    case 0x9c4440: fn_009c4440(c); return true;
    case 0x9c4445: fn_009c4445(c); return true;
    case 0x9c4450: fn_009c4450(c); return true;
    case 0x9c4455: fn_009c4455(c); return true;
    case 0x9c4460: fn_009c4460(c); return true;
    case 0x9c4465: fn_009c4465(c); return true;
    case 0x9c4470: fn_009c4470(c); return true;
    case 0x9c4475: fn_009c4475(c); return true;
    case 0x9c4480: fn_009c4480(c); return true;
    case 0x9c4485: fn_009c4485(c); return true;
    case 0x9c4490: fn_009c4490(c); return true;
    case 0x9c4495: fn_009c4495(c); return true;
    case 0x9c44a0: fn_009c44a0(c); return true;
    case 0x9c44a5: fn_009c44a5(c); return true;
    case 0x9c44b0: fn_009c44b0(c); return true;
    case 0x9c44b5: fn_009c44b5(c); return true;
    case 0x9c44c0: fn_009c44c0(c); return true;
    case 0x9c44c5: fn_009c44c5(c); return true;
    case 0x9c44d0: fn_009c44d0(c); return true;
    case 0x9c44d5: fn_009c44d5(c); return true;
    case 0x9c44e0: fn_009c44e0(c); return true;
    case 0x9c44e5: fn_009c44e5(c); return true;
    case 0x9c44f0: fn_009c44f0(c); return true;
    case 0x9c44f5: fn_009c44f5(c); return true;
    case 0x9c4500: fn_009c4500(c); return true;
    case 0x9c4505: fn_009c4505(c); return true;
    case 0x9c4510: fn_009c4510(c); return true;
    case 0x9c4515: fn_009c4515(c); return true;
    case 0x9c4520: fn_009c4520(c); return true;
    case 0x9c4525: fn_009c4525(c); return true;
    case 0x9c4530: fn_009c4530(c); return true;
    case 0x9c4535: fn_009c4535(c); return true;
    case 0x9c4540: fn_009c4540(c); return true;
    case 0x9c4545: fn_009c4545(c); return true;
    case 0x9c4550: fn_009c4550(c); return true;
    case 0x9c4555: fn_009c4555(c); return true;
    case 0x9c4560: fn_009c4560(c); return true;
    case 0x9c4565: fn_009c4565(c); return true;
    case 0x9c4570: fn_009c4570(c); return true;
    case 0x9c4575: fn_009c4575(c); return true;
    case 0x9c4580: fn_009c4580(c); return true;
    case 0x9c4590: fn_009c4590(c); return true;
    case 0x9c459f: fn_009c459f(c); return true;
    case 0x9c45b0: fn_009c45b0(c); return true;
    case 0x9c45b5: fn_009c45b5(c); return true;
    case 0x9c45c0: fn_009c45c0(c); return true;
    case 0x9c45c5: fn_009c45c5(c); return true;
    case 0x9c45d0: fn_009c45d0(c); return true;
    case 0x9c45d5: fn_009c45d5(c); return true;
    case 0x9c45e0: fn_009c45e0(c); return true;
    case 0x9c45e5: fn_009c45e5(c); return true;
    case 0x9c45f0: fn_009c45f0(c); return true;
    case 0x9c45f5: fn_009c45f5(c); return true;
    case 0x9c4600: fn_009c4600(c); return true;
    case 0x9c4605: fn_009c4605(c); return true;
    case 0x9c4610: fn_009c4610(c); return true;
    case 0x9c4615: fn_009c4615(c); return true;
    case 0x9c4620: fn_009c4620(c); return true;
    case 0x9c4625: fn_009c4625(c); return true;
    case 0x9c4630: fn_009c4630(c); return true;
    case 0x9c4635: fn_009c4635(c); return true;
    case 0x9c4640: fn_009c4640(c); return true;
    case 0x9c4645: fn_009c4645(c); return true;
    case 0x9c4650: fn_009c4650(c); return true;
    case 0x9c4655: fn_009c4655(c); return true;
    case 0x9c4660: fn_009c4660(c); return true;
    case 0x9c4665: fn_009c4665(c); return true;
    case 0x9c4670: fn_009c4670(c); return true;
    case 0x9c4675: fn_009c4675(c); return true;
    case 0x9c4680: fn_009c4680(c); return true;
    case 0x9c4685: fn_009c4685(c); return true;
    case 0x9c4690: fn_009c4690(c); return true;
    case 0x9c4695: fn_009c4695(c); return true;
    case 0x9c46a0: fn_009c46a0(c); return true;
    case 0x9c46a5: fn_009c46a5(c); return true;
    case 0x9c46b0: fn_009c46b0(c); return true;
    case 0x9c46b5: fn_009c46b5(c); return true;
    case 0x9c46c0: fn_009c46c0(c); return true;
    case 0x9c46c5: fn_009c46c5(c); return true;
    case 0x9c46d0: fn_009c46d0(c); return true;
    case 0x9c46d5: fn_009c46d5(c); return true;
    case 0x9c46e0: fn_009c46e0(c); return true;
    case 0x9c46e5: fn_009c46e5(c); return true;
    case 0x9c46f0: fn_009c46f0(c); return true;
    case 0x9c46f5: fn_009c46f5(c); return true;
    case 0x9c4700: fn_009c4700(c); return true;
    case 0x9c4710: fn_009c4710(c); return true;
    case 0x9c471f: fn_009c471f(c); return true;
    case 0x9c4730: fn_009c4730(c); return true;
    case 0x9c4735: fn_009c4735(c); return true;
    case 0x9c4740: fn_009c4740(c); return true;
    case 0x9c4745: fn_009c4745(c); return true;
    case 0x9c4750: fn_009c4750(c); return true;
    case 0x9c4755: fn_009c4755(c); return true;
    case 0x9c4760: fn_009c4760(c); return true;
    case 0x9c4765: fn_009c4765(c); return true;
    case 0x9c4770: fn_009c4770(c); return true;
    case 0x9c4775: fn_009c4775(c); return true;
    case 0x9c4780: fn_009c4780(c); return true;
    case 0x9c4785: fn_009c4785(c); return true;
    case 0x9c4790: fn_009c4790(c); return true;
    case 0x9c4795: fn_009c4795(c); return true;
    case 0x9c47a0: fn_009c47a0(c); return true;
    case 0x9c47a5: fn_009c47a5(c); return true;
    case 0x9c47b0: fn_009c47b0(c); return true;
    case 0x9c47b5: fn_009c47b5(c); return true;
    case 0x9c47c0: fn_009c47c0(c); return true;
    case 0x9c47c5: fn_009c47c5(c); return true;
    case 0x9c47d0: fn_009c47d0(c); return true;
    case 0x9c47d5: fn_009c47d5(c); return true;
    case 0x9c47e0: fn_009c47e0(c); return true;
    case 0x9c47e5: fn_009c47e5(c); return true;
    case 0x9c47f0: fn_009c47f0(c); return true;
    case 0x9c47f5: fn_009c47f5(c); return true;
    case 0x9c4800: fn_009c4800(c); return true;
    case 0x9c4805: fn_009c4805(c); return true;
    case 0x9c4810: fn_009c4810(c); return true;
    case 0x9c4815: fn_009c4815(c); return true;
    case 0x9c4820: fn_009c4820(c); return true;
    case 0x9c4825: fn_009c4825(c); return true;
    case 0x9c4830: fn_009c4830(c); return true;
    case 0x9c4835: fn_009c4835(c); return true;
    case 0x9c4840: fn_009c4840(c); return true;
    case 0x9c4845: fn_009c4845(c); return true;
    case 0x9c4850: fn_009c4850(c); return true;
    case 0x9c4855: fn_009c4855(c); return true;
    case 0x9c4860: fn_009c4860(c); return true;
    case 0x9c4865: fn_009c4865(c); return true;
    case 0x9c4870: fn_009c4870(c); return true;
    case 0x9c4875: fn_009c4875(c); return true;
    case 0x9c4880: fn_009c4880(c); return true;
    case 0x9c4890: fn_009c4890(c); return true;
    case 0x9c4895: fn_009c4895(c); return true;
    case 0x9c48a0: fn_009c48a0(c); return true;
    case 0x9c48a5: fn_009c48a5(c); return true;
    case 0x9c48b0: fn_009c48b0(c); return true;
    case 0x9c48b5: fn_009c48b5(c); return true;
    case 0x9c48c0: fn_009c48c0(c); return true;
    case 0x9c48c5: fn_009c48c5(c); return true;
    case 0x9c48d0: fn_009c48d0(c); return true;
    case 0x9c48d5: fn_009c48d5(c); return true;
    case 0x9c48e0: fn_009c48e0(c); return true;
    case 0x9c48e5: fn_009c48e5(c); return true;
    case 0x9c48f0: fn_009c48f0(c); return true;
    case 0x9c48f5: fn_009c48f5(c); return true;
    case 0x9c4900: fn_009c4900(c); return true;
    case 0x9c4905: fn_009c4905(c); return true;
    case 0x9c4910: fn_009c4910(c); return true;
    case 0x9c4915: fn_009c4915(c); return true;
    case 0x9c4920: fn_009c4920(c); return true;
    case 0x9c4925: fn_009c4925(c); return true;
    case 0x9c4930: fn_009c4930(c); return true;
    case 0x9c4935: fn_009c4935(c); return true;
    case 0x9c4940: fn_009c4940(c); return true;
    case 0x9c4945: fn_009c4945(c); return true;
    case 0x9c4950: fn_009c4950(c); return true;
    case 0x9c4955: fn_009c4955(c); return true;
    case 0x9c4960: fn_009c4960(c); return true;
    case 0x9c4965: fn_009c4965(c); return true;
    case 0x9c4970: fn_009c4970(c); return true;
    case 0x9c4975: fn_009c4975(c); return true;
    case 0x9c4980: fn_009c4980(c); return true;
    case 0x9c4985: fn_009c4985(c); return true;
    case 0x9c4990: fn_009c4990(c); return true;
    case 0x9c4995: fn_009c4995(c); return true;
    case 0x9c49a0: fn_009c49a0(c); return true;
    case 0x9c49a5: fn_009c49a5(c); return true;
    case 0x9c49b0: fn_009c49b0(c); return true;
    case 0x9c49b5: fn_009c49b5(c); return true;
    case 0x9c49c0: fn_009c49c0(c); return true;
    case 0x9c49c5: fn_009c49c5(c); return true;
    case 0x9c49d0: fn_009c49d0(c); return true;
    case 0x9c49d5: fn_009c49d5(c); return true;
    case 0x9c49e0: fn_009c49e0(c); return true;
    case 0x9c49f0: fn_009c49f0(c); return true;
    case 0x9c49f5: fn_009c49f5(c); return true;
    case 0x9c4a00: fn_009c4a00(c); return true;
    case 0x9c4a05: fn_009c4a05(c); return true;
    case 0x9c4a10: fn_009c4a10(c); return true;
    case 0x9c4a15: fn_009c4a15(c); return true;
    case 0x9c4a20: fn_009c4a20(c); return true;
    case 0x9c4a25: fn_009c4a25(c); return true;
    case 0x9c4a30: fn_009c4a30(c); return true;
    case 0x9c4a35: fn_009c4a35(c); return true;
    case 0x9c4a40: fn_009c4a40(c); return true;
    case 0x9c4a45: fn_009c4a45(c); return true;
    case 0x9c4a50: fn_009c4a50(c); return true;
    case 0x9c4a55: fn_009c4a55(c); return true;
    case 0x9c4a60: fn_009c4a60(c); return true;
    case 0x9c4a65: fn_009c4a65(c); return true;
    case 0x9c4a70: fn_009c4a70(c); return true;
    case 0x9c4a75: fn_009c4a75(c); return true;
    case 0x9c4a80: fn_009c4a80(c); return true;
    case 0x9c4a85: fn_009c4a85(c); return true;
    case 0x9c4a90: fn_009c4a90(c); return true;
    case 0x9c4a95: fn_009c4a95(c); return true;
    case 0x9c4aa0: fn_009c4aa0(c); return true;
    case 0x9c4aa5: fn_009c4aa5(c); return true;
    case 0x9c4ab0: fn_009c4ab0(c); return true;
    case 0x9c4ab5: fn_009c4ab5(c); return true;
    case 0x9c4ac0: fn_009c4ac0(c); return true;
    case 0x9c4ac5: fn_009c4ac5(c); return true;
    case 0x9c4ad0: fn_009c4ad0(c); return true;
    case 0x9c4ad5: fn_009c4ad5(c); return true;
    case 0x9c4ae0: fn_009c4ae0(c); return true;
    case 0x9c4ae5: fn_009c4ae5(c); return true;
    case 0x9c4af0: fn_009c4af0(c); return true;
    case 0x9c4af5: fn_009c4af5(c); return true;
    case 0x9c4b00: fn_009c4b00(c); return true;
    case 0x9c4b05: fn_009c4b05(c); return true;
    case 0x9c4b10: fn_009c4b10(c); return true;
    case 0x9c4b15: fn_009c4b15(c); return true;
    case 0x9c4b20: fn_009c4b20(c); return true;
    case 0x9c4b25: fn_009c4b25(c); return true;
    case 0x9c4b30: fn_009c4b30(c); return true;
    case 0x9c4b35: fn_009c4b35(c); return true;
    case 0x9c4b40: fn_009c4b40(c); return true;
    case 0x9c4b50: fn_009c4b50(c); return true;
    case 0x9c4b55: fn_009c4b55(c); return true;
    case 0x9c4b60: fn_009c4b60(c); return true;
    case 0x9c4b65: fn_009c4b65(c); return true;
    case 0x9c4b70: fn_009c4b70(c); return true;
    case 0x9c4b75: fn_009c4b75(c); return true;
    case 0x9c4b80: fn_009c4b80(c); return true;
    case 0x9c4b85: fn_009c4b85(c); return true;
    case 0x9c4b90: fn_009c4b90(c); return true;
    case 0x9c4b95: fn_009c4b95(c); return true;
    case 0x9c4ba0: fn_009c4ba0(c); return true;
    case 0x9c4ba5: fn_009c4ba5(c); return true;
    case 0x9c4bb0: fn_009c4bb0(c); return true;
    case 0x9c4bb5: fn_009c4bb5(c); return true;
    case 0x9c4bc0: fn_009c4bc0(c); return true;
    case 0x9c4bc5: fn_009c4bc5(c); return true;
    case 0x9c4bd0: fn_009c4bd0(c); return true;
    case 0x9c4bd5: fn_009c4bd5(c); return true;
    case 0x9c4be0: fn_009c4be0(c); return true;
    case 0x9c4be5: fn_009c4be5(c); return true;
    case 0x9c4bf0: fn_009c4bf0(c); return true;
    case 0x9c4bf5: fn_009c4bf5(c); return true;
    case 0x9c4c00: fn_009c4c00(c); return true;
    case 0x9c4c05: fn_009c4c05(c); return true;
    case 0x9c4c10: fn_009c4c10(c); return true;
    case 0x9c4c15: fn_009c4c15(c); return true;
    case 0x9c4c20: fn_009c4c20(c); return true;
    case 0x9c4c25: fn_009c4c25(c); return true;
    case 0x9c4c30: fn_009c4c30(c); return true;
    case 0x9c4c35: fn_009c4c35(c); return true;
    case 0x9c4c40: fn_009c4c40(c); return true;
    case 0x9c4c45: fn_009c4c45(c); return true;
    case 0x9c4c50: fn_009c4c50(c); return true;
    case 0x9c4c55: fn_009c4c55(c); return true;
    case 0x9c4c60: fn_009c4c60(c); return true;
    case 0x9c4c65: fn_009c4c65(c); return true;
    case 0x9c4c70: fn_009c4c70(c); return true;
    case 0x9c4c75: fn_009c4c75(c); return true;
    case 0x9c4c80: fn_009c4c80(c); return true;
    case 0x9c4c85: fn_009c4c85(c); return true;
    case 0x9c4c90: fn_009c4c90(c); return true;
    case 0x9c4c95: fn_009c4c95(c); return true;
    case 0x9c4ca0: fn_009c4ca0(c); return true;
    case 0x9c4cb0: fn_009c4cb0(c); return true;
    case 0x9c4cc0: fn_009c4cc0(c); return true;
    case 0x9c4cc5: fn_009c4cc5(c); return true;
    case 0x9c4cd0: fn_009c4cd0(c); return true;
    case 0x9c4cd5: fn_009c4cd5(c); return true;
    case 0x9c4ce0: fn_009c4ce0(c); return true;
    case 0x9c4ce5: fn_009c4ce5(c); return true;
    case 0x9c4cf0: fn_009c4cf0(c); return true;
    case 0x9c4cf5: fn_009c4cf5(c); return true;
    case 0x9c4d00: fn_009c4d00(c); return true;
    case 0x9c4d05: fn_009c4d05(c); return true;
    case 0x9c4d10: fn_009c4d10(c); return true;
    case 0x9c4d15: fn_009c4d15(c); return true;
    case 0x9c4d20: fn_009c4d20(c); return true;
    case 0x9c4d25: fn_009c4d25(c); return true;
    case 0x9c4d30: fn_009c4d30(c); return true;
    case 0x9c4d35: fn_009c4d35(c); return true;
    case 0x9c4d40: fn_009c4d40(c); return true;
    case 0x9c4d45: fn_009c4d45(c); return true;
    case 0x9c4d50: fn_009c4d50(c); return true;
    case 0x9c4d55: fn_009c4d55(c); return true;
    case 0x9c4d60: fn_009c4d60(c); return true;
    case 0x9c4d65: fn_009c4d65(c); return true;
    case 0x9c4d70: fn_009c4d70(c); return true;
    case 0x9c4d75: fn_009c4d75(c); return true;
    case 0x9c4d80: fn_009c4d80(c); return true;
    case 0x9c4d85: fn_009c4d85(c); return true;
    case 0x9c4d90: fn_009c4d90(c); return true;
    case 0x9c4d95: fn_009c4d95(c); return true;
    case 0x9c4da0: fn_009c4da0(c); return true;
    case 0x9c4da5: fn_009c4da5(c); return true;
    case 0x9c4db0: fn_009c4db0(c); return true;
    case 0x9c4db5: fn_009c4db5(c); return true;
    case 0x9c4dc0: fn_009c4dc0(c); return true;
    case 0x9c4dc5: fn_009c4dc5(c); return true;
    case 0x9c4dd0: fn_009c4dd0(c); return true;
    case 0x9c4dd5: fn_009c4dd5(c); return true;
    case 0x9c4de0: fn_009c4de0(c); return true;
    case 0x9c4de5: fn_009c4de5(c); return true;
    case 0x9c4df0: fn_009c4df0(c); return true;
    case 0x9c4df5: fn_009c4df5(c); return true;
    case 0x9c4e00: fn_009c4e00(c); return true;
    case 0x9c4e05: fn_009c4e05(c); return true;
    case 0x9c4e10: fn_009c4e10(c); return true;
    case 0x9c4e20: fn_009c4e20(c); return true;
    case 0x9c4e34: fn_009c4e34(c); return true;
    case 0x9c4e40: fn_009c4e40(c); return true;
    case 0x9c4e45: fn_009c4e45(c); return true;
    case 0x9c4e50: fn_009c4e50(c); return true;
    case 0x9c4e55: fn_009c4e55(c); return true;
    case 0x9c4e60: fn_009c4e60(c); return true;
    case 0x9c4e65: fn_009c4e65(c); return true;
    case 0x9c4e70: fn_009c4e70(c); return true;
    case 0x9c4e75: fn_009c4e75(c); return true;
    case 0x9c4e80: fn_009c4e80(c); return true;
    case 0x9c4e85: fn_009c4e85(c); return true;
    case 0x9c4e90: fn_009c4e90(c); return true;
    case 0x9c4e95: fn_009c4e95(c); return true;
    case 0x9c4ea0: fn_009c4ea0(c); return true;
    case 0x9c4ea5: fn_009c4ea5(c); return true;
    case 0x9c4eb0: fn_009c4eb0(c); return true;
    case 0x9c4eb5: fn_009c4eb5(c); return true;
    case 0x9c4ec0: fn_009c4ec0(c); return true;
    case 0x9c4ec5: fn_009c4ec5(c); return true;
    case 0x9c4ed0: fn_009c4ed0(c); return true;
    case 0x9c4ed5: fn_009c4ed5(c); return true;
    case 0x9c4ee0: fn_009c4ee0(c); return true;
    case 0x9c4ee5: fn_009c4ee5(c); return true;
    case 0x9c4ef0: fn_009c4ef0(c); return true;
    case 0x9c4ef5: fn_009c4ef5(c); return true;
    case 0x9c4f00: fn_009c4f00(c); return true;
    case 0x9c4f05: fn_009c4f05(c); return true;
    case 0x9c4f10: fn_009c4f10(c); return true;
    case 0x9c4f15: fn_009c4f15(c); return true;
    case 0x9c4f20: fn_009c4f20(c); return true;
    case 0x9c4f25: fn_009c4f25(c); return true;
    case 0x9c4f30: fn_009c4f30(c); return true;
    case 0x9c4f35: fn_009c4f35(c); return true;
    case 0x9c4f40: fn_009c4f40(c); return true;
    case 0x9c4f45: fn_009c4f45(c); return true;
    case 0x9c4f50: fn_009c4f50(c); return true;
    case 0x9c4f55: fn_009c4f55(c); return true;
    case 0x9c4f60: fn_009c4f60(c); return true;
    case 0x9c4f65: fn_009c4f65(c); return true;
    case 0x9c4f70: fn_009c4f70(c); return true;
    case 0x9c4f75: fn_009c4f75(c); return true;
    case 0x9c4f80: fn_009c4f80(c); return true;
    case 0x9c4f85: fn_009c4f85(c); return true;
    case 0x9c4f90: fn_009c4f90(c); return true;
    case 0x9c4fa0: fn_009c4fa0(c); return true;
    case 0x9c4fb4: fn_009c4fb4(c); return true;
    case 0x9c4fc0: fn_009c4fc0(c); return true;
    case 0x9c4fc5: fn_009c4fc5(c); return true;
    case 0x9c4fd0: fn_009c4fd0(c); return true;
    case 0x9c4fd5: fn_009c4fd5(c); return true;
    case 0x9c4fe0: fn_009c4fe0(c); return true;
    case 0x9c4fe5: fn_009c4fe5(c); return true;
    case 0x9c4ff0: fn_009c4ff0(c); return true;
    case 0x9c4ff5: fn_009c4ff5(c); return true;
    case 0x9c5000: fn_009c5000(c); return true;
    case 0x9c5005: fn_009c5005(c); return true;
    case 0x9c5010: fn_009c5010(c); return true;
    case 0x9c5015: fn_009c5015(c); return true;
    case 0x9c5020: fn_009c5020(c); return true;
    case 0x9c5025: fn_009c5025(c); return true;
    case 0x9c5030: fn_009c5030(c); return true;
    case 0x9c5035: fn_009c5035(c); return true;
    case 0x9c5040: fn_009c5040(c); return true;
    case 0x9c5045: fn_009c5045(c); return true;
    case 0x9c5050: fn_009c5050(c); return true;
    case 0x9c5055: fn_009c5055(c); return true;
    case 0x9c5060: fn_009c5060(c); return true;
    case 0x9c5065: fn_009c5065(c); return true;
    case 0x9c5070: fn_009c5070(c); return true;
    case 0x9c5075: fn_009c5075(c); return true;
    case 0x9c5080: fn_009c5080(c); return true;
    case 0x9c5085: fn_009c5085(c); return true;
    case 0x9c5090: fn_009c5090(c); return true;
    case 0x9c5095: fn_009c5095(c); return true;
    case 0x9c50a0: fn_009c50a0(c); return true;
    case 0x9c50a5: fn_009c50a5(c); return true;
    case 0x9c50b0: fn_009c50b0(c); return true;
    case 0x9c50b5: fn_009c50b5(c); return true;
    case 0x9c50c0: fn_009c50c0(c); return true;
    case 0x9c50c5: fn_009c50c5(c); return true;
    case 0x9c50d0: fn_009c50d0(c); return true;
    case 0x9c50d5: fn_009c50d5(c); return true;
    case 0x9c50e0: fn_009c50e0(c); return true;
    case 0x9c50e5: fn_009c50e5(c); return true;
    case 0x9c50f0: fn_009c50f0(c); return true;
    case 0x9c50f5: fn_009c50f5(c); return true;
    case 0x9c5100: fn_009c5100(c); return true;
    case 0x9c5105: fn_009c5105(c); return true;
    case 0x9c5110: fn_009c5110(c); return true;
    case 0x9c5120: fn_009c5120(c); return true;
    case 0x9c5125: fn_009c5125(c); return true;
    case 0x9c5130: fn_009c5130(c); return true;
    case 0x9c5135: fn_009c5135(c); return true;
    case 0x9c5140: fn_009c5140(c); return true;
    case 0x9c5145: fn_009c5145(c); return true;
    case 0x9c5150: fn_009c5150(c); return true;
    case 0x9c5155: fn_009c5155(c); return true;
    case 0x9c5160: fn_009c5160(c); return true;
    case 0x9c5165: fn_009c5165(c); return true;
    case 0x9c5170: fn_009c5170(c); return true;
    case 0x9c5175: fn_009c5175(c); return true;
    case 0x9c5180: fn_009c5180(c); return true;
    case 0x9c5185: fn_009c5185(c); return true;
    case 0x9c5190: fn_009c5190(c); return true;
    case 0x9c5195: fn_009c5195(c); return true;
    case 0x9c51a0: fn_009c51a0(c); return true;
    case 0x9c51a5: fn_009c51a5(c); return true;
    case 0x9c51b0: fn_009c51b0(c); return true;
    case 0x9c51b5: fn_009c51b5(c); return true;
    case 0x9c51c0: fn_009c51c0(c); return true;
    case 0x9c51c5: fn_009c51c5(c); return true;
    case 0x9c51d0: fn_009c51d0(c); return true;
    case 0x9c51d5: fn_009c51d5(c); return true;
    case 0x9c51e0: fn_009c51e0(c); return true;
    case 0x9c51e5: fn_009c51e5(c); return true;
    case 0x9c51f0: fn_009c51f0(c); return true;
    case 0x9c51f5: fn_009c51f5(c); return true;
    case 0x9c5200: fn_009c5200(c); return true;
    case 0x9c5205: fn_009c5205(c); return true;
    case 0x9c5210: fn_009c5210(c); return true;
    case 0x9c5215: fn_009c5215(c); return true;
    case 0x9c5220: fn_009c5220(c); return true;
    case 0x9c5225: fn_009c5225(c); return true;
    case 0x9c5230: fn_009c5230(c); return true;
    case 0x9c5235: fn_009c5235(c); return true;
    case 0x9c5240: fn_009c5240(c); return true;
    case 0x9c5245: fn_009c5245(c); return true;
    case 0x9c5250: fn_009c5250(c); return true;
    case 0x9c5255: fn_009c5255(c); return true;
    case 0x9c5260: fn_009c5260(c); return true;
    case 0x9c5265: fn_009c5265(c); return true;
    case 0x9c5270: fn_009c5270(c); return true;
    case 0x9c5280: fn_009c5280(c); return true;
    case 0x9c5294: fn_009c5294(c); return true;
    case 0x9c52a0: fn_009c52a0(c); return true;
    case 0x9c52a5: fn_009c52a5(c); return true;
    case 0x9c52b0: fn_009c52b0(c); return true;
    case 0x9c52b5: fn_009c52b5(c); return true;
    case 0x9c52c0: fn_009c52c0(c); return true;
    case 0x9c52c5: fn_009c52c5(c); return true;
    case 0x9c52d0: fn_009c52d0(c); return true;
    case 0x9c52d5: fn_009c52d5(c); return true;
    case 0x9c52e0: fn_009c52e0(c); return true;
    case 0x9c52e5: fn_009c52e5(c); return true;
    case 0x9c52f0: fn_009c52f0(c); return true;
    case 0x9c52f5: fn_009c52f5(c); return true;
    case 0x9c5300: fn_009c5300(c); return true;
    case 0x9c5305: fn_009c5305(c); return true;
    case 0x9c5310: fn_009c5310(c); return true;
    case 0x9c5315: fn_009c5315(c); return true;
    case 0x9c5320: fn_009c5320(c); return true;
    case 0x9c5325: fn_009c5325(c); return true;
    case 0x9c5330: fn_009c5330(c); return true;
    case 0x9c5335: fn_009c5335(c); return true;
    case 0x9c5340: fn_009c5340(c); return true;
    case 0x9c5345: fn_009c5345(c); return true;
    case 0x9c5350: fn_009c5350(c); return true;
    case 0x9c5355: fn_009c5355(c); return true;
    case 0x9c5360: fn_009c5360(c); return true;
    case 0x9c5365: fn_009c5365(c); return true;
    case 0x9c5370: fn_009c5370(c); return true;
    case 0x9c5375: fn_009c5375(c); return true;
    case 0x9c5380: fn_009c5380(c); return true;
    case 0x9c5385: fn_009c5385(c); return true;
    case 0x9c5390: fn_009c5390(c); return true;
    case 0x9c5395: fn_009c5395(c); return true;
    case 0x9c53a0: fn_009c53a0(c); return true;
    case 0x9c53a5: fn_009c53a5(c); return true;
    case 0x9c53b0: fn_009c53b0(c); return true;
    case 0x9c53b5: fn_009c53b5(c); return true;
    case 0x9c53c0: fn_009c53c0(c); return true;
    case 0x9c53c5: fn_009c53c5(c); return true;
    case 0x9c53d0: fn_009c53d0(c); return true;
    case 0x9c53d5: fn_009c53d5(c); return true;
    case 0x9c53e0: fn_009c53e0(c); return true;
    case 0x9c53e5: fn_009c53e5(c); return true;
    case 0x9c53f0: fn_009c53f0(c); return true;
    case 0x9c5400: fn_009c5400(c); return true;
    case 0x9c5405: fn_009c5405(c); return true;
    case 0x9c5410: fn_009c5410(c); return true;
    case 0x9c5415: fn_009c5415(c); return true;
    case 0x9c5420: fn_009c5420(c); return true;
    case 0x9c5425: fn_009c5425(c); return true;
    case 0x9c5430: fn_009c5430(c); return true;
    case 0x9c5435: fn_009c5435(c); return true;
    case 0x9c5440: fn_009c5440(c); return true;
    case 0x9c5445: fn_009c5445(c); return true;
    case 0x9c5450: fn_009c5450(c); return true;
    case 0x9c5455: fn_009c5455(c); return true;
    case 0x9c5460: fn_009c5460(c); return true;
    case 0x9c5465: fn_009c5465(c); return true;
    case 0x9c5470: fn_009c5470(c); return true;
    case 0x9c5475: fn_009c5475(c); return true;
    case 0x9c5480: fn_009c5480(c); return true;
    case 0x9c5485: fn_009c5485(c); return true;
    case 0x9c5490: fn_009c5490(c); return true;
    case 0x9c5495: fn_009c5495(c); return true;
    case 0x9c54a0: fn_009c54a0(c); return true;
    case 0x9c54a5: fn_009c54a5(c); return true;
    case 0x9c54b0: fn_009c54b0(c); return true;
    case 0x9c54b5: fn_009c54b5(c); return true;
    case 0x9c54c0: fn_009c54c0(c); return true;
    case 0x9c54c5: fn_009c54c5(c); return true;
    case 0x9c54d0: fn_009c54d0(c); return true;
    case 0x9c54d5: fn_009c54d5(c); return true;
    case 0x9c54e0: fn_009c54e0(c); return true;
    case 0x9c54e5: fn_009c54e5(c); return true;
    case 0x9c54f0: fn_009c54f0(c); return true;
    case 0x9c54f5: fn_009c54f5(c); return true;
    case 0x9c5500: fn_009c5500(c); return true;
    case 0x9c5505: fn_009c5505(c); return true;
    case 0x9c5510: fn_009c5510(c); return true;
    case 0x9c5515: fn_009c5515(c); return true;
    case 0x9c5520: fn_009c5520(c); return true;
    case 0x9c5525: fn_009c5525(c); return true;
    case 0x9c5530: fn_009c5530(c); return true;
    case 0x9c5535: fn_009c5535(c); return true;
    case 0x9c5540: fn_009c5540(c); return true;
    case 0x9c5545: fn_009c5545(c); return true;
    case 0x9c5550: fn_009c5550(c); return true;
    case 0x9c5560: fn_009c5560(c); return true;
    case 0x9c5565: fn_009c5565(c); return true;
    case 0x9c5570: fn_009c5570(c); return true;
    case 0x9c5575: fn_009c5575(c); return true;
    case 0x9c5580: fn_009c5580(c); return true;
    case 0x9c5585: fn_009c5585(c); return true;
    case 0x9c5590: fn_009c5590(c); return true;
    case 0x9c5595: fn_009c5595(c); return true;
    case 0x9c55a0: fn_009c55a0(c); return true;
    case 0x9c55a5: fn_009c55a5(c); return true;
    case 0x9c55b0: fn_009c55b0(c); return true;
    case 0x9c55b5: fn_009c55b5(c); return true;
    case 0x9c55c0: fn_009c55c0(c); return true;
    case 0x9c55c5: fn_009c55c5(c); return true;
    case 0x9c55d0: fn_009c55d0(c); return true;
    case 0x9c55d5: fn_009c55d5(c); return true;
    case 0x9c55e0: fn_009c55e0(c); return true;
    case 0x9c55e5: fn_009c55e5(c); return true;
    case 0x9c55f0: fn_009c55f0(c); return true;
    case 0x9c55f5: fn_009c55f5(c); return true;
    case 0x9c5600: fn_009c5600(c); return true;
    case 0x9c5605: fn_009c5605(c); return true;
    case 0x9c5610: fn_009c5610(c); return true;
    case 0x9c5615: fn_009c5615(c); return true;
    case 0x9c5620: fn_009c5620(c); return true;
    case 0x9c5625: fn_009c5625(c); return true;
    case 0x9c5630: fn_009c5630(c); return true;
    case 0x9c5635: fn_009c5635(c); return true;
    case 0x9c5640: fn_009c5640(c); return true;
    case 0x9c5645: fn_009c5645(c); return true;
    case 0x9c5650: fn_009c5650(c); return true;
    case 0x9c5655: fn_009c5655(c); return true;
    case 0x9c5660: fn_009c5660(c); return true;
    case 0x9c5665: fn_009c5665(c); return true;
    case 0x9c5670: fn_009c5670(c); return true;
    case 0x9c5675: fn_009c5675(c); return true;
    case 0x9c5680: fn_009c5680(c); return true;
    case 0x9c5685: fn_009c5685(c); return true;
    case 0x9c5690: fn_009c5690(c); return true;
    case 0x9c5695: fn_009c5695(c); return true;
    case 0x9c56a0: fn_009c56a0(c); return true;
    case 0x9c56a5: fn_009c56a5(c); return true;
    case 0x9c56b0: fn_009c56b0(c); return true;
    case 0x9c56c0: fn_009c56c0(c); return true;
    case 0x9c56cf: fn_009c56cf(c); return true;
    case 0x9c56e0: fn_009c56e0(c); return true;
    case 0x9c56e5: fn_009c56e5(c); return true;
    case 0x9c56f0: fn_009c56f0(c); return true;
    case 0x9c56f5: fn_009c56f5(c); return true;
    case 0x9c5700: fn_009c5700(c); return true;
    case 0x9c5705: fn_009c5705(c); return true;
    case 0x9c5710: fn_009c5710(c); return true;
    case 0x9c5715: fn_009c5715(c); return true;
    case 0x9c5720: fn_009c5720(c); return true;
    case 0x9c5725: fn_009c5725(c); return true;
    case 0x9c5730: fn_009c5730(c); return true;
    case 0x9c5735: fn_009c5735(c); return true;
    case 0x9c5740: fn_009c5740(c); return true;
    case 0x9c5745: fn_009c5745(c); return true;
    case 0x9c5750: fn_009c5750(c); return true;
    case 0x9c5755: fn_009c5755(c); return true;
    case 0x9c5760: fn_009c5760(c); return true;
    case 0x9c5765: fn_009c5765(c); return true;
    case 0x9c5770: fn_009c5770(c); return true;
    case 0x9c5775: fn_009c5775(c); return true;
    case 0x9c5780: fn_009c5780(c); return true;
    case 0x9c5785: fn_009c5785(c); return true;
    case 0x9c5790: fn_009c5790(c); return true;
    case 0x9c5795: fn_009c5795(c); return true;
    case 0x9c57a0: fn_009c57a0(c); return true;
    case 0x9c57a5: fn_009c57a5(c); return true;
    case 0x9c57b0: fn_009c57b0(c); return true;
    case 0x9c57b5: fn_009c57b5(c); return true;
    case 0x9c57c0: fn_009c57c0(c); return true;
    case 0x9c57c5: fn_009c57c5(c); return true;
    case 0x9c57d0: fn_009c57d0(c); return true;
    case 0x9c57d5: fn_009c57d5(c); return true;
    case 0x9c57e0: fn_009c57e0(c); return true;
    case 0x9c57e5: fn_009c57e5(c); return true;
    case 0x9c57f0: fn_009c57f0(c); return true;
    case 0x9c57f5: fn_009c57f5(c); return true;
    case 0x9c5800: fn_009c5800(c); return true;
    case 0x9c5805: fn_009c5805(c); return true;
    case 0x9c5810: fn_009c5810(c); return true;
    case 0x9c5815: fn_009c5815(c); return true;
    case 0x9c5820: fn_009c5820(c); return true;
    case 0x9c5825: fn_009c5825(c); return true;
    case 0x9c5830: fn_009c5830(c); return true;
    case 0x9c5840: fn_009c5840(c); return true;
    case 0x9c5845: fn_009c5845(c); return true;
    case 0x9c5850: fn_009c5850(c); return true;
    case 0x9c5855: fn_009c5855(c); return true;
    case 0x9c5860: fn_009c5860(c); return true;
    case 0x9c5865: fn_009c5865(c); return true;
    case 0x9c5870: fn_009c5870(c); return true;
    case 0x9c5875: fn_009c5875(c); return true;
    case 0x9c5880: fn_009c5880(c); return true;
    case 0x9c5885: fn_009c5885(c); return true;
    case 0x9c5890: fn_009c5890(c); return true;
    case 0x9c5895: fn_009c5895(c); return true;
    case 0x9c58a0: fn_009c58a0(c); return true;
    case 0x9c58a5: fn_009c58a5(c); return true;
    case 0x9c58b0: fn_009c58b0(c); return true;
    case 0x9c58b5: fn_009c58b5(c); return true;
    case 0x9c58c0: fn_009c58c0(c); return true;
    case 0x9c58c5: fn_009c58c5(c); return true;
    case 0x9c58d0: fn_009c58d0(c); return true;
    case 0x9c58d5: fn_009c58d5(c); return true;
    case 0x9c58e0: fn_009c58e0(c); return true;
    case 0x9c58e5: fn_009c58e5(c); return true;
    case 0x9c58f0: fn_009c58f0(c); return true;
    case 0x9c58f5: fn_009c58f5(c); return true;
    case 0x9c5900: fn_009c5900(c); return true;
    case 0x9c5905: fn_009c5905(c); return true;
    case 0x9c5910: fn_009c5910(c); return true;
    case 0x9c5915: fn_009c5915(c); return true;
    case 0x9c5920: fn_009c5920(c); return true;
    case 0x9c5925: fn_009c5925(c); return true;
    case 0x9c5930: fn_009c5930(c); return true;
    case 0x9c5935: fn_009c5935(c); return true;
    case 0x9c5940: fn_009c5940(c); return true;
    case 0x9c5945: fn_009c5945(c); return true;
    case 0x9c5950: fn_009c5950(c); return true;
    case 0x9c5955: fn_009c5955(c); return true;
    case 0x9c5960: fn_009c5960(c); return true;
    case 0x9c5965: fn_009c5965(c); return true;
    case 0x9c5970: fn_009c5970(c); return true;
    case 0x9c5975: fn_009c5975(c); return true;
    case 0x9c5980: fn_009c5980(c); return true;
    case 0x9c5985: fn_009c5985(c); return true;
    case 0x9c5990: fn_009c5990(c); return true;
    case 0x9c59a0: fn_009c59a0(c); return true;
    case 0x9c59af: fn_009c59af(c); return true;
    case 0x9c59c0: fn_009c59c0(c); return true;
    case 0x9c59c5: fn_009c59c5(c); return true;
    case 0x9c59d0: fn_009c59d0(c); return true;
    case 0x9c59d5: fn_009c59d5(c); return true;
    case 0x9c59e0: fn_009c59e0(c); return true;
    case 0x9c59e5: fn_009c59e5(c); return true;
    case 0x9c59f0: fn_009c59f0(c); return true;
    case 0x9c59f5: fn_009c59f5(c); return true;
    case 0x9c5a00: fn_009c5a00(c); return true;
    case 0x9c5a05: fn_009c5a05(c); return true;
    case 0x9c5a10: fn_009c5a10(c); return true;
    case 0x9c5a15: fn_009c5a15(c); return true;
    case 0x9c5a20: fn_009c5a20(c); return true;
    case 0x9c5a25: fn_009c5a25(c); return true;
    case 0x9c5a30: fn_009c5a30(c); return true;
    case 0x9c5a35: fn_009c5a35(c); return true;
    case 0x9c5a40: fn_009c5a40(c); return true;
    case 0x9c5a45: fn_009c5a45(c); return true;
    case 0x9c5a50: fn_009c5a50(c); return true;
    case 0x9c5a55: fn_009c5a55(c); return true;
    case 0x9c5a60: fn_009c5a60(c); return true;
    case 0x9c5a65: fn_009c5a65(c); return true;
    case 0x9c5a70: fn_009c5a70(c); return true;
    case 0x9c5a75: fn_009c5a75(c); return true;
    case 0x9c5a80: fn_009c5a80(c); return true;
    case 0x9c5a85: fn_009c5a85(c); return true;
    case 0x9c5a90: fn_009c5a90(c); return true;
    case 0x9c5a95: fn_009c5a95(c); return true;
    case 0x9c5aa0: fn_009c5aa0(c); return true;
    case 0x9c5aa5: fn_009c5aa5(c); return true;
    case 0x9c5ab0: fn_009c5ab0(c); return true;
    case 0x9c5ab5: fn_009c5ab5(c); return true;
    case 0x9c5ac0: fn_009c5ac0(c); return true;
    case 0x9c5ac5: fn_009c5ac5(c); return true;
    case 0x9c5ad0: fn_009c5ad0(c); return true;
    case 0x9c5ad5: fn_009c5ad5(c); return true;
    case 0x9c5ae0: fn_009c5ae0(c); return true;
    case 0x9c5ae5: fn_009c5ae5(c); return true;
    case 0x9c5af0: fn_009c5af0(c); return true;
    case 0x9c5af5: fn_009c5af5(c); return true;
    case 0x9c5b00: fn_009c5b00(c); return true;
    case 0x9c5b05: fn_009c5b05(c); return true;
    case 0x9c5b10: fn_009c5b10(c); return true;
    case 0x9c5b20: fn_009c5b20(c); return true;
    case 0x9c5b2f: fn_009c5b2f(c); return true;
    case 0x9c5b40: fn_009c5b40(c); return true;
    case 0x9c5b45: fn_009c5b45(c); return true;
    case 0x9c5b50: fn_009c5b50(c); return true;
    case 0x9c5b55: fn_009c5b55(c); return true;
    case 0x9c5b60: fn_009c5b60(c); return true;
    case 0x9c5b65: fn_009c5b65(c); return true;
    case 0x9c5b70: fn_009c5b70(c); return true;
    case 0x9c5b75: fn_009c5b75(c); return true;
    case 0x9c5b80: fn_009c5b80(c); return true;
    case 0x9c5b85: fn_009c5b85(c); return true;
    case 0x9c5b90: fn_009c5b90(c); return true;
    case 0x9c5b95: fn_009c5b95(c); return true;
    case 0x9c5ba0: fn_009c5ba0(c); return true;
    case 0x9c5ba5: fn_009c5ba5(c); return true;
    case 0x9c5bb0: fn_009c5bb0(c); return true;
    case 0x9c5bb5: fn_009c5bb5(c); return true;
    case 0x9c5bc0: fn_009c5bc0(c); return true;
    case 0x9c5bc5: fn_009c5bc5(c); return true;
    case 0x9c5bd0: fn_009c5bd0(c); return true;
    case 0x9c5bd5: fn_009c5bd5(c); return true;
    case 0x9c5be0: fn_009c5be0(c); return true;
    case 0x9c5be5: fn_009c5be5(c); return true;
    case 0x9c5bf0: fn_009c5bf0(c); return true;
    case 0x9c5bf5: fn_009c5bf5(c); return true;
    case 0x9c5c00: fn_009c5c00(c); return true;
    case 0x9c5c05: fn_009c5c05(c); return true;
    case 0x9c5c10: fn_009c5c10(c); return true;
    case 0x9c5c15: fn_009c5c15(c); return true;
    case 0x9c5c20: fn_009c5c20(c); return true;
    case 0x9c5c25: fn_009c5c25(c); return true;
    case 0x9c5c30: fn_009c5c30(c); return true;
    case 0x9c5c35: fn_009c5c35(c); return true;
    case 0x9c5c40: fn_009c5c40(c); return true;
    case 0x9c5c45: fn_009c5c45(c); return true;
    case 0x9c5c50: fn_009c5c50(c); return true;
    case 0x9c5c55: fn_009c5c55(c); return true;
    case 0x9c5c60: fn_009c5c60(c); return true;
    case 0x9c5c65: fn_009c5c65(c); return true;
    case 0x9c5c70: fn_009c5c70(c); return true;
    case 0x9c5c75: fn_009c5c75(c); return true;
    case 0x9c5c80: fn_009c5c80(c); return true;
    case 0x9c5c85: fn_009c5c85(c); return true;
    case 0x9c5c90: fn_009c5c90(c); return true;
    case 0x9c5ca0: fn_009c5ca0(c); return true;
    case 0x9c5caf: fn_009c5caf(c); return true;
    case 0x9c5cc0: fn_009c5cc0(c); return true;
    case 0x9c5cc5: fn_009c5cc5(c); return true;
    case 0x9c5cd0: fn_009c5cd0(c); return true;
    case 0x9c5cd5: fn_009c5cd5(c); return true;
    case 0x9c5ce0: fn_009c5ce0(c); return true;
    case 0x9c5ce5: fn_009c5ce5(c); return true;
    case 0x9c5cf0: fn_009c5cf0(c); return true;
    case 0x9c5cf5: fn_009c5cf5(c); return true;
    case 0x9c5d00: fn_009c5d00(c); return true;
    case 0x9c5d05: fn_009c5d05(c); return true;
    case 0x9c5d10: fn_009c5d10(c); return true;
    case 0x9c5d15: fn_009c5d15(c); return true;
    case 0x9c5d20: fn_009c5d20(c); return true;
    case 0x9c5d25: fn_009c5d25(c); return true;
    case 0x9c5d30: fn_009c5d30(c); return true;
    case 0x9c5d35: fn_009c5d35(c); return true;
    case 0x9c5d40: fn_009c5d40(c); return true;
    case 0x9c5d45: fn_009c5d45(c); return true;
    case 0x9c5d50: fn_009c5d50(c); return true;
    case 0x9c5d55: fn_009c5d55(c); return true;
    case 0x9c5d60: fn_009c5d60(c); return true;
    case 0x9c5d65: fn_009c5d65(c); return true;
    case 0x9c5d70: fn_009c5d70(c); return true;
    case 0x9c5d75: fn_009c5d75(c); return true;
    case 0x9c5d80: fn_009c5d80(c); return true;
    case 0x9c5d85: fn_009c5d85(c); return true;
    case 0x9c5d90: fn_009c5d90(c); return true;
    case 0x9c5d95: fn_009c5d95(c); return true;
    case 0x9c5da0: fn_009c5da0(c); return true;
    case 0x9c5da5: fn_009c5da5(c); return true;
    case 0x9c5db0: fn_009c5db0(c); return true;
    case 0x9c5db5: fn_009c5db5(c); return true;
    case 0x9c5dc0: fn_009c5dc0(c); return true;
    case 0x9c5dc5: fn_009c5dc5(c); return true;
    case 0x9c5dd0: fn_009c5dd0(c); return true;
    case 0x9c5dd5: fn_009c5dd5(c); return true;
    case 0x9c5de0: fn_009c5de0(c); return true;
    case 0x9c5de5: fn_009c5de5(c); return true;
    case 0x9c5df0: fn_009c5df0(c); return true;
    case 0x9c5df5: fn_009c5df5(c); return true;
    case 0x9c5e00: fn_009c5e00(c); return true;
    case 0x9c5e05: fn_009c5e05(c); return true;
    case 0x9c5e10: fn_009c5e10(c); return true;
    case 0x9c5e20: fn_009c5e20(c); return true;
    case 0x9c5e25: fn_009c5e25(c); return true;
    case 0x9c5e30: fn_009c5e30(c); return true;
    case 0x9c5e35: fn_009c5e35(c); return true;
    case 0x9c5e40: fn_009c5e40(c); return true;
    case 0x9c5e45: fn_009c5e45(c); return true;
    case 0x9c5e50: fn_009c5e50(c); return true;
    case 0x9c5e55: fn_009c5e55(c); return true;
    case 0x9c5e60: fn_009c5e60(c); return true;
    case 0x9c5e65: fn_009c5e65(c); return true;
    case 0x9c5e70: fn_009c5e70(c); return true;
    case 0x9c5e75: fn_009c5e75(c); return true;
    case 0x9c5e80: fn_009c5e80(c); return true;
    case 0x9c5e85: fn_009c5e85(c); return true;
    case 0x9c5e90: fn_009c5e90(c); return true;
    case 0x9c5e95: fn_009c5e95(c); return true;
    case 0x9c5ea0: fn_009c5ea0(c); return true;
    case 0x9c5ea5: fn_009c5ea5(c); return true;
    case 0x9c5eb0: fn_009c5eb0(c); return true;
    case 0x9c5eb5: fn_009c5eb5(c); return true;
    case 0x9c5ec0: fn_009c5ec0(c); return true;
    case 0x9c5ec5: fn_009c5ec5(c); return true;
    case 0x9c5ed0: fn_009c5ed0(c); return true;
    case 0x9c5ed5: fn_009c5ed5(c); return true;
    case 0x9c5ee0: fn_009c5ee0(c); return true;
    case 0x9c5ee5: fn_009c5ee5(c); return true;
    case 0x9c5ef0: fn_009c5ef0(c); return true;
    case 0x9c5ef5: fn_009c5ef5(c); return true;
    case 0x9c5f00: fn_009c5f00(c); return true;
    case 0x9c5f05: fn_009c5f05(c); return true;
    case 0x9c5f10: fn_009c5f10(c); return true;
    case 0x9c5f15: fn_009c5f15(c); return true;
    case 0x9c5f20: fn_009c5f20(c); return true;
    case 0x9c5f25: fn_009c5f25(c); return true;
    case 0x9c5f30: fn_009c5f30(c); return true;
    case 0x9c5f35: fn_009c5f35(c); return true;
    case 0x9c5f40: fn_009c5f40(c); return true;
    case 0x9c5f45: fn_009c5f45(c); return true;
    case 0x9c5f50: fn_009c5f50(c); return true;
    case 0x9c5f55: fn_009c5f55(c); return true;
    case 0x9c5f60: fn_009c5f60(c); return true;
    case 0x9c5f65: fn_009c5f65(c); return true;
    case 0x9c5f70: fn_009c5f70(c); return true;
    case 0x9c5f80: fn_009c5f80(c); return true;
    case 0x9c5f8f: fn_009c5f8f(c); return true;
    case 0x9c5fa0: fn_009c5fa0(c); return true;
    case 0x9c5fa5: fn_009c5fa5(c); return true;
    case 0x9c5fb0: fn_009c5fb0(c); return true;
    case 0x9c5fb5: fn_009c5fb5(c); return true;
    case 0x9c5fc0: fn_009c5fc0(c); return true;
    case 0x9c5fc5: fn_009c5fc5(c); return true;
    case 0x9c5fd0: fn_009c5fd0(c); return true;
    case 0x9c5fd5: fn_009c5fd5(c); return true;
    case 0x9c5fe0: fn_009c5fe0(c); return true;
    case 0x9c5fe5: fn_009c5fe5(c); return true;
    case 0x9c5ff0: fn_009c5ff0(c); return true;
    case 0x9c5ff5: fn_009c5ff5(c); return true;
    case 0x9c6000: fn_009c6000(c); return true;
    case 0x9c6005: fn_009c6005(c); return true;
    case 0x9c6010: fn_009c6010(c); return true;
    case 0x9c6015: fn_009c6015(c); return true;
    case 0x9c6020: fn_009c6020(c); return true;
    case 0x9c6025: fn_009c6025(c); return true;
    case 0x9c6030: fn_009c6030(c); return true;
    case 0x9c6035: fn_009c6035(c); return true;
    case 0x9c6040: fn_009c6040(c); return true;
    case 0x9c6045: fn_009c6045(c); return true;
    case 0x9c6050: fn_009c6050(c); return true;
    case 0x9c6055: fn_009c6055(c); return true;
    case 0x9c6060: fn_009c6060(c); return true;
    case 0x9c6065: fn_009c6065(c); return true;
    case 0x9c6070: fn_009c6070(c); return true;
    case 0x9c6075: fn_009c6075(c); return true;
    case 0x9c6080: fn_009c6080(c); return true;
    case 0x9c6085: fn_009c6085(c); return true;
    case 0x9c6090: fn_009c6090(c); return true;
    case 0x9c6095: fn_009c6095(c); return true;
    case 0x9c60a0: fn_009c60a0(c); return true;
    case 0x9c60a5: fn_009c60a5(c); return true;
    case 0x9c60b0: fn_009c60b0(c); return true;
    case 0x9c60b5: fn_009c60b5(c); return true;
    case 0x9c60c0: fn_009c60c0(c); return true;
    case 0x9c60c5: fn_009c60c5(c); return true;
    case 0x9c60d0: fn_009c60d0(c); return true;
    case 0x9c60d5: fn_009c60d5(c); return true;
    case 0x9c60e0: fn_009c60e0(c); return true;
    case 0x9c60e5: fn_009c60e5(c); return true;
    case 0x9c60f0: fn_009c60f0(c); return true;
    case 0x9c6100: fn_009c6100(c); return true;
    case 0x9c6105: fn_009c6105(c); return true;
    case 0x9c6110: fn_009c6110(c); return true;
    case 0x9c6115: fn_009c6115(c); return true;
    case 0x9c6120: fn_009c6120(c); return true;
    case 0x9c6125: fn_009c6125(c); return true;
    case 0x9c6130: fn_009c6130(c); return true;
    case 0x9c6135: fn_009c6135(c); return true;
    case 0x9c6140: fn_009c6140(c); return true;
    case 0x9c6145: fn_009c6145(c); return true;
    case 0x9c6150: fn_009c6150(c); return true;
    case 0x9c6155: fn_009c6155(c); return true;
    case 0x9c6160: fn_009c6160(c); return true;
    case 0x9c6165: fn_009c6165(c); return true;
    case 0x9c6170: fn_009c6170(c); return true;
    case 0x9c6175: fn_009c6175(c); return true;
    case 0x9c6180: fn_009c6180(c); return true;
    case 0x9c6185: fn_009c6185(c); return true;
    case 0x9c6190: fn_009c6190(c); return true;
    case 0x9c6195: fn_009c6195(c); return true;
    case 0x9c61a0: fn_009c61a0(c); return true;
    case 0x9c61a5: fn_009c61a5(c); return true;
    case 0x9c61b0: fn_009c61b0(c); return true;
    case 0x9c61b5: fn_009c61b5(c); return true;
    case 0x9c61c0: fn_009c61c0(c); return true;
    case 0x9c61c5: fn_009c61c5(c); return true;
    case 0x9c61d0: fn_009c61d0(c); return true;
    case 0x9c61d5: fn_009c61d5(c); return true;
    case 0x9c61e0: fn_009c61e0(c); return true;
    case 0x9c61e5: fn_009c61e5(c); return true;
    case 0x9c61f0: fn_009c61f0(c); return true;
    case 0x9c61f5: fn_009c61f5(c); return true;
    case 0x9c6200: fn_009c6200(c); return true;
    case 0x9c6205: fn_009c6205(c); return true;
    case 0x9c6210: fn_009c6210(c); return true;
    case 0x9c6215: fn_009c6215(c); return true;
    case 0x9c6220: fn_009c6220(c); return true;
    case 0x9c6225: fn_009c6225(c); return true;
    case 0x9c6230: fn_009c6230(c); return true;
    case 0x9c6235: fn_009c6235(c); return true;
    case 0x9c6240: fn_009c6240(c); return true;
    case 0x9c6245: fn_009c6245(c); return true;
    case 0x9c6250: fn_009c6250(c); return true;
    case 0x9c6260: fn_009c6260(c); return true;
    case 0x9c626f: fn_009c626f(c); return true;
    case 0x9c6280: fn_009c6280(c); return true;
    case 0x9c6285: fn_009c6285(c); return true;
    case 0x9c6290: fn_009c6290(c); return true;
    case 0x9c6295: fn_009c6295(c); return true;
    case 0x9c62a0: fn_009c62a0(c); return true;
    case 0x9c62a5: fn_009c62a5(c); return true;
    case 0x9c62b0: fn_009c62b0(c); return true;
    case 0x9c62b5: fn_009c62b5(c); return true;
    case 0x9c62c0: fn_009c62c0(c); return true;
    case 0x9c62c5: fn_009c62c5(c); return true;
    case 0x9c62d0: fn_009c62d0(c); return true;
    case 0x9c62d5: fn_009c62d5(c); return true;
    case 0x9c62e0: fn_009c62e0(c); return true;
    case 0x9c62e5: fn_009c62e5(c); return true;
    case 0x9c62f0: fn_009c62f0(c); return true;
    case 0x9c62f5: fn_009c62f5(c); return true;
    case 0x9c6300: fn_009c6300(c); return true;
    case 0x9c6305: fn_009c6305(c); return true;
    case 0x9c6310: fn_009c6310(c); return true;
    case 0x9c6315: fn_009c6315(c); return true;
    case 0x9c6320: fn_009c6320(c); return true;
    case 0x9c6325: fn_009c6325(c); return true;
    case 0x9c6330: fn_009c6330(c); return true;
    case 0x9c6335: fn_009c6335(c); return true;
    case 0x9c6340: fn_009c6340(c); return true;
    case 0x9c6345: fn_009c6345(c); return true;
    case 0x9c6350: fn_009c6350(c); return true;
    case 0x9c6355: fn_009c6355(c); return true;
    case 0x9c6360: fn_009c6360(c); return true;
    case 0x9c6365: fn_009c6365(c); return true;
    case 0x9c6370: fn_009c6370(c); return true;
    case 0x9c6375: fn_009c6375(c); return true;
    case 0x9c6380: fn_009c6380(c); return true;
    case 0x9c6385: fn_009c6385(c); return true;
    case 0x9c6390: fn_009c6390(c); return true;
    case 0x9c6395: fn_009c6395(c); return true;
    case 0x9c63a0: fn_009c63a0(c); return true;
    case 0x9c63a5: fn_009c63a5(c); return true;
    case 0x9c63b0: fn_009c63b0(c); return true;
    case 0x9c63b5: fn_009c63b5(c); return true;
    case 0x9c63c0: fn_009c63c0(c); return true;
    case 0x9c63c5: fn_009c63c5(c); return true;
    case 0x9c63d0: fn_009c63d0(c); return true;
    case 0x9c63e0: fn_009c63e0(c); return true;
    case 0x9c63ef: fn_009c63ef(c); return true;
    case 0x9c6400: fn_009c6400(c); return true;
    case 0x9c6405: fn_009c6405(c); return true;
    case 0x9c6410: fn_009c6410(c); return true;
    case 0x9c6415: fn_009c6415(c); return true;
    case 0x9c6420: fn_009c6420(c); return true;
    case 0x9c6425: fn_009c6425(c); return true;
    case 0x9c6430: fn_009c6430(c); return true;
    case 0x9c6435: fn_009c6435(c); return true;
    case 0x9c6440: fn_009c6440(c); return true;
    case 0x9c6445: fn_009c6445(c); return true;
    case 0x9c6450: fn_009c6450(c); return true;
    case 0x9c6455: fn_009c6455(c); return true;
    case 0x9c6460: fn_009c6460(c); return true;
    case 0x9c6465: fn_009c6465(c); return true;
    case 0x9c6470: fn_009c6470(c); return true;
    case 0x9c6475: fn_009c6475(c); return true;
    case 0x9c6480: fn_009c6480(c); return true;
    case 0x9c6485: fn_009c6485(c); return true;
    case 0x9c6490: fn_009c6490(c); return true;
    case 0x9c6495: fn_009c6495(c); return true;
    case 0x9c64a0: fn_009c64a0(c); return true;
    case 0x9c64a5: fn_009c64a5(c); return true;
    case 0x9c64b0: fn_009c64b0(c); return true;
    case 0x9c64b5: fn_009c64b5(c); return true;
    case 0x9c64c0: fn_009c64c0(c); return true;
    case 0x9c64c5: fn_009c64c5(c); return true;
    case 0x9c64d0: fn_009c64d0(c); return true;
    case 0x9c64d5: fn_009c64d5(c); return true;
    case 0x9c64e0: fn_009c64e0(c); return true;
    case 0x9c64e5: fn_009c64e5(c); return true;
    case 0x9c64f0: fn_009c64f0(c); return true;
    case 0x9c64f5: fn_009c64f5(c); return true;
    case 0x9c6500: fn_009c6500(c); return true;
    case 0x9c6505: fn_009c6505(c); return true;
    case 0x9c6510: fn_009c6510(c); return true;
    case 0x9c6515: fn_009c6515(c); return true;
    case 0x9c6520: fn_009c6520(c); return true;
    case 0x9c6525: fn_009c6525(c); return true;
    case 0x9c6530: fn_009c6530(c); return true;
    case 0x9c6535: fn_009c6535(c); return true;
    case 0x9c6540: fn_009c6540(c); return true;
    case 0x9c6545: fn_009c6545(c); return true;
    case 0x9c6550: fn_009c6550(c); return true;
    case 0x9c6560: fn_009c6560(c); return true;
    case 0x9c656f: fn_009c656f(c); return true;
    case 0x9c6580: fn_009c6580(c); return true;
    case 0x9c6585: fn_009c6585(c); return true;
    case 0x9c6590: fn_009c6590(c); return true;
    case 0x9c6595: fn_009c6595(c); return true;
    case 0x9c65a0: fn_009c65a0(c); return true;
    case 0x9c65a5: fn_009c65a5(c); return true;
    case 0x9c65b0: fn_009c65b0(c); return true;
    case 0x9c65b5: fn_009c65b5(c); return true;
    case 0x9c65c0: fn_009c65c0(c); return true;
    case 0x9c65c5: fn_009c65c5(c); return true;
    case 0x9c65d0: fn_009c65d0(c); return true;
    case 0x9c65d5: fn_009c65d5(c); return true;
    case 0x9c65e0: fn_009c65e0(c); return true;
    case 0x9c65e5: fn_009c65e5(c); return true;
    case 0x9c65f0: fn_009c65f0(c); return true;
    case 0x9c65f5: fn_009c65f5(c); return true;
    case 0x9c6600: fn_009c6600(c); return true;
    case 0x9c6605: fn_009c6605(c); return true;
    case 0x9c6610: fn_009c6610(c); return true;
    case 0x9c6615: fn_009c6615(c); return true;
    case 0x9c6620: fn_009c6620(c); return true;
    case 0x9c6625: fn_009c6625(c); return true;
    case 0x9c6630: fn_009c6630(c); return true;
    case 0x9c6635: fn_009c6635(c); return true;
    case 0x9c6640: fn_009c6640(c); return true;
    case 0x9c6645: fn_009c6645(c); return true;
    case 0x9c6650: fn_009c6650(c); return true;
    case 0x9c6655: fn_009c6655(c); return true;
    case 0x9c6660: fn_009c6660(c); return true;
    case 0x9c6665: fn_009c6665(c); return true;
    case 0x9c6670: fn_009c6670(c); return true;
    case 0x9c6675: fn_009c6675(c); return true;
    case 0x9c6680: fn_009c6680(c); return true;
    case 0x9c6685: fn_009c6685(c); return true;
    case 0x9c6690: fn_009c6690(c); return true;
    case 0x9c6695: fn_009c6695(c); return true;
    case 0x9c66a0: fn_009c66a0(c); return true;
    case 0x9c66a5: fn_009c66a5(c); return true;
    case 0x9c66b0: fn_009c66b0(c); return true;
    case 0x9c66b5: fn_009c66b5(c); return true;
    case 0x9c66c0: fn_009c66c0(c); return true;
    case 0x9c66c5: fn_009c66c5(c); return true;
    case 0x9c66d0: fn_009c66d0(c); return true;
    case 0x9c66e0: fn_009c66e0(c); return true;
    case 0x9c66e5: fn_009c66e5(c); return true;
    case 0x9c66f0: fn_009c66f0(c); return true;
    case 0x9c66f5: fn_009c66f5(c); return true;
    case 0x9c6700: fn_009c6700(c); return true;
    case 0x9c6705: fn_009c6705(c); return true;
    case 0x9c6710: fn_009c6710(c); return true;
    case 0x9c6715: fn_009c6715(c); return true;
    case 0x9c6720: fn_009c6720(c); return true;
    case 0x9c6725: fn_009c6725(c); return true;
    case 0x9c6730: fn_009c6730(c); return true;
    case 0x9c6735: fn_009c6735(c); return true;
    case 0x9c6740: fn_009c6740(c); return true;
    case 0x9c6745: fn_009c6745(c); return true;
    case 0x9c6750: fn_009c6750(c); return true;
    case 0x9c6755: fn_009c6755(c); return true;
    case 0x9c6760: fn_009c6760(c); return true;
    case 0x9c6765: fn_009c6765(c); return true;
    case 0x9c6770: fn_009c6770(c); return true;
    case 0x9c6775: fn_009c6775(c); return true;
    case 0x9c6780: fn_009c6780(c); return true;
    case 0x9c6785: fn_009c6785(c); return true;
    case 0x9c6790: fn_009c6790(c); return true;
    case 0x9c6795: fn_009c6795(c); return true;
    case 0x9c67a0: fn_009c67a0(c); return true;
    case 0x9c67a5: fn_009c67a5(c); return true;
    case 0x9c67b0: fn_009c67b0(c); return true;
    case 0x9c67b5: fn_009c67b5(c); return true;
    case 0x9c67c0: fn_009c67c0(c); return true;
    case 0x9c67c5: fn_009c67c5(c); return true;
    case 0x9c67d0: fn_009c67d0(c); return true;
    case 0x9c67d5: fn_009c67d5(c); return true;
    case 0x9c67e0: fn_009c67e0(c); return true;
    case 0x9c67e5: fn_009c67e5(c); return true;
    case 0x9c67f0: fn_009c67f0(c); return true;
    case 0x9c67f5: fn_009c67f5(c); return true;
    case 0x9c6800: fn_009c6800(c); return true;
    case 0x9c6805: fn_009c6805(c); return true;
    case 0x9c6810: fn_009c6810(c); return true;
    case 0x9c6815: fn_009c6815(c); return true;
    case 0x9c6820: fn_009c6820(c); return true;
    case 0x9c6825: fn_009c6825(c); return true;
    case 0x9c6830: fn_009c6830(c); return true;
    case 0x9c6840: fn_009c6840(c); return true;
    case 0x9c684f: fn_009c684f(c); return true;
    case 0x9c6860: fn_009c6860(c); return true;
    case 0x9c6865: fn_009c6865(c); return true;
    case 0x9c6870: fn_009c6870(c); return true;
    case 0x9c6875: fn_009c6875(c); return true;
    case 0x9c6880: fn_009c6880(c); return true;
    case 0x9c6885: fn_009c6885(c); return true;
    case 0x9c6890: fn_009c6890(c); return true;
    case 0x9c6895: fn_009c6895(c); return true;
    case 0x9c68a0: fn_009c68a0(c); return true;
    case 0x9c68a5: fn_009c68a5(c); return true;
    case 0x9c68b0: fn_009c68b0(c); return true;
    case 0x9c68b5: fn_009c68b5(c); return true;
    case 0x9c68c0: fn_009c68c0(c); return true;
    case 0x9c68c5: fn_009c68c5(c); return true;
    case 0x9c68d0: fn_009c68d0(c); return true;
    case 0x9c68d5: fn_009c68d5(c); return true;
    case 0x9c68e0: fn_009c68e0(c); return true;
    case 0x9c68e5: fn_009c68e5(c); return true;
    case 0x9c68f0: fn_009c68f0(c); return true;
    case 0x9c68f5: fn_009c68f5(c); return true;
    case 0x9c6900: fn_009c6900(c); return true;
    case 0x9c6905: fn_009c6905(c); return true;
    case 0x9c6910: fn_009c6910(c); return true;
    case 0x9c6915: fn_009c6915(c); return true;
    case 0x9c6920: fn_009c6920(c); return true;
    case 0x9c6925: fn_009c6925(c); return true;
    case 0x9c6930: fn_009c6930(c); return true;
    case 0x9c6935: fn_009c6935(c); return true;
    case 0x9c6940: fn_009c6940(c); return true;
    case 0x9c6945: fn_009c6945(c); return true;
    case 0x9c6950: fn_009c6950(c); return true;
    case 0x9c6955: fn_009c6955(c); return true;
    case 0x9c6960: fn_009c6960(c); return true;
    case 0x9c6965: fn_009c6965(c); return true;
    case 0x9c6970: fn_009c6970(c); return true;
    case 0x9c6975: fn_009c6975(c); return true;
    case 0x9c6980: fn_009c6980(c); return true;
    case 0x9c6985: fn_009c6985(c); return true;
    case 0x9c6990: fn_009c6990(c); return true;
    case 0x9c6995: fn_009c6995(c); return true;
    case 0x9c69a0: fn_009c69a0(c); return true;
    case 0x9c69a5: fn_009c69a5(c); return true;
    case 0x9c69b0: fn_009c69b0(c); return true;
    case 0x9c69c0: fn_009c69c0(c); return true;
    case 0x9c69d1: fn_009c69d1(c); return true;
    case 0x9c69db: fn_009c69db(c); return true;
    case 0x9c69e0: fn_009c69e0(c); return true;
    case 0x9c69f1: fn_009c69f1(c); return true;
    case 0x9c69fb: fn_009c69fb(c); return true;
    case 0x9c6a00: fn_009c6a00(c); return true;
    case 0x9c6a14: fn_009c6a14(c); return true;
    case 0x9c6a1e: fn_009c6a1e(c); return true;
    case 0x9c6a20: fn_009c6a20(c); return true;
    case 0x9c6a34: fn_009c6a34(c); return true;
    case 0x9c6a3e: fn_009c6a3e(c); return true;
    case 0x9c6a40: fn_009c6a40(c); return true;
    case 0x9c6a54: fn_009c6a54(c); return true;
    case 0x9c6a5e: fn_009c6a5e(c); return true;
    case 0x9c6a60: fn_009c6a60(c); return true;
    case 0x9c6a74: fn_009c6a74(c); return true;
    case 0x9c6a7e: fn_009c6a7e(c); return true;
    case 0x9c6a80: fn_009c6a80(c); return true;
    case 0x9c6a94: fn_009c6a94(c); return true;
    case 0x9c6a9e: fn_009c6a9e(c); return true;
    case 0x9c6aa0: fn_009c6aa0(c); return true;
    case 0x9c6ab4: fn_009c6ab4(c); return true;
    case 0x9c6abe: fn_009c6abe(c); return true;
    case 0x9c6ac0: fn_009c6ac0(c); return true;
    case 0x9c6ad1: fn_009c6ad1(c); return true;
    case 0x9c6adb: fn_009c6adb(c); return true;
    case 0x9c6ae0: fn_009c6ae0(c); return true;
    case 0x9c6af1: fn_009c6af1(c); return true;
    case 0x9c6afb: fn_009c6afb(c); return true;
    case 0x9c6b00: fn_009c6b00(c); return true;
    case 0x9c6b11: fn_009c6b11(c); return true;
    case 0x9c6b1b: fn_009c6b1b(c); return true;
    case 0x9c6b20: fn_009c6b20(c); return true;
    case 0x9c6b34: fn_009c6b34(c); return true;
    case 0x9c6b3e: fn_009c6b3e(c); return true;
    case 0x9c6b40: fn_009c6b40(c); return true;
    case 0x9c6b54: fn_009c6b54(c); return true;
    case 0x9c6b5e: fn_009c6b5e(c); return true;
    case 0x9c6b60: fn_009c6b60(c); return true;
    case 0x9c6b74: fn_009c6b74(c); return true;
    case 0x9c6b7e: fn_009c6b7e(c); return true;
    case 0x9c6b80: fn_009c6b80(c); return true;
    case 0x9c6b91: fn_009c6b91(c); return true;
    case 0x9c6b9b: fn_009c6b9b(c); return true;
    case 0x9c6ba0: fn_009c6ba0(c); return true;
    case 0x9c6ba5: fn_009c6ba5(c); return true;
    case 0x9c6bb0: fn_009c6bb0(c); return true;
    case 0x9c6bb5: fn_009c6bb5(c); return true;
    case 0x9c6bc0: fn_009c6bc0(c); return true;
    case 0x9c6bc5: fn_009c6bc5(c); return true;
    case 0x9c6bd0: fn_009c6bd0(c); return true;
    case 0x9c6bd5: fn_009c6bd5(c); return true;
    case 0x9c6be0: fn_009c6be0(c); return true;
    case 0x9c6be5: fn_009c6be5(c); return true;
    case 0x9c6bf0: fn_009c6bf0(c); return true;
    case 0x9c6bf5: fn_009c6bf5(c); return true;
    case 0x9c6c00: fn_009c6c00(c); return true;
    case 0x9c6c05: fn_009c6c05(c); return true;
    case 0x9c6c10: fn_009c6c10(c); return true;
    case 0x9c6c15: fn_009c6c15(c); return true;
    case 0x9c6c20: fn_009c6c20(c); return true;
    case 0x9c6c25: fn_009c6c25(c); return true;
    case 0x9c6c30: fn_009c6c30(c); return true;
    case 0x9c6c35: fn_009c6c35(c); return true;
    case 0x9c6c40: fn_009c6c40(c); return true;
    case 0x9c6c45: fn_009c6c45(c); return true;
    case 0x9c6c50: fn_009c6c50(c); return true;
    case 0x9c6c55: fn_009c6c55(c); return true;
    case 0x9c6c60: fn_009c6c60(c); return true;
    case 0x9c6c65: fn_009c6c65(c); return true;
    case 0x9c6c70: fn_009c6c70(c); return true;
    case 0x9c6c75: fn_009c6c75(c); return true;
    case 0x9c6c80: fn_009c6c80(c); return true;
    case 0x9c6c85: fn_009c6c85(c); return true;
    case 0x9c6c90: fn_009c6c90(c); return true;
    case 0x9c6c95: fn_009c6c95(c); return true;
    case 0x9c6ca0: fn_009c6ca0(c); return true;
    case 0x9c6ca5: fn_009c6ca5(c); return true;
    case 0x9c6cb0: fn_009c6cb0(c); return true;
    case 0x9c6cb5: fn_009c6cb5(c); return true;
    case 0x9c6cc0: fn_009c6cc0(c); return true;
    case 0x9c6cc5: fn_009c6cc5(c); return true;
    case 0x9c6cd0: fn_009c6cd0(c); return true;
    case 0x9c6cd5: fn_009c6cd5(c); return true;
    case 0x9c6ce0: fn_009c6ce0(c); return true;
    case 0x9c6ce5: fn_009c6ce5(c); return true;
    case 0x9c6cf0: fn_009c6cf0(c); return true;
    case 0x9c6d00: fn_009c6d00(c); return true;
    case 0x9c6d11: fn_009c6d11(c); return true;
    case 0x9c6d1b: fn_009c6d1b(c); return true;
    case 0x9c6d20: fn_009c6d20(c); return true;
    case 0x9c6d34: fn_009c6d34(c); return true;
    case 0x9c6d3e: fn_009c6d3e(c); return true;
    case 0x9c6d40: fn_009c6d40(c); return true;
    case 0x9c6d54: fn_009c6d54(c); return true;
    case 0x9c6d5e: fn_009c6d5e(c); return true;
    case 0x9c6d60: fn_009c6d60(c); return true;
    case 0x9c6d74: fn_009c6d74(c); return true;
    case 0x9c6d7e: fn_009c6d7e(c); return true;
    case 0x9c6d80: fn_009c6d80(c); return true;
    case 0x9c6d94: fn_009c6d94(c); return true;
    case 0x9c6d9e: fn_009c6d9e(c); return true;
    case 0x9c6da0: fn_009c6da0(c); return true;
    case 0x9c6db4: fn_009c6db4(c); return true;
    case 0x9c6dbe: fn_009c6dbe(c); return true;
    case 0x9c6dc0: fn_009c6dc0(c); return true;
    case 0x9c6dd4: fn_009c6dd4(c); return true;
    case 0x9c6dde: fn_009c6dde(c); return true;
    case 0x9c6de0: fn_009c6de0(c); return true;
    case 0x9c6df4: fn_009c6df4(c); return true;
    case 0x9c6dfe: fn_009c6dfe(c); return true;
    case 0x9c6e00: fn_009c6e00(c); return true;
    case 0x9c6e14: fn_009c6e14(c); return true;
    case 0x9c6e1e: fn_009c6e1e(c); return true;
    case 0x9c6e20: fn_009c6e20(c); return true;
    case 0x9c6e34: fn_009c6e34(c); return true;
    case 0x9c6e3e: fn_009c6e3e(c); return true;
    case 0x9c6e40: fn_009c6e40(c); return true;
    case 0x9c6e54: fn_009c6e54(c); return true;
    case 0x9c6e5e: fn_009c6e5e(c); return true;
    case 0x9c6e60: fn_009c6e60(c); return true;
    case 0x9c6e74: fn_009c6e74(c); return true;
    case 0x9c6e7e: fn_009c6e7e(c); return true;
    case 0x9c6e80: fn_009c6e80(c); return true;
    case 0x9c6e94: fn_009c6e94(c); return true;
    case 0x9c6e9e: fn_009c6e9e(c); return true;
    case 0x9c6ea0: fn_009c6ea0(c); return true;
    case 0x9c6eb4: fn_009c6eb4(c); return true;
    case 0x9c6ebe: fn_009c6ebe(c); return true;
    case 0x9c6ec0: fn_009c6ec0(c); return true;
    case 0x9c6ed4: fn_009c6ed4(c); return true;
    case 0x9c6ede: fn_009c6ede(c); return true;
    case 0x9c6ee0: fn_009c6ee0(c); return true;
    case 0x9c6ef4: fn_009c6ef4(c); return true;
    case 0x9c6efe: fn_009c6efe(c); return true;
    case 0x9c6f00: fn_009c6f00(c); return true;
    case 0x9c6f14: fn_009c6f14(c); return true;
    case 0x9c6f1e: fn_009c6f1e(c); return true;
    case 0x9c6f20: fn_009c6f20(c); return true;
    case 0x9c6f34: fn_009c6f34(c); return true;
    case 0x9c6f3e: fn_009c6f3e(c); return true;
    case 0x9c6f40: fn_009c6f40(c); return true;
    case 0x9c6f54: fn_009c6f54(c); return true;
    case 0x9c6f5e: fn_009c6f5e(c); return true;
    case 0x9c6f60: fn_009c6f60(c); return true;
    case 0x9c6f74: fn_009c6f74(c); return true;
    case 0x9c6f7e: fn_009c6f7e(c); return true;
    case 0x9c6f80: fn_009c6f80(c); return true;
    case 0x9c6f94: fn_009c6f94(c); return true;
    case 0x9c6f9e: fn_009c6f9e(c); return true;
    case 0x9c6fa0: fn_009c6fa0(c); return true;
    case 0x9c6fb1: fn_009c6fb1(c); return true;
    case 0x9c6fbb: fn_009c6fbb(c); return true;
    case 0x9c6fc0: fn_009c6fc0(c); return true;
    case 0x9c6fd4: fn_009c6fd4(c); return true;
    case 0x9c6fde: fn_009c6fde(c); return true;
    case 0x9c6fe0: fn_009c6fe0(c); return true;
    case 0x9c6ff4: fn_009c6ff4(c); return true;
    case 0x9c6ffe: fn_009c6ffe(c); return true;
    case 0x9c7000: fn_009c7000(c); return true;
    case 0x9c7011: fn_009c7011(c); return true;
    case 0x9c701b: fn_009c701b(c); return true;
    case 0x9c7020: fn_009c7020(c); return true;
    case 0x9c702c: fn_009c702c(c); return true;
    case 0x9c7036: fn_009c7036(c); return true;
    case 0x9c7040: fn_009c7040(c); return true;
    case 0x9c7045: fn_009c7045(c); return true;
    case 0x9c7050: fn_009c7050(c); return true;
    case 0x9c7055: fn_009c7055(c); return true;
    case 0x9c7060: fn_009c7060(c); return true;
    case 0x9c7065: fn_009c7065(c); return true;
    case 0x9c7070: fn_009c7070(c); return true;
    case 0x9c7075: fn_009c7075(c); return true;
    case 0x9c7080: fn_009c7080(c); return true;
    case 0x9c7085: fn_009c7085(c); return true;
    case 0x9c7090: fn_009c7090(c); return true;
    case 0x9c7095: fn_009c7095(c); return true;
    case 0x9c70a0: fn_009c70a0(c); return true;
    case 0x9c70a5: fn_009c70a5(c); return true;
    case 0x9c70b0: fn_009c70b0(c); return true;
    case 0x9c70b5: fn_009c70b5(c); return true;
    case 0x9c70c0: fn_009c70c0(c); return true;
    case 0x9c70c5: fn_009c70c5(c); return true;
    case 0x9c70d0: fn_009c70d0(c); return true;
    case 0x9c70d5: fn_009c70d5(c); return true;
    case 0x9c70e0: fn_009c70e0(c); return true;
    case 0x9c70e5: fn_009c70e5(c); return true;
    case 0x9c70f0: fn_009c70f0(c); return true;
    case 0x9c70f5: fn_009c70f5(c); return true;
    case 0x9c7100: fn_009c7100(c); return true;
    case 0x9c7105: fn_009c7105(c); return true;
    case 0x9c7110: fn_009c7110(c); return true;
    case 0x9c7115: fn_009c7115(c); return true;
    case 0x9c7120: fn_009c7120(c); return true;
    case 0x9c7125: fn_009c7125(c); return true;
    case 0x9c7130: fn_009c7130(c); return true;
    case 0x9c7135: fn_009c7135(c); return true;
    case 0x9c7140: fn_009c7140(c); return true;
    case 0x9c7145: fn_009c7145(c); return true;
    case 0x9c7150: fn_009c7150(c); return true;
    case 0x9c7155: fn_009c7155(c); return true;
    case 0x9c7160: fn_009c7160(c); return true;
    case 0x9c7165: fn_009c7165(c); return true;
    case 0x9c7170: fn_009c7170(c); return true;
    case 0x9c7175: fn_009c7175(c); return true;
    case 0x9c7180: fn_009c7180(c); return true;
    case 0x9c7185: fn_009c7185(c); return true;
    case 0x9c7190: fn_009c7190(c); return true;
    case 0x9c71a0: fn_009c71a0(c); return true;
    case 0x9c71b4: fn_009c71b4(c); return true;
    case 0x9c71be: fn_009c71be(c); return true;
    case 0x9c71c0: fn_009c71c0(c); return true;
    case 0x9c71e0: fn_009c71e0(c); return true;
    case 0x9c7200: fn_009c7200(c); return true;
    case 0x9c7220: fn_009c7220(c); return true;
    case 0x9c7240: fn_009c7240(c); return true;
    case 0x9c7260: fn_009c7260(c); return true;
    case 0x9c7280: fn_009c7280(c); return true;
    case 0x9c72a0: fn_009c72a0(c); return true;
    case 0x9c72c0: fn_009c72c0(c); return true;
    case 0x9c72e0: fn_009c72e0(c); return true;
    case 0x9c7300: fn_009c7300(c); return true;
    case 0x9c7320: fn_009c7320(c); return true;
    case 0x9c7340: fn_009c7340(c); return true;
    case 0x9c7360: fn_009c7360(c); return true;
    case 0x9c7380: fn_009c7380(c); return true;
    case 0x9c73a0: fn_009c73a0(c); return true;
    case 0x9c73c0: fn_009c73c0(c); return true;
    case 0x9c73e0: fn_009c73e0(c); return true;
    case 0x9c7400: fn_009c7400(c); return true;
    case 0x9c7420: fn_009c7420(c); return true;
    case 0x9c7440: fn_009c7440(c); return true;
    case 0x9c7460: fn_009c7460(c); return true;
    case 0x9c7480: fn_009c7480(c); return true;
    case 0x9c74a0: fn_009c74a0(c); return true;
    case 0x9c74c0: fn_009c74c0(c); return true;
    case 0x9c74e0: fn_009c74e0(c); return true;
    case 0x9c7500: fn_009c7500(c); return true;
    case 0x9c7520: fn_009c7520(c); return true;
    case 0x9c7540: fn_009c7540(c); return true;
    case 0x9c7560: fn_009c7560(c); return true;
    case 0x9c7580: fn_009c7580(c); return true;
    case 0x9c75a0: fn_009c75a0(c); return true;
    case 0x9c75a5: fn_009c75a5(c); return true;
    case 0x9c75b0: fn_009c75b0(c); return true;
    case 0x9c75b5: fn_009c75b5(c); return true;
    case 0x9c75c0: fn_009c75c0(c); return true;
    case 0x9c75c5: fn_009c75c5(c); return true;
    case 0x9c75d0: fn_009c75d0(c); return true;
    case 0x9c75d5: fn_009c75d5(c); return true;
    case 0x9c75e0: fn_009c75e0(c); return true;
    case 0x9c75e5: fn_009c75e5(c); return true;
    case 0x9c75f0: fn_009c75f0(c); return true;
    case 0x9c75f5: fn_009c75f5(c); return true;
    case 0x9c7600: fn_009c7600(c); return true;
    case 0x9c7605: fn_009c7605(c); return true;
    case 0x9c7610: fn_009c7610(c); return true;
    case 0x9c7615: fn_009c7615(c); return true;
    case 0x9c7620: fn_009c7620(c); return true;
    case 0x9c7625: fn_009c7625(c); return true;
    case 0x9c7630: fn_009c7630(c); return true;
    case 0x9c7635: fn_009c7635(c); return true;
    case 0x9c7640: fn_009c7640(c); return true;
    case 0x9c7645: fn_009c7645(c); return true;
    case 0x9c7650: fn_009c7650(c); return true;
    case 0x9c7655: fn_009c7655(c); return true;
    case 0x9c7660: fn_009c7660(c); return true;
    case 0x9c7665: fn_009c7665(c); return true;
    case 0x9c7670: fn_009c7670(c); return true;
    case 0x9c7675: fn_009c7675(c); return true;
    case 0x9c7680: fn_009c7680(c); return true;
    case 0x9c7685: fn_009c7685(c); return true;
    case 0x9c7690: fn_009c7690(c); return true;
    case 0x9c7695: fn_009c7695(c); return true;
    case 0x9c76a0: fn_009c76a0(c); return true;
    case 0x9c76a5: fn_009c76a5(c); return true;
    case 0x9c76b0: fn_009c76b0(c); return true;
    case 0x9c76b5: fn_009c76b5(c); return true;
    case 0x9c76c0: fn_009c76c0(c); return true;
    case 0x9c76c5: fn_009c76c5(c); return true;
    case 0x9c76d0: fn_009c76d0(c); return true;
    case 0x9c76d5: fn_009c76d5(c); return true;
    case 0x9c76e0: fn_009c76e0(c); return true;
    case 0x9c76e5: fn_009c76e5(c); return true;
    case 0x9c76f0: fn_009c76f0(c); return true;
    case 0x9c7700: fn_009c7700(c); return true;
    case 0x9c7714: fn_009c7714(c); return true;
    case 0x9c771e: fn_009c771e(c); return true;
    case 0x9c7720: fn_009c7720(c); return true;
    case 0x9c7725: fn_009c7725(c); return true;
    case 0x9c7730: fn_009c7730(c); return true;
    case 0x9c7735: fn_009c7735(c); return true;
    case 0x9c7740: fn_009c7740(c); return true;
    case 0x9c7745: fn_009c7745(c); return true;
    case 0x9c7750: fn_009c7750(c); return true;
    case 0x9c7755: fn_009c7755(c); return true;
    case 0x9c7760: fn_009c7760(c); return true;
    case 0x9c7765: fn_009c7765(c); return true;
    case 0x9c7770: fn_009c7770(c); return true;
    case 0x9c7775: fn_009c7775(c); return true;
    case 0x9c7780: fn_009c7780(c); return true;
    case 0x9c7785: fn_009c7785(c); return true;
    case 0x9c7790: fn_009c7790(c); return true;
    case 0x9c7795: fn_009c7795(c); return true;
    case 0x9c77a0: fn_009c77a0(c); return true;
    case 0x9c77a5: fn_009c77a5(c); return true;
    case 0x9c77b0: fn_009c77b0(c); return true;
    case 0x9c77b5: fn_009c77b5(c); return true;
    case 0x9c77c0: fn_009c77c0(c); return true;
    case 0x9c77c5: fn_009c77c5(c); return true;
    case 0x9c77d0: fn_009c77d0(c); return true;
    case 0x9c77d5: fn_009c77d5(c); return true;
    case 0x9c77e0: fn_009c77e0(c); return true;
    case 0x9c77e5: fn_009c77e5(c); return true;
    case 0x9c77f0: fn_009c77f0(c); return true;
    case 0x9c77f5: fn_009c77f5(c); return true;
    case 0x9c7800: fn_009c7800(c); return true;
    case 0x9c7805: fn_009c7805(c); return true;
    case 0x9c7810: fn_009c7810(c); return true;
    case 0x9c7815: fn_009c7815(c); return true;
    case 0x9c7820: fn_009c7820(c); return true;
    case 0x9c7825: fn_009c7825(c); return true;
    case 0x9c7830: fn_009c7830(c); return true;
    case 0x9c7835: fn_009c7835(c); return true;
    case 0x9c7840: fn_009c7840(c); return true;
    case 0x9c7845: fn_009c7845(c); return true;
    case 0x9c7850: fn_009c7850(c); return true;
    case 0x9c7855: fn_009c7855(c); return true;
    case 0x9c7860: fn_009c7860(c); return true;
    case 0x9c7865: fn_009c7865(c); return true;
    case 0x9c7870: fn_009c7870(c); return true;
    case 0x9c7880: fn_009c7880(c); return true;
    case 0x9c7885: fn_009c7885(c); return true;
    case 0x9c7890: fn_009c7890(c); return true;
    case 0x9c7895: fn_009c7895(c); return true;
    case 0x9c78a0: fn_009c78a0(c); return true;
    case 0x9c78a5: fn_009c78a5(c); return true;
    case 0x9c78b0: fn_009c78b0(c); return true;
    case 0x9c78b5: fn_009c78b5(c); return true;
    case 0x9c78c0: fn_009c78c0(c); return true;
    case 0x9c78c5: fn_009c78c5(c); return true;
    case 0x9c78d0: fn_009c78d0(c); return true;
    case 0x9c78d5: fn_009c78d5(c); return true;
    case 0x9c78e0: fn_009c78e0(c); return true;
    case 0x9c78e5: fn_009c78e5(c); return true;
    case 0x9c78f0: fn_009c78f0(c); return true;
    case 0x9c78f5: fn_009c78f5(c); return true;
    case 0x9c7900: fn_009c7900(c); return true;
    case 0x9c7905: fn_009c7905(c); return true;
    case 0x9c7910: fn_009c7910(c); return true;
    case 0x9c7915: fn_009c7915(c); return true;
    case 0x9c7920: fn_009c7920(c); return true;
    case 0x9c7925: fn_009c7925(c); return true;
    case 0x9c7930: fn_009c7930(c); return true;
    case 0x9c7935: fn_009c7935(c); return true;
    case 0x9c7940: fn_009c7940(c); return true;
    case 0x9c7945: fn_009c7945(c); return true;
    case 0x9c7950: fn_009c7950(c); return true;
    case 0x9c7955: fn_009c7955(c); return true;
    case 0x9c7960: fn_009c7960(c); return true;
    case 0x9c7965: fn_009c7965(c); return true;
    case 0x9c7970: fn_009c7970(c); return true;
    case 0x9c7975: fn_009c7975(c); return true;
    case 0x9c7980: fn_009c7980(c); return true;
    case 0x9c7985: fn_009c7985(c); return true;
    case 0x9c7990: fn_009c7990(c); return true;
    case 0x9c7995: fn_009c7995(c); return true;
    case 0x9c79a0: fn_009c79a0(c); return true;
    case 0x9c79a5: fn_009c79a5(c); return true;
    case 0x9c79b0: fn_009c79b0(c); return true;
    case 0x9c79b5: fn_009c79b5(c); return true;
    case 0x9c79c0: fn_009c79c0(c); return true;
    case 0x9c79c5: fn_009c79c5(c); return true;
    case 0x9c79d0: fn_009c79d0(c); return true;
    case 0x9c79e0: fn_009c79e0(c); return true;
    case 0x9c79e5: fn_009c79e5(c); return true;
    case 0x9c79f0: fn_009c79f0(c); return true;
    case 0x9c79f5: fn_009c79f5(c); return true;
    case 0x9c7a00: fn_009c7a00(c); return true;
    case 0x9c7a05: fn_009c7a05(c); return true;
    case 0x9c7a10: fn_009c7a10(c); return true;
    case 0x9c7a15: fn_009c7a15(c); return true;
    case 0x9c7a20: fn_009c7a20(c); return true;
    case 0x9c7a25: fn_009c7a25(c); return true;
    case 0x9c7a30: fn_009c7a30(c); return true;
    case 0x9c7a35: fn_009c7a35(c); return true;
    case 0x9c7a40: fn_009c7a40(c); return true;
    case 0x9c7a45: fn_009c7a45(c); return true;
    case 0x9c7a50: fn_009c7a50(c); return true;
    case 0x9c7a55: fn_009c7a55(c); return true;
    case 0x9c7a60: fn_009c7a60(c); return true;
    case 0x9c7a65: fn_009c7a65(c); return true;
    case 0x9c7a70: fn_009c7a70(c); return true;
    case 0x9c7a75: fn_009c7a75(c); return true;
    case 0x9c7a80: fn_009c7a80(c); return true;
    case 0x9c7a85: fn_009c7a85(c); return true;
    case 0x9c7a90: fn_009c7a90(c); return true;
    case 0x9c7a95: fn_009c7a95(c); return true;
    case 0x9c7aa0: fn_009c7aa0(c); return true;
    case 0x9c7aa5: fn_009c7aa5(c); return true;
    case 0x9c7ab0: fn_009c7ab0(c); return true;
    case 0x9c7ab5: fn_009c7ab5(c); return true;
    case 0x9c7ac0: fn_009c7ac0(c); return true;
    case 0x9c7ac5: fn_009c7ac5(c); return true;
    case 0x9c7ad0: fn_009c7ad0(c); return true;
    case 0x9c7ad5: fn_009c7ad5(c); return true;
    case 0x9c7ae0: fn_009c7ae0(c); return true;
    case 0x9c7ae5: fn_009c7ae5(c); return true;
    case 0x9c7af0: fn_009c7af0(c); return true;
    case 0x9c7af5: fn_009c7af5(c); return true;
    case 0x9c7b00: fn_009c7b00(c); return true;
    case 0x9c7b05: fn_009c7b05(c); return true;
    case 0x9c7b10: fn_009c7b10(c); return true;
    case 0x9c7b15: fn_009c7b15(c); return true;
    case 0x9c7b20: fn_009c7b20(c); return true;
    case 0x9c7b25: fn_009c7b25(c); return true;
    case 0x9c7b30: fn_009c7b30(c); return true;
    case 0x9c7b40: fn_009c7b40(c); return true;
    case 0x9c7b51: fn_009c7b51(c); return true;
    case 0x9c7b5b: fn_009c7b5b(c); return true;
    case 0x9c7b60: fn_009c7b60(c); return true;
    case 0x9c7b65: fn_009c7b65(c); return true;
    case 0x9c7b70: fn_009c7b70(c); return true;
    case 0x9c7b75: fn_009c7b75(c); return true;
    case 0x9c7b80: fn_009c7b80(c); return true;
    case 0x9c7b85: fn_009c7b85(c); return true;
    case 0x9c7b90: fn_009c7b90(c); return true;
    case 0x9c7b95: fn_009c7b95(c); return true;
    case 0x9c7ba0: fn_009c7ba0(c); return true;
    case 0x9c7ba5: fn_009c7ba5(c); return true;
    case 0x9c7bb0: fn_009c7bb0(c); return true;
    case 0x9c7bb5: fn_009c7bb5(c); return true;
    case 0x9c7bc0: fn_009c7bc0(c); return true;
    case 0x9c7bc5: fn_009c7bc5(c); return true;
    case 0x9c7bd0: fn_009c7bd0(c); return true;
    case 0x9c7bd5: fn_009c7bd5(c); return true;
    case 0x9c7be0: fn_009c7be0(c); return true;
    case 0x9c7be5: fn_009c7be5(c); return true;
    case 0x9c7bf0: fn_009c7bf0(c); return true;
    case 0x9c7bf5: fn_009c7bf5(c); return true;
    case 0x9c7c00: fn_009c7c00(c); return true;
    case 0x9c7c05: fn_009c7c05(c); return true;
    case 0x9c7c10: fn_009c7c10(c); return true;
    case 0x9c7c15: fn_009c7c15(c); return true;
    case 0x9c7c20: fn_009c7c20(c); return true;
    case 0x9c7c25: fn_009c7c25(c); return true;
    case 0x9c7c30: fn_009c7c30(c); return true;
    case 0x9c7c35: fn_009c7c35(c); return true;
    case 0x9c7c40: fn_009c7c40(c); return true;
    case 0x9c7c45: fn_009c7c45(c); return true;
    case 0x9c7c50: fn_009c7c50(c); return true;
    case 0x9c7c55: fn_009c7c55(c); return true;
    case 0x9c7c60: fn_009c7c60(c); return true;
    case 0x9c7c65: fn_009c7c65(c); return true;
    case 0x9c7c70: fn_009c7c70(c); return true;
    case 0x9c7c75: fn_009c7c75(c); return true;
    case 0x9c7c80: fn_009c7c80(c); return true;
    case 0x9c7c85: fn_009c7c85(c); return true;
    case 0x9c7c90: fn_009c7c90(c); return true;
    case 0x9c7c95: fn_009c7c95(c); return true;
    case 0x9c7ca0: fn_009c7ca0(c); return true;
    case 0x9c7ca5: fn_009c7ca5(c); return true;
    case 0x9c7cb0: fn_009c7cb0(c); return true;
    case 0x9c7cc0: fn_009c7cc0(c); return true;
    case 0x9c7cd0: fn_009c7cd0(c); return true;
    case 0x9c7ce9: fn_009c7ce9(c); return true;
    case 0x9c7cf0: fn_009c7cf0(c); return true;
    case 0x9c7d00: fn_009c7d00(c); return true;
    case 0x9c7d10: fn_009c7d10(c); return true;
    case 0x9c7d24: fn_009c7d24(c); return true;
    case 0x9c7d2e: fn_009c7d2e(c); return true;
    case 0x9c7d30: fn_009c7d30(c); return true;
    case 0x9c7d40: fn_009c7d40(c); return true;
    case 0x9c7d50: fn_009c7d50(c); return true;
    case 0x9c7d60: fn_009c7d60(c); return true;
    case 0x9c7d70: fn_009c7d70(c); return true;
    case 0x9c7d80: fn_009c7d80(c); return true;
    case 0x9c7d90: fn_009c7d90(c); return true;
    case 0x9c7da0: fn_009c7da0(c); return true;
    case 0x9c7db4: fn_009c7db4(c); return true;
    case 0x9c7dc0: fn_009c7dc0(c); return true;
    case 0x9c7dd0: fn_009c7dd0(c); return true;
    case 0x9c7de0: fn_009c7de0(c); return true;
    case 0x9c7df0: fn_009c7df0(c); return true;
    case 0x9c7e00: fn_009c7e00(c); return true;
    case 0x9c7e10: fn_009c7e10(c); return true;
    case 0x9c7e20: fn_009c7e20(c); return true;
    case 0x9c7e30: fn_009c7e30(c); return true;
    case 0x9c7e40: fn_009c7e40(c); return true;
    case 0x9c7e50: fn_009c7e50(c); return true;
    case 0x9c7e60: fn_009c7e60(c); return true;
    case 0x9c7e70: fn_009c7e70(c); return true;
    case 0x9c7e80: fn_009c7e80(c); return true;
    case 0x9c7e90: fn_009c7e90(c); return true;
    case 0x9c7ea0: fn_009c7ea0(c); return true;
    case 0x9c7eb0: fn_009c7eb0(c); return true;
    case 0x9c7ec0: fn_009c7ec0(c); return true;
    case 0x9c7ed0: fn_009c7ed0(c); return true;
    case 0x9c7ee0: fn_009c7ee0(c); return true;
    case 0x9c7ef0: fn_009c7ef0(c); return true;
    case 0x9c7f00: fn_009c7f00(c); return true;
    case 0x9c7f10: fn_009c7f10(c); return true;
    case 0x9c7f20: fn_009c7f20(c); return true;
    case 0x9c7f30: fn_009c7f30(c); return true;
    case 0x9c7f40: fn_009c7f40(c); return true;
    case 0x9c7f50: fn_009c7f50(c); return true;
    case 0x9c7f60: fn_009c7f60(c); return true;
    case 0x9c7f70: fn_009c7f70(c); return true;
    case 0x9c7f84: fn_009c7f84(c); return true;
    case 0x9c7f90: fn_009c7f90(c); return true;
    case 0x9c7f9a: fn_009c7f9a(c); return true;
    case 0x9c7fa0: fn_009c7fa0(c); return true;
    case 0x9c7fb0: fn_009c7fb0(c); return true;
    case 0x9c7fc9: fn_009c7fc9(c); return true;
    case 0x9c7fd0: fn_009c7fd0(c); return true;
    case 0x9c7fe4: fn_009c7fe4(c); return true;
    case 0x9c7ff0: fn_009c7ff0(c); return true;
    case 0x9c8001: fn_009c8001(c); return true;
    case 0x9c8010: fn_009c8010(c); return true;
    case 0x9c8024: fn_009c8024(c); return true;
    case 0x9c8030: fn_009c8030(c); return true;
    case 0x9c8044: fn_009c8044(c); return true;
    case 0x9c8050: fn_009c8050(c); return true;
    case 0x9c8064: fn_009c8064(c); return true;
    case 0x9c8070: fn_009c8070(c); return true;
    case 0x9c8084: fn_009c8084(c); return true;
    case 0x9c8090: fn_009c8090(c); return true;
    case 0x9c809b: fn_009c809b(c); return true;
    case 0x9c80a5: fn_009c80a5(c); return true;
    case 0x9c80b0: fn_009c80b0(c); return true;
    case 0x9c80ba: fn_009c80ba(c); return true;
    case 0x9c80c0: fn_009c80c0(c); return true;
    case 0x9c80d4: fn_009c80d4(c); return true;
    case 0x9c80e0: fn_009c80e0(c); return true;
    case 0x9c80f4: fn_009c80f4(c); return true;
    case 0x9c8100: fn_009c8100(c); return true;
    case 0x9c8114: fn_009c8114(c); return true;
    case 0x9c8120: fn_009c8120(c); return true;
    case 0x9c8134: fn_009c8134(c); return true;
    case 0x9c8140: fn_009c8140(c); return true;
    case 0x9c8150: fn_009c8150(c); return true;
    case 0x9c8164: fn_009c8164(c); return true;
    case 0x9c8170: fn_009c8170(c); return true;
    case 0x9c8184: fn_009c8184(c); return true;
    case 0x9c8190: fn_009c8190(c); return true;
    case 0x9c81a4: fn_009c81a4(c); return true;
    case 0x9c81b0: fn_009c81b0(c); return true;
    case 0x9c81c4: fn_009c81c4(c); return true;
    case 0x9c81d0: fn_009c81d0(c); return true;
    case 0x9c81d5: fn_009c81d5(c); return true;
    case 0x9c81e0: fn_009c81e0(c); return true;
    case 0x9c81e5: fn_009c81e5(c); return true;
    case 0x9c81f0: fn_009c81f0(c); return true;
    case 0x9c81f5: fn_009c81f5(c); return true;
    case 0x9c8200: fn_009c8200(c); return true;
    case 0x9c8205: fn_009c8205(c); return true;
    case 0x9c8210: fn_009c8210(c); return true;
    case 0x9c8215: fn_009c8215(c); return true;
    case 0x9c8220: fn_009c8220(c); return true;
    case 0x9c8225: fn_009c8225(c); return true;
    case 0x9c8230: fn_009c8230(c); return true;
    case 0x9c8235: fn_009c8235(c); return true;
    case 0x9c8240: fn_009c8240(c); return true;
    case 0x9c8245: fn_009c8245(c); return true;
    case 0x9c8250: fn_009c8250(c); return true;
    case 0x9c8255: fn_009c8255(c); return true;
    case 0x9c8260: fn_009c8260(c); return true;
    case 0x9c8265: fn_009c8265(c); return true;
    case 0x9c8270: fn_009c8270(c); return true;
    case 0x9c8275: fn_009c8275(c); return true;
    case 0x9c8280: fn_009c8280(c); return true;
    case 0x9c8285: fn_009c8285(c); return true;
    case 0x9c8290: fn_009c8290(c); return true;
    case 0x9c8295: fn_009c8295(c); return true;
    case 0x9c82a0: fn_009c82a0(c); return true;
    case 0x9c82a5: fn_009c82a5(c); return true;
    case 0x9c82b0: fn_009c82b0(c); return true;
    case 0x9c82b5: fn_009c82b5(c); return true;
    case 0x9c82c0: fn_009c82c0(c); return true;
    case 0x9c82c5: fn_009c82c5(c); return true;
    case 0x9c82d0: fn_009c82d0(c); return true;
    case 0x9c82d5: fn_009c82d5(c); return true;
    case 0x9c82e0: fn_009c82e0(c); return true;
    case 0x9c82e5: fn_009c82e5(c); return true;
    case 0x9c82f0: fn_009c82f0(c); return true;
    case 0x9c82f5: fn_009c82f5(c); return true;
    case 0x9c8300: fn_009c8300(c); return true;
    case 0x9c8305: fn_009c8305(c); return true;
    case 0x9c8310: fn_009c8310(c); return true;
    case 0x9c8315: fn_009c8315(c); return true;
    case 0x9c8320: fn_009c8320(c); return true;
    case 0x9c8330: fn_009c8330(c); return true;
    case 0x9c8335: fn_009c8335(c); return true;
    case 0x9c8340: fn_009c8340(c); return true;
    case 0x9c8345: fn_009c8345(c); return true;
    case 0x9c8350: fn_009c8350(c); return true;
    case 0x9c8355: fn_009c8355(c); return true;
    case 0x9c8360: fn_009c8360(c); return true;
    case 0x9c8365: fn_009c8365(c); return true;
    case 0x9c8370: fn_009c8370(c); return true;
    case 0x9c8375: fn_009c8375(c); return true;
    case 0x9c8380: fn_009c8380(c); return true;
    case 0x9c8385: fn_009c8385(c); return true;
    case 0x9c8390: fn_009c8390(c); return true;
    case 0x9c8395: fn_009c8395(c); return true;
    case 0x9c83a0: fn_009c83a0(c); return true;
    case 0x9c83a5: fn_009c83a5(c); return true;
    case 0x9c83b0: fn_009c83b0(c); return true;
    case 0x9c83b5: fn_009c83b5(c); return true;
    case 0x9c83c0: fn_009c83c0(c); return true;
    case 0x9c83c5: fn_009c83c5(c); return true;
    case 0x9c83d0: fn_009c83d0(c); return true;
    case 0x9c83d5: fn_009c83d5(c); return true;
    case 0x9c83e0: fn_009c83e0(c); return true;
    case 0x9c83e5: fn_009c83e5(c); return true;
    case 0x9c83f0: fn_009c83f0(c); return true;
    case 0x9c83f5: fn_009c83f5(c); return true;
    case 0x9c8400: fn_009c8400(c); return true;
    case 0x9c8405: fn_009c8405(c); return true;
    case 0x9c8410: fn_009c8410(c); return true;
    case 0x9c8415: fn_009c8415(c); return true;
    case 0x9c8420: fn_009c8420(c); return true;
    case 0x9c8425: fn_009c8425(c); return true;
    case 0x9c8430: fn_009c8430(c); return true;
    case 0x9c8435: fn_009c8435(c); return true;
    case 0x9c8440: fn_009c8440(c); return true;
    case 0x9c8445: fn_009c8445(c); return true;
    case 0x9c8450: fn_009c8450(c); return true;
    case 0x9c8455: fn_009c8455(c); return true;
    case 0x9c8460: fn_009c8460(c); return true;
    case 0x9c8465: fn_009c8465(c); return true;
    case 0x9c8470: fn_009c8470(c); return true;
    case 0x9c8475: fn_009c8475(c); return true;
    case 0x9c8480: fn_009c8480(c); return true;
    case 0x9c8490: fn_009c8490(c); return true;
    case 0x9c8495: fn_009c8495(c); return true;
    case 0x9c84a0: fn_009c84a0(c); return true;
    case 0x9c84a5: fn_009c84a5(c); return true;
    case 0x9c84b0: fn_009c84b0(c); return true;
    case 0x9c84b5: fn_009c84b5(c); return true;
    case 0x9c84c0: fn_009c84c0(c); return true;
    case 0x9c84c5: fn_009c84c5(c); return true;
    case 0x9c84d0: fn_009c84d0(c); return true;
    case 0x9c84d5: fn_009c84d5(c); return true;
    case 0x9c84e0: fn_009c84e0(c); return true;
    case 0x9c84e5: fn_009c84e5(c); return true;
    case 0x9c84f0: fn_009c84f0(c); return true;
    case 0x9c84f5: fn_009c84f5(c); return true;
    case 0x9c8500: fn_009c8500(c); return true;
    case 0x9c8505: fn_009c8505(c); return true;
    case 0x9c8510: fn_009c8510(c); return true;
    case 0x9c8515: fn_009c8515(c); return true;
    case 0x9c8520: fn_009c8520(c); return true;
    case 0x9c8525: fn_009c8525(c); return true;
    case 0x9c8530: fn_009c8530(c); return true;
    case 0x9c8535: fn_009c8535(c); return true;
    case 0x9c8540: fn_009c8540(c); return true;
    case 0x9c8545: fn_009c8545(c); return true;
    case 0x9c8550: fn_009c8550(c); return true;
    case 0x9c8555: fn_009c8555(c); return true;
    case 0x9c8560: fn_009c8560(c); return true;
    case 0x9c8565: fn_009c8565(c); return true;
    case 0x9c8570: fn_009c8570(c); return true;
    case 0x9c8575: fn_009c8575(c); return true;
    case 0x9c8580: fn_009c8580(c); return true;
    case 0x9c8585: fn_009c8585(c); return true;
    case 0x9c8590: fn_009c8590(c); return true;
    case 0x9c8595: fn_009c8595(c); return true;
    case 0x9c85a0: fn_009c85a0(c); return true;
    case 0x9c85a5: fn_009c85a5(c); return true;
    case 0x9c85b0: fn_009c85b0(c); return true;
    case 0x9c85b5: fn_009c85b5(c); return true;
    case 0x9c85c0: fn_009c85c0(c); return true;
    case 0x9c85c5: fn_009c85c5(c); return true;
    case 0x9c85d0: fn_009c85d0(c); return true;
    case 0x9c85d5: fn_009c85d5(c); return true;
    case 0x9c85e0: fn_009c85e0(c); return true;
    case 0x9c85f0: fn_009c85f0(c); return true;
    case 0x9c8610: fn_009c8610(c); return true;
    case 0x9c8640: fn_009c8640(c); return true;
    case 0x9c8645: fn_009c8645(c); return true;
    case 0x9c8650: fn_009c8650(c); return true;
    case 0x9c8655: fn_009c8655(c); return true;
    case 0x9c8660: fn_009c8660(c); return true;
    case 0x9c8665: fn_009c8665(c); return true;
    case 0x9c8670: fn_009c8670(c); return true;
    case 0x9c8675: fn_009c8675(c); return true;
    case 0x9c8680: fn_009c8680(c); return true;
    case 0x9c8685: fn_009c8685(c); return true;
    case 0x9c8690: fn_009c8690(c); return true;
    case 0x9c8695: fn_009c8695(c); return true;
    case 0x9c86a0: fn_009c86a0(c); return true;
    case 0x9c86a5: fn_009c86a5(c); return true;
    case 0x9c86b0: fn_009c86b0(c); return true;
    case 0x9c86b5: fn_009c86b5(c); return true;
    case 0x9c86c0: fn_009c86c0(c); return true;
    case 0x9c86c5: fn_009c86c5(c); return true;
    case 0x9c86d0: fn_009c86d0(c); return true;
    case 0x9c86d5: fn_009c86d5(c); return true;
    case 0x9c86e0: fn_009c86e0(c); return true;
    case 0x9c86e5: fn_009c86e5(c); return true;
    case 0x9c86f0: fn_009c86f0(c); return true;
    case 0x9c86f5: fn_009c86f5(c); return true;
    case 0x9c8700: fn_009c8700(c); return true;
    case 0x9c8705: fn_009c8705(c); return true;
    case 0x9c8710: fn_009c8710(c); return true;
    case 0x9c8715: fn_009c8715(c); return true;
    case 0x9c8720: fn_009c8720(c); return true;
    case 0x9c8725: fn_009c8725(c); return true;
    case 0x9c8730: fn_009c8730(c); return true;
    case 0x9c8735: fn_009c8735(c); return true;
    case 0x9c8740: fn_009c8740(c); return true;
    case 0x9c8745: fn_009c8745(c); return true;
    case 0x9c8750: fn_009c8750(c); return true;
    case 0x9c8755: fn_009c8755(c); return true;
    case 0x9c8760: fn_009c8760(c); return true;
    case 0x9c8765: fn_009c8765(c); return true;
    case 0x9c8770: fn_009c8770(c); return true;
    case 0x9c8775: fn_009c8775(c); return true;
    case 0x9c8780: fn_009c8780(c); return true;
    case 0x9c8785: fn_009c8785(c); return true;
    case 0x9c8790: fn_009c8790(c); return true;
    case 0x9c87a0: fn_009c87a0(c); return true;
    case 0x9c87a5: fn_009c87a5(c); return true;
    case 0x9c87b0: fn_009c87b0(c); return true;
    case 0x9c87b5: fn_009c87b5(c); return true;
    case 0x9c87c0: fn_009c87c0(c); return true;
    case 0x9c87c5: fn_009c87c5(c); return true;
    case 0x9c87d0: fn_009c87d0(c); return true;
    case 0x9c87d5: fn_009c87d5(c); return true;
    case 0x9c87e0: fn_009c87e0(c); return true;
    case 0x9c87e5: fn_009c87e5(c); return true;
    case 0x9c87f0: fn_009c87f0(c); return true;
    case 0x9c87f5: fn_009c87f5(c); return true;
    case 0x9c8800: fn_009c8800(c); return true;
    case 0x9c8805: fn_009c8805(c); return true;
    case 0x9c8810: fn_009c8810(c); return true;
    case 0x9c8815: fn_009c8815(c); return true;
    case 0x9c8820: fn_009c8820(c); return true;
    case 0x9c8825: fn_009c8825(c); return true;
    case 0x9c8830: fn_009c8830(c); return true;
    case 0x9c8835: fn_009c8835(c); return true;
    case 0x9c8840: fn_009c8840(c); return true;
    case 0x9c8845: fn_009c8845(c); return true;
    case 0x9c8850: fn_009c8850(c); return true;
    case 0x9c8855: fn_009c8855(c); return true;
    case 0x9c8860: fn_009c8860(c); return true;
    case 0x9c8865: fn_009c8865(c); return true;
    case 0x9c8870: fn_009c8870(c); return true;
    case 0x9c8875: fn_009c8875(c); return true;
    case 0x9c8880: fn_009c8880(c); return true;
    case 0x9c8885: fn_009c8885(c); return true;
    case 0x9c8890: fn_009c8890(c); return true;
    case 0x9c8895: fn_009c8895(c); return true;
    case 0x9c88a0: fn_009c88a0(c); return true;
    case 0x9c88a5: fn_009c88a5(c); return true;
    case 0x9c88b0: fn_009c88b0(c); return true;
    case 0x9c88b5: fn_009c88b5(c); return true;
    case 0x9c88c0: fn_009c88c0(c); return true;
    case 0x9c88c5: fn_009c88c5(c); return true;
    case 0x9c88d0: fn_009c88d0(c); return true;
    case 0x9c88d5: fn_009c88d5(c); return true;
    case 0x9c88e0: fn_009c88e0(c); return true;
    case 0x9c88e5: fn_009c88e5(c); return true;
    case 0x9c88f0: fn_009c88f0(c); return true;
    case 0x9c8900: fn_009c8900(c); return true;
    case 0x9c8930: fn_009c8930(c); return true;
    case 0x9c8935: fn_009c8935(c); return true;
    case 0x9c8940: fn_009c8940(c); return true;
    case 0x9c8945: fn_009c8945(c); return true;
    case 0x9c8950: fn_009c8950(c); return true;
    case 0x9c8955: fn_009c8955(c); return true;
    case 0x9c8960: fn_009c8960(c); return true;
    case 0x9c8965: fn_009c8965(c); return true;
    case 0x9c8970: fn_009c8970(c); return true;
    case 0x9c8975: fn_009c8975(c); return true;
    case 0x9c8980: fn_009c8980(c); return true;
    case 0x9c8985: fn_009c8985(c); return true;
    case 0x9c8990: fn_009c8990(c); return true;
    case 0x9c8995: fn_009c8995(c); return true;
    case 0x9c89a0: fn_009c89a0(c); return true;
    case 0x9c89a5: fn_009c89a5(c); return true;
    case 0x9c89b0: fn_009c89b0(c); return true;
    case 0x9c89b5: fn_009c89b5(c); return true;
    case 0x9c89c0: fn_009c89c0(c); return true;
    case 0x9c89c5: fn_009c89c5(c); return true;
    case 0x9c89d0: fn_009c89d0(c); return true;
    case 0x9c89d5: fn_009c89d5(c); return true;
    case 0x9c89e0: fn_009c89e0(c); return true;
    case 0x9c89e5: fn_009c89e5(c); return true;
    case 0x9c89f0: fn_009c89f0(c); return true;
    case 0x9c89f5: fn_009c89f5(c); return true;
    case 0x9c8a00: fn_009c8a00(c); return true;
    case 0x9c8a05: fn_009c8a05(c); return true;
    case 0x9c8a10: fn_009c8a10(c); return true;
    case 0x9c8a15: fn_009c8a15(c); return true;
    case 0x9c8a20: fn_009c8a20(c); return true;
    case 0x9c8a25: fn_009c8a25(c); return true;
    case 0x9c8a30: fn_009c8a30(c); return true;
    case 0x9c8a35: fn_009c8a35(c); return true;
    case 0x9c8a40: fn_009c8a40(c); return true;
    case 0x9c8a45: fn_009c8a45(c); return true;
    case 0x9c8a50: fn_009c8a50(c); return true;
    case 0x9c8a55: fn_009c8a55(c); return true;
    case 0x9c8a60: fn_009c8a60(c); return true;
    case 0x9c8a65: fn_009c8a65(c); return true;
    case 0x9c8a70: fn_009c8a70(c); return true;
    case 0x9c8a75: fn_009c8a75(c); return true;
    case 0x9c8a80: fn_009c8a80(c); return true;
    case 0x9c8a90: fn_009c8a90(c); return true;
    case 0x9c8a95: fn_009c8a95(c); return true;
    case 0x9c8aa0: fn_009c8aa0(c); return true;
    case 0x9c8aa5: fn_009c8aa5(c); return true;
    case 0x9c8ab0: fn_009c8ab0(c); return true;
    case 0x9c8ab5: fn_009c8ab5(c); return true;
    case 0x9c8ac0: fn_009c8ac0(c); return true;
    case 0x9c8ac5: fn_009c8ac5(c); return true;
    case 0x9c8ad0: fn_009c8ad0(c); return true;
    case 0x9c8ad5: fn_009c8ad5(c); return true;
    case 0x9c8ae0: fn_009c8ae0(c); return true;
    case 0x9c8ae5: fn_009c8ae5(c); return true;
    case 0x9c8af0: fn_009c8af0(c); return true;
    case 0x9c8af5: fn_009c8af5(c); return true;
    case 0x9c8b00: fn_009c8b00(c); return true;
    default: return false;
    }
}
