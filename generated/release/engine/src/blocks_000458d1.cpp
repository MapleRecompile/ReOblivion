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
__attribute__((noinline)) void fn_004458d1(X86 *RECOMP_CTX c) {
    {   /* 004458d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004458d2 MOV ECX,EAX */
    {   /* 004458d4 CALL 0x4e5fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4458d9u);
        recomp_call(c, 0x4e5fe0u);
    }
    c->eip = 0x4458d4u; recomp_jump(c, 0x4458d9u); return;
}
__attribute__((noinline)) void fn_004458d9(X86 *RECOMP_CTX c) {
    {   /* 004458d9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004458da POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004458db RET 0x4 */
}
__attribute__((noinline)) void fn_004458de(X86 *RECOMP_CTX c) {
    {   /* 004458de PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004458e0 PUSH 0xab1b00 */
        uint32_t v_ = 0xab1b00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004458e5 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004458ea PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004458ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004458ed CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4458f2u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4458edu; recomp_jump(c, 0x4458f2u); return;
}
__attribute__((noinline)) void fn_004458f2(X86 *RECOMP_CTX c) {
    {   /* 004458f2 ADD ESP,0x14 */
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
    {   /* 004458f5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x84u);  /* 004458f6 LEA ECX,dword ptr [ESI + 0x84] */
    {   /* 004458fc CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445901u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x4458fcu; recomp_jump(c, 0x445901u); return;
}
__attribute__((noinline)) void fn_00445901(X86 *RECOMP_CTX c) {
    {   /* 00445901 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445902 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445903 RET 0x4 */
}
__attribute__((noinline)) void fn_00445906(X86 *RECOMP_CTX c) {
    {   /* 00445906 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445908 PUSH 0xab19f8 */
        uint32_t v_ = 0xab19f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044590d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445912 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445914 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445915 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x44591au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445915u; recomp_jump(c, 0x44591au); return;
}
__attribute__((noinline)) void fn_0044591a(X86 *RECOMP_CTX c) {
    {   /* 0044591a ADD ESP,0x14 */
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
    {   /* 0044591d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x7cu);  /* 0044591e LEA ECX,dword ptr [ESI + 0x7c] */
    {   /* 00445921 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445926u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445921u; recomp_jump(c, 0x445926u); return;
}
__attribute__((noinline)) void fn_00445926(X86 *RECOMP_CTX c) {
    {   /* 00445926 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445927 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445928 RET 0x4 */
}
__attribute__((noinline)) void fn_0044592b(X86 *RECOMP_CTX c) {
    {   /* 0044592b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044592d PUSH 0xab1ae4 */
        uint32_t v_ = 0xab1ae4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445932 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445937 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445939 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044593a CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x44593fu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x44593au; recomp_jump(c, 0x44593fu); return;
}
__attribute__((noinline)) void fn_0044593f(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0044593f MOV ESI,EAX */
    {   /* 00445941 ADD ESP,0x14 */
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
    {   /* 00445944 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x445946u; recomp_jump(c, 0x445881u); return; }  /* 00445946 JE 0x445881 */
    c->eip = 0x445946u; recomp_jump(c, 0x44594cu); return;
}
__attribute__((noinline)) void fn_0044594c(X86 *RECOMP_CTX c) {
    {   /* 0044594c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044594d CALL 0x524670 */
        c->r[4] -= 4; wr32(c->r[4], 0x445952u);
        recomp_call(c, 0x524670u);
    }
    c->eip = 0x44594du; recomp_jump(c, 0x445952u); return;
}
__attribute__((noinline)) void fn_00445952(X86 *RECOMP_CTX c) {
    {   /* 00445952 ADD ESP,0x4 */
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
    {   /* 00445955 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x445957u; recomp_jump(c, 0x445971u); return; }  /* 00445957 JNE 0x445971 */
    c->eip = 0x445957u; recomp_jump(c, 0x445959u); return;
}
__attribute__((noinline)) void fn_00445959(X86 *RECOMP_CTX c) {
    {   /* 00445959 PUSH 0x3be */
        uint32_t v_ = 0x3beu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044595e PUSH 0x9f3698 */
        uint32_t v_ = 0x9f3698u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445963 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445964 CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x445969u);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x445964u; recomp_jump(c, 0x445969u); return;
}
__attribute__((noinline)) void fn_00445969(X86 *RECOMP_CTX c) {
    {   /* 00445969 ADD ESP,0xc */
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
    {   /* 0044596c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0044596d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0044596e RET 0x4 */
}
__attribute__((noinline)) void fn_00445971(X86 *RECOMP_CTX c) {
    {   /* 00445971 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00445972 MOV ECX,ESI */
    {   /* 00445974 CALL 0x525760 */
        c->r[4] -= 4; wr32(c->r[4], 0x445979u);
        recomp_call(c, 0x525760u);
    }
    c->eip = 0x445974u; recomp_jump(c, 0x445979u); return;
}
__attribute__((noinline)) void fn_00445979(X86 *RECOMP_CTX c) {
    {   /* 00445979 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0044597a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0044597b RET 0x4 */
}
__attribute__((noinline)) void fn_0044597e(X86 *RECOMP_CTX c) {
    {   /* 0044597e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445980 PUSH 0xaaf99c */
        uint32_t v_ = 0xaaf99cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445985 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044598a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044598c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0044598d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445992u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x44598du; recomp_jump(c, 0x445992u); return;
}
__attribute__((noinline)) void fn_00445992(X86 *RECOMP_CTX c) {
    {   /* 00445992 ADD ESP,0x14 */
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
    {   /* 00445995 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x64u);  /* 00445996 LEA ECX,dword ptr [ESI + 0x64] */
    {   /* 00445999 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x44599eu);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445999u; recomp_jump(c, 0x44599eu); return;
}
__attribute__((noinline)) void fn_0044599e(X86 *RECOMP_CTX c) {
    {   /* 0044599e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0044599f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004459a0 RET 0x4 */
}
__attribute__((noinline)) void fn_004459a3(X86 *RECOMP_CTX c) {
    {   /* 004459a3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459a5 PUSH 0xab19dc */
        uint32_t v_ = 0xab19dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459aa PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459af PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459b2 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4459b7u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4459b2u; recomp_jump(c, 0x4459b7u); return;
}
__attribute__((noinline)) void fn_004459b7(X86 *RECOMP_CTX c) {
    {   /* 004459b7 ADD ESP,0x14 */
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
    {   /* 004459ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x5cu);  /* 004459bb LEA ECX,dword ptr [ESI + 0x5c] */
    {   /* 004459be CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4459c3u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x4459beu; recomp_jump(c, 0x4459c3u); return;
}
__attribute__((noinline)) void fn_004459c3(X86 *RECOMP_CTX c) {
    {   /* 004459c3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004459c4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004459c5 RET 0x4 */
}
__attribute__((noinline)) void fn_004459c8(X86 *RECOMP_CTX c) {
    {   /* 004459c8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459ca PUSH 0xab19c4 */
        uint32_t v_ = 0xab19c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459cf PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459d4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459d7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4459dcu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4459d7u; recomp_jump(c, 0x4459dcu); return;
}
__attribute__((noinline)) void fn_004459dc(X86 *RECOMP_CTX c) {
    {   /* 004459dc ADD ESP,0x14 */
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
    {   /* 004459df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x54u);  /* 004459e0 LEA ECX,dword ptr [ESI + 0x54] */
    {   /* 004459e3 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4459e8u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x4459e3u; recomp_jump(c, 0x4459e8u); return;
}
__attribute__((noinline)) void fn_004459e8(X86 *RECOMP_CTX c) {
    {   /* 004459e8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004459e9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004459ea RET 0x4 */
}
__attribute__((noinline)) void fn_004459ed(X86 *RECOMP_CTX c) {
    {   /* 004459ed PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459ef PUSH 0xab1acc */
        uint32_t v_ = 0xab1accu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459f4 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004459fc CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445a01u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4459fcu; recomp_jump(c, 0x445a01u); return;
}
__attribute__((noinline)) void fn_00445a01(X86 *RECOMP_CTX c) {
    {   /* 00445a01 ADD ESP,0x14 */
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
    {   /* 00445a04 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x34u);  /* 00445a05 LEA ECX,dword ptr [ESI + 0x34] */
    {   /* 00445a08 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445a0du);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445a08u; recomp_jump(c, 0x445a0du); return;
}
__attribute__((noinline)) void fn_00445a0d(X86 *RECOMP_CTX c) {
    {   /* 00445a0d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445a0e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445a0f RET 0x4 */
}
__attribute__((noinline)) void fn_00445a12(X86 *RECOMP_CTX c) {
    {   /* 00445a12 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a14 PUSH 0xab1ab4 */
        uint32_t v_ = 0xab1ab4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a19 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a1e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a21 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445a26u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445a21u; recomp_jump(c, 0x445a26u); return;
}
__attribute__((noinline)) void fn_00445a26(X86 *RECOMP_CTX c) {
    {   /* 00445a26 ADD ESP,0x14 */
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
    {   /* 00445a29 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x3cu);  /* 00445a2a LEA ECX,dword ptr [ESI + 0x3c] */
    {   /* 00445a2d CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445a32u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445a2du; recomp_jump(c, 0x445a32u); return;
}
__attribute__((noinline)) void fn_00445a32(X86 *RECOMP_CTX c) {
    {   /* 00445a32 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445a33 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445a34 RET 0x4 */
}
__attribute__((noinline)) void fn_00445a37(X86 *RECOMP_CTX c) {
    {   /* 00445a37 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a39 PUSH 0xab1994 */
        uint32_t v_ = 0xab1994u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a3e PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a43 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a45 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a46 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445a4bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445a46u; recomp_jump(c, 0x445a4bu); return;
}
__attribute__((noinline)) void fn_00445a4b(X86 *RECOMP_CTX c) {
    {   /* 00445a4b ADD ESP,0x14 */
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
    {   /* 00445a4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 00445a4f LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 00445a52 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445a57u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445a52u; recomp_jump(c, 0x445a57u); return;
}
__attribute__((noinline)) void fn_00445a57(X86 *RECOMP_CTX c) {
    {   /* 00445a57 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445a58 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445a59 RET 0x4 */
}
__attribute__((noinline)) void fn_00445a5c(X86 *RECOMP_CTX c) {
    {   /* 00445a5c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a5e PUSH 0xab1974 */
        uint32_t v_ = 0xab1974u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a63 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a68 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a6a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a6b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445a70u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445a6bu; recomp_jump(c, 0x445a70u); return;
}
__attribute__((noinline)) void fn_00445a70(X86 *RECOMP_CTX c) {
    {   /* 00445a70 ADD ESP,0x14 */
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
    {   /* 00445a73 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4cu);  /* 00445a74 LEA ECX,dword ptr [ESI + 0x4c] */
    {   /* 00445a77 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445a7cu);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445a77u; recomp_jump(c, 0x445a7cu); return;
}
__attribute__((noinline)) void fn_00445a7c(X86 *RECOMP_CTX c) {
    {   /* 00445a7c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445a7d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445a7e RET 0x4 */
}
__attribute__((noinline)) void fn_00445a81(X86 *RECOMP_CTX c) {
    {   /* 00445a81 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a83 PUSH 0xaafb18 */
        uint32_t v_ = 0xaafb18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a88 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a8d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a8f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445a90 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445a95u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445a90u; recomp_jump(c, 0x445a95u); return;
}
__attribute__((noinline)) void fn_00445a95(X86 *RECOMP_CTX c) {
    {   /* 00445a95 ADD ESP,0x14 */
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
    {   /* 00445a98 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x6cu);  /* 00445a99 LEA ECX,dword ptr [ESI + 0x6c] */
    {   /* 00445a9c CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445aa1u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445a9cu; recomp_jump(c, 0x445aa1u); return;
}
__attribute__((noinline)) void fn_00445aa1(X86 *RECOMP_CTX c) {
    {   /* 00445aa1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445aa2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445aa3 RET 0x4 */
}
__attribute__((noinline)) void fn_00445aa6(X86 *RECOMP_CTX c) {
    {   /* 00445aa6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445aa8 PUSH 0xab03b0 */
        uint32_t v_ = 0xab03b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445aad PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445ab2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445ab4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445ab5 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445abau);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445ab5u; recomp_jump(c, 0x445abau); return;
}
__attribute__((noinline)) void fn_00445aba(X86 *RECOMP_CTX c) {
    {   /* 00445aba ADD ESP,0x14 */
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
    {   /* 00445abd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x74u);  /* 00445abe LEA ECX,dword ptr [ESI + 0x74] */
    {   /* 00445ac1 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445ac6u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445ac1u; recomp_jump(c, 0x445ac6u); return;
}
__attribute__((noinline)) void fn_00445ac6(X86 *RECOMP_CTX c) {
    {   /* 00445ac6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445ac7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445ac8 RET 0x4 */
}
__attribute__((noinline)) void fn_00445acb(X86 *RECOMP_CTX c) {
    {   /* 00445acb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445acd PUSH 0xab19ac */
        uint32_t v_ = 0xab19acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445ad2 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445ad7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445ad9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445ada CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445adfu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445adau; recomp_jump(c, 0x445adfu); return;
}
__attribute__((noinline)) void fn_00445adf(X86 *RECOMP_CTX c) {
    {   /* 00445adf ADD ESP,0x14 */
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
    {   /* 00445ae2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8cu);  /* 00445ae3 LEA ECX,dword ptr [ESI + 0x8c] */
    {   /* 00445ae9 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445aeeu);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445ae9u; recomp_jump(c, 0x445aeeu); return;
}
__attribute__((noinline)) void fn_00445aee(X86 *RECOMP_CTX c) {
    {   /* 00445aee POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445aef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445af0 RET 0x4 */
}
__attribute__((noinline)) void fn_00445af3(X86 *RECOMP_CTX c) {
    {   /* 00445af3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445af5 PUSH 0xab03fc */
        uint32_t v_ = 0xab03fcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445afa PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445aff PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b01 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b02 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445b07u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445b02u; recomp_jump(c, 0x445b07u); return;
}
__attribute__((noinline)) void fn_00445b07(X86 *RECOMP_CTX c) {
    {   /* 00445b07 ADD ESP,0x14 */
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
    {   /* 00445b0a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x14u);  /* 00445b0b LEA ECX,dword ptr [ESI + 0x14] */
    {   /* 00445b0e CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445b13u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445b0eu; recomp_jump(c, 0x445b13u); return;
}
__attribute__((noinline)) void fn_00445b13(X86 *RECOMP_CTX c) {
    {   /* 00445b13 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445b14 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445b15 RET 0x4 */
}
__attribute__((noinline)) void fn_00445b18(X86 *RECOMP_CTX c) {
    {   /* 00445b18 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b1a PUSH 0xab1a98 */
        uint32_t v_ = 0xab1a98u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b1f PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b24 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b26 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b27 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445b2cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445b27u; recomp_jump(c, 0x445b2cu); return;
}
__attribute__((noinline)) void fn_00445b2c(X86 *RECOMP_CTX c) {
    {   /* 00445b2c ADD ESP,0x14 */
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
    {   /* 00445b2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x1cu);  /* 00445b30 LEA ECX,dword ptr [ESI + 0x1c] */
    {   /* 00445b33 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445b38u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445b33u; recomp_jump(c, 0x445b38u); return;
}
__attribute__((noinline)) void fn_00445b38(X86 *RECOMP_CTX c) {
    {   /* 00445b38 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445b39 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445b3a RET 0x4 */
}
__attribute__((noinline)) void fn_00445b3d(X86 *RECOMP_CTX c) {
    {   /* 00445b3d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b3f PUSH 0xaaf708 */
        uint32_t v_ = 0xaaf708u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b44 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b49 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b4b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b4c CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445b51u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445b4cu; recomp_jump(c, 0x445b51u); return;
}
__attribute__((noinline)) void fn_00445b51(X86 *RECOMP_CTX c) {
    {   /* 00445b51 ADD ESP,0x14 */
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
    {   /* 00445b54 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xcu);  /* 00445b55 LEA ECX,dword ptr [ESI + 0xc] */
    {   /* 00445b58 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445b5du);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445b58u; recomp_jump(c, 0x445b5du); return;
}
__attribute__((noinline)) void fn_00445b5d(X86 *RECOMP_CTX c) {
    {   /* 00445b5d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445b5e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445b5f RET 0x4 */
}
__attribute__((noinline)) void fn_00445b62(X86 *RECOMP_CTX c) {
    {   /* 00445b62 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b64 PUSH 0xab0394 */
        uint32_t v_ = 0xab0394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b69 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b6e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b70 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b71 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445b76u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445b71u; recomp_jump(c, 0x445b76u); return;
}
__attribute__((noinline)) void fn_00445b76(X86 *RECOMP_CTX c) {
    {   /* 00445b76 ADD ESP,0x14 */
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
    {   /* 00445b79 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x4u);  /* 00445b7a LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 00445b7d CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445b82u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445b7du; recomp_jump(c, 0x445b82u); return;
}
__attribute__((noinline)) void fn_00445b82(X86 *RECOMP_CTX c) {
    {   /* 00445b82 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445b83 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445b84 RET 0x4 */
}
__attribute__((noinline)) void fn_00445b87(X86 *RECOMP_CTX c) {
    {   /* 00445b87 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b89 PUSH 0xaafe50 */
        uint32_t v_ = 0xaafe50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b8e PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b93 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b95 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445b96 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445b9bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445b96u; recomp_jump(c, 0x445b9bu); return;
}
__attribute__((noinline)) void fn_00445b9b(X86 *RECOMP_CTX c) {
    {   /* 00445b9b ADD ESP,0x14 */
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
    {   /* 00445b9e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x2cu);  /* 00445b9f LEA ECX,dword ptr [ESI + 0x2c] */
    {   /* 00445ba2 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445ba7u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445ba2u; recomp_jump(c, 0x445ba7u); return;
}
__attribute__((noinline)) void fn_00445ba7(X86 *RECOMP_CTX c) {
    {   /* 00445ba7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445ba8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445ba9 RET 0x4 */
}
__attribute__((noinline)) void fn_00445bac(X86 *RECOMP_CTX c) {
    {   /* 00445bac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445bae PUSH 0xaaf9ec */
        uint32_t v_ = 0xaaf9ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445bb3 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445bb8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445bba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445bbb CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445bc0u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445bbbu; recomp_jump(c, 0x445bc0u); return;
}
__attribute__((noinline)) void fn_00445bc0(X86 *RECOMP_CTX c) {
    {   /* 00445bc0 ADD ESP,0x14 */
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
    {   /* 00445bc3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x24u);  /* 00445bc4 LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 00445bc7 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445bccu);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445bc7u; recomp_jump(c, 0x445bccu); return;
}
__attribute__((noinline)) void fn_00445bcc(X86 *RECOMP_CTX c) {
    {   /* 00445bcc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445bcd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445bce RET 0x4 */
}
__attribute__((noinline)) void fn_00445bd1(X86 *RECOMP_CTX c) {
    {   /* 00445bd1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445bd3 PUSH 0xab1a78 */
        uint32_t v_ = 0xab1a78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445bd8 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445bdd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445bdf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445be0 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445be5u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445be0u; recomp_jump(c, 0x445be5u); return;
}
__attribute__((noinline)) void fn_00445be5(X86 *RECOMP_CTX c) {
    {   /* 00445be5 ADD ESP,0x14 */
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
    {   /* 00445be8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x94u);  /* 00445be9 LEA ECX,dword ptr [ESI + 0x94] */
    {   /* 00445bef CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445bf4u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445befu; recomp_jump(c, 0x445bf4u); return;
}
__attribute__((noinline)) void fn_00445bf4(X86 *RECOMP_CTX c) {
    {   /* 00445bf4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445bf5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445bf6 RET 0x4 */
}
__attribute__((noinline)) void fn_00445bf9(X86 *RECOMP_CTX c) {
    {   /* 00445bf9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445bfb PUSH 0xab1a5c */
        uint32_t v_ = 0xab1a5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c00 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c05 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c07 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c08 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445c0du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445c08u; recomp_jump(c, 0x445c0du); return;
}
__attribute__((noinline)) void fn_00445c0d(X86 *RECOMP_CTX c) {
    {   /* 00445c0d ADD ESP,0x14 */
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
    {   /* 00445c10 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x9cu);  /* 00445c11 LEA ECX,dword ptr [ESI + 0x9c] */
    {   /* 00445c17 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445c1cu);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445c17u; recomp_jump(c, 0x445c1cu); return;
}
__attribute__((noinline)) void fn_00445c1c(X86 *RECOMP_CTX c) {
    {   /* 00445c1c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445c1d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445c1e RET 0x4 */
}
__attribute__((noinline)) void fn_00445c21(X86 *RECOMP_CTX c) {
    {   /* 00445c21 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c23 PUSH 0xab03e0 */
        uint32_t v_ = 0xab03e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c28 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c30 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445c35u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445c30u; recomp_jump(c, 0x445c35u); return;
}
__attribute__((noinline)) void fn_00445c35(X86 *RECOMP_CTX c) {
    {   /* 00445c35 ADD ESP,0x14 */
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
    {   /* 00445c38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xa4u);  /* 00445c39 LEA ECX,dword ptr [ESI + 0xa4] */
    {   /* 00445c3f CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445c44u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445c3fu; recomp_jump(c, 0x445c44u); return;
}
__attribute__((noinline)) void fn_00445c44(X86 *RECOMP_CTX c) {
    {   /* 00445c44 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445c45 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445c46 RET 0x4 */
}
__attribute__((noinline)) void fn_00445c49(X86 *RECOMP_CTX c) {
    {   /* 00445c49 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c4b PUSH 0xab1a40 */
        uint32_t v_ = 0xab1a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c50 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c55 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c57 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c58 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445c5du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445c58u; recomp_jump(c, 0x445c5du); return;
}
__attribute__((noinline)) void fn_00445c5d(X86 *RECOMP_CTX c) {
    {   /* 00445c5d ADD ESP,0x14 */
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
    {   /* 00445c60 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xb4u);  /* 00445c61 LEA ECX,dword ptr [ESI + 0xb4] */
    {   /* 00445c67 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445c6cu);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445c67u; recomp_jump(c, 0x445c6cu); return;
}
__attribute__((noinline)) void fn_00445c6c(X86 *RECOMP_CTX c) {
    {   /* 00445c6c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445c6d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445c6e RET 0x4 */
}
__attribute__((noinline)) void fn_00445c71(X86 *RECOMP_CTX c) {
    {   /* 00445c71 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c73 PUSH 0xaafaf8 */
        uint32_t v_ = 0xaafaf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c78 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c7d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c7f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c80 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445c85u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445c80u; recomp_jump(c, 0x445c85u); return;
}
__attribute__((noinline)) void fn_00445c85(X86 *RECOMP_CTX c) {
    {   /* 00445c85 ADD ESP,0x14 */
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
    {   /* 00445c88 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0xacu);  /* 00445c89 LEA ECX,dword ptr [ESI + 0xac] */
    {   /* 00445c8f CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445c94u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x445c8fu; recomp_jump(c, 0x445c94u); return;
}
__attribute__((noinline)) void fn_00445c94(X86 *RECOMP_CTX c) {
    {   /* 00445c94 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445c95 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445c96 RET 0x4 */
}
__attribute__((noinline)) void fn_00445c99(X86 *RECOMP_CTX c) {
    {   /* 00445c99 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445c9b PUSH 0xaaf944 */
        uint32_t v_ = 0xaaf944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445ca0 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445ca5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445ca7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445ca8 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x445cadu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x445ca8u; recomp_jump(c, 0x445cadu); return;
}
__attribute__((noinline)) void fn_00445cad(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00445cad MOV EDI,EAX */
    {   /* 00445caf ADD ESP,0x14 */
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
    {   /* 00445cb2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x445cb4u; recomp_jump(c, 0x445881u); return; }  /* 00445cb4 JE 0x445881 */
    c->eip = 0x445cb4u; recomp_jump(c, 0x445cbau); return;
}
__attribute__((noinline)) void fn_00445cba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00445cba MOV ECX,dword ptr [ESI] */
    {   /* 00445cbc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445cbd CALL 0x4aa700 */
        c->r[4] -= 4; wr32(c->r[4], 0x445cc2u);
        recomp_call(c, 0x4aa700u);
    }
    c->eip = 0x445cbdu; recomp_jump(c, 0x445cc2u); return;
}
__attribute__((noinline)) void fn_00445cc2(X86 *RECOMP_CTX c) {
    {   /* 00445cc2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00445cc4 MOV ECX,EDI */
    {   /* 00445cc6 CALL 0x61bb30 */
        c->r[4] -= 4; wr32(c->r[4], 0x445ccbu);
        recomp_call(c, 0x61bb30u);
    }
    c->eip = 0x445cc6u; recomp_jump(c, 0x445ccbu); return;
}
__attribute__((noinline)) void fn_00445ccb(X86 *RECOMP_CTX c) {
    {   /* 00445ccb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00445ccc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00445ccd RET 0x4 */
}
__attribute__((noinline)) void fn_00445d80(X86 *RECOMP_CTX c) {
    {   /* 00445d80 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 00445d81 FLD float ptr [ESP + 0x8] */
    {   /* 00445d85 FISTP dword ptr [ESP] */
        wr32(c->r[4], (uint32_t)fist_i32(c));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 00445d88 FLD float ptr [ESP + 0xc] */
    {   /* 00445d8c FISTP dword ptr [ESP + 0x8] */
        wr32((c->r[4] + 0x8u), (uint32_t)fist_i32(c));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00445d90 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00445d94 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 00445d98 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00445d99 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00445d9d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 00445d9e MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = sar32_f(c, c->r[0], 0xcu);  /* 00445da2 SAR EAX,0xc */
    {   /* 00445da5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = sar32_f(c, c->r[2], 0xcu);  /* 00445da6 SAR EDX,0xc */
    {   /* 00445da9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445daa CALL 0x443c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x445dafu);
        recomp_call(c, 0x443c70u);
    }
    c->eip = 0x445daau; recomp_jump(c, 0x445dafu); return;
}
__attribute__((noinline)) void fn_00445daf(X86 *RECOMP_CTX c) {
    {   /* 00445daf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00445db0 RET 0x10 */
}
__attribute__((noinline)) void fn_00445dc0(X86 *RECOMP_CTX c) {
    {   /* 00445dc0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445dc2 PUSH 0x976aee */
        uint32_t v_ = 0x976aeeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00445dc7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00445dcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00445dce MOV dword ptr FS:[0x0],ESP */
    {   /* 00445dd5 SUB ESP,0x360 */
        uint32_t a_ = c->r[4], b_ = 0x360u;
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
    c->r[0] = rd32(0xad3404u);  /* 00445ddb MOV EAX,dword ptr [0xad3404] */
    {   /* 00445de0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445de1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x364u), (uint32_t)(c->r[0]));  /* 00445de2 MOV dword ptr [ESP + 0x364],EAX */
    c->r[0] = rd32((c->r[4] + 0x378u));  /* 00445de9 MOV EAX,dword ptr [ESP + 0x378] */
    {   /* 00445df0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00445df1 MOV ESI,ECX */
    {   /* 00445df3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x268u);  /* 00445df4 LEA ECX,dword ptr [ESP + 0x268] */
    {   /* 00445dfb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445dfc CALL dword ptr [0x9eb140] */
        uint32_t t_ = rd32(0x9eb140u);
        c->r[4] -= 4; wr32(c->r[4], 0x445e02u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x445dfcu; recomp_jump(c, 0x445e02u); return;
}
__attribute__((noinline)) void fn_00445e02(X86 *RECOMP_CTX c) {
    {   /* 00445e02 ADD ESI,0x8c0 */
        uint32_t a_ = c->r[6], b_ = 0x8c0u;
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
    {   /* 00445e08 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00445e0a CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 00445e0c MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x445e10u; recomp_jump(c, 0x445e64u); return; }  /* 00445e10 JE 0x445e64 */
    c->eip = 0x445e10u; recomp_jump(c, 0x445e12u); return;
}
__attribute__((noinline)) void fn_00445e12(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 00445e12 MOV EDI,dword ptr [ESI] */
    {   /* 00445e14 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x445e16u; recomp_jump(c, 0x445e5du); return; }  /* 00445e16 JE 0x445e5d */
    c->eip = 0x445e16u; recomp_jump(c, 0x445e18u); return;
}
__attribute__((noinline)) void fn_00445e18(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00445e18 MOV ECX,EDI */
    {   /* 00445e1a CALL 0x44c650 */
        c->r[4] -= 4; wr32(c->r[4], 0x445e1fu);
        recomp_call(c, 0x44c650u);
    }
    c->eip = 0x445e1au; recomp_jump(c, 0x445e1fu); return;
}
__attribute__((noinline)) void fn_00445e1f(X86 *RECOMP_CTX c) {
    {   /* 00445e1f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x445e21u; recomp_jump(c, 0x445e51u); return; }  /* 00445e21 JE 0x445e51 */
    c->eip = 0x445e21u; recomp_jump(c, 0x445e23u); return;
}
__attribute__((noinline)) void fn_00445e23(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00445e23 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00445e26 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x445e28u; recomp_jump(c, 0x445e46u); return; }  /* 00445e28 JE 0x445e46 */
    c->eip = 0x445e28u; recomp_jump(c, 0x445e2au); return;
}
__attribute__((noinline)) void fn_00445e2a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00445e2a MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 00445e2d MOV dword ptr [ESI + 0x4],EDX */
    c->r[1] = rd32(c->r[0]);  /* 00445e30 MOV ECX,dword ptr [EAX] */
    {   /* 00445e32 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 00445e33 MOV dword ptr [ESI],ECX */
    {   /* 00445e35 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x445e3au);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x445e35u; recomp_jump(c, 0x445e3au); return;
}
__attribute__((noinline)) void fn_00445e3a(X86 *RECOMP_CTX c) {
    {   /* 00445e3a ADD ESP,0x4 */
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
    c->r[1] = c->r[7];  /* 00445e3d MOV ECX,EDI */
    {   /* 00445e3f CALL 0x44b530 */
        c->r[4] -= 4; wr32(c->r[4], 0x445e44u);
        recomp_call(c, 0x44b530u);
    }
    c->eip = 0x445e3fu; recomp_jump(c, 0x445e44u); return;
}
__attribute__((noinline)) void fn_00445e44(X86 *RECOMP_CTX c) {
    c->eip = 0x445e44u; recomp_jump(c, 0x445e60u); return;  /* 00445e44 JMP 0x445e60 */
}
__attribute__((noinline)) void fn_00445e46(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00445e46 MOV ECX,EDI */
    wr32(c->r[6], (uint32_t)(c->r[3]));  /* 00445e48 MOV dword ptr [ESI],EBX */
    {   /* 00445e4a CALL 0x44b530 */
        c->r[4] -= 4; wr32(c->r[4], 0x445e4fu);
        recomp_call(c, 0x44b530u);
    }
    c->eip = 0x445e4au; recomp_jump(c, 0x445e4fu); return;
}
__attribute__((noinline)) void fn_00445e4f(X86 *RECOMP_CTX c) {
    c->eip = 0x445e4fu; recomp_jump(c, 0x445e60u); return;  /* 00445e4f JMP 0x445e60 */
}
__attribute__((noinline)) void fn_00445e51(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 00445e51 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[1] = c->r[7];  /* 00445e54 MOV ECX,EDI */
    {   /* 00445e56 CALL 0x44b530 */
        c->r[4] -= 4; wr32(c->r[4], 0x445e5bu);
        recomp_call(c, 0x44b530u);
    }
    c->eip = 0x445e56u; recomp_jump(c, 0x445e5bu); return;
}
__attribute__((noinline)) void fn_00445e5b(X86 *RECOMP_CTX c) {
    c->eip = 0x445e5bu; recomp_jump(c, 0x445e60u); return;  /* 00445e5b JMP 0x445e60 */
}
__attribute__((noinline)) void fn_00445e5d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 00445e5d MOV ESI,dword ptr [ESI + 0x4] */
    c->eip = 0x445e5du; recomp_jump(c, 0x445e60u); return;
}
__attribute__((noinline)) void fn_00445e60(X86 *RECOMP_CTX c) {
    {   /* 00445e60 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x445e62u; recomp_jump(c, 0x445e12u); return; }  /* 00445e62 JNE 0x445e12 */
    c->eip = 0x445e62u; recomp_jump(c, 0x445e64u); return;
}
__attribute__((noinline)) void fn_00445e64(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0x9eb13cu);  /* 00445e64 MOV EDI,dword ptr [0x9eb13c] */
    {   /* 00445e6a XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 00445e6c MOV dword ptr [ESP + 0x14],ESI */
    {   /* 00445e70 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x445e70u; recomp_jump(c, 0x445e71u); return;
}
__attribute__((noinline)) void fn_00445e71(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x268u);  /* 00445e71 LEA EDX,dword ptr [ESP + 0x268] */
    {   /* 00445e78 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 00445e79 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 00445e7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445e7e CALL dword ptr [0x9eb140] */
        uint32_t t_ = rd32(0x9eb140u);
        c->r[4] -= 4; wr32(c->r[4], 0x445e84u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x445e7eu; recomp_jump(c, 0x445e84u); return;
}
__attribute__((noinline)) void fn_00445e84(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00445e84 MOV EAX,ESI */
    {   /* 00445e86 SUB EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x445e88u; recomp_jump(c, 0x445e99u); return; }  /* 00445e88 JE 0x445e99 */
    c->eip = 0x445e88u; recomp_jump(c, 0x445e8au); return;
}
__attribute__((noinline)) void fn_00445e8a(X86 *RECOMP_CTX c) {
    {   /* 00445e8a DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x445e8bu; recomp_jump(c, 0x445ea5u); return; }  /* 00445e8b JNE 0x445ea5 */
    c->eip = 0x445e8bu; recomp_jump(c, 0x445e8du); return;
}
__attribute__((noinline)) void fn_00445e8d(X86 *RECOMP_CTX c) {
    {   /* 00445e8d PUSH 0x9f39f8 */
        uint32_t v_ = 0x9f39f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 00445e92 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 00445e96 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x445e97u; recomp_jump(c, 0x445ea3u); return;  /* 00445e97 JMP 0x445ea3 */
}
__attribute__((noinline)) void fn_00445e99(X86 *RECOMP_CTX c) {
    {   /* 00445e99 PUSH 0x9f39f0 */
        uint32_t v_ = 0x9f39f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 00445e9e LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 00445ea2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x445ea2u; recomp_jump(c, 0x445ea3u); return;
}
__attribute__((noinline)) void fn_00445ea3(X86 *RECOMP_CTX c) {
    {   /* 00445ea3 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x445ea5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x445ea3u; recomp_jump(c, 0x445ea5u); return;
}
__attribute__((noinline)) void fn_00445ea5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x128u);  /* 00445ea5 LEA EAX,dword ptr [ESP + 0x128] */
    {   /* 00445eac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 00445ead LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 00445eb1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445eb2 CALL dword ptr [0x9eb12c] */
        uint32_t t_ = rd32(0x9eb12cu);
        c->r[4] -= 4; wr32(c->r[4], 0x445eb8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x445eb2u; recomp_jump(c, 0x445eb8u); return;
}
__attribute__((noinline)) void fn_00445eb8(X86 *RECOMP_CTX c) {
    {   /* 00445eb8 CMP EAX,-0x1 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00445ebb MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x445ebfu; recomp_jump(c, 0x446047u); return; }  /* 00445ebf JE 0x446047 */
    c->eip = 0x445ebfu; recomp_jump(c, 0x445ec5u); return;
}
__attribute__((noinline)) void fn_00445ec5(X86 *RECOMP_CTX c) {
    {   /* 00445ec5 CMP dword ptr [ESP + 0x144],EBX */
        uint32_t ad_ = (c->r[4] + 0x144u);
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
    if (!c->eflags_zf) { c->eip = 0x445eccu; recomp_jump(c, 0x445edbu); return; }  /* 00445ecc JNE 0x445edb */
    c->eip = 0x445eccu; recomp_jump(c, 0x445eceu); return;
}
__attribute__((noinline)) void fn_00445ece(X86 *RECOMP_CTX c) {
    {   /* 00445ece CMP dword ptr [ESP + 0x148],EBX */
        uint32_t ad_ = (c->r[4] + 0x148u);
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
    if (c->eflags_zf) { c->eip = 0x445ed5u; recomp_jump(c, 0x446017u); return; }  /* 00445ed5 JE 0x446017 */
    c->eip = 0x445ed5u; recomp_jump(c, 0x445edbu); return;
}
__attribute__((noinline)) void fn_00445edb(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 00445edb MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 00445edf CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x445ee1u; recomp_jump(c, 0x445f12u); return; }  /* 00445ee1 JE 0x445f12 */
    c->eip = 0x445ee1u; recomp_jump(c, 0x445ee3u); return;
}
__attribute__((noinline)) void fn_00445ee3(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 00445ee3 MOV EDI,dword ptr [ESI] */
    {   /* 00445ee5 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x445ee7u; recomp_jump(c, 0x445f12u); return; }  /* 00445ee7 JE 0x445f12 */
    c->eip = 0x445ee7u; recomp_jump(c, 0x445ee9u); return;
}
__attribute__((noinline)) void fn_00445ee9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[7] + 0x1cu);  /* 00445ee9 LEA EDX,dword ptr [EDI + 0x1c] */
    {   /* 00445eec PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x158u);  /* 00445eed LEA EAX,dword ptr [ESP + 0x158] */
    {   /* 00445ef4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445ef5 CALL 0x960e7f */
        c->r[4] -= 4; wr32(c->r[4], 0x445efau);
        recomp_call(c, 0x960e7fu);
    }
    c->eip = 0x445ef5u; recomp_jump(c, 0x445efau); return;
}
__attribute__((noinline)) void fn_00445efa(X86 *RECOMP_CTX c) {
    {   /* 00445efa ADD ESP,0x8 */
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
    {   /* 00445efd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x445effu; recomp_jump(c, 0x445f0au); return; }  /* 00445eff JE 0x445f0a */
    c->eip = 0x445effu; recomp_jump(c, 0x445f01u); return;
}
__attribute__((noinline)) void fn_00445f01(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 00445f01 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 00445f04 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x445f06u; recomp_jump(c, 0x445ee3u); return; }  /* 00445f06 JNE 0x445ee3 */
    c->eip = 0x445f06u; recomp_jump(c, 0x445f08u); return;
}
__attribute__((noinline)) void fn_00445f08(X86 *RECOMP_CTX c) {
    c->eip = 0x445f08u; recomp_jump(c, 0x445f12u); return;  /* 00445f08 JMP 0x445f12 */
}
__attribute__((noinline)) void fn_00445f0a(X86 *RECOMP_CTX c) {
    {   /* 00445f0a CMP EDI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x445f0cu; recomp_jump(c, 0x446017u); return; }  /* 00445f0c JNE 0x446017 */
    c->eip = 0x445f0cu; recomp_jump(c, 0x445f12u); return;
}
__attribute__((noinline)) void fn_00445f12(X86 *RECOMP_CTX c) {
    {   /* 00445f12 PUSH 0x41c */
        uint32_t v_ = 0x41cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445f17 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x445f1cu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x445f17u; recomp_jump(c, 0x445f1cu); return;
}
__attribute__((noinline)) void fn_00445f1c(X86 *RECOMP_CTX c) {
    {   /* 00445f1c ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00445f1f MOV dword ptr [ESP + 0x20],EAX */
    {   /* 00445f23 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x378u), (uint32_t)(c->r[3]));  /* 00445f25 MOV dword ptr [ESP + 0x378],EBX */
    if (c->eflags_zf) { c->eip = 0x445f2cu; recomp_jump(c, 0x445f4au); return; }  /* 00445f2c JE 0x445f4a */
    c->eip = 0x445f2cu; recomp_jump(c, 0x445f2eu); return;
}
__attribute__((noinline)) void fn_00445f2e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x380u));  /* 00445f2e MOV EDX,dword ptr [ESP + 0x380] */
    {   /* 00445f35 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x158u);  /* 00445f36 LEA ECX,dword ptr [ESP + 0x158] */
    {   /* 00445f3d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445f3e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00445f3f MOV ECX,EAX */
    {   /* 00445f41 CALL 0x44c950 */
        c->r[4] -= 4; wr32(c->r[4], 0x445f46u);
        recomp_call(c, 0x44c950u);
    }
    c->eip = 0x445f41u; recomp_jump(c, 0x445f46u); return;
}
__attribute__((noinline)) void fn_00445f46(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00445f46 MOV EBP,EAX */
    c->eip = 0x445f48u; recomp_jump(c, 0x445f4cu); return;  /* 00445f48 JMP 0x445f4c */
}
__attribute__((noinline)) void fn_00445f4a(X86 *RECOMP_CTX c) {
    {   /* 00445f4a XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x445f4au; recomp_jump(c, 0x445f4cu); return;
}
__attribute__((noinline)) void fn_00445f4c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00445f4c MOV ECX,EBP */
    wr32((c->r[4] + 0x378u), (uint32_t)(0xffffffffu));  /* 00445f4e MOV dword ptr [ESP + 0x378],0xffffffff */
    {   /* 00445f59 CALL 0x44b530 */
        c->r[4] -= 4; wr32(c->r[4], 0x445f5eu);
        recomp_call(c, 0x44b530u);
    }
    c->eip = 0x445f59u; recomp_jump(c, 0x445f5eu); return;
}
__attribute__((noinline)) void fn_00445f5e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 00445f5e MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 00445f62 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00445f64 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x445f66u; recomp_jump(c, 0x44600du); return; }  /* 00445f66 JE 0x44600d */
    c->eip = 0x445f66u; recomp_jump(c, 0x445f6cu); return;
}
__attribute__((noinline)) void fn_00445f6c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00445f6c LEA ESP,dword ptr [ESP] */
    c->eip = 0x445f6cu; recomp_jump(c, 0x445f70u); return;
}
__attribute__((noinline)) void fn_00445f70(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 00445f70 MOV EDI,dword ptr [ESI] */
    {   /* 00445f72 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x445f74u; recomp_jump(c, 0x446009u); return; }  /* 00445f74 JE 0x446009 */
    c->eip = 0x445f74u; recomp_jump(c, 0x445f7au); return;
}
__attribute__((noinline)) void fn_00445f7a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00445f7a MOV ECX,EDI */
    {   /* 00445f7c CALL 0x44a7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x445f81u);
        recomp_call(c, 0x44a7a0u);
    }
    c->eip = 0x445f7cu; recomp_jump(c, 0x445f81u); return;
}
__attribute__((noinline)) void fn_00445f81(X86 *RECOMP_CTX c) {
    {   /* 00445f81 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x445f83u; recomp_jump(c, 0x445f90u); return; }  /* 00445f83 JE 0x445f90 */
    c->eip = 0x445f83u; recomp_jump(c, 0x445f85u); return;
}
__attribute__((noinline)) void fn_00445f85(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00445f85 MOV ECX,EBP */
    {   /* 00445f87 CALL 0x44a7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x445f8cu);
        recomp_call(c, 0x44a7a0u);
    }
    c->eip = 0x445f87u; recomp_jump(c, 0x445f8cu); return;
}
__attribute__((noinline)) void fn_00445f8c(X86 *RECOMP_CTX c) {
    {   /* 00445f8c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x445f8eu; recomp_jump(c, 0x445fa6u); return; }  /* 00445f8e JNE 0x445fa6 */
    c->eip = 0x445f8eu; recomp_jump(c, 0x445f90u); return;
}
__attribute__((noinline)) void fn_00445f90(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00445f90 MOV ECX,EDI */
    {   /* 00445f92 CALL 0x44a7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x445f97u);
        recomp_call(c, 0x44a7a0u);
    }
    c->eip = 0x445f92u; recomp_jump(c, 0x445f97u); return;
}
__attribute__((noinline)) void fn_00445f97(X86 *RECOMP_CTX c) {
    {   /* 00445f97 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x445f99u; recomp_jump(c, 0x445ff1u); return; }  /* 00445f99 JNE 0x445ff1 */
    c->eip = 0x445f99u; recomp_jump(c, 0x445f9bu); return;
}
__attribute__((noinline)) void fn_00445f9b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00445f9b MOV ECX,EBP */
    {   /* 00445f9d CALL 0x44a7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x445fa2u);
        recomp_call(c, 0x44a7a0u);
    }
    c->eip = 0x445f9du; recomp_jump(c, 0x445fa2u); return;
}
__attribute__((noinline)) void fn_00445fa2(X86 *RECOMP_CTX c) {
    {   /* 00445fa2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x445fa4u; recomp_jump(c, 0x445ff1u); return; }  /* 00445fa4 JNE 0x445ff1 */
    c->eip = 0x445fa4u; recomp_jump(c, 0x445fa6u); return;
}
__attribute__((noinline)) void fn_00445fa6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x13cu);  /* 00445fa6 LEA EAX,dword ptr [ESP + 0x13c] */
    {   /* 00445fad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445fae ADD EDI,0x2a4 */
        uint32_t a_ = c->r[7], b_ = 0x2a4u;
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
    {   /* 00445fb4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445fb5 CALL dword ptr [0x9eb128] */
        uint32_t t_ = rd32(0x9eb128u);
        c->r[4] -= 4; wr32(c->r[4], 0x445fbbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x445fb5u; recomp_jump(c, 0x445fbbu); return;
}
__attribute__((noinline)) void fn_00445fbb(X86 *RECOMP_CTX c) {
    {   /* 00445fbb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x445fbdu; recomp_jump(c, 0x445ffcu); return; }  /* 00445fbd JL 0x445ffc */
    c->eip = 0x445fbdu; recomp_jump(c, 0x445fbfu); return;
}
__attribute__((noinline)) void fn_00445fbf(X86 *RECOMP_CTX c) {
    {   /* 00445fbf CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x445fc1u; recomp_jump(c, 0x446017u); return; }  /* 00445fc1 JE 0x446017 */
    c->eip = 0x445fc1u; recomp_jump(c, 0x445fc3u); return;
}
__attribute__((noinline)) void fn_00445fc3(X86 *RECOMP_CTX c) {
    {   /* 00445fc3 CMP dword ptr [ESI],EBX */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x445fc5u; recomp_jump(c, 0x4460c9u); return; }  /* 00445fc5 JE 0x4460c9 */
    c->eip = 0x445fc5u; recomp_jump(c, 0x445fcbu); return;
}
__attribute__((noinline)) void fn_00445fcb(X86 *RECOMP_CTX c) {
    {   /* 00445fcb PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00445fcd CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x445fd2u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x445fcdu; recomp_jump(c, 0x445fd2u); return;
}
__attribute__((noinline)) void fn_00445fd2(X86 *RECOMP_CTX c) {
    {   /* 00445fd2 ADD ESP,0x4 */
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
    {   /* 00445fd5 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x445fd7u; recomp_jump(c, 0x4460beu); return; }  /* 00445fd7 JE 0x4460be */
    c->eip = 0x445fd7u; recomp_jump(c, 0x445fddu); return;
}
__attribute__((noinline)) void fn_00445fdd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 00445fdd MOV ECX,dword ptr [ESI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00445fdf MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 00445fe1 MOV dword ptr [EAX + 0x4],EBX */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 00445fe4 MOV EDX,dword ptr [ESI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00445fe7 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 00445fea MOV dword ptr [ESI + 0x4],EAX */
    wr32(c->r[6], (uint32_t)(c->r[5]));  /* 00445fed MOV dword ptr [ESI],EBP */
    c->eip = 0x445fefu; recomp_jump(c, 0x446017u); return;  /* 00445fef JMP 0x446017 */
}
__attribute__((noinline)) void fn_00445ff1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 00445ff1 MOV ECX,EBP */
    {   /* 00445ff3 CALL 0x44a7a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x445ff8u);
        recomp_call(c, 0x44a7a0u);
    }
    c->eip = 0x445ff3u; recomp_jump(c, 0x445ff8u); return;
}
__attribute__((noinline)) void fn_00445ff8(X86 *RECOMP_CTX c) {
    {   /* 00445ff8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x445ffau; recomp_jump(c, 0x445fbfu); return; }  /* 00445ffa JNE 0x445fbf */
    c->eip = 0x445ffau; recomp_jump(c, 0x445ffcu); return;
}
__attribute__((noinline)) void fn_00445ffc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00445ffc MOV ECX,ESI */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 00445ffe MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 00446001 CMP ESI,EBX */
        uint32_t a_ = c->r[6], b_ = c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x446003u; recomp_jump(c, 0x445f70u); return; }  /* 00446003 JNE 0x445f70 */
    c->eip = 0x446003u; recomp_jump(c, 0x446009u); return;
}
bool unit_004458d1(X86* c, uint32_t va) {
    switch (va) {
    case 0x4458d1: fn_004458d1(c); return true;
    case 0x4458d9: fn_004458d9(c); return true;
    case 0x4458de: fn_004458de(c); return true;
    case 0x4458f2: fn_004458f2(c); return true;
    case 0x445901: fn_00445901(c); return true;
    case 0x445906: fn_00445906(c); return true;
    case 0x44591a: fn_0044591a(c); return true;
    case 0x445926: fn_00445926(c); return true;
    case 0x44592b: fn_0044592b(c); return true;
    case 0x44593f: fn_0044593f(c); return true;
    case 0x44594c: fn_0044594c(c); return true;
    case 0x445952: fn_00445952(c); return true;
    case 0x445959: fn_00445959(c); return true;
    case 0x445969: fn_00445969(c); return true;
    case 0x445971: fn_00445971(c); return true;
    case 0x445979: fn_00445979(c); return true;
    case 0x44597e: fn_0044597e(c); return true;
    case 0x445992: fn_00445992(c); return true;
    case 0x44599e: fn_0044599e(c); return true;
    case 0x4459a3: fn_004459a3(c); return true;
    case 0x4459b7: fn_004459b7(c); return true;
    case 0x4459c3: fn_004459c3(c); return true;
    case 0x4459c8: fn_004459c8(c); return true;
    case 0x4459dc: fn_004459dc(c); return true;
    case 0x4459e8: fn_004459e8(c); return true;
    case 0x4459ed: fn_004459ed(c); return true;
    case 0x445a01: fn_00445a01(c); return true;
    case 0x445a0d: fn_00445a0d(c); return true;
    case 0x445a12: fn_00445a12(c); return true;
    case 0x445a26: fn_00445a26(c); return true;
    case 0x445a32: fn_00445a32(c); return true;
    case 0x445a37: fn_00445a37(c); return true;
    case 0x445a4b: fn_00445a4b(c); return true;
    case 0x445a57: fn_00445a57(c); return true;
    case 0x445a5c: fn_00445a5c(c); return true;
    case 0x445a70: fn_00445a70(c); return true;
    case 0x445a7c: fn_00445a7c(c); return true;
    case 0x445a81: fn_00445a81(c); return true;
    case 0x445a95: fn_00445a95(c); return true;
    case 0x445aa1: fn_00445aa1(c); return true;
    case 0x445aa6: fn_00445aa6(c); return true;
    case 0x445aba: fn_00445aba(c); return true;
    case 0x445ac6: fn_00445ac6(c); return true;
    case 0x445acb: fn_00445acb(c); return true;
    case 0x445adf: fn_00445adf(c); return true;
    case 0x445aee: fn_00445aee(c); return true;
    case 0x445af3: fn_00445af3(c); return true;
    case 0x445b07: fn_00445b07(c); return true;
    case 0x445b13: fn_00445b13(c); return true;
    case 0x445b18: fn_00445b18(c); return true;
    case 0x445b2c: fn_00445b2c(c); return true;
    case 0x445b38: fn_00445b38(c); return true;
    case 0x445b3d: fn_00445b3d(c); return true;
    case 0x445b51: fn_00445b51(c); return true;
    case 0x445b5d: fn_00445b5d(c); return true;
    case 0x445b62: fn_00445b62(c); return true;
    case 0x445b76: fn_00445b76(c); return true;
    case 0x445b82: fn_00445b82(c); return true;
    case 0x445b87: fn_00445b87(c); return true;
    case 0x445b9b: fn_00445b9b(c); return true;
    case 0x445ba7: fn_00445ba7(c); return true;
    case 0x445bac: fn_00445bac(c); return true;
    case 0x445bc0: fn_00445bc0(c); return true;
    case 0x445bcc: fn_00445bcc(c); return true;
    case 0x445bd1: fn_00445bd1(c); return true;
    case 0x445be5: fn_00445be5(c); return true;
    case 0x445bf4: fn_00445bf4(c); return true;
    case 0x445bf9: fn_00445bf9(c); return true;
    case 0x445c0d: fn_00445c0d(c); return true;
    case 0x445c1c: fn_00445c1c(c); return true;
    case 0x445c21: fn_00445c21(c); return true;
    case 0x445c35: fn_00445c35(c); return true;
    case 0x445c44: fn_00445c44(c); return true;
    case 0x445c49: fn_00445c49(c); return true;
    case 0x445c5d: fn_00445c5d(c); return true;
    case 0x445c6c: fn_00445c6c(c); return true;
    case 0x445c71: fn_00445c71(c); return true;
    case 0x445c85: fn_00445c85(c); return true;
    case 0x445c94: fn_00445c94(c); return true;
    case 0x445c99: fn_00445c99(c); return true;
    case 0x445cad: fn_00445cad(c); return true;
    case 0x445cba: fn_00445cba(c); return true;
    case 0x445cc2: fn_00445cc2(c); return true;
    case 0x445ccb: fn_00445ccb(c); return true;
    case 0x445d80: fn_00445d80(c); return true;
    case 0x445daf: fn_00445daf(c); return true;
    case 0x445dc0: fn_00445dc0(c); return true;
    case 0x445e02: fn_00445e02(c); return true;
    case 0x445e12: fn_00445e12(c); return true;
    case 0x445e18: fn_00445e18(c); return true;
    case 0x445e1f: fn_00445e1f(c); return true;
    case 0x445e23: fn_00445e23(c); return true;
    case 0x445e2a: fn_00445e2a(c); return true;
    case 0x445e3a: fn_00445e3a(c); return true;
    case 0x445e44: fn_00445e44(c); return true;
    case 0x445e46: fn_00445e46(c); return true;
    case 0x445e4f: fn_00445e4f(c); return true;
    case 0x445e51: fn_00445e51(c); return true;
    case 0x445e5b: fn_00445e5b(c); return true;
    case 0x445e5d: fn_00445e5d(c); return true;
    case 0x445e60: fn_00445e60(c); return true;
    case 0x445e64: fn_00445e64(c); return true;
    case 0x445e71: fn_00445e71(c); return true;
    case 0x445e84: fn_00445e84(c); return true;
    case 0x445e8a: fn_00445e8a(c); return true;
    case 0x445e8d: fn_00445e8d(c); return true;
    case 0x445e99: fn_00445e99(c); return true;
    case 0x445ea3: fn_00445ea3(c); return true;
    case 0x445ea5: fn_00445ea5(c); return true;
    case 0x445eb8: fn_00445eb8(c); return true;
    case 0x445ec5: fn_00445ec5(c); return true;
    case 0x445ece: fn_00445ece(c); return true;
    case 0x445edb: fn_00445edb(c); return true;
    case 0x445ee3: fn_00445ee3(c); return true;
    case 0x445ee9: fn_00445ee9(c); return true;
    case 0x445efa: fn_00445efa(c); return true;
    case 0x445f01: fn_00445f01(c); return true;
    case 0x445f08: fn_00445f08(c); return true;
    case 0x445f0a: fn_00445f0a(c); return true;
    case 0x445f12: fn_00445f12(c); return true;
    case 0x445f1c: fn_00445f1c(c); return true;
    case 0x445f2e: fn_00445f2e(c); return true;
    case 0x445f46: fn_00445f46(c); return true;
    case 0x445f4a: fn_00445f4a(c); return true;
    case 0x445f4c: fn_00445f4c(c); return true;
    case 0x445f5e: fn_00445f5e(c); return true;
    case 0x445f6c: fn_00445f6c(c); return true;
    case 0x445f70: fn_00445f70(c); return true;
    case 0x445f7a: fn_00445f7a(c); return true;
    case 0x445f81: fn_00445f81(c); return true;
    case 0x445f85: fn_00445f85(c); return true;
    case 0x445f8c: fn_00445f8c(c); return true;
    case 0x445f90: fn_00445f90(c); return true;
    case 0x445f97: fn_00445f97(c); return true;
    case 0x445f9b: fn_00445f9b(c); return true;
    case 0x445fa2: fn_00445fa2(c); return true;
    case 0x445fa6: fn_00445fa6(c); return true;
    case 0x445fbb: fn_00445fbb(c); return true;
    case 0x445fbf: fn_00445fbf(c); return true;
    case 0x445fc3: fn_00445fc3(c); return true;
    case 0x445fcb: fn_00445fcb(c); return true;
    case 0x445fd2: fn_00445fd2(c); return true;
    case 0x445fdd: fn_00445fdd(c); return true;
    case 0x445ff1: fn_00445ff1(c); return true;
    case 0x445ff8: fn_00445ff8(c); return true;
    case 0x445ffc: fn_00445ffc(c); return true;
    default: return false;
    }
}
