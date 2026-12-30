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
__attribute__((noinline)) void fn_005d0001(X86 *RECOMP_CTX c) {
    {   /* 005d0001 FSUB float ptr [0xa28ec0] */
        double v_ = (double)rdf32(0xa28ec0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005d0007 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x7cu));  /* 005d0008 MOV ECX,dword ptr [ESI + 0x7c] */
    {   /* 005d000b FMUL float ptr [0xa2a4fc] */
        double v_ = (double)rdf32(0xa2a4fcu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005d0011 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d0014 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0019 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d001eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d0019u; recomp_jump(c, 0x5d001eu); return;
}
__attribute__((noinline)) void fn_005d001e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x7cu));  /* 005d001e MOV ECX,dword ptr [ESI + 0x7c] */
    {   /* 005d0021 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0023 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0028 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d002du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d0028u; recomp_jump(c, 0x5d002du); return;
}
__attribute__((noinline)) void fn_005d002d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa4u));  /* 005d002d MOV ECX,dword ptr [ESI + 0xa4] */
    {   /* 005d0033 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0038 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d003d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0042u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d003du; recomp_jump(c, 0x5d0042u); return;
}
__attribute__((noinline)) void fn_005d0042(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(0xad92a0u));  /* 005d0042 FILD dword ptr [0xad92a0] */
    {   /* 005d0048 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0xa4u));  /* 005d0049 MOV ECX,dword ptr [ESI + 0xa4] */
    {   /* 005d004f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d0052 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0057 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d005cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d0057u; recomp_jump(c, 0x5d005cu); return;
}
__attribute__((noinline)) void fn_005d005c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xa4u));  /* 005d005c MOV ECX,dword ptr [ESI + 0xa4] */
    {   /* 005d0062 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0064 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0069 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d006eu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d0069u; recomp_jump(c, 0x5d006eu); return;
}
__attribute__((noinline)) void fn_005d006e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xacu));  /* 005d006e MOV ECX,dword ptr [ESI + 0xac] */
    {   /* 005d0074 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0079 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d007e CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0083u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d007eu; recomp_jump(c, 0x5d0083u); return;
}
__attribute__((noinline)) void fn_005d0083(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(0xad9530u));  /* 005d0083 FILD dword ptr [0xad9530] */
    {   /* 005d0089 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0xacu));  /* 005d008a MOV ECX,dword ptr [ESI + 0xac] */
    {   /* 005d0090 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d0093 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0098 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d009du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d0098u; recomp_jump(c, 0x5d009du); return;
}
__attribute__((noinline)) void fn_005d009d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xacu));  /* 005d009d MOV ECX,dword ptr [ESI + 0xac] */
    {   /* 005d00a3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d00a5 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d00aa CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d00afu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d00aau; recomp_jump(c, 0x5d00afu); return;
}
__attribute__((noinline)) void fn_005d00af(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xb4u));  /* 005d00af MOV ECX,dword ptr [ESI + 0xb4] */
    {   /* 005d00b5 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d00ba PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d00bf CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d00c4u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d00bfu; recomp_jump(c, 0x5d00c4u); return;
}
__attribute__((noinline)) void fn_005d00c4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3cdcu));  /* 005d00c4 FLD float ptr [0xae3cdc] */
    {   /* 005d00ca FCOMP float ptr [0xb4f37c] */
        fcom(c, ST(c, 0), (double)rdf32(0xb4f37cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005d00d0 FNSTSW AX */
    {   /* 005d00d2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d00d5u; recomp_jump(c, 0x5d00dfu); return; }  /* 005d00d5 JNE 0x5d00df */
    c->eip = 0x5d00d5u; recomp_jump(c, 0x5d00d7u); return;
}
__attribute__((noinline)) void fn_005d00d7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3cdcu));  /* 005d00d7 FLD float ptr [0xae3cdc] */
    c->eip = 0x5d00ddu; recomp_jump(c, 0x5d00e5u); return;  /* 005d00dd JMP 0x5d00e5 */
}
__attribute__((noinline)) void fn_005d00df(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb4f37cu));  /* 005d00df FLD float ptr [0xb4f37c] */
    c->eip = 0x5d00dfu; recomp_jump(c, 0x5d00e5u); return;
}
__attribute__((noinline)) void fn_005d00e5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c64u));  /* 005d00e5 FLD float ptr [0xae3c64] */
    {   /* 005d00eb FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005d00ed FNSTSW AX */
    fdrop(c);  /* 005d00ef FSTP ST0 */
    {   /* 005d00f1 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x5d00f4u; recomp_jump(c, 0x5d00feu); return; }  /* 005d00f4 JP 0x5d00fe */
    c->eip = 0x5d00f4u; recomp_jump(c, 0x5d00f6u); return;
}
__attribute__((noinline)) void fn_005d00f6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3c64u));  /* 005d00f6 FLD float ptr [0xae3c64] */
    c->eip = 0x5d00fcu; recomp_jump(c, 0x5d011fu); return;  /* 005d00fc JMP 0x5d011f */
}
__attribute__((noinline)) void fn_005d00fe(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3cdcu));  /* 005d00fe FLD float ptr [0xae3cdc] */
    {   /* 005d0104 FCOMP float ptr [0xb4f37c] */
        fcom(c, ST(c, 0), (double)rdf32(0xb4f37cu));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005d010a FNSTSW AX */
    {   /* 005d010c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5d010fu; recomp_jump(c, 0x5d0119u); return; }  /* 005d010f JNE 0x5d0119 */
    c->eip = 0x5d010fu; recomp_jump(c, 0x5d0111u); return;
}
__attribute__((noinline)) void fn_005d0111(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae3cdcu));  /* 005d0111 FLD float ptr [0xae3cdc] */
    c->eip = 0x5d0117u; recomp_jump(c, 0x5d011fu); return;  /* 005d0117 JMP 0x5d011f */
}
__attribute__((noinline)) void fn_005d0119(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xb4f37cu));  /* 005d0119 FLD float ptr [0xb4f37c] */
    c->eip = 0x5d0119u; recomp_jump(c, 0x5d011fu); return;
}
__attribute__((noinline)) void fn_005d011f(X86 *RECOMP_CTX c) {
    {   /* 005d011f FSUB float ptr [0xae3cdc] */
        double v_ = (double)rdf32(0xae3cdcu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005d0125 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32(0xae3c64u));  /* 005d0126 FLD float ptr [0xae3c64] */
    c->r[1] = rd32((c->r[6] + 0xb4u));  /* 005d012c MOV ECX,dword ptr [ESI + 0xb4] */
    {   /* 005d0132 FSUB float ptr [0xae3cdc] */
        double v_ = (double)rdf32(0xae3cdcu);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005d0138 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 005d013a FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005d0140 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d0143 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0148 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d014du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d0148u; recomp_jump(c, 0x5d014du); return;
}
__attribute__((noinline)) void fn_005d014d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xb4u));  /* 005d014d MOV ECX,dword ptr [ESI + 0xb4] */
    {   /* 005d0153 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0155 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d015a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d015fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d015au; recomp_jump(c, 0x5d015fu); return;
}
__attribute__((noinline)) void fn_005d015f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x94u));  /* 005d015f MOV ECX,dword ptr [ESI + 0x94] */
    {   /* 005d0165 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d016a PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d016f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0174u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d016fu; recomp_jump(c, 0x5d0174u); return;
}
__attribute__((noinline)) void fn_005d0174(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xad5544u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ec940u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 005d0180 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x94u));  /* 005d0181 MOV ECX,dword ptr [ESI + 0x94] */
    {   /* 005d0187 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d018a PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d018f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d0194u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d018fu; recomp_jump(c, 0x5d0194u); return;
}
__attribute__((noinline)) void fn_005d0194(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x94u));  /* 005d0194 MOV ECX,dword ptr [ESI + 0x94] */
    {   /* 005d019a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d019c PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d01a1 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d01a6u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d01a1u; recomp_jump(c, 0x5d01a6u); return;
}
__attribute__((noinline)) void fn_005d01a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005d01a6 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005d01a9 PUSH 0xc7c34f80 */
        uint32_t v_ = 0xc7c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d01ae PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d01b3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d01b8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d01b3u; recomp_jump(c, 0x5d01b8u); return;
}
__attribute__((noinline)) void fn_005d01b8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xad9304u));  /* 005d01b8 FLD float ptr [0xad9304] */
    {   /* 005d01be FSUB float ptr [0xae3bf0] */
        double v_ = (double)rdf32(0xae3bf0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005d01c4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32(0xae3c44u));  /* 005d01c5 FLD float ptr [0xae3c44] */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005d01cb MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005d01ce FSUB float ptr [0xae3bf0] */
        double v_ = (double)rdf32(0xae3bf0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 005d01d4 FDIVP ST1 */
        fset(c, 1, fx87(c, fdivz(c, ST(c, 1), ST(c, 0))));
        fdrop(c);
    }
    {   /* 005d01d6 FMUL float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 005d01dc FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005d01df PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d01e4 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d01e9u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d01e4u; recomp_jump(c, 0x5d01e9u); return;
}
__attribute__((noinline)) void fn_005d01e9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005d01e9 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 005d01ec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d01ee PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d01f3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d01f8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x5d01f3u; recomp_jump(c, 0x5d01f8u); return;
}
__attribute__((noinline)) void fn_005d01f8(X86 *RECOMP_CTX c) {
    {   /* 005d01f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d01f9 RET */
}
__attribute__((noinline)) void fn_005d0200(X86 *RECOMP_CTX c) {
    {   /* 005d0200 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0201 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 005d0202 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xfcu));  /* 005d0204 MOV EAX,dword ptr [ESI + 0xfc] */
    {   /* 005d020a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x8u);  /* 005d020b LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 005d020f PUSH 0xa2a504 */
        uint32_t v_ = 0xa2a504u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0214 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0215 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d021au);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5d0215u; recomp_jump(c, 0x5d021au); return;
}
__attribute__((noinline)) void fn_005d021a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xfcu));  /* 005d021a MOV EAX,dword ptr [ESI + 0xfc] */
    {   /* 005d0220 ADD ESP,0xc */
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
    {   /* 005d0223 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[4] + 0x4u);  /* 005d0225 LEA EAX,dword ptr [ESP + 0x4] */
    if (!c->eflags_zf) { c->eip = 0x5d0229u; recomp_jump(c, 0x5d0230u); return; }  /* 005d0229 JNE 0x5d0230 */
    c->eip = 0x5d0229u; recomp_jump(c, 0x5d022bu); return;
}
__attribute__((noinline)) void fn_005d022b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadee40u);  /* 005d022b MOV EAX,dword ptr [0xadee40] */
    c->eip = 0x5d022bu; recomp_jump(c, 0x5d0230u); return;
}
__attribute__((noinline)) void fn_005d0230(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 005d0230 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 005d0233 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0234 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005d0239 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5d023eu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x5d0239u; recomp_jump(c, 0x5d023eu); return;
}
__attribute__((noinline)) void fn_005d023e(X86 *RECOMP_CTX c) {
    {   /* 005d023e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005d023f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005d0240 RET */
}
bool unit_005d0001(X86* c, uint32_t va) {
    switch (va) {
    case 0x5d0001: fn_005d0001(c); return true;
    case 0x5d001e: fn_005d001e(c); return true;
    case 0x5d002d: fn_005d002d(c); return true;
    case 0x5d0042: fn_005d0042(c); return true;
    case 0x5d005c: fn_005d005c(c); return true;
    case 0x5d006e: fn_005d006e(c); return true;
    case 0x5d0083: fn_005d0083(c); return true;
    case 0x5d009d: fn_005d009d(c); return true;
    case 0x5d00af: fn_005d00af(c); return true;
    case 0x5d00c4: fn_005d00c4(c); return true;
    case 0x5d00d7: fn_005d00d7(c); return true;
    case 0x5d00df: fn_005d00df(c); return true;
    case 0x5d00e5: fn_005d00e5(c); return true;
    case 0x5d00f6: fn_005d00f6(c); return true;
    case 0x5d00fe: fn_005d00fe(c); return true;
    case 0x5d0111: fn_005d0111(c); return true;
    case 0x5d0119: fn_005d0119(c); return true;
    case 0x5d011f: fn_005d011f(c); return true;
    case 0x5d014d: fn_005d014d(c); return true;
    case 0x5d015f: fn_005d015f(c); return true;
    case 0x5d0174: fn_005d0174(c); return true;
    case 0x5d0194: fn_005d0194(c); return true;
    case 0x5d01a6: fn_005d01a6(c); return true;
    case 0x5d01b8: fn_005d01b8(c); return true;
    case 0x5d01e9: fn_005d01e9(c); return true;
    case 0x5d01f8: fn_005d01f8(c); return true;
    case 0x5d0200: fn_005d0200(c); return true;
    case 0x5d021a: fn_005d021a(c); return true;
    case 0x5d022b: fn_005d022b(c); return true;
    case 0x5d0230: fn_005d0230(c); return true;
    case 0x5d023e: fn_005d023e(c); return true;
    default: return false;
    }
}
