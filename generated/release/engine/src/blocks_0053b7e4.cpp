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
__attribute__((noinline)) void fn_0093b7e4(X86 *RECOMP_CTX c) {
    {   /* 0093b7e4 ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    c->eip = 0x93b7e4u; recomp_jump(c, 0x93b7e7u); return;
}
__attribute__((noinline)) void fn_0093b7e7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093b7e7 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093b7ea POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b7eb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093b7ec MOV dword ptr FS:[0x0],ECX */
    {   /* 0093b7f3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093b7f4 MOV ESP,EBP */
    {   /* 0093b7f6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093b7f7 RET 0xc */
}
__attribute__((noinline)) void fn_0093b800(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[1]);  /* 0093b800 MOV ECX,dword ptr [ECX] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x21u))) & 0xffu);  /* 0093b802 MOV AL,byte ptr [ECX + 0x21] */
    {   /* 0093b805 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93b807u; recomp_jump(c, 0x93b80eu); return; }  /* 0093b807 JE 0x93b80e */
    c->eip = 0x93b807u; recomp_jump(c, 0x93b809u); return;
}
__attribute__((noinline)) void fn_0093b809(X86 *RECOMP_CTX c) {
    c->eip = 0x93b809u; recomp_jump(c, 0x94fc30u); return;  /* 0093b809 JMP 0x94fc30 */
}
__attribute__((noinline)) void fn_0093b80e(X86 *RECOMP_CTX c) {
    {   /* 0093b80e PUSH 0x3a */
        uint32_t v_ = 0x3au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b810 PUSH 0xa5f8fc */
        uint32_t v_ = 0xa5f8fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093b815 MOV ECX,0xad2ca8 */
    {   /* 0093b81a CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b81fu);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93b81au; recomp_jump(c, 0x93b81fu); return;
}
__attribute__((noinline)) void fn_0093b81f(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093b81f RET */
}
__attribute__((noinline)) void fn_0093b820(X86 *RECOMP_CTX c) {
    {   /* 0093b820 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093b821 MOV EBP,ESP */
    {   /* 0093b823 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b825 PUSH 0x9966b0 */
        uint32_t v_ = 0x9966b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093b82a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093b830 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093b831 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093b838 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[1] = rd32(c->r[1]);  /* 0093b83b MOV ECX,dword ptr [ECX] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x21u))) & 0xffu);  /* 0093b83d MOV AL,byte ptr [ECX + 0x21] */
    {   /* 0093b840 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093b842 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b843 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b844 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093b845 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093b848 MOV dword ptr [EBP + -0x4],0x0 */
    if (c->eflags_zf) { c->eip = 0x93b84fu; recomp_jump(c, 0x93b8a5u); return; }  /* 0093b84f JE 0x93b8a5 */
    c->eip = 0x93b84fu; recomp_jump(c, 0x93b851u); return;
}
__attribute__((noinline)) void fn_0093b851(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0x8u)));  /* 0093b851 FLD float ptr [EBP + 0x8] */
    {   /* 0093b854 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093b85a FNSTSW AX */
    {   /* 0093b85c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93b85fu; recomp_jump(c, 0x93b881u); return; }  /* 0093b85f JNE 0x93b881 */
    c->eip = 0x93b85fu; recomp_jump(c, 0x93b861u); return;
}
__attribute__((noinline)) void fn_0093b861(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0093b861 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0093b864 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0093b867 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b868 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b869 CALL 0x94f9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b86eu);
        recomp_call(c, 0x94f9d0u);
    }
    c->eip = 0x93b869u; recomp_jump(c, 0x93b86eu); return;
}
__attribute__((noinline)) void fn_0093b86e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093b86e MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093b871 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093b878 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b879 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093b87a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093b87b MOV ESP,EBP */
    {   /* 0093b87d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093b87e RET 0x8 */
}
__attribute__((noinline)) void fn_0093b881(X86 *RECOMP_CTX c) {
    {   /* 0093b881 PUSH 0x3c */
        uint32_t v_ = 0x3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b883 PUSH 0xa5f9a0 */
        uint32_t v_ = 0xa5f9a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x93b883u; recomp_jump(c, 0x93b888u); return;
}
__attribute__((noinline)) void fn_0093b888(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad2ca8u;  /* 0093b888 MOV ECX,0xad2ca8 */
    {   /* 0093b88d CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b892u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93b88du; recomp_jump(c, 0x93b892u); return;
}
__attribute__((noinline)) void fn_0093b892(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093b892 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093b895 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b896 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093b897 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093b89e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093b89f MOV ESP,EBP */
    {   /* 0093b8a1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093b8a2 RET 0x8 */
}
__attribute__((noinline)) void fn_0093b8a5(X86 *RECOMP_CTX c) {
    {   /* 0093b8a5 PUSH 0x47 */
        uint32_t v_ = 0x47u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b8a7 PUSH 0xa5f958 */
        uint32_t v_ = 0xa5f958u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x93b8acu; recomp_jump(c, 0x93b888u); return;  /* 0093b8ac JMP 0x93b888 */
}
__attribute__((noinline)) void fn_0093b940(X86 *RECOMP_CTX c) {
    {   /* 0093b940 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093b941 MOV EBP,ESP */
    {   /* 0093b943 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b945 PUSH 0x9966d0 */
        uint32_t v_ = 0x9966d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093b94a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093b950 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093b951 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093b958 SUB ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    c->r[0] = rd32(c->r[1]);  /* 0093b95b MOV EAX,dword ptr [ECX] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x21u))) & 0xffu);  /* 0093b95d MOV CL,byte ptr [EAX + 0x21] */
    {   /* 0093b960 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b961 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b962 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093b964 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093b966 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093b967 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[6]));  /* 0093b96a MOV dword ptr [EBP + -0x14],ESI */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[6]));  /* 0093b96d MOV dword ptr [EBP + -0x4],ESI */
    if (c->eflags_zf) { c->eip = 0x93b970u; recomp_jump(c, 0x93b988u); return; }  /* 0093b970 JE 0x93b988 */
    c->eip = 0x93b970u; recomp_jump(c, 0x93b972u); return;
}
__attribute__((noinline)) void fn_0093b972(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[0] + 0x48u));  /* 0093b972 MOV ESI,dword ptr [EAX + 0x48] */
    c->r[0] = c->r[6];  /* 0093b975 MOV EAX,ESI */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093b977 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093b97a MOV dword ptr FS:[0x0],ECX */
    {   /* 0093b981 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b982 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093b983 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093b984 MOV ESP,EBP */
    {   /* 0093b986 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093b987 RET */
}
__attribute__((noinline)) void fn_0093b988(X86 *RECOMP_CTX c) {
    {   /* 0093b988 PUSH 0x47 */
        uint32_t v_ = 0x47u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093b98a PUSH 0xa5f958 */
        uint32_t v_ = 0xa5f958u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093b98f MOV ECX,0xad2ca8 */
    {   /* 0093b994 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93b999u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93b994u; recomp_jump(c, 0x93b999u); return;
}
__attribute__((noinline)) void fn_0093b999(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0093b999 MOV EAX,ESI */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093b99b MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093b99e MOV dword ptr FS:[0x0],ECX */
    {   /* 0093b9a5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093b9a6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093b9a7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093b9a8 MOV ESP,EBP */
    {   /* 0093b9aa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093b9ab RET */
}
__attribute__((noinline)) void fn_0093ba50(X86 *RECOMP_CTX c) {
    {   /* 0093ba50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093ba51 MOV EBP,ESP */
    {   /* 0093ba53 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ba55 PUSH 0x9966f0 */
        uint32_t v_ = 0x9966f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093ba5a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093ba60 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093ba61 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093ba68 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x45u))) & 0xffu);  /* 0093ba6b MOV AL,byte ptr [ECX + 0x45] */
    {   /* 0093ba6e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093ba70 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ba71 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ba72 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093ba73 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093ba76 MOV dword ptr [EBP + -0x4],0x0 */
    if (!c->eflags_zf) { c->eip = 0x93ba7du; recomp_jump(c, 0x93baa6u); return; }  /* 0093ba7d JNE 0x93baa6 */
    c->eip = 0x93ba7du; recomp_jump(c, 0x93ba7fu); return;
}
__attribute__((noinline)) void fn_0093ba7f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093ba7f MOV EAX,dword ptr [EBP + 0x8] */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 0093ba82 MOV ESI,dword ptr [ECX + 0x4] */
    {   /* 0093ba85 CMP EAX,0x1 */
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0093ba88 SETE DL */
    wr8((c->r[6] + 0x9u), (uint8_t)((uint8_t)c->r[2]));  /* 0093ba8b MOV byte ptr [ESI + 0x9],DL */
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 0093ba8e MOV ECX,dword ptr [ECX + 0xc] */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0093ba91 MOV dword ptr [ECX],EAX */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093ba93 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093ba96 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093ba9d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093ba9e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093ba9f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093baa0 MOV ESP,EBP */
    {   /* 0093baa2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093baa3 RET 0x4 */
}
__attribute__((noinline)) void fn_0093baa6(X86 *RECOMP_CTX c) {
    {   /* 0093baa6 PUSH 0x47 */
        uint32_t v_ = 0x47u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093baa8 PUSH 0xa5fa08 */
        uint32_t v_ = 0xa5fa08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093baad MOV ECX,0xad2ca8 */
    {   /* 0093bab2 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93bab7u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93bab2u; recomp_jump(c, 0x93bab7u); return;
}
__attribute__((noinline)) void fn_0093bab7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093bab7 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093baba POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093babb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093babc MOV dword ptr FS:[0x0],ECX */
    {   /* 0093bac3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093bac4 MOV ESP,EBP */
    {   /* 0093bac6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093bac7 RET 0x4 */
}
__attribute__((noinline)) void fn_0093bb50(X86 *RECOMP_CTX c) {
    {   /* 0093bb50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093bb51 MOV EBP,ESP */
    {   /* 0093bb53 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bb55 PUSH 0x996710 */
        uint32_t v_ = 0x996710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093bb5a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093bb60 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093bb61 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093bb68 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x45u))) & 0xffu);  /* 0093bb6b MOV AL,byte ptr [ECX + 0x45] */
    {   /* 0093bb6e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093bb70 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bb71 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bb72 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093bb73 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093bb76 MOV dword ptr [EBP + -0x4],0x0 */
    if (!c->eflags_zf) { c->eip = 0x93bb7du; recomp_jump(c, 0x93bba6u); return; }  /* 0093bb7d JNE 0x93bba6 */
    c->eip = 0x93bb7du; recomp_jump(c, 0x93bb7fu); return;
}
__attribute__((noinline)) void fn_0093bb7f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093bb7f MOV EAX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 0093bb82 MOV EDX,dword ptr [ECX + 0xc] */
    wr32((c->r[2] + 0x38u), (uint32_t)(c->r[0]));  /* 0093bb85 MOV dword ptr [EDX + 0x38],EAX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0093bb88 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0093bb8b CMP EAX,0x1 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0093bb8e SETE AL */
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 0093bb91 MOV byte ptr [ECX],AL */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093bb93 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093bb96 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093bb9d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093bb9e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093bb9f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093bba0 MOV ESP,EBP */
    {   /* 0093bba2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093bba3 RET 0x4 */
}
__attribute__((noinline)) void fn_0093bba6(X86 *RECOMP_CTX c) {
    {   /* 0093bba6 PUSH 0x45 */
        uint32_t v_ = 0x45u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bba8 PUSH 0xa5fa78 */
        uint32_t v_ = 0xa5fa78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093bbad MOV ECX,0xad2ca8 */
    {   /* 0093bbb2 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93bbb7u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93bbb2u; recomp_jump(c, 0x93bbb7u); return;
}
__attribute__((noinline)) void fn_0093bbb7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093bbb7 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093bbba POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093bbbb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093bbbc MOV dword ptr FS:[0x0],ECX */
    {   /* 0093bbc3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093bbc4 MOV ESP,EBP */
    {   /* 0093bbc6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093bbc7 RET 0x4 */
}
__attribute__((noinline)) void fn_0093bc50(X86 *RECOMP_CTX c) {
    {   /* 0093bc50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093bc51 MOV EBP,ESP */
    {   /* 0093bc53 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bc55 PUSH 0x996730 */
        uint32_t v_ = 0x996730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093bc5a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093bc60 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093bc61 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093bc68 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x45u))) & 0xffu);  /* 0093bc6b MOV AL,byte ptr [ECX + 0x45] */
    {   /* 0093bc6e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093bc70 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bc71 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bc72 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093bc73 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093bc76 MOV dword ptr [EBP + -0x4],0x0 */
    if (!c->eflags_zf) { c->eip = 0x93bc7du; recomp_jump(c, 0x93bca7u); return; }  /* 0093bc7d JNE 0x93bca7 */
    c->eip = 0x93bc7du; recomp_jump(c, 0x93bc7fu); return;
}
__attribute__((noinline)) void fn_0093bc7f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093bc7f MOV EAX,dword ptr [EBP + 0x8] */
    c->r[6] = rd32((c->r[1] + 0x60u));  /* 0093bc82 MOV ESI,dword ptr [ECX + 0x60] */
    {   /* 0093bc85 CMP EAX,0x1 */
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0093bc88 SETE DL */
    wr8((c->r[6] + 0x9u), (uint8_t)((uint8_t)c->r[2]));  /* 0093bc8b MOV byte ptr [ESI + 0x9],DL */
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 0093bc8e MOV ECX,dword ptr [ECX + 0xc] */
    wr32((c->r[1] + 0x78u), (uint32_t)(c->r[0]));  /* 0093bc91 MOV dword ptr [ECX + 0x78],EAX */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093bc94 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093bc97 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093bc9e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093bc9f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093bca0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093bca1 MOV ESP,EBP */
    {   /* 0093bca3 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093bca4 RET 0x4 */
}
__attribute__((noinline)) void fn_0093bca7(X86 *RECOMP_CTX c) {
    {   /* 0093bca7 PUSH 0x46 */
        uint32_t v_ = 0x46u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bca9 PUSH 0xa5fae8 */
        uint32_t v_ = 0xa5fae8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093bcae MOV ECX,0xad2ca8 */
    {   /* 0093bcb3 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93bcb8u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93bcb3u; recomp_jump(c, 0x93bcb8u); return;
}
__attribute__((noinline)) void fn_0093bcb8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093bcb8 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093bcbb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093bcbc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093bcbd MOV dword ptr FS:[0x0],ECX */
    {   /* 0093bcc4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093bcc5 MOV ESP,EBP */
    {   /* 0093bcc7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093bcc8 RET 0x4 */
}
__attribute__((noinline)) void fn_0093bd50(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0093bd50 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0093bd54 SUB ESP,0xc */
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
    {   /* 0093bd57 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93bd59u; recomp_jump(c, 0x93bdabu); return; }  /* 0093bd59 JE 0x93bdab */
    c->eip = 0x93bd59u; recomp_jump(c, 0x93bd5bu); return;
}
__attribute__((noinline)) void fn_0093bd5b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0093bd5b MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0093bd5f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93bd61u; recomp_jump(c, 0x93bdabu); return; }  /* 0093bd61 JE 0x93bdab */
    c->eip = 0x93bd61u; recomp_jump(c, 0x93bd63u); return;
}
__attribute__((noinline)) void fn_0093bd63(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb53d88u);  /* 0093bd63 MOV EDX,dword ptr [0xb53d88] */
    {   /* 0093bd69 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(0xad2dccu);  /* 0093bd6a MOV EBX,dword ptr [0xad2dcc] */
    {   /* 0093bd70 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(0xad2dd0u);  /* 0093bd71 MOV EBP,dword ptr [0xad2dd0] */
    {   /* 0093bd77 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb53d8cu);  /* 0093bd78 MOV ESI,dword ptr [0xb53d8c] */
    {   /* 0093bd7e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xb53d90u);  /* 0093bd7f MOV EDI,dword ptr [0xb53d90] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0093bd85 MOV dword ptr [ESP + 0x14],EBP */
    c->r[5] = rd32(0xad2dd4u);  /* 0093bd89 MOV EBP,dword ptr [0xad2dd4] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0093bd8f MOV dword ptr [ECX],EDX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[6]));  /* 0093bd91 MOV dword ptr [ECX + 0x4],ESI */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[7]));  /* 0093bd94 MOV dword ptr [ECX + 0x8],EDI */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0093bd97 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0093bd9b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0093bd9c MOV dword ptr [EAX],EBX */
    {   /* 0093bd9e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0093bd9f MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[5]));  /* 0093bda2 MOV dword ptr [EAX + 0x8],EBP */
    {   /* 0093bda5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093bda6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0093bda7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093bdaa RET */
}
__attribute__((noinline)) void fn_0093bdab(X86 *RECOMP_CTX c) {
    {   /* 0093bdab PUSH 0x3b */
        uint32_t v_ = 0x3bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bdad PUSH 0xa5fb30 */
        uint32_t v_ = 0xa5fb30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093bdb2 MOV ECX,0xad2ca8 */
    {   /* 0093bdb7 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93bdbcu);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93bdb7u; recomp_jump(c, 0x93bdbcu); return;
}
__attribute__((noinline)) void fn_0093bdbc(X86 *RECOMP_CTX c) {
    {   /* 0093bdbc ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093bdbf RET */
}
__attribute__((noinline)) void fn_0093bdc0(X86 *RECOMP_CTX c) {
    {   /* 0093bdc0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093bdc1 MOV EBP,ESP */
    {   /* 0093bdc3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bdc5 PUSH 0x996750 */
        uint32_t v_ = 0x996750u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093bdca MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093bdd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093bdd1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093bdd8 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x45u))) & 0xffu);  /* 0093bddb MOV AL,byte ptr [ECX + 0x45] */
    {   /* 0093bdde TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093bde0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bde1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bde2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093bde3 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093bde6 MOV dword ptr [EBP + -0x4],0x0 */
    if (!c->eflags_zf) { c->eip = 0x93bdedu; recomp_jump(c, 0x93be16u); return; }  /* 0093bded JNE 0x93be16 */
    c->eip = 0x93bdedu; recomp_jump(c, 0x93bdefu); return;
}
__attribute__((noinline)) void fn_0093bdef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093bdef MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0093bdf2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93bdf4u; recomp_jump(c, 0x93bdfbu); return; }  /* 0093bdf4 JNE 0x93bdfb */
    c->eip = 0x93bdf4u; recomp_jump(c, 0x93bdf6u); return;
}
__attribute__((noinline)) void fn_0093bdf6(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0093bdf6 MOV EAX,0x1 */
    c->eip = 0x93bdf6u; recomp_jump(c, 0x93bdfbu); return;
}
__attribute__((noinline)) void fn_0093bdfb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[1]);  /* 0093bdfb MOV ECX,dword ptr [ECX] */
    wr32((c->r[1] + 0xbcu), (uint32_t)(c->r[0]));  /* 0093bdfd MOV dword ptr [ECX + 0xbc],EAX */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093be03 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093be06 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093be0d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093be0e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093be0f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093be10 MOV ESP,EBP */
    {   /* 0093be12 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093be13 RET 0x4 */
}
__attribute__((noinline)) void fn_0093be16(X86 *RECOMP_CTX c) {
    {   /* 0093be16 PUSH 0x47 */
        uint32_t v_ = 0x47u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093be18 PUSH 0xa5fb90 */
        uint32_t v_ = 0xa5fb90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093be1d MOV ECX,0xad2ca8 */
    {   /* 0093be22 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93be27u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93be22u; recomp_jump(c, 0x93be27u); return;
}
__attribute__((noinline)) void fn_0093be27(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093be27 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093be2a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093be2b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093be2c MOV dword ptr FS:[0x0],ECX */
    {   /* 0093be33 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093be34 MOV ESP,EBP */
    {   /* 0093be36 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093be37 RET 0x4 */
}
__attribute__((noinline)) void fn_0093bec0(X86 *RECOMP_CTX c) {
    {   /* 0093bec0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093bec1 MOV EBP,ESP */
    {   /* 0093bec3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bec5 PUSH 0x996770 */
        uint32_t v_ = 0x996770u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093beca MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093bed0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093bed1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093bed8 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x45u))) & 0xffu);  /* 0093bedb MOV AL,byte ptr [ECX + 0x45] */
    {   /* 0093bede TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093bee0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bee1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bee2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093bee3 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093bee6 MOV dword ptr [EBP + -0x4],0x0 */
    if (!c->eflags_zf) { c->eip = 0x93beedu; recomp_jump(c, 0x93bf17u); return; }  /* 0093beed JNE 0x93bf17 */
    c->eip = 0x93beedu; recomp_jump(c, 0x93beefu); return;
}
__attribute__((noinline)) void fn_0093beef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093beef MOV EAX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32((c->r[1] + 0x10u));  /* 0093bef2 MOV EDX,dword ptr [ECX + 0x10] */
    wr32((c->r[2] + 0x10u), (uint32_t)(c->r[0]));  /* 0093bef5 MOV dword ptr [EDX + 0x10],EAX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0093bef8 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0093befb CMP EAX,0x2 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0093befe SETNE AL */
    wr8((c->r[1] + 0x1u), (uint8_t)((uint8_t)c->r[0]));  /* 0093bf01 MOV byte ptr [ECX + 0x1],AL */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093bf04 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093bf07 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093bf0e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093bf0f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093bf10 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093bf11 MOV ESP,EBP */
    {   /* 0093bf13 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093bf14 RET 0x4 */
}
__attribute__((noinline)) void fn_0093bf17(X86 *RECOMP_CTX c) {
    {   /* 0093bf17 PUSH 0x41 */
        uint32_t v_ = 0x41u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bf19 PUSH 0xa5fbf8 */
        uint32_t v_ = 0xa5fbf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093bf1e MOV ECX,0xad2ca8 */
    {   /* 0093bf23 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93bf28u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93bf23u; recomp_jump(c, 0x93bf28u); return;
}
__attribute__((noinline)) void fn_0093bf28(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093bf28 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093bf2b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093bf2c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093bf2d MOV dword ptr FS:[0x0],ECX */
    {   /* 0093bf34 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093bf35 MOV ESP,EBP */
    {   /* 0093bf37 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093bf38 RET 0x4 */
}
__attribute__((noinline)) void fn_0093bfc0(X86 *RECOMP_CTX c) {
    {   /* 0093bfc0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093bfc1 MOV EBP,ESP */
    {   /* 0093bfc3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bfc5 PUSH 0x996790 */
        uint32_t v_ = 0x996790u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093bfca MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093bfd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093bfd1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093bfd8 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    {   /* 0093bfdb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093bfdc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093bfdd MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x45u))) & 0xffu);  /* 0093bfdf MOV AL,byte ptr [ESI + 0x45] */
    {   /* 0093bfe2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093bfe4 CMP AL,CL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093bfe6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093bfe7 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[1]));  /* 0093bfea MOV dword ptr [EBP + -0x4],ECX */
    if (!c->eflags_zf) { c->eip = 0x93bfedu; recomp_jump(c, 0x93c03au); return; }  /* 0093bfed JNE 0x93c03a */
    c->eip = 0x93bfedu; recomp_jump(c, 0x93bfefu); return;
}
__attribute__((noinline)) void fn_0093bfef(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0093bfef MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 0093bff2 CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93bff5u; recomp_jump(c, 0x93c00fu); return; }  /* 0093bff5 JNE 0x93c00f */
    c->eip = 0x93bff5u; recomp_jump(c, 0x93bff7u); return;
}
__attribute__((noinline)) void fn_0093bff7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0093bff7 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0093bffa CMP dword ptr [EAX + 0x8],0x1 */
        uint32_t ad_ = (c->r[0] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93bffeu; recomp_jump(c, 0x93c00fu); return; }  /* 0093bffe JNE 0x93c00f */
    c->eip = 0x93bffeu; recomp_jump(c, 0x93c000u); return;
}
__attribute__((noinline)) void fn_0093c000(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0093c000 MOV EAX,dword ptr [ESI + 0x4] */
    wr8((c->r[0] + 0x12u), (uint8_t)((uint8_t)c->r[1]));  /* 0093c003 MOV byte ptr [EAX + 0x12],CL */
    {   /* 0093c006 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0093c007 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0093c00a CALL 0x943f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c00fu);
        recomp_call(c, 0x943f00u);
    }
    c->eip = 0x93c00au; recomp_jump(c, 0x93c00fu); return;
}
__attribute__((noinline)) void fn_0093c00f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0093c00f MOV ECX,dword ptr [ESI + 0x10] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[7]));  /* 0093c012 MOV dword ptr [ECX + 0x8],EDI */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0093c015 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0093c018 CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0093c01b SETNE DL */
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[2]));  /* 0093c01e MOV byte ptr [EAX + 0x8],DL */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0093c021 MOV ECX,dword ptr [ESI + 0x4] */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[7]));  /* 0093c024 MOV dword ptr [ECX + 0x14],EDI */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c027 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c02a MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c031 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c032 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093c033 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c034 MOV ESP,EBP */
    {   /* 0093c036 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093c037 RET 0x4 */
}
__attribute__((noinline)) void fn_0093c03a(X86 *RECOMP_CTX c) {
    {   /* 0093c03a PUSH 0x43 */
        uint32_t v_ = 0x43u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c03c PUSH 0xa5fc60 */
        uint32_t v_ = 0xa5fc60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093c041 MOV ECX,0xad2ca8 */
    {   /* 0093c046 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c04bu);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93c046u; recomp_jump(c, 0x93c04bu); return;
}
__attribute__((noinline)) void fn_0093c04b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c04b MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093c04e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c04f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c050 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c057 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c058 MOV ESP,EBP */
    {   /* 0093c05a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093c05b RET 0x4 */
}
__attribute__((noinline)) void fn_0093c0f0(X86 *RECOMP_CTX c) {
    {   /* 0093c0f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093c0f1 MOV EBP,ESP */
    {   /* 0093c0f3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c0f5 PUSH 0x9967b0 */
        uint32_t v_ = 0x9967b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093c0fa MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093c100 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093c101 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093c108 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    {   /* 0093c10b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c10c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093c10d MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x45u))) & 0xffu);  /* 0093c10f MOV AL,byte ptr [ESI + 0x45] */
    {   /* 0093c112 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093c114 CMP AL,CL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093c116 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093c117 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[1]));  /* 0093c11a MOV dword ptr [EBP + -0x4],ECX */
    if (!c->eflags_zf) { c->eip = 0x93c11du; recomp_jump(c, 0x93c16au); return; }  /* 0093c11d JNE 0x93c16a */
    c->eip = 0x93c11du; recomp_jump(c, 0x93c11fu); return;
}
__attribute__((noinline)) void fn_0093c11f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0093c11f MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 0093c122 CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93c125u; recomp_jump(c, 0x93c13fu); return; }  /* 0093c125 JNE 0x93c13f */
    c->eip = 0x93c125u; recomp_jump(c, 0x93c127u); return;
}
__attribute__((noinline)) void fn_0093c127(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0093c127 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0093c12a CMP dword ptr [EAX + 0xc],0x1 */
        uint32_t ad_ = (c->r[0] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93c12eu; recomp_jump(c, 0x93c13fu); return; }  /* 0093c12e JNE 0x93c13f */
    c->eip = 0x93c12eu; recomp_jump(c, 0x93c130u); return;
}
__attribute__((noinline)) void fn_0093c130(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 0093c130 MOV EAX,dword ptr [ESI + 0x60] */
    wr8((c->r[0] + 0x12u), (uint8_t)((uint8_t)c->r[1]));  /* 0093c133 MOV byte ptr [EAX + 0x12],CL */
    {   /* 0093c136 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 0093c137 MOV ECX,dword ptr [ESI + 0x60] */
    {   /* 0093c13a CALL 0x943f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c13fu);
        recomp_call(c, 0x943f00u);
    }
    c->eip = 0x93c13au; recomp_jump(c, 0x93c13fu); return;
}
__attribute__((noinline)) void fn_0093c13f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0093c13f MOV ECX,dword ptr [ESI + 0x10] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[7]));  /* 0093c142 MOV dword ptr [ECX + 0xc],EDI */
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 0093c145 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 0093c148 CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0093c14b SETNE DL */
    wr8((c->r[0] + 0x8u), (uint8_t)((uint8_t)c->r[2]));  /* 0093c14e MOV byte ptr [EAX + 0x8],DL */
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 0093c151 MOV ECX,dword ptr [ESI + 0x60] */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[7]));  /* 0093c154 MOV dword ptr [ECX + 0x14],EDI */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c157 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c15a MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c161 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c162 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093c163 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c164 MOV ESP,EBP */
    {   /* 0093c166 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093c167 RET 0x4 */
}
__attribute__((noinline)) void fn_0093c16a(X86 *RECOMP_CTX c) {
    {   /* 0093c16a PUSH 0x42 */
        uint32_t v_ = 0x42u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c16c PUSH 0xa5fcc8 */
        uint32_t v_ = 0xa5fcc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093c171 MOV ECX,0xad2ca8 */
    {   /* 0093c176 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c17bu);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93c176u; recomp_jump(c, 0x93c17bu); return;
}
__attribute__((noinline)) void fn_0093c17b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c17b MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093c17e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c17f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c180 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c187 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c188 MOV ESP,EBP */
    {   /* 0093c18a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093c18b RET 0x4 */
}
__attribute__((noinline)) void fn_0093c220(X86 *RECOMP_CTX c) {
    {   /* 0093c220 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093c221 MOV EBP,ESP */
    {   /* 0093c223 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c225 PUSH 0x9967d0 */
        uint32_t v_ = 0x9967d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093c22a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093c230 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093c231 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093c238 SUB ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    fpush(c, (double)rdf32((c->r[5] + 0x8u)));  /* 0093c23b FLD float ptr [EBP + 0x8] */
    {   /* 0093c23e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c23f FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    {   /* 0093c245 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c246 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093c248 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093c249 MOV dword ptr [EBP + -0x10],ESP */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093c24c FNSTSW AX */
    c->r[6] = c->r[1];  /* 0093c24e MOV ESI,ECX */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(0x0u));  /* 0093c250 MOV dword ptr [EBP + -0x14],0x0 */
    {   /* 0093c257 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 0093c25a MOV dword ptr [EBP + -0x4],EBX */
    if (!c->eflags_zf) { c->eip = 0x93c25du; recomp_jump(c, 0x93c309u); return; }  /* 0093c25d JNE 0x93c309 */
    c->eip = 0x93c25du; recomp_jump(c, 0x93c263u); return;
}
__attribute__((noinline)) void fn_0093c263(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0093c263 FLD float ptr [0x9f0cd8] */
    fpush(c, (double)rdf32((c->r[5] + 0xcu)));  /* 0093c269 FLD float ptr [EBP + 0xc] */
    {   /* 0093c26c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093c26e FNSTSW AX */
    {   /* 0093c270 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x93c273u; recomp_jump(c, 0x93c27eu); return; }  /* 0093c273 JP 0x93c27e */
    c->eip = 0x93c273u; recomp_jump(c, 0x93c275u); return;
}
__attribute__((noinline)) void fn_0093c275(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0093c275 MOV EAX,dword ptr [ESI + 0x10] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0093c278 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[1]));  /* 0093c27b MOV dword ptr [EBP + 0xc],ECX */
    c->eip = 0x93c27bu; recomp_jump(c, 0x93c27eu); return;
}
__attribute__((noinline)) void fn_0093c27e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0093c27e FLD float ptr [0x9f0cd8] */
    fpush(c, (double)rdf32((c->r[5] + 0x10u)));  /* 0093c284 FLD float ptr [EBP + 0x10] */
    {   /* 0093c287 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093c289 FNSTSW AX */
    {   /* 0093c28b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x93c28eu; recomp_jump(c, 0x93c298u); return; }  /* 0093c28e JP 0x93c298 */
    c->eip = 0x93c28eu; recomp_jump(c, 0x93c290u); return;
}
__attribute__((noinline)) void fn_0093c290(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x10u));  /* 0093c290 MOV EDX,dword ptr [ESI + 0x10] */
    c->r[0] = rd32(c->r[2]);  /* 0093c293 MOV EAX,dword ptr [EDX] */
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[0]));  /* 0093c295 MOV dword ptr [EBP + 0x10],EAX */
    c->eip = 0x93c295u; recomp_jump(c, 0x93c298u); return;
}
__attribute__((noinline)) void fn_0093c298(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 0093c298 MOV ECX,dword ptr [EBP + 0x10] */
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0093c29b MOV EDX,dword ptr [EBP + 0xc] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093c29e MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0093c2a1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0093c2a2 MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 0093c2a5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c2a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c2a7 CALL 0x943560 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c2acu);
        recomp_call(c, 0x943560u);
    }
    c->eip = 0x93c2a7u; recomp_jump(c, 0x93c2acu); return;
}
__attribute__((noinline)) void fn_0093c2ac(X86 *RECOMP_CTX c) {
    {   /* 0093c2ac FSTP float ptr [EBP + 0x10] */
        wrf32((c->r[5] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[6] + 0x10u));  /* 0093c2af MOV EDX,dword ptr [ESI + 0x10] */
    c->r[0] = rd32((c->r[2] + 0x8u));  /* 0093c2b2 MOV EAX,dword ptr [EDX + 0x8] */
    {   /* 0093c2b5 CMP EAX,0x1 */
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
    c->r[1] = rd32((c->r[5] + 0x10u));  /* 0093c2b8 MOV ECX,dword ptr [EBP + 0x10] */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[1]));  /* 0093c2bb MOV dword ptr [EBP + -0x14],ECX */
    if (!c->eflags_zf) { c->eip = 0x93c2beu; recomp_jump(c, 0x93c2cau); return; }  /* 0093c2be JNE 0x93c2ca */
    c->eip = 0x93c2beu; recomp_jump(c, 0x93c2c0u); return;
}
__attribute__((noinline)) void fn_0093c2c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0093c2c0 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0093c2c3 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93c2c5u; recomp_jump(c, 0x93c2cau); return; }  /* 0093c2c5 JE 0x93c2ca */
    c->eip = 0x93c2c5u; recomp_jump(c, 0x93c2c7u); return;
}
__attribute__((noinline)) void fn_0093c2c7(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x12u), (uint8_t)((uint8_t)c->r[3]));  /* 0093c2c7 MOV byte ptr [EAX + 0x12],BL */
    c->eip = 0x93c2c7u; recomp_jump(c, 0x93c2cau); return;
}
__attribute__((noinline)) void fn_0093c2ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0093c2ca MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0093c2cd CMP dword ptr [EAX + 0xc],0x1 */
        uint32_t ad_ = (c->r[0] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93c2d1u; recomp_jump(c, 0x93c2ddu); return; }  /* 0093c2d1 JNE 0x93c2dd */
    c->eip = 0x93c2d1u; recomp_jump(c, 0x93c2d3u); return;
}
__attribute__((noinline)) void fn_0093c2d3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 0093c2d3 MOV EAX,dword ptr [ESI + 0x60] */
    {   /* 0093c2d6 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93c2d8u; recomp_jump(c, 0x93c2ddu); return; }  /* 0093c2d8 JE 0x93c2dd */
    c->eip = 0x93c2d8u; recomp_jump(c, 0x93c2dau); return;
}
__attribute__((noinline)) void fn_0093c2da(X86 *RECOMP_CTX c) {
    wr8((c->r[0] + 0x12u), (uint8_t)((uint8_t)c->r[3]));  /* 0093c2da MOV byte ptr [EAX + 0x12],BL */
    c->eip = 0x93c2dau; recomp_jump(c, 0x93c2ddu); return;
}
__attribute__((noinline)) void fn_0093c2dd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0093c2dd MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0093c2e0 CMP dword ptr [EAX + 0x10],0x1 */
        uint32_t ad_ = (c->r[0] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93c2e4u; recomp_jump(c, 0x93c2ebu); return; }  /* 0093c2e4 JE 0x93c2eb */
    c->eip = 0x93c2e4u; recomp_jump(c, 0x93c2e6u); return;
}
__attribute__((noinline)) void fn_0093c2e6(X86 *RECOMP_CTX c) {
    {   /* 0093c2e6 CMP byte ptr [EAX + 0x14],BL */
        uint32_t ad_ = (c->r[0] + 0x14u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93c2e9u; recomp_jump(c, 0x93c2f3u); return; }  /* 0093c2e9 JE 0x93c2f3 */
    c->eip = 0x93c2e9u; recomp_jump(c, 0x93c2ebu); return;
}
__attribute__((noinline)) void fn_0093c2eb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093c2eb MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093c2ee CALL 0x9476f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c2f3u);
        recomp_call(c, 0x9476f0u);
    }
    c->eip = 0x93c2eeu; recomp_jump(c, 0x93c2f3u); return;
}
__attribute__((noinline)) void fn_0093c2f3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c2f3 MOV ECX,dword ptr [EBP + -0xc] */
    fpush(c, (double)rdf32((c->r[5] + 0xffffffecu)));  /* 0093c2f6 FLD float ptr [EBP + -0x14] */
    {   /* 0093c2f9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c2fa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c2fb MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c302 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c303 MOV ESP,EBP */
    {   /* 0093c305 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093c306 RET 0xc */
}
__attribute__((noinline)) void fn_0093c309(X86 *RECOMP_CTX c) {
    {   /* 0093c309 PUSH 0x32 */
        uint32_t v_ = 0x32u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c30b PUSH 0xa5fd2c */
        uint32_t v_ = 0xa5fd2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093c310 MOV ECX,0xad2ca8 */
    {   /* 0093c315 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c31au);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93c315u; recomp_jump(c, 0x93c31au); return;
}
__attribute__((noinline)) void fn_0093c31a(X86 *RECOMP_CTX c) {
    c->eip = 0x93c31au; recomp_jump(c, 0x93c2f3u); return;  /* 0093c31a JMP 0x93c2f3 */
}
__attribute__((noinline)) void fn_0093c3b0(X86 *RECOMP_CTX c) {
    {   /* 0093c3b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093c3b1 MOV EBP,ESP */
    {   /* 0093c3b3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c3b5 PUSH 0x9967f0 */
        uint32_t v_ = 0x9967f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093c3ba MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093c3c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093c3c1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093c3c8 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093c3cb MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0093c3ce PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c3cf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c3d0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093c3d1 MOV dword ptr [EBP + -0x10],ESP */
    {   /* 0093c3d4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53df4u;  /* 0093c3d5 MOV ECX,0xb53df4 */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093c3da MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 0093c3e1 CALL 0x9380a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c3e6u);
        recomp_call(c, 0x9380a0u);
    }
    c->eip = 0x93c3e1u; recomp_jump(c, 0x93c3e6u); return;
}
__attribute__((noinline)) void fn_0093c3e6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c3e6 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093c3e9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c3ea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c3eb MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c3f2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c3f3 MOV ESP,EBP */
    {   /* 0093c3f5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093c3f6 RET */
}
__attribute__((noinline)) void fn_0093c480(X86 *RECOMP_CTX c) {
    {   /* 0093c480 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093c481 MOV EBP,ESP */
    {   /* 0093c483 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c485 PUSH 0x996810 */
        uint32_t v_ = 0x996810u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093c48a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093c490 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093c491 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093c498 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x45u))) & 0xffu);  /* 0093c49b MOV AL,byte ptr [ECX + 0x45] */
    {   /* 0093c49e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093c4a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c4a1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c4a2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093c4a3 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093c4a6 MOV dword ptr [EBP + -0x4],0x0 */
    if (!c->eflags_zf) { c->eip = 0x93c4adu; recomp_jump(c, 0x93c505u); return; }  /* 0093c4ad JNE 0x93c505 */
    c->eip = 0x93c4adu; recomp_jump(c, 0x93c4afu); return;
}
__attribute__((noinline)) void fn_0093c4af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093c4af MOV EAX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0093c4b2 MOV EDX,dword ptr [EBP + 0xc] */
    c->r[7] = (uint32_t)(rd16(0xb53df4u));  /* 0093c4b5 MOVZX EDI,word ptr [0xb53df4] */
    c->r[6] = (c->r[0] + c->r[2] + 0xffffffffu);  /* 0093c4bc LEA ESI,dword ptr [EAX + EDX*0x1 + -0x1] */
    {   /* 0093c4c0 CMP ESI,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x93c4c2u; recomp_jump(c, 0x93c4e1u); return; }  /* 0093c4c2 JAE 0x93c4e1 */
    c->eip = 0x93c4c2u; recomp_jump(c, 0x93c4c4u); return;
}
__attribute__((noinline)) void fn_0093c4c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x10u));  /* 0093c4c4 MOV ECX,dword ptr [ECX + 0x10] */
    {   /* 0093c4c7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c4c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c4c9 CALL 0x943600 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c4ceu);
        recomp_call(c, 0x943600u);
    }
    c->eip = 0x93c4c9u; recomp_jump(c, 0x93c4ceu); return;
}
__attribute__((noinline)) void fn_0093c4ce(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c4ce MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c4d1 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c4d8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c4d9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093c4da POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c4db MOV ESP,EBP */
    {   /* 0093c4dd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093c4de RET 0x8 */
}
__attribute__((noinline)) void fn_0093c4e1(X86 *RECOMP_CTX c) {
    {   /* 0093c4e1 PUSH 0x3c */
        uint32_t v_ = 0x3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c4e3 PUSH 0xa5fdec */
        uint32_t v_ = 0xa5fdecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x93c4e3u; recomp_jump(c, 0x93c4e8u); return;
}
__attribute__((noinline)) void fn_0093c4e8(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad2ca8u;  /* 0093c4e8 MOV ECX,0xad2ca8 */
    {   /* 0093c4ed CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c4f2u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93c4edu; recomp_jump(c, 0x93c4f2u); return;
}
__attribute__((noinline)) void fn_0093c4f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c4f2 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093c4f5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c4f6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c4f7 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c4fe POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c4ff MOV ESP,EBP */
    {   /* 0093c501 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093c502 RET 0x8 */
}
__attribute__((noinline)) void fn_0093c505(X86 *RECOMP_CTX c) {
    {   /* 0093c505 PUSH 0x40 */
        uint32_t v_ = 0x40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c507 PUSH 0xa5fda8 */
        uint32_t v_ = 0xa5fda8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x93c50cu; recomp_jump(c, 0x93c4e8u); return;  /* 0093c50c JMP 0x93c4e8 */
}
__attribute__((noinline)) void fn_0093c5a0(X86 *RECOMP_CTX c) {
    {   /* 0093c5a0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093c5a1 MOV EBP,ESP */
    {   /* 0093c5a3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c5a5 PUSH 0x996830 */
        uint32_t v_ = 0x996830u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093c5aa MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093c5b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093c5b1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093c5b8 SUB ESP,0x54 */
        uint32_t a_ = c->r[4], b_ = 0x54u;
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
    {   /* 0093c5bb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c5bc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093c5bd MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 0093c5bf MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 0093c5c2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093c5c4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093c5c5 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093c5c8 MOV dword ptr [EBP + -0x4],0x0 */
    if (c->eflags_zf) { c->eip = 0x93c5cfu; recomp_jump(c, 0x93c639u); return; }  /* 0093c5cf JE 0x93c639 */
    c->eip = 0x93c5cfu; recomp_jump(c, 0x93c5d1u); return;
}
__attribute__((noinline)) void fn_0093c5d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0093c5d1 MOV EAX,dword ptr [ESI] */
    c->r[2] = (c->r[0] + 0x4u);  /* 0093c5d3 LEA EDX,dword ptr [EAX + 0x4] */
    c->r[7] = rd32(c->r[2]);  /* 0093c5d6 MOV EDI,dword ptr [EDX] */
    c->r[3] = rd32((c->r[2] + 0x4u));  /* 0093c5d8 MOV EBX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0093c5db MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[2]));  /* 0093c5de MOV dword ptr [EBP + -0x20],EDX */
    c->r[2] = rd32((c->r[0] + 0x14u));  /* 0093c5e1 MOV EDX,dword ptr [EAX + 0x14] */
    {   /* 0093c5e4 ADD ECX,0x4 */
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
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[2]));  /* 0093c5e7 MOV dword ptr [EBP + -0x18],EDX */
    c->r[2] = rd32(c->r[1]);  /* 0093c5ea MOV EDX,dword ptr [ECX] */
    {   /* 0093c5ec ADD EAX,0x4 */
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
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0093c5ef MOV dword ptr [EAX],EDX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0093c5f1 MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0093c5f4 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0093c5f7 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0093c5fa MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = rd32(c->r[6]);  /* 0093c5fd MOV ECX,dword ptr [ESI] */
    {   /* 0093c5ff CALL 0x94f9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c604u);
        recomp_call(c, 0x94f9f0u);
    }
    c->eip = 0x93c5ffu; recomp_jump(c, 0x93c604u); return;
}
__attribute__((noinline)) void fn_0093c604(X86 *RECOMP_CTX c) {
    {   /* 0093c604 FSTP float ptr [EBP + -0x14] */
        wrf32((c->r[5] + 0xffffffecu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[6] + 0x34u));  /* 0093c607 MOV EDX,dword ptr [ESI + 0x34] */
    c->r[0] = rd32((c->r[5] + 0xffffffecu));  /* 0093c60a MOV EAX,dword ptr [EBP + -0x14] */
    wr32((c->r[2] + 0x10u), (uint32_t)(c->r[0]));  /* 0093c60d MOV dword ptr [EDX + 0x10],EAX */
    c->r[1] = rd32(c->r[6]);  /* 0093c610 MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[5] + 0xffffffe8u));  /* 0093c612 MOV EDX,dword ptr [EBP + -0x18] */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[2]));  /* 0093c615 MOV dword ptr [ECX + 0x14],EDX */
    c->r[0] = rd32(c->r[6]);  /* 0093c618 MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[5] + 0xffffffe0u));  /* 0093c61a MOV ECX,dword ptr [EBP + -0x20] */
    {   /* 0093c61d ADD EAX,0x4 */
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
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0093c620 MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0093c622 MOV dword ptr [EAX + 0x4],EBX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0093c625 MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c628 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c62b MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c632 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c633 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093c634 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c635 MOV ESP,EBP */
    {   /* 0093c637 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093c638 RET */
}
__attribute__((noinline)) void fn_0093c639(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0093c639 MOV ECX,dword ptr [ESI] */
    {   /* 0093c63b CALL 0x94f9f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c640u);
        recomp_call(c, 0x94f9f0u);
    }
    c->eip = 0x93c63bu; recomp_jump(c, 0x93c640u); return;
}
__attribute__((noinline)) void fn_0093c640(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0093c640 FSTP ST0 */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c642 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093c645 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c646 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c647 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c64e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c64f MOV ESP,EBP */
    {   /* 0093c651 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093c652 RET */
}
__attribute__((noinline)) void fn_0093c6e0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0093c6e0 FLD float ptr [ESP + 0x4] */
    {   /* 0093c6e4 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093c6ea FNSTSW AX */
    {   /* 0093c6ec TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93c6efu; recomp_jump(c, 0x93c71fu); return; }  /* 0093c6ef JNE 0x93c71f */
    c->eip = 0x93c6efu; recomp_jump(c, 0x93c6f1u); return;
}
__attribute__((noinline)) void fn_0093c6f1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0093c6f1 FLD float ptr [ESP + 0x4] */
    {   /* 0093c6f5 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093c6fb FNSTSW AX */
    {   /* 0093c6fd TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x93c700u; recomp_jump(c, 0x93c71fu); return; }  /* 0093c700 JP 0x93c71f */
    c->eip = 0x93c700u; recomp_jump(c, 0x93c702u); return;
}
__attribute__((noinline)) void fn_0093c702(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 0093c702 MOV EAX,dword ptr [ECX + 0x34] */
    {   /* 0093c705 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93c707u; recomp_jump(c, 0x93c713u); return; }  /* 0093c707 JE 0x93c713 */
    c->eip = 0x93c707u; recomp_jump(c, 0x93c709u); return;
}
__attribute__((noinline)) void fn_0093c709(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0093c709 MOV ECX,dword ptr [ESP + 0x4] */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0093c70d MOV dword ptr [EAX + 0x10],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093c710 RET 0x4 */
}
__attribute__((noinline)) void fn_0093c713(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0093c713 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0093c715 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[2] + 0x14u), (uint32_t)(c->r[0]));  /* 0093c719 MOV dword ptr [EDX + 0x14],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093c71c RET 0x4 */
}
__attribute__((noinline)) void fn_0093c71f(X86 *RECOMP_CTX c) {
    {   /* 0093c71f PUSH 0x38 */
        uint32_t v_ = 0x38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c721 PUSH 0xa5fe4c */
        uint32_t v_ = 0xa5fe4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093c726 MOV ECX,0xad2ca8 */
    {   /* 0093c72b CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c730u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93c72bu; recomp_jump(c, 0x93c730u); return;
}
__attribute__((noinline)) void fn_0093c730(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093c730 RET 0x4 */
}
__attribute__((noinline)) void fn_0093c740(X86 *RECOMP_CTX c) {
    {   /* 0093c740 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093c741 MOV EBP,ESP */
    {   /* 0093c743 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c745 PUSH 0x996850 */
        uint32_t v_ = 0x996850u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093c74a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093c750 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093c751 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093c758 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    {   /* 0093c75b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c75c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093c75d MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x45u))) & 0xffu);  /* 0093c75f MOV AL,byte ptr [ESI + 0x45] */
    {   /* 0093c762 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093c764 CMP AL,BL */
        uint32_t a_ = (uint8_t)c->r[0], b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093c766 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093c767 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 0093c76a MOV dword ptr [EBP + -0x4],EBX */
    if (c->eflags_zf) { c->eip = 0x93c76du; recomp_jump(c, 0x93c796u); return; }  /* 0093c76d JE 0x93c796 */
    c->eip = 0x93c76du; recomp_jump(c, 0x93c76fu); return;
}
__attribute__((noinline)) void fn_0093c76f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0093c76f MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0093c772 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93c774u; recomp_jump(c, 0x93c796u); return; }  /* 0093c774 JE 0x93c796 */
    c->eip = 0x93c774u; recomp_jump(c, 0x93c776u); return;
}
__attribute__((noinline)) void fn_0093c776(X86 *RECOMP_CTX c) {
    {   /* 0093c776 CMP dword ptr [ESI + 0x34],EBX */
        uint32_t ad_ = (c->r[6] + 0x34u);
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
    if (!c->eflags_zf) { c->eip = 0x93c779u; recomp_jump(c, 0x93c796u); return; }  /* 0093c779 JNE 0x93c796 */
    c->eip = 0x93c779u; recomp_jump(c, 0x93c77bu); return;
}
__attribute__((noinline)) void fn_0093c77b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0093c77b MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0093c77e CMP dword ptr [EAX],0x1 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd32(ad_), b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93c781u; recomp_jump(c, 0x93c796u); return; }  /* 0093c781 JNE 0x93c796 */
    c->eip = 0x93c781u; recomp_jump(c, 0x93c783u); return;
}
__attribute__((noinline)) void fn_0093c783(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0093c783 MOV ECX,EDI */
    {   /* 0093c785 CALL 0x946520 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c78au);
        recomp_call(c, 0x946520u);
    }
    c->eip = 0x93c785u; recomp_jump(c, 0x93c78au); return;
}
__attribute__((noinline)) void fn_0093c78a(X86 *RECOMP_CTX c) {
    {   /* 0093c78a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c78b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c790u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93c78bu; recomp_jump(c, 0x93c790u); return;
}
__attribute__((noinline)) void fn_0093c790(X86 *RECOMP_CTX c) {
    {   /* 0093c790 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0093c793 MOV dword ptr [ESI + 0x4],EBX */
    c->eip = 0x93c793u; recomp_jump(c, 0x93c796u); return;
}
__attribute__((noinline)) void fn_0093c796(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c796 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093c799 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c79a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c79b MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c7a2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c7a3 MOV ESP,EBP */
    {   /* 0093c7a5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093c7a6 RET */
}
__attribute__((noinline)) void fn_0093c830(X86 *RECOMP_CTX c) {
    {   /* 0093c830 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093c831 MOV EBP,ESP */
    {   /* 0093c833 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c835 PUSH 0x996870 */
        uint32_t v_ = 0x996870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093c83a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093c840 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093c841 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093c848 SUB ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0093c84b MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0093c84e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c84f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093c851 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c852 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[0]));  /* 0093c853 MOV dword ptr [EBP + -0x14],EAX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[0]));  /* 0093c856 MOV dword ptr [EBP + -0x4],EAX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093c859 MOV EAX,dword ptr [EBP + 0x8] */
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093c85c MOV dword ptr [EBP + -0x10],ESP */
    {   /* 0093c85f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c860 CALL 0x947720 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c865u);
        recomp_call(c, 0x947720u);
    }
    c->eip = 0x93c860u; recomp_jump(c, 0x93c865u); return;
}
__attribute__((noinline)) void fn_0093c865(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c865 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c868 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c86f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c870 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093c871 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c872 MOV ESP,EBP */
    {   /* 0093c874 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093c875 RET 0x4 */
}
__attribute__((noinline)) void fn_0093c920(X86 *RECOMP_CTX c) {
    {   /* 0093c920 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093c921 MOV EBP,ESP */
    {   /* 0093c923 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c925 PUSH 0x996890 */
        uint32_t v_ = 0x996890u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093c92a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093c930 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093c931 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093c938 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    {   /* 0093c93b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c93c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c93d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093c93e MOV dword ptr [EBP + -0x10],ESP */
    c->r[0] = rd32((c->r[1] + 0x40u));  /* 0093c941 MOV EAX,dword ptr [ECX + 0x40] */
    c->r[2] = rd32(c->r[0]);  /* 0093c944 MOV EDX,dword ptr [EAX] */
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(c->r[2]));  /* 0093c946 MOV dword ptr [EBP + -0x2c],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0093c949 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[5] + 0xffffffd8u), (uint32_t)(c->r[2]));  /* 0093c94c MOV dword ptr [EBP + -0x28],EDX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0093c94f MOV EDX,dword ptr [EAX + 0x8] */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[2]));  /* 0093c952 MOV dword ptr [EBP + -0x24],EDX */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 0093c955 MOV EDX,dword ptr [EAX + 0xc] */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[2]));  /* 0093c958 MOV dword ptr [EBP + -0x20],EDX */
    c->r[2] = rd32((c->r[0] + 0x10u));  /* 0093c95b MOV EDX,dword ptr [EAX + 0x10] */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[2]));  /* 0093c95e MOV dword ptr [EBP + -0x1c],EDX */
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 0093c961 MOV EAX,dword ptr [EAX + 0x14] */
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[0]));  /* 0093c964 MOV dword ptr [EBP + -0x18],EAX */
    { const uint32_t left_ = rd32((c->r[5] + 0xffffffe8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xffffffdcu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = rd32(c->r[1]);  /* 0093c96d MOV EAX,dword ptr [ECX] */
    c->r[1] = rd32((c->r[1] + 0xcu));  /* 0093c96f MOV ECX,dword ptr [ECX + 0xc] */
    {   /* 0093c972 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[5] + 0xffffffe4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xffffffd8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093c97e MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 0093c985 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[5] + 0xffffffe0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xffffffd4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0093c991 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093c997 FSTP float ptr [EBP + -0x20] */
        wrf32((c->r[5] + 0xffffffe0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093c99a FSTP float ptr [EBP + -0x1c] */
        wrf32((c->r[5] + 0xffffffe4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093c99d FSTP float ptr [EBP + -0x18] */
        wrf32((c->r[5] + 0xffffffe8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[0] + 0xd4u));  /* 0093c9a0 MOV EDX,dword ptr [EAX + 0xd4] */
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0xc0u)));  /* 0093c9a6 MOVZX EAX,word ptr [EAX + 0xc0] */
    {   /* 0093c9ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c9ae PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[5] + 0xffffffe0u);  /* 0093c9af LEA EDX,dword ptr [EBP + -0x20] */
    {   /* 0093c9b2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093c9b3 CALL 0x943800 */
        c->r[4] -= 4; wr32(c->r[4], 0x93c9b8u);
        recomp_call(c, 0x943800u);
    }
    c->eip = 0x93c9b3u; recomp_jump(c, 0x93c9b8u); return;
}
__attribute__((noinline)) void fn_0093c9b8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093c9b8 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093c9bb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093c9bc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093c9bd MOV dword ptr FS:[0x0],ECX */
    {   /* 0093c9c4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093c9c5 MOV ESP,EBP */
    {   /* 0093c9c7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093c9c8 RET */
}
__attribute__((noinline)) void fn_0093ca50(X86 *RECOMP_CTX c) {
    {   /* 0093ca50 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093ca51 MOV EBP,ESP */
    {   /* 0093ca53 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ca55 PUSH 0x9968b0 */
        uint32_t v_ = 0x9968b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093ca5a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093ca60 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093ca61 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093ca68 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    {   /* 0093ca6b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ca6c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb53d60u);  /* 0093ca6d MOV ESI,dword ptr [0xb53d60] */
    {   /* 0093ca73 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0093ca74 MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 0093ca77 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093ca79 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 0093ca7c MOV dword ptr [EBP + -0x4],EBX */
    ;  /* 0093ca7f NOP */
    c->eip = 0x93ca7fu; recomp_jump(c, 0x93ca80u); return;
}
__attribute__((noinline)) void fn_0093ca80(X86 *RECOMP_CTX c) {
    {   /* 0093ca80 CMP ESI,dword ptr [0xb53d64] */
        uint32_t a_ = c->r[6], b_ = rd32(0xb53d64u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93ca86u; recomp_jump(c, 0x93cb72u); return; }  /* 0093ca86 JE 0x93cb72 */
    c->eip = 0x93ca86u; recomp_jump(c, 0x93ca8cu); return;
}
__attribute__((noinline)) void fn_0093ca8c(X86 *RECOMP_CTX c) {
    {   /* 0093ca8c CMP EDI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x93ca8eu; recomp_jump(c, 0x93cad1u); return; }  /* 0093ca8e JNE 0x93cad1 */
    c->eip = 0x93ca8eu; recomp_jump(c, 0x93ca90u); return;
}
__attribute__((noinline)) void fn_0093ca90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0093ca90 MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0093ca92 MOV ECX,dword ptr [EAX + 0x10] */
    c->r[2] = 0x1u;  /* 0093ca95 MOV EDX,0x1 */
    {   /* 0093ca9a CMP dword ptr [ECX + 0x8],EDX */
        uint32_t ad_ = (c->r[1] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x93ca9du; recomp_jump(c, 0x93caa5u); return; }  /* 0093ca9d JNE 0x93caa5 */
    c->eip = 0x93ca9du; recomp_jump(c, 0x93ca9fu); return;
}
__attribute__((noinline)) void fn_0093ca9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0093ca9f MOV EAX,dword ptr [EAX + 0x4] */
    wr8((c->r[0] + 0x12u), (uint8_t)((uint8_t)c->r[3]));  /* 0093caa2 MOV byte ptr [EAX + 0x12],BL */
    c->eip = 0x93caa2u; recomp_jump(c, 0x93caa5u); return;
}
__attribute__((noinline)) void fn_0093caa5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0093caa5 MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[0] + 0x10u));  /* 0093caa7 MOV ECX,dword ptr [EAX + 0x10] */
    {   /* 0093caaa CMP dword ptr [ECX + 0xc],EDX */
        uint32_t ad_ = (c->r[1] + 0xcu);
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
    if (!c->eflags_zf) { c->eip = 0x93caadu; recomp_jump(c, 0x93cab5u); return; }  /* 0093caad JNE 0x93cab5 */
    c->eip = 0x93caadu; recomp_jump(c, 0x93caafu); return;
}
__attribute__((noinline)) void fn_0093caaf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x60u));  /* 0093caaf MOV EAX,dword ptr [EAX + 0x60] */
    wr8((c->r[0] + 0x12u), (uint8_t)((uint8_t)c->r[3]));  /* 0093cab2 MOV byte ptr [EAX + 0x12],BL */
    c->eip = 0x93cab2u; recomp_jump(c, 0x93cab5u); return;
}
__attribute__((noinline)) void fn_0093cab5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0093cab5 MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 0093cab7 MOV EAX,dword ptr [ECX + 0x10] */
    {   /* 0093caba CMP dword ptr [EAX + 0x10],EDX */
        uint32_t ad_ = (c->r[0] + 0x10u);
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
    if (c->eflags_zf) { c->eip = 0x93cabdu; recomp_jump(c, 0x93cac4u); return; }  /* 0093cabd JE 0x93cac4 */
    c->eip = 0x93cabdu; recomp_jump(c, 0x93cabfu); return;
}
__attribute__((noinline)) void fn_0093cabf(X86 *RECOMP_CTX c) {
    {   /* 0093cabf CMP byte ptr [EAX + 0x14],BL */
        uint32_t ad_ = (c->r[0] + 0x14u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93cac2u; recomp_jump(c, 0x93caccu); return; }  /* 0093cac2 JE 0x93cacc */
    c->eip = 0x93cac2u; recomp_jump(c, 0x93cac4u); return;
}
__attribute__((noinline)) void fn_0093cac4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0093cac4 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0093cac7 CALL 0x9476f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93caccu);
        recomp_call(c, 0x9476f0u);
    }
    c->eip = 0x93cac7u; recomp_jump(c, 0x93caccu); return;
}
__attribute__((noinline)) void fn_0093cacc(X86 *RECOMP_CTX c) {
    {   /* 0093cacc ADD ESI,0x4 */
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
    c->eip = 0x93cacfu; recomp_jump(c, 0x93ca80u); return;  /* 0093cacf JMP 0x93ca80 */
}
__attribute__((noinline)) void fn_0093cad1(X86 *RECOMP_CTX c) {
    {   /* 0093cad1 CMP EDI,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x93cad4u; recomp_jump(c, 0x93caccu); return; }  /* 0093cad4 JNE 0x93cacc */
    c->eip = 0x93cad4u; recomp_jump(c, 0x93cad6u); return;
}
__attribute__((noinline)) void fn_0093cad6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0093cad6 MOV EDX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[2] + 0x8u));  /* 0093cad8 MOV ECX,dword ptr [EDX + 0x8] */
    {   /* 0093cadb CALL 0x9476f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cae0u);
        recomp_call(c, 0x9476f0u);
    }
    c->eip = 0x93cadbu; recomp_jump(c, 0x93cae0u); return;
}
__attribute__((noinline)) void fn_0093cae0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0093cae0 MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[0] + 0x14u));  /* 0093cae2 MOV ECX,dword ptr [EAX + 0x14] */
    wr8((c->r[1] + 0x30u), (uint8_t)((uint8_t)c->r[3]));  /* 0093cae5 MOV byte ptr [ECX + 0x30],BL */
    {   /* 0093cae8 ADD ESI,0x4 */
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
    c->eip = 0x93caebu; recomp_jump(c, 0x93ca80u); return;  /* 0093caeb JMP 0x93ca80 */
}
__attribute__((noinline)) void fn_0093cb72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093cb72 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093cb75 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093cb76 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093cb77 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093cb7e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093cb7f MOV ESP,EBP */
    {   /* 0093cb81 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093cb82 RET */
}
__attribute__((noinline)) void fn_0093cb90(X86 *RECOMP_CTX c) {
    {   /* 0093cb90 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093cb91 MOV EBP,ESP */
    {   /* 0093cb93 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cb95 PUSH 0x9968d0 */
        uint32_t v_ = 0x9968d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093cb9a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093cba0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093cba1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093cba8 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    {   /* 0093cbab PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0xcu));  /* 0093cbac MOV EBX,dword ptr [EBP + 0xc] */
    {   /* 0093cbaf TEST BL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093cbb2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cbb3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0093cbb4 MOV EDI,dword ptr [EBP + 0x8] */
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093cbb7 MOV dword ptr [EBP + -0x10],ESP */
    c->r[6] = c->r[1];  /* 0093cbba MOV ESI,ECX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093cbbc MOV dword ptr [EBP + -0x4],0x0 */
    if (c->eflags_zf) { c->eip = 0x93cbc3u; recomp_jump(c, 0x93cbcfu); return; }  /* 0093cbc3 JE 0x93cbcf */
    c->eip = 0x93cbc3u; recomp_jump(c, 0x93cbc5u); return;
}
__attribute__((noinline)) void fn_0093cbc5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x10u));  /* 0093cbc5 MOV EAX,dword ptr [EBP + 0x10] */
    {   /* 0093cbc8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cbc9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cbca CALL 0x93a510 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cbcfu);
        recomp_call(c, 0x93a510u);
    }
    c->eip = 0x93cbcau; recomp_jump(c, 0x93cbcfu); return;
}
__attribute__((noinline)) void fn_0093cbcf(X86 *RECOMP_CTX c) {
    {   /* 0093cbcf TEST BL,0x2 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93cbd2u; recomp_jump(c, 0x93cbe0u); return; }  /* 0093cbd2 JE 0x93cbe0 */
    c->eip = 0x93cbd2u; recomp_jump(c, 0x93cbd4u); return;
}
__attribute__((noinline)) void fn_0093cbd4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 0093cbd4 MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 0093cbd7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cbd8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093cbd9 MOV ECX,ESI */
    {   /* 0093cbdb CALL 0x93a830 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cbe0u);
        recomp_call(c, 0x93a830u);
    }
    c->eip = 0x93cbdbu; recomp_jump(c, 0x93cbe0u); return;
}
__attribute__((noinline)) void fn_0093cbe0(X86 *RECOMP_CTX c) {
    {   /* 0093cbe0 TEST BL,0x4 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x4u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93cbe3u; recomp_jump(c, 0x93cbf1u); return; }  /* 0093cbe3 JE 0x93cbf1 */
    c->eip = 0x93cbe3u; recomp_jump(c, 0x93cbe5u); return;
}
__attribute__((noinline)) void fn_0093cbe5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x18u));  /* 0093cbe5 MOV EDX,dword ptr [EBP + 0x18] */
    {   /* 0093cbe8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cbe9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093cbea MOV ECX,ESI */
    {   /* 0093cbec CALL 0x9388f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cbf1u);
        recomp_call(c, 0x9388f0u);
    }
    c->eip = 0x93cbecu; recomp_jump(c, 0x93cbf1u); return;
}
__attribute__((noinline)) void fn_0093cbf1(X86 *RECOMP_CTX c) {
    {   /* 0093cbf1 TEST BL,0x8 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x8u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93cbf4u; recomp_jump(c, 0x93ccb7u); return; }  /* 0093cbf4 JE 0x93ccb7 */
    c->eip = 0x93cbf4u; recomp_jump(c, 0x93cbfau); return;
}
__attribute__((noinline)) void fn_0093cbfa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x6cu))) & 0xffu);  /* 0093cbfa MOV AL,byte ptr [ESI + 0x6c] */
    {   /* 0093cbfd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93cbffu; recomp_jump(c, 0x93ccafu); return; }  /* 0093cbff JE 0x93ccaf */
    c->eip = 0x93cbffu; recomp_jump(c, 0x93cc05u); return;
}
__attribute__((noinline)) void fn_0093cc05(X86 *RECOMP_CTX c) {
    {   /* 0093cc05 TEST BL,0x10 */
        uint32_t r_ = ((uint8_t)c->r[3] & 0x10u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93cc08u; recomp_jump(c, 0x93ccafu); return; }  /* 0093cc08 JNE 0x93ccaf */
    c->eip = 0x93cc08u; recomp_jump(c, 0x93cc0eu); return;
}
__attribute__((noinline)) void fn_0093cc0e(X86 *RECOMP_CTX c) {
    {   /* 0093cc0e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cc0f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093cc10 MOV ECX,ESI */
    {   /* 0093cc12 CALL 0x938dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cc17u);
        recomp_call(c, 0x938dd0u);
    }
    c->eip = 0x93cc12u; recomp_jump(c, 0x93cc17u); return;
}
__attribute__((noinline)) void fn_0093cc17(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093cc17 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093cc1a MOV dword ptr FS:[0x0],ECX */
    {   /* 0093cc21 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093cc22 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093cc23 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093cc24 MOV ESP,EBP */
    {   /* 0093cc26 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0093cc27 RET 0x14 */
}
__attribute__((noinline)) void fn_0093ccaf(X86 *RECOMP_CTX c) {
    {   /* 0093ccaf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093ccb0 MOV ECX,ESI */
    {   /* 0093ccb2 CALL 0x938b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ccb7u);
        recomp_call(c, 0x938b90u);
    }
    c->eip = 0x93ccb2u; recomp_jump(c, 0x93ccb7u); return;
}
__attribute__((noinline)) void fn_0093ccb7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093ccb7 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093ccba POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093ccbb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093ccbc MOV dword ptr FS:[0x0],ECX */
    {   /* 0093ccc3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093ccc4 MOV ESP,EBP */
    {   /* 0093ccc6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0093ccc7 RET 0x14 */
}
__attribute__((noinline)) void fn_0093ccd0(X86 *RECOMP_CTX c) {
    {   /* 0093ccd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093ccd1 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0093ccd3 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0093ccd6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093ccd8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x93ccd9u; recomp_jump(c, 0x93ccdfu); return; }  /* 0093ccd9 JNE 0x93ccdf */
    c->eip = 0x93ccd9u; recomp_jump(c, 0x93ccdbu); return;
}
__attribute__((noinline)) void fn_0093ccdb(X86 *RECOMP_CTX c) {
    {   /* 0093ccdb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93ccddu; recomp_jump(c, 0x93cce4u); return;  /* 0093ccdd JMP 0x93cce4 */
}
__attribute__((noinline)) void fn_0093ccdf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0093ccdf MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0093cce2 SUB EAX,ECX */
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
    c->eip = 0x93cce2u; recomp_jump(c, 0x93cce4u); return;
}
__attribute__((noinline)) void fn_0093cce4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0093cce4 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0093cce8 CMP EAX,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x93cceau; recomp_jump(c, 0x93cd11u); return; }  /* 0093ccea JAE 0x93cd11 */
    c->eip = 0x93cceau; recomp_jump(c, 0x93ccecu); return;
}
__attribute__((noinline)) void fn_0093ccec(X86 *RECOMP_CTX c) {
    {   /* 0093ccec TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93cceeu; recomp_jump(c, 0x93ccf4u); return; }  /* 0093ccee JNE 0x93ccf4 */
    c->eip = 0x93cceeu; recomp_jump(c, 0x93ccf0u); return;
}
__attribute__((noinline)) void fn_0093ccf0(X86 *RECOMP_CTX c) {
    {   /* 0093ccf0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93ccf2u; recomp_jump(c, 0x93ccf9u); return;  /* 0093ccf2 JMP 0x93ccf9 */
}
__attribute__((noinline)) void fn_0093ccf4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0093ccf4 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0093ccf7 SUB EAX,ECX */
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
    c->eip = 0x93ccf7u; recomp_jump(c, 0x93ccf9u); return;
}
__attribute__((noinline)) void fn_0093ccf9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093ccf9 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[2] = (c->r[4] + 0x10u);  /* 0093ccfc LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0093cd00 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cd01 SUB EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    {   /* 0093cd03 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cd04 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093cd05 MOV ECX,ESI */
    {   /* 0093cd07 CALL 0x93b120 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cd0cu);
        recomp_call(c, 0x93b120u);
    }
    c->eip = 0x93cd07u; recomp_jump(c, 0x93cd0cu); return;
}
__attribute__((noinline)) void fn_0093cd0c(X86 *RECOMP_CTX c) {
    {   /* 0093cd0c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093cd0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093cd0e RET 0x8 */
}
__attribute__((noinline)) void fn_0093cd11(X86 *RECOMP_CTX c) {
    {   /* 0093cd11 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93cd13u; recomp_jump(c, 0x93cd3au); return; }  /* 0093cd13 JE 0x93cd3a */
    c->eip = 0x93cd13u; recomp_jump(c, 0x93cd15u); return;
}
__attribute__((noinline)) void fn_0093cd15(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0093cd15 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[2] = c->r[0];  /* 0093cd18 MOV EDX,EAX */
    {   /* 0093cd1a SUB EDX,ECX */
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
    {   /* 0093cd1c CMP EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x93cd1eu; recomp_jump(c, 0x93cd3au); return; }  /* 0093cd1e JAE 0x93cd3a */
    c->eip = 0x93cd1eu; recomp_jump(c, 0x93cd20u); return;
}
__attribute__((noinline)) void fn_0093cd20(X86 *RECOMP_CTX c) {
    {   /* 0093cd20 ADD ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 0093cd22 CMP ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93cd24u; recomp_jump(c, 0x93cd3au); return; }  /* 0093cd24 JE 0x93cd3a */
    c->eip = 0x93cd24u; recomp_jump(c, 0x93cd26u); return;
}
__attribute__((noinline)) void fn_0093cd26(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0093cd26 MOV EDI,EAX */
    {   /* 0093cd28 SUB EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    {   /* 0093cd2a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cd2b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cd2c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cd2d CALL 0x962120 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cd32u);
        recomp_call(c, 0x962120u);
    }
    c->eip = 0x93cd2du; recomp_jump(c, 0x93cd32u); return;
}
__attribute__((noinline)) void fn_0093cd32(X86 *RECOMP_CTX c) {
    {   /* 0093cd32 ADD ESP,0xc */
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
    {   /* 0093cd35 ADD EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0093cd37 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x93cd37u; recomp_jump(c, 0x93cd3au); return;
}
__attribute__((noinline)) void fn_0093cd3a(X86 *RECOMP_CTX c) {
    {   /* 0093cd3a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093cd3b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093cd3c RET 0x8 */
}
__attribute__((noinline)) void fn_0093cd40(X86 *RECOMP_CTX c) {
    {   /* 0093cd40 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0093cd41 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0093cd45 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cd46 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0093cd47 MOV EDI,ECX */
    c->r[6] = rd32((c->r[7] + 0x4u));  /* 0093cd49 MOV ESI,dword ptr [EDI + 0x4] */
    {   /* 0093cd4c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93cd4eu; recomp_jump(c, 0x93cd6eu); return; }  /* 0093cd4e JE 0x93cd6e */
    c->eip = 0x93cd4eu; recomp_jump(c, 0x93cd50u); return;
}
__attribute__((noinline)) void fn_0093cd50(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0093cd50 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0093cd53 SUB ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    c->r[0] = 0x92492493u;  /* 0093cd55 MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0093cd5a IMUL ECX */
    {   /* 0093cd5c ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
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
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093cd5e SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 0093cd61 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0093cd63 SHR EAX,0x1f */
    {   /* 0093cd66 ADD EAX,EDX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0093cd68 MOV dword ptr [ESP + 0x14],EAX */
    if (!c->eflags_zf) { c->eip = 0x93cd6cu; recomp_jump(c, 0x93cd72u); return; }  /* 0093cd6c JNE 0x93cd72 */
    c->eip = 0x93cd6cu; recomp_jump(c, 0x93cd6eu); return;
}
__attribute__((noinline)) void fn_0093cd6e(X86 *RECOMP_CTX c) {
    {   /* 0093cd6e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93cd70u; recomp_jump(c, 0x93cd89u); return;  /* 0093cd70 JMP 0x93cd89 */
}
__attribute__((noinline)) void fn_0093cd72(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0093cd72 MOV ECX,EBX */
    {   /* 0093cd74 SUB ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    c->r[0] = 0x92492493u;  /* 0093cd76 MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0093cd7b IMUL ECX */
    {   /* 0093cd7d ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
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
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093cd7f SAR EDX,0x4 */
    c->r[6] = c->r[2];  /* 0093cd82 MOV ESI,EDX */
    c->r[6] = shr32_f(c, c->r[6], 0x1fu);  /* 0093cd84 SHR ESI,0x1f */
    {   /* 0093cd87 ADD ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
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
    c->eip = 0x93cd87u; recomp_jump(c, 0x93cd89u); return;
}
__attribute__((noinline)) void fn_0093cd89(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0093cd89 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0093cd8d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cd8e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cd90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093cd91 MOV ECX,EDI */
    {   /* 0093cd93 CALL 0x93b530 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cd98u);
        recomp_call(c, 0x93b530u);
    }
    c->eip = 0x93cd93u; recomp_jump(c, 0x93cd98u); return;
}
__attribute__((noinline)) void fn_0093cd98(X86 *RECOMP_CTX c) {
    c->r[6] = imul2_32_f(c, c->r[6], 0x1cu);  /* 0093cd98 IMUL ESI,ESI,0x1c */
    {   /* 0093cd9b ADD ESI,dword ptr [EDI + 0x4] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[7] + 0x4u));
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
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0093cd9e MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0093cda2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0093cda3 MOV dword ptr [EAX],ESI */
    {   /* 0093cda5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093cda6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093cda7 RET 0xc */
}
__attribute__((noinline)) void fn_0093cdb0(X86 *RECOMP_CTX c) {
    {   /* 0093cdb0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cdb1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093cdb2 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 0093cdb4 MOV EAX,dword ptr [ESI + 0x34] */
    {   /* 0093cdb7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093cdb9 CMP EAX,EBX */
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
    {   /* 0093cdbb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x93cdbcu; recomp_jump(c, 0x93ce04u); return; }  /* 0093cdbc JNE 0x93ce04 */
    c->eip = 0x93cdbcu; recomp_jump(c, 0x93cdbeu); return;
}
__attribute__((noinline)) void fn_0093cdbe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb53d60u);  /* 0093cdbe MOV ECX,dword ptr [0xb53d60] */
    c->r[0] = rd32(0xb53d64u);  /* 0093cdc4 MOV EAX,dword ptr [0xb53d64] */
    {   /* 0093cdc9 CMP ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93cdcbu; recomp_jump(c, 0x93ce04u); return; }  /* 0093cdcb JE 0x93ce04 */
    c->eip = 0x93cdcbu; recomp_jump(c, 0x93cdcdu); return;
}
__attribute__((noinline)) void fn_0093cdcd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 0093cdcd LEA ECX,dword ptr [ECX] */
    c->eip = 0x93cdcdu; recomp_jump(c, 0x93cdd0u); return;
}
__attribute__((noinline)) void fn_0093cdd0(X86 *RECOMP_CTX c) {
    {   /* 0093cdd0 CMP dword ptr [ECX],ESI */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x93cdd2u; recomp_jump(c, 0x93cdddu); return; }  /* 0093cdd2 JE 0x93cddd */
    c->eip = 0x93cdd2u; recomp_jump(c, 0x93cdd4u); return;
}
__attribute__((noinline)) void fn_0093cdd4(X86 *RECOMP_CTX c) {
    {   /* 0093cdd4 ADD ECX,0x4 */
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
    {   /* 0093cdd7 CMP ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93cdd9u; recomp_jump(c, 0x93cdd0u); return; }  /* 0093cdd9 JNE 0x93cdd0 */
    c->eip = 0x93cdd9u; recomp_jump(c, 0x93cddbu); return;
}
__attribute__((noinline)) void fn_0093cddb(X86 *RECOMP_CTX c) {
    c->eip = 0x93cddbu; recomp_jump(c, 0x93ce04u); return;  /* 0093cddb JMP 0x93ce04 */
}
__attribute__((noinline)) void fn_0093cddd(X86 *RECOMP_CTX c) {
    {   /* 0093cddd CMP ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93cddfu; recomp_jump(c, 0x93ce04u); return; }  /* 0093cddf JE 0x93ce04 */
    c->eip = 0x93cddfu; recomp_jump(c, 0x93cde1u); return;
}
__attribute__((noinline)) void fn_0093cde1(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[1] + 0x4u);  /* 0093cde1 LEA EDX,dword ptr [ECX + 0x4] */
    {   /* 0093cde4 SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093cde6 SAR EAX,0x2 */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 0093cde9 SHL EAX,0x2 */
    {   /* 0093cdec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cded PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cdee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cdef CALL 0x962120 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cdf4u);
        recomp_call(c, 0x962120u);
    }
    c->eip = 0x93cdefu; recomp_jump(c, 0x93cdf4u); return;
}
__attribute__((noinline)) void fn_0093cdf4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb53d64u);  /* 0093cdf4 MOV EAX,dword ptr [0xb53d64] */
    {   /* 0093cdf9 ADD ESP,0xc */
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
    {   /* 0093cdfc SUB EAX,0x4 */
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
    wr32(0xb53d64u, (uint32_t)(c->r[0]));  /* 0093cdff MOV dword ptr [0xb53d64],EAX */
    c->eip = 0x93cdffu; recomp_jump(c, 0x93ce04u); return;
}
__attribute__((noinline)) void fn_0093ce04(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0093ce04 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0093ce07 DEC dword ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    {   /* 0093ce09 CMP dword ptr [ESI + 0x34],EBX */
        uint32_t ad_ = (c->r[6] + 0x34u);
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
    if (c->eflags_zf) { c->eip = 0x93ce0cu; recomp_jump(c, 0x93ce54u); return; }  /* 0093ce0c JE 0x93ce54 */
    c->eip = 0x93ce0cu; recomp_jump(c, 0x93ce0eu); return;
}
__attribute__((noinline)) void fn_0093ce0e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x38u));  /* 0093ce0e MOV EDI,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0093ce11 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0093ce14 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0093ce17 CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x93ce19u; recomp_jump(c, 0x93ce2bu); return; }  /* 0093ce19 JE 0x93ce2b */
    c->eip = 0x93ce19u; recomp_jump(c, 0x93ce1bu); return;
}
__attribute__((noinline)) void fn_0093ce1b(X86 *RECOMP_CTX c) {
    c->eip = 0x93ce1bu; recomp_jump(c, 0x93ce20u); return;  /* 0093ce1b JMP 0x93ce20 */
}
__attribute__((noinline)) void fn_0093ce20(X86 *RECOMP_CTX c) {
    {   /* 0093ce20 CMP dword ptr [EAX],ESI */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x93ce22u; recomp_jump(c, 0x93ce2bu); return; }  /* 0093ce22 JE 0x93ce2b */
    c->eip = 0x93ce22u; recomp_jump(c, 0x93ce24u); return;
}
__attribute__((noinline)) void fn_0093ce24(X86 *RECOMP_CTX c) {
    {   /* 0093ce24 ADD EAX,0x4 */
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
    {   /* 0093ce27 CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x93ce29u; recomp_jump(c, 0x93ce20u); return; }  /* 0093ce29 JNE 0x93ce20 */
    c->eip = 0x93ce29u; recomp_jump(c, 0x93ce2bu); return;
}
__attribute__((noinline)) void fn_0093ce2b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 0093ce2b MOV EDX,dword ptr [EDI + 0x8] */
    c->r[1] = (c->r[0] + 0x4u);  /* 0093ce2e LEA ECX,dword ptr [EAX + 0x4] */
    {   /* 0093ce31 SUB EDX,ECX */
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
    c->r[2] = sar32_f(c, c->r[2], 0x2u);  /* 0093ce33 SAR EDX,0x2 */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 0093ce36 SHL EDX,0x2 */
    {   /* 0093ce39 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ce3a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ce3b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ce3c CALL 0x962120 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ce41u);
        recomp_call(c, 0x962120u);
    }
    c->eip = 0x93ce3cu; recomp_jump(c, 0x93ce41u); return;
}
__attribute__((noinline)) void fn_0093ce41(X86 *RECOMP_CTX c) {
    {   /* 0093ce41 ADD dword ptr [EDI + 0x8],-0x4 */
        uint32_t ad_ = (c->r[7] + 0x8u);
        uint32_t a_ = rd32(ad_), b_ = 0xfffffffcu;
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
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 0093ce45 MOV EAX,dword ptr [ESI + 0x34] */
    {   /* 0093ce48 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ce49 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ce4eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93ce49u; recomp_jump(c, 0x93ce4eu); return;
}
__attribute__((noinline)) void fn_0093ce4e(X86 *RECOMP_CTX c) {
    {   /* 0093ce4e ADD ESP,0x10 */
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
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[3]));  /* 0093ce51 MOV dword ptr [ESI + 0x34],EBX */
    c->eip = 0x93ce51u; recomp_jump(c, 0x93ce54u); return;
}
__attribute__((noinline)) void fn_0093ce54(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0093ce54 MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 0093ce57 CMP dword ptr [ECX],EBX */
        uint32_t ad_ = c->r[1];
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
    if (!c->eflags_zf) { c->eip = 0x93ce59u; recomp_jump(c, 0x93cf93u); return; }  /* 0093ce59 JNE 0x93cf93 */
    c->eip = 0x93ce59u; recomp_jump(c, 0x93ce5fu); return;
}
__attribute__((noinline)) void fn_0093ce5f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0093ce5f MOV ECX,dword ptr [ESI] */
    {   /* 0093ce61 CMP byte ptr [ECX + 0x21],BL */
        uint32_t ad_ = (c->r[1] + 0x21u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93ce64u; recomp_jump(c, 0x93ce6du); return; }  /* 0093ce64 JE 0x93ce6d */
    c->eip = 0x93ce64u; recomp_jump(c, 0x93ce66u); return;
}
__attribute__((noinline)) void fn_0093ce66(X86 *RECOMP_CTX c) {
    {   /* 0093ce66 CALL 0x94fc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ce6bu);
        recomp_call(c, 0x94fc30u);
    }
    c->eip = 0x93ce66u; recomp_jump(c, 0x93ce6bu); return;
}
__attribute__((noinline)) void fn_0093ce6b(X86 *RECOMP_CTX c) {
    c->eip = 0x93ce6bu; recomp_jump(c, 0x93ce7eu); return;  /* 0093ce6b JMP 0x93ce7e */
}
__attribute__((noinline)) void fn_0093ce6d(X86 *RECOMP_CTX c) {
    {   /* 0093ce6d PUSH 0x3a */
        uint32_t v_ = 0x3au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ce6f PUSH 0xa5f8fc */
        uint32_t v_ = 0xa5f8fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093ce74 MOV ECX,0xad2ca8 */
    {   /* 0093ce79 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ce7eu);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93ce79u; recomp_jump(c, 0x93ce7eu); return;
}
__attribute__((noinline)) void fn_0093ce7e(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0093ce7e MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0093ce81 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93ce83u; recomp_jump(c, 0x93ce95u); return; }  /* 0093ce83 JE 0x93ce95 */
    c->eip = 0x93ce83u; recomp_jump(c, 0x93ce85u); return;
}
__attribute__((noinline)) void fn_0093ce85(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0093ce85 MOV ECX,EDI */
    {   /* 0093ce87 CALL 0x946520 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ce8cu);
        recomp_call(c, 0x946520u);
    }
    c->eip = 0x93ce87u; recomp_jump(c, 0x93ce8cu); return;
}
__attribute__((noinline)) void fn_0093ce8c(X86 *RECOMP_CTX c) {
    {   /* 0093ce8c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ce8d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ce92u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93ce8du; recomp_jump(c, 0x93ce92u); return;
}
__attribute__((noinline)) void fn_0093ce92(X86 *RECOMP_CTX c) {
    {   /* 0093ce92 ADD ESP,0x4 */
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
    c->eip = 0x93ce92u; recomp_jump(c, 0x93ce95u); return;
}
__attribute__((noinline)) void fn_0093ce95(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0093ce95 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 0093ce98 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ce99 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ce9eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93ce99u; recomp_jump(c, 0x93ce9eu); return;
}
__attribute__((noinline)) void fn_0093ce9e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0093ce9e MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0093cea1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cea2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cea7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93cea2u; recomp_jump(c, 0x93cea7u); return;
}
__attribute__((noinline)) void fn_0093cea7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0093cea7 MOV EDI,dword ptr [ESI + 0x8] */
    {   /* 0093ceaa ADD ESP,0x8 */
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
    {   /* 0093cead CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93ceafu; recomp_jump(c, 0x93cec1u); return; }  /* 0093ceaf JE 0x93cec1 */
    c->eip = 0x93ceafu; recomp_jump(c, 0x93ceb1u); return;
}
__attribute__((noinline)) void fn_0093ceb1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0093ceb1 MOV ECX,EDI */
    {   /* 0093ceb3 CALL 0x947d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ceb8u);
        recomp_call(c, 0x947d20u);
    }
    c->eip = 0x93ceb3u; recomp_jump(c, 0x93ceb8u); return;
}
__attribute__((noinline)) void fn_0093ceb8(X86 *RECOMP_CTX c) {
    {   /* 0093ceb8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ceb9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cebeu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93ceb9u; recomp_jump(c, 0x93cebeu); return;
}
__attribute__((noinline)) void fn_0093cebe(X86 *RECOMP_CTX c) {
    {   /* 0093cebe ADD ESP,0x4 */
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
    c->eip = 0x93cebeu; recomp_jump(c, 0x93cec1u); return;
}
__attribute__((noinline)) void fn_0093cec1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0093cec1 MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0093cec4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cec5 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cecau);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93cec5u; recomp_jump(c, 0x93cecau); return;
}
__attribute__((noinline)) void fn_0093ceca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0093ceca MOV ECX,dword ptr [ESI] */
    {   /* 0093cecc ADD ESP,0x4 */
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
    {   /* 0093cecf CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93ced1u; recomp_jump(c, 0x93ced9u); return; }  /* 0093ced1 JE 0x93ced9 */
    c->eip = 0x93ced1u; recomp_jump(c, 0x93ced3u); return;
}
__attribute__((noinline)) void fn_0093ced3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0093ced3 MOV EDX,dword ptr [ECX] */
    {   /* 0093ced5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ced7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x93ced9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93ced7u; recomp_jump(c, 0x93ced9u); return;
}
__attribute__((noinline)) void fn_0093ced9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0093ced9 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 0093cedc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cedd CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cee2u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93ceddu; recomp_jump(c, 0x93cee2u); return;
}
__attribute__((noinline)) void fn_0093cee2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x38u));  /* 0093cee2 MOV EDI,dword ptr [ESI + 0x38] */
    {   /* 0093cee5 ADD ESP,0x4 */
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
    {   /* 0093cee8 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93ceeau; recomp_jump(c, 0x93cefcu); return; }  /* 0093ceea JE 0x93cefc */
    c->eip = 0x93ceeau; recomp_jump(c, 0x93ceecu); return;
}
__attribute__((noinline)) void fn_0093ceec(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0093ceec MOV ECX,EDI */
    {   /* 0093ceee CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cef3u);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x93ceeeu; recomp_jump(c, 0x93cef3u); return;
}
__attribute__((noinline)) void fn_0093cef3(X86 *RECOMP_CTX c) {
    {   /* 0093cef3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cef4 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cef9u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93cef4u; recomp_jump(c, 0x93cef9u); return;
}
__attribute__((noinline)) void fn_0093cef9(X86 *RECOMP_CTX c) {
    {   /* 0093cef9 ADD ESP,0x4 */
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
    c->eip = 0x93cef9u; recomp_jump(c, 0x93cefcu); return;
}
__attribute__((noinline)) void fn_0093cefc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0093cefc MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 0093ceff PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cf00 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf05u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93cf00u; recomp_jump(c, 0x93cf05u); return;
}
__attribute__((noinline)) void fn_0093cf05(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 0093cf05 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 0093cf08 ADD ESP,0x4 */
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
    {   /* 0093cf0b CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93cf0du; recomp_jump(c, 0x93cf1fu); return; }  /* 0093cf0d JE 0x93cf1f */
    c->eip = 0x93cf0du; recomp_jump(c, 0x93cf0fu); return;
}
__attribute__((noinline)) void fn_0093cf0f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0093cf0f MOV ECX,EDI */
    {   /* 0093cf11 CALL 0x94fba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf16u);
        recomp_call(c, 0x94fba0u);
    }
    c->eip = 0x93cf11u; recomp_jump(c, 0x93cf16u); return;
}
__attribute__((noinline)) void fn_0093cf16(X86 *RECOMP_CTX c) {
    {   /* 0093cf16 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cf17 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf1cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93cf17u; recomp_jump(c, 0x93cf1cu); return;
}
__attribute__((noinline)) void fn_0093cf1c(X86 *RECOMP_CTX c) {
    {   /* 0093cf1c ADD ESP,0x4 */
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
    c->eip = 0x93cf1cu; recomp_jump(c, 0x93cf1fu); return;
}
__attribute__((noinline)) void fn_0093cf1f(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4cu));  /* 0093cf1f MOV EDI,dword ptr [ESI + 0x4c] */
    {   /* 0093cf22 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93cf24u; recomp_jump(c, 0x93cf36u); return; }  /* 0093cf24 JE 0x93cf36 */
    c->eip = 0x93cf24u; recomp_jump(c, 0x93cf26u); return;
}
__attribute__((noinline)) void fn_0093cf26(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0093cf26 MOV ECX,EDI */
    {   /* 0093cf28 CALL 0x939120 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf2du);
        recomp_call(c, 0x939120u);
    }
    c->eip = 0x93cf28u; recomp_jump(c, 0x93cf2du); return;
}
__attribute__((noinline)) void fn_0093cf2d(X86 *RECOMP_CTX c) {
    {   /* 0093cf2d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cf2e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf33u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93cf2eu; recomp_jump(c, 0x93cf33u); return;
}
__attribute__((noinline)) void fn_0093cf33(X86 *RECOMP_CTX c) {
    {   /* 0093cf33 ADD ESP,0x4 */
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
    c->eip = 0x93cf33u; recomp_jump(c, 0x93cf36u); return;
}
__attribute__((noinline)) void fn_0093cf36(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x5cu));  /* 0093cf36 MOV EDI,dword ptr [ESI + 0x5c] */
    {   /* 0093cf39 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93cf3bu; recomp_jump(c, 0x93cf4du); return; }  /* 0093cf3b JE 0x93cf4d */
    c->eip = 0x93cf3bu; recomp_jump(c, 0x93cf3du); return;
}
__attribute__((noinline)) void fn_0093cf3d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0093cf3d MOV ECX,EDI */
    {   /* 0093cf3f CALL 0x94f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf44u);
        recomp_call(c, 0x94f0b0u);
    }
    c->eip = 0x93cf3fu; recomp_jump(c, 0x93cf44u); return;
}
__attribute__((noinline)) void fn_0093cf44(X86 *RECOMP_CTX c) {
    {   /* 0093cf44 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cf45 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf4au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93cf45u; recomp_jump(c, 0x93cf4au); return;
}
__attribute__((noinline)) void fn_0093cf4a(X86 *RECOMP_CTX c) {
    {   /* 0093cf4a ADD ESP,0x4 */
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
    c->eip = 0x93cf4au; recomp_jump(c, 0x93cf4du); return;
}
__attribute__((noinline)) void fn_0093cf4d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x60u));  /* 0093cf4d MOV EDI,dword ptr [ESI + 0x60] */
    {   /* 0093cf50 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93cf52u; recomp_jump(c, 0x93cf64u); return; }  /* 0093cf52 JE 0x93cf64 */
    c->eip = 0x93cf52u; recomp_jump(c, 0x93cf54u); return;
}
__attribute__((noinline)) void fn_0093cf54(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0093cf54 MOV ECX,EDI */
    {   /* 0093cf56 CALL 0x946520 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf5bu);
        recomp_call(c, 0x946520u);
    }
    c->eip = 0x93cf56u; recomp_jump(c, 0x93cf5bu); return;
}
__attribute__((noinline)) void fn_0093cf5b(X86 *RECOMP_CTX c) {
    {   /* 0093cf5b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cf5c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf61u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93cf5cu; recomp_jump(c, 0x93cf61u); return;
}
__attribute__((noinline)) void fn_0093cf61(X86 *RECOMP_CTX c) {
    {   /* 0093cf61 ADD ESP,0x4 */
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
    c->eip = 0x93cf61u; recomp_jump(c, 0x93cf64u); return;
}
__attribute__((noinline)) void fn_0093cf64(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x2cu));  /* 0093cf64 MOV EDX,dword ptr [ESI + 0x2c] */
    {   /* 0093cf67 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cf68 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf6du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93cf68u; recomp_jump(c, 0x93cf6du); return;
}
__attribute__((noinline)) void fn_0093cf6d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x50u));  /* 0093cf6d MOV EDI,dword ptr [ESI + 0x50] */
    {   /* 0093cf70 ADD ESP,0x4 */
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
    {   /* 0093cf73 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93cf75u; recomp_jump(c, 0x93cf87u); return; }  /* 0093cf75 JE 0x93cf87 */
    c->eip = 0x93cf75u; recomp_jump(c, 0x93cf77u); return;
}
__attribute__((noinline)) void fn_0093cf77(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0093cf77 MOV ECX,EDI */
    {   /* 0093cf79 CALL 0x939280 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf7eu);
        recomp_call(c, 0x939280u);
    }
    c->eip = 0x93cf79u; recomp_jump(c, 0x93cf7eu); return;
}
__attribute__((noinline)) void fn_0093cf7e(X86 *RECOMP_CTX c) {
    {   /* 0093cf7e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cf7f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf84u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93cf7fu; recomp_jump(c, 0x93cf84u); return;
}
__attribute__((noinline)) void fn_0093cf84(X86 *RECOMP_CTX c) {
    {   /* 0093cf84 ADD ESP,0x4 */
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
    c->eip = 0x93cf84u; recomp_jump(c, 0x93cf87u); return;
}
__attribute__((noinline)) void fn_0093cf87(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x68u));  /* 0093cf87 MOV EAX,dword ptr [ESI + 0x68] */
    {   /* 0093cf8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cf8b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93cf90u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93cf8bu; recomp_jump(c, 0x93cf90u); return;
}
__attribute__((noinline)) void fn_0093cf90(X86 *RECOMP_CTX c) {
    {   /* 0093cf90 ADD ESP,0x4 */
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
    c->eip = 0x93cf90u; recomp_jump(c, 0x93cf93u); return;
}
__attribute__((noinline)) void fn_0093cf93(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0093cf93 MOV dword ptr [ESI + 0x4],EBX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0093cf96 MOV dword ptr [ESI + 0xc],EBX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 0093cf99 MOV dword ptr [ESI + 0x10],EBX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0093cf9c MOV dword ptr [ESI + 0x8],EBX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 0093cf9f MOV dword ptr [ESI + 0x14],EBX */
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0093cfa2 MOV dword ptr [ESI],EBX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[3]));  /* 0093cfa4 MOV dword ptr [ESI + 0x30],EBX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[3]));  /* 0093cfa7 MOV dword ptr [ESI + 0x40],EBX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[3]));  /* 0093cfaa MOV dword ptr [ESI + 0x38],EBX */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 0093cfad MOV dword ptr [ESI + 0x58],EBX */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[3]));  /* 0093cfb0 MOV dword ptr [ESI + 0x4c],EBX */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[3]));  /* 0093cfb3 MOV dword ptr [ESI + 0x5c],EBX */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 0093cfb6 MOV dword ptr [ESI + 0x60],EBX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[3]));  /* 0093cfb9 MOV dword ptr [ESI + 0x2c],EBX */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[3]));  /* 0093cfbc MOV dword ptr [ESI + 0x50],EBX */
    wr32((c->r[6] + 0x68u), (uint32_t)(c->r[3]));  /* 0093cfbf MOV dword ptr [ESI + 0x68],EBX */
    c->r[0] = rd32(0xb53d58u);  /* 0093cfc2 MOV EAX,dword ptr [0xb53d58] */
    {   /* 0093cfc7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093cfc8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093cfc9 DEC EAX */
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
    {   /* 0093cfca POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(0xb53d58u, (uint32_t)(c->r[0]));  /* 0093cfcb MOV dword ptr [0xb53d58],EAX */
    if (!c->eflags_zf) { c->eip = 0x93cfd0u; recomp_jump(c, 0x93cfd7u); return; }  /* 0093cfd0 JNE 0x93cfd7 */
    c->eip = 0x93cfd0u; recomp_jump(c, 0x93cfd2u); return;
}
__attribute__((noinline)) void fn_0093cfd2(X86 *RECOMP_CTX c) {
    c->eip = 0x93cfd2u; recomp_jump(c, 0x936a90u); return;  /* 0093cfd2 JMP 0x936a90 */
}
__attribute__((noinline)) void fn_0093cfd7(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093cfd7 RET */
}
__attribute__((noinline)) void fn_0093cfe0(X86 *RECOMP_CTX c) {
    {   /* 0093cfe0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093cfe1 MOV EBP,ESP */
    {   /* 0093cfe3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093cfe5 PUSH 0x996903 */
        uint32_t v_ = 0x996903u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093cfea MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093cff0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093cff1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093cff8 SUB ESP,0x98 */
        uint32_t a_ = c->r[4], b_ = 0x98u;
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
    {   /* 0093cffe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0093cfff MOV EBX,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x45u))) & 0xffu);  /* 0093d001 MOV AL,byte ptr [EBX + 0x45] */
    {   /* 0093d004 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093d006 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d007 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093d008 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[3]));  /* 0093d00b MOV dword ptr [EBP + -0x14],EBX */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093d00e MOV dword ptr [EBP + -0x4],0x0 */
    if (!c->eflags_zf) { c->eip = 0x93d015u; recomp_jump(c, 0x93d3bbu); return; }  /* 0093d015 JNE 0x93d3bb */
    c->eip = 0x93d015u; recomp_jump(c, 0x93d01bu); return;
}
__attribute__((noinline)) void fn_0093d01b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x5cu));  /* 0093d01b MOV EAX,dword ptr [EBX + 0x5c] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0093d01e MOV ECX,dword ptr [EBP + 0xc] */
    wr32(0xb53da0u, (uint32_t)(c->r[0]));  /* 0093d021 MOV dword ptr [0xb53da0],EAX */
    {   /* 0093d026 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[3]);  /* 0093d027 MOV ECX,dword ptr [EBX] */
    {   /* 0093d029 CALL 0x94faa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d02eu);
        recomp_call(c, 0x94faa0u);
    }
    c->eip = 0x93d029u; recomp_jump(c, 0x93d02eu); return;
}
__attribute__((noinline)) void fn_0093d02e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x24u));  /* 0093d02e MOV EDX,dword ptr [EBX + 0x24] */
    c->r[1] = rd32(c->r[3]);  /* 0093d031 MOV ECX,dword ptr [EBX] */
    {   /* 0093d033 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d034 CALL 0x9518b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d039u);
        recomp_call(c, 0x9518b0u);
    }
    c->eip = 0x93d034u; recomp_jump(c, 0x93d039u); return;
}
__attribute__((noinline)) void fn_0093d039(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xcu));  /* 0093d039 MOV EAX,dword ptr [EBX + 0xc] */
    c->r[1] = rd32((c->r[3] + 0x60u));  /* 0093d03c MOV ECX,dword ptr [EBX + 0x60] */
    {   /* 0093d03f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d040 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x5cu));  /* 0093d041 MOV ECX,dword ptr [EBX + 0x5c] */
    {   /* 0093d044 CALL 0x94f5a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d049u);
        recomp_call(c, 0x94f5a0u);
    }
    c->eip = 0x93d044u; recomp_jump(c, 0x93d049u); return;
}
__attribute__((noinline)) void fn_0093d049(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x60u));  /* 0093d049 MOV EDX,dword ptr [EBX + 0x60] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[2] + 0x20u))) & 0xffffu);  /* 0093d04c MOV AX,word ptr [EDX + 0x20] */
    c->r[6] = rd32(c->r[3]);  /* 0093d050 MOV ESI,dword ptr [EBX] */
    wr16((c->r[3] + 0x64u), (uint16_t)((uint16_t)c->r[0]));  /* 0093d052 MOV word ptr [EBX + 0x64],AX */
    c->r[0] = rd32((c->r[6] + 0x98u));  /* 0093d056 MOV EAX,dword ptr [ESI + 0x98] */
    {   /* 0093d05c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93d05eu; recomp_jump(c, 0x93d079u); return; }  /* 0093d05e JE 0x93d079 */
    c->eip = 0x93d05eu; recomp_jump(c, 0x93d060u); return;
}
__attribute__((noinline)) void fn_0093d060(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x9cu));  /* 0093d060 MOV ECX,dword ptr [ESI + 0x9c] */
    {   /* 0093d066 SUB ECX,EAX */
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
    c->r[0] = 0x30c30c31u;  /* 0093d068 MOV EAX,0x30c30c31 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0093d06d IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093d06f SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 0093d072 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0093d074 SHR EAX,0x1f */
    {   /* 0093d077 ADD EAX,EDX */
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
    c->eip = 0x93d077u; recomp_jump(c, 0x93d079u); return;
}
__attribute__((noinline)) void fn_0093d079(X86 *RECOMP_CTX c) {
    {   /* 0093d079 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x84u);  /* 0093d07a LEA ECX,dword ptr [ESI + 0x84] */
    {   /* 0093d080 CALL 0x9528b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d085u);
        recomp_call(c, 0x9528b0u);
    }
    c->eip = 0x93d080u; recomp_jump(c, 0x93d085u); return;
}
__attribute__((noinline)) void fn_0093d085(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0xcu));  /* 0093d085 MOV EAX,dword ptr [EBX + 0xc] */
    c->r[0] = rd32((c->r[0] + 0x38u));  /* 0093d088 MOV EAX,dword ptr [EAX + 0x38] */
    {   /* 0093d08b CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x93d08eu; recomp_jump(c, 0x93d097u); return; }  /* 0093d08e JNE 0x93d097 */
    c->eip = 0x93d08eu; recomp_jump(c, 0x93d090u); return;
}
__attribute__((noinline)) void fn_0093d090(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0093d090 MOV ECX,EBX */
    {   /* 0093d092 CALL 0x93c920 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d097u);
        recomp_call(c, 0x93c920u);
    }
    c->eip = 0x93d092u; recomp_jump(c, 0x93d097u); return;
}
__attribute__((noinline)) void fn_0093d097(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0093d097 MOV EAX,dword ptr [EBX] */
    c->r[1] = rd32((c->r[3] + 0x10u));  /* 0093d099 MOV ECX,dword ptr [EBX + 0x10] */
    {   /* 0093d09c ADD EAX,0xf4 */
        uint32_t a_ = c->r[0], b_ = 0xf4u;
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
    {   /* 0093d0a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d0a2 CALL 0x9435c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d0a7u);
        recomp_call(c, 0x9435c0u);
    }
    c->eip = 0x93d0a2u; recomp_jump(c, 0x93d0a7u); return;
}
__attribute__((noinline)) void fn_0093d0a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0093d0a7 MOV EAX,dword ptr [EBX] */
    c->r[1] = rd32((c->r[0] + 0xd4u));  /* 0093d0a9 MOV ECX,dword ptr [EAX + 0xd4] */
    c->r[2] = rd32((c->r[0] + 0xc0u));  /* 0093d0af MOV EDX,dword ptr [EAX + 0xc0] */
    {   /* 0093d0b5 ADD EAX,0x84 */
        uint32_t a_ = c->r[0], b_ = 0x84u;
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
    {   /* 0093d0ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d0bb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0093d0bc MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0093d0bf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d0c0 CALL 0x948520 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d0c5u);
        recomp_call(c, 0x948520u);
    }
    c->eip = 0x93d0c0u; recomp_jump(c, 0x93d0c5u); return;
}
__attribute__((noinline)) void fn_0093d0c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4cu));  /* 0093d0c5 MOV EAX,dword ptr [EBX + 0x4c] */
    {   /* 0093d0c8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93d0cau; recomp_jump(c, 0x93d11cu); return; }  /* 0093d0ca JE 0x93d11c */
    c->eip = 0x93d0cau; recomp_jump(c, 0x93d0ccu); return;
}
__attribute__((noinline)) void fn_0093d0cc(X86 *RECOMP_CTX c) {
    {   /* 0093d0cc XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[7];  /* 0093d0ce MOV EDI,EDI */
    c->eip = 0x93d0ceu; recomp_jump(c, 0x93d0d0u); return;
}
__attribute__((noinline)) void fn_0093d0d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4cu));  /* 0093d0d0 MOV EAX,dword ptr [EBX + 0x4c] */
    {   /* 0093d0d3 CMP ESI,dword ptr [EAX] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[0]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93d0d5u; recomp_jump(c, 0x93d0eeu); return; }  /* 0093d0d5 JGE 0x93d0ee */
    c->eip = 0x93d0d5u; recomp_jump(c, 0x93d0d7u); return;
}
__attribute__((noinline)) void fn_0093d0d7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 0093d0d7 MOV EDI,dword ptr [EAX + 0x4] */
    c->r[1] = c->r[6];  /* 0093d0da MOV ECX,ESI */
    c->r[1] = shl32_f(c, c->r[1], 0x5u);  /* 0093d0dc SHL ECX,0x5 */
    {   /* 0093d0df ADD ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 0093d0e1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0093d0e2 MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0093d0e5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d0e6 CALL 0x947930 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d0ebu);
        recomp_call(c, 0x947930u);
    }
    c->eip = 0x93d0e6u; recomp_jump(c, 0x93d0ebu); return;
}
__attribute__((noinline)) void fn_0093d0eb(X86 *RECOMP_CTX c) {
    {   /* 0093d0eb INC ESI */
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
    c->eip = 0x93d0ecu; recomp_jump(c, 0x93d0d0u); return;  /* 0093d0ec JMP 0x93d0d0 */
}
__attribute__((noinline)) void fn_0093d0ee(X86 *RECOMP_CTX c) {
    {   /* 0093d0ee XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93d0eeu; recomp_jump(c, 0x93d0f0u); return;
}
__attribute__((noinline)) void fn_0093d0f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4cu));  /* 0093d0f0 MOV EAX,dword ptr [EBX + 0x4c] */
    {   /* 0093d0f3 CMP ESI,dword ptr [EAX + 0x10] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[0] + 0x10u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93d0f6u; recomp_jump(c, 0x93d11cu); return; }  /* 0093d0f6 JGE 0x93d11c */
    c->eip = 0x93d0f6u; recomp_jump(c, 0x93d0f8u); return;
}
__attribute__((noinline)) void fn_0093d0f8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0x14u));  /* 0093d0f8 MOV EDI,dword ptr [EAX + 0x14] */
    {   /* 0093d0fb XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0xb53d55u)) & 0xffu);  /* 0093d0fd MOV DL,byte ptr [0xb53d55] */
    c->r[1] = c->r[6];  /* 0093d103 MOV ECX,ESI */
    c->r[1] = shl32_f(c, c->r[1], 0x5u);  /* 0093d105 SHL ECX,0x5 */
    {   /* 0093d108 ADD ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 0093d10a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[3] + 0x60u));  /* 0093d10b MOV EDX,dword ptr [EBX + 0x60] */
    {   /* 0093d10e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x5cu));  /* 0093d10f MOV ECX,dword ptr [EBX + 0x5c] */
    {   /* 0093d112 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d113 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d114 CALL 0x9494d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d119u);
        recomp_call(c, 0x9494d0u);
    }
    c->eip = 0x93d114u; recomp_jump(c, 0x93d119u); return;
}
__attribute__((noinline)) void fn_0093d119(X86 *RECOMP_CTX c) {
    {   /* 0093d119 INC ESI */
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
    c->eip = 0x93d11au; recomp_jump(c, 0x93d0f0u); return;  /* 0093d11a JMP 0x93d0f0 */
}
__attribute__((noinline)) void fn_0093d11c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x10u))) & 0xffu);  /* 0093d11c MOV AL,byte ptr [EBP + 0x10] */
    {   /* 0093d11f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93d121u; recomp_jump(c, 0x93d137u); return; }  /* 0093d121 JE 0x93d137 */
    c->eip = 0x93d121u; recomp_jump(c, 0x93d123u); return;
}
__attribute__((noinline)) void fn_0093d123(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0093d123 MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 0093d126 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d128 CALL 0x947000 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d12du);
        recomp_call(c, 0x947000u);
    }
    c->eip = 0x93d128u; recomp_jump(c, 0x93d12du); return;
}
__attribute__((noinline)) void fn_0093d12d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x60u));  /* 0093d12d MOV ECX,dword ptr [EBX + 0x60] */
    {   /* 0093d130 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d132 CALL 0x947000 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d137u);
        recomp_call(c, 0x947000u);
    }
    c->eip = 0x93d132u; recomp_jump(c, 0x93d137u); return;
}
__attribute__((noinline)) void fn_0093d137(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0093d137 MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 0093d13a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93d13cu; recomp_jump(c, 0x93d196u); return; }  /* 0093d13c JE 0x93d196 */
    c->eip = 0x93d13cu; recomp_jump(c, 0x93d13eu); return;
}
__attribute__((noinline)) void fn_0093d13e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffff78u);  /* 0093d13e LEA ECX,dword ptr [EBP + -0x88] */
    {   /* 0093d144 CALL 0x953720 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d149u);
        recomp_call(c, 0x953720u);
    }
    c->eip = 0x93d144u; recomp_jump(c, 0x93d149u); return;
}
__attribute__((noinline)) void fn_0093d149(X86 *RECOMP_CTX c) {
    c->r[1] = 0x10u;  /* 0093d149 MOV ECX,0x10 */
    c->r[7] = (c->r[5] + 0xffffff78u);  /* 0093d14e LEA EDI,dword ptr [EBP + -0x88] */
    c->r[0] = (c->r[5] + 0xffffff78u);  /* 0093d154 LEA EAX,dword ptr [EBP + -0x88] */
    rep_movsd(c);  /* 0093d15a MOVSD.REP */
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0093d15c MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 0093d15f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d160 CALL 0x9442c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d165u);
        recomp_call(c, 0x9442c0u);
    }
    c->eip = 0x93d160u; recomp_jump(c, 0x93d165u); return;
}
__attribute__((noinline)) void fn_0093d165(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffff78u);  /* 0093d165 LEA ECX,dword ptr [EBP + -0x88] */
    {   /* 0093d16b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0093d16c MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0093d16f CALL 0x947780 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d174u);
        recomp_call(c, 0x947780u);
    }
    c->eip = 0x93d16fu; recomp_jump(c, 0x93d174u); return;
}
__attribute__((noinline)) void fn_0093d174(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x60u));  /* 0093d174 MOV ECX,dword ptr [EBX + 0x60] */
    c->r[2] = (c->r[5] + 0xffffff78u);  /* 0093d177 LEA EDX,dword ptr [EBP + -0x88] */
    {   /* 0093d17d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d17e CALL 0x9442c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d183u);
        recomp_call(c, 0x9442c0u);
    }
    c->eip = 0x93d17eu; recomp_jump(c, 0x93d183u); return;
}
__attribute__((noinline)) void fn_0093d183(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x58u));  /* 0093d183 MOV ECX,dword ptr [EBX + 0x58] */
    {   /* 0093d186 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93d188u; recomp_jump(c, 0x93d196u); return; }  /* 0093d188 JE 0x93d196 */
    c->eip = 0x93d188u; recomp_jump(c, 0x93d18au); return;
}
__attribute__((noinline)) void fn_0093d18a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffff78u);  /* 0093d18a LEA EAX,dword ptr [EBP + -0x88] */
    {   /* 0093d190 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d191 CALL 0x939180 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d196u);
        recomp_call(c, 0x939180u);
    }
    c->eip = 0x93d191u; recomp_jump(c, 0x93d196u); return;
}
__attribute__((noinline)) void fn_0093d196(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffbcu);  /* 0093d196 LEA ECX,dword ptr [EBP + -0x44] */
    {   /* 0093d199 CALL 0x953c60 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d19eu);
        recomp_call(c, 0x953c60u);
    }
    c->eip = 0x93d199u; recomp_jump(c, 0x93d19eu); return;
}
__attribute__((noinline)) void fn_0093d19e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffbcu);  /* 0093d19e LEA ECX,dword ptr [EBP + -0x44] */
    {   /* 0093d1a1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0093d1a2 MOV ECX,dword ptr [EBX + 0x4] */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0093d1a5 MOV byte ptr [EBP + -0x4],0x1 */
    {   /* 0093d1a9 CALL 0x9441f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d1aeu);
        recomp_call(c, 0x9441f0u);
    }
    c->eip = 0x93d1a9u; recomp_jump(c, 0x93d1aeu); return;
}
__attribute__((noinline)) void fn_0093d1ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0093d1ae MOV ECX,dword ptr [EBX + 0x8] */
    c->r[2] = (c->r[5] + 0xffffffbcu);  /* 0093d1b1 LEA EDX,dword ptr [EBP + -0x44] */
    {   /* 0093d1b4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d1b5 CALL 0x948920 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d1bau);
        recomp_call(c, 0x948920u);
    }
    c->eip = 0x93d1b5u; recomp_jump(c, 0x93d1bau); return;
}
__attribute__((noinline)) void fn_0093d1ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x60u));  /* 0093d1ba MOV ECX,dword ptr [EBX + 0x60] */
    c->r[0] = (c->r[5] + 0xffffffbcu);  /* 0093d1bd LEA EAX,dword ptr [EBP + -0x44] */
    {   /* 0093d1c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d1c1 CALL 0x9441f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d1c6u);
        recomp_call(c, 0x9441f0u);
    }
    c->eip = 0x93d1c1u; recomp_jump(c, 0x93d1c6u); return;
}
__attribute__((noinline)) void fn_0093d1c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xffffffbcu));  /* 0093d1c6 MOV EDX,dword ptr [EBP + -0x44] */
    c->r[1] = rd32((c->r[3] + 0x40u));  /* 0093d1c9 MOV ECX,dword ptr [EBX + 0x40] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0093d1cc MOV dword ptr [ECX],EDX */
    c->r[0] = rd32((c->r[5] + 0xffffffc0u));  /* 0093d1ce MOV EAX,dword ptr [EBP + -0x40] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0093d1d1 MOV dword ptr [ECX + 0x4],EAX */
    c->r[2] = rd32((c->r[5] + 0xffffffc4u));  /* 0093d1d4 MOV EDX,dword ptr [EBP + -0x3c] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0093d1d7 MOV dword ptr [ECX + 0x8],EDX */
    c->r[0] = rd32((c->r[3] + 0x40u));  /* 0093d1da MOV EAX,dword ptr [EBX + 0x40] */
    c->r[1] = rd32((c->r[5] + 0xffffffd4u));  /* 0093d1dd MOV ECX,dword ptr [EBP + -0x2c] */
    {   /* 0093d1e0 ADD EAX,0xc */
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
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0093d1e3 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32((c->r[5] + 0xffffffd8u));  /* 0093d1e5 MOV EDX,dword ptr [EBP + -0x28] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0093d1e8 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 0093d1eb MOV ECX,dword ptr [EBP + -0x24] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0093d1ee MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = rd32((c->r[3] + 0x40u));  /* 0093d1f1 MOV ECX,dword ptr [EBX + 0x40] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0093d1f4 FLD float ptr [ECX + 0x4] */
    fpush(c, (double)rdf32(c->r[1]));  /* 0093d1f7 FLD float ptr [ECX] */
    {   /* 0093d1f9 FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fxch(c, 1);  /* 0093d1ff FXCH ST0,ST1 */
    {   /* 0093d201 FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0093d207 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0093d209 FMUL ST1 */
    fpush_st(c, 2);  /* 0093d20b FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0093d20d FMUL ST3 */
    {   /* 0093d20f FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093d211 FSTP float ptr [EBP + 0x10] */
        wrf32((c->r[5] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[5] + 0x10u));  /* 0093d214 MOV EDX,dword ptr [EBP + 0x10] */
    fdrop(c);  /* 0093d217 FSTP ST0 */
    c->r[2] = sar32_f(c, c->r[2], 0x1u);  /* 0093d219 SAR EDX,0x1 */
    fdrop(c);  /* 0093d21b FSTP ST0 */
    {   /* 0093d21d ADD EDX,0x1fc00000 */
        uint32_t a_ = c->r[2], b_ = 0x1fc00000u;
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
    fpush(c, (double)rdf32((c->r[1] + 0x10u)));  /* 0093d223 FLD float ptr [ECX + 0x10] */
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[2]));  /* 0093d226 MOV dword ptr [EBP + 0x10],EDX */
    fpush(c, (double)rdf32(c->r[1]));  /* 0093d229 FLD float ptr [ECX] */
    {   /* 0093d22b FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fxch(c, 1);  /* 0093d231 FXCH ST0,ST1 */
    {   /* 0093d233 FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0093d239 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0093d23b FMUL ST1 */
    fpush_st(c, 2);  /* 0093d23d FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0093d23f FMUL ST3 */
    {   /* 0093d241 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093d243 FSTP float ptr [EBP + 0xc] */
        wrf32((c->r[5] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0093d246 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 0093d249 SAR EAX,0x1 */
    fdrop(c);  /* 0093d24b FSTP ST0 */
    {   /* 0093d24d ADD EAX,0x1fc00000 */
        uint32_t a_ = c->r[0], b_ = 0x1fc00000u;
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
    fdrop(c);  /* 0093d252 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[5] + 0x10u)));  /* 0093d254 FLD float ptr [EBP + 0x10] */
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0093d257 MOV dword ptr [EBP + 0xc],EAX */
    {   /* 0093d25a FCOMP float ptr [EBP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[5] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093d25d FNSTSW AX */
    {   /* 0093d25f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93d262u; recomp_jump(c, 0x93d296u); return; }  /* 0093d262 JE 0x93d296 */
    c->eip = 0x93d262u; recomp_jump(c, 0x93d264u); return;
}
__attribute__((noinline)) void fn_0093d264(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x10u)));  /* 0093d264 FLD float ptr [ECX + 0x10] */
    fpush(c, (double)rdf32(c->r[1]));  /* 0093d267 FLD float ptr [ECX] */
    {   /* 0093d269 FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fxch(c, 1);  /* 0093d26f FXCH ST0,ST1 */
    {   /* 0093d271 FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0093d277 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0093d279 FMUL ST1 */
    fpush_st(c, 2);  /* 0093d27b FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0093d27d FMUL ST3 */
    {   /* 0093d27f FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093d281 FSTP float ptr [EBP + 0xc] */
        wrf32((c->r[5] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0093d284 MOV EDX,dword ptr [EBP + 0xc] */
    c->r[2] = sar32_f(c, c->r[2], 0x1u);  /* 0093d287 SAR EDX,0x1 */
    fdrop(c);  /* 0093d289 FSTP ST0 */
    {   /* 0093d28b ADD EDX,0x1fc00000 */
        uint32_t a_ = c->r[2], b_ = 0x1fc00000u;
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
    fdrop(c);  /* 0093d291 FSTP ST0 */
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[2]));  /* 0093d293 MOV dword ptr [EBP + 0x10],EDX */
    c->eip = 0x93d293u; recomp_jump(c, 0x93d296u); return;
}
__attribute__((noinline)) void fn_0093d296(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0093d296 FLD float ptr [ECX + 0x4] */
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 0093d299 FLD float ptr [ECX + 0xc] */
    {   /* 0093d29c FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fxch(c, 1);  /* 0093d2a2 FXCH ST0,ST1 */
    {   /* 0093d2a4 FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0093d2aa FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0093d2ac FMUL ST1 */
    fpush_st(c, 2);  /* 0093d2ae FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0093d2b0 FMUL ST3 */
    {   /* 0093d2b2 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093d2b4 FSTP float ptr [EBP + 0xc] */
        wrf32((c->r[5] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0093d2b7 MOV EAX,dword ptr [EBP + 0xc] */
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 0093d2ba SAR EAX,0x1 */
    fdrop(c);  /* 0093d2bc FSTP ST0 */
    {   /* 0093d2be ADD EAX,0x1fc00000 */
        uint32_t a_ = c->r[0], b_ = 0x1fc00000u;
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
    fdrop(c);  /* 0093d2c3 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[5] + 0x10u)));  /* 0093d2c5 FLD float ptr [EBP + 0x10] */
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0093d2c8 MOV dword ptr [EBP + 0xc],EAX */
    {   /* 0093d2cb FCOMP float ptr [EBP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[5] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093d2ce FNSTSW AX */
    {   /* 0093d2d0 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93d2d3u; recomp_jump(c, 0x93d309u); return; }  /* 0093d2d3 JE 0x93d309 */
    c->eip = 0x93d2d3u; recomp_jump(c, 0x93d2d5u); return;
}
__attribute__((noinline)) void fn_0093d2d5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 0093d2d5 FLD float ptr [ECX + 0xc] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0093d2d8 FLD float ptr [ECX + 0x4] */
    {   /* 0093d2db FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093d2e1 FSTP float ptr [EBP + 0xc] */
        wrf32((c->r[5] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093d2e4 FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0093d2ea FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0093d2ec FMUL ST1 */
    { const uint32_t left_ = rd32((c->r[5] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093d2f4 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093d2f6 FSTP float ptr [EBP + 0xc] */
        wrf32((c->r[5] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0093d2f9 MOV EDX,dword ptr [EBP + 0xc] */
    c->r[2] = sar32_f(c, c->r[2], 0x1u);  /* 0093d2fc SAR EDX,0x1 */
    fdrop(c);  /* 0093d2fe FSTP ST0 */
    {   /* 0093d300 ADD EDX,0x1fc00000 */
        uint32_t a_ = c->r[2], b_ = 0x1fc00000u;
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
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[2]));  /* 0093d306 MOV dword ptr [EBP + 0x10],EDX */
    c->eip = 0x93d306u; recomp_jump(c, 0x93d309u); return;
}
__attribute__((noinline)) void fn_0093d309(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 0093d309 FLD float ptr [ECX + 0xc] */
    fpush(c, (double)rdf32((c->r[1] + 0x10u)));  /* 0093d30c FLD float ptr [ECX + 0x10] */
    {   /* 0093d30f FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093d315 FSTP float ptr [EBP + 0xc] */
        wrf32((c->r[5] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093d318 FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0093d31e FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0093d320 FMUL ST1 */
    { const uint32_t left_ = rd32((c->r[5] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093d328 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093d32a FSTP float ptr [EBP + 0xc] */
        wrf32((c->r[5] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0093d32d MOV EAX,dword ptr [EBP + 0xc] */
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 0093d330 SAR EAX,0x1 */
    fdrop(c);  /* 0093d332 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[5] + 0x10u)));  /* 0093d334 FLD float ptr [EBP + 0x10] */
    {   /* 0093d337 ADD EAX,0x1fc00000 */
        uint32_t a_ = c->r[0], b_ = 0x1fc00000u;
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
    wr32((c->r[5] + 0xcu), (uint32_t)(c->r[0]));  /* 0093d33c MOV dword ptr [EBP + 0xc],EAX */
    {   /* 0093d33f FCOMP float ptr [EBP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[5] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093d342 FNSTSW AX */
    {   /* 0093d344 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93d347u; recomp_jump(c, 0x93d37du); return; }  /* 0093d347 JE 0x93d37d */
    c->eip = 0x93d347u; recomp_jump(c, 0x93d349u); return;
}
__attribute__((noinline)) void fn_0093d349(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0xcu)));  /* 0093d349 FLD float ptr [ECX + 0xc] */
    fpush(c, (double)rdf32((c->r[1] + 0x10u)));  /* 0093d34c FLD float ptr [ECX + 0x10] */
    {   /* 0093d34f FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093d355 FSTP float ptr [EBP + 0xc] */
        wrf32((c->r[5] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093d358 FSUB float ptr [0xa60f94] */
        double v_ = (double)rdf32(0xa60f94u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0093d35e FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0093d360 FMUL ST1 */
    { const uint32_t left_ = rd32((c->r[5] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[5] + 0xcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093d368 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093d36a FSTP float ptr [EBP + 0xc] */
        wrf32((c->r[5] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0093d36d MOV EDX,dword ptr [EBP + 0xc] */
    c->r[2] = sar32_f(c, c->r[2], 0x1u);  /* 0093d370 SAR EDX,0x1 */
    fdrop(c);  /* 0093d372 FSTP ST0 */
    {   /* 0093d374 ADD EDX,0x1fc00000 */
        uint32_t a_ = c->r[2], b_ = 0x1fc00000u;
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
    wr32((c->r[5] + 0x10u), (uint32_t)(c->r[2]));  /* 0093d37a MOV dword ptr [EBP + 0x10],EDX */
    c->eip = 0x93d37au; recomp_jump(c, 0x93d37du); return;
}
__attribute__((noinline)) void fn_0093d37d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0x10u)));  /* 0093d37d FLD float ptr [EBP + 0x10] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 0)));  /* 0093d380 FADD ST0,ST0 */
    {   /* 0093d382 FSTP float ptr [ECX + 0x18] */
        wrf32((c->r[1] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[3] + 0x50u));  /* 0093d385 MOV EAX,dword ptr [EBX + 0x50] */
    {   /* 0093d388 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93d38au; recomp_jump(c, 0x93d393u); return; }  /* 0093d38a JE 0x93d393 */
    c->eip = 0x93d38au; recomp_jump(c, 0x93d38cu); return;
}
__attribute__((noinline)) void fn_0093d38c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0093d38c MOV ECX,EBX */
    {   /* 0093d38e CALL 0x937de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d393u);
        recomp_call(c, 0x937de0u);
    }
    c->eip = 0x93d38eu; recomp_jump(c, 0x93d393u); return;
}
__attribute__((noinline)) void fn_0093d393(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0093d393 MOV ECX,EBX */
    {   /* 0093d395 CALL 0x937f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d39au);
        recomp_call(c, 0x937f60u);
    }
    c->eip = 0x93d395u; recomp_jump(c, 0x93d39au); return;
}
__attribute__((noinline)) void fn_0093d39a(X86 *RECOMP_CTX c) {
    wr8((c->r[3] + 0x45u), (uint8_t)(0x1u));  /* 0093d39a MOV byte ptr [EBX + 0x45],0x1 */
    c->r[1] = (c->r[5] + 0xffffffd4u);  /* 0093d39e LEA ECX,dword ptr [EBP + -0x2c] */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x2u));  /* 0093d3a1 MOV byte ptr [EBP + -0x4],0x2 */
    {   /* 0093d3a5 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d3aau);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x93d3a5u; recomp_jump(c, 0x93d3aau); return;
}
__attribute__((noinline)) void fn_0093d3aa(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffbcu);  /* 0093d3aa LEA ECX,dword ptr [EBP + -0x44] */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x0u));  /* 0093d3ad MOV byte ptr [EBP + -0x4],0x0 */
    {   /* 0093d3b1 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d3b6u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x93d3b1u; recomp_jump(c, 0x93d3b6u); return;
}
__attribute__((noinline)) void fn_0093d3b6(X86 *RECOMP_CTX c) {
    c->eip = 0x93d3b6u; recomp_jump(c, 0x93d45fu); return;  /* 0093d3b6 JMP 0x93d45f */
}
__attribute__((noinline)) void fn_0093d3bb(X86 *RECOMP_CTX c) {
    {   /* 0093d3bb PUSH 0x3f */
        uint32_t v_ = 0x3fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d3bd PUSH 0xa5ff50 */
        uint32_t v_ = 0xa5ff50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093d3c2 MOV ECX,0xad2ca8 */
    {   /* 0093d3c7 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d3ccu);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93d3c7u; recomp_jump(c, 0x93d3ccu); return;
}
__attribute__((noinline)) void fn_0093d3cc(X86 *RECOMP_CTX c) {
    c->eip = 0x93d3ccu; recomp_jump(c, 0x93d45fu); return;  /* 0093d3cc JMP 0x93d45f */
}
__attribute__((noinline)) void fn_0093d45f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x45u))) & 0xffu);  /* 0093d45f MOV AL,byte ptr [EBX + 0x45] */
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093d462 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093d465 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093d466 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093d467 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093d46e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093d46f MOV ESP,EBP */
    {   /* 0093d471 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093d472 RET 0xc */
}
__attribute__((noinline)) void fn_0093d480(X86 *RECOMP_CTX c) {
    {   /* 0093d480 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093d481 MOV EBP,ESP */
    {   /* 0093d483 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d485 PUSH 0x996920 */
        uint32_t v_ = 0x996920u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093d48a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093d490 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093d491 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093d498 SUB ESP,0x70 */
        uint32_t a_ = c->r[4], b_ = 0x70u;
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
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0093d49b MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0093d49e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093d4a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d4a1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d4a2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093d4a3 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093d4a6 MOV dword ptr [EBP + -0x4],0x0 */
    if (c->eflags_zf) { c->eip = 0x93d4adu; recomp_jump(c, 0x93d635u); return; }  /* 0093d4ad JE 0x93d635 */
    c->eip = 0x93d4adu; recomp_jump(c, 0x93d4b3u); return;
}
__attribute__((noinline)) void fn_0093d4b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0093d4b3 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0093d4b6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93d4b8u; recomp_jump(c, 0x93d635u); return; }  /* 0093d4b8 JE 0x93d635 */
    c->eip = 0x93d4b8u; recomp_jump(c, 0x93d4beu); return;
}
__attribute__((noinline)) void fn_0093d4be(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb53d88u);  /* 0093d4be MOV EDX,dword ptr [0xb53d88] */
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0093d4c4 FLD float ptr [ECX + 0x4] */
    wr32((c->r[5] + 0xffffffc8u), (uint32_t)(c->r[2]));  /* 0093d4c7 MOV dword ptr [EBP + -0x38],EDX */
    wrf32((c->r[5] + 0xffffffd8u), fto_float(c, ST(c, 0)));  /* 0093d4ca FST float ptr [EBP + -0x28] */
    c->r[2] = rd32(0xb53d8cu);  /* 0093d4cd MOV EDX,dword ptr [0xb53d8c] */
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 0093d4d3 FLD float ptr [EAX + 0x8] */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0093d4d6 FLD float ptr [EAX + 0x4] */
    c->r[0] = rd32(c->r[0]);  /* 0093d4d9 MOV EAX,dword ptr [EAX] */
    wr32((c->r[5] + 0xffffffccu), (uint32_t)(c->r[2]));  /* 0093d4db MOV dword ptr [EBP + -0x34],EDX */
    {   /* 0093d4de FSTP float ptr [EBP + -0x1c] */
        wrf32((c->r[5] + 0xffffffe4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(0xb53d90u);  /* 0093d4e1 MOV EDX,dword ptr [0xb53d90] */
    wr32((c->r[5] + 0xffffffd0u), (uint32_t)(c->r[2]));  /* 0093d4e7 MOV dword ptr [EBP + -0x30],EDX */
    {   /* 0093d4ea FSTP float ptr [EBP + -0x18] */
        wrf32((c->r[5] + 0xffffffe8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(0xad2dccu);  /* 0093d4ed MOV EDX,dword ptr [0xad2dcc] */
    wr32((c->r[5] + 0xffffffbcu), (uint32_t)(c->r[2]));  /* 0093d4f3 MOV dword ptr [EBP + -0x44],EDX */
    c->r[2] = rd32(0xad2dd0u);  /* 0093d4f6 MOV EDX,dword ptr [0xad2dd0] */
    wr32((c->r[5] + 0xffffffc0u), (uint32_t)(c->r[2]));  /* 0093d4fc MOV dword ptr [EBP + -0x40],EDX */
    c->r[2] = rd32(0xad2dd4u);  /* 0093d4ff MOV EDX,dword ptr [0xad2dd4] */
    wr32((c->r[5] + 0xffffffc4u), (uint32_t)(c->r[2]));  /* 0093d505 MOV dword ptr [EBP + -0x3c],EDX */
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 0093d508 MOV EDX,dword ptr [ECX + 0x8] */
    c->r[1] = rd32(c->r[1]);  /* 0093d50b MOV ECX,dword ptr [ECX] */
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(c->r[1]));  /* 0093d50d MOV dword ptr [EBP + -0x2c],ECX */
    fpush(c, (double)rdf32((c->r[5] + 0xffffffd4u)));  /* 0093d510 FLD float ptr [EBP + -0x2c] */
    fpush(c, (double)rdf32((c->r[5] + 0xffffffc8u)));  /* 0093d513 FLD float ptr [EBP + -0x38] */
    wr32((c->r[5] + 0xffffffe0u), (uint32_t)(c->r[0]));  /* 0093d516 MOV dword ptr [EBP + -0x20],EAX */
    {   /* 0093d519 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[2]));  /* 0093d51b MOV dword ptr [EBP + 0x8],EDX */
    wr32((c->r[5] + 0xffffffdcu), (uint32_t)(c->r[2]));  /* 0093d51e MOV dword ptr [EBP + -0x24],EDX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093d521 FNSTSW AX */
    {   /* 0093d523 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x93d526u; recomp_jump(c, 0x93d564u); return; }  /* 0093d526 JP 0x93d564 */
    c->eip = 0x93d526u; recomp_jump(c, 0x93d528u); return;
}
__attribute__((noinline)) void fn_0093d528(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0xffffffccu)));  /* 0093d528 FLD float ptr [EBP + -0x34] */
    {   /* 0093d52b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093d52d FNSTSW AX */
    {   /* 0093d52f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x93d532u; recomp_jump(c, 0x93d566u); return; }  /* 0093d532 JP 0x93d566 */
    c->eip = 0x93d532u; recomp_jump(c, 0x93d534u); return;
}
__attribute__((noinline)) void fn_0093d534(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0x8u)));  /* 0093d534 FLD float ptr [EBP + 0x8] */
    fpush(c, (double)rdf32((c->r[5] + 0xffffffd0u)));  /* 0093d537 FLD float ptr [EBP + -0x30] */
    {   /* 0093d53a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093d53c FNSTSW AX */
    {   /* 0093d53e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x93d541u; recomp_jump(c, 0x93d566u); return; }  /* 0093d541 JP 0x93d566 */
    c->eip = 0x93d541u; recomp_jump(c, 0x93d543u); return;
}
__attribute__((noinline)) void fn_0093d543(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffe0u);  /* 0093d543 LEA ECX,dword ptr [EBP + -0x20] */
    {   /* 0093d546 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffbcu);  /* 0093d547 LEA ECX,dword ptr [EBP + -0x44] */
    {   /* 0093d54a CALL 0x937850 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d54fu);
        recomp_call(c, 0x937850u);
    }
    c->eip = 0x93d54au; recomp_jump(c, 0x93d54fu); return;
}
__attribute__((noinline)) void fn_0093d54f(X86 *RECOMP_CTX c) {
    {   /* 0093d54f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93d551u; recomp_jump(c, 0x93d566u); return; }  /* 0093d551 JNE 0x93d566 */
    c->eip = 0x93d551u; recomp_jump(c, 0x93d553u); return;
}
__attribute__((noinline)) void fn_0093d553(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093d553 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093d556 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093d55d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093d55e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093d55f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093d560 MOV ESP,EBP */
    {   /* 0093d562 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093d563 RET */
}
__attribute__((noinline)) void fn_0093d564(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0093d564 FSTP ST0 */
    c->eip = 0x93d564u; recomp_jump(c, 0x93d566u); return;
}
__attribute__((noinline)) void fn_0093d566(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xffffffd4u));  /* 0093d566 MOV EDX,dword ptr [EBP + -0x2c] */
    c->r[0] = rd32((c->r[5] + 0xffffffd8u));  /* 0093d569 MOV EAX,dword ptr [EBP + -0x28] */
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 0093d56c MOV ECX,dword ptr [EBP + -0x24] */
    wr32(0xb53d88u, (uint32_t)(c->r[2]));  /* 0093d56f MOV dword ptr [0xb53d88],EDX */
    c->r[2] = rd32((c->r[5] + 0xffffffe0u));  /* 0093d575 MOV EDX,dword ptr [EBP + -0x20] */
    wr32(0xb53d8cu, (uint32_t)(c->r[0]));  /* 0093d578 MOV dword ptr [0xb53d8c],EAX */
    c->r[0] = rd32((c->r[5] + 0xffffffe4u));  /* 0093d57d MOV EAX,dword ptr [EBP + -0x1c] */
    wr32(0xb53d90u, (uint32_t)(c->r[1]));  /* 0093d580 MOV dword ptr [0xb53d90],ECX */
    c->r[1] = rd32((c->r[5] + 0xffffffe8u));  /* 0093d586 MOV ECX,dword ptr [EBP + -0x18] */
    {   /* 0093d589 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xad2dccu, (uint32_t)(c->r[2]));  /* 0093d58b MOV dword ptr [0xad2dcc],EDX */
    wr32(0xad2dd0u, (uint32_t)(c->r[0]));  /* 0093d591 MOV dword ptr [0xad2dd0],EAX */
    wr32(0xad2dd4u, (uint32_t)(c->r[1]));  /* 0093d596 MOV dword ptr [0xad2dd4],ECX */
    {   /* 0093d59c CALL 0x93ca50 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d5a1u);
        recomp_call(c, 0x93ca50u);
    }
    c->eip = 0x93d59cu; recomp_jump(c, 0x93d5a1u); return;
}
__attribute__((noinline)) void fn_0093d5a1(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0xffffffe0u);  /* 0093d5a1 LEA EDX,dword ptr [EBP + -0x20] */
    {   /* 0093d5a4 ADD ESP,0x4 */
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
    {   /* 0093d5a7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d5a8 CALL 0x953770 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d5adu);
        recomp_call(c, 0x953770u);
    }
    c->eip = 0x93d5a8u; recomp_jump(c, 0x93d5adu); return;
}
__attribute__((noinline)) void fn_0093d5ad(X86 *RECOMP_CTX c) {
    {   /* 0093d5ad ADD ESP,0x4 */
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
    {   /* 0093d5b0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d5b2 CALL 0x93ca50 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d5b7u);
        recomp_call(c, 0x93ca50u);
    }
    c->eip = 0x93d5b2u; recomp_jump(c, 0x93d5b7u); return;
}
__attribute__((noinline)) void fn_0093d5b7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[5] + 0xffffffe8u)));  /* 0093d5b7 FLD float ptr [EBP + -0x18] */
    {   /* 0093d5ba ADD ESP,0x4 */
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
    {   /* 0093d5bd CALL 0x963250 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d5c2u);
        recomp_call(c, 0x963250u);
    }
    c->eip = 0x93d5bdu; recomp_jump(c, 0x93d5c2u); return;
}
__attribute__((noinline)) void fn_0093d5c2(X86 *RECOMP_CTX c) {
    {   /* 0093d5c2 FMUL float ptr [0xa5f648] */
        double v_ = (double)rdf32(0xa5f648u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093d5c8 FSUB float ptr [0xad2c90] */
        double v_ = (double)rdf32(0xad2c90u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(0xad2c94u));  /* 0093d5ce FLD float ptr [0xad2c94] */
    {   /* 0093d5d4 FSUB float ptr [0xad2c90] */
        double v_ = (double)rdf32(0xad2c90u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093d5da FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 0093d5dc FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 0093d5e2 FLD float ptr [0xa60f94] */
    {   /* 0093d5e8 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093d5ea FNSTSW AX */
    {   /* 0093d5ec TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93d5efu; recomp_jump(c, 0x93d5fbu); return; }  /* 0093d5ef JNE 0x93d5fb */
    c->eip = 0x93d5efu; recomp_jump(c, 0x93d5f1u); return;
}
__attribute__((noinline)) void fn_0093d5f1(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0093d5f1 FSTP ST0 */
    fpush(c, (double)rdf32(0xa60f94u));  /* 0093d5f3 FLD float ptr [0xa60f94] */
    c->eip = 0x93d5f9u; recomp_jump(c, 0x93d612u); return;  /* 0093d5f9 JMP 0x93d612 */
}
__attribute__((noinline)) void fn_0093d5fb(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0093d5fb FLD float ptr [0x9eb4e0] */
    {   /* 0093d601 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093d603 FNSTSW AX */
    {   /* 0093d605 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x93d608u; recomp_jump(c, 0x93d612u); return; }  /* 0093d608 JP 0x93d612 */
    c->eip = 0x93d608u; recomp_jump(c, 0x93d60au); return;
}
__attribute__((noinline)) void fn_0093d60a(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0093d60a FSTP ST0 */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0093d60c FLD float ptr [0x9eb4e0] */
    c->eip = 0x93d60cu; recomp_jump(c, 0x93d612u); return;
}
__attribute__((noinline)) void fn_0093d612(X86 *RECOMP_CTX c) {
    {   /* 0093d612 FMUL float ptr [0xa5ffe8] */
        double v_ = (double)rdf32(0xa5ffe8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093d618 FADD float ptr [0xa5ffe4] */
        double v_ = (double)rdf32(0xa5ffe4u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093d61e FSTP float ptr [0xad2c98] */
        wrf32(0xad2c98u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093d624 MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093d627 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093d62e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093d62f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093d630 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093d631 MOV ESP,EBP */
    {   /* 0093d633 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093d634 RET */
}
__attribute__((noinline)) void fn_0093d635(X86 *RECOMP_CTX c) {
    {   /* 0093d635 PUSH 0x3b */
        uint32_t v_ = 0x3bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d637 PUSH 0xa5ffa8 */
        uint32_t v_ = 0xa5ffa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xad2ca8u;  /* 0093d63c MOV ECX,0xad2ca8 */
    {   /* 0093d641 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d646u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93d641u; recomp_jump(c, 0x93d646u); return;
}
__attribute__((noinline)) void fn_0093d646(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093d646 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093d649 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093d64a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093d64b MOV dword ptr FS:[0x0],ECX */
    {   /* 0093d652 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093d653 MOV ESP,EBP */
    {   /* 0093d655 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093d656 RET */
}
__attribute__((noinline)) void fn_0093d6e0(X86 *RECOMP_CTX c) {
    {   /* 0093d6e0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093d6e1 MOV EBP,ESP */
    {   /* 0093d6e3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d6e5 PUSH 0x996940 */
        uint32_t v_ = 0x996940u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093d6ea MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093d6f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093d6f1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093d6f8 SUB ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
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
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 0093d6fb MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0093d6fe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d6ff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d700 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093d701 MOV dword ptr [EBP + -0x10],ESP */
    {   /* 0093d704 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093d706 MOV dword ptr [EBP + -0x4],0x0 */
    wr32(0xb53df0u, (uint32_t)(c->r[0]));  /* 0093d70d MOV dword ptr [0xb53df0],EAX */
    {   /* 0093d712 CALL 0x93ca50 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d717u);
        recomp_call(c, 0x93ca50u);
    }
    c->eip = 0x93d712u; recomp_jump(c, 0x93d717u); return;
}
__attribute__((noinline)) void fn_0093d717(X86 *RECOMP_CTX c) {
    {   /* 0093d717 ADD ESP,0x4 */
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
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093d71a MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093d71d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093d71e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093d71f MOV dword ptr FS:[0x0],ECX */
    {   /* 0093d726 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093d727 MOV ESP,EBP */
    {   /* 0093d729 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093d72a RET */
}
__attribute__((noinline)) void fn_0093d7b0(X86 *RECOMP_CTX c) {
    {   /* 0093d7b0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d7b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093d7b2 MOV ESI,ECX */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0093d7b4 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0093d7b7 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93d7b9u; recomp_jump(c, 0x93d7bfu); return; }  /* 0093d7b9 JNE 0x93d7bf */
    c->eip = 0x93d7b9u; recomp_jump(c, 0x93d7bbu); return;
}
__attribute__((noinline)) void fn_0093d7bb(X86 *RECOMP_CTX c) {
    {   /* 0093d7bb XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93d7bdu; recomp_jump(c, 0x93d7c4u); return;  /* 0093d7bd JMP 0x93d7c4 */
}
__attribute__((noinline)) void fn_0093d7bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093d7bf MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093d7c2 SUB ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    c->eip = 0x93d7c2u; recomp_jump(c, 0x93d7c4u); return;
}
__attribute__((noinline)) void fn_0093d7c4(X86 *RECOMP_CTX c) {
    {   /* 0093d7c4 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93d7c6u; recomp_jump(c, 0x93d7fau); return; }  /* 0093d7c6 JE 0x93d7fa */
    c->eip = 0x93d7c6u; recomp_jump(c, 0x93d7c8u); return;
}
__attribute__((noinline)) void fn_0093d7c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0093d7c8 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0093d7cb SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    {   /* 0093d7cd CMP ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x93d7cfu; recomp_jump(c, 0x93d7fau); return; }  /* 0093d7cf JAE 0x93d7fa */
    c->eip = 0x93d7cfu; recomp_jump(c, 0x93d7d1u); return;
}
__attribute__((noinline)) void fn_0093d7d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0093d7d1 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0093d7d5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x8u));  /* 0093d7d6 MOV EDI,dword ptr [ESI + 0x8] */
    wr8((c->r[4] + 0x8u), (uint8_t)(0x0u));  /* 0093d7d9 MOV byte ptr [ESP + 0x8],0x0 */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0093d7de MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0093d7e2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d7e3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d7e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d7e5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d7e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d7e8 CALL 0x958560 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d7edu);
        recomp_call(c, 0x958560u);
    }
    c->eip = 0x93d7e8u; recomp_jump(c, 0x93d7edu); return;
}
__attribute__((noinline)) void fn_0093d7ed(X86 *RECOMP_CTX c) {
    {   /* 0093d7ed ADD ESP,0x14 */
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
    {   /* 0093d7f0 INC EDI */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0093d7f1 MOV dword ptr [ESI + 0x8],EDI */
    {   /* 0093d7f4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093d7f5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093d7f6 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093d7f7 RET 0x4 */
}
__attribute__((noinline)) void fn_0093d7fa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0093d7fa MOV EDX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0093d7fe MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0093d801 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d802 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d804 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093d805 MOV ECX,ESI */
    {   /* 0093d807 CALL 0x93b120 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d80cu);
        recomp_call(c, 0x93b120u);
    }
    c->eip = 0x93d807u; recomp_jump(c, 0x93d80cu); return;
}
__attribute__((noinline)) void fn_0093d80c(X86 *RECOMP_CTX c) {
    {   /* 0093d80c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093d80d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093d80e RET 0x4 */
}
__attribute__((noinline)) void fn_0093d820(X86 *RECOMP_CTX c) {
    {   /* 0093d820 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d821 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d822 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0093d823 MOV EDI,ECX */
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 0093d825 MOV EBX,dword ptr [EDI + 0x4] */
    {   /* 0093d828 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93d82au; recomp_jump(c, 0x93d830u); return; }  /* 0093d82a JNE 0x93d830 */
    c->eip = 0x93d82au; recomp_jump(c, 0x93d82cu); return;
}
__attribute__((noinline)) void fn_0093d82c(X86 *RECOMP_CTX c) {
    {   /* 0093d82c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93d82eu; recomp_jump(c, 0x93d848u); return;  /* 0093d82e JMP 0x93d848 */
}
__attribute__((noinline)) void fn_0093d830(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0093d830 MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0093d833 SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[0] = 0x92492493u;  /* 0093d835 MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0093d83a IMUL ECX */
    {   /* 0093d83c ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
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
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093d83e SAR EDX,0x4 */
    c->r[6] = c->r[2];  /* 0093d841 MOV ESI,EDX */
    c->r[6] = shr32_f(c, c->r[6], 0x1fu);  /* 0093d843 SHR ESI,0x1f */
    {   /* 0093d846 ADD ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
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
    c->eip = 0x93d846u; recomp_jump(c, 0x93d848u); return;
}
__attribute__((noinline)) void fn_0093d848(X86 *RECOMP_CTX c) {
    {   /* 0093d848 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93d84au; recomp_jump(c, 0x93d88du); return; }  /* 0093d84a JE 0x93d88d */
    c->eip = 0x93d84au; recomp_jump(c, 0x93d84cu); return;
}
__attribute__((noinline)) void fn_0093d84c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 0093d84c MOV ECX,dword ptr [EDI + 0xc] */
    {   /* 0093d84f SUB ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    c->r[0] = 0x92492493u;  /* 0093d851 MOV EAX,0x92492493 */
    imul32(c, (uint32_t)(c->r[1]));  /* 0093d856 IMUL ECX */
    {   /* 0093d858 ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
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
    c->r[2] = sar32_f(c, c->r[2], 0x4u);  /* 0093d85a SAR EDX,0x4 */
    c->r[0] = c->r[2];  /* 0093d85d MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0093d85f SHR EAX,0x1f */
    {   /* 0093d862 ADD EAX,EDX */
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
    {   /* 0093d864 CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x93d866u; recomp_jump(c, 0x93d88du); return; }  /* 0093d866 JAE 0x93d88d */
    c->eip = 0x93d866u; recomp_jump(c, 0x93d868u); return;
}
__attribute__((noinline)) void fn_0093d868(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0093d868 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0093d86c MOV ECX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 0093d870 MOV ESI,dword ptr [EDI + 0x8] */
    {   /* 0093d873 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d874 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d875 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d876 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d878 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d879 CALL 0x939080 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d87eu);
        recomp_call(c, 0x939080u);
    }
    c->eip = 0x93d879u; recomp_jump(c, 0x93d87eu); return;
}
__attribute__((noinline)) void fn_0093d87e(X86 *RECOMP_CTX c) {
    {   /* 0093d87e ADD ESP,0x14 */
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
    {   /* 0093d881 ADD ESI,0x1c */
        uint32_t a_ = c->r[6], b_ = 0x1cu;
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
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[6]));  /* 0093d884 MOV dword ptr [EDI + 0x8],ESI */
    {   /* 0093d887 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093d888 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093d889 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093d88a RET 0x4 */
}
__attribute__((noinline)) void fn_0093d88d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0093d88d MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0093d891 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0093d894 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d895 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0093d896 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0093d89a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093d89b MOV ECX,EDI */
    {   /* 0093d89d CALL 0x93cd40 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d8a2u);
        recomp_call(c, 0x93cd40u);
    }
    c->eip = 0x93d89du; recomp_jump(c, 0x93d8a2u); return;
}
__attribute__((noinline)) void fn_0093d8a2(X86 *RECOMP_CTX c) {
    {   /* 0093d8a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093d8a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093d8a4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093d8a5 RET 0x4 */
}
__attribute__((noinline)) void fn_0093d8b0(X86 *RECOMP_CTX c) {
    {   /* 0093d8b0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d8b2 PUSH 0x99695b */
        uint32_t v_ = 0x99695bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093d8b7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093d8bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093d8be MOV dword ptr FS:[0x0],ESP */
    {   /* 0093d8c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d8c6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d8c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093d8c8 MOV ESI,ECX */
    {   /* 0093d8ca XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 0093d8cc LEA ECX,dword ptr [ESI + 0x4] */
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0093d8cf MOV dword ptr [ESI],EBX */
    {   /* 0093d8d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0093d8d2 MOV dword ptr [ESP + 0xc],ESI */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[3]));  /* 0093d8d6 MOV dword ptr [ECX + 0x4],EBX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[3]));  /* 0093d8d9 MOV dword ptr [ECX + 0x8],EBX */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[3]));  /* 0093d8dc MOV dword ptr [ECX + 0xc],EBX */
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0093d8df MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 0093d8e3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d8e4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0093d8e5 MOV dword ptr [ESP + 0x20],EBX */
    {   /* 0093d8e9 CALL 0x93ccd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d8eeu);
        recomp_call(c, 0x93ccd0u);
    }
    c->eip = 0x93d8e9u; recomp_jump(c, 0x93d8eeu); return;
}
__attribute__((noinline)) void fn_0093d8ee(X86 *RECOMP_CTX c) {
    {   /* 0093d8ee XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093d8f0 CMP EDI,EBX */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93d8f2u; recomp_jump(c, 0x93d90eu); return; }  /* 0093d8f2 JLE 0x93d90e */
    c->eip = 0x93d8f2u; recomp_jump(c, 0x93d8f4u); return;
}
__attribute__((noinline)) void fn_0093d8f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0093d8f4 MOV ECX,dword ptr [ESP + 0x20] */
    c->eip = 0x93d8f8u; recomp_jump(c, 0x93d900u); return;  /* 0093d8f8 JMP 0x93d900 */
}
__attribute__((noinline)) void fn_0093d900(X86 *RECOMP_CTX c) {
L_0093d900: ;
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8((c->r[0] + c->r[1]))) & 0xffu);  /* 0093d900 MOV BL,byte ptr [EAX + ECX*0x1] */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0093d903 MOV EDX,dword ptr [ESI + 0x8] */
    wr8((c->r[0] + c->r[2]), (uint8_t)((uint8_t)c->r[3]));  /* 0093d906 MOV byte ptr [EAX + EDX*0x1],BL */
    {   /* 0093d909 INC EAX */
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
    {   /* 0093d90a CMP EAX,EDI */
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
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0093d900u); }  /* 0093d90c JL 0x93d900 */
    c->eip = 0x93d90cu; recomp_jump(c, 0x93d90eu); return;
}
__attribute__((noinline)) void fn_0093d90e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0093d90e MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0093d912 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0093d913 MOV EAX,ESI */
    {   /* 0093d915 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093d916 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093d917 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093d91e ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093d921 RET 0x8 */
}
__attribute__((noinline)) void fn_0093d930(X86 *RECOMP_CTX c) {
    {   /* 0093d930 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093d931 MOV EBP,ESP */
    {   /* 0093d933 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d935 PUSH 0x9969e3 */
        uint32_t v_ = 0x9969e3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093d93a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093d940 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093d941 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093d948 SUB ESP,0x4c */
        uint32_t a_ = c->r[4], b_ = 0x4cu;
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
    {   /* 0093d94b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d94c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093d94e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093d94f MOV ESI,ECX */
    {   /* 0093d951 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093d952 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093d955 MOV dword ptr [EBP + -0x10],ESP */
    {   /* 0093d958 PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[6]));  /* 0093d95a MOV dword ptr [EBP + -0x18],ESI */
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 0093d95d MOV dword ptr [ESI],EBX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0093d95f MOV dword ptr [ESI + 0x4],EBX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0093d962 MOV dword ptr [ESI + 0x8],EBX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0093d965 MOV dword ptr [ESI + 0xc],EBX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 0093d968 MOV dword ptr [ESI + 0x10],EBX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 0093d96b MOV dword ptr [ESI + 0x14],EBX */
    wr32((c->r[6] + 0x18u), (uint32_t)(0x1u));  /* 0093d96e MOV dword ptr [ESI + 0x18],0x1 */
    wr32((c->r[6] + 0x1cu), (uint32_t)(0x3d8f5c29u));  /* 0093d975 MOV dword ptr [ESI + 0x1c],0x3d8f5c29 */
    wr32((c->r[6] + 0x20u), (uint32_t)(0x3f333333u));  /* 0093d97c MOV dword ptr [ESI + 0x20],0x3f333333 */
    wr32((c->r[6] + 0x24u), (uint32_t)(0x3f000000u));  /* 0093d983 MOV dword ptr [ESI + 0x24],0x3f000000 */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[3]));  /* 0093d98a MOV dword ptr [ESI + 0x28],EBX */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[3]));  /* 0093d98d MOV dword ptr [ESI + 0x2c],EBX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[3]));  /* 0093d990 MOV dword ptr [ESI + 0x30],EBX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[3]));  /* 0093d993 MOV dword ptr [ESI + 0x34],EBX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 0093d996 MOV dword ptr [ESI + 0x3c],EAX */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[3]));  /* 0093d999 MOV dword ptr [ESI + 0x40],EBX */
    wr8((c->r[6] + 0x44u), (uint8_t)(0x54u));  /* 0093d99c MOV byte ptr [ESI + 0x44],0x54 */
    wr8((c->r[6] + 0x45u), (uint8_t)((uint8_t)c->r[3]));  /* 0093d9a0 MOV byte ptr [ESI + 0x45],BL */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 0093d9a3 MOV dword ptr [ESI + 0x48],EAX */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[3]));  /* 0093d9a6 MOV dword ptr [ESI + 0x4c],EBX */
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[3]));  /* 0093d9a9 MOV dword ptr [ESI + 0x50],EBX */
    wr16((c->r[6] + 0x54u), (uint16_t)((uint16_t)c->r[3]));  /* 0093d9ac MOV word ptr [ESI + 0x54],BX */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 0093d9b0 MOV dword ptr [ESI + 0x58],EBX */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[3]));  /* 0093d9b3 MOV dword ptr [ESI + 0x5c],EBX */
    wr16((c->r[6] + 0x64u), (uint16_t)((uint16_t)c->r[3]));  /* 0093d9b6 MOV word ptr [ESI + 0x64],BX */
    wr32((c->r[6] + 0x68u), (uint32_t)(c->r[3]));  /* 0093d9ba MOV dword ptr [ESI + 0x68],EBX */
    wr8((c->r[6] + 0x6cu), (uint8_t)((uint8_t)c->r[3]));  /* 0093d9bd MOV byte ptr [ESI + 0x6c],BL */
    wr8((c->r[6] + 0x6du), (uint8_t)((uint8_t)c->r[3]));  /* 0093d9c0 MOV byte ptr [ESI + 0x6d],BL */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 0093d9c3 MOV dword ptr [EBP + -0x4],EBX */
    {   /* 0093d9c6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d9cbu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93d9c6u; recomp_jump(c, 0x93d9cbu); return;
}
__attribute__((noinline)) void fn_0093d9cb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0093d9cb MOV ECX,EAX */
    {   /* 0093d9cd ADD ESP,0x4 */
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
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[1]));  /* 0093d9d0 MOV dword ptr [EBP + -0x14],ECX */
    {   /* 0093d9d3 CMP ECX,EBX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0093d9d5 MOV byte ptr [EBP + -0x4],0x1 */
    if (c->eflags_zf) { c->eip = 0x93d9d9u; recomp_jump(c, 0x93d9e2u); return; }  /* 0093d9d9 JE 0x93d9e2 */
    c->eip = 0x93d9d9u; recomp_jump(c, 0x93d9dbu); return;
}
__attribute__((noinline)) void fn_0093d9db(X86 *RECOMP_CTX c) {
    {   /* 0093d9db CALL 0x943510 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d9e0u);
        recomp_call(c, 0x943510u);
    }
    c->eip = 0x93d9dbu; recomp_jump(c, 0x93d9e0u); return;
}
__attribute__((noinline)) void fn_0093d9e0(X86 *RECOMP_CTX c) {
    c->eip = 0x93d9e0u; recomp_jump(c, 0x93d9e4u); return;  /* 0093d9e0 JMP 0x93d9e4 */
}
__attribute__((noinline)) void fn_0093d9e2(X86 *RECOMP_CTX c) {
    {   /* 0093d9e2 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93d9e2u; recomp_jump(c, 0x93d9e4u); return;
}
__attribute__((noinline)) void fn_0093d9e4(X86 *RECOMP_CTX c) {
    {   /* 0093d9e4 PUSH 0x118 */
        uint32_t v_ = 0x118u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0093d9e9 MOV byte ptr [EBP + -0x4],BL */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 0093d9ec MOV dword ptr [ESI + 0x10],EAX */
    {   /* 0093d9ef CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93d9f4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93d9efu; recomp_jump(c, 0x93d9f4u); return;
}
__attribute__((noinline)) void fn_0093d9f4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0093d9f4 MOV ECX,EAX */
    {   /* 0093d9f6 ADD ESP,0x4 */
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
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[1]));  /* 0093d9f9 MOV dword ptr [EBP + -0x14],ECX */
    {   /* 0093d9fc CMP ECX,EBX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x2u));  /* 0093d9fe MOV byte ptr [EBP + -0x4],0x2 */
    if (c->eflags_zf) { c->eip = 0x93da02u; recomp_jump(c, 0x93da10u); return; }  /* 0093da02 JE 0x93da10 */
    c->eip = 0x93da02u; recomp_jump(c, 0x93da04u); return;
}
__attribute__((noinline)) void fn_0093da04(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0093da04 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0093da07 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093da08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093da09 CALL 0x945fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93da0eu);
        recomp_call(c, 0x945fc0u);
    }
    c->eip = 0x93da09u; recomp_jump(c, 0x93da0eu); return;
}
__attribute__((noinline)) void fn_0093da0e(X86 *RECOMP_CTX c) {
    c->eip = 0x93da0eu; recomp_jump(c, 0x93da12u); return;  /* 0093da0e JMP 0x93da12 */
}
__attribute__((noinline)) void fn_0093da10(X86 *RECOMP_CTX c) {
    {   /* 0093da10 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93da10u; recomp_jump(c, 0x93da12u); return;
}
__attribute__((noinline)) void fn_0093da12(X86 *RECOMP_CTX c) {
    {   /* 0093da12 PUSH 0x110 */
        uint32_t v_ = 0x110u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0093da17 MOV byte ptr [EBP + -0x4],BL */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0093da1a MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0093da1d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93da22u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93da1du; recomp_jump(c, 0x93da22u); return;
}
__attribute__((noinline)) void fn_0093da22(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0093da22 MOV ECX,EAX */
    {   /* 0093da24 ADD ESP,0x4 */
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
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[1]));  /* 0093da27 MOV dword ptr [EBP + -0x14],ECX */
    {   /* 0093da2a CMP ECX,EBX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x3u));  /* 0093da2c MOV byte ptr [EBP + -0x4],0x3 */
    if (c->eflags_zf) { c->eip = 0x93da30u; recomp_jump(c, 0x93da3du); return; }  /* 0093da30 JE 0x93da3d */
    c->eip = 0x93da30u; recomp_jump(c, 0x93da32u); return;
}
__attribute__((noinline)) void fn_0093da32(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0093da32 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0093da35 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093da36 CALL 0x950c60 */
        c->r[4] -= 4; wr32(c->r[4], 0x93da3bu);
        recomp_call(c, 0x950c60u);
    }
    c->eip = 0x93da36u; recomp_jump(c, 0x93da3bu); return;
}
__attribute__((noinline)) void fn_0093da3b(X86 *RECOMP_CTX c) {
    c->eip = 0x93da3bu; recomp_jump(c, 0x93da3fu); return;  /* 0093da3b JMP 0x93da3f */
}
__attribute__((noinline)) void fn_0093da3d(X86 *RECOMP_CTX c) {
    {   /* 0093da3d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93da3du; recomp_jump(c, 0x93da3fu); return;
}
__attribute__((noinline)) void fn_0093da3f(X86 *RECOMP_CTX c) {
    {   /* 0093da3f PUSH 0xb0 */
        uint32_t v_ = 0xb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0093da44 MOV byte ptr [EBP + -0x4],BL */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0093da47 MOV dword ptr [ESI],EAX */
    {   /* 0093da49 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93da4eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93da49u; recomp_jump(c, 0x93da4eu); return;
}
__attribute__((noinline)) void fn_0093da4e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0093da4e MOV ECX,EAX */
    {   /* 0093da50 ADD ESP,0x4 */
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
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[1]));  /* 0093da53 MOV dword ptr [EBP + -0x14],ECX */
    {   /* 0093da56 CMP ECX,EBX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x4u));  /* 0093da58 MOV byte ptr [EBP + -0x4],0x4 */
    if (c->eflags_zf) { c->eip = 0x93da5cu; recomp_jump(c, 0x93da65u); return; }  /* 0093da5c JE 0x93da65 */
    c->eip = 0x93da5cu; recomp_jump(c, 0x93da5eu); return;
}
__attribute__((noinline)) void fn_0093da5e(X86 *RECOMP_CTX c) {
    {   /* 0093da5e CALL 0x9436b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93da63u);
        recomp_call(c, 0x9436b0u);
    }
    c->eip = 0x93da5eu; recomp_jump(c, 0x93da63u); return;
}
__attribute__((noinline)) void fn_0093da63(X86 *RECOMP_CTX c) {
    c->eip = 0x93da63u; recomp_jump(c, 0x93da67u); return;  /* 0093da63 JMP 0x93da67 */
}
__attribute__((noinline)) void fn_0093da65(X86 *RECOMP_CTX c) {
    {   /* 0093da65 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93da65u; recomp_jump(c, 0x93da67u); return;
}
__attribute__((noinline)) void fn_0093da67(X86 *RECOMP_CTX c) {
    {   /* 0093da67 PUSH 0x30 */
        uint32_t v_ = 0x30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0093da69 MOV byte ptr [EBP + -0x4],BL */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 0093da6c MOV dword ptr [ESI + 0xc],EAX */
    {   /* 0093da6f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93da74u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93da6fu; recomp_jump(c, 0x93da74u); return;
}
__attribute__((noinline)) void fn_0093da74(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0093da74 MOV ECX,EAX */
    {   /* 0093da76 ADD ESP,0x4 */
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
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[1]));  /* 0093da79 MOV dword ptr [EBP + -0x14],ECX */
    {   /* 0093da7c CMP ECX,EBX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x5u));  /* 0093da7e MOV byte ptr [EBP + -0x4],0x5 */
    if (c->eflags_zf) { c->eip = 0x93da82u; recomp_jump(c, 0x93da8fu); return; }  /* 0093da82 JE 0x93da8f */
    c->eip = 0x93da82u; recomp_jump(c, 0x93da84u); return;
}
__attribute__((noinline)) void fn_0093da84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0093da84 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 0093da87 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093da88 CALL 0x9476b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93da8du);
        recomp_call(c, 0x9476b0u);
    }
    c->eip = 0x93da88u; recomp_jump(c, 0x93da8du); return;
}
__attribute__((noinline)) void fn_0093da8d(X86 *RECOMP_CTX c) {
    c->eip = 0x93da8du; recomp_jump(c, 0x93da91u); return;  /* 0093da8d JMP 0x93da91 */
}
__attribute__((noinline)) void fn_0093da8f(X86 *RECOMP_CTX c) {
    {   /* 0093da8f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93da8fu; recomp_jump(c, 0x93da91u); return;
}
__attribute__((noinline)) void fn_0093da91(X86 *RECOMP_CTX c) {
    {   /* 0093da91 PUSH 0x34 */
        uint32_t v_ = 0x34u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0093da93 MOV byte ptr [EBP + -0x4],BL */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0093da96 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0093da99 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93da9eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93da99u; recomp_jump(c, 0x93da9eu); return;
}
__attribute__((noinline)) void fn_0093da9e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0093da9e MOV ECX,EAX */
    {   /* 0093daa0 ADD ESP,0x4 */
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
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[1]));  /* 0093daa3 MOV dword ptr [EBP + -0x14],ECX */
    {   /* 0093daa6 CMP ECX,EBX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x6u));  /* 0093daa8 MOV byte ptr [EBP + -0x4],0x6 */
    if (c->eflags_zf) { c->eip = 0x93daacu; recomp_jump(c, 0x93dab5u); return; }  /* 0093daac JE 0x93dab5 */
    c->eip = 0x93daacu; recomp_jump(c, 0x93daaeu); return;
}
__attribute__((noinline)) void fn_0093daae(X86 *RECOMP_CTX c) {
    {   /* 0093daae CALL 0x953760 */
        c->r[4] -= 4; wr32(c->r[4], 0x93dab3u);
        recomp_call(c, 0x953760u);
    }
    c->eip = 0x93daaeu; recomp_jump(c, 0x93dab3u); return;
}
__attribute__((noinline)) void fn_0093dab3(X86 *RECOMP_CTX c) {
    c->eip = 0x93dab3u; recomp_jump(c, 0x93dab7u); return;  /* 0093dab3 JMP 0x93dab7 */
}
__attribute__((noinline)) void fn_0093dab5(X86 *RECOMP_CTX c) {
    {   /* 0093dab5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93dab5u; recomp_jump(c, 0x93dab7u); return;
}
__attribute__((noinline)) void fn_0093dab7(X86 *RECOMP_CTX c) {
    {   /* 0093dab7 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0093dab9 MOV byte ptr [EBP + -0x4],BL */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 0093dabc MOV dword ptr [ESI + 0x14],EAX */
    {   /* 0093dabf CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93dac4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93dabfu; recomp_jump(c, 0x93dac4u); return;
}
__attribute__((noinline)) void fn_0093dac4(X86 *RECOMP_CTX c) {
    {   /* 0093dac4 ADD ESP,0x4 */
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
    {   /* 0093dac7 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 0093dac9 MOV dword ptr [ESI + 0x40],EAX */
    {   /* 0093dacc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93dad1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93daccu; recomp_jump(c, 0x93dad1u); return;
}
__attribute__((noinline)) void fn_0093dad1(X86 *RECOMP_CTX c) {
    {   /* 0093dad1 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0093dad4 MOV dword ptr [ESI + 0x30],EAX */
    {   /* 0093dad7 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(0x1u));  /* 0093dad9 MOV dword ptr [EAX],0x1 */
    {   /* 0093dadf CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93dae4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93dadfu; recomp_jump(c, 0x93dae4u); return;
}
__attribute__((noinline)) void fn_0093dae4(X86 *RECOMP_CTX c) {
    {   /* 0093dae4 ADD ESP,0x4 */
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
    {   /* 0093dae7 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93dae9u; recomp_jump(c, 0x93daf6u); return; }  /* 0093dae9 JE 0x93daf6 */
    c->eip = 0x93dae9u; recomp_jump(c, 0x93daebu); return;
}
__attribute__((noinline)) void fn_0093daeb(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0093daeb MOV dword ptr [EAX + 0x4],EBX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[3]));  /* 0093daee MOV dword ptr [EAX + 0x8],EBX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[3]));  /* 0093daf1 MOV dword ptr [EAX + 0xc],EBX */
    c->eip = 0x93daf4u; recomp_jump(c, 0x93daf8u); return;  /* 0093daf4 JMP 0x93daf8 */
}
__attribute__((noinline)) void fn_0093daf6(X86 *RECOMP_CTX c) {
    {   /* 0093daf6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93daf6u; recomp_jump(c, 0x93daf8u); return;
}
__attribute__((noinline)) void fn_0093daf8(X86 *RECOMP_CTX c) {
    {   /* 0093daf8 PUSH 0x6c */
        uint32_t v_ = 0x6cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0093dafa MOV byte ptr [EBP + -0x4],BL */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[0]));  /* 0093dafd MOV dword ptr [ESI + 0x38],EAX */
    {   /* 0093db00 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93db05u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93db00u; recomp_jump(c, 0x93db05u); return;
}
__attribute__((noinline)) void fn_0093db05(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0093db05 MOV ECX,EAX */
    {   /* 0093db07 ADD ESP,0x4 */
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
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[1]));  /* 0093db0a MOV dword ptr [EBP + -0x14],ECX */
    {   /* 0093db0d CMP ECX,EBX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x8u));  /* 0093db0f MOV byte ptr [EBP + -0x4],0x8 */
    if (c->eflags_zf) { c->eip = 0x93db13u; recomp_jump(c, 0x93db1cu); return; }  /* 0093db13 JE 0x93db1c */
    c->eip = 0x93db13u; recomp_jump(c, 0x93db15u); return;
}
__attribute__((noinline)) void fn_0093db15(X86 *RECOMP_CTX c) {
    {   /* 0093db15 CALL 0x94ef90 */
        c->r[4] -= 4; wr32(c->r[4], 0x93db1au);
        recomp_call(c, 0x94ef90u);
    }
    c->eip = 0x93db15u; recomp_jump(c, 0x93db1au); return;
}
__attribute__((noinline)) void fn_0093db1a(X86 *RECOMP_CTX c) {
    c->eip = 0x93db1au; recomp_jump(c, 0x93db1eu); return;  /* 0093db1a JMP 0x93db1e */
}
__attribute__((noinline)) void fn_0093db1c(X86 *RECOMP_CTX c) {
    {   /* 0093db1c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93db1cu; recomp_jump(c, 0x93db1eu); return;
}
__attribute__((noinline)) void fn_0093db1e(X86 *RECOMP_CTX c) {
    {   /* 0093db1e PUSH 0x118 */
        uint32_t v_ = 0x118u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0093db23 MOV byte ptr [EBP + -0x4],BL */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 0093db26 MOV dword ptr [ESI + 0x5c],EAX */
    {   /* 0093db29 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93db2eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93db29u; recomp_jump(c, 0x93db2eu); return;
}
__attribute__((noinline)) void fn_0093db2e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0093db2e MOV ECX,EAX */
    {   /* 0093db30 ADD ESP,0x4 */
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
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[1]));  /* 0093db33 MOV dword ptr [EBP + -0x14],ECX */
    {   /* 0093db36 CMP ECX,EBX */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x9u));  /* 0093db38 MOV byte ptr [EBP + -0x4],0x9 */
    if (c->eflags_zf) { c->eip = 0x93db3cu; recomp_jump(c, 0x93db4bu); return; }  /* 0093db3c JE 0x93db4b */
    c->eip = 0x93db3cu; recomp_jump(c, 0x93db3eu); return;
}
__attribute__((noinline)) void fn_0093db3e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x10u));  /* 0093db3e MOV EDX,dword ptr [ESI + 0x10] */
    {   /* 0093db41 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093db43 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093db44 CALL 0x945fc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93db49u);
        recomp_call(c, 0x945fc0u);
    }
    c->eip = 0x93db44u; recomp_jump(c, 0x93db49u); return;
}
__attribute__((noinline)) void fn_0093db49(X86 *RECOMP_CTX c) {
    c->eip = 0x93db49u; recomp_jump(c, 0x93db4du); return;  /* 0093db49 JMP 0x93db4d */
}
__attribute__((noinline)) void fn_0093db4b(X86 *RECOMP_CTX c) {
    {   /* 0093db4b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93db4bu; recomp_jump(c, 0x93db4du); return;
}
__attribute__((noinline)) void fn_0093db4d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 0093db4d MOV dword ptr [ESI + 0x60],EAX */
    c->r[1] = rd32(0xb53d60u);  /* 0093db50 MOV ECX,dword ptr [0xb53d60] */
    {   /* 0093db56 CMP ECX,EBX */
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
    c->r[2] = rd32(0xb53d64u);  /* 0093db58 MOV EDX,dword ptr [0xb53d64] */
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)((uint8_t)c->r[3]));  /* 0093db5e MOV byte ptr [EBP + -0x4],BL */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[6]));  /* 0093db61 MOV dword ptr [EBP + -0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x93db64u; recomp_jump(c, 0x93dba7u); return; }  /* 0093db64 JE 0x93dba7 */
    c->eip = 0x93db64u; recomp_jump(c, 0x93db66u); return;
}
__attribute__((noinline)) void fn_0093db66(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xb53d60u);  /* 0093db66 MOV EDI,dword ptr [0xb53d60] */
    c->r[0] = c->r[2];  /* 0093db6c MOV EAX,EDX */
    {   /* 0093db6e SUB EAX,ECX */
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
    c->r[1] = rd32(0xb53d68u);  /* 0093db70 MOV ECX,dword ptr [0xb53d68] */
    {   /* 0093db76 SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093db78 SAR EAX,0x2 */
    c->r[1] = sar32_f(c, c->r[1], 0x2u);  /* 0093db7b SAR ECX,0x2 */
    {   /* 0093db7e CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x93db80u; recomp_jump(c, 0x93dba7u); return; }  /* 0093db80 JAE 0x93dba7 */
    c->eip = 0x93db80u; recomp_jump(c, 0x93db82u); return;
}
__attribute__((noinline)) void fn_0093db82(X86 *RECOMP_CTX c) {
    c->r[1] = 0x1u;  /* 0093db82 MOV ECX,0x1 */
    c->r[0] = c->r[2];  /* 0093db87 MOV EAX,EDX */
    c->r[4] = c->r[4];  /* 0093db89 LEA ESP,dword ptr [ESP] */
    c->eip = 0x93db89u; recomp_jump(c, 0x93db90u); return;
}
__attribute__((noinline)) void fn_0093db90(X86 *RECOMP_CTX c) {
    {   /* 0093db90 CMP ECX,EBX */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x93db92u; recomp_jump(c, 0x93db9cu); return; }  /* 0093db92 JBE 0x93db9c */
    c->eip = 0x93db92u; recomp_jump(c, 0x93db94u); return;
}
__attribute__((noinline)) void fn_0093db94(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0093db94 MOV dword ptr [EAX],ESI */
    {   /* 0093db96 DEC ECX */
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
    {   /* 0093db97 ADD EAX,0x4 */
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
    c->eip = 0x93db9au; recomp_jump(c, 0x93db90u); return;  /* 0093db9a JMP 0x93db90 */
}
__attribute__((noinline)) void fn_0093db9c(X86 *RECOMP_CTX c) {
    {   /* 0093db9c ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    wr32(0xb53d64u, (uint32_t)(c->r[2]));  /* 0093db9f MOV dword ptr [0xb53d64],EDX */
    c->eip = 0x93dba5u; recomp_jump(c, 0x93dbb8u); return;  /* 0093dba5 JMP 0x93dbb8 */
}
__attribute__((noinline)) void fn_0093dba7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffecu);  /* 0093dba7 LEA EAX,dword ptr [EBP + -0x14] */
    {   /* 0093dbaa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093dbab PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093dbad PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53d5cu;  /* 0093dbae MOV ECX,0xb53d5c */
    {   /* 0093dbb3 CALL 0x93b350 */
        c->r[4] -= 4; wr32(c->r[4], 0x93dbb8u);
        recomp_call(c, 0x93b350u);
    }
    c->eip = 0x93dbb3u; recomp_jump(c, 0x93dbb8u); return;
}
__attribute__((noinline)) void fn_0093dbb8(X86 *RECOMP_CTX c) {
    {   /* 0093dbb8 INC dword ptr [0xb53d58] */
        uint32_t ad_ = 0xb53d58u;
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
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0093dbbe MOV ECX,dword ptr [ESI + 0xc] */
    wr32(0xb53d98u, (uint32_t)(c->r[1]));  /* 0093dbc1 MOV dword ptr [0xb53d98],ECX */
    c->r[2] = rd32((c->r[6] + 0x40u));  /* 0093dbc7 MOV EDX,dword ptr [ESI + 0x40] */
    wr32(c->r[2], (uint32_t)(c->r[3]));  /* 0093dbca MOV dword ptr [EDX],EBX */
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 0093dbcc MOV EAX,dword ptr [ESI + 0x40] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0093dbcf MOV dword ptr [EAX + 0x4],EBX */
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0093dbd2 MOV ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[3]));  /* 0093dbd5 MOV dword ptr [ECX + 0x8],EBX */
    c->r[2] = rd32((c->r[6] + 0x40u));  /* 0093dbd8 MOV EDX,dword ptr [ESI + 0x40] */
    c->r[0] = 0x3f800000u;  /* 0093dbdb MOV EAX,0x3f800000 */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[0]));  /* 0093dbe0 MOV dword ptr [EDX + 0xc],EAX */
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0093dbe3 MOV ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[0]));  /* 0093dbe6 MOV dword ptr [ECX + 0x10],EAX */
    c->r[2] = rd32((c->r[6] + 0x40u));  /* 0093dbe9 MOV EDX,dword ptr [ESI + 0x40] */
    wr32((c->r[2] + 0x14u), (uint32_t)(c->r[0]));  /* 0093dbec MOV dword ptr [EDX + 0x14],EAX */
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0093dbef MOV ECX,dword ptr [ESI + 0x40] */
    wr32((c->r[1] + 0x18u), (uint32_t)(c->r[0]));  /* 0093dbf2 MOV dword ptr [ECX + 0x18],EAX */
    {   /* 0093dbf5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93dbf5u; recomp_jump(c, 0x93dbf7u); return;
}
__attribute__((noinline)) void fn_0093dbf7(X86 *RECOMP_CTX c) {
    {   /* 0093dbf7 CMP EAX,0xc */
        uint32_t a_ = c->r[0], b_ = 0xcu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93dbfau; recomp_jump(c, 0x93dc8fu); return; }  /* 0093dbfa JGE 0x93dc8f */
    c->eip = 0x93dbfau; recomp_jump(c, 0x93dc00u); return;
}
__attribute__((noinline)) void fn_0093dc00(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + c->r[0] * 4u + 0x70u), (uint32_t)(c->r[3]));  /* 0093dc00 MOV dword ptr [ESI + EAX*0x4 + 0x70],EBX */
    {   /* 0093dc04 INC EAX */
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
    c->eip = 0x93dc05u; recomp_jump(c, 0x93dbf7u); return;  /* 0093dc05 JMP 0x93dbf7 */
}
__attribute__((noinline)) void fn_0093dc8f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093dc8f MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093dc92 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0093dc93 MOV EAX,ESI */
    {   /* 0093dc95 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093dc96 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093dc9d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093dc9e MOV ESP,EBP */
    {   /* 0093dca0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093dca1 RET */
}
__attribute__((noinline)) void fn_0093dcb0(X86 *RECOMP_CTX c) {
    {   /* 0093dcb0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093dcb1 MOV EBP,ESP */
    {   /* 0093dcb3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093dcb5 PUSH 0x996a00 */
        uint32_t v_ = 0x996a00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093dcba MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093dcc0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093dcc1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093dcc8 SUB ESP,0x4c */
        uint32_t a_ = c->r[4], b_ = 0x4cu;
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
    {   /* 0093dccb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093dccc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093dccd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093dcce MOV dword ptr [EBP + -0x10],ESP */
    c->r[3] = c->r[1];  /* 0093dcd1 MOV EBX,ECX */
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[3]));  /* 0093dcd3 MOV dword ptr [EBP + -0x1c],EBX */
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 0093dcd6 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 0093dcd9 MOV EAX,dword ptr [ESI] */
    wr32(c->r[3], (uint32_t)(c->r[0]));  /* 0093dcdb MOV dword ptr [EBX],EAX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0093dcdd MOV ECX,dword ptr [ESI + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[1]));  /* 0093dce0 MOV dword ptr [EBX + 0x4],ECX */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0093dce3 MOV EDX,dword ptr [ESI + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[2]));  /* 0093dce6 MOV dword ptr [EBX + 0x8],EDX */
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0093dce9 MOV EAX,dword ptr [ESI + 0xc] */
    wr32((c->r[3] + 0xcu), (uint32_t)(c->r[0]));  /* 0093dcec MOV dword ptr [EBX + 0xc],EAX */
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0093dcef MOV ECX,dword ptr [ESI + 0x10] */
    wr32((c->r[3] + 0x10u), (uint32_t)(c->r[1]));  /* 0093dcf2 MOV dword ptr [EBX + 0x10],ECX */
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 0093dcf5 MOV EDX,dword ptr [ESI + 0x14] */
    wr32((c->r[3] + 0x14u), (uint32_t)(c->r[2]));  /* 0093dcf8 MOV dword ptr [EBX + 0x14],EDX */
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0093dcfb MOV EAX,dword ptr [ESI + 0x18] */
    wr32((c->r[3] + 0x18u), (uint32_t)(c->r[0]));  /* 0093dcfe MOV dword ptr [EBX + 0x18],EAX */
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 0093dd01 MOV ECX,dword ptr [ESI + 0x1c] */
    wr32((c->r[3] + 0x1cu), (uint32_t)(c->r[1]));  /* 0093dd04 MOV dword ptr [EBX + 0x1c],ECX */
    c->r[2] = rd32((c->r[6] + 0x20u));  /* 0093dd07 MOV EDX,dword ptr [ESI + 0x20] */
    wr32((c->r[3] + 0x20u), (uint32_t)(c->r[2]));  /* 0093dd0a MOV dword ptr [EBX + 0x20],EDX */
    c->r[0] = rd32((c->r[6] + 0x24u));  /* 0093dd0d MOV EAX,dword ptr [ESI + 0x24] */
    wr32((c->r[3] + 0x24u), (uint32_t)(c->r[0]));  /* 0093dd10 MOV dword ptr [EBX + 0x24],EAX */
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 0093dd13 MOV ECX,dword ptr [ESI + 0x28] */
    wr32((c->r[3] + 0x28u), (uint32_t)(c->r[1]));  /* 0093dd16 MOV dword ptr [EBX + 0x28],ECX */
    c->r[2] = rd32((c->r[6] + 0x2cu));  /* 0093dd19 MOV EDX,dword ptr [ESI + 0x2c] */
    wr32((c->r[3] + 0x2cu), (uint32_t)(c->r[2]));  /* 0093dd1c MOV dword ptr [EBX + 0x2c],EDX */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0093dd1f MOV EAX,dword ptr [ESI + 0x30] */
    wr32((c->r[3] + 0x30u), (uint32_t)(c->r[0]));  /* 0093dd22 MOV dword ptr [EBX + 0x30],EAX */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0093dd25 MOV ECX,dword ptr [ESI + 0x38] */
    wr32((c->r[3] + 0x38u), (uint32_t)(c->r[1]));  /* 0093dd28 MOV dword ptr [EBX + 0x38],ECX */
    c->r[2] = rd32((c->r[6] + 0x3cu));  /* 0093dd2b MOV EDX,dword ptr [ESI + 0x3c] */
    wr32((c->r[3] + 0x3cu), (uint32_t)(c->r[2]));  /* 0093dd2e MOV dword ptr [EBX + 0x3c],EDX */
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 0093dd31 MOV EAX,dword ptr [ESI + 0x40] */
    wr32((c->r[3] + 0x40u), (uint32_t)(c->r[0]));  /* 0093dd34 MOV dword ptr [EBX + 0x40],EAX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0x44u))) & 0xffu);  /* 0093dd37 MOV CL,byte ptr [ESI + 0x44] */
    wr8((c->r[3] + 0x44u), (uint8_t)((uint8_t)c->r[1]));  /* 0093dd3a MOV byte ptr [EBX + 0x44],CL */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[6] + 0x45u))) & 0xffu);  /* 0093dd3d MOV DL,byte ptr [ESI + 0x45] */
    wr8((c->r[3] + 0x45u), (uint8_t)((uint8_t)c->r[2]));  /* 0093dd40 MOV byte ptr [EBX + 0x45],DL */
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 0093dd43 MOV EAX,dword ptr [ESI + 0x48] */
    wr32((c->r[3] + 0x48u), (uint32_t)(c->r[0]));  /* 0093dd46 MOV dword ptr [EBX + 0x48],EAX */
    c->r[1] = rd32((c->r[6] + 0x4cu));  /* 0093dd49 MOV ECX,dword ptr [ESI + 0x4c] */
    wr32((c->r[3] + 0x4cu), (uint32_t)(c->r[1]));  /* 0093dd4c MOV dword ptr [EBX + 0x4c],ECX */
    c->r[2] = rd32((c->r[6] + 0x50u));  /* 0093dd4f MOV EDX,dword ptr [ESI + 0x50] */
    wr32((c->r[3] + 0x50u), (uint32_t)(c->r[2]));  /* 0093dd52 MOV dword ptr [EBX + 0x50],EDX */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[6] + 0x54u))) & 0xffffu);  /* 0093dd55 MOV AX,word ptr [ESI + 0x54] */
    wr16((c->r[3] + 0x54u), (uint16_t)((uint16_t)c->r[0]));  /* 0093dd59 MOV word ptr [EBX + 0x54],AX */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0093dd5d MOV ECX,dword ptr [ESI + 0x58] */
    wr32((c->r[3] + 0x58u), (uint32_t)(c->r[1]));  /* 0093dd60 MOV dword ptr [EBX + 0x58],ECX */
    c->r[2] = rd32((c->r[6] + 0x5cu));  /* 0093dd63 MOV EDX,dword ptr [ESI + 0x5c] */
    wr32((c->r[3] + 0x5cu), (uint32_t)(c->r[2]));  /* 0093dd66 MOV dword ptr [EBX + 0x5c],EDX */
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 0093dd69 MOV EAX,dword ptr [ESI + 0x60] */
    wr32((c->r[3] + 0x60u), (uint32_t)(c->r[0]));  /* 0093dd6c MOV dword ptr [EBX + 0x60],EAX */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[6] + 0x64u))) & 0xffffu);  /* 0093dd6f MOV CX,word ptr [ESI + 0x64] */
    wr16((c->r[3] + 0x64u), (uint16_t)((uint16_t)c->r[1]));  /* 0093dd73 MOV word ptr [EBX + 0x64],CX */
    c->r[2] = rd32((c->r[6] + 0x68u));  /* 0093dd77 MOV EDX,dword ptr [ESI + 0x68] */
    wr32((c->r[3] + 0x68u), (uint32_t)(c->r[2]));  /* 0093dd7a MOV dword ptr [EBX + 0x68],EDX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x6cu))) & 0xffu);  /* 0093dd7d MOV AL,byte ptr [ESI + 0x6c] */
    wr8((c->r[3] + 0x6cu), (uint8_t)((uint8_t)c->r[0]));  /* 0093dd80 MOV byte ptr [EBX + 0x6c],AL */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[6] + 0x6du))) & 0xffu);  /* 0093dd83 MOV CL,byte ptr [ESI + 0x6d] */
    wr8((c->r[3] + 0x6du), (uint8_t)((uint8_t)c->r[1]));  /* 0093dd86 MOV byte ptr [EBX + 0x6d],CL */
    c->r[1] = rd32((c->r[3] + 0x38u));  /* 0093dd89 MOV ECX,dword ptr [EBX + 0x38] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0093dd8c MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 0093dd8f TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093dd91 MOV dword ptr [EBP + -0x4],0x0 */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[3]));  /* 0093dd98 MOV dword ptr [EBP + -0x14],EBX */
    if (!c->eflags_zf) { c->eip = 0x93dd9bu; recomp_jump(c, 0x93dda1u); return; }  /* 0093dd9b JNE 0x93dda1 */
    c->eip = 0x93dd9bu; recomp_jump(c, 0x93dd9du); return;
}
__attribute__((noinline)) void fn_0093dd9d(X86 *RECOMP_CTX c) {
    {   /* 0093dd9d XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93dd9fu; recomp_jump(c, 0x93dda9u); return;  /* 0093dd9f JMP 0x93dda9 */
}
__attribute__((noinline)) void fn_0093dda1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[1] + 0x8u));  /* 0093dda1 MOV EDI,dword ptr [ECX + 0x8] */
    {   /* 0093dda4 SUB EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    c->r[7] = sar32_f(c, c->r[7], 0x2u);  /* 0093dda6 SAR EDI,0x2 */
    c->eip = 0x93dda6u; recomp_jump(c, 0x93dda9u); return;
}
__attribute__((noinline)) void fn_0093dda9(X86 *RECOMP_CTX c) {
    {   /* 0093dda9 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93ddabu; recomp_jump(c, 0x93dddeu); return; }  /* 0093ddab JE 0x93ddde */
    c->eip = 0x93ddabu; recomp_jump(c, 0x93ddadu); return;
}
__attribute__((noinline)) void fn_0093ddad(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 0093ddad MOV EAX,dword ptr [ECX + 0xc] */
    {   /* 0093ddb0 SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093ddb2 SAR EAX,0x2 */
    {   /* 0093ddb5 CMP EDI,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x93ddb7u; recomp_jump(c, 0x93dddeu); return; }  /* 0093ddb7 JAE 0x93ddde */
    c->eip = 0x93ddb7u; recomp_jump(c, 0x93ddb9u); return;
}
__attribute__((noinline)) void fn_0093ddb9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0093ddb9 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[7] = rd32((c->r[5] + 0xffffffecu));  /* 0093ddbc MOV EDI,dword ptr [EBP + -0x14] */
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[0]));  /* 0093ddbf MOV dword ptr [EBP + -0x18],EAX */
    c->r[2] = 0x1u;  /* 0093ddc2 MOV EDX,0x1 */
    c->eip = 0x93ddc2u; recomp_jump(c, 0x93ddc7u); return;
}
__attribute__((noinline)) void fn_0093ddc7(X86 *RECOMP_CTX c) {
    {   /* 0093ddc7 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x93ddc9u; recomp_jump(c, 0x93ddd3u); return; }  /* 0093ddc9 JBE 0x93ddd3 */
    c->eip = 0x93ddc9u; recomp_jump(c, 0x93ddcbu); return;
}
__attribute__((noinline)) void fn_0093ddcb(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 0093ddcb MOV dword ptr [EAX],EDI */
    {   /* 0093ddcd DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093ddce ADD EAX,0x4 */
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
    c->eip = 0x93ddd1u; recomp_jump(c, 0x93ddc7u); return;  /* 0093ddd1 JMP 0x93ddc7 */
}
__attribute__((noinline)) void fn_0093ddd3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xffffffe8u));  /* 0093ddd3 MOV EDX,dword ptr [EBP + -0x18] */
    {   /* 0093ddd6 ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0093ddd9 MOV dword ptr [ECX + 0x8],EDX */
    c->eip = 0x93dddcu; recomp_jump(c, 0x93ddedu); return;  /* 0093dddc JMP 0x93dded */
}
__attribute__((noinline)) void fn_0093ddde(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0093ddde MOV EAX,dword ptr [ECX + 0x8] */
    c->r[2] = (c->r[5] + 0xffffffecu);  /* 0093dde1 LEA EDX,dword ptr [EBP + -0x14] */
    {   /* 0093dde4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093dde5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093dde7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093dde8 CALL 0x93b350 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ddedu);
        recomp_call(c, 0x93b350u);
    }
    c->eip = 0x93dde8u; recomp_jump(c, 0x93ddedu); return;
}
__attribute__((noinline)) void fn_0093dded(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x30u));  /* 0093dded MOV EAX,dword ptr [EBX + 0x30] */
    {   /* 0093ddf0 ADD ESI,0x70 */
        uint32_t a_ = c->r[6], b_ = 0x70u;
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
    c->r[7] = (c->r[3] + 0x70u);  /* 0093ddf3 LEA EDI,dword ptr [EBX + 0x70] */
    c->r[1] = 0xcu;  /* 0093ddf6 MOV ECX,0xc */
    rep_movsd(c);  /* 0093ddfb MOVSD.REP */
    c->r[6] = rd32(c->r[0]);  /* 0093ddfd MOV ESI,dword ptr [EAX] */
    {   /* 0093ddff INC ESI */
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
    {   /* 0093de00 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(c->r[6]));  /* 0093de02 MOV dword ptr [EAX],ESI */
    {   /* 0093de04 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93de09u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93de04u; recomp_jump(c, 0x93de09u); return;
}
__attribute__((noinline)) void fn_0093de09(X86 *RECOMP_CTX c) {
    {   /* 0093de09 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093de0b ADD ESP,0x4 */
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
    {   /* 0093de0e CMP EAX,EDX */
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
    if (c->eflags_zf) { c->eip = 0x93de10u; recomp_jump(c, 0x93de26u); return; }  /* 0093de10 JE 0x93de26 */
    c->eip = 0x93de10u; recomp_jump(c, 0x93de12u); return;
}
__attribute__((noinline)) void fn_0093de12(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0093de12 MOV dword ptr [EAX],EDX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0093de14 MOV dword ptr [EAX + 0xc],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[2]));  /* 0093de17 MOV dword ptr [EAX + 0x8],EDX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0093de1a MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x10u), (uint32_t)(0x3f800000u));  /* 0093de1d MOV dword ptr [EAX + 0x10],0x3f800000 */
    c->eip = 0x93de24u; recomp_jump(c, 0x93de28u); return;  /* 0093de24 JMP 0x93de28 */
}
__attribute__((noinline)) void fn_0093de26(X86 *RECOMP_CTX c) {
    {   /* 0093de26 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93de26u; recomp_jump(c, 0x93de28u); return;
}
__attribute__((noinline)) void fn_0093de28(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0093de28 MOV ECX,dword ptr [EBP + 0x8] */
    wr32((c->r[3] + 0x34u), (uint32_t)(c->r[0]));  /* 0093de2b MOV dword ptr [EBX + 0x34],EAX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0093de2e MOV dword ptr [EAX],ECX */
    c->r[0] = rd32(c->r[1]);  /* 0093de30 MOV EAX,dword ptr [ECX] */
    c->r[6] = rd32((c->r[3] + 0x34u));  /* 0093de32 MOV ESI,dword ptr [EBX + 0x34] */
    {   /* 0093de35 ADD EAX,0x4 */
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
    c->r[7] = rd32(c->r[0]);  /* 0093de38 MOV EDI,dword ptr [EAX] */
    {   /* 0093de3a ADD ESI,0x4 */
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
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0093de3d MOV dword ptr [ESI],EDI */
    c->r[7] = rd32((c->r[0] + 0x4u));  /* 0093de3f MOV EDI,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0093de42 MOV dword ptr [ESI + 0x4],EDI */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0093de45 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0093de48 MOV dword ptr [ESI + 0x8],EAX */
    c->r[0] = rd32((c->r[1] + 0x34u));  /* 0093de4b MOV EAX,dword ptr [ECX + 0x34] */
    {   /* 0093de4e CMP EAX,EDX */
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
    if (c->eflags_zf) { c->eip = 0x93de50u; recomp_jump(c, 0x93de57u); return; }  /* 0093de50 JE 0x93de57 */
    c->eip = 0x93de50u; recomp_jump(c, 0x93de52u); return;
}
__attribute__((noinline)) void fn_0093de52(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x10u)));  /* 0093de52 FLD float ptr [EAX + 0x10] */
    c->eip = 0x93de55u; recomp_jump(c, 0x93de5cu); return;  /* 0093de55 JMP 0x93de5c */
}
__attribute__((noinline)) void fn_0093de57(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[1]);  /* 0093de57 MOV ECX,dword ptr [ECX] */
    fpush(c, (double)rdf32((c->r[1] + 0x14u)));  /* 0093de59 FLD float ptr [ECX + 0x14] */
    c->eip = 0x93de59u; recomp_jump(c, 0x93de5cu); return;
}
__attribute__((noinline)) void fn_0093de5c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x34u));  /* 0093de5c MOV EDX,dword ptr [EBX + 0x34] */
    {   /* 0093de5f FSTP float ptr [EDX + 0x10] */
        wrf32((c->r[2] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(0xb53d58u);  /* 0093de62 MOV EAX,dword ptr [0xb53d58] */
    {   /* 0093de67 INC EAX */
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
    wr32(0xb53d58u, (uint32_t)(c->r[0]));  /* 0093de68 MOV dword ptr [0xb53d58],EAX */
    c->eip = 0x93de6du; recomp_jump(c, 0x93defau); return;  /* 0093de6d JMP 0x93defa */
}
__attribute__((noinline)) void fn_0093defa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093defa MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093defd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093defe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[3];  /* 0093deff MOV EAX,EBX */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093df01 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093df08 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093df09 MOV ESP,EBP */
    {   /* 0093df0b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093df0c RET 0x4 */
}
__attribute__((noinline)) void fn_0093df10(X86 *RECOMP_CTX c) {
    {   /* 0093df10 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093df11 MOV EBP,ESP */
    {   /* 0093df13 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093df15 PUSH 0x996a2b */
        uint32_t v_ = 0x996a2bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093df1a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093df20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093df21 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093df28 SUB ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    {   /* 0093df2b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093df2c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093df2d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093df2e MOV dword ptr [EBP + -0x10],ESP */
    {   /* 0093df31 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093df33 PUSH 0xa0 */
        uint32_t v_ = 0xa0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093df38 MOV ESI,ECX */
    wr32((c->r[5] + 0xffffffecu), (uint32_t)(c->r[7]));  /* 0093df3a MOV dword ptr [EBP + -0x14],EDI */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(c->r[7]));  /* 0093df3d MOV dword ptr [EBP + -0x4],EDI */
    {   /* 0093df40 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93df45u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93df40u; recomp_jump(c, 0x93df45u); return;
}
__attribute__((noinline)) void fn_0093df45(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0093df45 MOV ECX,EAX */
    {   /* 0093df47 ADD ESP,0x4 */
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
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[1]));  /* 0093df4a MOV dword ptr [EBP + -0x18],ECX */
    {   /* 0093df4d CMP ECX,EDI */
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
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0093df4f MOV byte ptr [EBP + -0x4],0x1 */
    if (c->eflags_zf) { c->eip = 0x93df53u; recomp_jump(c, 0x93df6cu); return; }  /* 0093df53 JE 0x93df6c */
    c->eip = 0x93df53u; recomp_jump(c, 0x93df55u); return;
}
__attribute__((noinline)) void fn_0093df55(X86 *RECOMP_CTX c) {
    {   /* 0093df55 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093df56 CALL 0x93dcb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93df5bu);
        recomp_call(c, 0x93dcb0u);
    }
    c->eip = 0x93df56u; recomp_jump(c, 0x93df5bu); return;
}
__attribute__((noinline)) void fn_0093df5b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093df5b MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093df5e MOV dword ptr FS:[0x0],ECX */
    {   /* 0093df65 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093df66 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093df67 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093df68 MOV ESP,EBP */
    {   /* 0093df6a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093df6b RET */
}
__attribute__((noinline)) void fn_0093df6c(X86 *RECOMP_CTX c) {
    {   /* 0093df6c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093df6e MOV ECX,dword ptr [EBP + -0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093df71 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093df78 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093df79 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093df7a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093df7b MOV ESP,EBP */
    {   /* 0093df7d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093df7e RET */
}
__attribute__((noinline)) void fn_0093e020(X86 *RECOMP_CTX c) {
    {   /* 0093e020 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093e022 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093e028 PUSH 0x996a6f */
        uint32_t v_ = 0x996a6fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e02d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093e02e MOV dword ptr FS:[0x0],ESP */
    {   /* 0093e035 SUB ESP,0xc0 */
        uint32_t a_ = c->r[4], b_ = 0xc0u;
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
    {   /* 0093e03b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e03c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e03d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e03e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e03f PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0093e041 MOV EBP,ECX */
    {   /* 0093e043 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e048u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93e043u; recomp_jump(c, 0x93e048u); return;
}
__attribute__((noinline)) void fn_0093e048(X86 *RECOMP_CTX c) {
    {   /* 0093e048 ADD ESP,0x4 */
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
    {   /* 0093e04b XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093e04d CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93e04fu; recomp_jump(c, 0x93e05cu); return; }  /* 0093e04f JE 0x93e05c */
    c->eip = 0x93e04fu; recomp_jump(c, 0x93e051u); return;
}
__attribute__((noinline)) void fn_0093e051(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0093e051 MOV dword ptr [EAX + 0x4],EBX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[3]));  /* 0093e054 MOV dword ptr [EAX + 0x8],EBX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[3]));  /* 0093e057 MOV dword ptr [EAX + 0xc],EBX */
    c->eip = 0x93e05au; recomp_jump(c, 0x93e05eu); return;  /* 0093e05a JMP 0x93e05e */
}
__attribute__((noinline)) void fn_0093e05c(X86 *RECOMP_CTX c) {
    {   /* 0093e05c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93e05cu; recomp_jump(c, 0x93e05eu); return;
}
__attribute__((noinline)) void fn_0093e05e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0xe0u));  /* 0093e05e MOV ESI,dword ptr [ESP + 0xe0] */
    c->r[1] = c->r[6];  /* 0093e065 MOV ECX,ESI */
    wr32((c->r[4] + 0xd8u), (uint32_t)(0xffffffffu));  /* 0093e067 MOV dword ptr [ESP + 0xd8],0xffffffff */
    wr32((c->r[5] + 0x58u), (uint32_t)(c->r[0]));  /* 0093e072 MOV dword ptr [EBP + 0x58],EAX */
    {   /* 0093e075 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e07au);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x93e075u; recomp_jump(c, 0x93e07au); return;
}
__attribute__((noinline)) void fn_0093e07a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0093e07a LEA EBX,dword ptr [EBX] */
    c->eip = 0x93e07au; recomp_jump(c, 0x93e080u); return;
}
__attribute__((noinline)) void fn_0093e080(X86 *RECOMP_CTX c) {
    {   /* 0093e080 SUB EAX,0x2ee2 */
        uint32_t a_ = c->r[0], b_ = 0x2ee2u;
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0093e085 MOV dword ptr [ESP + 0x14],EBX */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0093e089 MOV dword ptr [ESP + 0x20],0x0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0093e091 MOV dword ptr [ESP + 0x1c],0x0 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0093e099 MOV dword ptr [ESP + 0x18],0x0 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0093e0a1 MOV dword ptr [ESP + 0x2c],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0093e0a9 MOV dword ptr [ESP + 0x28],0x0 */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0093e0b1 MOV dword ptr [ESP + 0x24],0x0 */
    if (c->eflags_zf) { c->eip = 0x93e0b9u; recomp_jump(c, 0x93e0d3u); return; }  /* 0093e0b9 JE 0x93e0d3 */
    c->eip = 0x93e0b9u; recomp_jump(c, 0x93e0bbu); return;
}
__attribute__((noinline)) void fn_0093e0bb(X86 *RECOMP_CTX c) {
    {   /* 0093e0bb DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x93e0bcu; recomp_jump(c, 0x93e0ccu); return; }  /* 0093e0bc JE 0x93e0cc */
    c->eip = 0x93e0bcu; recomp_jump(c, 0x93e0beu); return;
}
__attribute__((noinline)) void fn_0093e0be(X86 *RECOMP_CTX c) {
    {   /* 0093e0be DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x93e0bfu; recomp_jump(c, 0x93e1b2u); return; }  /* 0093e0bf JNE 0x93e1b2 */
    c->eip = 0x93e0bfu; recomp_jump(c, 0x93e0c5u); return;
}
__attribute__((noinline)) void fn_0093e0c5(X86 *RECOMP_CTX c) {
    c->r[7] = 0x2u;  /* 0093e0c5 MOV EDI,0x2 */
    c->eip = 0x93e0cau; recomp_jump(c, 0x93e0d5u); return;  /* 0093e0ca JMP 0x93e0d5 */
}
__attribute__((noinline)) void fn_0093e0cc(X86 *RECOMP_CTX c) {
    c->r[7] = 0x1u;  /* 0093e0cc MOV EDI,0x1 */
    c->eip = 0x93e0d1u; recomp_jump(c, 0x93e0d5u); return;  /* 0093e0d1 JMP 0x93e0d5 */
}
__attribute__((noinline)) void fn_0093e0d3(X86 *RECOMP_CTX c) {
    {   /* 0093e0d3 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93e0d3u; recomp_jump(c, 0x93e0d5u); return;
}
__attribute__((noinline)) void fn_0093e0d5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0093e0d5 MOV ECX,ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0093e0d7 MOV dword ptr [ESP + 0x14],EDI */
    {   /* 0093e0db CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e0e0u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93e0dbu; recomp_jump(c, 0x93e0e0u); return;
}
__attribute__((noinline)) void fn_0093e0e0(X86 *RECOMP_CTX c) {
    {   /* 0093e0e0 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0093e0e4 MOV ECX,ESI */
    {   /* 0093e0e6 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e0ebu);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93e0e6u; recomp_jump(c, 0x93e0ebu); return;
}
__attribute__((noinline)) void fn_0093e0eb(X86 *RECOMP_CTX c) {
    {   /* 0093e0eb FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0093e0ef MOV ECX,ESI */
    {   /* 0093e0f1 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e0f6u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93e0f1u; recomp_jump(c, 0x93e0f6u); return;
}
__attribute__((noinline)) void fn_0093e0f6(X86 *RECOMP_CTX c) {
    {   /* 0093e0f6 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0093e0fa MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0093e0fe MOV ECX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0093e102 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = c->r[7];  /* 0093e106 MOV EAX,EDI */
    {   /* 0093e108 SUB EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0093e10a MOV dword ptr [ESP + 0x1c],ECX */
    if (c->eflags_zf) { c->eip = 0x93e10eu; recomp_jump(c, 0x93e155u); return; }  /* 0093e10e JE 0x93e155 */
    c->eip = 0x93e10eu; recomp_jump(c, 0x93e110u); return;
}
__attribute__((noinline)) void fn_0093e110(X86 *RECOMP_CTX c) {
    {   /* 0093e110 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x93e111u; recomp_jump(c, 0x93e13du); return; }  /* 0093e111 JE 0x93e13d */
    c->eip = 0x93e111u; recomp_jump(c, 0x93e113u); return;
}
__attribute__((noinline)) void fn_0093e113(X86 *RECOMP_CTX c) {
    {   /* 0093e113 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x93e114u; recomp_jump(c, 0x93e1fbu); return; }  /* 0093e114 JNE 0x93e1fb */
    c->eip = 0x93e114u; recomp_jump(c, 0x93e11au); return;
}
__attribute__((noinline)) void fn_0093e11a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0093e11a MOV ECX,ESI */
    {   /* 0093e11c CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e121u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93e11cu; recomp_jump(c, 0x93e121u); return;
}
__attribute__((noinline)) void fn_0093e121(X86 *RECOMP_CTX c) {
    {   /* 0093e121 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0093e125 MOV ECX,ESI */
    {   /* 0093e127 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e12cu);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93e127u; recomp_jump(c, 0x93e12cu); return;
}
__attribute__((noinline)) void fn_0093e12c(X86 *RECOMP_CTX c) {
    {   /* 0093e12c FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0093e130 MOV ECX,ESI */
    {   /* 0093e132 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e137u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93e132u; recomp_jump(c, 0x93e137u); return;
}
__attribute__((noinline)) void fn_0093e137(X86 *RECOMP_CTX c) {
    {   /* 0093e137 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x93e13bu; recomp_jump(c, 0x93e160u); return;  /* 0093e13b JMP 0x93e160 */
}
__attribute__((noinline)) void fn_0093e13d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0093e13d MOV ECX,ESI */
    {   /* 0093e13f CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e144u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93e13fu; recomp_jump(c, 0x93e144u); return;
}
__attribute__((noinline)) void fn_0093e144(X86 *RECOMP_CTX c) {
    {   /* 0093e144 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0093e148 MOV ECX,ESI */
    {   /* 0093e14a CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e14fu);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93e14au; recomp_jump(c, 0x93e14fu); return;
}
__attribute__((noinline)) void fn_0093e14f(X86 *RECOMP_CTX c) {
    {   /* 0093e14f FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x93e153u; recomp_jump(c, 0x93e160u); return;  /* 0093e153 JMP 0x93e160 */
}
__attribute__((noinline)) void fn_0093e155(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0093e155 MOV ECX,ESI */
    {   /* 0093e157 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e15cu);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93e157u; recomp_jump(c, 0x93e15cu); return;
}
__attribute__((noinline)) void fn_0093e15c(X86 *RECOMP_CTX c) {
    {   /* 0093e15c FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x93e15cu; recomp_jump(c, 0x93e160u); return;
}
__attribute__((noinline)) void fn_0093e160(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x58u));  /* 0093e160 MOV ECX,dword ptr [EBP + 0x58] */
    c->r[2] = (c->r[4] + 0x14u);  /* 0093e163 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0093e167 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e168 CALL 0x93d820 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e16du);
        recomp_call(c, 0x93d820u);
    }
    c->eip = 0x93e168u; recomp_jump(c, 0x93e16du); return;
}
__attribute__((noinline)) void fn_0093e16d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0093e16d MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0093e170 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x93e172u; recomp_jump(c, 0x93e24au); return; }  /* 0093e172 JE 0x93e24a */
    c->eip = 0x93e172u; recomp_jump(c, 0x93e178u); return;
}
__attribute__((noinline)) void fn_0093e178(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0093e178 MOV EAX,dword ptr [ESI + 0xc] */
    {   /* 0093e17b SUB EAX,ECX */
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
    {   /* 0093e17d CMP dword ptr [ESI],EAX */
        uint32_t ad_ = c->r[6];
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
    if (!c->eflags_cf) { c->eip = 0x93e17fu; recomp_jump(c, 0x93e24au); return; }  /* 0093e17f JAE 0x93e24a */
    c->eip = 0x93e17fu; recomp_jump(c, 0x93e185u); return;
}
__attribute__((noinline)) void fn_0093e185(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0093e185 MOV ECX,ESI */
    {   /* 0093e187 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e18cu);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x93e187u; recomp_jump(c, 0x93e18cu); return;
}
__attribute__((noinline)) void fn_0093e18c(X86 *RECOMP_CTX c) {
    {   /* 0093e18c CMP EAX,0x2ee1 */
        uint32_t a_ = c->r[0], b_ = 0x2ee1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93e191u; recomp_jump(c, 0x93e080u); return; }  /* 0093e191 JNE 0x93e080 */
    c->eip = 0x93e191u; recomp_jump(c, 0x93e197u); return;
}
__attribute__((noinline)) void fn_0093e197(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xd0u));  /* 0093e197 MOV ECX,dword ptr [ESP + 0xd0] */
    {   /* 0093e19e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093e19f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093e1a0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093e1a1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093e1a2 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093e1a9 ADD ESP,0xcc */
        uint32_t a_ = c->r[4], b_ = 0xccu;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093e1af RET 0x4 */
}
__attribute__((noinline)) void fn_0093e1b2(X86 *RECOMP_CTX c) {
    {   /* 0093e1b2 PUSH 0x1f */
        uint32_t v_ = 0x1fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e1b4 PUSH 0xa600c8 */
        uint32_t v_ = 0xa600c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0093e1b9 LEA ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x34u), (uint32_t)(0xfu));  /* 0093e1bd MOV dword ptr [ESP + 0x34],0xf */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 0093e1c5 MOV dword ptr [ESP + 0x30],EBX */
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[3]));  /* 0093e1c9 MOV byte ptr [ESP + 0x20],BL */
    {   /* 0093e1cd CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e1d2u);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93e1cdu; recomp_jump(c, 0x93e1d2u); return;
}
__attribute__((noinline)) void fn_0093e1d2(X86 *RECOMP_CTX c) {
    {   /* 0093e1d2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 0093e1d3 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0093e1d7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x60u);  /* 0093e1d8 LEA ECX,dword ptr [ESP + 0x60] */
    wr32((c->r[4] + 0xe0u), (uint32_t)(0x1u));  /* 0093e1dc MOV dword ptr [ESP + 0xe0],0x1 */
    {   /* 0093e1e7 CALL 0x9397d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e1ecu);
        recomp_call(c, 0x9397d0u);
    }
    c->eip = 0x93e1e7u; recomp_jump(c, 0x93e1ecu); return;
}
__attribute__((noinline)) void fn_0093e1ec(X86 *RECOMP_CTX c) {
    {   /* 0093e1ec PUSH 0xa9c274 */
        uint32_t v_ = 0xa9c274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x5cu);  /* 0093e1f1 LEA ECX,dword ptr [ESP + 0x5c] */
    {   /* 0093e1f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e1f6 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x93e1fbu);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x93e1f6u; recomp_jump(c, 0x93e1fbu); return;
}
__attribute__((noinline)) void fn_0093e1fb(X86 *RECOMP_CTX c) {
    {   /* 0093e1fb PUSH 0x1d */
        uint32_t v_ = 0x1du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e1fd PUSH 0xa600a8 */
        uint32_t v_ = 0xa600a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x60u);  /* 0093e202 LEA ECX,dword ptr [ESP + 0x60] */
    wr32((c->r[4] + 0x78u), (uint32_t)(0xfu));  /* 0093e206 MOV dword ptr [ESP + 0x78],0xf */
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[3]));  /* 0093e20e MOV dword ptr [ESP + 0x74],EBX */
    wr8((c->r[4] + 0x64u), (uint8_t)((uint8_t)c->r[3]));  /* 0093e212 MOV byte ptr [ESP + 0x64],BL */
    {   /* 0093e216 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e21bu);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93e216u; recomp_jump(c, 0x93e21bu); return;
}
__attribute__((noinline)) void fn_0093e21b(X86 *RECOMP_CTX c) {
    {   /* 0093e21b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x5cu);  /* 0093e21c LEA EDX,dword ptr [ESP + 0x5c] */
    {   /* 0093e220 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x88u);  /* 0093e221 LEA ECX,dword ptr [ESP + 0x88] */
    wr32((c->r[4] + 0xe0u), (uint32_t)(0x2u));  /* 0093e228 MOV dword ptr [ESP + 0xe0],0x2 */
    {   /* 0093e233 CALL 0x9397d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e238u);
        recomp_call(c, 0x9397d0u);
    }
    c->eip = 0x93e233u; recomp_jump(c, 0x93e238u); return;
}
__attribute__((noinline)) void fn_0093e238(X86 *RECOMP_CTX c) {
    {   /* 0093e238 PUSH 0xa9c274 */
        uint32_t v_ = 0xa9c274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x84u);  /* 0093e23d LEA EAX,dword ptr [ESP + 0x84] */
    {   /* 0093e244 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e245 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x93e24au);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x93e245u; recomp_jump(c, 0x93e24au); return;
}
__attribute__((noinline)) void fn_0093e24a(X86 *RECOMP_CTX c) {
    {   /* 0093e24a PUSH 0x3b */
        uint32_t v_ = 0x3bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e24c PUSH 0xa6006c */
        uint32_t v_ = 0xa6006cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 0093e251 LEA ECX,dword ptr [ESP + 0x44] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(0xfu));  /* 0093e255 MOV dword ptr [ESP + 0x5c],0xf */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[3]));  /* 0093e25d MOV dword ptr [ESP + 0x58],EBX */
    wr8((c->r[4] + 0x48u), (uint8_t)((uint8_t)c->r[3]));  /* 0093e261 MOV byte ptr [ESP + 0x48],BL */
    {   /* 0093e265 CALL 0x413bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e26au);
        recomp_call(c, 0x413bd0u);
    }
    c->eip = 0x93e265u; recomp_jump(c, 0x93e26au); return;
}
__attribute__((noinline)) void fn_0093e26a(X86 *RECOMP_CTX c) {
    {   /* 0093e26a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x40u);  /* 0093e26b LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 0093e26f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xb0u);  /* 0093e270 LEA ECX,dword ptr [ESP + 0xb0] */
    wr32((c->r[4] + 0xe0u), (uint32_t)(0x3u));  /* 0093e277 MOV dword ptr [ESP + 0xe0],0x3 */
    {   /* 0093e282 CALL 0x9397d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e287u);
        recomp_call(c, 0x9397d0u);
    }
    c->eip = 0x93e282u; recomp_jump(c, 0x93e287u); return;
}
__attribute__((noinline)) void fn_0093e287(X86 *RECOMP_CTX c) {
    {   /* 0093e287 PUSH 0xa9c274 */
        uint32_t v_ = 0xa9c274u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xacu);  /* 0093e28c LEA EDX,dword ptr [ESP + 0xac] */
    {   /* 0093e293 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e294 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x93e299u);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x93e294u; recomp_jump(c, 0x93e299u); return;
}
__attribute__((noinline)) void fn_0093e2a0(X86 *RECOMP_CTX c) {
    {   /* 0093e2a0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093e2a1 MOV EBP,ESP */
    {   /* 0093e2a3 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e2a5 PUSH 0x996a98 */
        uint32_t v_ = 0x996a98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093e2aa MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093e2b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093e2b1 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093e2b8 SUB ESP,0x44 */
        uint32_t a_ = c->r[4], b_ = 0x44u;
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
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 0093e2bb MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 0093e2be PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e2bf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e2c0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093e2c1 MOV dword ptr [EBP + -0x10],ESP */
    c->r[6] = c->r[1];  /* 0093e2c4 MOV ESI,ECX */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0093e2c6 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 0093e2c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e2ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e2cb XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[5] + 0xffffffd4u);  /* 0093e2cd LEA ECX,dword ptr [EBP + -0x2c] */
    wr8((c->r[5] + 0xffffffefu), (uint8_t)((uint8_t)c->r[3]));  /* 0093e2d0 MOV byte ptr [EBP + -0x11],BL */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093e2d3 MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 0093e2da CALL 0x93d8b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e2dfu);
        recomp_call(c, 0x93d8b0u);
    }
    c->eip = 0x93e2dau; recomp_jump(c, 0x93e2dfu); return;
}
__attribute__((noinline)) void fn_0093e2df(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0093e2df MOV ECX,dword ptr [ESI] */
    c->r[2] = (c->r[5] + 0xffffffd4u);  /* 0093e2e1 LEA EDX,dword ptr [EBP + -0x2c] */
    {   /* 0093e2e4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0093e2e5 MOV byte ptr [EBP + -0x4],0x1 */
    {   /* 0093e2e9 CALL 0x951fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e2eeu);
        recomp_call(c, 0x951fa0u);
    }
    c->eip = 0x93e2e9u; recomp_jump(c, 0x93e2eeu); return;
}
__attribute__((noinline)) void fn_0093e2ee(X86 *RECOMP_CTX c) {
    {   /* 0093e2ee TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93e2f0u; recomp_jump(c, 0x93e548u); return; }  /* 0093e2f0 JE 0x93e548 */
    c->eip = 0x93e2f0u; recomp_jump(c, 0x93e2f6u); return;
}
__attribute__((noinline)) void fn_0093e2f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 0093e2f6 MOV ECX,dword ptr [EBP + -0x24] */
    {   /* 0093e2f9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93e2fbu; recomp_jump(c, 0x93e4e1u); return; }  /* 0093e2fb JE 0x93e4e1 */
    c->eip = 0x93e2fbu; recomp_jump(c, 0x93e301u); return;
}
__attribute__((noinline)) void fn_0093e301(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffe0u));  /* 0093e301 MOV EAX,dword ptr [EBP + -0x20] */
    {   /* 0093e304 SUB EAX,ECX */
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
    {   /* 0093e306 CMP dword ptr [EBP + -0x2c],EAX */
        uint32_t ad_ = (c->r[5] + 0xffffffd4u);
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
    if (!c->eflags_cf) { c->eip = 0x93e309u; recomp_jump(c, 0x93e4e1u); return; }  /* 0093e309 JAE 0x93e4e1 */
    c->eip = 0x93e309u; recomp_jump(c, 0x93e30fu); return;
}
__attribute__((noinline)) void fn_0093e30f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffd4u);  /* 0093e30f LEA ECX,dword ptr [EBP + -0x2c] */
    {   /* 0093e312 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e317u);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x93e312u; recomp_jump(c, 0x93e317u); return;
}
__attribute__((noinline)) void fn_0093e317(X86 *RECOMP_CTX c) {
    c->eip = 0x93e317u; recomp_jump(c, 0x93e320u); return;  /* 0093e317 JMP 0x93e320 */
}
__attribute__((noinline)) void fn_0093e320(X86 *RECOMP_CTX c) {
    {   /* 0093e320 CMP EAX,0x3e8d */
        uint32_t a_ = c->r[0], b_ = 0x3e8du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x93e325u; recomp_jump(c, 0x93e40bu); return; }  /* 0093e325 JG 0x93e40b */
    c->eip = 0x93e325u; recomp_jump(c, 0x93e32bu); return;
}
__attribute__((noinline)) void fn_0093e32b(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x93e32bu; recomp_jump(c, 0x93e3fbu); return; }  /* 0093e32b JE 0x93e3fb */
    c->eip = 0x93e32bu; recomp_jump(c, 0x93e331u); return;
}
__attribute__((noinline)) void fn_0093e331(X86 *RECOMP_CTX c) {
    {   /* 0093e331 CMP EAX,0x2ee0 */
        uint32_t a_ = c->r[0], b_ = 0x2ee0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x93e336u; recomp_jump(c, 0x93e3b1u); return; }  /* 0093e336 JG 0x93e3b1 */
    c->eip = 0x93e336u; recomp_jump(c, 0x93e338u); return;
}
__attribute__((noinline)) void fn_0093e338(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x93e338u; recomp_jump(c, 0x93e3a1u); return; }  /* 0093e338 JE 0x93e3a1 */
    c->eip = 0x93e338u; recomp_jump(c, 0x93e33au); return;
}
__attribute__((noinline)) void fn_0093e33a(X86 *RECOMP_CTX c) {
    {   /* 0093e33a CMP EAX,0x2710 */
        uint32_t a_ = c->r[0], b_ = 0x2710u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x93e33fu; recomp_jump(c, 0x93e386u); return; }  /* 0093e33f JG 0x93e386 */
    c->eip = 0x93e33fu; recomp_jump(c, 0x93e341u); return;
}
__attribute__((noinline)) void fn_0093e341(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x93e341u; recomp_jump(c, 0x93e376u); return; }  /* 0093e341 JE 0x93e376 */
    c->eip = 0x93e341u; recomp_jump(c, 0x93e343u); return;
}
__attribute__((noinline)) void fn_0093e343(X86 *RECOMP_CTX c) {
    {   /* 0093e343 CMP EAX,0x1f40 */
        uint32_t a_ = c->r[0], b_ = 0x1f40u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93e348u; recomp_jump(c, 0x93e365u); return; }  /* 0093e348 JE 0x93e365 */
    c->eip = 0x93e348u; recomp_jump(c, 0x93e34au); return;
}
__attribute__((noinline)) void fn_0093e34a(X86 *RECOMP_CTX c) {
    {   /* 0093e34a CMP EAX,0x2328 */
        uint32_t a_ = c->r[0], b_ = 0x2328u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93e34fu; recomp_jump(c, 0x93e477u); return; }  /* 0093e34f JNE 0x93e477 */
    c->eip = 0x93e34fu; recomp_jump(c, 0x93e355u); return;
}
__attribute__((noinline)) void fn_0093e355(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffd4u);  /* 0093e355 LEA EAX,dword ptr [EBP + -0x2c] */
    {   /* 0093e358 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093e359 MOV ECX,ESI */
    {   /* 0093e35b CALL 0x939b70 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e360u);
        recomp_call(c, 0x939b70u);
    }
    c->eip = 0x93e35bu; recomp_jump(c, 0x93e360u); return;
}
__attribute__((noinline)) void fn_0093e360(X86 *RECOMP_CTX c) {
    c->eip = 0x93e360u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e360 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e365(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffd4u);  /* 0093e365 LEA ECX,dword ptr [EBP + -0x2c] */
    {   /* 0093e368 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0093e369 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0093e36c CALL 0x943c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e371u);
        recomp_call(c, 0x943c70u);
    }
    c->eip = 0x93e36cu; recomp_jump(c, 0x93e371u); return;
}
__attribute__((noinline)) void fn_0093e371(X86 *RECOMP_CTX c) {
    c->eip = 0x93e371u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e371 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e376(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0xffffffd4u);  /* 0093e376 LEA EDX,dword ptr [EBP + -0x2c] */
    {   /* 0093e379 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093e37a MOV ECX,ESI */
    {   /* 0093e37c CALL 0x939e80 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e381u);
        recomp_call(c, 0x939e80u);
    }
    c->eip = 0x93e37cu; recomp_jump(c, 0x93e381u); return;
}
__attribute__((noinline)) void fn_0093e381(X86 *RECOMP_CTX c) {
    c->eip = 0x93e381u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e381 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e386(X86 *RECOMP_CTX c) {
    {   /* 0093e386 CMP EAX,0x2af8 */
        uint32_t a_ = c->r[0], b_ = 0x2af8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93e38bu; recomp_jump(c, 0x93e477u); return; }  /* 0093e38b JNE 0x93e477 */
    c->eip = 0x93e38bu; recomp_jump(c, 0x93e391u); return;
}
__attribute__((noinline)) void fn_0093e391(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffd4u);  /* 0093e391 LEA EAX,dword ptr [EBP + -0x2c] */
    {   /* 0093e394 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093e395 MOV ECX,ESI */
    {   /* 0093e397 CALL 0x939d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e39cu);
        recomp_call(c, 0x939d70u);
    }
    c->eip = 0x93e397u; recomp_jump(c, 0x93e39cu); return;
}
__attribute__((noinline)) void fn_0093e39c(X86 *RECOMP_CTX c) {
    c->eip = 0x93e39cu; recomp_jump(c, 0x93e4c0u); return;  /* 0093e39c JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e3a1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffd4u);  /* 0093e3a1 LEA ECX,dword ptr [EBP + -0x2c] */
    {   /* 0093e3a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093e3a5 MOV ECX,ESI */
    {   /* 0093e3a7 CALL 0x93e020 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e3acu);
        recomp_call(c, 0x93e020u);
    }
    c->eip = 0x93e3a7u; recomp_jump(c, 0x93e3acu); return;
}
__attribute__((noinline)) void fn_0093e3ac(X86 *RECOMP_CTX c) {
    c->eip = 0x93e3acu; recomp_jump(c, 0x93e4c0u); return;  /* 0093e3ac JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e3b1(X86 *RECOMP_CTX c) {
    {   /* 0093e3b1 CMP EAX,0x32c8 */
        uint32_t a_ = c->r[0], b_ = 0x32c8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93e3b6u; recomp_jump(c, 0x93e3eau); return; }  /* 0093e3b6 JE 0x93e3ea */
    c->eip = 0x93e3b6u; recomp_jump(c, 0x93e3b8u); return;
}
__attribute__((noinline)) void fn_0093e3b8(X86 *RECOMP_CTX c) {
    {   /* 0093e3b8 CMP EAX,0x3a98 */
        uint32_t a_ = c->r[0], b_ = 0x3a98u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93e3bdu; recomp_jump(c, 0x93e3dau); return; }  /* 0093e3bd JE 0x93e3da */
    c->eip = 0x93e3bdu; recomp_jump(c, 0x93e3bfu); return;
}
__attribute__((noinline)) void fn_0093e3bf(X86 *RECOMP_CTX c) {
    {   /* 0093e3bf CMP EAX,0x3e80 */
        uint32_t a_ = c->r[0], b_ = 0x3e80u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93e3c4u; recomp_jump(c, 0x93e477u); return; }  /* 0093e3c4 JNE 0x93e477 */
    c->eip = 0x93e3c4u; recomp_jump(c, 0x93e3cau); return;
}
__attribute__((noinline)) void fn_0093e3ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0093e3ca MOV ECX,dword ptr [ESI] */
    c->r[2] = (c->r[5] + 0xffffffd4u);  /* 0093e3cc LEA EDX,dword ptr [EBP + -0x2c] */
    {   /* 0093e3cf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e3d0 CALL 0x9501b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e3d5u);
        recomp_call(c, 0x9501b0u);
    }
    c->eip = 0x93e3d0u; recomp_jump(c, 0x93e3d5u); return;
}
__attribute__((noinline)) void fn_0093e3d5(X86 *RECOMP_CTX c) {
    c->eip = 0x93e3d5u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e3d5 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e3da(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0093e3da MOV ECX,dword ptr [ESI] */
    c->r[0] = (c->r[5] + 0xffffffd4u);  /* 0093e3dc LEA EAX,dword ptr [EBP + -0x2c] */
    {   /* 0093e3df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e3e0 CALL 0x950000 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e3e5u);
        recomp_call(c, 0x950000u);
    }
    c->eip = 0x93e3e0u; recomp_jump(c, 0x93e3e5u); return;
}
__attribute__((noinline)) void fn_0093e3e5(X86 *RECOMP_CTX c) {
    c->eip = 0x93e3e5u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e3e5 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e3ea(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffd4u);  /* 0093e3ea LEA ECX,dword ptr [EBP + -0x2c] */
    {   /* 0093e3ed PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 0093e3ee MOV ECX,dword ptr [ESI + 0x5c] */
    {   /* 0093e3f1 CALL 0x94d470 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e3f6u);
        recomp_call(c, 0x94d470u);
    }
    c->eip = 0x93e3f1u; recomp_jump(c, 0x93e3f6u); return;
}
__attribute__((noinline)) void fn_0093e3f6(X86 *RECOMP_CTX c) {
    c->eip = 0x93e3f6u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e3f6 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e3fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0093e3fb MOV ECX,dword ptr [ESI] */
    c->r[2] = (c->r[5] + 0xffffffd4u);  /* 0093e3fd LEA EDX,dword ptr [EBP + -0x2c] */
    {   /* 0093e400 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e401 CALL 0x94faf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e406u);
        recomp_call(c, 0x94faf0u);
    }
    c->eip = 0x93e401u; recomp_jump(c, 0x93e406u); return;
}
__attribute__((noinline)) void fn_0093e406(X86 *RECOMP_CTX c) {
    c->eip = 0x93e406u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e406 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e40b(X86 *RECOMP_CTX c) {
    {   /* 0093e40b CMP EAX,0x4e20 */
        uint32_t a_ = c->r[0], b_ = 0x4e20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x93e410u; recomp_jump(c, 0x93e466u); return; }  /* 0093e410 JG 0x93e466 */
    c->eip = 0x93e410u; recomp_jump(c, 0x93e412u); return;
}
__attribute__((noinline)) void fn_0093e412(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x93e412u; recomp_jump(c, 0x93e459u); return; }  /* 0093e412 JE 0x93e459 */
    c->eip = 0x93e412u; recomp_jump(c, 0x93e414u); return;
}
__attribute__((noinline)) void fn_0093e414(X86 *RECOMP_CTX c) {
    {   /* 0093e414 CMP EAX,0x3e8e */
        uint32_t a_ = c->r[0], b_ = 0x3e8eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93e419u; recomp_jump(c, 0x93e446u); return; }  /* 0093e419 JE 0x93e446 */
    c->eip = 0x93e419u; recomp_jump(c, 0x93e41bu); return;
}
__attribute__((noinline)) void fn_0093e41b(X86 *RECOMP_CTX c) {
    {   /* 0093e41b CMP EAX,0x4650 */
        uint32_t a_ = c->r[0], b_ = 0x4650u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93e420u; recomp_jump(c, 0x93e439u); return; }  /* 0093e420 JE 0x93e439 */
    c->eip = 0x93e420u; recomp_jump(c, 0x93e422u); return;
}
__attribute__((noinline)) void fn_0093e422(X86 *RECOMP_CTX c) {
    {   /* 0093e422 CMP EAX,0x4a38 */
        uint32_t a_ = c->r[0], b_ = 0x4a38u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93e427u; recomp_jump(c, 0x93e477u); return; }  /* 0093e427 JNE 0x93e477 */
    c->eip = 0x93e427u; recomp_jump(c, 0x93e429u); return;
}
__attribute__((noinline)) void fn_0093e429(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffd4u);  /* 0093e429 LEA EAX,dword ptr [EBP + -0x2c] */
    {   /* 0093e42c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093e42d MOV ECX,ESI */
    {   /* 0093e42f CALL 0x9392b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e434u);
        recomp_call(c, 0x9392b0u);
    }
    c->eip = 0x93e42fu; recomp_jump(c, 0x93e434u); return;
}
__attribute__((noinline)) void fn_0093e434(X86 *RECOMP_CTX c) {
    c->eip = 0x93e434u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e434 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e439(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffd4u);  /* 0093e439 LEA ECX,dword ptr [EBP + -0x2c] */
    {   /* 0093e43c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093e43d MOV ECX,ESI */
    {   /* 0093e43f CALL 0x937d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e444u);
        recomp_call(c, 0x937d70u);
    }
    c->eip = 0x93e43fu; recomp_jump(c, 0x93e444u); return;
}
__attribute__((noinline)) void fn_0093e444(X86 *RECOMP_CTX c) {
    c->eip = 0x93e444u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e444 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e446(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffd4u);  /* 0093e446 LEA ECX,dword ptr [EBP + -0x2c] */
    {   /* 0093e449 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e44eu);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93e449u; recomp_jump(c, 0x93e44eu); return;
}
__attribute__((noinline)) void fn_0093e44e(X86 *RECOMP_CTX c) {
    {   /* 0093e44e FSTP float ptr [EBP + 0xc] */
        wrf32((c->r[5] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0093e451 MOV EDX,dword ptr [EBP + 0xc] */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[2]));  /* 0093e454 MOV dword ptr [ESI + 0x28],EDX */
    c->eip = 0x93e457u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e457 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e459(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0xffffffd4u);  /* 0093e459 LEA EAX,dword ptr [EBP + -0x2c] */
    {   /* 0093e45c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093e45d MOV ECX,ESI */
    {   /* 0093e45f CALL 0x93aec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e464u);
        recomp_call(c, 0x93aec0u);
    }
    c->eip = 0x93e45fu; recomp_jump(c, 0x93e464u); return;
}
__attribute__((noinline)) void fn_0093e464(X86 *RECOMP_CTX c) {
    c->eip = 0x93e464u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e464 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e466(X86 *RECOMP_CTX c) {
    {   /* 0093e466 SUB EAX,0x5208 */
        uint32_t a_ = c->r[0], b_ = 0x5208u;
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
    if (c->eflags_zf) { c->eip = 0x93e46bu; recomp_jump(c, 0x93e4acu); return; }  /* 0093e46b JE 0x93e4ac */
    c->eip = 0x93e46bu; recomp_jump(c, 0x93e46du); return;
}
__attribute__((noinline)) void fn_0093e46d(X86 *RECOMP_CTX c) {
    {   /* 0093e46d DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x93e46eu; recomp_jump(c, 0x93e496u); return; }  /* 0093e46e JE 0x93e496 */
    c->eip = 0x93e46eu; recomp_jump(c, 0x93e470u); return;
}
__attribute__((noinline)) void fn_0093e470(X86 *RECOMP_CTX c) {
    {   /* 0093e470 SUB EAX,0x3e7 */
        uint32_t a_ = c->r[0], b_ = 0x3e7u;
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
    if (c->eflags_zf) { c->eip = 0x93e475u; recomp_jump(c, 0x93e47bu); return; }  /* 0093e475 JE 0x93e47b */
    c->eip = 0x93e475u; recomp_jump(c, 0x93e477u); return;
}
__attribute__((noinline)) void fn_0093e477(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0093e477 MOV BL,0x1 */
    c->eip = 0x93e479u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e479 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e47b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xffffffd4u));  /* 0093e47b MOV ECX,dword ptr [EBP + -0x2c] */
    c->r[0] = c->r[1];  /* 0093e47e MOV EAX,ECX */
    {   /* 0093e480 INC ECX */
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
    wr32((c->r[5] + 0xffffffd4u), (uint32_t)(c->r[1]));  /* 0093e481 MOV dword ptr [EBP + -0x2c],ECX */
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 0093e484 MOV ECX,dword ptr [EBP + -0x24] */
    {   /* 0093e487 CMP byte ptr [ECX + EAX*0x1],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[0]);
        uint32_t a_ = rd8(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0093e48b SETNE DL */
    wr8(0xb53da4u, (uint8_t)((uint8_t)c->r[2]));  /* 0093e48e MOV byte ptr [0xb53da4],DL */
    c->eip = 0x93e494u; recomp_jump(c, 0x93e4c0u); return;  /* 0093e494 JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e496(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffd4u);  /* 0093e496 LEA ECX,dword ptr [EBP + -0x2c] */
    {   /* 0093e499 CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e49eu);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93e499u; recomp_jump(c, 0x93e49eu); return;
}
__attribute__((noinline)) void fn_0093e49e(X86 *RECOMP_CTX c) {
    {   /* 0093e49e FSTP float ptr [EBP + 0xc] */
        wrf32((c->r[5] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0093e4a1 MOV EAX,dword ptr [ESI + 0x10] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 0093e4a4 MOV ECX,dword ptr [EBP + 0xc] */
    wr32((c->r[0] + 0x40u), (uint32_t)(c->r[1]));  /* 0093e4a7 MOV dword ptr [EAX + 0x40],ECX */
    c->eip = 0x93e4aau; recomp_jump(c, 0x93e4c0u); return;  /* 0093e4aa JMP 0x93e4c0 */
}
__attribute__((noinline)) void fn_0093e4ac(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffd4u);  /* 0093e4ac LEA ECX,dword ptr [EBP + -0x2c] */
    {   /* 0093e4af CALL 0x93f0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e4b4u);
        recomp_call(c, 0x93f0a0u);
    }
    c->eip = 0x93e4afu; recomp_jump(c, 0x93e4b4u); return;
}
__attribute__((noinline)) void fn_0093e4b4(X86 *RECOMP_CTX c) {
    {   /* 0093e4b4 FSTP float ptr [EBP + 0xc] */
        wrf32((c->r[5] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 0093e4b7 MOV EAX,dword ptr [ESI + 0x10] */
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0093e4ba MOV EDX,dword ptr [EBP + 0xc] */
    wr32((c->r[0] + 0x3cu), (uint32_t)(c->r[2]));  /* 0093e4bd MOV dword ptr [EAX + 0x3c],EDX */
    c->eip = 0x93e4bdu; recomp_jump(c, 0x93e4c0u); return;
}
__attribute__((noinline)) void fn_0093e4c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xffffffdcu));  /* 0093e4c0 MOV ECX,dword ptr [EBP + -0x24] */
    {   /* 0093e4c3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93e4c5u; recomp_jump(c, 0x93e4e1u); return; }  /* 0093e4c5 JE 0x93e4e1 */
    c->eip = 0x93e4c5u; recomp_jump(c, 0x93e4c7u); return;
}
__attribute__((noinline)) void fn_0093e4c7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffe0u));  /* 0093e4c7 MOV EAX,dword ptr [EBP + -0x20] */
    {   /* 0093e4ca SUB EAX,ECX */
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
    {   /* 0093e4cc CMP dword ptr [EBP + -0x2c],EAX */
        uint32_t ad_ = (c->r[5] + 0xffffffd4u);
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
    if (!c->eflags_cf) { c->eip = 0x93e4cfu; recomp_jump(c, 0x93e4e1u); return; }  /* 0093e4cf JAE 0x93e4e1 */
    c->eip = 0x93e4cfu; recomp_jump(c, 0x93e4d1u); return;
}
__attribute__((noinline)) void fn_0093e4d1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffd4u);  /* 0093e4d1 LEA ECX,dword ptr [EBP + -0x2c] */
    {   /* 0093e4d4 CALL 0x93f0b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e4d9u);
        recomp_call(c, 0x93f0b0u);
    }
    c->eip = 0x93e4d4u; recomp_jump(c, 0x93e4d9u); return;
}
__attribute__((noinline)) void fn_0093e4d9(X86 *RECOMP_CTX c) {
    {   /* 0093e4d9 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93e4dbu; recomp_jump(c, 0x93e320u); return; }  /* 0093e4db JE 0x93e320 */
    c->eip = 0x93e4dbu; recomp_jump(c, 0x93e4e1u); return;
}
__attribute__((noinline)) void fn_0093e4e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 0093e4e1 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32(c->r[0]);  /* 0093e4e4 MOV EAX,dword ptr [EAX] */
    {   /* 0093e4e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093e4e7 MOV ECX,ESI */
    {   /* 0093e4e9 CALL 0x93ba50 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e4eeu);
        recomp_call(c, 0x93ba50u);
    }
    c->eip = 0x93e4e9u; recomp_jump(c, 0x93e4eeu); return;
}
__attribute__((noinline)) void fn_0093e4ee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0093e4ee MOV ECX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[1] + 0x38u));  /* 0093e4f1 MOV EAX,dword ptr [ECX + 0x38] */
    {   /* 0093e4f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093e4f5 MOV ECX,ESI */
    {   /* 0093e4f7 CALL 0x93bb50 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e4fcu);
        recomp_call(c, 0x93bb50u);
    }
    c->eip = 0x93e4f7u; recomp_jump(c, 0x93e4fcu); return;
}
__attribute__((noinline)) void fn_0093e4fc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0093e4fc MOV EDX,dword ptr [ESI + 0xc] */
    c->r[0] = rd32((c->r[2] + 0x78u));  /* 0093e4ff MOV EAX,dword ptr [EDX + 0x78] */
    {   /* 0093e502 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093e503 MOV ECX,ESI */
    {   /* 0093e505 CALL 0x93bc50 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e50au);
        recomp_call(c, 0x93bc50u);
    }
    c->eip = 0x93e505u; recomp_jump(c, 0x93e50au); return;
}
__attribute__((noinline)) void fn_0093e50a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0093e50a MOV EAX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[0] + 0xf0u));  /* 0093e50c MOV EAX,dword ptr [EAX + 0xf0] */
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 0093e512 MOV ECX,dword ptr [ESI + 0x5c] */
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 0093e515 MOV dword ptr [ESI + 0x48],EAX */
    {   /* 0093e518 CALL 0x948f80 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e51du);
        recomp_call(c, 0x948f80u);
    }
    c->eip = 0x93e518u; recomp_jump(c, 0x93e51du); return;
}
__attribute__((noinline)) void fn_0093e51d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 0093e51d MOV dword ptr [ESI + 0x3c],EAX */
    {   /* 0093e520 CMP dword ptr [ESI + 0x18],0x2 */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    if (!c->eflags_zf) { c->eip = 0x93e524u; recomp_jump(c, 0x93e534u); return; }  /* 0093e524 JNE 0x93e534 */
    c->eip = 0x93e524u; recomp_jump(c, 0x93e526u); return;
}
__attribute__((noinline)) void fn_0093e526(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x18u), (uint32_t)(0x1u));  /* 0093e526 MOV dword ptr [ESI + 0x18],0x1 */
    wr32((c->r[6] + 0x28u), (uint32_t)(0x3f000000u));  /* 0093e52d MOV dword ptr [ESI + 0x28],0x3f000000 */
    c->eip = 0x93e52du; recomp_jump(c, 0x93e534u); return;
}
__attribute__((noinline)) void fn_0093e534(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16(0xb53df4u));  /* 0093e534 MOVZX ECX,word ptr [0xb53df4] */
    {   /* 0093e53b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 0093e53c MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 0093e53f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e541 CALL 0x943600 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e546u);
        recomp_call(c, 0x943600u);
    }
    c->eip = 0x93e541u; recomp_jump(c, 0x93e546u); return;
}
__attribute__((noinline)) void fn_0093e546(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0093e546 MOV BL,0x1 */
    c->eip = 0x93e546u; recomp_jump(c, 0x93e548u); return;
}
__attribute__((noinline)) void fn_0093e548(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xffffffdcu));  /* 0093e548 MOV EAX,dword ptr [EBP + -0x24] */
    {   /* 0093e54b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93e54du; recomp_jump(c, 0x93e5e9u); return; }  /* 0093e54d JE 0x93e5e9 */
    c->eip = 0x93e54du; recomp_jump(c, 0x93e553u); return;
}
__attribute__((noinline)) void fn_0093e553(X86 *RECOMP_CTX c) {
    {   /* 0093e553 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e554 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e559u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93e554u; recomp_jump(c, 0x93e559u); return;
}
__attribute__((noinline)) void fn_0093e559(X86 *RECOMP_CTX c) {
    {   /* 0093e559 ADD ESP,0x4 */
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
    c->eip = 0x93e55cu; recomp_jump(c, 0x93e5e9u); return;  /* 0093e55c JMP 0x93e5e9 */
}
__attribute__((noinline)) void fn_0093e5e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093e5e9 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0093e5ec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093e5ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0093e5ee MOV AL,BL */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093e5f0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093e5f7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093e5f8 MOV ESP,EBP */
    {   /* 0093e5fa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093e5fb RET 0x8 */
}
__attribute__((noinline)) void fn_0093e600(X86 *RECOMP_CTX c) {
    {   /* 0093e600 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0093e601 MOV EBP,ESP */
    {   /* 0093e603 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e605 PUSH 0x996ad8 */
        uint32_t v_ = 0x996ad8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093e60a MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093e610 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093e611 MOV dword ptr FS:[0x0],ESP */
    {   /* 0093e618 SUB ESP,0x70 */
        uint32_t a_ = c->r[4], b_ = 0x70u;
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
    {   /* 0093e61b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x8u));  /* 0093e61c MOV EBX,dword ptr [EBP + 0x8] */
    {   /* 0093e61f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093e621 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e622 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffff0u), (uint32_t)(c->r[4]));  /* 0093e623 MOV dword ptr [EBP + -0x10],ESP */
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[1]));  /* 0093e626 MOV dword ptr [EBP + -0x18],ECX */
    wr8((c->r[5] + 0xffffffefu), (uint8_t)(0x0u));  /* 0093e629 MOV byte ptr [EBP + -0x11],0x0 */
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0093e62d MOV dword ptr [EBP + -0x4],0x0 */
    if (c->eflags_zf) { c->eip = 0x93e634u; recomp_jump(c, 0x93e69cu); return; }  /* 0093e634 JE 0x93e69c */
    c->eip = 0x93e634u; recomp_jump(c, 0x93e636u); return;
}
__attribute__((noinline)) void fn_0093e636(X86 *RECOMP_CTX c) {
    {   /* 0093e636 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e638 PUSH 0x2800 */
        uint32_t v_ = 0x2800u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e63d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e63f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e640 CALL 0x431650 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e645u);
        recomp_call(c, 0x431650u);
    }
    c->eip = 0x93e640u; recomp_jump(c, 0x93e645u); return;
}
__attribute__((noinline)) void fn_0093e645(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0093e645 MOV EDI,EAX */
    {   /* 0093e647 ADD ESP,0x10 */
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
    {   /* 0093e64a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93e64cu; recomp_jump(c, 0x93e759u); return; }  /* 0093e64c JE 0x93e759 */
    c->eip = 0x93e64cu; recomp_jump(c, 0x93e652u); return;
}
__attribute__((noinline)) void fn_0093e652(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0093e652 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0093e654 MOV ECX,EDI */
    {   /* 0093e656 CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x93e659u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93e656u; recomp_jump(c, 0x93e659u); return;
}
__attribute__((noinline)) void fn_0093e659(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0093e659 MOV ESI,EAX */
    {   /* 0093e65b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93e65du; recomp_jump(c, 0x93e708u); return; }  /* 0093e65d JLE 0x93e708 */
    c->eip = 0x93e65du; recomp_jump(c, 0x93e663u); return;
}
__attribute__((noinline)) void fn_0093e663(X86 *RECOMP_CTX c) {
    {   /* 0093e663 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e664 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e669u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93e664u; recomp_jump(c, 0x93e669u); return;
}
__attribute__((noinline)) void fn_0093e669(X86 *RECOMP_CTX c) {
    {   /* 0093e669 ADD ESP,0x4 */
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
    c->r[3] = c->r[0];  /* 0093e66c MOV EBX,EAX */
    {   /* 0093e66e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e66f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093e670 MOV ECX,EDI */
    {   /* 0093e672 CALL 0x42b010 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e677u);
        recomp_call(c, 0x42b010u);
    }
    c->eip = 0x93e672u; recomp_jump(c, 0x93e677u); return;
}
__attribute__((noinline)) void fn_0093e677(X86 *RECOMP_CTX c) {
    {   /* 0093e677 CMP EAX,ESI */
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
    wr32((c->r[5] + 0xffffffe4u), (uint32_t)(c->r[0]));  /* 0093e679 MOV dword ptr [EBP + -0x1c],EAX */
    if (!c->eflags_zf) { c->eip = 0x93e67cu; recomp_jump(c, 0x93e6b2u); return; }  /* 0093e67c JNE 0x93e6b2 */
    c->eip = 0x93e67cu; recomp_jump(c, 0x93e67eu); return;
}
__attribute__((noinline)) void fn_0093e67e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xffffffe8u));  /* 0093e67e MOV ECX,dword ptr [EBP + -0x18] */
    {   /* 0093e681 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e682 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e683 CALL 0x93e2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e688u);
        recomp_call(c, 0x93e2a0u);
    }
    c->eip = 0x93e683u; recomp_jump(c, 0x93e688u); return;
}
__attribute__((noinline)) void fn_0093e688(X86 *RECOMP_CTX c) {
    {   /* 0093e688 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0xffffffefu), (uint8_t)((uint8_t)c->r[0]));  /* 0093e689 MOV byte ptr [EBP + -0x11],AL */
    {   /* 0093e68c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e691u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93e68cu; recomp_jump(c, 0x93e691u); return;
}
__attribute__((noinline)) void fn_0093e691(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0093e691 MOV EDX,dword ptr [EDI] */
    {   /* 0093e693 ADD ESP,0x4 */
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
    {   /* 0093e696 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0093e698 MOV ECX,EDI */
    {   /* 0093e69a CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x93e69cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x93e69au; recomp_jump(c, 0x93e69cu); return;
}
__attribute__((noinline)) void fn_0093e69c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0093e69c MOV ECX,dword ptr [EBP + -0xc] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0xffffffefu))) & 0xffu);  /* 0093e69f MOV AL,byte ptr [EBP + -0x11] */
    {   /* 0093e6a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093e6a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093e6a4 MOV dword ptr FS:[0x0],ECX */
    {   /* 0093e6ab POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0093e6ac MOV ESP,EBP */
    {   /* 0093e6ae POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093e6af RET 0x4 */
}
__attribute__((noinline)) void fn_0093e6b2(X86 *RECOMP_CTX c) {
    {   /* 0093e6b2 CALL 0x96315b */
        c->r[4] -= 4; wr32(c->r[4], 0x93e6b7u);
        recomp_call(c, 0x96315bu);
    }
    c->eip = 0x93e6b2u; recomp_jump(c, 0x93e6b7u); return;
}
__attribute__((noinline)) void fn_0093e6b7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0093e6b7 MOV EAX,dword ptr [EAX] */
    {   /* 0093e6b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e6ba CALL 0x964e1e */
        c->r[4] -= 4; wr32(c->r[4], 0x93e6bfu);
        recomp_call(c, 0x964e1eu);
    }
    c->eip = 0x93e6bau; recomp_jump(c, 0x93e6bfu); return;
}
__attribute__((noinline)) void fn_0093e6bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 0093e6bf MOV ECX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32((c->r[5] + 0xffffffe4u));  /* 0093e6c2 MOV EDX,dword ptr [EBP + -0x1c] */
    {   /* 0093e6c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e6c6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e6c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e6c8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e6c9 PUSH 0xa6019c */
        uint32_t v_ = 0xa6019cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[5] + 0xffffffa0u);  /* 0093e6ce LEA ESI,dword ptr [EBP + -0x60] */
    {   /* 0093e6d1 CALL 0x9525f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e6d6u);
        recomp_call(c, 0x9525f0u);
    }
    c->eip = 0x93e6d1u; recomp_jump(c, 0x93e6d6u); return;
}
__attribute__((noinline)) void fn_0093e6d6(X86 *RECOMP_CTX c) {
    {   /* 0093e6d6 ADD ESP,0x18 */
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
    {   /* 0093e6d9 CMP dword ptr [EAX + 0x18],0x10 */
        uint32_t ad_ = (c->r[0] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x1u));  /* 0093e6dd MOV byte ptr [EBP + -0x4],0x1 */
    if (c->eflags_cf) { c->eip = 0x93e6e1u; recomp_jump(c, 0x93e6e8u); return; }  /* 0093e6e1 JB 0x93e6e8 */
    c->eip = 0x93e6e1u; recomp_jump(c, 0x93e6e3u); return;
}
__attribute__((noinline)) void fn_0093e6e3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0093e6e3 MOV EAX,dword ptr [EAX + 0x4] */
    c->eip = 0x93e6e6u; recomp_jump(c, 0x93e6ebu); return;  /* 0093e6e6 JMP 0x93e6eb */
}
__attribute__((noinline)) void fn_0093e6e8(X86 *RECOMP_CTX c) {
    {   /* 0093e6e8 ADD EAX,0x4 */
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
    c->eip = 0x93e6e8u; recomp_jump(c, 0x93e6ebu); return;
}
__attribute__((noinline)) void fn_0093e6eb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0xffffffe8u);  /* 0093e6eb LEA ECX,dword ptr [EBP + -0x18] */
    {   /* 0093e6ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffd4u);  /* 0093e6ef LEA ECX,dword ptr [EBP + -0x2c] */
    wr32((c->r[5] + 0xffffffe8u), (uint32_t)(c->r[0]));  /* 0093e6f2 MOV dword ptr [EBP + -0x18],EAX */
    {   /* 0093e6f5 CALL 0x9624a8 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e6fau);
        recomp_call(c, 0x9624a8u);
    }
    c->eip = 0x93e6f5u; recomp_jump(c, 0x93e6fau); return;
}
__attribute__((noinline)) void fn_0093e6fa(X86 *RECOMP_CTX c) {
    {   /* 0093e6fa PUSH 0xa9d1b4 */
        uint32_t v_ = 0xa9d1b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[5] + 0xffffffd4u);  /* 0093e6ff LEA EDX,dword ptr [EBP + -0x2c] */
    {   /* 0093e702 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e703 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x93e708u);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x93e703u; recomp_jump(c, 0x93e708u); return;
}
__attribute__((noinline)) void fn_0093e708(X86 *RECOMP_CTX c) {
    {   /* 0093e708 CALL 0x96315b */
        c->r[4] -= 4; wr32(c->r[4], 0x93e70du);
        recomp_call(c, 0x96315bu);
    }
    c->eip = 0x93e708u; recomp_jump(c, 0x93e70du); return;
}
__attribute__((noinline)) void fn_0093e70d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0093e70d MOV EAX,dword ptr [EAX] */
    {   /* 0093e70f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e710 CALL 0x964e1e */
        c->r[4] -= 4; wr32(c->r[4], 0x93e715u);
        recomp_call(c, 0x964e1eu);
    }
    c->eip = 0x93e710u; recomp_jump(c, 0x93e715u); return;
}
__attribute__((noinline)) void fn_0093e715(X86 *RECOMP_CTX c) {
    {   /* 0093e715 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e716 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e717 PUSH 0xa6017c */
        uint32_t v_ = 0xa6017cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[5] + 0xffffffa0u);  /* 0093e71c LEA ESI,dword ptr [EBP + -0x60] */
    {   /* 0093e71f CALL 0x9525f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e724u);
        recomp_call(c, 0x9525f0u);
    }
    c->eip = 0x93e71fu; recomp_jump(c, 0x93e724u); return;
}
__attribute__((noinline)) void fn_0093e724(X86 *RECOMP_CTX c) {
    {   /* 0093e724 ADD ESP,0x10 */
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
    {   /* 0093e727 CMP dword ptr [EAX + 0x18],0x10 */
        uint32_t ad_ = (c->r[0] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x2u));  /* 0093e72b MOV byte ptr [EBP + -0x4],0x2 */
    if (c->eflags_cf) { c->eip = 0x93e72fu; recomp_jump(c, 0x93e739u); return; }  /* 0093e72f JB 0x93e739 */
    c->eip = 0x93e72fu; recomp_jump(c, 0x93e731u); return;
}
__attribute__((noinline)) void fn_0093e731(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0093e731 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[1]));  /* 0093e734 MOV dword ptr [EBP + 0x8],ECX */
    c->eip = 0x93e737u; recomp_jump(c, 0x93e73fu); return;  /* 0093e737 JMP 0x93e73f */
}
__attribute__((noinline)) void fn_0093e739(X86 *RECOMP_CTX c) {
    {   /* 0093e739 ADD EAX,0x4 */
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
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 0093e73c MOV dword ptr [EBP + 0x8],EAX */
    c->eip = 0x93e73cu; recomp_jump(c, 0x93e73fu); return;
}
__attribute__((noinline)) void fn_0093e73f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x8u);  /* 0093e73f LEA EDX,dword ptr [EBP + 0x8] */
    {   /* 0093e742 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffc8u);  /* 0093e743 LEA ECX,dword ptr [EBP + -0x38] */
    {   /* 0093e746 CALL 0x9624a8 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e74bu);
        recomp_call(c, 0x9624a8u);
    }
    c->eip = 0x93e746u; recomp_jump(c, 0x93e74bu); return;
}
__attribute__((noinline)) void fn_0093e74b(X86 *RECOMP_CTX c) {
    {   /* 0093e74b PUSH 0xa9d1b4 */
        uint32_t v_ = 0xa9d1b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[5] + 0xffffffc8u);  /* 0093e750 LEA EAX,dword ptr [EBP + -0x38] */
    {   /* 0093e753 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e754 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x93e759u);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x93e754u; recomp_jump(c, 0x93e759u); return;
}
__attribute__((noinline)) void fn_0093e759(X86 *RECOMP_CTX c) {
    {   /* 0093e759 CALL 0x96315b */
        c->r[4] -= 4; wr32(c->r[4], 0x93e75eu);
        recomp_call(c, 0x96315bu);
    }
    c->eip = 0x93e759u; recomp_jump(c, 0x93e75eu); return;
}
__attribute__((noinline)) void fn_0093e75e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0093e75e MOV ECX,dword ptr [EAX] */
    {   /* 0093e760 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e761 CALL 0x964e1e */
        c->r[4] -= 4; wr32(c->r[4], 0x93e766u);
        recomp_call(c, 0x964e1eu);
    }
    c->eip = 0x93e761u; recomp_jump(c, 0x93e766u); return;
}
__attribute__((noinline)) void fn_0093e766(X86 *RECOMP_CTX c) {
    {   /* 0093e766 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e767 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e768 PUSH 0xa6015c */
        uint32_t v_ = 0xa6015cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[5] + 0xffffffa0u);  /* 0093e76d LEA ESI,dword ptr [EBP + -0x60] */
    {   /* 0093e770 CALL 0x9525f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e775u);
        recomp_call(c, 0x9525f0u);
    }
    c->eip = 0x93e770u; recomp_jump(c, 0x93e775u); return;
}
__attribute__((noinline)) void fn_0093e775(X86 *RECOMP_CTX c) {
    {   /* 0093e775 ADD ESP,0x10 */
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
    {   /* 0093e778 CMP dword ptr [EAX + 0x18],0x10 */
        uint32_t ad_ = (c->r[0] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[5] + 0xfffffffcu), (uint8_t)(0x3u));  /* 0093e77c MOV byte ptr [EBP + -0x4],0x3 */
    if (c->eflags_cf) { c->eip = 0x93e780u; recomp_jump(c, 0x93e78au); return; }  /* 0093e780 JB 0x93e78a */
    c->eip = 0x93e780u; recomp_jump(c, 0x93e782u); return;
}
__attribute__((noinline)) void fn_0093e782(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0093e782 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[2]));  /* 0093e785 MOV dword ptr [EBP + 0x8],EDX */
    c->eip = 0x93e788u; recomp_jump(c, 0x93e790u); return;  /* 0093e788 JMP 0x93e790 */
}
__attribute__((noinline)) void fn_0093e78a(X86 *RECOMP_CTX c) {
    {   /* 0093e78a ADD EAX,0x4 */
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
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[0]));  /* 0093e78d MOV dword ptr [EBP + 0x8],EAX */
    c->eip = 0x93e78du; recomp_jump(c, 0x93e790u); return;
}
__attribute__((noinline)) void fn_0093e790(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x8u);  /* 0093e790 LEA EAX,dword ptr [EBP + 0x8] */
    {   /* 0093e793 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffbcu);  /* 0093e794 LEA ECX,dword ptr [EBP + -0x44] */
    {   /* 0093e797 CALL 0x9624a8 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e79cu);
        recomp_call(c, 0x9624a8u);
    }
    c->eip = 0x93e797u; recomp_jump(c, 0x93e79cu); return;
}
__attribute__((noinline)) void fn_0093e79c(X86 *RECOMP_CTX c) {
    {   /* 0093e79c PUSH 0xa9d1b4 */
        uint32_t v_ = 0xa9d1b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0xffffffbcu);  /* 0093e7a1 LEA ECX,dword ptr [EBP + -0x44] */
    {   /* 0093e7a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e7a5 CALL 0x96245d */
        c->r[4] -= 4; wr32(c->r[4], 0x93e7aau);
        recomp_call(c, 0x96245du);
    }
    c->eip = 0x93e7a5u; recomp_jump(c, 0x93e7aau); return;
}
__attribute__((noinline)) void fn_0093e830(X86 *RECOMP_CTX c) {
    {   /* 0093e830 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e831 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093e832 MOV ESI,ECX */
    {   /* 0093e834 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0093e836 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0093e83a CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e83fu);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x93e83au; recomp_jump(c, 0x93e83fu); return;
}
__attribute__((noinline)) void fn_0093e83f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0093e83f MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0093e842 CMP EAX,-0x1 */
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
    if (!c->eflags_cf) { c->eip = 0x93e845u; recomp_jump(c, 0x93e84bu); return; }  /* 0093e845 JAE 0x93e84b */
    c->eip = 0x93e845u; recomp_jump(c, 0x93e847u); return;
}
__attribute__((noinline)) void fn_0093e847(X86 *RECOMP_CTX c) {
    {   /* 0093e847 INC EAX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0093e848 MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x93e848u; recomp_jump(c, 0x93e84bu); return;
}
__attribute__((noinline)) void fn_0093e84b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x4u);  /* 0093e84b LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0093e84f CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e854u);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x93e84fu; recomp_jump(c, 0x93e854u); return;
}
__attribute__((noinline)) void fn_0093e854(X86 *RECOMP_CTX c) {
    {   /* 0093e854 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093e855 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093e856 RET */
}
__attribute__((noinline)) void fn_0093e860(X86 *RECOMP_CTX c) {
    {   /* 0093e860 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e861 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093e862 MOV ESI,ECX */
    {   /* 0093e864 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 0093e866 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 0093e86a CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e86fu);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x93e86au; recomp_jump(c, 0x93e86fu); return;
}
__attribute__((noinline)) void fn_0093e86f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0093e86f MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0093e872 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x93e874u; recomp_jump(c, 0x93e87fu); return; }  /* 0093e874 JBE 0x93e87f */
    c->eip = 0x93e874u; recomp_jump(c, 0x93e876u); return;
}
__attribute__((noinline)) void fn_0093e876(X86 *RECOMP_CTX c) {
    {   /* 0093e876 CMP EAX,-0x1 */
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
    if (!c->eflags_cf) { c->eip = 0x93e879u; recomp_jump(c, 0x93e87fu); return; }  /* 0093e879 JAE 0x93e87f */
    c->eip = 0x93e879u; recomp_jump(c, 0x93e87bu); return;
}
__attribute__((noinline)) void fn_0093e87b(X86 *RECOMP_CTX c) {
    {   /* 0093e87b DEC EAX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0093e87c MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x93e87cu; recomp_jump(c, 0x93e87fu); return;
}
__attribute__((noinline)) void fn_0093e87f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0093e87f MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0093e882 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093e884 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0093e886 SETNE AL */
    c->r[1] = (c->r[4] + 0x4u);  /* 0093e889 LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 0093e88d DEC EAX */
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
    {   /* 0093e88e AND ESI,EAX */
        uint32_t r_ = (c->r[6] & c->r[0]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093e890 CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e895u);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x93e890u; recomp_jump(c, 0x93e895u); return;
}
__attribute__((noinline)) void fn_0093e895(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0093e895 MOV EAX,ESI */
    {   /* 0093e897 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093e898 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093e899 RET */
}
__attribute__((noinline)) void fn_0093e8c0(X86 *RECOMP_CTX c) {
    {   /* 0093e8c0 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093e8c5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093e8c6 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa601c4u));  /* 0093e8c8 MOV dword ptr [ESI],0xa601c4 */
    if (c->eflags_zf) { c->eip = 0x93e8ceu; recomp_jump(c, 0x93e8d9u); return; }  /* 0093e8ce JE 0x93e8d9 */
    c->eip = 0x93e8ceu; recomp_jump(c, 0x93e8d0u); return;
}
__attribute__((noinline)) void fn_0093e8d0(X86 *RECOMP_CTX c) {
    {   /* 0093e8d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e8d1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e8d6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93e8d1u; recomp_jump(c, 0x93e8d6u); return;
}
__attribute__((noinline)) void fn_0093e8d6(X86 *RECOMP_CTX c) {
    {   /* 0093e8d6 ADD ESP,0x4 */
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
    c->eip = 0x93e8d6u; recomp_jump(c, 0x93e8d9u); return;
}
__attribute__((noinline)) void fn_0093e8d9(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0093e8d9 MOV EAX,ESI */
    {   /* 0093e8db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093e8dc RET 0x4 */
}
__attribute__((noinline)) void fn_0093e8e0(X86 *RECOMP_CTX c) {
    {   /* 0093e8e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 0093e8e1 MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 0093e8e4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[0]);  /* 0093e8e5 MOV ESI,dword ptr [EAX] */
    {   /* 0093e8e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0093e8e8 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0093e8ec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0093e8ee LEA ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0093e8f2 MOV dword ptr [ESP + 0xc],0x0 */
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 0093e8fa MOV dword ptr [EDI],ESI */
    {   /* 0093e8fc CALL 0x95f516 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e901u);
        recomp_call(c, 0x95f516u);
    }
    c->eip = 0x93e8fcu; recomp_jump(c, 0x93e901u); return;
}
__attribute__((noinline)) void fn_0093e901(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0093e901 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0093e904 CMP EAX,-0x1 */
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
    if (!c->eflags_cf) { c->eip = 0x93e907u; recomp_jump(c, 0x93e90du); return; }  /* 0093e907 JAE 0x93e90d */
    c->eip = 0x93e907u; recomp_jump(c, 0x93e909u); return;
}
__attribute__((noinline)) void fn_0093e909(X86 *RECOMP_CTX c) {
    {   /* 0093e909 INC EAX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0093e90a MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x93e90au; recomp_jump(c, 0x93e90du); return;
}
__attribute__((noinline)) void fn_0093e90d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0093e90d LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0093e911 CALL 0x95f539 */
        c->r[4] -= 4; wr32(c->r[4], 0x93e916u);
        recomp_call(c, 0x95f539u);
    }
    c->eip = 0x93e911u; recomp_jump(c, 0x93e916u); return;
}
__attribute__((noinline)) void fn_0093e916(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0093e916 MOV EAX,EDI */
    {   /* 0093e918 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093e919 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093e91a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093e91b RET 0x4 */
}
__attribute__((noinline)) void fn_0093e920(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0093e920 MOV EAX,ECX */
    {   /* 0093e922 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0093e924 MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0093e927 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0093e92a MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0093e92d MOV dword ptr [EAX + 0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0093e930 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x14u), (uint32_t)(0x3u));  /* 0093e932 MOV dword ptr [EAX + 0x14],0x3 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093e939 RET */
}
__attribute__((noinline)) void fn_0093e940(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0093e940 MOV EAX,ECX */
    {   /* 0093e942 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0093e944 MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0093e947 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0093e94a MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0093e94d MOV dword ptr [EAX + 0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0093e950 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0093e952 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0093e956 CMP ECX,0x5 */
        uint32_t a_ = c->r[1], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93e959u; recomp_jump(c, 0x93e960u); return; }  /* 0093e959 JLE 0x93e960 */
    c->eip = 0x93e959u; recomp_jump(c, 0x93e95bu); return;
}
__attribute__((noinline)) void fn_0093e95b(X86 *RECOMP_CTX c) {
    c->r[1] = 0x5u;  /* 0093e95b MOV ECX,0x5 */
    c->eip = 0x93e95bu; recomp_jump(c, 0x93e960u); return;
}
__attribute__((noinline)) void fn_0093e960(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 0093e960 MOV dword ptr [EAX + 0x14],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093e963 RET 0x4 */
}
__attribute__((noinline)) void fn_0093e970(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0093e970 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[1];  /* 0093e974 MOV EAX,ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0093e976 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0093e97a MOV dword ptr [EAX],ECX */
    {   /* 0093e97c XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0093e97e MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0093e981 MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0093e984 MOV dword ptr [EAX + 0xc],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0093e987 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0x14u), (uint32_t)(0x2u));  /* 0093e98a MOV dword ptr [EAX + 0x14],0x2 */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093e991 RET 0x8 */
}
__attribute__((noinline)) void fn_0093e9a0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0093e9a0 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = c->r[1];  /* 0093e9a4 MOV EAX,ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0093e9a6 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0093e9aa MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0093e9ac MOV ECX,dword ptr [ESP + 0xc] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0093e9b0 MOV dword ptr [EAX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0093e9b3 MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0093e9b7 MOV dword ptr [EAX + 0x8],ECX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0093e9ba MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 0093e9be MOV dword ptr [EAX + 0xc],EDX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0093e9c1 MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0x14u), (uint32_t)(0x5u));  /* 0093e9c4 MOV dword ptr [EAX + 0x14],0x5 */
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0093e9cb RET 0x14 */
}
__attribute__((noinline)) void fn_0093e9d0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0093e9d0 FLD float ptr [0xa60f94] */
    {   /* 0093e9d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093e9d7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[1] + 0x14u));  /* 0093e9d8 MOV EDI,dword ptr [ECX + 0x14] */
    {   /* 0093e9db XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093e9dd CMP EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x93e9e0u; recomp_jump(c, 0x93ea25u); return; }  /* 0093e9e0 JL 0x93ea25 */
    c->eip = 0x93e9e0u; recomp_jump(c, 0x93e9e2u); return;
}
__attribute__((noinline)) void fn_0093e9e2(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0xfffffffcu);  /* 0093e9e2 LEA EDX,dword ptr [EDI + -0x4] */
    c->r[2] = shr32_f(c, c->r[2], 0x2u);  /* 0093e9e5 SHR EDX,0x2 */
    {   /* 0093e9e8 INC EDX */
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
    c->r[0] = (c->r[1] + 0x8u);  /* 0093e9e9 LEA EAX,dword ptr [ECX + 0x8] */
    c->r[6] = c->r[2] * 4u;  /* 0093e9ec LEA ESI,dword ptr [EDX*0x4] */
    c->eip = 0x93e9ecu; recomp_jump(c, 0x93e9f3u); return;
}
__attribute__((noinline)) void fn_0093e9f3(X86 *RECOMP_CTX c) {
L_0093e9f3: ;
    fpush(c, (double)rdf32((c->r[0] + 0xfffffff8u)));  /* 0093e9f3 FLD float ptr [EAX + -0x8] */
    {   /* 0093e9f6 ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 0093e9f9 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32((c->r[0] + 0xffffffecu)));  /* 0093e9fa FLD float ptr [EAX + -0x14] */
    fpush(c, (double)rdf32((c->r[0] + 0xfffffff0u)));  /* 0093e9fd FLD float ptr [EAX + -0x10] */
    fpush(c, (double)rdf32((c->r[0] + 0xfffffff4u)));  /* 0093ea00 FLD float ptr [EAX + -0xc] */
    fpush_st(c, 3);  /* 0093ea03 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0093ea05 FMUL ST4 */
    {   /* 0093ea07 FADDP ST5 */
        fset(c, 5, fx87(c, ST(c, 5) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 2);  /* 0093ea09 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0093ea0b FMUL ST3 */
    {   /* 0093ea0d FADDP ST5 */
        fset(c, 5, fx87(c, ST(c, 5) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 1);  /* 0093ea0f FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0093ea11 FMUL ST2 */
    {   /* 0093ea13 FADDP ST5 */
        fset(c, 5, fx87(c, ST(c, 5) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 0093ea15 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0093ea17 FMUL ST1 */
    {   /* 0093ea19 FADDP ST5 */
        fset(c, 5, fx87(c, ST(c, 5) + ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0093ea1b FSTP ST0 */
    fdrop(c);  /* 0093ea1d FSTP ST0 */
    fdrop(c);  /* 0093ea1f FSTP ST0 */
    fdrop(c);  /* 0093ea21 FSTP ST0 */
    if (!c->eflags_zf) { recomp_jump(c, 0x0093e9f3u); }  /* 0093ea23 JNE 0x93e9f3 */
    c->eip = 0x93ea23u; recomp_jump(c, 0x93ea25u); return;
}
__attribute__((noinline)) void fn_0093ea25(X86 *RECOMP_CTX c) {
    {   /* 0093ea25 CMP ESI,EDI */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93ea27u; recomp_jump(c, 0x93ea40u); return; }  /* 0093ea27 JGE 0x93ea40 */
    c->eip = 0x93ea27u; recomp_jump(c, 0x93ea29u); return;
}
__attribute__((noinline)) void fn_0093ea29(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0093ea29 LEA ESP,dword ptr [ESP] */
    c->eip = 0x93ea29u; recomp_jump(c, 0x93ea30u); return;
}
__attribute__((noinline)) void fn_0093ea30(X86 *RECOMP_CTX c) {
L_0093ea30: ;
    fpush(c, (double)rdf32((c->r[1] + c->r[6] * 4u)));  /* 0093ea30 FLD float ptr [ECX + ESI*0x4] */
    {   /* 0093ea33 INC ESI */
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
    {   /* 0093ea34 CMP ESI,EDI */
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
    fpush_st(c, 0);  /* 0093ea36 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0093ea38 FMUL ST1 */
    {   /* 0093ea3a FADDP ST2 */
        fset(c, 2, fx87(c, ST(c, 2) + ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0093ea3c FSTP ST0 */
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0093ea30u); }  /* 0093ea3e JL 0x93ea30 */
    c->eip = 0x93ea3eu; recomp_jump(c, 0x93ea40u); return;
}
__attribute__((noinline)) void fn_0093ea40(X86 *RECOMP_CTX c) {
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0093ea40 FSQRT */
    {   /* 0093ea42 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093ea43 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093ea44 RET */
}
__attribute__((noinline)) void fn_0093ea50(X86 *RECOMP_CTX c) {
    {   /* 0093ea50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ea51 CALL 0x93e9d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ea56u);
        recomp_call(c, 0x93e9d0u);
    }
    c->eip = 0x93ea51u; recomp_jump(c, 0x93ea56u); return;
}
__attribute__((noinline)) void fn_0093ea56(X86 *RECOMP_CTX c) {
    {   /* 0093ea56 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 0093ea59 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32(c->r[4]));  /* 0093ea5f FLD float ptr [ESP] */
    {   /* 0093ea62 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093ea64 FNSTSW AX */
    {   /* 0093ea66 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x93ea69u; recomp_jump(c, 0x93ea94u); return; }  /* 0093ea69 JNP 0x93ea94 */
    c->eip = 0x93ea69u; recomp_jump(c, 0x93ea6bu); return;
}
__attribute__((noinline)) void fn_0093ea6b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0093ea6b MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0093ea6e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093ea70 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93ea72u; recomp_jump(c, 0x93ea94u); return; }  /* 0093ea72 JLE 0x93ea94 */
    c->eip = 0x93ea72u; recomp_jump(c, 0x93ea74u); return;
}
__attribute__((noinline)) void fn_0093ea74(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0093ea74 FLD float ptr [0x9eb4e0] */
    {   /* 0093ea7a FDIV float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    c->r[1] = c->r[1];  /* 0093ea7d LEA ECX,dword ptr [ECX] */
    c->eip = 0x93ea7du; recomp_jump(c, 0x93ea80u); return;
}
__attribute__((noinline)) void fn_0093ea80(X86 *RECOMP_CTX c) {
L_0093ea80: ;
    fpush_st(c, 0);  /* 0093ea80 FLD ST0 */
    {   /* 0093ea82 INC EAX */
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
    {   /* 0093ea83 FMUL float ptr [ECX + EAX*0x4 + -0x4] */
        double v_ = (double)rdf32((c->r[1] + c->r[0] * 4u + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093ea87 FSTP float ptr [ECX + EAX*0x4 + -0x4] */
        wrf32((c->r[1] + c->r[0] * 4u + 0xfffffffcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0093ea8b MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0093ea8e CMP EAX,EDX */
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
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0093ea80u); }  /* 0093ea90 JL 0x93ea80 */
    c->eip = 0x93ea90u; recomp_jump(c, 0x93ea92u); return;
}
__attribute__((noinline)) void fn_0093ea92(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0093ea92 FSTP ST0 */
    c->eip = 0x93ea92u; recomp_jump(c, 0x93ea94u); return;
}
__attribute__((noinline)) void fn_0093ea94(X86 *RECOMP_CTX c) {
    {   /* 0093ea94 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093ea95 RET */
}
__attribute__((noinline)) void fn_0093eaa0(X86 *RECOMP_CTX c) {
    {   /* 0093eaa0 SUB ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0093eaa3 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0093eaa6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093eaa7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093eaa8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 0093eaa9 MOV EDI,dword ptr [ESP + 0x38] */
    c->r[0] = rd32((c->r[7] + 0x14u));  /* 0093eaad MOV EAX,dword ptr [EDI + 0x14] */
    {   /* 0093eab0 CMP EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 0093eab2 MOV dword ptr [ESP + 0xc],EDX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93eab6u; recomp_jump(c, 0x93eabau); return; }  /* 0093eab6 JGE 0x93eaba */
    c->eip = 0x93eab6u; recomp_jump(c, 0x93eab8u); return;
}
__attribute__((noinline)) void fn_0093eab8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 0093eab8 MOV EAX,EDX */
    c->eip = 0x93eab8u; recomp_jump(c, 0x93eabau); return;
}
__attribute__((noinline)) void fn_0093eaba(X86 *RECOMP_CTX c) {
    {   /* 0093eaba CMP EAX,0x5 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0093eabd MOV dword ptr [ESP + 0x28],0x0 */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0093eac5 MOV dword ptr [ESP + 0x24],0x0 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0093eacd MOV dword ptr [ESP + 0x20],0x0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0093ead5 MOV dword ptr [ESP + 0x1c],0x0 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0093eadd MOV dword ptr [ESP + 0x18],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93eae5u; recomp_jump(c, 0x93eaecu); return; }  /* 0093eae5 JLE 0x93eaec */
    c->eip = 0x93eae5u; recomp_jump(c, 0x93eae7u); return;
}
__attribute__((noinline)) void fn_0093eae7(X86 *RECOMP_CTX c) {
    c->r[0] = 0x5u;  /* 0093eae7 MOV EAX,0x5 */
    c->eip = 0x93eae7u; recomp_jump(c, 0x93eaecu); return;
}
__attribute__((noinline)) void fn_0093eaec(X86 *RECOMP_CTX c) {
    {   /* 0093eaec XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093eaee CMP EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0093eaf1 MOV dword ptr [ESP + 0x2c],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x93eaf5u; recomp_jump(c, 0x93eb6eu); return; }  /* 0093eaf5 JL 0x93eb6e */
    c->eip = 0x93eaf5u; recomp_jump(c, 0x93eaf7u); return;
}
__attribute__((noinline)) void fn_0093eaf7(X86 *RECOMP_CTX c) {
    {   /* 0093eaf7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[4] + 0x20u);  /* 0093eaf8 LEA EBP,dword ptr [ESP + 0x20] */
    {   /* 0093eafc SUB EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0093eafe MOV dword ptr [ESP + 0x14],EBP */
    c->r[3] = (c->r[4] + 0x1cu);  /* 0093eb02 LEA EBX,dword ptr [ESP + 0x1c] */
    c->r[2] = (c->r[7] + 0xcu);  /* 0093eb06 LEA EDX,dword ptr [EDI + 0xc] */
    c->r[5] = (c->r[4] + 0x24u);  /* 0093eb09 LEA EBP,dword ptr [ESP + 0x24] */
    {   /* 0093eb0d SUB EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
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
    {   /* 0093eb0f SUB EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093eb11 SUB EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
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
    c->r[0] = (c->r[1] + 0x4u);  /* 0093eb13 LEA EAX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 0093eb16 MOV dword ptr [ESP + 0x18],EBP */
    c->r[3] = c->r[3];  /* 0093eb1a LEA EBX,dword ptr [EBX] */
    c->eip = 0x93eb1au; recomp_jump(c, 0x93eb20u); return;
}
__attribute__((noinline)) void fn_0093eb20(X86 *RECOMP_CTX c) {
L_0093eb20: ;
    fpush(c, (double)rdf32((c->r[0] + 0xfffffffcu)));  /* 0093eb20 FLD float ptr [EAX + -0x4] */
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0093eb23 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 0093eb27 FADD float ptr [EDX + -0xc] */
        double v_ = (double)rdf32((c->r[2] + 0xfffffff4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093eb2a ADD ESI,0x4 */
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
    {   /* 0093eb2d ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 0093eb30 ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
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
    {   /* 0093eb33 FSTP float ptr [ESP + ESI*0x4 + 0xc] */
        wrf32((c->r[4] + c->r[6] * 4u + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[7] + c->r[0] + 0xfffffff0u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xfffffff0u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0093eb3e FSTP float ptr [EBX + EAX*0x1 + -0x10] */
        wrf32((c->r[3] + c->r[0] + 0xfffffff0u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0xfffffff4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0xffffffecu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0093eb48 FSTP float ptr [EAX + EBP*0x1 + -0x10] */
        wrf32((c->r[0] + c->r[5] + 0xfffffff0u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0093eb4c MOV EBP,dword ptr [ESP + 0x18] */
    { const uint32_t left_ = rd32((c->r[0] + 0xfffffff8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[2] + 0xfffffff0u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0093eb56 FSTP float ptr [EAX + EBP*0x1 + -0x10] */
        wrf32((c->r[0] + c->r[5] + 0xfffffff0u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0093eb5a MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0093eb5e ADD EBP,-0x3 */
        uint32_t a_ = c->r[5], b_ = 0xfffffffdu;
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
    {   /* 0093eb61 CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0093eb20u); }  /* 0093eb63 JL 0x93eb20 */
    c->eip = 0x93eb63u; recomp_jump(c, 0x93eb65u); return;
}
__attribute__((noinline)) void fn_0093eb65(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x3cu));  /* 0093eb65 MOV EDI,dword ptr [ESP + 0x3c] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0093eb69 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0093eb6d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x93eb6du; recomp_jump(c, 0x93eb6eu); return;
}
__attribute__((noinline)) void fn_0093eb6e(X86 *RECOMP_CTX c) {
    {   /* 0093eb6e CMP ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93eb70u; recomp_jump(c, 0x93eb90u); return; }  /* 0093eb70 JGE 0x93eb90 */
    c->eip = 0x93eb70u; recomp_jump(c, 0x93eb72u); return;
}
__attribute__((noinline)) void fn_0093eb72(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[4] + 0x18u);  /* 0093eb72 LEA EBX,dword ptr [ESP + 0x18] */
    {   /* 0093eb76 SUB EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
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
    {   /* 0093eb78 SUB EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[1] + c->r[6] * 4u);  /* 0093eb7a LEA EAX,dword ptr [ECX + ESI*0x4] */
    {   /* 0093eb7d SUB EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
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
    ;  /* 0093eb7f NOP */
    c->eip = 0x93eb7fu; recomp_jump(c, 0x93eb80u); return;
}
__attribute__((noinline)) void fn_0093eb80(X86 *RECOMP_CTX c) {
L_0093eb80: ;
    fpush(c, (double)rdf32((c->r[0] + c->r[7])));  /* 0093eb80 FLD float ptr [EAX + EDI*0x1] */
    {   /* 0093eb83 ADD EAX,0x4 */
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
    {   /* 0093eb86 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093eb87 FADD float ptr [EAX + -0x4] */
        double v_ = (double)rdf32((c->r[0] + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093eb8a FSTP float ptr [EAX + EBX*0x1 + -0x4] */
        wrf32((c->r[0] + c->r[3] + 0xfffffffcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0093eb80u); }  /* 0093eb8e JNE 0x93eb80 */
    c->eip = 0x93eb8eu; recomp_jump(c, 0x93eb90u); return;
}
__attribute__((noinline)) void fn_0093eb90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0093eb90 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0093eb94 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[1] = c->r[0];  /* 0093eb98 MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0093eb9a MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0093eb9c MOV EDX,dword ptr [ESP + 0x1c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0093eba0 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0093eba3 MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0093eba7 MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0093ebaa MOV EDX,dword ptr [ESP + 0x24] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 0093ebae MOV dword ptr [ECX + 0xc],EDX */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0093ebb1 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0093ebb5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[2]));  /* 0093ebb6 MOV dword ptr [ECX + 0x10],EDX */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0093ebb9 MOV EDX,dword ptr [ESP + 0x28] */
    {   /* 0093ebbd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[2]));  /* 0093ebbe MOV dword ptr [ECX + 0x14],EDX */
    {   /* 0093ebc1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0093ebc2 ADD ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093ebc5 RET 0x8 */
}
__attribute__((noinline)) void fn_0093ebd0(X86 *RECOMP_CTX c) {
    {   /* 0093ebd0 SUB ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->r[2] = rd32((c->r[1] + 0x14u));  /* 0093ebd3 MOV EDX,dword ptr [ECX + 0x14] */
    {   /* 0093ebd6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ebd7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ebd8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x38u));  /* 0093ebd9 MOV EDI,dword ptr [ESP + 0x38] */
    c->r[0] = rd32((c->r[7] + 0x14u));  /* 0093ebdd MOV EAX,dword ptr [EDI + 0x14] */
    {   /* 0093ebe0 CMP EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0093ebe2 MOV dword ptr [ESP + 0x14],ECX */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[2]));  /* 0093ebe6 MOV dword ptr [ESP + 0x38],EDX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93ebeau; recomp_jump(c, 0x93ebeeu); return; }  /* 0093ebea JGE 0x93ebee */
    c->eip = 0x93ebeau; recomp_jump(c, 0x93ebecu); return;
}
__attribute__((noinline)) void fn_0093ebec(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[2];  /* 0093ebec MOV EAX,EDX */
    c->eip = 0x93ebecu; recomp_jump(c, 0x93ebeeu); return;
}
__attribute__((noinline)) void fn_0093ebee(X86 *RECOMP_CTX c) {
    {   /* 0093ebee CMP EAX,0x5 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 0093ebf1 MOV dword ptr [ESP + 0x28],0x0 */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0093ebf9 MOV dword ptr [ESP + 0x24],0x0 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0093ec01 MOV dword ptr [ESP + 0x20],0x0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0093ec09 MOV dword ptr [ESP + 0x1c],0x0 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 0093ec11 MOV dword ptr [ESP + 0x18],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93ec19u; recomp_jump(c, 0x93ec20u); return; }  /* 0093ec19 JLE 0x93ec20 */
    c->eip = 0x93ec19u; recomp_jump(c, 0x93ec1bu); return;
}
__attribute__((noinline)) void fn_0093ec1b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x5u;  /* 0093ec1b MOV EAX,0x5 */
    c->eip = 0x93ec1bu; recomp_jump(c, 0x93ec20u); return;
}
__attribute__((noinline)) void fn_0093ec20(X86 *RECOMP_CTX c) {
    {   /* 0093ec20 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093ec22 CMP EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0093ec25 MOV dword ptr [ESP + 0x2c],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x93ec29u; recomp_jump(c, 0x93ec9eu); return; }  /* 0093ec29 JL 0x93ec9e */
    c->eip = 0x93ec29u; recomp_jump(c, 0x93ec2bu); return;
}
__attribute__((noinline)) void fn_0093ec2b(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[1];  /* 0093ec2b MOV EBX,ECX */
    c->r[2] = (c->r[1] + 0xcu);  /* 0093ec2d LEA EDX,dword ptr [ECX + 0xc] */
    c->r[1] = (c->r[4] + 0x1cu);  /* 0093ec30 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0093ec34 SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 0093ec36 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0093ec37 MOV dword ptr [ESP + 0x10],ECX */
    c->r[5] = (c->r[4] + 0x1cu);  /* 0093ec3b LEA EBP,dword ptr [ESP + 0x1c] */
    c->r[1] = (c->r[4] + 0x24u);  /* 0093ec3f LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0093ec43 SUB EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093ec45 SUB EBP,EDI */
        uint32_t a_ = c->r[5], b_ = c->r[7];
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
    {   /* 0093ec47 SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    c->r[0] = (c->r[7] + 0x4u);  /* 0093ec49 LEA EAX,dword ptr [EDI + 0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 0093ec4c MOV dword ptr [ESP + 0x14],ECX */
    c->eip = 0x93ec4cu; recomp_jump(c, 0x93ec50u); return;
}
__attribute__((noinline)) void fn_0093ec50(X86 *RECOMP_CTX c) {
L_0093ec50: ;
    fpush(c, (double)rdf32((c->r[2] + 0xfffffff4u)));  /* 0093ec50 FLD float ptr [EDX + -0xc] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0093ec53 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0093ec57 FSUB float ptr [EAX + -0x4] */
        double v_ = (double)rdf32((c->r[0] + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093ec5a ADD ESI,0x4 */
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
    {   /* 0093ec5d ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 0093ec60 ADD EDX,0x10 */
        uint32_t a_ = c->r[2], b_ = 0x10u;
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
    {   /* 0093ec63 FSTP float ptr [ESP + ESI*0x4 + 0xc] */
        wrf32((c->r[4] + c->r[6] * 4u + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[3] + c->r[0] + 0xfffffff0u)));  /* 0093ec67 FLD float ptr [EBX + EAX*0x1 + -0x10] */
    {   /* 0093ec6b FSUB float ptr [EAX + -0x10] */
        double v_ = (double)rdf32((c->r[0] + 0xfffffff0u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093ec6e FSTP float ptr [EAX + EBP*0x1 + -0x10] */
        wrf32((c->r[0] + c->r[5] + 0xfffffff0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[2] + 0xffffffecu)));  /* 0093ec72 FLD float ptr [EDX + -0x14] */
    {   /* 0093ec75 FSUB float ptr [EAX + -0xc] */
        double v_ = (double)rdf32((c->r[0] + 0xfffffff4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093ec78 FSTP float ptr [ECX + EAX*0x1 + -0x10] */
        wrf32((c->r[1] + c->r[0] + 0xfffffff0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0093ec7c MOV ECX,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[2] + 0xfffffff0u)));  /* 0093ec80 FLD float ptr [EDX + -0x10] */
    {   /* 0093ec83 FSUB float ptr [EAX + -0x8] */
        double v_ = (double)rdf32((c->r[0] + 0xfffffff8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093ec86 FSTP float ptr [ECX + EAX*0x1 + -0x10] */
        wrf32((c->r[1] + c->r[0] + 0xfffffff0u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0093ec8a MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 0093ec8e ADD ECX,-0x3 */
        uint32_t a_ = c->r[1], b_ = 0xfffffffdu;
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
    {   /* 0093ec91 CMP ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0093ec50u); }  /* 0093ec93 JL 0x93ec50 */
    c->eip = 0x93ec93u; recomp_jump(c, 0x93ec95u); return;
}
__attribute__((noinline)) void fn_0093ec95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0093ec95 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 0093ec99 MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 0093ec9d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x93ec9du; recomp_jump(c, 0x93ec9eu); return;
}
__attribute__((noinline)) void fn_0093ec9e(X86 *RECOMP_CTX c) {
    {   /* 0093ec9e CMP ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93eca0u; recomp_jump(c, 0x93ecc0u); return; }  /* 0093eca0 JGE 0x93ecc0 */
    c->eip = 0x93eca0u; recomp_jump(c, 0x93eca2u); return;
}
__attribute__((noinline)) void fn_0093eca2(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[4] + 0x18u);  /* 0093eca2 LEA EBX,dword ptr [ESP + 0x18] */
    {   /* 0093eca6 SUB ECX,EDI */
        uint32_t a_ = c->r[1], b_ = c->r[7];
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
    {   /* 0093eca8 SUB EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[7] + c->r[6] * 4u);  /* 0093ecaa LEA EAX,dword ptr [EDI + ESI*0x4] */
    {   /* 0093ecad SUB EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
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
    ;  /* 0093ecaf NOP */
    c->eip = 0x93ecafu; recomp_jump(c, 0x93ecb0u); return;
}
__attribute__((noinline)) void fn_0093ecb0(X86 *RECOMP_CTX c) {
L_0093ecb0: ;
    fpush(c, (double)rdf32((c->r[0] + c->r[1])));  /* 0093ecb0 FLD float ptr [EAX + ECX*0x1] */
    {   /* 0093ecb3 ADD EAX,0x4 */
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
    {   /* 0093ecb6 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093ecb7 FSUB float ptr [EAX + -0x4] */
        double v_ = (double)rdf32((c->r[0] + 0xfffffffcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093ecba FSTP float ptr [EAX + EBX*0x1 + -0x4] */
        wrf32((c->r[0] + c->r[3] + 0xfffffffcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0093ecb0u); }  /* 0093ecbe JNE 0x93ecb0 */
    c->eip = 0x93ecbeu; recomp_jump(c, 0x93ecc0u); return;
}
__attribute__((noinline)) void fn_0093ecc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0093ecc0 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0093ecc4 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = c->r[0];  /* 0093ecc8 MOV EDX,EAX */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0093ecca MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0093eccc MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0093ecd0 MOV dword ptr [EDX + 0x4],ECX */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0093ecd3 MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 0093ecd7 MOV dword ptr [EDX + 0x8],ECX */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0093ecda MOV ECX,dword ptr [ESP + 0x24] */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 0093ecde MOV dword ptr [EDX + 0xc],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0093ece1 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0093ece5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[2] + 0x10u), (uint32_t)(c->r[1]));  /* 0093ece6 MOV dword ptr [EDX + 0x10],ECX */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0093ece9 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0093eced POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[2] + 0x14u), (uint32_t)(c->r[1]));  /* 0093ecee MOV dword ptr [EDX + 0x14],ECX */
    {   /* 0093ecf1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0093ecf2 ADD ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093ecf5 RET 0x8 */
}
__attribute__((noinline)) void fn_0093ed00(X86 *RECOMP_CTX c) {
    {   /* 0093ed00 SUB ESP,0x18 */
        uint32_t a_ = c->r[4], b_ = 0x18u;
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
    {   /* 0093ed03 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[1] + 0x14u));  /* 0093ed04 MOV EBP,dword ptr [ECX + 0x14] */
    c->r[0] = c->r[5];  /* 0093ed07 MOV EAX,EBP */
    {   /* 0093ed09 CMP EAX,0x5 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0093ed0c MOV dword ptr [ESP + 0x14],0x0 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0093ed14 MOV dword ptr [ESP + 0x10],0x0 */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0093ed1c MOV dword ptr [ESP + 0xc],0x0 */
    wr32((c->r[4] + 0x8u), (uint32_t)(0x0u));  /* 0093ed24 MOV dword ptr [ESP + 0x8],0x0 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 0093ed2c MOV dword ptr [ESP + 0x4],0x0 */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93ed34u; recomp_jump(c, 0x93ed3bu); return; }  /* 0093ed34 JLE 0x93ed3b */
    c->eip = 0x93ed34u; recomp_jump(c, 0x93ed36u); return;
}
__attribute__((noinline)) void fn_0093ed36(X86 *RECOMP_CTX c) {
    c->r[0] = 0x5u;  /* 0093ed36 MOV EAX,0x5 */
    c->eip = 0x93ed36u; recomp_jump(c, 0x93ed3bu); return;
}
__attribute__((noinline)) void fn_0093ed3b(X86 *RECOMP_CTX c) {
    {   /* 0093ed3b XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093ed3d CMP EBP,0x4 */
        uint32_t a_ = c->r[5], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0093ed40 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x93ed44u; recomp_jump(c, 0x93ed98u); return; }  /* 0093ed44 JL 0x93ed98 */
    c->eip = 0x93ed44u; recomp_jump(c, 0x93ed46u); return;
}
__attribute__((noinline)) void fn_0093ed46(X86 *RECOMP_CTX c) {
    {   /* 0093ed46 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ed47 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ed48 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[4] + 0x10u);  /* 0093ed49 LEA ESI,dword ptr [ESP + 0x10] */
    c->r[7] = (c->r[4] + 0x14u);  /* 0093ed4d LEA EDI,dword ptr [ESP + 0x14] */
    {   /* 0093ed51 SUB ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[5] + 0xfffffffdu);  /* 0093ed53 LEA EBX,dword ptr [EBP + -0x3] */
    c->r[0] = (c->r[1] + 0x8u);  /* 0093ed56 LEA EAX,dword ptr [ECX + 0x8] */
    {   /* 0093ed59 SUB EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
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
    c->eip = 0x93ed5bu; recomp_jump(c, 0x93ed60u); return;  /* 0093ed5b JMP 0x93ed60 */
}
__attribute__((noinline)) void fn_0093ed60(X86 *RECOMP_CTX c) {
L_0093ed60: ;
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0093ed60 FLD float ptr [ESP + 0x30] */
    {   /* 0093ed64 ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    {   /* 0093ed67 FMUL float ptr [EAX + -0x8] */
        double v_ = (double)rdf32((c->r[0] + 0xfffffff8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093ed6a ADD EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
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
    {   /* 0093ed6d CMP EDX,EBX */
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
    {   /* 0093ed6f FSTP float ptr [ESP + EDX*0x4] */
        wrf32((c->r[4] + c->r[2] * 4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xffffffecu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093ed79 FSTP float ptr [ESP + EDX*0x4 + 0x4] */
        wrf32((c->r[4] + c->r[2] * 4u + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xfffffff0u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093ed84 FSTP float ptr [ESI + EAX*0x1 + -0x10] */
        wrf32((c->r[6] + c->r[0] + 0xfffffff0u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xfffffff4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093ed8f FSTP float ptr [EDI + EAX*0x1 + -0x10] */
        wrf32((c->r[7] + c->r[0] + 0xfffffff0u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0093ed60u); }  /* 0093ed93 JL 0x93ed60 */
    c->eip = 0x93ed93u; recomp_jump(c, 0x93ed95u); return;
}
__attribute__((noinline)) void fn_0093ed95(X86 *RECOMP_CTX c) {
    {   /* 0093ed95 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093ed96 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093ed97 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x93ed97u; recomp_jump(c, 0x93ed98u); return;
}
__attribute__((noinline)) void fn_0093ed98(X86 *RECOMP_CTX c) {
    {   /* 0093ed98 CMP EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93ed9au; recomp_jump(c, 0x93edb5u); return; }  /* 0093ed9a JGE 0x93edb5 */
    c->eip = 0x93ed9au; recomp_jump(c, 0x93ed9cu); return;
}
__attribute__((noinline)) void fn_0093ed9c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x4u);  /* 0093ed9c LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 0093eda0 SUB ECX,EAX */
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
    c->eip = 0x93eda0u; recomp_jump(c, 0x93eda2u); return;
}
__attribute__((noinline)) void fn_0093eda2(X86 *RECOMP_CTX c) {
L_0093eda2: ;
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 0093eda2 FLD float ptr [ESP + 0x24] */
    c->r[0] = (c->r[1] + c->r[2] * 4u);  /* 0093eda6 LEA EAX,dword ptr [ECX + EDX*0x4] */
    {   /* 0093eda9 FMUL float ptr [ESP + EAX*0x1 + 0x4] */
        double v_ = (double)rdf32((c->r[4] + c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093edad INC EDX */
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
    {   /* 0093edae CMP EDX,EBP */
        uint32_t a_ = c->r[2], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093edb0 FSTP float ptr [ESP + EDX*0x4] */
        wrf32((c->r[4] + c->r[2] * 4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0093eda2u); }  /* 0093edb3 JL 0x93eda2 */
    c->eip = 0x93edb3u; recomp_jump(c, 0x93edb5u); return;
}
__attribute__((noinline)) void fn_0093edb5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0093edb5 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0093edb9 MOV EDX,dword ptr [ESP + 0x4] */
    c->r[1] = c->r[0];  /* 0093edbd MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0093edbf MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0093edc1 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0093edc5 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0093edc8 MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0093edcc MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0093edcf MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[1] + 0xcu), (uint32_t)(c->r[2]));  /* 0093edd3 MOV dword ptr [ECX + 0xc],EDX */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0093edd6 MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[1] + 0x10u), (uint32_t)(c->r[2]));  /* 0093edda MOV dword ptr [ECX + 0x10],EDX */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0093eddd MOV EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[2]));  /* 0093ede1 MOV dword ptr [ECX + 0x14],EDX */
    {   /* 0093ede4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093ede5 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093ede8 RET 0x8 */
}
__attribute__((noinline)) void fn_0093edf0(X86 *RECOMP_CTX c) {
    {   /* 0093edf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093edf1 MOV ESI,ECX */
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 0093edf3 MOV EDX,dword ptr [ESI + 0x14] */
    {   /* 0093edf6 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093edf9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0093edfa MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0093edfe SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    {   /* 0093ee00 CMP EAX,EDI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x93ee02u; recomp_jump(c, 0x93ee09u); return; }  /* 0093ee02 JA 0x93ee09 */
    c->eip = 0x93ee02u; recomp_jump(c, 0x93ee04u); return;
}
__attribute__((noinline)) void fn_0093ee04(X86 *RECOMP_CTX c) {
    {   /* 0093ee04 CALL 0x95f47e */
        c->r[4] -= 4; wr32(c->r[4], 0x93ee09u);
        recomp_call(c, 0x95f47eu);
    }
    c->eip = 0x93ee04u; recomp_jump(c, 0x93ee09u); return;
}
__attribute__((noinline)) void fn_0093ee09(X86 *RECOMP_CTX c) {
    {   /* 0093ee09 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x93ee0bu; recomp_jump(c, 0x93eeb8u); return; }  /* 0093ee0b JBE 0x93eeb8 */
    c->eip = 0x93ee0bu; recomp_jump(c, 0x93ee11u); return;
}
__attribute__((noinline)) void fn_0093ee11(X86 *RECOMP_CTX c) {
    {   /* 0093ee11 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[6] + 0x14u));  /* 0093ee12 MOV EBP,dword ptr [ESI + 0x14] */
    {   /* 0093ee15 ADD EBP,EDI */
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
    {   /* 0093ee17 CMP EBP,-0x2 */
        uint32_t a_ = c->r[5], b_ = 0xfffffffeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x93ee1au; recomp_jump(c, 0x93ee23u); return; }  /* 0093ee1a JBE 0x93ee23 */
    c->eip = 0x93ee1au; recomp_jump(c, 0x93ee1cu); return;
}
__attribute__((noinline)) void fn_0093ee1c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0093ee1c MOV ECX,ESI */
    {   /* 0093ee1e CALL 0x95f47e */
        c->r[4] -= 4; wr32(c->r[4], 0x93ee23u);
        recomp_call(c, 0x95f47eu);
    }
    c->eip = 0x93ee1eu; recomp_jump(c, 0x93ee23u); return;
}
__attribute__((noinline)) void fn_0093ee23(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0093ee23 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 0093ee26 CMP EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x93ee28u; recomp_jump(c, 0x93ee45u); return; }  /* 0093ee28 JAE 0x93ee45 */
    c->eip = 0x93ee28u; recomp_jump(c, 0x93ee2au); return;
}
__attribute__((noinline)) void fn_0093ee2a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 0093ee2a MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 0093ee2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ee2e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093ee2f MOV ECX,ESI */
    {   /* 0093ee31 CALL 0x412e40 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ee36u);
        recomp_call(c, 0x412e40u);
    }
    c->eip = 0x93ee31u; recomp_jump(c, 0x93ee36u); return;
}
__attribute__((noinline)) void fn_0093ee36(X86 *RECOMP_CTX c) {
    {   /* 0093ee36 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x93ee36u; recomp_jump(c, 0x93ee38u); return;
}
__attribute__((noinline)) void fn_0093ee38(X86 *RECOMP_CTX c) {
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x93ee38u; recomp_jump(c, 0x93eeb7u); return; }  /* 0093ee38 JBE 0x93eeb7 */
    c->eip = 0x93ee38u; recomp_jump(c, 0x93ee3au); return;
}
__attribute__((noinline)) void fn_0093ee3a(X86 *RECOMP_CTX c) {
    {   /* 0093ee3a CMP dword ptr [ESI + 0x18],0x10 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x93ee3eu; recomp_jump(c, 0x93ee6du); return; }  /* 0093ee3e JB 0x93ee6d */
    c->eip = 0x93ee3eu; recomp_jump(c, 0x93ee40u); return;
}
__attribute__((noinline)) void fn_0093ee40(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0093ee40 MOV EDX,dword ptr [ESI + 0x4] */
    c->eip = 0x93ee43u; recomp_jump(c, 0x93ee70u); return;  /* 0093ee43 JMP 0x93ee70 */
}
__attribute__((noinline)) void fn_0093ee45(X86 *RECOMP_CTX c) {
    {   /* 0093ee45 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93ee47u; recomp_jump(c, 0x93ee38u); return; }  /* 0093ee47 JNE 0x93ee38 */
    c->eip = 0x93ee47u; recomp_jump(c, 0x93ee49u); return;
}
__attribute__((noinline)) void fn_0093ee49(X86 *RECOMP_CTX c) {
    {   /* 0093ee49 CMP EAX,0x10 */
        uint32_t a_ = c->r[0], b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[5]));  /* 0093ee4c MOV dword ptr [ESI + 0x14],EBP */
    if (c->eflags_cf) { c->eip = 0x93ee4fu; recomp_jump(c, 0x93ee5fu); return; }  /* 0093ee4f JB 0x93ee5f */
    c->eip = 0x93ee4fu; recomp_jump(c, 0x93ee51u); return;
}
__attribute__((noinline)) void fn_0093ee51(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0093ee51 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0093ee54 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr8(c->r[0], (uint8_t)(0x0u));  /* 0093ee55 MOV byte ptr [EAX],0x0 */
    {   /* 0093ee58 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0093ee59 MOV EAX,ESI */
    {   /* 0093ee5b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093ee5c RET 0x8 */
}
__attribute__((noinline)) void fn_0093ee5f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0093ee5f LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 0093ee62 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr8(c->r[0], (uint8_t)(0x0u));  /* 0093ee63 MOV byte ptr [EAX],0x0 */
    {   /* 0093ee66 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0093ee67 MOV EAX,ESI */
    {   /* 0093ee69 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093ee6a RET 0x8 */
}
__attribute__((noinline)) void fn_0093ee6d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0093ee6d LEA EDX,dword ptr [ESI + 0x4] */
    c->eip = 0x93ee6du; recomp_jump(c, 0x93ee70u); return;
}
__attribute__((noinline)) void fn_0093ee70(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[4] + 0x14u)));  /* 0093ee70 MOVSX EAX,byte ptr [ESP + 0x14] */
    {   /* 0093ee75 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 0093ee76 MOV BL,AL */
    c->r[3] = (c->r[3] & 0xffff00ffu) | ((((uint8_t)c->r[3]) & 0xffu) << 8);  /* 0093ee78 MOV BH,BL */
    c->r[1] = c->r[7];  /* 0093ee7a MOV ECX,EDI */
    c->r[7] = rd32((c->r[6] + 0x14u));  /* 0093ee7c MOV EDI,dword ptr [ESI + 0x14] */
    {   /* 0093ee7f ADD EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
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
    c->r[2] = c->r[1];  /* 0093ee81 MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0093ee83 SHR ECX,0x2 */
    c->r[0] = c->r[3];  /* 0093ee86 MOV EAX,EBX */
    c->r[0] = shl32_f(c, c->r[0], 0x10u);  /* 0093ee88 SHL EAX,0x10 */
    c->r[0] = (c->r[0] & 0xffff0000u) | (((uint16_t)c->r[3]) & 0xffffu);  /* 0093ee8b MOV AX,BX */
    {   /* 0093ee8e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    rep_stosd(c);  /* 0093ee8f STOSD.REP */
    c->r[1] = c->r[2];  /* 0093ee91 MOV ECX,EDX */
    {   /* 0093ee93 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 0093ee96 STOSB.REP */
    {   /* 0093ee98 CMP dword ptr [ESI + 0x18],0x10 */
        uint32_t ad_ = (c->r[6] + 0x18u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[5]));  /* 0093ee9c MOV dword ptr [ESI + 0x14],EBP */
    if (c->eflags_cf) { c->eip = 0x93ee9fu; recomp_jump(c, 0x93eeb0u); return; }  /* 0093ee9f JB 0x93eeb0 */
    c->eip = 0x93ee9fu; recomp_jump(c, 0x93eea1u); return;
}
__attribute__((noinline)) void fn_0093eea1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0093eea1 MOV EAX,dword ptr [ESI + 0x4] */
    wr8((c->r[0] + c->r[5]), (uint8_t)(0x0u));  /* 0093eea4 MOV byte ptr [EAX + EBP*0x1],0x0 */
    {   /* 0093eea8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093eea9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0093eeaa MOV EAX,ESI */
    {   /* 0093eeac POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093eead RET 0x8 */
}
__attribute__((noinline)) void fn_0093eeb0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 0093eeb0 LEA EAX,dword ptr [ESI + 0x4] */
    wr8((c->r[0] + c->r[5]), (uint8_t)(0x0u));  /* 0093eeb3 MOV byte ptr [EAX + EBP*0x1],0x0 */
    c->eip = 0x93eeb3u; recomp_jump(c, 0x93eeb7u); return;
}
__attribute__((noinline)) void fn_0093eeb7(X86 *RECOMP_CTX c) {
    {   /* 0093eeb7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x93eeb7u; recomp_jump(c, 0x93eeb8u); return;
}
__attribute__((noinline)) void fn_0093eeb8(X86 *RECOMP_CTX c) {
    {   /* 0093eeb8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0093eeb9 MOV EAX,ESI */
    {   /* 0093eebb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093eebc RET 0x8 */
}
__attribute__((noinline)) void fn_0093eec0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0093eec0 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0093eec4 MOV dword ptr [EAX + 0x4],0x0 */
    wr32(c->r[0], (uint32_t)(0x3f000000u));  /* 0093eecb MOV dword ptr [EAX],0x3f000000 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093eed1 RET 0x4 */
}
__attribute__((noinline)) void fn_0093eee0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0093eee0 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0093eee4 MOV dword ptr [EAX + 0x4],0x0 */
    wr32(c->r[0], (uint32_t)(0x3daaaaabu));  /* 0093eeeb MOV dword ptr [EAX],0x3daaaaab */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093eef1 RET 0x4 */
}
__attribute__((noinline)) void fn_0093ef00(X86 *RECOMP_CTX c) {
    {   /* 0093ef00 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093ef05 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093ef06 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa601d8u));  /* 0093ef08 MOV dword ptr [ESI],0xa601d8 */
    if (c->eflags_zf) { c->eip = 0x93ef0eu; recomp_jump(c, 0x93ef19u); return; }  /* 0093ef0e JE 0x93ef19 */
    c->eip = 0x93ef0eu; recomp_jump(c, 0x93ef10u); return;
}
__attribute__((noinline)) void fn_0093ef10(X86 *RECOMP_CTX c) {
    {   /* 0093ef10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ef11 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ef16u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93ef11u; recomp_jump(c, 0x93ef16u); return;
}
__attribute__((noinline)) void fn_0093ef16(X86 *RECOMP_CTX c) {
    {   /* 0093ef16 ADD ESP,0x4 */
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
    c->eip = 0x93ef16u; recomp_jump(c, 0x93ef19u); return;
}
__attribute__((noinline)) void fn_0093ef19(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0093ef19 MOV EAX,ESI */
    {   /* 0093ef1b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093ef1c RET 0x4 */
}
__attribute__((noinline)) void fn_0093ef20(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0093ef20 MOV EAX,ECX */
    wr32(c->r[0], (uint32_t)(0xa60200u));  /* 0093ef22 MOV dword ptr [EAX],0xa60200 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093ef28 RET */
}
__attribute__((noinline)) void fn_0093ef30(X86 *RECOMP_CTX c) {
    c->eip = 0x93ef30u; recomp_jump(c, 0x954030u); return;  /* 0093ef30 JMP 0x954030 */
}
__attribute__((noinline)) void fn_0093ef40(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0093ef40 FLD float ptr [ESP + 0x4] */
    {   /* 0093ef44 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093ef4a FNSTSW AX */
    {   /* 0093ef4c TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x93ef4fu; recomp_jump(c, 0x93ef6bu); return; }  /* 0093ef4f JNP 0x93ef6b */
    c->eip = 0x93ef4fu; recomp_jump(c, 0x93ef51u); return;
}
__attribute__((noinline)) void fn_0093ef51(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0093ef51 FLD float ptr [ESP + 0x4] */
    {   /* 0093ef55 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093ef5b FNSTSW AX */
    {   /* 0093ef5d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93ef60u; recomp_jump(c, 0x93ef6bu); return; }  /* 0093ef60 JE 0x93ef6b */
    c->eip = 0x93ef60u; recomp_jump(c, 0x93ef62u); return;
}
__attribute__((noinline)) void fn_0093ef62(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0093ef62 FLD float ptr [0x9eb4e0] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093ef68 RET 0x4 */
}
__attribute__((noinline)) void fn_0093ef6b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0093ef6b FLD float ptr [0xa60f94] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093ef71 RET 0x4 */
}
__attribute__((noinline)) void fn_0093ef80(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa601d8u));  /* 0093ef80 MOV dword ptr [ECX],0xa601d8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093ef86 RET */
}
__attribute__((noinline)) void fn_0093ef90(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb53d84u;  /* 0093ef90 MOV ECX,0xb53d84 */
    {   /* 0093ef95 CALL 0x954030 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ef9au);
        recomp_call(c, 0x954030u);
    }
    c->eip = 0x93ef95u; recomp_jump(c, 0x93ef9au); return;
}
__attribute__((noinline)) void fn_0093ef9a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0093ef9a FLD float ptr [ESP + 0x8] */
    {   /* 0093ef9e FSUB float ptr [ESP + 0x4] */
        double v_ = (double)rdf32((c->r[4] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093efa2 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093efa4 FADD float ptr [ESP + 0x4] */
        double v_ = (double)rdf32((c->r[4] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093efa8 RET 0x8 */
}
__attribute__((noinline)) void fn_0093efb0(X86 *RECOMP_CTX c) {
    {   /* 0093efb0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0093efb1 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0093efb5 CMP EAX,-0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x93efb8u; recomp_jump(c, 0x93f040u); return; }  /* 0093efb8 JNE 0x93f040 */
    c->eip = 0x93efb8u; recomp_jump(c, 0x93efbeu); return;
}
__attribute__((noinline)) void fn_0093efbe(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb53d6cu)) & 0xffu);  /* 0093efbe MOV AL,byte ptr [0xb53d6c] */
    {   /* 0093efc3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093efc5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = 0x3039u;  /* 0093efc6 MOV ESI,0x3039 */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0093efcb MOV dword ptr [ESP + 0xc],ESI */
    if (c->eflags_zf) { c->eip = 0x93efcfu; recomp_jump(c, 0x93efecu); return; }  /* 0093efcf JE 0x93efec */
    c->eip = 0x93efcfu; recomp_jump(c, 0x93efd1u); return;
}
__attribute__((noinline)) void fn_0093efd1(X86 *RECOMP_CTX c) {
    c->r[1] = 0xb53d84u;  /* 0093efd1 MOV ECX,0xb53d84 */
    {   /* 0093efd6 CALL 0x954030 */
        c->r[4] -= 4; wr32(c->r[4], 0x93efdbu);
        recomp_call(c, 0x954030u);
    }
    c->eip = 0x93efd6u; recomp_jump(c, 0x93efdbu); return;
}
__attribute__((noinline)) void fn_0093efdb(X86 *RECOMP_CTX c) {
    {   /* 0093efdb FMUL float ptr [0xa60224] */
        double v_ = (double)rdf32(0xa60224u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093efe1 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x93efe6u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x93efe1u; recomp_jump(c, 0x93efe6u); return;
}
__attribute__((noinline)) void fn_0093efe6(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0093efe6 MOV ESI,EAX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0093efe8 MOV dword ptr [ESP + 0xc],ESI */
    c->eip = 0x93efe8u; recomp_jump(c, 0x93efecu); return;
}
__attribute__((noinline)) void fn_0093efec(X86 *RECOMP_CTX c) {
    {   /* 0093efec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093efee CALL 0x96331b */
        c->r[4] -= 4; wr32(c->r[4], 0x93eff3u);
        recomp_call(c, 0x96331bu);
    }
    c->eip = 0x93efeeu; recomp_jump(c, 0x93eff3u); return;
}
__attribute__((noinline)) void fn_0093eff3(X86 *RECOMP_CTX c) {
    {   /* 0093eff3 ADD ESP,0x4 */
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
    {   /* 0093eff6 CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0093eff8 MOV dword ptr [ESP + 0x4],EAX */
    {   /* 0093effc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93effdu; recomp_jump(c, 0x93f01fu); return; }  /* 0093effd JLE 0x93f01f */
    c->eip = 0x93effdu; recomp_jump(c, 0x93efffu); return;
}
__attribute__((noinline)) void fn_0093efff(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(c->r[4]));  /* 0093efff FILD dword ptr [ESP] */
    {   /* 0093f002 SUB ESP,0x8 */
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
    {   /* 0093f005 FIDIV dword ptr [ESP + 0x10] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0093f009 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0093f00c CALL 0x954160 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f011u);
        recomp_call(c, 0x954160u);
    }
    c->eip = 0x93f00cu; recomp_jump(c, 0x93f011u); return;
}
__attribute__((noinline)) void fn_0093f011(X86 *RECOMP_CTX c) {
    {   /* 0093f011 ADD ESP,0x8 */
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
    wr8(0xb53d6cu, (uint8_t)(0x1u));  /* 0093f014 MOV byte ptr [0xb53d6c],0x1 */
    {   /* 0093f01b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093f01c RET 0x4 */
}
__attribute__((noinline)) void fn_0093f01f(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 0093f01f FILD dword ptr [ESP + 0x8] */
    {   /* 0093f023 SUB ESP,0x8 */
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
    {   /* 0093f026 FIDIV dword ptr [ESP + 0x8] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0093f02a FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0093f02d CALL 0x954160 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f032u);
        recomp_call(c, 0x954160u);
    }
    c->eip = 0x93f02du; recomp_jump(c, 0x93f032u); return;
}
__attribute__((noinline)) void fn_0093f032(X86 *RECOMP_CTX c) {
    {   /* 0093f032 ADD ESP,0x8 */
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
    wr8(0xb53d6cu, (uint8_t)(0x1u));  /* 0093f035 MOV byte ptr [0xb53d6c],0x1 */
    {   /* 0093f03c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093f03d RET 0x4 */
}
__attribute__((noinline)) void fn_0093f040(X86 *RECOMP_CTX c) {
    {   /* 0093f040 CMP EAX,0x1 */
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
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x93f043u; recomp_jump(c, 0x93f04au); return; }  /* 0093f043 JG 0x93f04a */
    c->eip = 0x93f043u; recomp_jump(c, 0x93f045u); return;
}
__attribute__((noinline)) void fn_0093f045(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 0093f045 MOV EAX,0x1 */
    c->eip = 0x93f045u; recomp_jump(c, 0x93f04au); return;
}
__attribute__((noinline)) void fn_0093f04a(X86 *RECOMP_CTX c) {
    {   /* 0093f04a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f04b CALL 0x953e20 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f050u);
        recomp_call(c, 0x953e20u);
    }
    c->eip = 0x93f04bu; recomp_jump(c, 0x93f050u); return;
}
__attribute__((noinline)) void fn_0093f050(X86 *RECOMP_CTX c) {
    {   /* 0093f050 ADD ESP,0x4 */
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
    wr8(0xb53d6cu, (uint8_t)(0x1u));  /* 0093f053 MOV byte ptr [0xb53d6c],0x1 */
    {   /* 0093f05a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093f05b RET 0x4 */
}
__attribute__((noinline)) void fn_0093f060(X86 *RECOMP_CTX c) {
    {   /* 0093f060 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093f061 MOV ESI,ECX */
    {   /* 0093f063 CALL 0x93ef80 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f068u);
        recomp_call(c, 0x93ef80u);
    }
    c->eip = 0x93f063u; recomp_jump(c, 0x93f068u); return;
}
__attribute__((noinline)) void fn_0093f068(X86 *RECOMP_CTX c) {
    {   /* 0093f068 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93f06du; recomp_jump(c, 0x93f078u); return; }  /* 0093f06d JE 0x93f078 */
    c->eip = 0x93f06du; recomp_jump(c, 0x93f06fu); return;
}
__attribute__((noinline)) void fn_0093f06f(X86 *RECOMP_CTX c) {
    {   /* 0093f06f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f070 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f075u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93f070u; recomp_jump(c, 0x93f075u); return;
}
__attribute__((noinline)) void fn_0093f075(X86 *RECOMP_CTX c) {
    {   /* 0093f075 ADD ESP,0x4 */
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
    c->eip = 0x93f075u; recomp_jump(c, 0x93f078u); return;
}
__attribute__((noinline)) void fn_0093f078(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0093f078 MOV EAX,ESI */
    {   /* 0093f07a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093f07b RET 0x4 */
}
__attribute__((noinline)) void fn_0093f080(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb53d6cu)) & 0xffu);  /* 0093f080 MOV AL,byte ptr [0xb53d6c] */
    {   /* 0093f085 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f087 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093f088 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x93f08au; recomp_jump(c, 0x93f093u); return; }  /* 0093f08a JNE 0x93f093 */
    c->eip = 0x93f08au; recomp_jump(c, 0x93f08cu); return;
}
__attribute__((noinline)) void fn_0093f08c(X86 *RECOMP_CTX c) {
    {   /* 0093f08c PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f08e CALL 0x93efb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f093u);
        recomp_call(c, 0x93efb0u);
    }
    c->eip = 0x93f08eu; recomp_jump(c, 0x93f093u); return;
}
__attribute__((noinline)) void fn_0093f093(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0093f093 MOV EAX,ESI */
    {   /* 0093f095 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093f096 RET */
}
__attribute__((noinline)) void fn_0093f0a0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0093f0a0 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0093f0a2 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0093f0a5 ADD EAX,EDX */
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
    {   /* 0093f0a7 ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0093f0aa MOV dword ptr [ECX],EDX */
    fpush(c, (double)rdf32(c->r[0]));  /* 0093f0ac FLD float ptr [EAX] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093f0ae RET */
}
__attribute__((noinline)) void fn_0093f0b0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0093f0b0 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0093f0b2 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0093f0b5 ADD EAX,EDX */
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
    {   /* 0093f0b7 ADD EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0093f0ba MOV dword ptr [ECX],EDX */
    c->r[0] = rd32(c->r[0]);  /* 0093f0bc MOV EAX,dword ptr [EAX] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093f0be RET */
}
__attribute__((noinline)) void fn_0093f0c0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0093f0c0 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0093f0c2 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0093f0c5 ADD EAX,EDX */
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
    {   /* 0093f0c7 ADD EDX,0x8 */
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
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0093f0ca MOV dword ptr [ECX],EDX */
    c->r[0] = rd32(c->r[0]);  /* 0093f0cc MOV EAX,dword ptr [EAX] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093f0ce RET */
}
__attribute__((noinline)) void fn_0093f0d0(X86 *RECOMP_CTX c) {
    {   /* 0093f0d0 SUB ESP,0xc */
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
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0093f0d3 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 0093f0d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 0093f0d7 MOV ESI,dword ptr [ECX] */
    c->r[2] = (c->r[6] + 0x4u);  /* 0093f0d9 LEA EDX,dword ptr [ESI + 0x4] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0093f0dc MOV dword ptr [ECX],EDX */
    fpush(c, (double)rdf32((c->r[6] + c->r[0])));  /* 0093f0de FLD float ptr [ESI + EAX*0x1] */
    c->r[6] = (c->r[2] + 0x4u);  /* 0093f0e1 LEA ESI,dword ptr [EDX + 0x4] */
    {   /* 0093f0e4 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 0093f0e8 MOV dword ptr [ECX],ESI */
    fpush(c, (double)rdf32((c->r[2] + c->r[0])));  /* 0093f0ea FLD float ptr [EDX + EAX*0x1] */
    c->r[2] = (c->r[6] + 0x4u);  /* 0093f0ed LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 0093f0f0 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0093f0f4 MOV dword ptr [ECX],EDX */
    fpush(c, (double)rdf32((c->r[6] + c->r[0])));  /* 0093f0f6 FLD float ptr [ESI + EAX*0x1] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0093f0f9 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0093f0fd FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0093f101 MOV EDX,dword ptr [ESP + 0x4] */
    c->r[1] = c->r[0];  /* 0093f105 MOV ECX,EAX */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0093f107 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0093f109 MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0093f10d MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 0093f110 MOV EDX,dword ptr [ESP + 0xc] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0093f114 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 0093f117 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093f118 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093f11b RET 0x4 */
}
__attribute__((noinline)) void fn_0093f120(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0093f120 MOV EAX,dword ptr [ECX + 0x8] */
    c->r[1] = rd32(c->r[1]);  /* 0093f123 MOV ECX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[0] + c->r[1]));  /* 0093f125 MOV EAX,dword ptr [EAX + ECX*0x1] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093f128 RET */
}
__attribute__((noinline)) void fn_0093f130(X86 *RECOMP_CTX c) {
    {   /* 0093f130 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f132 PUSH 0x996af8 */
        uint32_t v_ = 0x996af8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0093f137 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0093f13d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0093f13e MOV dword ptr FS:[0x0],ESP */
    {   /* 0093f145 SUB ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->r[0] = rd32(0xad3404u);  /* 0093f148 MOV EAX,dword ptr [0xad3404] */
    {   /* 0093f14d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f14e XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f150 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0093f151 MOV dword ptr [ESP + 0x28],EAX */
    c->r[6] = c->r[1];  /* 0093f155 MOV ESI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[3]));  /* 0093f157 MOV dword ptr [ESP + 0x8],EBX */
    wr32((c->r[4] + 0x24u), (uint32_t)(0xfu));  /* 0093f15b MOV dword ptr [ESP + 0x24],0xf */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0093f163 MOV dword ptr [ESP + 0x20],EBX */
    wr8((c->r[4] + 0x10u), (uint8_t)((uint8_t)c->r[3]));  /* 0093f167 MOV byte ptr [ESP + 0x10],BL */
    c->r[1] = rd32(c->r[6]);  /* 0093f16b MOV ECX,dword ptr [ESI] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0093f16d MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0093f170 ADD EAX,ECX */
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
    {   /* 0093f172 ADD ECX,0x4 */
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
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0093f175 MOV dword ptr [ESI],ECX */
    c->r[0] = rd32(c->r[0]);  /* 0093f177 MOV EAX,dword ptr [EAX] */
    {   /* 0093f179 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[3]));  /* 0093f17b MOV dword ptr [ESP + 0x34],EBX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93f17fu; recomp_jump(c, 0x93f1a4u); return; }  /* 0093f17f JLE 0x93f1a4 */
    c->eip = 0x93f17fu; recomp_jump(c, 0x93f181u); return;
}
__attribute__((noinline)) void fn_0093f181(X86 *RECOMP_CTX c) {
    {   /* 0093f181 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0093f182 MOV EDI,EAX */
    c->eip = 0x93f182u; recomp_jump(c, 0x93f184u); return;
}
__attribute__((noinline)) void fn_0093f184(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0093f184 MOV ECX,dword ptr [ESI] */
    c->r[0] = (c->r[1] + 0x1u);  /* 0093f186 LEA EAX,dword ptr [ECX + 0x1] */
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0093f189 MOV dword ptr [ESI],EAX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0093f18b MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0093f18e ADD EAX,ECX */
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
    {   /* 0093f190 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0093f192 MOV CL,byte ptr [EAX] */
    {   /* 0093f194 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f195 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 0093f197 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0093f19b CALL 0x93edf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f1a0u);
        recomp_call(c, 0x93edf0u);
    }
    c->eip = 0x93f19bu; recomp_jump(c, 0x93f1a0u); return;
}
__attribute__((noinline)) void fn_0093f1a0(X86 *RECOMP_CTX c) {
    {   /* 0093f1a0 DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x93f1a1u; recomp_jump(c, 0x93f184u); return; }  /* 0093f1a1 JNE 0x93f184 */
    c->eip = 0x93f1a1u; recomp_jump(c, 0x93f1a3u); return;
}
__attribute__((noinline)) void fn_0093f1a3(X86 *RECOMP_CTX c) {
    {   /* 0093f1a3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x93f1a3u; recomp_jump(c, 0x93f1a4u); return;
}
__attribute__((noinline)) void fn_0093f1a4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x3cu));  /* 0093f1a4 MOV ESI,dword ptr [ESP + 0x3c] */
    {   /* 0093f1a8 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f1aa PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0093f1ab LEA EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[6] + 0x18u), (uint32_t)(0xfu));  /* 0093f1af MOV dword ptr [ESI + 0x18],0xf */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 0093f1b6 MOV dword ptr [ESI + 0x14],EBX */
    {   /* 0093f1b9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093f1ba MOV ECX,ESI */
    wr8((c->r[6] + 0x4u), (uint8_t)((uint8_t)c->r[3]));  /* 0093f1bc MOV byte ptr [ESI + 0x4],BL */
    {   /* 0093f1bf CALL 0x413ae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f1c4u);
        recomp_call(c, 0x413ae0u);
    }
    c->eip = 0x93f1bfu; recomp_jump(c, 0x93f1c4u); return;
}
__attribute__((noinline)) void fn_0093f1c4(X86 *RECOMP_CTX c) {
    {   /* 0093f1c4 CMP dword ptr [ESP + 0x24],0x10 */
        uint32_t ad_ = (c->r[4] + 0x24u);
        uint32_t a_ = rd32(ad_), b_ = 0x10u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x93f1c9u; recomp_jump(c, 0x93f1d8u); return; }  /* 0093f1c9 JB 0x93f1d8 */
    c->eip = 0x93f1c9u; recomp_jump(c, 0x93f1cbu); return;
}
__attribute__((noinline)) void fn_0093f1cb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0093f1cb MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0093f1cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f1d0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f1d5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93f1d0u; recomp_jump(c, 0x93f1d5u); return;
}
__attribute__((noinline)) void fn_0093f1d5(X86 *RECOMP_CTX c) {
    {   /* 0093f1d5 ADD ESP,0x4 */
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
    c->eip = 0x93f1d5u; recomp_jump(c, 0x93f1d8u); return;
}
__attribute__((noinline)) void fn_0093f1d8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0093f1d8 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[0] = c->r[6];  /* 0093f1dc MOV EAX,ESI */
    {   /* 0093f1de POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0093f1df MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0093f1e6 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0093f1ea POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0093f1eb CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x93f1f0u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x93f1ebu; recomp_jump(c, 0x93f1f0u); return;
}
__attribute__((noinline)) void fn_0093f1f0(X86 *RECOMP_CTX c) {
    {   /* 0093f1f0 ADD ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093f1f3 RET 0x4 */
}
__attribute__((noinline)) void fn_0093f200(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0093f200 MOV EAX,ECX */
    {   /* 0093f202 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[0], (uint32_t)(0xa60234u));  /* 0093f204 MOV dword ptr [EAX],0xa60234 */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0093f20a MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0093f20d MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0093f210 MOV dword ptr [EAX + 0xc],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093f213 RET */
}
__attribute__((noinline)) void fn_0093f220(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa60234u));  /* 0093f220 MOV dword ptr [ECX],0xa60234 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093f226 RET */
}
__attribute__((noinline)) void fn_0093f230(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0093f230 MOV EAX,ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0093f232 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0093f236 CMP ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93f238u; recomp_jump(c, 0x93f252u); return; }  /* 0093f238 JE 0x93f252 */
    c->eip = 0x93f238u; recomp_jump(c, 0x93f23au); return;
}
__attribute__((noinline)) void fn_0093f23a(X86 *RECOMP_CTX c) {
    {   /* 0093f23a ADD ECX,0x4 */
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
    {   /* 0093f23d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[1]);  /* 0093f23e MOV ESI,dword ptr [ECX] */
    c->r[2] = (c->r[0] + 0x4u);  /* 0093f240 LEA EDX,dword ptr [EAX + 0x4] */
    wr32(c->r[2], (uint32_t)(c->r[6]));  /* 0093f243 MOV dword ptr [EDX],ESI */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 0093f245 MOV ESI,dword ptr [ECX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[6]));  /* 0093f248 MOV dword ptr [EDX + 0x4],ESI */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0093f24b MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 0093f24e MOV dword ptr [EDX + 0x8],ECX */
    {   /* 0093f251 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x93f251u; recomp_jump(c, 0x93f252u); return;
}
__attribute__((noinline)) void fn_0093f252(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093f252 RET 0x4 */
}
__attribute__((noinline)) void fn_0093f260(X86 *RECOMP_CTX c) {
    {   /* 0093f260 TEST byte ptr [ESP + 0x4],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x4u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f265 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093f266 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa60234u));  /* 0093f268 MOV dword ptr [ESI],0xa60234 */
    if (c->eflags_zf) { c->eip = 0x93f26eu; recomp_jump(c, 0x93f279u); return; }  /* 0093f26e JE 0x93f279 */
    c->eip = 0x93f26eu; recomp_jump(c, 0x93f270u); return;
}
__attribute__((noinline)) void fn_0093f270(X86 *RECOMP_CTX c) {
    {   /* 0093f270 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f271 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f276u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x93f271u; recomp_jump(c, 0x93f276u); return;
}
__attribute__((noinline)) void fn_0093f276(X86 *RECOMP_CTX c) {
    {   /* 0093f276 ADD ESP,0x4 */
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
    c->eip = 0x93f276u; recomp_jump(c, 0x93f279u); return;
}
__attribute__((noinline)) void fn_0093f279(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0093f279 MOV EAX,ESI */
    {   /* 0093f27b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093f27c RET 0x4 */
}
__attribute__((noinline)) void fn_0093f280(X86 *RECOMP_CTX c) {
    {   /* 0093f280 SUB ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0093f283 MOV EAX,dword ptr [ESP + 0x2c] */
    fpush(c, (double)rdf32((c->r[0] + 0xcu)));  /* 0093f287 FLD float ptr [EAX + 0xc] */
    {   /* 0093f28a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f28b FMUL float ptr [ECX + 0x4] */
        double v_ = (double)rdf32((c->r[1] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f28e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    { const uint32_t left_ = rd32(c->r[0]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[1]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f293 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f29b FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f29d FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[1]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f2ac FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f2b4 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f2b6 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f2c6 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32(c->r[1]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f2cd FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f2cf FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[0] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f2df FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f2e6 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f2e8 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f2f8 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0xcu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f300 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f302 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f312 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f31a FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f31c FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f32c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f333 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f335 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x20u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x10u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f345 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f34d FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f34f FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x20u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f35f FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0093f367 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[1] = 0x9u;  /* 0093f36b MOV ECX,0x9 */
    c->r[6] = (c->r[4] + 0x8u);  /* 0093f370 LEA ESI,dword ptr [ESP + 0x8] */
    {   /* 0093f374 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = c->r[0];  /* 0093f376 MOV EDI,EAX */
    {   /* 0093f378 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    rep_movsd(c);  /* 0093f37c MOVSD.REP */
    {   /* 0093f37e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093f37f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093f380 ADD ESP,0x24 */
        uint32_t a_ = c->r[4], b_ = 0x24u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093f383 RET 0x8 */
}
__attribute__((noinline)) void fn_0093f390(X86 *RECOMP_CTX c) {
    {   /* 0093f390 SUB ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 0093f393 FLD float ptr [ESP + 0x4c] */
    {   /* 0093f397 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f398 FMUL float ptr [0x9fe874] */
        double v_ = (double)rdf32(0x9fe874u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f39e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0093f39f MOV EDI,ECX */
    {   /* 0093f3a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));  /* 0093f3a2 FST float ptr [ESP + 0x58] */
    c->r[0] = (c->r[4] + 0x30u);  /* 0093f3a6 LEA EAX,dword ptr [ESP + 0x30] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 0093f3aa FCOS */
    {   /* 0093f3ac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0093f3ad LEA ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0093f3b1 MOV dword ptr [ESP + 0x14],0x0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 0093f3b9 MOV dword ptr [ESP + 0x1c],0x0 */
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 0093f3c1 MOV dword ptr [ESP + 0x20],0x3f800000 */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0093f3c9 MOV dword ptr [ESP + 0x24],0x0 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 0093f3d1 MOV dword ptr [ESP + 0x2c],0x0 */
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 0093f3d9 FLD float ptr [ESP + 0x5c] */
    fset(c, 0, fx87_exact(c, sin(ST(c, 0))));  /* 0093f3dd FSIN */
    fpush_st(c, 1);  /* 0093f3df FLD ST1 */
    {   /* 0093f3e1 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 0093f3e5 FLD ST0 */
    fset(c, 0, -(ST(c, 0)));  /* 0093f3e7 FCHS */
    {   /* 0093f3e9 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f3ed FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f3f1 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f3f5 CALL 0x93f280 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f3fau);
        recomp_call(c, 0x93f280u);
    }
    c->eip = 0x93f3f5u; recomp_jump(c, 0x93f3fau); return;
}
__attribute__((noinline)) void fn_0093f3fa(X86 *RECOMP_CTX c) {
    c->r[1] = 0x9u;  /* 0093f3fa MOV ECX,0x9 */
    c->r[6] = c->r[0];  /* 0093f3ff MOV ESI,EAX */
    rep_movsd(c);  /* 0093f401 MOVSD.REP */
    {   /* 0093f403 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093f404 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093f405 ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093f408 RET 0x4 */
}
__attribute__((noinline)) void fn_0093f410(X86 *RECOMP_CTX c) {
    {   /* 0093f410 SUB ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 0093f413 FLD float ptr [ESP + 0x4c] */
    {   /* 0093f417 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f418 FMUL float ptr [0x9fe874] */
        double v_ = (double)rdf32(0x9fe874u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f41e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0093f41f MOV EDI,ECX */
    {   /* 0093f421 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));  /* 0093f422 FST float ptr [ESP + 0x58] */
    c->r[0] = (c->r[4] + 0x30u);  /* 0093f426 LEA EAX,dword ptr [ESP + 0x30] */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 0093f42a FCOS */
    {   /* 0093f42c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0093f42d LEA ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0093f431 MOV dword ptr [ESP + 0x24],0x0 */
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 0093f439 FLD float ptr [ESP + 0x5c] */
    fset(c, 0, fx87_exact(c, sin(ST(c, 0))));  /* 0093f43d FSIN */
    { const uint32_t left_ = rd32((c->r[4] + 0x60u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9fe874u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush_st(c, 0);  /* 0093f449 FLD ST0 */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 0093f44b FCOS */
    fxch(c, 1);  /* 0093f44d FXCH ST0,ST1 */
    fset(c, 0, fx87_exact(c, sin(ST(c, 0))));  /* 0093f44f FSIN */
    {   /* 0093f451 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 0093f455 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0093f457 FMUL ST3 */
    {   /* 0093f459 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 0093f45d FLD float ptr [ESP + 0x5c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0093f461 FMUL ST3 */
    {   /* 0093f463 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 1);  /* 0093f467 FLD ST1 */
    fset(c, 0, -(ST(c, 0)));  /* 0093f469 FCHS */
    {   /* 0093f46b FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 0093f46f FLD float ptr [ESP + 0x5c] */
    fset(c, 0, -(ST(c, 0)));  /* 0093f473 FCHS */
    {   /* 0093f475 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));  /* 0093f479 FST float ptr [ESP + 0x20] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0093f47d FMUL ST1 */
    {   /* 0093f47f FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 0093f483 FLD float ptr [ESP + 0x5c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0093f487 FMUL ST1 */
    {   /* 0093f489 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0093f48d FSTP ST0 */
    {   /* 0093f48f FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f493 CALL 0x93f280 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f498u);
        recomp_call(c, 0x93f280u);
    }
    c->eip = 0x93f493u; recomp_jump(c, 0x93f498u); return;
}
__attribute__((noinline)) void fn_0093f498(X86 *RECOMP_CTX c) {
    c->r[1] = 0x9u;  /* 0093f498 MOV ECX,0x9 */
    c->r[6] = c->r[0];  /* 0093f49d MOV ESI,EAX */
    rep_movsd(c);  /* 0093f49f MOVSD.REP */
    {   /* 0093f4a1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093f4a2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093f4a3 ADD ESP,0x48 */
        uint32_t a_ = c->r[4], b_ = 0x48u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093f4a6 RET 0x8 */
}
__attribute__((noinline)) void fn_0093f4b0(X86 *RECOMP_CTX c) {
    {   /* 0093f4b0 SUB ESP,0x58 */
        uint32_t a_ = c->r[4], b_ = 0x58u;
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
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 0093f4b3 FLD float ptr [ESP + 0x5c] */
    {   /* 0093f4b7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f4b8 FMUL float ptr [0x9fe874] */
        double v_ = (double)rdf32(0x9fe874u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f4be PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0093f4bf MOV EDI,ECX */
    {   /* 0093f4c1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_st(c, 0);  /* 0093f4c2 FLD ST0 */
    c->r[0] = (c->r[4] + 0x40u);  /* 0093f4c4 LEA EAX,dword ptr [ESP + 0x40] */
    fset(c, 0, fx87_exact(c, sin(ST(c, 0))));  /* 0093f4c8 FSIN */
    {   /* 0093f4ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0093f4cb LEA ECX,dword ptr [ESP + 0x20] */
    fxch(c, 1);  /* 0093f4cf FXCH ST0,ST1 */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 0093f4d1 FCOS */
    {   /* 0093f4d3 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0093f4d7 FLD float ptr [0x9eb4e0] */
    {   /* 0093f4dd FSUB float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093f4e1 FSTP float ptr [ESP + 0x6c] */
        wrf32((c->r[4] + 0x6cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x70u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x70u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f4ed FMUL float ptr [ESP + 0x6c] */
        double v_ = (double)rdf32((c->r[4] + 0x6cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f4f1 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093f4f5 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x74u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x70u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f501 FMUL float ptr [ESP + 0x6c] */
        double v_ = (double)rdf32((c->r[4] + 0x6cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x78u)));  /* 0093f505 FLD float ptr [ESP + 0x78] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0093f509 FMUL ST2 */
    fpush_st(c, 0);  /* 0093f50b FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 0093f50d FADD ST2 */
    {   /* 0093f50f FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x78u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x70u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f51b FMUL float ptr [ESP + 0x6c] */
        double v_ = (double)rdf32((c->r[4] + 0x6cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f51f FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x74u)));  /* 0093f523 FLD float ptr [ESP + 0x74] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0093f527 FMUL ST3 */
    {   /* 0093f529 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x18u)));  /* 0093f52d FLD float ptr [ESP + 0x18] */
    {   /* 0093f531 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093f535 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0093f539 FXCH ST0,ST1 */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0093f53b FSUB ST1 */
    {   /* 0093f53d FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0093f541 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x74u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x74u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f54b FMUL float ptr [ESP + 0x6c] */
        double v_ = (double)rdf32((c->r[4] + 0x6cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f54f FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093f553 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x78u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x74u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f55f FMUL float ptr [ESP + 0x6c] */
        double v_ = (double)rdf32((c->r[4] + 0x6cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f563 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f567 FMUL float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0093f56b FLD float ptr [ESP + 0x1c] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0093f56f FADD ST1 */
    {   /* 0093f571 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0093f57d FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0093f581 FLD float ptr [ESP + 0x1c] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0093f585 FSUB ST1 */
    {   /* 0093f587 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0093f58b FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x78u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x78u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f595 FMUL float ptr [ESP + 0x6c] */
        double v_ = (double)rdf32((c->r[4] + 0x6cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f599 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093f59d FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f5a1 CALL 0x93f280 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f5a6u);
        recomp_call(c, 0x93f280u);
    }
    c->eip = 0x93f5a1u; recomp_jump(c, 0x93f5a6u); return;
}
__attribute__((noinline)) void fn_0093f5a6(X86 *RECOMP_CTX c) {
    c->r[1] = 0x9u;  /* 0093f5a6 MOV ECX,0x9 */
    c->r[6] = c->r[0];  /* 0093f5ab MOV ESI,EAX */
    rep_movsd(c);  /* 0093f5ad MOVSD.REP */
    {   /* 0093f5af POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093f5b0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093f5b1 ADD ESP,0x58 */
        uint32_t a_ = c->r[4], b_ = 0x58u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0093f5b4 RET 0x10 */
}
__attribute__((noinline)) void fn_0093f5c0(X86 *RECOMP_CTX c) {
    {   /* 0093f5c0 SUB ESP,0x10 */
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
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9fe874u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush_st(c, 0);  /* 0093f5cd FLD ST0 */
    fset(c, 0, fx87_exact(c, sin(ST(c, 0))));  /* 0093f5cf FSIN */
    fxch(c, 1);  /* 0093f5d1 FXCH ST0,ST1 */
    fset(c, 0, fx87_exact(c, cos(ST(c, 0))));  /* 0093f5d3 FCOS */
    {   /* 0093f5d5 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0093f5d8 FLD float ptr [0x9eb4e0] */
    {   /* 0093f5de FSUB float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093f5e1 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f5ed FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f5f1 FADD float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093f5f4 FSTP float ptr [ECX] */
        wrf32(c->r[1], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f5fe FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0093f602 FLD float ptr [ESP + 0x20] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0093f606 FMUL ST2 */
    fpush_st(c, 0);  /* 0093f608 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 2)));  /* 0093f60a FADD ST2 */
    {   /* 0093f60c FSTP float ptr [ECX + 0x4] */
        wrf32((c->r[1] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f617 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f61b FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 0093f61f FLD float ptr [ESP + 0x1c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0093f623 FMUL ST3 */
    {   /* 0093f625 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0093f629 FLD float ptr [ESP + 0x8] */
    {   /* 0093f62d FSUB float ptr [ESP + 0x4] */
        double v_ = (double)rdf32((c->r[4] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093f631 FSTP float ptr [ECX + 0x8] */
        wrf32((c->r[1] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0093f634 FXCH ST0,ST1 */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0093f636 FSUB ST1 */
    {   /* 0093f638 FSTP float ptr [ECX + 0xc] */
        wrf32((c->r[1] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0093f63b FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f645 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f649 FADD float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093f64c FSTP float ptr [ECX + 0x10] */
        wrf32((c->r[1] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f657 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f65b FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f65f FMUL float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0093f663 FLD float ptr [ESP + 0xc] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0093f667 FADD ST1 */
    {   /* 0093f669 FSTP float ptr [ECX + 0x14] */
        wrf32((c->r[1] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0093f674 FSTP float ptr [ECX + 0x18] */
        wrf32((c->r[1] + 0x18u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0093f677 FLD float ptr [ESP + 0xc] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0093f67b FSUB ST1 */
    {   /* 0093f67d FSTP float ptr [ECX + 0x1c] */
        wrf32((c->r[1] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0093f680 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f68a FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f68e FADD float ptr [ESP] */
        double v_ = (double)rdf32(c->r[4]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093f691 FSTP float ptr [ECX + 0x20] */
        wrf32((c->r[1] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f694 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0093f697 RET 0x10 */
}
__attribute__((noinline)) void fn_0093f6a0(X86 *RECOMP_CTX c) {
    {   /* 0093f6a0 SUB ESP,0x18 */
        uint32_t a_ = c->r[4], b_ = 0x18u;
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
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0093f6a3 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0093f6a7 MOV ECX,dword ptr [ESP + 0x24] */
    fpush(c, (double)rdf32(c->r[1]));  /* 0093f6ab FLD float ptr [ECX] */
    {   /* 0093f6ad FSUB float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[1] + 0x4u)));  /* 0093f6af FLD float ptr [ECX + 0x4] */
    {   /* 0093f6b2 FSUB float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[1] + 0x8u)));  /* 0093f6b5 FLD float ptr [ECX + 0x8] */
    {   /* 0093f6b8 FSUB float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093f6bb FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0093f6bf FXCH ST0,ST1 */
    {   /* 0093f6c1 FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f6c5 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f6c8 FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093f6cc FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093f6d8 FADD float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32(c->r[4]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0093f6e7 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 0093f6eb FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f6ed FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f6f0 FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f6f3 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093f6f6 RET */
}
__attribute__((noinline)) void fn_0093f700(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0093f700 FLD float ptr [0xa60f94] */
    {   /* 0093f706 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0093f707 MOV ESI,ECX */
    fpush(c, (double)rdf32(c->r[6]));  /* 0093f709 FLD float ptr [ESI] */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0093f70b FLD float ptr [ESP + 0x8] */
    fpush_st(c, 0);  /* 0093f70f FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 2)));  /* 0093f711 FSUB ST2 */
    fset(c, 0, fabs(ST(c, 0)));  /* 0093f713 FABS */
    {   /* 0093f715 FCOMP float ptr [0xa6023c] */
        fcom(c, ST(c, 0), (double)rdf32(0xa6023cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093f71b FNSTSW AX */
    {   /* 0093f71d TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93f720u; recomp_jump(c, 0x93f73bu); return; }  /* 0093f720 JNE 0x93f73b */
    c->eip = 0x93f720u; recomp_jump(c, 0x93f722u); return;
}
__attribute__((noinline)) void fn_0093f722(X86 *RECOMP_CTX c) {
    fcom(c, ST(c, 0), ST(c, 1));  /* 0093f722 FCOM ST1 */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093f724 FNSTSW AX */
    {   /* 0093f726 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x93f729u; recomp_jump(c, 0x93f733u); return; }  /* 0093f729 JP 0x93f733 */
    c->eip = 0x93f729u; recomp_jump(c, 0x93f72bu); return;
}
__attribute__((noinline)) void fn_0093f72b(X86 *RECOMP_CTX c) {
    {   /* 0093f72b FADD float ptr [0xad2de8] */
        double v_ = (double)rdf32(0xad2de8u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x93f731u; recomp_jump(c, 0x93f73bu); return;  /* 0093f731 JMP 0x93f73b */
}
__attribute__((noinline)) void fn_0093f733(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad2de8u));  /* 0093f733 FLD float ptr [0xad2de8] */
    {   /* 0093f739 FADDP ST2 */
        fset(c, 2, fx87(c, ST(c, 2) + ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x93f739u; recomp_jump(c, 0x93f73bu); return;
}
__attribute__((noinline)) void fn_0093f73b(X86 *RECOMP_CTX c) {
    {   /* 0093f73b FSUBRP ST1 */
        fset(c, 1, fx87(c, ST(c, 0) - ST(c, 1)));
        fdrop(c);
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0093f73d FABS */
    wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));  /* 0093f73f FST float ptr [ESP + 0x8] */
    {   /* 0093f743 FCOMP float ptr [ESI + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093f746 FNSTSW AX */
    {   /* 0093f748 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x93f74bu; recomp_jump(c, 0x93f798u); return; }  /* 0093f74b JP 0x93f798 */
    c->eip = 0x93f74bu; recomp_jump(c, 0x93f74du); return;
}
__attribute__((noinline)) void fn_0093f74d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0xcu)));  /* 0093f74d FLD float ptr [ESI + 0xc] */
    {   /* 0093f750 FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));  /* 0093f754 FST float ptr [ESP + 0xc] */
    {   /* 0093f758 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093f75e FNSTSW AX */
    {   /* 0093f760 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93f763u; recomp_jump(c, 0x93f798u); return; }  /* 0093f763 JNE 0x93f798 */
    c->eip = 0x93f763u; recomp_jump(c, 0x93f765u); return;
}
__attribute__((noinline)) void fn_0093f765(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0093f765 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0093f767 FLD float ptr [ESP + 0x8] */
    {   /* 0093f76b FDIV float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0093f76e FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush(c, (double)rdf32((c->r[6] + 0x8u)));  /* 0093f774 FLD float ptr [ESI + 0x8] */
    {   /* 0093f777 CALL 0x963500 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f77cu);
        recomp_call(c, 0x963500u);
    }
    c->eip = 0x93f777u; recomp_jump(c, 0x93f77cu); return;
}
__attribute__((noinline)) void fn_0093f77c(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));  /* 0093f77c FST float ptr [ESP + 0x8] */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0093f780 FLD float ptr [ESP + 0xc] */
    {   /* 0093f784 FDIV float ptr [ESI + 0xc] */
        double v_ = (double)rdf32((c->r[6] + 0xcu));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    fpush(c, (double)rdf32((c->r[6] + 0x10u)));  /* 0093f787 FLD float ptr [ESI + 0x10] */
    {   /* 0093f78a CALL 0x963500 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f78fu);
        recomp_call(c, 0x963500u);
    }
    c->eip = 0x93f78au; recomp_jump(c, 0x93f78fu); return;
}
__attribute__((noinline)) void fn_0093f78f(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));  /* 0093f78f FST float ptr [ESP + 0x8] */
    {   /* 0093f793 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093f795 FMUL float ptr [ESI + 0x14] */
        double v_ = (double)rdf32((c->r[6] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->eip = 0x93f795u; recomp_jump(c, 0x93f798u); return;
}
__attribute__((noinline)) void fn_0093f798(X86 *RECOMP_CTX c) {
    {   /* 0093f798 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093f799 RET 0x8 */
}
__attribute__((noinline)) void fn_0093f7a0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0093f7a0 MOV EAX,ECX */
    {   /* 0093f7a2 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0093f7a4 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 0093f7a7 MOV dword ptr [EAX + 0x4],ECX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0093f7aa MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 0093f7ac MOV dword ptr [EAX + 0x14],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 0093f7af MOV dword ptr [EAX + 0x10],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[1]));  /* 0093f7b2 MOV dword ptr [EAX + 0xc],ECX */
    c->r[2] = 0x3f800000u;  /* 0093f7b5 MOV EDX,0x3f800000 */
    wr32((c->r[0] + 0x1cu), (uint32_t)(c->r[2]));  /* 0093f7ba MOV dword ptr [EAX + 0x1c],EDX */
    wr32((c->r[0] + 0x20u), (uint32_t)(c->r[1]));  /* 0093f7bd MOV dword ptr [EAX + 0x20],ECX */
    wr32((c->r[0] + 0x24u), (uint32_t)(c->r[1]));  /* 0093f7c0 MOV dword ptr [EAX + 0x24],ECX */
    wr32((c->r[0] + 0x28u), (uint32_t)(c->r[1]));  /* 0093f7c3 MOV dword ptr [EAX + 0x28],ECX */
    wr32((c->r[0] + 0x2cu), (uint32_t)(c->r[2]));  /* 0093f7c6 MOV dword ptr [EAX + 0x2c],EDX */
    wr32((c->r[0] + 0x30u), (uint32_t)(c->r[1]));  /* 0093f7c9 MOV dword ptr [EAX + 0x30],ECX */
    wr32((c->r[0] + 0x34u), (uint32_t)(c->r[1]));  /* 0093f7cc MOV dword ptr [EAX + 0x34],ECX */
    wr32((c->r[0] + 0x38u), (uint32_t)(c->r[1]));  /* 0093f7cf MOV dword ptr [EAX + 0x38],ECX */
    wr32((c->r[0] + 0x3cu), (uint32_t)(c->r[2]));  /* 0093f7d2 MOV dword ptr [EAX + 0x3c],EDX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093f7d5 RET */
}
__attribute__((noinline)) void fn_0093f7e0(X86 *RECOMP_CTX c) {
    {   /* 0093f7e0 SUB ESP,0xc */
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
    {   /* 0093f7e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0093f7e4 MOV EDI,ECX */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[7] + 0x20u))) & 0xffffu);  /* 0093f7e6 MOV AX,word ptr [EDI + 0x20] */
    {   /* 0093f7ea CMP AX,0x2 */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x93f7eeu; recomp_jump(c, 0x93f955u); return; }  /* 0093f7ee JB 0x93f955 */
    c->eip = 0x93f7eeu; recomp_jump(c, 0x93f7f4u); return;
}
__attribute__((noinline)) void fn_0093f7f4(X86 *RECOMP_CTX c) {
    {   /* 0093f7f4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f7f5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f7f6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)((uint16_t)c->r[0]);  /* 0093f7f7 MOVZX ESI,AX */
    {   /* 0093f7fa TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0093f7fc MOV dword ptr [ESP + 0x18],ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0093f800 MOV dword ptr [ESP + 0x14],ESI */
    if (!c->eflags_zf) { c->eip = 0x93f804u; recomp_jump(c, 0x93f810u); return; }  /* 0093f804 JNE 0x93f810 */
    c->eip = 0x93f804u; recomp_jump(c, 0x93f806u); return;
}
__attribute__((noinline)) void fn_0093f806(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(0x3f800000u));  /* 0093f806 MOV dword ptr [ESP + 0x10],0x3f800000 */
    c->eip = 0x93f80eu; recomp_jump(c, 0x93f81cu); return;  /* 0093f80e JMP 0x93f81c */
}
__attribute__((noinline)) void fn_0093f810(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0093f810 FILD dword ptr [ESP + 0x18] */
    {   /* 0093f814 FIDIV dword ptr [ESP + 0x14] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    {   /* 0093f818 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x93f818u; recomp_jump(c, 0x93f81cu); return;
}
__attribute__((noinline)) void fn_0093f81c(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[7] + 0x1cu));  /* 0093f81c MOV EBP,dword ptr [EDI + 0x1c] */
    {   /* 0093f81f ADD ESI,0x2 */
        uint32_t a_ = c->r[6], b_ = 0x2u;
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
    {   /* 0093f822 DEC EBP */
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
    c->r[6] = imul2_32_f(c, c->r[6], c->r[5]);  /* 0093f823 IMUL ESI,EBP */
    c->r[6] = shl32_f(c, c->r[6], 0x1u);  /* 0093f826 SHL ESI,0x1 */
    c->r[0] = (c->r[6] + c->r[6]);  /* 0093f828 LEA EAX,dword ptr [ESI + ESI*0x1] */
    {   /* 0093f82b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f82c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f831u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x93f82cu; recomp_jump(c, 0x93f831u); return;
}
__attribute__((noinline)) void fn_0093f831(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0093f831 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0093f835 ADD ESP,0x4 */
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
    {   /* 0093f838 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 0093f839 MOV EBX,EAX */
    {   /* 0093f83b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f83c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0093f83d MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0093f841 CALL 0x945a40 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f846u);
        recomp_call(c, 0x945a40u);
    }
    c->eip = 0x93f841u; recomp_jump(c, 0x93f846u); return;
}
__attribute__((noinline)) void fn_0093f846(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0093f846 FLD float ptr [0xa60f94] */
    {   /* 0093f84c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f84e TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93f850u; recomp_jump(c, 0x93f948u); return; }  /* 0093f850 JLE 0x93f948 */
    c->eip = 0x93f850u; recomp_jump(c, 0x93f856u); return;
}
__attribute__((noinline)) void fn_0093f856(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 0093f856 MOV dword ptr [ESP + 0x18],EBP */
    c->r[3] = c->r[3];  /* 0093f85a LEA EBX,dword ptr [EBX] */
    c->eip = 0x93f85au; recomp_jump(c, 0x93f860u); return;
}
__attribute__((noinline)) void fn_0093f860(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 0093f860 FLD ST0 */
    {   /* 0093f862 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f867u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x93f862u; recomp_jump(c, 0x93f867u); return;
}
__attribute__((noinline)) void fn_0093f867(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 0093f867 FLD ST0 */
    c->r[5] = c->r[0];  /* 0093f869 MOV EBP,EAX */
    {   /* 0093f86b CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f870u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x93f86bu; recomp_jump(c, 0x93f870u); return;
}
__attribute__((noinline)) void fn_0093f870(X86 *RECOMP_CTX c) {
    {   /* 0093f870 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093f874 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[7] + 0x24u))) & 0xffffu);  /* 0093f876 MOV DX,word ptr [EDI + 0x24] */
    {   /* 0093f87a ADD DX,AX */
        uint32_t a_ = (uint16_t)c->r[2], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[2] = (c->r[2] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f87d ADD DX,word ptr [EDI + 0x20] */
        uint32_t a_ = (uint16_t)c->r[2], b_ = rd16((c->r[7] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[2] = (c->r[2] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f881 INC EDX */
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
    wr16((c->r[3] + c->r[6] * 2u), (uint16_t)((uint16_t)c->r[2]));  /* 0093f882 MOV word ptr [EBX + ESI*0x2],DX */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[7] + 0x24u))) & 0xffffu);  /* 0093f886 MOV CX,word ptr [EDI + 0x24] */
    {   /* 0093f88a ADD CX,AX */
        uint32_t a_ = (uint16_t)c->r[1], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[1] = (c->r[1] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0093f88d MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0093f891 INC ESI */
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
    wr16((c->r[3] + c->r[6] * 2u), (uint16_t)((uint16_t)c->r[1]));  /* 0093f892 MOV word ptr [EBX + ESI*0x2],CX */
    {   /* 0093f896 INC ESI */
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
    {   /* 0093f897 CMP EAX,0x1 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93f89au; recomp_jump(c, 0x93f8d6u); return; }  /* 0093f89a JLE 0x93f8d6 */
    c->eip = 0x93f89au; recomp_jump(c, 0x93f89cu); return;
}
__attribute__((noinline)) void fn_0093f89c(X86 *RECOMP_CTX c) {
    {   /* 0093f89c DEC EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093f89d MOV dword ptr [ESP + 0x20],EAX */
    c->eip = 0x93f89du; recomp_jump(c, 0x93f8a1u); return;
}
__attribute__((noinline)) void fn_0093f8a1(X86 *RECOMP_CTX c) {
    fpush_st(c, 0);  /* 0093f8a1 FLD ST0 */
    {   /* 0093f8a3 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f8a8u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x93f8a3u; recomp_jump(c, 0x93f8a8u); return;
}
__attribute__((noinline)) void fn_0093f8a8(X86 *RECOMP_CTX c) {
    {   /* 0093f8a8 FADD float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093f8ac XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[7] + 0x24u))) & 0xffffu);  /* 0093f8ae MOV DX,word ptr [EDI + 0x24] */
    {   /* 0093f8b2 ADD DX,AX */
        uint32_t a_ = (uint16_t)c->r[2], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[2] = (c->r[2] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f8b5 ADD DX,word ptr [EDI + 0x20] */
        uint32_t a_ = (uint16_t)c->r[2], b_ = rd16((c->r[7] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[2] = (c->r[2] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f8b9 INC EDX */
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
    wr16((c->r[3] + c->r[6] * 2u), (uint16_t)((uint16_t)c->r[2]));  /* 0093f8ba MOV word ptr [EBX + ESI*0x2],DX */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[7] + 0x24u))) & 0xffffu);  /* 0093f8be MOV CX,word ptr [EDI + 0x24] */
    {   /* 0093f8c2 ADD CX,AX */
        uint32_t a_ = (uint16_t)c->r[1], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[1] = (c->r[1] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0093f8c5 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0093f8c9 INC ESI */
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
    wr16((c->r[3] + c->r[6] * 2u), (uint16_t)((uint16_t)c->r[1]));  /* 0093f8ca MOV word ptr [EBX + ESI*0x2],CX */
    {   /* 0093f8ce INC ESI */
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
    {   /* 0093f8cf DEC EAX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0093f8d0 MOV dword ptr [ESP + 0x20],EAX */
    if (!c->eflags_zf) { c->eip = 0x93f8d4u; recomp_jump(c, 0x93f8a1u); return; }  /* 0093f8d4 JNE 0x93f8a1 */
    c->eip = 0x93f8d4u; recomp_jump(c, 0x93f8d6u); return;
}
__attribute__((noinline)) void fn_0093f8d6(X86 *RECOMP_CTX c) {
    {   /* 0093f8d6 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fdrop(c);  /* 0093f8d8 FSTP ST0 */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[7] + 0x20u))) & 0xffffu);  /* 0093f8da MOV DX,word ptr [EDI + 0x20] */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((shl16_f(c, (uint16_t)c->r[2], 0x1u)) & 0xffffu);  /* 0093f8de SHL DX,0x1 */
    {   /* 0093f8e1 ADD DX,word ptr [EDI + 0x24] */
        uint32_t a_ = (uint16_t)c->r[2], b_ = rd16((c->r[7] + 0x24u));
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[2] = (c->r[2] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f8e5 INC ESI */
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
    c->r[0] = (c->r[2] + c->r[5] + 0x1u);  /* 0093f8e6 LEA EAX,dword ptr [EDX + EBP*0x1 + 0x1] */
    wr16((c->r[3] + c->r[6] * 2u + 0xfffffffeu), (uint16_t)((uint16_t)c->r[0]));  /* 0093f8ea MOV word ptr [EBX + ESI*0x2 + -0x2],AX */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[7] + 0x24u))) & 0xffffu);  /* 0093f8ef MOV CX,word ptr [EDI + 0x24] */
    {   /* 0093f8f3 ADD CX,BP */
        uint32_t a_ = (uint16_t)c->r[1], b_ = (uint16_t)c->r[5];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[1] = (c->r[1] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f8f6 ADD CX,word ptr [EDI + 0x20] */
        uint32_t a_ = (uint16_t)c->r[1], b_ = rd16((c->r[7] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[1] = (c->r[1] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f8fa INC ESI */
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
    wr16((c->r[3] + c->r[6] * 2u + 0xfffffffeu), (uint16_t)((uint16_t)c->r[1]));  /* 0093f8fb MOV word ptr [EBX + ESI*0x2 + -0x2],CX */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[7] + 0x20u))) & 0xffffu);  /* 0093f900 MOV AX,word ptr [EDI + 0x20] */
    c->r[2] = (uint32_t)((uint16_t)c->r[0]);  /* 0093f904 MOVZX EDX,AX */
    c->r[1] = (c->r[2] + c->r[5] + 0x1u);  /* 0093f907 LEA ECX,dword ptr [EDX + EBP*0x1 + 0x1] */
    {   /* 0093f90b XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[7] + 0x24u))) & 0xffffu);  /* 0093f90d MOV DX,word ptr [EDI + 0x24] */
    {   /* 0093f911 ADD DX,AX */
        uint32_t a_ = (uint16_t)c->r[2], b_ = (uint16_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[2] = (c->r[2] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0093f914 MOV dword ptr [ESP + 0x20],ECX */
    {   /* 0093f918 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f91a INC ESI */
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0093f91b FILD dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[2] + c->r[5] + 0x1u);  /* 0093f91f LEA EAX,dword ptr [EDX + EBP*0x1 + 0x1] */
    wr16((c->r[3] + c->r[6] * 2u + 0xfffffffeu), (uint16_t)((uint16_t)c->r[0]));  /* 0093f923 MOV word ptr [EBX + ESI*0x2 + -0x2],AX */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[7] + 0x24u))) & 0xffffu);  /* 0093f928 MOV CX,word ptr [EDI + 0x24] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0093f92c MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0093f930 ADD CX,BP */
        uint32_t a_ = (uint16_t)c->r[1], b_ = (uint16_t)c->r[5];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[1] = (c->r[1] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f933 ADD CX,word ptr [EDI + 0x20] */
        uint32_t a_ = (uint16_t)c->r[1], b_ = rd16((c->r[7] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[1] = (c->r[1] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f937 INC ECX */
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
    wr16((c->r[3] + c->r[6] * 2u), (uint16_t)((uint16_t)c->r[1]));  /* 0093f938 MOV word ptr [EBX + ESI*0x2],CX */
    {   /* 0093f93c INC ESI */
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
    {   /* 0093f93d DEC EAX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0093f93e MOV dword ptr [ESP + 0x18],EAX */
    if (!c->eflags_zf) { c->eip = 0x93f942u; recomp_jump(c, 0x93f860u); return; }  /* 0093f942 JNE 0x93f860 */
    c->eip = 0x93f942u; recomp_jump(c, 0x93f948u); return;
}
__attribute__((noinline)) void fn_0093f948(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0093f948 MOV EAX,dword ptr [ESP + 0x24] */
    fdrop(c);  /* 0093f94c FSTP ST0 */
    {   /* 0093f94e INC word ptr [EAX + 0x26] */
        uint32_t ad_ = (c->r[0] + 0x26u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f952 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093f953 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093f954 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x93f954u; recomp_jump(c, 0x93f955u); return;
}
__attribute__((noinline)) void fn_0093f955(X86 *RECOMP_CTX c) {
    {   /* 0093f955 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093f956 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093f959 RET 0x8 */
}
__attribute__((noinline)) void fn_0093f960(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0093f960 FLD float ptr [ESP + 0x8] */
    {   /* 0093f964 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f965 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb53d94u);  /* 0093f966 MOV ESI,dword ptr [0xb53d94] */
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 0093f96c MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 0093f96f XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f971 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93f973u; recomp_jump(c, 0x93f99au); return; }  /* 0093f973 JNE 0x93f99a */
    c->eip = 0x93f973u; recomp_jump(c, 0x93f975u); return;
}
__attribute__((noinline)) void fn_0093f975(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0093f975 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0093f979 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = 0x1u;  /* 0093f97b MOV EDX,0x1 */
    if (c->eflags_zf) { c->eip = 0x93f980u; recomp_jump(c, 0x93f99au); return; }  /* 0093f980 JE 0x93f99a */
    c->eip = 0x93f980u; recomp_jump(c, 0x93f982u); return;
}
__attribute__((noinline)) void fn_0093f982(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0093f982 MOV ECX,dword ptr [EAX] */
    {   /* 0093f984 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93f986u; recomp_jump(c, 0x93f995u); return; }  /* 0093f986 JE 0x93f995 */
    c->eip = 0x93f986u; recomp_jump(c, 0x93f988u); return;
}
__attribute__((noinline)) void fn_0093f988(X86 *RECOMP_CTX c) {
    {   /* 0093f988 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93f98au; recomp_jump(c, 0x93f995u); return; }  /* 0093f98a JGE 0x93f995 */
    c->eip = 0x93f98au; recomp_jump(c, 0x93f98cu); return;
}
__attribute__((noinline)) void fn_0093f98c(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0093f98c MOV EAX,ECX */
    {   /* 0093f98e INC EDX */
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
    {   /* 0093f98f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93f991u; recomp_jump(c, 0x93f982u); return; }  /* 0093f991 JNE 0x93f982 */
    c->eip = 0x93f991u; recomp_jump(c, 0x93f993u); return;
}
__attribute__((noinline)) void fn_0093f993(X86 *RECOMP_CTX c) {
    c->eip = 0x93f993u; recomp_jump(c, 0x93f99au); return;  /* 0093f993 JMP 0x93f99a */
}
__attribute__((noinline)) void fn_0093f995(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0093f995 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0093f997 FLD float ptr [EAX + 0x4] */
    c->eip = 0x93f997u; recomp_jump(c, 0x93f99au); return;
}
__attribute__((noinline)) void fn_0093f99a(X86 *RECOMP_CTX c) {
    {   /* 0093f99a FCOMP float ptr [ESI + 0x24] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x24u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093f99d FNSTSW AX */
    {   /* 0093f99f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93f9a2u; recomp_jump(c, 0x93f9c6u); return; }  /* 0093f9a2 JNE 0x93f9c6 */
    c->eip = 0x93f9a2u; recomp_jump(c, 0x93f9a4u); return;
}
__attribute__((noinline)) void fn_0093f9a4(X86 *RECOMP_CTX c) {
    {   /* 0093f9a4 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093f9a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xb53dd8u;  /* 0093f9ab MOV ECX,0xb53dd8 */
    {   /* 0093f9b0 CALL 0x93ef90 */
        c->r[4] -= 4; wr32(c->r[4], 0x93f9b5u);
        recomp_call(c, 0x93ef90u);
    }
    c->eip = 0x93f9b0u; recomp_jump(c, 0x93f9b5u); return;
}
__attribute__((noinline)) void fn_0093f9b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb53d94u);  /* 0093f9b5 MOV EAX,dword ptr [0xb53d94] */
    {   /* 0093f9ba FCOMP float ptr [EAX + 0x28] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[0] + 0x28u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093f9bd FNSTSW AX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0093f9bf MOV AL,0x1 */
    {   /* 0093f9c1 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x93f9c4u; recomp_jump(c, 0x93f9c8u); return; }  /* 0093f9c4 JNP 0x93f9c8 */
    c->eip = 0x93f9c4u; recomp_jump(c, 0x93f9c6u); return;
}
__attribute__((noinline)) void fn_0093f9c6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 0093f9c6 MOV AL,BL */
    c->eip = 0x93f9c6u; recomp_jump(c, 0x93f9c8u); return;
}
__attribute__((noinline)) void fn_0093f9c8(X86 *RECOMP_CTX c) {
    {   /* 0093f9c8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093f9c9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093f9ca RET 0x8 */
}
__attribute__((noinline)) void fn_0093f9d0(X86 *RECOMP_CTX c) {
    {   /* 0093f9d0 SUB ESP,0x8 */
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
    {   /* 0093f9d3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0x18u));  /* 0093f9d4 MOV ESI,dword ptr [ECX + 0x18] */
    {   /* 0093f9d7 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093f9d9 CMP ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93f9dbu; recomp_jump(c, 0x93fa54u); return; }  /* 0093f9db JE 0x93fa54 */
    c->eip = 0x93f9dbu; recomp_jump(c, 0x93f9ddu); return;
}
__attribute__((noinline)) void fn_0093f9dd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 0093f9dd MOV EAX,dword ptr [ECX + 0x1c] */
    {   /* 0093f9e0 CMP EAX,0x1 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93f9e3u; recomp_jump(c, 0x93fa54u); return; }  /* 0093f9e3 JLE 0x93fa54 */
    c->eip = 0x93f9e3u; recomp_jump(c, 0x93f9e5u); return;
}
__attribute__((noinline)) void fn_0093f9e5(X86 *RECOMP_CTX c) {
    {   /* 0093f9e5 DEC EAX */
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
    {   /* 0093f9e6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[2]));  /* 0093f9e8 MOV dword ptr [ECX + 0x28],EDX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93f9ebu; recomp_jump(c, 0x93fa54u); return; }  /* 0093f9eb JLE 0x93fa54 */
    c->eip = 0x93f9ebu; recomp_jump(c, 0x93f9edu); return;
}
__attribute__((noinline)) void fn_0093f9ed(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x58u);  /* 0093f9ed LEA EAX,dword ptr [ESI + 0x58] */
    c->eip = 0x93f9edu; recomp_jump(c, 0x93f9f0u); return;
}
__attribute__((noinline)) void fn_0093f9f0(X86 *RECOMP_CTX c) {
L_0093f9f0: ;
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0093f9f0 FLD float ptr [EAX + 0x4] */
    {   /* 0093f9f3 ADD EAX,0x48 */
        uint32_t a_ = c->r[0], b_ = 0x48u;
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
    {   /* 0093f9f6 FSUB float ptr [EAX + -0x8c] */
        double v_ = (double)rdf32((c->r[0] + 0xffffff74u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0xffffffb8u)));  /* 0093f9fc FLD float ptr [EAX + -0x48] */
    {   /* 0093f9ff FSUB float ptr [EAX + -0x90] */
        double v_ = (double)rdf32((c->r[0] + 0xffffff70u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0xffffffb4u)));  /* 0093fa05 FLD float ptr [EAX + -0x4c] */
    {   /* 0093fa08 FSUB float ptr [EAX + -0x94] */
        double v_ = (double)rdf32((c->r[0] + 0xffffff6cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 1);  /* 0093fa0e FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0093fa10 FMUL ST2 */
    fpush_st(c, 3);  /* 0093fa12 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0093fa14 FMUL ST4 */
    {   /* 0093fa16 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 1);  /* 0093fa18 FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0093fa1a FMUL ST2 */
    {   /* 0093fa1c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093fa1e FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x4u));  /* 0093fa22 MOV ESI,dword ptr [ESP + 0x4] */
    fdrop(c);  /* 0093fa26 FSTP ST0 */
    c->r[6] = sar32_f(c, c->r[6], 0x1u);  /* 0093fa28 SAR ESI,0x1 */
    fdrop(c);  /* 0093fa2a FSTP ST0 */
    {   /* 0093fa2c ADD ESI,0x1fc00000 */
        uint32_t a_ = c->r[6], b_ = 0x1fc00000u;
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
    fdrop(c);  /* 0093fa32 FSTP ST0 */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[6]));  /* 0093fa34 MOV dword ptr [ESP + 0x8],ESI */
    fpush(c, (double)rdf32((c->r[0] + 0xffffff78u)));  /* 0093fa38 FLD float ptr [EAX + -0x88] */
    {   /* 0093fa3e INC EDX */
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
    {   /* 0093fa3f FADD float ptr [EAX + -0x40] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffc0u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093fa42 FMUL float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093fa46 FADD float ptr [ECX + 0x28] */
        double v_ = (double)rdf32((c->r[1] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0093fa49 FSTP float ptr [ECX + 0x28] */
        wrf32((c->r[1] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[1] + 0x1cu));  /* 0093fa4c MOV ESI,dword ptr [ECX + 0x1c] */
    {   /* 0093fa4f DEC ESI */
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
    {   /* 0093fa50 CMP EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { recomp_jump(c, 0x0093f9f0u); }  /* 0093fa52 JL 0x93f9f0 */
    c->eip = 0x93fa52u; recomp_jump(c, 0x93fa54u); return;
}
__attribute__((noinline)) void fn_0093fa54(X86 *RECOMP_CTX c) {
    {   /* 0093fa54 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093fa55 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093fa58 RET */
}
__attribute__((noinline)) void fn_0093fa60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x18u));  /* 0093fa60 MOV EAX,dword ptr [ECX + 0x18] */
    {   /* 0093fa63 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93fa65u; recomp_jump(c, 0x93faceu); return; }  /* 0093fa65 JE 0x93face */
    c->eip = 0x93fa65u; recomp_jump(c, 0x93fa67u); return;
}
__attribute__((noinline)) void fn_0093fa67(X86 *RECOMP_CTX c) {
    {   /* 0093fa67 CMP dword ptr [ECX + 0x1c],0x2 */
        uint32_t ad_ = (c->r[1] + 0x1cu);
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x93fa6bu; recomp_jump(c, 0x93faceu); return; }  /* 0093fa6b JL 0x93face */
    c->eip = 0x93fa6bu; recomp_jump(c, 0x93fa6du); return;
}
__attribute__((noinline)) void fn_0093fa6d(X86 *RECOMP_CTX c) {
    {   /* 0093fa6d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0093fa6e MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0093fa72 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[3], (uint32_t)(0x0u));  /* 0093fa73 MOV dword ptr [EBX],0x0 */
    c->r[6] = rd32((c->r[1] + 0x1cu));  /* 0093fa79 MOV ESI,dword ptr [ECX + 0x1c] */
    c->r[2] = 0x1u;  /* 0093fa7c MOV EDX,0x1 */
    {   /* 0093fa81 CMP ESI,EDX */
        uint32_t a_ = c->r[6], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93fa83u; recomp_jump(c, 0x93faabu); return; }  /* 0093fa83 JLE 0x93faab */
    c->eip = 0x93fa83u; recomp_jump(c, 0x93fa85u); return;
}
__attribute__((noinline)) void fn_0093fa85(X86 *RECOMP_CTX c) {
    {   /* 0093fa85 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[1] + 0x18u));  /* 0093fa86 MOV EDI,dword ptr [ECX + 0x18] */
    {   /* 0093fa89 ADD EDI,0x88 */
        uint32_t a_ = c->r[7], b_ = 0x88u;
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
    ;  /* 0093fa8f NOP */
    c->eip = 0x93fa8fu; recomp_jump(c, 0x93fa90u); return;
}
__attribute__((noinline)) void fn_0093fa90(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 0093fa90 FLD float ptr [ESP + 0x14] */
    {   /* 0093fa94 FCOMP float ptr [EDI] */
        fcom(c, ST(c, 0), (double)rdf32(c->r[7]));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093fa96 FNSTSW AX */
    {   /* 0093fa98 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x93fa9bu; recomp_jump(c, 0x93faa7u); return; }  /* 0093fa9b JNP 0x93faa7 */
    c->eip = 0x93fa9bu; recomp_jump(c, 0x93fa9du); return;
}
__attribute__((noinline)) void fn_0093fa9d(X86 *RECOMP_CTX c) {
    {   /* 0093fa9d INC EDX */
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
    {   /* 0093fa9e ADD EDI,0x48 */
        uint32_t a_ = c->r[7], b_ = 0x48u;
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
    {   /* 0093faa1 CMP EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x93faa3u; recomp_jump(c, 0x93fa90u); return; }  /* 0093faa3 JL 0x93fa90 */
    c->eip = 0x93faa3u; recomp_jump(c, 0x93faa5u); return;
}
__attribute__((noinline)) void fn_0093faa5(X86 *RECOMP_CTX c) {
    c->eip = 0x93faa5u; recomp_jump(c, 0x93faaau); return;  /* 0093faa5 JMP 0x93faaa */
}
__attribute__((noinline)) void fn_0093faa7(X86 *RECOMP_CTX c) {
    {   /* 0093faa7 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[3], (uint32_t)(c->r[2]));  /* 0093faa8 MOV dword ptr [EBX],EDX */
    c->eip = 0x93faa8u; recomp_jump(c, 0x93faaau); return;
}
__attribute__((noinline)) void fn_0093faaa(X86 *RECOMP_CTX c) {
    {   /* 0093faaa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x93faaau; recomp_jump(c, 0x93faabu); return;
}
__attribute__((noinline)) void fn_0093faab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0093faab MOV EAX,dword ptr [EBX] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0093faad FLD float ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[1] + 0x18u));  /* 0093fab1 MOV ECX,dword ptr [ECX + 0x18] */
    c->r[0] = (c->r[0] + c->r[0] * 8u);  /* 0093fab4 LEA EAX,dword ptr [EAX + EAX*0x8] */
    {   /* 0093fab7 FSUB float ptr [ECX + EAX*0x8 + 0x40] */
        double v_ = (double)rdf32((c->r[1] + c->r[0] * 8u + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[0] = (c->r[1] + c->r[0] * 8u);  /* 0093fabb LEA EAX,dword ptr [ECX + EAX*0x8] */
    fpush(c, (double)rdf32((c->r[0] + 0x88u)));  /* 0093fabe FLD float ptr [EAX + 0x88] */
    {   /* 0093fac4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093fac5 FSUB float ptr [EAX + 0x40] */
        double v_ = (double)rdf32((c->r[0] + 0x40u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093fac8 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 0093faca FSTP float ptr [EBX + 0x4] */
        wrf32((c->r[3] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093facd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x93facdu; recomp_jump(c, 0x93faceu); return;
}
__attribute__((noinline)) void fn_0093face(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093face RET 0x8 */
}
__attribute__((noinline)) void fn_0093fae0(X86 *RECOMP_CTX c) {
    {   /* 0093fae0 SUB ESP,0x34 */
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
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 0093fae3 MOV EAX,dword ptr [ECX + 0x1c] */
    {   /* 0093fae6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093fae7 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093fae9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0093faeb MOV dword ptr [ESP + 0xc],ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0093faef MOV dword ptr [ESP + 0x10],EDI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93faf3u; recomp_jump(c, 0x93fcbau); return; }  /* 0093faf3 JLE 0x93fcba */
    c->eip = 0x93faf3u; recomp_jump(c, 0x93faf9u); return;
}
__attribute__((noinline)) void fn_0093faf9(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x40u)));  /* 0093faf9 MOVZX EAX,word ptr [ESP + 0x40] */
    {   /* 0093fafe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093faff PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093fb00 INC EAX */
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
    {   /* 0093fb01 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x48u));  /* 0093fb02 MOV ESI,dword ptr [ESP + 0x48] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0093fb06 MOV dword ptr [ESP + 0x14],EAX */
    c->r[3] = c->r[3];  /* 0093fb0a LEA EBX,dword ptr [EBX] */
    c->eip = 0x93fb0au; recomp_jump(c, 0x93fb10u); return;
}
__attribute__((noinline)) void fn_0093fb10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0093fb10 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x4cu)));  /* 0093fb14 MOVZX EDX,word ptr [ESP + 0x4c] */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[7]);  /* 0093fb19 IMUL EAX,EDI */
    {   /* 0093fb1c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093fb1e TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0093fb20 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x93fb24u; recomp_jump(c, 0x93fca7u); return; }  /* 0093fb24 JL 0x93fca7 */
    c->eip = 0x93fb24u; recomp_jump(c, 0x93fb2au); return;
}
__attribute__((noinline)) void fn_0093fb2a(X86 *RECOMP_CTX c) {
    c->eip = 0x93fb2au; recomp_jump(c, 0x93fb30u); return;  /* 0093fb2a JMP 0x93fb30 */
}
__attribute__((noinline)) void fn_0093fb2c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0093fb2c MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x93fb2cu; recomp_jump(c, 0x93fb30u); return;
}
__attribute__((noinline)) void fn_0093fb30(X86 *RECOMP_CTX c) {
    {   /* 0093fb30 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93fb32u; recomp_jump(c, 0x93fb3fu); return; }  /* 0093fb32 JNE 0x93fb3f */
    c->eip = 0x93fb32u; recomp_jump(c, 0x93fb34u); return;
}
__attribute__((noinline)) void fn_0093fb34(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x4cu)));  /* 0093fb34 MOVZX EDX,word ptr [ESP + 0x4c] */
    c->r[2] = (c->r[2] + c->r[0] + 0xffffffffu);  /* 0093fb39 LEA EDX,dword ptr [EDX + EAX*0x1 + -0x1] */
    c->eip = 0x93fb3du; recomp_jump(c, 0x93fb43u); return;  /* 0093fb3d JMP 0x93fb43 */
}
__attribute__((noinline)) void fn_0093fb3f(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + c->r[0] + 0xffffffffu);  /* 0093fb3f LEA EDX,dword ptr [EBX + EAX*0x1 + -0x1] */
    c->eip = 0x93fb3fu; recomp_jump(c, 0x93fb43u); return;
}
__attribute__((noinline)) void fn_0093fb43(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[4] + 0x4cu)));  /* 0093fb43 MOVZX EDI,word ptr [ESP + 0x4c] */
    {   /* 0093fb48 CMP EBX,EDI */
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
    c->r[5] = (c->r[0] + 0x1u);  /* 0093fb4a LEA EBP,dword ptr [EAX + 0x1] */
    if (c->eflags_zf) { c->eip = 0x93fb4du; recomp_jump(c, 0x93fb51u); return; }  /* 0093fb4d JE 0x93fb51 */
    c->eip = 0x93fb4du; recomp_jump(c, 0x93fb4fu); return;
}
__attribute__((noinline)) void fn_0093fb4f(X86 *RECOMP_CTX c) {
    {   /* 0093fb4f ADD EBP,EBX */
        uint32_t a_ = c->r[5], b_ = c->r[3];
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
    c->eip = 0x93fb4fu; recomp_jump(c, 0x93fb51u); return;
}
__attribute__((noinline)) void fn_0093fb51(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 0093fb51 MOV EAX,dword ptr [ECX + 0x24] */
    {   /* 0093fb54 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    {   /* 0093fb56 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093fb57 MOV ECX,ESI */
    {   /* 0093fb59 ADD EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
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
    {   /* 0093fb5b CALL 0x9441a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93fb60u);
        recomp_call(c, 0x9441a0u);
    }
    c->eip = 0x93fb5bu; recomp_jump(c, 0x93fb60u); return;
}
__attribute__((noinline)) void fn_0093fb60(X86 *RECOMP_CTX c) {
    {   /* 0093fb60 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093fb61 MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0093fb63 MOV EDI,EAX */
    {   /* 0093fb65 CALL 0x9441a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93fb6au);
        recomp_call(c, 0x9441a0u);
    }
    c->eip = 0x93fb65u; recomp_jump(c, 0x93fb6au); return;
}
__attribute__((noinline)) void fn_0093fb6a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[0]));  /* 0093fb6a FLD float ptr [EAX] */
    {   /* 0093fb6c FSUB float ptr [EDI] */
        double v_ = (double)rdf32(c->r[7]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0093fb6e FLD float ptr [EAX + 0x4] */
    {   /* 0093fb71 FSUB float ptr [EDI + 0x4] */
        double v_ = (double)rdf32((c->r[7] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 0093fb74 FLD float ptr [EAX + 0x8] */
    {   /* 0093fb77 FSUB float ptr [EDI + 0x8] */
        double v_ = (double)rdf32((c->r[7] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0093fb7a MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 0093fb7e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));  /* 0093fb80 FST float ptr [ESP + 0x28] */
    {   /* 0093fb84 FMUL float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 0093fb88 FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0093fb8a FMUL ST2 */
    {   /* 0093fb8c FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 2);  /* 0093fb8e FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0093fb90 FMUL ST3 */
    {   /* 0093fb92 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0093fb94 FSQRT */
    {   /* 0093fb96 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));  /* 0093fb9c FST float ptr [ESP + 0x48] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0093fba0 FMUL ST2 */
    {   /* 0093fba2 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093fba6 FMUL float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093fbaa FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 0093fbae FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x48u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093fbb8 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { c->eip = 0x93fbbcu; recomp_jump(c, 0x93fbc4u); return; }  /* 0093fbbc JNE 0x93fbc4 */
    c->eip = 0x93fbbcu; recomp_jump(c, 0x93fbbeu); return;
}
__attribute__((noinline)) void fn_0093fbbe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0093fbbe MOV EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x93fbc2u; recomp_jump(c, 0x93fbccu); return;  /* 0093fbc2 JMP 0x93fbcc */
}
__attribute__((noinline)) void fn_0093fbc4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0xffffffffu);  /* 0093fbc4 LEA EAX,dword ptr [EDI + -0x1] */
    c->r[0] = imul2_32_f(c, c->r[0], rd32((c->r[4] + 0x14u)));  /* 0093fbc7 IMUL EAX,dword ptr [ESP + 0x14] */
    c->eip = 0x93fbc7u; recomp_jump(c, 0x93fbccu); return;
}
__attribute__((noinline)) void fn_0093fbcc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0093fbcc MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[1] + 0x1cu));  /* 0093fbd0 MOV EDX,dword ptr [ECX + 0x1c] */
    {   /* 0093fbd3 ADD EAX,EBX */
        uint32_t a_ = c->r[0], b_ = c->r[3];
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
    {   /* 0093fbd5 DEC EDX */
        uint32_t a_ = c->r[2], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093fbd6 CMP EDI,EDX */
        uint32_t a_ = c->r[7], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93fbd8u; recomp_jump(c, 0x93fbe3u); return; }  /* 0093fbd8 JNE 0x93fbe3 */
    c->eip = 0x93fbd8u; recomp_jump(c, 0x93fbdau); return;
}
__attribute__((noinline)) void fn_0093fbda(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0093fbda MOV EDX,dword ptr [ESP + 0x10] */
    c->r[7] = (c->r[3] + c->r[2]);  /* 0093fbde LEA EDI,dword ptr [EBX + EDX*0x1] */
    c->eip = 0x93fbe1u; recomp_jump(c, 0x93fbebu); return;  /* 0093fbe1 JMP 0x93fbeb */
}
__attribute__((noinline)) void fn_0093fbe3(X86 *RECOMP_CTX c) {
    {   /* 0093fbe3 INC EDI */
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
    c->r[7] = imul2_32_f(c, c->r[7], rd32((c->r[4] + 0x14u)));  /* 0093fbe4 IMUL EDI,dword ptr [ESP + 0x14] */
    {   /* 0093fbe9 ADD EDI,EBX */
        uint32_t a_ = c->r[7], b_ = c->r[3];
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
    c->eip = 0x93fbe9u; recomp_jump(c, 0x93fbebu); return;
}
__attribute__((noinline)) void fn_0093fbeb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x24u));  /* 0093fbeb MOV ECX,dword ptr [ECX + 0x24] */
    {   /* 0093fbee ADD EAX,ECX */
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
    {   /* 0093fbf0 ADD EDI,ECX */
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
    {   /* 0093fbf2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093fbf3 MOV ECX,ESI */
    {   /* 0093fbf5 CALL 0x9441a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93fbfau);
        recomp_call(c, 0x9441a0u);
    }
    c->eip = 0x93fbf5u; recomp_jump(c, 0x93fbfau); return;
}
__attribute__((noinline)) void fn_0093fbfa(X86 *RECOMP_CTX c) {
    {   /* 0093fbfa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0093fbfb MOV ECX,ESI */
    c->r[5] = c->r[0];  /* 0093fbfd MOV EBP,EAX */
    {   /* 0093fbff CALL 0x9441a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93fc04u);
        recomp_call(c, 0x9441a0u);
    }
    c->eip = 0x93fbffu; recomp_jump(c, 0x93fc04u); return;
}
__attribute__((noinline)) void fn_0093fc04(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[0]));  /* 0093fc04 FLD float ptr [EAX] */
    {   /* 0093fc06 FSUB float ptr [EBP] */
        double v_ = (double)rdf32(c->r[5]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = c->r[6];  /* 0093fc09 MOV ECX,ESI */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0093fc0b FLD float ptr [EAX + 0x4] */
    {   /* 0093fc0e FSUB float ptr [EBP + 0x4] */
        double v_ = (double)rdf32((c->r[5] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 0093fc11 FLD float ptr [EAX + 0x8] */
    c->r[0] = (c->r[4] + 0x38u);  /* 0093fc14 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 0093fc18 FSUB float ptr [EBP + 0x8] */
        double v_ = (double)rdf32((c->r[5] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0093fc1b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));  /* 0093fc1c FST float ptr [ESP + 0x38] */
    {   /* 0093fc20 FMUL float ptr [ESP + 0x38] */
        double v_ = (double)rdf32((c->r[4] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 0093fc24 FLD ST1 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0093fc26 FMUL ST2 */
    {   /* 0093fc28 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 2);  /* 0093fc2a FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0093fc2c FMUL ST3 */
    {   /* 0093fc2e FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0093fc30 FSQRT */
    {   /* 0093fc32 FDIVR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));  /* 0093fc38 FST float ptr [ESP + 0x4c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0093fc3c FMUL ST2 */
    {   /* 0093fc3e FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093fc42 FMUL float ptr [ESP + 0x4c] */
        double v_ = (double)rdf32((c->r[4] + 0x4cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093fc46 FSTP ST1 */
        fcopy(c, 1, 0);
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x4cu));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0093fc50 FLD float ptr [ESP + 0x28] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0093fc54 FMUL ST1 */
    fpush_st(c, 2);  /* 0093fc56 FLD ST2 */
    {   /* 0093fc58 FMUL float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093fc5c FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093fc5e FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fxch(c, 1);  /* 0093fc6a FXCH ST0,ST1 */
    {   /* 0093fc6c FMUL float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093fc70 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093fc72 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093fc76 FMUL float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x30u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093fc82 FSUBP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) - ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093fc84 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0093fc88 CALL 0x945bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93fc8du);
        recomp_call(c, 0x945bb0u);
    }
    c->eip = 0x93fc88u; recomp_jump(c, 0x93fc8du); return;
}
__attribute__((noinline)) void fn_0093fc8d(X86 *RECOMP_CTX c) {
    {   /* 0093fc8d INC word ptr [ESI + 0x22] */
        uint32_t ad_ = (c->r[6] + 0x22u);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x4cu)));  /* 0093fc91 MOVZX EAX,word ptr [ESP + 0x4c] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0093fc96 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0093fc9a INC EBX */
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
    {   /* 0093fc9b CMP EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93fc9du; recomp_jump(c, 0x93fb2cu); return; }  /* 0093fc9d JLE 0x93fb2c */
    c->eip = 0x93fc9du; recomp_jump(c, 0x93fca3u); return;
}
__attribute__((noinline)) void fn_0093fca3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0093fca3 MOV EDI,dword ptr [ESP + 0x1c] */
    c->eip = 0x93fca3u; recomp_jump(c, 0x93fca7u); return;
}
__attribute__((noinline)) void fn_0093fca7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 0093fca7 MOV EAX,dword ptr [ECX + 0x1c] */
    {   /* 0093fcaa INC EDI */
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
    {   /* 0093fcab CMP EDI,EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0093fcad MOV dword ptr [ESP + 0x1c],EDI */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x93fcb1u; recomp_jump(c, 0x93fb10u); return; }  /* 0093fcb1 JL 0x93fb10 */
    c->eip = 0x93fcb1u; recomp_jump(c, 0x93fcb7u); return;
}
__attribute__((noinline)) void fn_0093fcb7(X86 *RECOMP_CTX c) {
    {   /* 0093fcb7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093fcb8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093fcb9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x93fcb9u; recomp_jump(c, 0x93fcbau); return;
}
__attribute__((noinline)) void fn_0093fcba(X86 *RECOMP_CTX c) {
    {   /* 0093fcba POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093fcbb ADD ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0093fcbe RET 0x8 */
}
__attribute__((noinline)) void fn_0093fcd0(X86 *RECOMP_CTX c) {
    {   /* 0093fcd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0093fcd1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0093fcd5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93fcd7u; recomp_jump(c, 0x93fcf7u); return; }  /* 0093fcd7 JE 0x93fcf7 */
    c->eip = 0x93fcd7u; recomp_jump(c, 0x93fcd9u); return;
}
__attribute__((noinline)) void fn_0093fcd9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0093fcd9 MOV EAX,dword ptr [ESI] */
    {   /* 0093fcdb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93fcddu; recomp_jump(c, 0x93fcf7u); return; }  /* 0093fcdd JE 0x93fcf7 */
    c->eip = 0x93fcddu; recomp_jump(c, 0x93fcdfu); return;
}
__attribute__((noinline)) void fn_0093fcdf(X86 *RECOMP_CTX c) {
    {   /* 0093fcdf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093fce0 CALL 0x93fcd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93fce5u);
        recomp_call(c, 0x93fcd0u);
    }
    c->eip = 0x93fce0u; recomp_jump(c, 0x93fce5u); return;
}
__attribute__((noinline)) void fn_0093fce5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0093fce5 FLD float ptr [0x9eb4e0] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0093fceb FSUB ST1 */
    {   /* 0093fced ADD ESP,0x4 */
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
    {   /* 0093fcf0 FMUL float ptr [ESI + 0x4] */
        double v_ = (double)rdf32((c->r[6] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0093fcf3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093fcf4 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093fcf6 RET */
}
__attribute__((noinline)) void fn_0093fcf7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0093fcf7 FLD float ptr [0xa60f94] */
    {   /* 0093fcfd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093fcfe RET */
}
__attribute__((noinline)) void fn_0093fd00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 0093fd00 MOV EAX,dword ptr [ECX + 0x4] */
    {   /* 0093fd03 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93fd05u; recomp_jump(c, 0x93fd08u); return; }  /* 0093fd05 JNE 0x93fd08 */
    c->eip = 0x93fd05u; recomp_jump(c, 0x93fd07u); return;
}
__attribute__((noinline)) void fn_0093fd07(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093fd07 RET */
}
__attribute__((noinline)) void fn_0093fd08(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 0093fd08 MOV ECX,dword ptr [ECX + 0x8] */
    {   /* 0093fd0b SUB ECX,EAX */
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
    c->r[0] = 0x2aaaaaabu;  /* 0093fd0d MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0093fd12 IMUL ECX */
    c->r[2] = sar32_f(c, c->r[2], 0x2u);  /* 0093fd14 SAR EDX,0x2 */
    c->r[0] = c->r[2];  /* 0093fd17 MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0093fd19 SHR EAX,0x1f */
    {   /* 0093fd1c ADD EAX,EDX */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093fd1e RET */
}
__attribute__((noinline)) void fn_0093fd20(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0093fd20 MOV EDX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0093fd24 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0093fd28 CMP EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0093fd2a MOV EAX,dword ptr [ESP + 0xc] */
    if (c->eflags_zf) { c->eip = 0x93fd2eu; recomp_jump(c, 0x93fd66u); return; }  /* 0093fd2e JE 0x93fd66 */
    c->eip = 0x93fd2eu; recomp_jump(c, 0x93fd30u); return;
}
__attribute__((noinline)) void fn_0093fd30(X86 *RECOMP_CTX c) {
    {   /* 0093fd30 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093fd31 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093fd32 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x93fd32u; recomp_jump(c, 0x93fd33u); return;
}
__attribute__((noinline)) void fn_0093fd33(X86 *RECOMP_CTX c) {
L_0093fd33: ;
    {   /* 0093fd33 SUB ECX,0x18 */
        uint32_t a_ = c->r[1], b_ = 0x18u;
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
    {   /* 0093fd36 SUB EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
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
    {   /* 0093fd39 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0093fd3b MOV ESI,ECX */
    c->r[3] = rd32(c->r[6]);  /* 0093fd3d MOV EBX,dword ptr [ESI] */
    c->r[7] = c->r[0];  /* 0093fd3f MOV EDI,EAX */
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 0093fd41 MOV dword ptr [EDI],EBX */
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 0093fd43 MOV EBX,dword ptr [ESI + 0x4] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 0093fd46 MOV dword ptr [EDI + 0x4],EBX */
    c->r[3] = rd32((c->r[6] + 0x8u));  /* 0093fd49 MOV EBX,dword ptr [ESI + 0x8] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[3]));  /* 0093fd4c MOV dword ptr [EDI + 0x8],EBX */
    c->r[3] = rd32((c->r[6] + 0xcu));  /* 0093fd4f MOV EBX,dword ptr [ESI + 0xc] */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[3]));  /* 0093fd52 MOV dword ptr [EDI + 0xc],EBX */
    c->r[3] = rd32((c->r[6] + 0x10u));  /* 0093fd55 MOV EBX,dword ptr [ESI + 0x10] */
    wr32((c->r[7] + 0x10u), (uint32_t)(c->r[3]));  /* 0093fd58 MOV dword ptr [EDI + 0x10],EBX */
    c->r[6] = rd32((c->r[6] + 0x14u));  /* 0093fd5b MOV ESI,dword ptr [ESI + 0x14] */
    wr32((c->r[7] + 0x14u), (uint32_t)(c->r[6]));  /* 0093fd5e MOV dword ptr [EDI + 0x14],ESI */
    if (!c->eflags_zf) { recomp_jump(c, 0x0093fd33u); }  /* 0093fd61 JNE 0x93fd33 */
    c->eip = 0x93fd61u; recomp_jump(c, 0x93fd63u); return;
}
__attribute__((noinline)) void fn_0093fd63(X86 *RECOMP_CTX c) {
    {   /* 0093fd63 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093fd64 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093fd65 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x93fd65u; recomp_jump(c, 0x93fd66u); return;
}
__attribute__((noinline)) void fn_0093fd66(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093fd66 RET */
}
__attribute__((noinline)) void fn_0093fd70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0093fd70 MOV EAX,dword ptr [ESP + 0x4] */
    { const uint32_t left_ = rd32((c->r[0] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[1] + 0x4u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093fd80 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32(c->r[0]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[1]);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0093fd86 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));  /* 0093fd88 FST float ptr [ESP + 0x4] */
    {   /* 0093fd8c FCOMP float ptr [0x9f0cd8] */
        fcom(c, ST(c, 0), (double)rdf32(0x9f0cd8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093fd92 FNSTSW AX */
    {   /* 0093fd94 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x93fd97u; recomp_jump(c, 0x93fdadu); return; }  /* 0093fd97 JP 0x93fdad */
    c->eip = 0x93fd97u; recomp_jump(c, 0x93fd99u); return;
}
__attribute__((noinline)) void fn_0093fd99(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0xbf800000u));  /* 0093fd99 MOV dword ptr [ESP + 0x4],0xbf800000 */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0093fda1 FLD float ptr [ESP + 0x4] */
    {   /* 0093fda5 CALL 0x9637e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93fdaau);
        recomp_call(c, 0x9637e0u);
    }
    c->eip = 0x93fda5u; recomp_jump(c, 0x93fdaau); return;
}
__attribute__((noinline)) void fn_0093fdaa(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093fdaa RET 0x4 */
}
__attribute__((noinline)) void fn_0093fdad(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0093fdad FLD float ptr [ESP + 0x4] */
    {   /* 0093fdb1 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093fdb7 FNSTSW AX */
    {   /* 0093fdb9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93fdbcu; recomp_jump(c, 0x93fdc6u); return; }  /* 0093fdbc JNE 0x93fdc6 */
    c->eip = 0x93fdbcu; recomp_jump(c, 0x93fdbeu); return;
}
__attribute__((noinline)) void fn_0093fdbe(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f800000u));  /* 0093fdbe MOV dword ptr [ESP + 0x4],0x3f800000 */
    c->eip = 0x93fdbeu; recomp_jump(c, 0x93fdc6u); return;
}
__attribute__((noinline)) void fn_0093fdc6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0093fdc6 FLD float ptr [ESP + 0x4] */
    {   /* 0093fdca CALL 0x9637e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x93fdcfu);
        recomp_call(c, 0x9637e0u);
    }
    c->eip = 0x93fdcau; recomp_jump(c, 0x93fdcfu); return;
}
__attribute__((noinline)) void fn_0093fdcf(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0093fdcf RET 0x4 */
}
__attribute__((noinline)) void fn_0093fde0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0093fde0 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 0093fde4 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 0093fde8 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0093fdea MOV EAX,dword ptr [ESP + 0xc] */
    if (c->eflags_zf) { c->eip = 0x93fdeeu; recomp_jump(c, 0x93fe2au); return; }  /* 0093fdee JE 0x93fe2a */
    c->eip = 0x93fdeeu; recomp_jump(c, 0x93fdf0u); return;
}
__attribute__((noinline)) void fn_0093fdf0(X86 *RECOMP_CTX c) {
    {   /* 0093fdf0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093fdf1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093fdf2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x93fdf2u; recomp_jump(c, 0x93fdf3u); return;
}
__attribute__((noinline)) void fn_0093fdf3(X86 *RECOMP_CTX c) {
    {   /* 0093fdf3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93fdf5u; recomp_jump(c, 0x93fe1du); return; }  /* 0093fdf5 JE 0x93fe1d */
    c->eip = 0x93fdf5u; recomp_jump(c, 0x93fdf7u); return;
}
__attribute__((noinline)) void fn_0093fdf7(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[1];  /* 0093fdf7 MOV ESI,ECX */
    c->r[3] = rd32(c->r[6]);  /* 0093fdf9 MOV EBX,dword ptr [ESI] */
    c->r[7] = c->r[0];  /* 0093fdfb MOV EDI,EAX */
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 0093fdfd MOV dword ptr [EDI],EBX */
    c->r[3] = rd32((c->r[6] + 0x4u));  /* 0093fdff MOV EBX,dword ptr [ESI + 0x4] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[3]));  /* 0093fe02 MOV dword ptr [EDI + 0x4],EBX */
    c->r[3] = rd32((c->r[6] + 0x8u));  /* 0093fe05 MOV EBX,dword ptr [ESI + 0x8] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[3]));  /* 0093fe08 MOV dword ptr [EDI + 0x8],EBX */
    c->r[3] = rd32((c->r[6] + 0xcu));  /* 0093fe0b MOV EBX,dword ptr [ESI + 0xc] */
    wr32((c->r[7] + 0xcu), (uint32_t)(c->r[3]));  /* 0093fe0e MOV dword ptr [EDI + 0xc],EBX */
    c->r[3] = rd32((c->r[6] + 0x10u));  /* 0093fe11 MOV EBX,dword ptr [ESI + 0x10] */
    wr32((c->r[7] + 0x10u), (uint32_t)(c->r[3]));  /* 0093fe14 MOV dword ptr [EDI + 0x10],EBX */
    c->r[6] = rd32((c->r[6] + 0x14u));  /* 0093fe17 MOV ESI,dword ptr [ESI + 0x14] */
    wr32((c->r[7] + 0x14u), (uint32_t)(c->r[6]));  /* 0093fe1a MOV dword ptr [EDI + 0x14],ESI */
    c->eip = 0x93fe1au; recomp_jump(c, 0x93fe1du); return;
}
__attribute__((noinline)) void fn_0093fe1d(X86 *RECOMP_CTX c) {
    {   /* 0093fe1d ADD ECX,0x18 */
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
    {   /* 0093fe20 ADD EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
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
    {   /* 0093fe23 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93fe25u; recomp_jump(c, 0x93fdf3u); return; }  /* 0093fe25 JNE 0x93fdf3 */
    c->eip = 0x93fe25u; recomp_jump(c, 0x93fe27u); return;
}
__attribute__((noinline)) void fn_0093fe27(X86 *RECOMP_CTX c) {
    {   /* 0093fe27 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093fe28 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093fe29 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x93fe29u; recomp_jump(c, 0x93fe2au); return;
}
__attribute__((noinline)) void fn_0093fe2a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093fe2a RET */
}
__attribute__((noinline)) void fn_0093fe30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0093fe30 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 0093fe34 MOV EAX,dword ptr [ECX] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 0093fe36 MOV EDX,dword ptr [ESP + 0x4] */
    fpush(c, (double)rdf32((c->r[0] + 0x2cu)));  /* 0093fe3a FLD float ptr [EAX + 0x2c] */
    {   /* 0093fe3d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(c->r[2]);  /* 0093fe3e MOV ESI,dword ptr [EDX] */
    {   /* 0093fe40 FCOMP float ptr [ESI + 0x2c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x2cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093fe43 FNSTSW AX */
    {   /* 0093fe45 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93fe48u; recomp_jump(c, 0x93fe50u); return; }  /* 0093fe48 JNE 0x93fe50 */
    c->eip = 0x93fe48u; recomp_jump(c, 0x93fe4au); return;
}
__attribute__((noinline)) void fn_0093fe4a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0093fe4a MOV EAX,dword ptr [ECX] */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 0093fe4c MOV dword ptr [ECX],ESI */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0093fe4e MOV dword ptr [EDX],EAX */
    c->eip = 0x93fe4eu; recomp_jump(c, 0x93fe50u); return;
}
__attribute__((noinline)) void fn_0093fe50(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0093fe50 MOV ESI,dword ptr [ESP + 0x10] */
    c->r[0] = rd32(c->r[6]);  /* 0093fe54 MOV EAX,dword ptr [ESI] */
    fpush(c, (double)rdf32((c->r[0] + 0x2cu)));  /* 0093fe56 FLD float ptr [EAX + 0x2c] */
    {   /* 0093fe59 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[1]);  /* 0093fe5a MOV EDI,dword ptr [ECX] */
    {   /* 0093fe5c FCOMP float ptr [EDI + 0x2c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[7] + 0x2cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093fe5f FNSTSW AX */
    {   /* 0093fe61 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93fe64u; recomp_jump(c, 0x93fe6cu); return; }  /* 0093fe64 JNE 0x93fe6c */
    c->eip = 0x93fe64u; recomp_jump(c, 0x93fe66u); return;
}
__attribute__((noinline)) void fn_0093fe66(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0093fe66 MOV EAX,dword ptr [ESI] */
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0093fe68 MOV dword ptr [ESI],EDI */
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 0093fe6a MOV dword ptr [ECX],EAX */
    c->eip = 0x93fe6au; recomp_jump(c, 0x93fe6cu); return;
}
__attribute__((noinline)) void fn_0093fe6c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0093fe6c MOV EAX,dword ptr [ECX] */
    fpush(c, (double)rdf32((c->r[0] + 0x2cu)));  /* 0093fe6e FLD float ptr [EAX + 0x2c] */
    c->r[6] = rd32(c->r[2]);  /* 0093fe71 MOV ESI,dword ptr [EDX] */
    {   /* 0093fe73 FCOMP float ptr [ESI + 0x2c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[6] + 0x2cu)));
        fdrop(c);
    }
    {   /* 0093fe76 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093fe77 FNSTSW AX */
    {   /* 0093fe79 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93fe7cu; recomp_jump(c, 0x93fe84u); return; }  /* 0093fe7c JNE 0x93fe84 */
    c->eip = 0x93fe7cu; recomp_jump(c, 0x93fe7eu); return;
}
__attribute__((noinline)) void fn_0093fe7e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0093fe7e MOV EAX,dword ptr [ECX] */
    wr32(c->r[1], (uint32_t)(c->r[6]));  /* 0093fe80 MOV dword ptr [ECX],ESI */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0093fe82 MOV dword ptr [EDX],EAX */
    c->eip = 0x93fe82u; recomp_jump(c, 0x93fe84u); return;
}
__attribute__((noinline)) void fn_0093fe84(X86 *RECOMP_CTX c) {
    {   /* 0093fe84 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093fe85 RET */
}
__attribute__((noinline)) void fn_0093fe90(X86 *RECOMP_CTX c) {
    {   /* 0093fe90 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0093fe91 MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 0093fe95 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0093fe96 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 0093fe9a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0093fe9b MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[6] + 0xffffffffu);  /* 0093fe9f LEA EAX,dword ptr [ESI + -0x1] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0093fea2 CDQ */
    {   /* 0093fea3 SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    c->r[1] = c->r[0];  /* 0093fea5 MOV ECX,EAX */
    c->r[1] = sar32_f(c, c->r[1], 0x1u);  /* 0093fea7 SAR ECX,0x1 */
    {   /* 0093fea9 CMP EBX,ESI */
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
    {   /* 0093feab PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0093feac MOV EDI,dword ptr [ESP + 0x14] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93feb0u; recomp_jump(c, 0x93fed8u); return; }  /* 0093feb0 JGE 0x93fed8 */
    c->eip = 0x93feb0u; recomp_jump(c, 0x93feb2u); return;
}
__attribute__((noinline)) void fn_0093feb2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + c->r[1] * 4u));  /* 0093feb2 MOV EAX,dword ptr [EDI + ECX*0x4] */
    fpush(c, (double)rdf32((c->r[0] + 0x2cu)));  /* 0093feb5 FLD float ptr [EAX + 0x2c] */
    {   /* 0093feb8 FCOMP float ptr [EBP + 0x2c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[5] + 0x2cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0093febb FNSTSW AX */
    {   /* 0093febd TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93fec0u; recomp_jump(c, 0x93fed8u); return; }  /* 0093fec0 JNE 0x93fed8 */
    c->eip = 0x93fec0u; recomp_jump(c, 0x93fec2u); return;
}
__attribute__((noinline)) void fn_0093fec2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + c->r[1] * 4u));  /* 0093fec2 MOV EDX,dword ptr [EDI + ECX*0x4] */
    c->r[0] = (c->r[1] + 0xffffffffu);  /* 0093fec5 LEA EAX,dword ptr [ECX + -0x1] */
    wr32((c->r[7] + c->r[6] * 4u), (uint32_t)(c->r[2]));  /* 0093fec8 MOV dword ptr [EDI + ESI*0x4],EDX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0093fecb CDQ */
    {   /* 0093fecc SUB EAX,EDX */
        uint32_t a_ = c->r[0], b_ = c->r[2];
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
    c->r[6] = c->r[1];  /* 0093fece MOV ESI,ECX */
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 0093fed0 SAR EAX,0x1 */
    {   /* 0093fed2 CMP EBX,ESI */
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
    c->r[1] = c->r[0];  /* 0093fed4 MOV ECX,EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x93fed6u; recomp_jump(c, 0x93feb2u); return; }  /* 0093fed6 JL 0x93feb2 */
    c->eip = 0x93fed6u; recomp_jump(c, 0x93fed8u); return;
}
__attribute__((noinline)) void fn_0093fed8(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + c->r[6] * 4u), (uint32_t)(c->r[5]));  /* 0093fed8 MOV dword ptr [EDI + ESI*0x4],EBP */
    {   /* 0093fedb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093fedc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093fedd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093fede POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093fedf RET */
}
__attribute__((noinline)) void fn_0093fee0(X86 *RECOMP_CTX c) {
    {   /* 0093fee0 SUB ESP,0xc */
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
    {   /* 0093fee3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0093fee4 MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 0093fee8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 0093fee9 MOV EBP,dword ptr [ESP + 0x18] */
    {   /* 0093feed PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 0093feee MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 0093fef2 SUB ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[3];  /* 0093fef4 MOV ECX,EBX */
    {   /* 0093fef6 SUB ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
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
    c->r[6] = sar32_f(c, c->r[6], 0x2u);  /* 0093fef8 SAR ESI,0x2 */
    c->r[1] = sar32_f(c, c->r[1], 0x2u);  /* 0093fefb SAR ECX,0x2 */
    {   /* 0093fefe TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093ff00 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = c->r[1];  /* 0093ff01 MOV EAX,ECX */
    c->r[7] = c->r[6];  /* 0093ff03 MOV EDI,ESI */
    if (c->eflags_zf) { c->eip = 0x93ff05u; recomp_jump(c, 0x93ff12u); return; }  /* 0093ff05 JE 0x93ff12 */
    c->eip = 0x93ff05u; recomp_jump(c, 0x93ff07u); return;
}
__attribute__((noinline)) void fn_0093ff07(X86 *RECOMP_CTX c) {
L_0093ff07: ;
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0093ff07 CDQ */
    {   /* 0093ff08 IDIV EDI */
        idiv32(c, (uint32_t)(c->r[7]), 0x93ff08u);
        if (reob_fault) return;
    }
    c->r[0] = c->r[7];  /* 0093ff0a MOV EAX,EDI */
    {   /* 0093ff0c TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[2];  /* 0093ff0e MOV EDI,EDX */
    if (!c->eflags_zf) { recomp_jump(c, 0x0093ff07u); }  /* 0093ff10 JNE 0x93ff07 */
    c->eip = 0x93ff10u; recomp_jump(c, 0x93ff12u); return;
}
__attribute__((noinline)) void fn_0093ff12(X86 *RECOMP_CTX c) {
    {   /* 0093ff12 CMP EAX,ECX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93ff14u; recomp_jump(c, 0x93ff91u); return; }  /* 0093ff14 JGE 0x93ff91 */
    c->eip = 0x93ff14u; recomp_jump(c, 0x93ff16u); return;
}
__attribute__((noinline)) void fn_0093ff16(X86 *RECOMP_CTX c) {
    {   /* 0093ff16 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93ff18u; recomp_jump(c, 0x93ff91u); return; }  /* 0093ff18 JLE 0x93ff91 */
    c->eip = 0x93ff18u; recomp_jump(c, 0x93ff1au); return;
}
__attribute__((noinline)) void fn_0093ff1a(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + c->r[0] * 4u);  /* 0093ff1a LEA EDX,dword ptr [EBP + EAX*0x4] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0093ff1e MOV dword ptr [ESP + 0x24],EAX */
    c->eip = 0x93ff1eu; recomp_jump(c, 0x93ff22u); return;
}
__attribute__((noinline)) void fn_0093ff22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[2]);  /* 0093ff22 MOV EAX,dword ptr [EDX] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0093ff24 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (c->r[2] + c->r[6] * 4u);  /* 0093ff28 LEA EAX,dword ptr [EDX + ESI*0x4] */
    {   /* 0093ff2b CMP EAX,EBX */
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
    c->r[7] = c->r[2];  /* 0093ff2d MOV EDI,EDX */
    if (!c->eflags_zf) { c->eip = 0x93ff2fu; recomp_jump(c, 0x93ff37u); return; }  /* 0093ff2f JNE 0x93ff37 */
    c->eip = 0x93ff2fu; recomp_jump(c, 0x93ff31u); return;
}
__attribute__((noinline)) void fn_0093ff31(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x20u);  /* 0093ff31 LEA EAX,dword ptr [ESP + 0x20] */
    c->eip = 0x93ff35u; recomp_jump(c, 0x93ff3fu); return;  /* 0093ff35 JMP 0x93ff3f */
}
__attribute__((noinline)) void fn_0093ff37(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0093ff37 MOV dword ptr [ESP + 0x28],EAX */
    c->r[0] = (c->r[4] + 0x28u);  /* 0093ff3b LEA EAX,dword ptr [ESP + 0x28] */
    c->eip = 0x93ff3bu; recomp_jump(c, 0x93ff3fu); return;
}
__attribute__((noinline)) void fn_0093ff3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0093ff3f MOV ECX,dword ptr [EAX] */
    {   /* 0093ff41 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x93ff43u; recomp_jump(c, 0x93ff7du); return; }  /* 0093ff43 JE 0x93ff7d */
    c->eip = 0x93ff43u; recomp_jump(c, 0x93ff45u); return;
}
__attribute__((noinline)) void fn_0093ff45(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0093ff45 MOV EAX,dword ptr [ECX] */
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 0093ff47 MOV dword ptr [EDI],EAX */
    c->r[0] = c->r[3];  /* 0093ff49 MOV EAX,EBX */
    {   /* 0093ff4b SUB EAX,ECX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093ff4d SAR EAX,0x2 */
    {   /* 0093ff50 CMP ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[1];  /* 0093ff52 MOV EDI,ECX */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x93ff54u; recomp_jump(c, 0x93ff63u); return; }  /* 0093ff54 JGE 0x93ff63 */
    c->eip = 0x93ff54u; recomp_jump(c, 0x93ff56u); return;
}
__attribute__((noinline)) void fn_0093ff56(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] + c->r[6] * 4u);  /* 0093ff56 LEA ECX,dword ptr [ECX + ESI*0x4] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0093ff59 MOV dword ptr [ESP + 0x10],ECX */
    c->r[0] = (c->r[4] + 0x10u);  /* 0093ff5d LEA EAX,dword ptr [ESP + 0x10] */
    c->eip = 0x93ff61u; recomp_jump(c, 0x93ff77u); return;  /* 0093ff61 JMP 0x93ff77 */
}
__attribute__((noinline)) void fn_0093ff63(X86 *RECOMP_CTX c) {
    c->r[0] = imul2_32_f(c, c->r[0], 0x3fffffffu);  /* 0093ff63 IMUL EAX,EAX,0x3fffffff */
    {   /* 0093ff69 ADD EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    c->r[0] = (c->r[5] + c->r[0] * 4u);  /* 0093ff6b LEA EAX,dword ptr [EBP + EAX*0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0093ff6f MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = (c->r[4] + 0x14u);  /* 0093ff73 LEA EAX,dword ptr [ESP + 0x14] */
    c->eip = 0x93ff73u; recomp_jump(c, 0x93ff77u); return;
}
__attribute__((noinline)) void fn_0093ff77(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0093ff77 MOV ECX,dword ptr [EAX] */
    {   /* 0093ff79 CMP ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x93ff7bu; recomp_jump(c, 0x93ff45u); return; }  /* 0093ff7b JNE 0x93ff45 */
    c->eip = 0x93ff7bu; recomp_jump(c, 0x93ff7du); return;
}
__attribute__((noinline)) void fn_0093ff7d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0093ff7d MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0093ff81 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0093ff85 SUB EDX,0x4 */
        uint32_t a_ = c->r[2], b_ = 0x4u;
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
    {   /* 0093ff88 DEC EAX */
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
    wr32(c->r[7], (uint32_t)(c->r[1]));  /* 0093ff89 MOV dword ptr [EDI],ECX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 0093ff8b MOV dword ptr [ESP + 0x24],EAX */
    if (!c->eflags_zf) { c->eip = 0x93ff8fu; recomp_jump(c, 0x93ff22u); return; }  /* 0093ff8f JNE 0x93ff22 */
    c->eip = 0x93ff8fu; recomp_jump(c, 0x93ff91u); return;
}
__attribute__((noinline)) void fn_0093ff91(X86 *RECOMP_CTX c) {
    {   /* 0093ff91 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0093ff92 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0093ff93 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0093ff94 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0093ff95 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0093ff98 RET */
}
__attribute__((noinline)) void fn_0093ffa0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0093ffa0 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0093ffa4 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0093ffa8 SUB EAX,ECX */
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
    {   /* 0093ffaa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093ffab SAR EAX,0x2 */
    c->r[6] = c->r[0] * 4u;  /* 0093ffae LEA ESI,dword ptr [EAX*0x4] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0093ffb5 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0093ffb9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ffba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ffbb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ffbc CALL 0x962120 */
        c->r[4] -= 4; wr32(c->r[4], 0x93ffc1u);
        recomp_call(c, 0x962120u);
    }
    c->eip = 0x93ffbcu; recomp_jump(c, 0x93ffc1u); return;
}
__attribute__((noinline)) void fn_0093ffc1(X86 *RECOMP_CTX c) {
    {   /* 0093ffc1 ADD ESP,0xc */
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
    {   /* 0093ffc4 ADD EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    {   /* 0093ffc6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0093ffc7 RET 0xc */
}
__attribute__((noinline)) void fn_0093ffd0(X86 *RECOMP_CTX c) {
    {   /* 0093ffd0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0093ffd1 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0093ffd5 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0093ffd6 MOV EBP,dword ptr [ESP + 0x14] */
    c->r[0] = c->r[5];  /* 0093ffda MOV EAX,EBP */
    {   /* 0093ffdc SUB EAX,ECX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x2u);  /* 0093ffde SAR EAX,0x2 */
    {   /* 0093ffe1 CMP EAX,0x28 */
        uint32_t a_ = c->r[0], b_ = 0x28u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x93ffe4u; recomp_jump(c, 0x94005cu); return; }  /* 0093ffe4 JLE 0x94005c */
    c->eip = 0x93ffe4u; recomp_jump(c, 0x93ffe6u); return;
}
__attribute__((noinline)) void fn_0093ffe6(X86 *RECOMP_CTX c) {
    {   /* 0093ffe6 INC EAX */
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
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0093ffe7 CDQ */
    {   /* 0093ffe8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0093ffe9 AND EDX,0x7 */
        uint32_t r_ = (c->r[2] & 0x7u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0093ffec ADD EAX,EDX */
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
    {   /* 0093ffee PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = sar32_f(c, c->r[0], 0x3u);  /* 0093ffef SAR EAX,0x3 */
    {   /* 0093fff2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0093fff3 MOV EDI,dword ptr [ESP + 0x24] */
    c->r[2] = c->r[0] * 8u;  /* 0093fff7 LEA EDX,dword ptr [EAX*0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0093fffe MOV dword ptr [ESP + 0x18],EDX */
    {   /* 00940002 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00940003 ADD EDX,ECX */
        uint32_t a_ = c->r[2], b_ = c->r[1];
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
    c->r[6] = c->r[0] * 4u;  /* 00940005 LEA ESI,dword ptr [EAX*0x4] */
    c->r[0] = (c->r[6] + c->r[1]);  /* 0094000c LEA EAX,dword ptr [ESI + ECX*0x1] */
    {   /* 0094000f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00940010 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00940011 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00940012 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 00940016 CALL 0x93fe30 */
        c->r[4] -= 4; wr32(c->r[4], 0x94001bu);
        recomp_call(c, 0x93fe30u);
    }
    c->eip = 0x940016u; recomp_jump(c, 0x94001bu); return;
}
bool unit_0093b7e4(X86* c, uint32_t va) {
    switch (va) {
    case 0x93b7e4: fn_0093b7e4(c); return true;
    case 0x93b7e7: fn_0093b7e7(c); return true;
    case 0x93b800: fn_0093b800(c); return true;
    case 0x93b809: fn_0093b809(c); return true;
    case 0x93b80e: fn_0093b80e(c); return true;
    case 0x93b81f: fn_0093b81f(c); return true;
    case 0x93b820: fn_0093b820(c); return true;
    case 0x93b851: fn_0093b851(c); return true;
    case 0x93b861: fn_0093b861(c); return true;
    case 0x93b86e: fn_0093b86e(c); return true;
    case 0x93b881: fn_0093b881(c); return true;
    case 0x93b888: fn_0093b888(c); return true;
    case 0x93b892: fn_0093b892(c); return true;
    case 0x93b8a5: fn_0093b8a5(c); return true;
    case 0x93b940: fn_0093b940(c); return true;
    case 0x93b972: fn_0093b972(c); return true;
    case 0x93b988: fn_0093b988(c); return true;
    case 0x93b999: fn_0093b999(c); return true;
    case 0x93ba50: fn_0093ba50(c); return true;
    case 0x93ba7f: fn_0093ba7f(c); return true;
    case 0x93baa6: fn_0093baa6(c); return true;
    case 0x93bab7: fn_0093bab7(c); return true;
    case 0x93bb50: fn_0093bb50(c); return true;
    case 0x93bb7f: fn_0093bb7f(c); return true;
    case 0x93bba6: fn_0093bba6(c); return true;
    case 0x93bbb7: fn_0093bbb7(c); return true;
    case 0x93bc50: fn_0093bc50(c); return true;
    case 0x93bc7f: fn_0093bc7f(c); return true;
    case 0x93bca7: fn_0093bca7(c); return true;
    case 0x93bcb8: fn_0093bcb8(c); return true;
    case 0x93bd50: fn_0093bd50(c); return true;
    case 0x93bd5b: fn_0093bd5b(c); return true;
    case 0x93bd63: fn_0093bd63(c); return true;
    case 0x93bdab: fn_0093bdab(c); return true;
    case 0x93bdbc: fn_0093bdbc(c); return true;
    case 0x93bdc0: fn_0093bdc0(c); return true;
    case 0x93bdef: fn_0093bdef(c); return true;
    case 0x93bdf6: fn_0093bdf6(c); return true;
    case 0x93bdfb: fn_0093bdfb(c); return true;
    case 0x93be16: fn_0093be16(c); return true;
    case 0x93be27: fn_0093be27(c); return true;
    case 0x93bec0: fn_0093bec0(c); return true;
    case 0x93beef: fn_0093beef(c); return true;
    case 0x93bf17: fn_0093bf17(c); return true;
    case 0x93bf28: fn_0093bf28(c); return true;
    case 0x93bfc0: fn_0093bfc0(c); return true;
    case 0x93bfef: fn_0093bfef(c); return true;
    case 0x93bff7: fn_0093bff7(c); return true;
    case 0x93c000: fn_0093c000(c); return true;
    case 0x93c00f: fn_0093c00f(c); return true;
    case 0x93c03a: fn_0093c03a(c); return true;
    case 0x93c04b: fn_0093c04b(c); return true;
    case 0x93c0f0: fn_0093c0f0(c); return true;
    case 0x93c11f: fn_0093c11f(c); return true;
    case 0x93c127: fn_0093c127(c); return true;
    case 0x93c130: fn_0093c130(c); return true;
    case 0x93c13f: fn_0093c13f(c); return true;
    case 0x93c16a: fn_0093c16a(c); return true;
    case 0x93c17b: fn_0093c17b(c); return true;
    case 0x93c220: fn_0093c220(c); return true;
    case 0x93c263: fn_0093c263(c); return true;
    case 0x93c275: fn_0093c275(c); return true;
    case 0x93c27e: fn_0093c27e(c); return true;
    case 0x93c290: fn_0093c290(c); return true;
    case 0x93c298: fn_0093c298(c); return true;
    case 0x93c2ac: fn_0093c2ac(c); return true;
    case 0x93c2c0: fn_0093c2c0(c); return true;
    case 0x93c2c7: fn_0093c2c7(c); return true;
    case 0x93c2ca: fn_0093c2ca(c); return true;
    case 0x93c2d3: fn_0093c2d3(c); return true;
    case 0x93c2da: fn_0093c2da(c); return true;
    case 0x93c2dd: fn_0093c2dd(c); return true;
    case 0x93c2e6: fn_0093c2e6(c); return true;
    case 0x93c2eb: fn_0093c2eb(c); return true;
    case 0x93c2f3: fn_0093c2f3(c); return true;
    case 0x93c309: fn_0093c309(c); return true;
    case 0x93c31a: fn_0093c31a(c); return true;
    case 0x93c3b0: fn_0093c3b0(c); return true;
    case 0x93c3e6: fn_0093c3e6(c); return true;
    case 0x93c480: fn_0093c480(c); return true;
    case 0x93c4af: fn_0093c4af(c); return true;
    case 0x93c4c4: fn_0093c4c4(c); return true;
    case 0x93c4ce: fn_0093c4ce(c); return true;
    case 0x93c4e1: fn_0093c4e1(c); return true;
    case 0x93c4e8: fn_0093c4e8(c); return true;
    case 0x93c4f2: fn_0093c4f2(c); return true;
    case 0x93c505: fn_0093c505(c); return true;
    case 0x93c5a0: fn_0093c5a0(c); return true;
    case 0x93c5d1: fn_0093c5d1(c); return true;
    case 0x93c604: fn_0093c604(c); return true;
    case 0x93c639: fn_0093c639(c); return true;
    case 0x93c640: fn_0093c640(c); return true;
    case 0x93c6e0: fn_0093c6e0(c); return true;
    case 0x93c6f1: fn_0093c6f1(c); return true;
    case 0x93c702: fn_0093c702(c); return true;
    case 0x93c709: fn_0093c709(c); return true;
    case 0x93c713: fn_0093c713(c); return true;
    case 0x93c71f: fn_0093c71f(c); return true;
    case 0x93c730: fn_0093c730(c); return true;
    case 0x93c740: fn_0093c740(c); return true;
    case 0x93c76f: fn_0093c76f(c); return true;
    case 0x93c776: fn_0093c776(c); return true;
    case 0x93c77b: fn_0093c77b(c); return true;
    case 0x93c783: fn_0093c783(c); return true;
    case 0x93c78a: fn_0093c78a(c); return true;
    case 0x93c790: fn_0093c790(c); return true;
    case 0x93c796: fn_0093c796(c); return true;
    case 0x93c830: fn_0093c830(c); return true;
    case 0x93c865: fn_0093c865(c); return true;
    case 0x93c920: fn_0093c920(c); return true;
    case 0x93c9b8: fn_0093c9b8(c); return true;
    case 0x93ca50: fn_0093ca50(c); return true;
    case 0x93ca80: fn_0093ca80(c); return true;
    case 0x93ca8c: fn_0093ca8c(c); return true;
    case 0x93ca90: fn_0093ca90(c); return true;
    case 0x93ca9f: fn_0093ca9f(c); return true;
    case 0x93caa5: fn_0093caa5(c); return true;
    case 0x93caaf: fn_0093caaf(c); return true;
    case 0x93cab5: fn_0093cab5(c); return true;
    case 0x93cabf: fn_0093cabf(c); return true;
    case 0x93cac4: fn_0093cac4(c); return true;
    case 0x93cacc: fn_0093cacc(c); return true;
    case 0x93cad1: fn_0093cad1(c); return true;
    case 0x93cad6: fn_0093cad6(c); return true;
    case 0x93cae0: fn_0093cae0(c); return true;
    case 0x93cb72: fn_0093cb72(c); return true;
    case 0x93cb90: fn_0093cb90(c); return true;
    case 0x93cbc5: fn_0093cbc5(c); return true;
    case 0x93cbcf: fn_0093cbcf(c); return true;
    case 0x93cbd4: fn_0093cbd4(c); return true;
    case 0x93cbe0: fn_0093cbe0(c); return true;
    case 0x93cbe5: fn_0093cbe5(c); return true;
    case 0x93cbf1: fn_0093cbf1(c); return true;
    case 0x93cbfa: fn_0093cbfa(c); return true;
    case 0x93cc05: fn_0093cc05(c); return true;
    case 0x93cc0e: fn_0093cc0e(c); return true;
    case 0x93cc17: fn_0093cc17(c); return true;
    case 0x93ccaf: fn_0093ccaf(c); return true;
    case 0x93ccb7: fn_0093ccb7(c); return true;
    case 0x93ccd0: fn_0093ccd0(c); return true;
    case 0x93ccdb: fn_0093ccdb(c); return true;
    case 0x93ccdf: fn_0093ccdf(c); return true;
    case 0x93cce4: fn_0093cce4(c); return true;
    case 0x93ccec: fn_0093ccec(c); return true;
    case 0x93ccf0: fn_0093ccf0(c); return true;
    case 0x93ccf4: fn_0093ccf4(c); return true;
    case 0x93ccf9: fn_0093ccf9(c); return true;
    case 0x93cd0c: fn_0093cd0c(c); return true;
    case 0x93cd11: fn_0093cd11(c); return true;
    case 0x93cd15: fn_0093cd15(c); return true;
    case 0x93cd20: fn_0093cd20(c); return true;
    case 0x93cd26: fn_0093cd26(c); return true;
    case 0x93cd32: fn_0093cd32(c); return true;
    case 0x93cd3a: fn_0093cd3a(c); return true;
    case 0x93cd40: fn_0093cd40(c); return true;
    case 0x93cd50: fn_0093cd50(c); return true;
    case 0x93cd6e: fn_0093cd6e(c); return true;
    case 0x93cd72: fn_0093cd72(c); return true;
    case 0x93cd89: fn_0093cd89(c); return true;
    case 0x93cd98: fn_0093cd98(c); return true;
    case 0x93cdb0: fn_0093cdb0(c); return true;
    case 0x93cdbe: fn_0093cdbe(c); return true;
    case 0x93cdcd: fn_0093cdcd(c); return true;
    case 0x93cdd0: fn_0093cdd0(c); return true;
    case 0x93cdd4: fn_0093cdd4(c); return true;
    case 0x93cddb: fn_0093cddb(c); return true;
    case 0x93cddd: fn_0093cddd(c); return true;
    case 0x93cde1: fn_0093cde1(c); return true;
    case 0x93cdf4: fn_0093cdf4(c); return true;
    case 0x93ce04: fn_0093ce04(c); return true;
    case 0x93ce0e: fn_0093ce0e(c); return true;
    case 0x93ce1b: fn_0093ce1b(c); return true;
    case 0x93ce20: fn_0093ce20(c); return true;
    case 0x93ce24: fn_0093ce24(c); return true;
    case 0x93ce2b: fn_0093ce2b(c); return true;
    case 0x93ce41: fn_0093ce41(c); return true;
    case 0x93ce4e: fn_0093ce4e(c); return true;
    case 0x93ce54: fn_0093ce54(c); return true;
    case 0x93ce5f: fn_0093ce5f(c); return true;
    case 0x93ce66: fn_0093ce66(c); return true;
    case 0x93ce6b: fn_0093ce6b(c); return true;
    case 0x93ce6d: fn_0093ce6d(c); return true;
    case 0x93ce7e: fn_0093ce7e(c); return true;
    case 0x93ce85: fn_0093ce85(c); return true;
    case 0x93ce8c: fn_0093ce8c(c); return true;
    case 0x93ce92: fn_0093ce92(c); return true;
    case 0x93ce95: fn_0093ce95(c); return true;
    case 0x93ce9e: fn_0093ce9e(c); return true;
    case 0x93cea7: fn_0093cea7(c); return true;
    case 0x93ceb1: fn_0093ceb1(c); return true;
    case 0x93ceb8: fn_0093ceb8(c); return true;
    case 0x93cebe: fn_0093cebe(c); return true;
    case 0x93cec1: fn_0093cec1(c); return true;
    case 0x93ceca: fn_0093ceca(c); return true;
    case 0x93ced3: fn_0093ced3(c); return true;
    case 0x93ced9: fn_0093ced9(c); return true;
    case 0x93cee2: fn_0093cee2(c); return true;
    case 0x93ceec: fn_0093ceec(c); return true;
    case 0x93cef3: fn_0093cef3(c); return true;
    case 0x93cef9: fn_0093cef9(c); return true;
    case 0x93cefc: fn_0093cefc(c); return true;
    case 0x93cf05: fn_0093cf05(c); return true;
    case 0x93cf0f: fn_0093cf0f(c); return true;
    case 0x93cf16: fn_0093cf16(c); return true;
    case 0x93cf1c: fn_0093cf1c(c); return true;
    case 0x93cf1f: fn_0093cf1f(c); return true;
    case 0x93cf26: fn_0093cf26(c); return true;
    case 0x93cf2d: fn_0093cf2d(c); return true;
    case 0x93cf33: fn_0093cf33(c); return true;
    case 0x93cf36: fn_0093cf36(c); return true;
    case 0x93cf3d: fn_0093cf3d(c); return true;
    case 0x93cf44: fn_0093cf44(c); return true;
    case 0x93cf4a: fn_0093cf4a(c); return true;
    case 0x93cf4d: fn_0093cf4d(c); return true;
    case 0x93cf54: fn_0093cf54(c); return true;
    case 0x93cf5b: fn_0093cf5b(c); return true;
    case 0x93cf61: fn_0093cf61(c); return true;
    case 0x93cf64: fn_0093cf64(c); return true;
    case 0x93cf6d: fn_0093cf6d(c); return true;
    case 0x93cf77: fn_0093cf77(c); return true;
    case 0x93cf7e: fn_0093cf7e(c); return true;
    case 0x93cf84: fn_0093cf84(c); return true;
    case 0x93cf87: fn_0093cf87(c); return true;
    case 0x93cf90: fn_0093cf90(c); return true;
    case 0x93cf93: fn_0093cf93(c); return true;
    case 0x93cfd2: fn_0093cfd2(c); return true;
    case 0x93cfd7: fn_0093cfd7(c); return true;
    case 0x93cfe0: fn_0093cfe0(c); return true;
    case 0x93d01b: fn_0093d01b(c); return true;
    case 0x93d02e: fn_0093d02e(c); return true;
    case 0x93d039: fn_0093d039(c); return true;
    case 0x93d049: fn_0093d049(c); return true;
    case 0x93d060: fn_0093d060(c); return true;
    case 0x93d079: fn_0093d079(c); return true;
    case 0x93d085: fn_0093d085(c); return true;
    case 0x93d090: fn_0093d090(c); return true;
    case 0x93d097: fn_0093d097(c); return true;
    case 0x93d0a7: fn_0093d0a7(c); return true;
    case 0x93d0c5: fn_0093d0c5(c); return true;
    case 0x93d0cc: fn_0093d0cc(c); return true;
    case 0x93d0d0: fn_0093d0d0(c); return true;
    case 0x93d0d7: fn_0093d0d7(c); return true;
    case 0x93d0eb: fn_0093d0eb(c); return true;
    case 0x93d0ee: fn_0093d0ee(c); return true;
    case 0x93d0f0: fn_0093d0f0(c); return true;
    case 0x93d0f8: fn_0093d0f8(c); return true;
    case 0x93d119: fn_0093d119(c); return true;
    case 0x93d11c: fn_0093d11c(c); return true;
    case 0x93d123: fn_0093d123(c); return true;
    case 0x93d12d: fn_0093d12d(c); return true;
    case 0x93d137: fn_0093d137(c); return true;
    case 0x93d13e: fn_0093d13e(c); return true;
    case 0x93d149: fn_0093d149(c); return true;
    case 0x93d165: fn_0093d165(c); return true;
    case 0x93d174: fn_0093d174(c); return true;
    case 0x93d183: fn_0093d183(c); return true;
    case 0x93d18a: fn_0093d18a(c); return true;
    case 0x93d196: fn_0093d196(c); return true;
    case 0x93d19e: fn_0093d19e(c); return true;
    case 0x93d1ae: fn_0093d1ae(c); return true;
    case 0x93d1ba: fn_0093d1ba(c); return true;
    case 0x93d1c6: fn_0093d1c6(c); return true;
    case 0x93d264: fn_0093d264(c); return true;
    case 0x93d296: fn_0093d296(c); return true;
    case 0x93d2d5: fn_0093d2d5(c); return true;
    case 0x93d309: fn_0093d309(c); return true;
    case 0x93d349: fn_0093d349(c); return true;
    case 0x93d37d: fn_0093d37d(c); return true;
    case 0x93d38c: fn_0093d38c(c); return true;
    case 0x93d393: fn_0093d393(c); return true;
    case 0x93d39a: fn_0093d39a(c); return true;
    case 0x93d3aa: fn_0093d3aa(c); return true;
    case 0x93d3b6: fn_0093d3b6(c); return true;
    case 0x93d3bb: fn_0093d3bb(c); return true;
    case 0x93d3cc: fn_0093d3cc(c); return true;
    case 0x93d45f: fn_0093d45f(c); return true;
    case 0x93d480: fn_0093d480(c); return true;
    case 0x93d4b3: fn_0093d4b3(c); return true;
    case 0x93d4be: fn_0093d4be(c); return true;
    case 0x93d528: fn_0093d528(c); return true;
    case 0x93d534: fn_0093d534(c); return true;
    case 0x93d543: fn_0093d543(c); return true;
    case 0x93d54f: fn_0093d54f(c); return true;
    case 0x93d553: fn_0093d553(c); return true;
    case 0x93d564: fn_0093d564(c); return true;
    case 0x93d566: fn_0093d566(c); return true;
    case 0x93d5a1: fn_0093d5a1(c); return true;
    case 0x93d5ad: fn_0093d5ad(c); return true;
    case 0x93d5b7: fn_0093d5b7(c); return true;
    case 0x93d5c2: fn_0093d5c2(c); return true;
    case 0x93d5f1: fn_0093d5f1(c); return true;
    case 0x93d5fb: fn_0093d5fb(c); return true;
    case 0x93d60a: fn_0093d60a(c); return true;
    case 0x93d612: fn_0093d612(c); return true;
    case 0x93d635: fn_0093d635(c); return true;
    case 0x93d646: fn_0093d646(c); return true;
    case 0x93d6e0: fn_0093d6e0(c); return true;
    case 0x93d717: fn_0093d717(c); return true;
    case 0x93d7b0: fn_0093d7b0(c); return true;
    case 0x93d7bb: fn_0093d7bb(c); return true;
    case 0x93d7bf: fn_0093d7bf(c); return true;
    case 0x93d7c4: fn_0093d7c4(c); return true;
    case 0x93d7c8: fn_0093d7c8(c); return true;
    case 0x93d7d1: fn_0093d7d1(c); return true;
    case 0x93d7ed: fn_0093d7ed(c); return true;
    case 0x93d7fa: fn_0093d7fa(c); return true;
    case 0x93d80c: fn_0093d80c(c); return true;
    case 0x93d820: fn_0093d820(c); return true;
    case 0x93d82c: fn_0093d82c(c); return true;
    case 0x93d830: fn_0093d830(c); return true;
    case 0x93d848: fn_0093d848(c); return true;
    case 0x93d84c: fn_0093d84c(c); return true;
    case 0x93d868: fn_0093d868(c); return true;
    case 0x93d87e: fn_0093d87e(c); return true;
    case 0x93d88d: fn_0093d88d(c); return true;
    case 0x93d8a2: fn_0093d8a2(c); return true;
    case 0x93d8b0: fn_0093d8b0(c); return true;
    case 0x93d8ee: fn_0093d8ee(c); return true;
    case 0x93d8f4: fn_0093d8f4(c); return true;
    case 0x93d900: fn_0093d900(c); return true;
    case 0x93d90e: fn_0093d90e(c); return true;
    case 0x93d930: fn_0093d930(c); return true;
    case 0x93d9cb: fn_0093d9cb(c); return true;
    case 0x93d9db: fn_0093d9db(c); return true;
    case 0x93d9e0: fn_0093d9e0(c); return true;
    case 0x93d9e2: fn_0093d9e2(c); return true;
    case 0x93d9e4: fn_0093d9e4(c); return true;
    case 0x93d9f4: fn_0093d9f4(c); return true;
    case 0x93da04: fn_0093da04(c); return true;
    case 0x93da0e: fn_0093da0e(c); return true;
    case 0x93da10: fn_0093da10(c); return true;
    case 0x93da12: fn_0093da12(c); return true;
    case 0x93da22: fn_0093da22(c); return true;
    case 0x93da32: fn_0093da32(c); return true;
    case 0x93da3b: fn_0093da3b(c); return true;
    case 0x93da3d: fn_0093da3d(c); return true;
    case 0x93da3f: fn_0093da3f(c); return true;
    case 0x93da4e: fn_0093da4e(c); return true;
    case 0x93da5e: fn_0093da5e(c); return true;
    case 0x93da63: fn_0093da63(c); return true;
    case 0x93da65: fn_0093da65(c); return true;
    case 0x93da67: fn_0093da67(c); return true;
    case 0x93da74: fn_0093da74(c); return true;
    case 0x93da84: fn_0093da84(c); return true;
    case 0x93da8d: fn_0093da8d(c); return true;
    case 0x93da8f: fn_0093da8f(c); return true;
    case 0x93da91: fn_0093da91(c); return true;
    case 0x93da9e: fn_0093da9e(c); return true;
    case 0x93daae: fn_0093daae(c); return true;
    case 0x93dab3: fn_0093dab3(c); return true;
    case 0x93dab5: fn_0093dab5(c); return true;
    case 0x93dab7: fn_0093dab7(c); return true;
    case 0x93dac4: fn_0093dac4(c); return true;
    case 0x93dad1: fn_0093dad1(c); return true;
    case 0x93dae4: fn_0093dae4(c); return true;
    case 0x93daeb: fn_0093daeb(c); return true;
    case 0x93daf6: fn_0093daf6(c); return true;
    case 0x93daf8: fn_0093daf8(c); return true;
    case 0x93db05: fn_0093db05(c); return true;
    case 0x93db15: fn_0093db15(c); return true;
    case 0x93db1a: fn_0093db1a(c); return true;
    case 0x93db1c: fn_0093db1c(c); return true;
    case 0x93db1e: fn_0093db1e(c); return true;
    case 0x93db2e: fn_0093db2e(c); return true;
    case 0x93db3e: fn_0093db3e(c); return true;
    case 0x93db49: fn_0093db49(c); return true;
    case 0x93db4b: fn_0093db4b(c); return true;
    case 0x93db4d: fn_0093db4d(c); return true;
    case 0x93db66: fn_0093db66(c); return true;
    case 0x93db82: fn_0093db82(c); return true;
    case 0x93db90: fn_0093db90(c); return true;
    case 0x93db94: fn_0093db94(c); return true;
    case 0x93db9c: fn_0093db9c(c); return true;
    case 0x93dba7: fn_0093dba7(c); return true;
    case 0x93dbb8: fn_0093dbb8(c); return true;
    case 0x93dbf7: fn_0093dbf7(c); return true;
    case 0x93dc00: fn_0093dc00(c); return true;
    case 0x93dc8f: fn_0093dc8f(c); return true;
    case 0x93dcb0: fn_0093dcb0(c); return true;
    case 0x93dd9d: fn_0093dd9d(c); return true;
    case 0x93dda1: fn_0093dda1(c); return true;
    case 0x93dda9: fn_0093dda9(c); return true;
    case 0x93ddad: fn_0093ddad(c); return true;
    case 0x93ddb9: fn_0093ddb9(c); return true;
    case 0x93ddc7: fn_0093ddc7(c); return true;
    case 0x93ddcb: fn_0093ddcb(c); return true;
    case 0x93ddd3: fn_0093ddd3(c); return true;
    case 0x93ddde: fn_0093ddde(c); return true;
    case 0x93dded: fn_0093dded(c); return true;
    case 0x93de09: fn_0093de09(c); return true;
    case 0x93de12: fn_0093de12(c); return true;
    case 0x93de26: fn_0093de26(c); return true;
    case 0x93de28: fn_0093de28(c); return true;
    case 0x93de52: fn_0093de52(c); return true;
    case 0x93de57: fn_0093de57(c); return true;
    case 0x93de5c: fn_0093de5c(c); return true;
    case 0x93defa: fn_0093defa(c); return true;
    case 0x93df10: fn_0093df10(c); return true;
    case 0x93df45: fn_0093df45(c); return true;
    case 0x93df55: fn_0093df55(c); return true;
    case 0x93df5b: fn_0093df5b(c); return true;
    case 0x93df6c: fn_0093df6c(c); return true;
    case 0x93e020: fn_0093e020(c); return true;
    case 0x93e048: fn_0093e048(c); return true;
    case 0x93e051: fn_0093e051(c); return true;
    case 0x93e05c: fn_0093e05c(c); return true;
    case 0x93e05e: fn_0093e05e(c); return true;
    case 0x93e07a: fn_0093e07a(c); return true;
    case 0x93e080: fn_0093e080(c); return true;
    case 0x93e0bb: fn_0093e0bb(c); return true;
    case 0x93e0be: fn_0093e0be(c); return true;
    case 0x93e0c5: fn_0093e0c5(c); return true;
    case 0x93e0cc: fn_0093e0cc(c); return true;
    case 0x93e0d3: fn_0093e0d3(c); return true;
    case 0x93e0d5: fn_0093e0d5(c); return true;
    case 0x93e0e0: fn_0093e0e0(c); return true;
    case 0x93e0eb: fn_0093e0eb(c); return true;
    case 0x93e0f6: fn_0093e0f6(c); return true;
    case 0x93e110: fn_0093e110(c); return true;
    case 0x93e113: fn_0093e113(c); return true;
    case 0x93e11a: fn_0093e11a(c); return true;
    case 0x93e121: fn_0093e121(c); return true;
    case 0x93e12c: fn_0093e12c(c); return true;
    case 0x93e137: fn_0093e137(c); return true;
    case 0x93e13d: fn_0093e13d(c); return true;
    case 0x93e144: fn_0093e144(c); return true;
    case 0x93e14f: fn_0093e14f(c); return true;
    case 0x93e155: fn_0093e155(c); return true;
    case 0x93e15c: fn_0093e15c(c); return true;
    case 0x93e160: fn_0093e160(c); return true;
    case 0x93e16d: fn_0093e16d(c); return true;
    case 0x93e178: fn_0093e178(c); return true;
    case 0x93e185: fn_0093e185(c); return true;
    case 0x93e18c: fn_0093e18c(c); return true;
    case 0x93e197: fn_0093e197(c); return true;
    case 0x93e1b2: fn_0093e1b2(c); return true;
    case 0x93e1d2: fn_0093e1d2(c); return true;
    case 0x93e1ec: fn_0093e1ec(c); return true;
    case 0x93e1fb: fn_0093e1fb(c); return true;
    case 0x93e21b: fn_0093e21b(c); return true;
    case 0x93e238: fn_0093e238(c); return true;
    case 0x93e24a: fn_0093e24a(c); return true;
    case 0x93e26a: fn_0093e26a(c); return true;
    case 0x93e287: fn_0093e287(c); return true;
    case 0x93e2a0: fn_0093e2a0(c); return true;
    case 0x93e2df: fn_0093e2df(c); return true;
    case 0x93e2ee: fn_0093e2ee(c); return true;
    case 0x93e2f6: fn_0093e2f6(c); return true;
    case 0x93e301: fn_0093e301(c); return true;
    case 0x93e30f: fn_0093e30f(c); return true;
    case 0x93e317: fn_0093e317(c); return true;
    case 0x93e320: fn_0093e320(c); return true;
    case 0x93e32b: fn_0093e32b(c); return true;
    case 0x93e331: fn_0093e331(c); return true;
    case 0x93e338: fn_0093e338(c); return true;
    case 0x93e33a: fn_0093e33a(c); return true;
    case 0x93e341: fn_0093e341(c); return true;
    case 0x93e343: fn_0093e343(c); return true;
    case 0x93e34a: fn_0093e34a(c); return true;
    case 0x93e355: fn_0093e355(c); return true;
    case 0x93e360: fn_0093e360(c); return true;
    case 0x93e365: fn_0093e365(c); return true;
    case 0x93e371: fn_0093e371(c); return true;
    case 0x93e376: fn_0093e376(c); return true;
    case 0x93e381: fn_0093e381(c); return true;
    case 0x93e386: fn_0093e386(c); return true;
    case 0x93e391: fn_0093e391(c); return true;
    case 0x93e39c: fn_0093e39c(c); return true;
    case 0x93e3a1: fn_0093e3a1(c); return true;
    case 0x93e3ac: fn_0093e3ac(c); return true;
    case 0x93e3b1: fn_0093e3b1(c); return true;
    case 0x93e3b8: fn_0093e3b8(c); return true;
    case 0x93e3bf: fn_0093e3bf(c); return true;
    case 0x93e3ca: fn_0093e3ca(c); return true;
    case 0x93e3d5: fn_0093e3d5(c); return true;
    case 0x93e3da: fn_0093e3da(c); return true;
    case 0x93e3e5: fn_0093e3e5(c); return true;
    case 0x93e3ea: fn_0093e3ea(c); return true;
    case 0x93e3f6: fn_0093e3f6(c); return true;
    case 0x93e3fb: fn_0093e3fb(c); return true;
    case 0x93e406: fn_0093e406(c); return true;
    case 0x93e40b: fn_0093e40b(c); return true;
    case 0x93e412: fn_0093e412(c); return true;
    case 0x93e414: fn_0093e414(c); return true;
    case 0x93e41b: fn_0093e41b(c); return true;
    case 0x93e422: fn_0093e422(c); return true;
    case 0x93e429: fn_0093e429(c); return true;
    case 0x93e434: fn_0093e434(c); return true;
    case 0x93e439: fn_0093e439(c); return true;
    case 0x93e444: fn_0093e444(c); return true;
    case 0x93e446: fn_0093e446(c); return true;
    case 0x93e44e: fn_0093e44e(c); return true;
    case 0x93e459: fn_0093e459(c); return true;
    case 0x93e464: fn_0093e464(c); return true;
    case 0x93e466: fn_0093e466(c); return true;
    case 0x93e46d: fn_0093e46d(c); return true;
    case 0x93e470: fn_0093e470(c); return true;
    case 0x93e477: fn_0093e477(c); return true;
    case 0x93e47b: fn_0093e47b(c); return true;
    case 0x93e496: fn_0093e496(c); return true;
    case 0x93e49e: fn_0093e49e(c); return true;
    case 0x93e4ac: fn_0093e4ac(c); return true;
    case 0x93e4b4: fn_0093e4b4(c); return true;
    case 0x93e4c0: fn_0093e4c0(c); return true;
    case 0x93e4c7: fn_0093e4c7(c); return true;
    case 0x93e4d1: fn_0093e4d1(c); return true;
    case 0x93e4d9: fn_0093e4d9(c); return true;
    case 0x93e4e1: fn_0093e4e1(c); return true;
    case 0x93e4ee: fn_0093e4ee(c); return true;
    case 0x93e4fc: fn_0093e4fc(c); return true;
    case 0x93e50a: fn_0093e50a(c); return true;
    case 0x93e51d: fn_0093e51d(c); return true;
    case 0x93e526: fn_0093e526(c); return true;
    case 0x93e534: fn_0093e534(c); return true;
    case 0x93e546: fn_0093e546(c); return true;
    case 0x93e548: fn_0093e548(c); return true;
    case 0x93e553: fn_0093e553(c); return true;
    case 0x93e559: fn_0093e559(c); return true;
    case 0x93e5e9: fn_0093e5e9(c); return true;
    case 0x93e600: fn_0093e600(c); return true;
    case 0x93e636: fn_0093e636(c); return true;
    case 0x93e645: fn_0093e645(c); return true;
    case 0x93e652: fn_0093e652(c); return true;
    case 0x93e659: fn_0093e659(c); return true;
    case 0x93e663: fn_0093e663(c); return true;
    case 0x93e669: fn_0093e669(c); return true;
    case 0x93e677: fn_0093e677(c); return true;
    case 0x93e67e: fn_0093e67e(c); return true;
    case 0x93e688: fn_0093e688(c); return true;
    case 0x93e691: fn_0093e691(c); return true;
    case 0x93e69c: fn_0093e69c(c); return true;
    case 0x93e6b2: fn_0093e6b2(c); return true;
    case 0x93e6b7: fn_0093e6b7(c); return true;
    case 0x93e6bf: fn_0093e6bf(c); return true;
    case 0x93e6d6: fn_0093e6d6(c); return true;
    case 0x93e6e3: fn_0093e6e3(c); return true;
    case 0x93e6e8: fn_0093e6e8(c); return true;
    case 0x93e6eb: fn_0093e6eb(c); return true;
    case 0x93e6fa: fn_0093e6fa(c); return true;
    case 0x93e708: fn_0093e708(c); return true;
    case 0x93e70d: fn_0093e70d(c); return true;
    case 0x93e715: fn_0093e715(c); return true;
    case 0x93e724: fn_0093e724(c); return true;
    case 0x93e731: fn_0093e731(c); return true;
    case 0x93e739: fn_0093e739(c); return true;
    case 0x93e73f: fn_0093e73f(c); return true;
    case 0x93e74b: fn_0093e74b(c); return true;
    case 0x93e759: fn_0093e759(c); return true;
    case 0x93e75e: fn_0093e75e(c); return true;
    case 0x93e766: fn_0093e766(c); return true;
    case 0x93e775: fn_0093e775(c); return true;
    case 0x93e782: fn_0093e782(c); return true;
    case 0x93e78a: fn_0093e78a(c); return true;
    case 0x93e790: fn_0093e790(c); return true;
    case 0x93e79c: fn_0093e79c(c); return true;
    case 0x93e830: fn_0093e830(c); return true;
    case 0x93e83f: fn_0093e83f(c); return true;
    case 0x93e847: fn_0093e847(c); return true;
    case 0x93e84b: fn_0093e84b(c); return true;
    case 0x93e854: fn_0093e854(c); return true;
    case 0x93e860: fn_0093e860(c); return true;
    case 0x93e86f: fn_0093e86f(c); return true;
    case 0x93e876: fn_0093e876(c); return true;
    case 0x93e87b: fn_0093e87b(c); return true;
    case 0x93e87f: fn_0093e87f(c); return true;
    case 0x93e895: fn_0093e895(c); return true;
    case 0x93e8c0: fn_0093e8c0(c); return true;
    case 0x93e8d0: fn_0093e8d0(c); return true;
    case 0x93e8d6: fn_0093e8d6(c); return true;
    case 0x93e8d9: fn_0093e8d9(c); return true;
    case 0x93e8e0: fn_0093e8e0(c); return true;
    case 0x93e901: fn_0093e901(c); return true;
    case 0x93e909: fn_0093e909(c); return true;
    case 0x93e90d: fn_0093e90d(c); return true;
    case 0x93e916: fn_0093e916(c); return true;
    case 0x93e920: fn_0093e920(c); return true;
    case 0x93e940: fn_0093e940(c); return true;
    case 0x93e95b: fn_0093e95b(c); return true;
    case 0x93e960: fn_0093e960(c); return true;
    case 0x93e970: fn_0093e970(c); return true;
    case 0x93e9a0: fn_0093e9a0(c); return true;
    case 0x93e9d0: fn_0093e9d0(c); return true;
    case 0x93e9e2: fn_0093e9e2(c); return true;
    case 0x93e9f3: fn_0093e9f3(c); return true;
    case 0x93ea25: fn_0093ea25(c); return true;
    case 0x93ea29: fn_0093ea29(c); return true;
    case 0x93ea30: fn_0093ea30(c); return true;
    case 0x93ea40: fn_0093ea40(c); return true;
    case 0x93ea50: fn_0093ea50(c); return true;
    case 0x93ea56: fn_0093ea56(c); return true;
    case 0x93ea6b: fn_0093ea6b(c); return true;
    case 0x93ea74: fn_0093ea74(c); return true;
    case 0x93ea80: fn_0093ea80(c); return true;
    case 0x93ea92: fn_0093ea92(c); return true;
    case 0x93ea94: fn_0093ea94(c); return true;
    case 0x93eaa0: fn_0093eaa0(c); return true;
    case 0x93eab8: fn_0093eab8(c); return true;
    case 0x93eaba: fn_0093eaba(c); return true;
    case 0x93eae7: fn_0093eae7(c); return true;
    case 0x93eaec: fn_0093eaec(c); return true;
    case 0x93eaf7: fn_0093eaf7(c); return true;
    case 0x93eb20: fn_0093eb20(c); return true;
    case 0x93eb65: fn_0093eb65(c); return true;
    case 0x93eb6e: fn_0093eb6e(c); return true;
    case 0x93eb72: fn_0093eb72(c); return true;
    case 0x93eb80: fn_0093eb80(c); return true;
    case 0x93eb90: fn_0093eb90(c); return true;
    case 0x93ebd0: fn_0093ebd0(c); return true;
    case 0x93ebec: fn_0093ebec(c); return true;
    case 0x93ebee: fn_0093ebee(c); return true;
    case 0x93ec1b: fn_0093ec1b(c); return true;
    case 0x93ec20: fn_0093ec20(c); return true;
    case 0x93ec2b: fn_0093ec2b(c); return true;
    case 0x93ec50: fn_0093ec50(c); return true;
    case 0x93ec95: fn_0093ec95(c); return true;
    case 0x93ec9e: fn_0093ec9e(c); return true;
    case 0x93eca2: fn_0093eca2(c); return true;
    case 0x93ecb0: fn_0093ecb0(c); return true;
    case 0x93ecc0: fn_0093ecc0(c); return true;
    case 0x93ed00: fn_0093ed00(c); return true;
    case 0x93ed36: fn_0093ed36(c); return true;
    case 0x93ed3b: fn_0093ed3b(c); return true;
    case 0x93ed46: fn_0093ed46(c); return true;
    case 0x93ed60: fn_0093ed60(c); return true;
    case 0x93ed95: fn_0093ed95(c); return true;
    case 0x93ed98: fn_0093ed98(c); return true;
    case 0x93ed9c: fn_0093ed9c(c); return true;
    case 0x93eda2: fn_0093eda2(c); return true;
    case 0x93edb5: fn_0093edb5(c); return true;
    case 0x93edf0: fn_0093edf0(c); return true;
    case 0x93ee04: fn_0093ee04(c); return true;
    case 0x93ee09: fn_0093ee09(c); return true;
    case 0x93ee11: fn_0093ee11(c); return true;
    case 0x93ee1c: fn_0093ee1c(c); return true;
    case 0x93ee23: fn_0093ee23(c); return true;
    case 0x93ee2a: fn_0093ee2a(c); return true;
    case 0x93ee36: fn_0093ee36(c); return true;
    case 0x93ee38: fn_0093ee38(c); return true;
    case 0x93ee3a: fn_0093ee3a(c); return true;
    case 0x93ee40: fn_0093ee40(c); return true;
    case 0x93ee45: fn_0093ee45(c); return true;
    case 0x93ee49: fn_0093ee49(c); return true;
    case 0x93ee51: fn_0093ee51(c); return true;
    case 0x93ee5f: fn_0093ee5f(c); return true;
    case 0x93ee6d: fn_0093ee6d(c); return true;
    case 0x93ee70: fn_0093ee70(c); return true;
    case 0x93eea1: fn_0093eea1(c); return true;
    case 0x93eeb0: fn_0093eeb0(c); return true;
    case 0x93eeb7: fn_0093eeb7(c); return true;
    case 0x93eeb8: fn_0093eeb8(c); return true;
    case 0x93eec0: fn_0093eec0(c); return true;
    case 0x93eee0: fn_0093eee0(c); return true;
    case 0x93ef00: fn_0093ef00(c); return true;
    case 0x93ef10: fn_0093ef10(c); return true;
    case 0x93ef16: fn_0093ef16(c); return true;
    case 0x93ef19: fn_0093ef19(c); return true;
    case 0x93ef20: fn_0093ef20(c); return true;
    case 0x93ef30: fn_0093ef30(c); return true;
    case 0x93ef40: fn_0093ef40(c); return true;
    case 0x93ef51: fn_0093ef51(c); return true;
    case 0x93ef62: fn_0093ef62(c); return true;
    case 0x93ef6b: fn_0093ef6b(c); return true;
    case 0x93ef80: fn_0093ef80(c); return true;
    case 0x93ef90: fn_0093ef90(c); return true;
    case 0x93ef9a: fn_0093ef9a(c); return true;
    case 0x93efb0: fn_0093efb0(c); return true;
    case 0x93efbe: fn_0093efbe(c); return true;
    case 0x93efd1: fn_0093efd1(c); return true;
    case 0x93efdb: fn_0093efdb(c); return true;
    case 0x93efe6: fn_0093efe6(c); return true;
    case 0x93efec: fn_0093efec(c); return true;
    case 0x93eff3: fn_0093eff3(c); return true;
    case 0x93efff: fn_0093efff(c); return true;
    case 0x93f011: fn_0093f011(c); return true;
    case 0x93f01f: fn_0093f01f(c); return true;
    case 0x93f032: fn_0093f032(c); return true;
    case 0x93f040: fn_0093f040(c); return true;
    case 0x93f045: fn_0093f045(c); return true;
    case 0x93f04a: fn_0093f04a(c); return true;
    case 0x93f050: fn_0093f050(c); return true;
    case 0x93f060: fn_0093f060(c); return true;
    case 0x93f068: fn_0093f068(c); return true;
    case 0x93f06f: fn_0093f06f(c); return true;
    case 0x93f075: fn_0093f075(c); return true;
    case 0x93f078: fn_0093f078(c); return true;
    case 0x93f080: fn_0093f080(c); return true;
    case 0x93f08c: fn_0093f08c(c); return true;
    case 0x93f093: fn_0093f093(c); return true;
    case 0x93f0a0: fn_0093f0a0(c); return true;
    case 0x93f0b0: fn_0093f0b0(c); return true;
    case 0x93f0c0: fn_0093f0c0(c); return true;
    case 0x93f0d0: fn_0093f0d0(c); return true;
    case 0x93f120: fn_0093f120(c); return true;
    case 0x93f130: fn_0093f130(c); return true;
    case 0x93f181: fn_0093f181(c); return true;
    case 0x93f184: fn_0093f184(c); return true;
    case 0x93f1a0: fn_0093f1a0(c); return true;
    case 0x93f1a3: fn_0093f1a3(c); return true;
    case 0x93f1a4: fn_0093f1a4(c); return true;
    case 0x93f1c4: fn_0093f1c4(c); return true;
    case 0x93f1cb: fn_0093f1cb(c); return true;
    case 0x93f1d5: fn_0093f1d5(c); return true;
    case 0x93f1d8: fn_0093f1d8(c); return true;
    case 0x93f1f0: fn_0093f1f0(c); return true;
    case 0x93f200: fn_0093f200(c); return true;
    case 0x93f220: fn_0093f220(c); return true;
    case 0x93f230: fn_0093f230(c); return true;
    case 0x93f23a: fn_0093f23a(c); return true;
    case 0x93f252: fn_0093f252(c); return true;
    case 0x93f260: fn_0093f260(c); return true;
    case 0x93f270: fn_0093f270(c); return true;
    case 0x93f276: fn_0093f276(c); return true;
    case 0x93f279: fn_0093f279(c); return true;
    case 0x93f280: fn_0093f280(c); return true;
    case 0x93f390: fn_0093f390(c); return true;
    case 0x93f3fa: fn_0093f3fa(c); return true;
    case 0x93f410: fn_0093f410(c); return true;
    case 0x93f498: fn_0093f498(c); return true;
    case 0x93f4b0: fn_0093f4b0(c); return true;
    case 0x93f5a6: fn_0093f5a6(c); return true;
    case 0x93f5c0: fn_0093f5c0(c); return true;
    case 0x93f6a0: fn_0093f6a0(c); return true;
    case 0x93f700: fn_0093f700(c); return true;
    case 0x93f722: fn_0093f722(c); return true;
    case 0x93f72b: fn_0093f72b(c); return true;
    case 0x93f733: fn_0093f733(c); return true;
    case 0x93f73b: fn_0093f73b(c); return true;
    case 0x93f74d: fn_0093f74d(c); return true;
    case 0x93f765: fn_0093f765(c); return true;
    case 0x93f77c: fn_0093f77c(c); return true;
    case 0x93f78f: fn_0093f78f(c); return true;
    case 0x93f798: fn_0093f798(c); return true;
    case 0x93f7a0: fn_0093f7a0(c); return true;
    case 0x93f7e0: fn_0093f7e0(c); return true;
    case 0x93f7f4: fn_0093f7f4(c); return true;
    case 0x93f806: fn_0093f806(c); return true;
    case 0x93f810: fn_0093f810(c); return true;
    case 0x93f81c: fn_0093f81c(c); return true;
    case 0x93f831: fn_0093f831(c); return true;
    case 0x93f846: fn_0093f846(c); return true;
    case 0x93f856: fn_0093f856(c); return true;
    case 0x93f860: fn_0093f860(c); return true;
    case 0x93f867: fn_0093f867(c); return true;
    case 0x93f870: fn_0093f870(c); return true;
    case 0x93f89c: fn_0093f89c(c); return true;
    case 0x93f8a1: fn_0093f8a1(c); return true;
    case 0x93f8a8: fn_0093f8a8(c); return true;
    case 0x93f8d6: fn_0093f8d6(c); return true;
    case 0x93f948: fn_0093f948(c); return true;
    case 0x93f955: fn_0093f955(c); return true;
    case 0x93f960: fn_0093f960(c); return true;
    case 0x93f975: fn_0093f975(c); return true;
    case 0x93f982: fn_0093f982(c); return true;
    case 0x93f988: fn_0093f988(c); return true;
    case 0x93f98c: fn_0093f98c(c); return true;
    case 0x93f993: fn_0093f993(c); return true;
    case 0x93f995: fn_0093f995(c); return true;
    case 0x93f99a: fn_0093f99a(c); return true;
    case 0x93f9a4: fn_0093f9a4(c); return true;
    case 0x93f9b5: fn_0093f9b5(c); return true;
    case 0x93f9c6: fn_0093f9c6(c); return true;
    case 0x93f9c8: fn_0093f9c8(c); return true;
    case 0x93f9d0: fn_0093f9d0(c); return true;
    case 0x93f9dd: fn_0093f9dd(c); return true;
    case 0x93f9e5: fn_0093f9e5(c); return true;
    case 0x93f9ed: fn_0093f9ed(c); return true;
    case 0x93f9f0: fn_0093f9f0(c); return true;
    case 0x93fa54: fn_0093fa54(c); return true;
    case 0x93fa60: fn_0093fa60(c); return true;
    case 0x93fa67: fn_0093fa67(c); return true;
    case 0x93fa6d: fn_0093fa6d(c); return true;
    case 0x93fa85: fn_0093fa85(c); return true;
    case 0x93fa90: fn_0093fa90(c); return true;
    case 0x93fa9d: fn_0093fa9d(c); return true;
    case 0x93faa5: fn_0093faa5(c); return true;
    case 0x93faa7: fn_0093faa7(c); return true;
    case 0x93faaa: fn_0093faaa(c); return true;
    case 0x93faab: fn_0093faab(c); return true;
    case 0x93face: fn_0093face(c); return true;
    case 0x93fae0: fn_0093fae0(c); return true;
    case 0x93faf9: fn_0093faf9(c); return true;
    case 0x93fb10: fn_0093fb10(c); return true;
    case 0x93fb2a: fn_0093fb2a(c); return true;
    case 0x93fb2c: fn_0093fb2c(c); return true;
    case 0x93fb30: fn_0093fb30(c); return true;
    case 0x93fb34: fn_0093fb34(c); return true;
    case 0x93fb3f: fn_0093fb3f(c); return true;
    case 0x93fb43: fn_0093fb43(c); return true;
    case 0x93fb4f: fn_0093fb4f(c); return true;
    case 0x93fb51: fn_0093fb51(c); return true;
    case 0x93fb60: fn_0093fb60(c); return true;
    case 0x93fb6a: fn_0093fb6a(c); return true;
    case 0x93fbbe: fn_0093fbbe(c); return true;
    case 0x93fbc4: fn_0093fbc4(c); return true;
    case 0x93fbcc: fn_0093fbcc(c); return true;
    case 0x93fbda: fn_0093fbda(c); return true;
    case 0x93fbe3: fn_0093fbe3(c); return true;
    case 0x93fbeb: fn_0093fbeb(c); return true;
    case 0x93fbfa: fn_0093fbfa(c); return true;
    case 0x93fc04: fn_0093fc04(c); return true;
    case 0x93fc8d: fn_0093fc8d(c); return true;
    case 0x93fca3: fn_0093fca3(c); return true;
    case 0x93fca7: fn_0093fca7(c); return true;
    case 0x93fcb7: fn_0093fcb7(c); return true;
    case 0x93fcba: fn_0093fcba(c); return true;
    case 0x93fcd0: fn_0093fcd0(c); return true;
    case 0x93fcd9: fn_0093fcd9(c); return true;
    case 0x93fcdf: fn_0093fcdf(c); return true;
    case 0x93fce5: fn_0093fce5(c); return true;
    case 0x93fcf7: fn_0093fcf7(c); return true;
    case 0x93fd00: fn_0093fd00(c); return true;
    case 0x93fd07: fn_0093fd07(c); return true;
    case 0x93fd08: fn_0093fd08(c); return true;
    case 0x93fd20: fn_0093fd20(c); return true;
    case 0x93fd30: fn_0093fd30(c); return true;
    case 0x93fd33: fn_0093fd33(c); return true;
    case 0x93fd63: fn_0093fd63(c); return true;
    case 0x93fd66: fn_0093fd66(c); return true;
    case 0x93fd70: fn_0093fd70(c); return true;
    case 0x93fd99: fn_0093fd99(c); return true;
    case 0x93fdaa: fn_0093fdaa(c); return true;
    case 0x93fdad: fn_0093fdad(c); return true;
    case 0x93fdbe: fn_0093fdbe(c); return true;
    case 0x93fdc6: fn_0093fdc6(c); return true;
    case 0x93fdcf: fn_0093fdcf(c); return true;
    case 0x93fde0: fn_0093fde0(c); return true;
    case 0x93fdf0: fn_0093fdf0(c); return true;
    case 0x93fdf3: fn_0093fdf3(c); return true;
    case 0x93fdf7: fn_0093fdf7(c); return true;
    case 0x93fe1d: fn_0093fe1d(c); return true;
    case 0x93fe27: fn_0093fe27(c); return true;
    case 0x93fe2a: fn_0093fe2a(c); return true;
    case 0x93fe30: fn_0093fe30(c); return true;
    case 0x93fe4a: fn_0093fe4a(c); return true;
    case 0x93fe50: fn_0093fe50(c); return true;
    case 0x93fe66: fn_0093fe66(c); return true;
    case 0x93fe6c: fn_0093fe6c(c); return true;
    case 0x93fe7e: fn_0093fe7e(c); return true;
    case 0x93fe84: fn_0093fe84(c); return true;
    case 0x93fe90: fn_0093fe90(c); return true;
    case 0x93feb2: fn_0093feb2(c); return true;
    case 0x93fec2: fn_0093fec2(c); return true;
    case 0x93fed8: fn_0093fed8(c); return true;
    case 0x93fee0: fn_0093fee0(c); return true;
    case 0x93ff07: fn_0093ff07(c); return true;
    case 0x93ff12: fn_0093ff12(c); return true;
    case 0x93ff16: fn_0093ff16(c); return true;
    case 0x93ff1a: fn_0093ff1a(c); return true;
    case 0x93ff22: fn_0093ff22(c); return true;
    case 0x93ff31: fn_0093ff31(c); return true;
    case 0x93ff37: fn_0093ff37(c); return true;
    case 0x93ff3f: fn_0093ff3f(c); return true;
    case 0x93ff45: fn_0093ff45(c); return true;
    case 0x93ff56: fn_0093ff56(c); return true;
    case 0x93ff63: fn_0093ff63(c); return true;
    case 0x93ff77: fn_0093ff77(c); return true;
    case 0x93ff7d: fn_0093ff7d(c); return true;
    case 0x93ff91: fn_0093ff91(c); return true;
    case 0x93ffa0: fn_0093ffa0(c); return true;
    case 0x93ffc1: fn_0093ffc1(c); return true;
    case 0x93ffd0: fn_0093ffd0(c); return true;
    case 0x93ffe6: fn_0093ffe6(c); return true;
    default: return false;
    }
}
