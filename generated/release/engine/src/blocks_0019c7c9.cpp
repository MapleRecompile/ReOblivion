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
__attribute__((noinline)) void fn_0059c7c9(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0059c7c9 FILD dword ptr [ESP + 0x14] */
    {   /* 0059c7cd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059c7ce MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059c7d1 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059c7d4 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59c7d9u; recomp_jump(c, 0x59c835u); return;  /* 0059c7d9 JMP 0x59c835 */
}
__attribute__((noinline)) void fn_0059c7db(X86 *RECOMP_CTX c) {
    {   /* 0059c7db CMP EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59c7deu; recomp_jump(c, 0x59c7f2u); return; }  /* 0059c7de JNE 0x59c7f2 */
    c->eip = 0x59c7deu; recomp_jump(c, 0x59c7e0u); return;
}
__attribute__((noinline)) void fn_0059c7e0(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0059c7e0 FILD dword ptr [ESP + 0x14] */
    {   /* 0059c7e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059c7e5 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059c7e8 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059c7eb PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59c7f0u; recomp_jump(c, 0x59c835u); return;  /* 0059c7f0 JMP 0x59c835 */
}
__attribute__((noinline)) void fn_0059c7f2(X86 *RECOMP_CTX c) {
    {   /* 0059c7f2 CMP EDI,0x9 */
        uint32_t a_ = c->r[7], b_ = 0x9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59c7f5u; recomp_jump(c, 0x59c809u); return; }  /* 0059c7f5 JNE 0x59c809 */
    c->eip = 0x59c7f5u; recomp_jump(c, 0x59c7f7u); return;
}
__attribute__((noinline)) void fn_0059c7f7(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0059c7f7 FILD dword ptr [ESP + 0x14] */
    {   /* 0059c7fb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059c7fc MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059c7ff FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059c802 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59c807u; recomp_jump(c, 0x59c835u); return;  /* 0059c807 JMP 0x59c835 */
}
__attribute__((noinline)) void fn_0059c809(X86 *RECOMP_CTX c) {
    {   /* 0059c809 CMP EDI,0xa */
        uint32_t a_ = c->r[7], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59c80cu; recomp_jump(c, 0x59c820u); return; }  /* 0059c80c JNE 0x59c820 */
    c->eip = 0x59c80cu; recomp_jump(c, 0x59c80eu); return;
}
__attribute__((noinline)) void fn_0059c80e(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0059c80e FILD dword ptr [ESP + 0x14] */
    {   /* 0059c812 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059c813 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059c816 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059c819 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59c81eu; recomp_jump(c, 0x59c835u); return;  /* 0059c81e JMP 0x59c835 */
}
__attribute__((noinline)) void fn_0059c820(X86 *RECOMP_CTX c) {
    {   /* 0059c820 CMP EDI,0xb */
        uint32_t a_ = c->r[7], b_ = 0xbu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59c823u; recomp_jump(c, 0x59c83fu); return; }  /* 0059c823 JNE 0x59c83f */
    c->eip = 0x59c823u; recomp_jump(c, 0x59c825u); return;
}
__attribute__((noinline)) void fn_0059c825(X86 *RECOMP_CTX c) {
    {   /* 0059c825 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059c826 MOV ECX,dword ptr [ESI + 0x38] */
    c->eip = 0x59c826u; recomp_jump(c, 0x59c829u); return;
}
__attribute__((noinline)) void fn_0059c829(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0059c829 FILD dword ptr [ESP + 0x18] */
    {   /* 0059c82d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059c830 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59c830u; recomp_jump(c, 0x59c835u); return;
}
__attribute__((noinline)) void fn_0059c835(X86 *RECOMP_CTX c) {
    {   /* 0059c835 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c83au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59c835u; recomp_jump(c, 0x59c83au); return;
}
__attribute__((noinline)) void fn_0059c83a(X86 *RECOMP_CTX c) {
    {   /* 0059c83a INC EBP */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0059c83b MOV dword ptr [ESP + 0x14],EBP */
    c->eip = 0x59c83bu; recomp_jump(c, 0x59c83fu); return;
}
__attribute__((noinline)) void fn_0059c83f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 0059c83f MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 0059c843 TEST dword ptr [ESP + 0x28],EDX */
        uint32_t r_ = (rd32((c->r[4] + 0x28u)) & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 0059c847 MOV dword ptr [ESP + 0x20],EDI */
    c->r[1] = c->r[3];  /* 0059c84b MOV ECX,EBX */
    if (c->eflags_zf) { c->eip = 0x59c84du; recomp_jump(c, 0x59c8dcu); return; }  /* 0059c84d JE 0x59c8dc */
    c->eip = 0x59c84du; recomp_jump(c, 0x59c853u); return;
}
__attribute__((noinline)) void fn_0059c853(X86 *RECOMP_CTX c) {
    {   /* 0059c853 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c858 PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c85d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c862u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59c85du; recomp_jump(c, 0x59c862u); return;
}
__attribute__((noinline)) void fn_0059c862(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0059c862 FILD dword ptr [ESP + 0x14] */
    {   /* 0059c866 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0059c867 MOV ECX,EBX */
    {   /* 0059c869 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059c86c PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c871 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c876u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59c871u; recomp_jump(c, 0x59c876u); return;
}
__attribute__((noinline)) void fn_0059c876(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0059c876 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0059c87a INC EBP */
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
    {   /* 0059c87b CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 0059c87d MOV dword ptr [ESP + 0x14],EBP */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59c881u; recomp_jump(c, 0x59c909u); return; }  /* 0059c881 JLE 0x59c909 */
    c->eip = 0x59c881u; recomp_jump(c, 0x59c887u); return;
}
__attribute__((noinline)) void fn_0059c887(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 0059c887 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 0059c88b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59c88du; recomp_jump(c, 0x59c909u); return; }  /* 0059c88d JNE 0x59c909 */
    c->eip = 0x59c88du; recomp_jump(c, 0x59c88fu); return;
}
__attribute__((noinline)) void fn_0059c88f(X86 *RECOMP_CTX c) {
    {   /* 0059c88f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c891 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c893 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c898u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59c893u; recomp_jump(c, 0x59c898u); return;
}
__attribute__((noinline)) void fn_0059c898(X86 *RECOMP_CTX c) {
    {   /* 0059c898 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c89a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c89c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c8a1u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59c89cu; recomp_jump(c, 0x59c8a1u); return;
}
__attribute__((noinline)) void fn_0059c8a1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x8cu));  /* 0059c8a1 MOV EDX,dword ptr [EAX + 0x8c] */
    {   /* 0059c8a7 ADD EAX,0x8c */
        uint32_t a_ = c->r[0], b_ = 0x8cu;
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
    {   /* 0059c8ac INC EDX */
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
    wr32(c->r[0], (uint32_t)(c->r[2]));  /* 0059c8ad MOV dword ptr [EAX],EDX */
    c->r[0] = c->r[2];  /* 0059c8af MOV EAX,EDX */
    {   /* 0059c8b1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 0059c8b3 MOV dword ptr [ESP + 0x38],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x38u)));  /* 0059c8b7 FILD dword ptr [ESP + 0x38] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59c8bbu; recomp_jump(c, 0x59c8c3u); return; }  /* 0059c8bb JGE 0x59c8c3 */
    c->eip = 0x59c8bbu; recomp_jump(c, 0x59c8bdu); return;
}
__attribute__((noinline)) void fn_0059c8bd(X86 *RECOMP_CTX c) {
    {   /* 0059c8bd FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x59c8bdu; recomp_jump(c, 0x59c8c3u); return;
}
__attribute__((noinline)) void fn_0059c8c3(X86 *RECOMP_CTX c) {
    {   /* 0059c8c3 ADD ESP,0xc */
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
    {   /* 0059c8c6 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059c8c9 PUSH 0xff0 */
        uint32_t v_ = 0xff0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0059c8ce MOV ECX,EBX */
    {   /* 0059c8d0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c8d5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59c8d0u; recomp_jump(c, 0x59c8d5u); return;
}
__attribute__((noinline)) void fn_0059c8d5(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 0059c8d5 MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x59c8dau; recomp_jump(c, 0x59c909u); return;  /* 0059c8da JMP 0x59c909 */
}
__attribute__((noinline)) void fn_0059c8dc(X86 *RECOMP_CTX c) {
    {   /* 0059c8dc PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c8e1 PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c8e6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c8ebu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59c8e6u; recomp_jump(c, 0x59c8ebu); return;
}
__attribute__((noinline)) void fn_0059c8eb(X86 *RECOMP_CTX c) {
    {   /* 0059c8eb CMP EDI,dword ptr [ESP + 0x34] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x34u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[3];  /* 0059c8ef MOV ECX,EBX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59c8f1u; recomp_jump(c, 0x59c8fau); return; }  /* 0059c8f1 JLE 0x59c8fa */
    c->eip = 0x59c8f1u; recomp_jump(c, 0x59c8f3u); return;
}
__attribute__((noinline)) void fn_0059c8f3(X86 *RECOMP_CTX c) {
    {   /* 0059c8f3 PUSH 0x47c34f80 */
        uint32_t v_ = 0x47c34f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59c8f8u; recomp_jump(c, 0x59c8ffu); return;  /* 0059c8f8 JMP 0x59c8ff */
}
__attribute__((noinline)) void fn_0059c8fa(X86 *RECOMP_CTX c) {
    {   /* 0059c8fa PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59c8fau; recomp_jump(c, 0x59c8ffu); return;
}
__attribute__((noinline)) void fn_0059c8ff(X86 *RECOMP_CTX c) {
    {   /* 0059c8ff PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c904 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c909u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59c904u; recomp_jump(c, 0x59c909u); return;
}
__attribute__((noinline)) void fn_0059c909(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0059c909 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0059c90d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59c90fu; recomp_jump(c, 0x59c5feu); return; }  /* 0059c90f JNE 0x59c5fe */
    c->eip = 0x59c90fu; recomp_jump(c, 0x59c915u); return;
}
__attribute__((noinline)) void fn_0059c915(X86 *RECOMP_CTX c) {
    {   /* 0059c915 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x59c915u; recomp_jump(c, 0x59c916u); return;
}
__attribute__((noinline)) void fn_0059c916(X86 *RECOMP_CTX c) {
    {   /* 0059c916 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[5] + 0xffffffffu);  /* 0059c918 LEA EDI,dword ptr [EBP + -0x1] */
    {   /* 0059c91b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_sf != c->eflags_of) ? 1u : 0u) & 0xffu);  /* 0059c91d SETL AL */
    {   /* 0059c920 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0059c921 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 0059c924 DEC EAX */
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
    {   /* 0059c925 AND EAX,EDI */
        uint32_t r_ = (c->r[0] & c->r[7]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0059c927 MOV dword ptr [ESP + 0x34],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x34u)));  /* 0059c92b FILD dword ptr [ESP + 0x34] */
    {   /* 0059c92f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059c932 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c937 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c93cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59c937u; recomp_jump(c, 0x59c93cu); return;
}
__attribute__((noinline)) void fn_0059c93c(X86 *RECOMP_CTX c) {
    {   /* 0059c93c XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059c93e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_sf != c->eflags_of) ? 1u : 0u) & 0xffu);  /* 0059c940 SETL CL */
    {   /* 0059c943 DEC ECX */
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
    {   /* 0059c944 AND ECX,EDI */
        uint32_t r_ = (c->r[1] & c->r[7]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[1]));  /* 0059c946 MOV dword ptr [ESP + 0x30],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0059c94a FILD dword ptr [ESP + 0x30] */
    {   /* 0059c94e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059c94f MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059c952 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059c955 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c95a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c95fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59c95au; recomp_jump(c, 0x59c95fu); return;
}
__attribute__((noinline)) void fn_0059c95f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059c95f MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059c962 PUSH 0xfbf */
        uint32_t v_ = 0xfbfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c967 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c96cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59c967u; recomp_jump(c, 0x59c96cu); return;
}
__attribute__((noinline)) void fn_0059c96c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059c96c FLD float ptr [0x9fb130] */
    {   /* 0059c972 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059c974 FNSTSW AX */
    {   /* 0059c976 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59c979u; recomp_jump(c, 0x59c99au); return; }  /* 0059c979 JP 0x59c99a */
    c->eip = 0x59c979u; recomp_jump(c, 0x59c97bu); return;
}
__attribute__((noinline)) void fn_0059c97b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0059c97b MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0059c97e PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059c983 MOV ECX,EDI */
    {   /* 0059c985 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c98au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59c985u; recomp_jump(c, 0x59c98au); return;
}
__attribute__((noinline)) void fn_0059c98a(X86 *RECOMP_CTX c) {
    {   /* 0059c98a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c98b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059c98e PUSH 0xfbf */
        uint32_t v_ = 0xfbfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059c993 MOV ECX,EDI */
    {   /* 0059c995 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c99au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59c995u; recomp_jump(c, 0x59c99au); return;
}
__attribute__((noinline)) void fn_0059c99a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059c99a MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059c99d PUSH 0xfbe */
        uint32_t v_ = 0xfbeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c9a2 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c9a7u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59c9a2u; recomp_jump(c, 0x59c9a7u); return;
}
__attribute__((noinline)) void fn_0059c9a7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059c9a7 FLD float ptr [0x9fb130] */
    {   /* 0059c9ad FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059c9af FNSTSW AX */
    {   /* 0059c9b1 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59c9b4u; recomp_jump(c, 0x59c9d5u); return; }  /* 0059c9b4 JP 0x59c9d5 */
    c->eip = 0x59c9b4u; recomp_jump(c, 0x59c9b6u); return;
}
__attribute__((noinline)) void fn_0059c9b6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0059c9b6 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0059c9b9 PUSH 0xfbf */
        uint32_t v_ = 0xfbfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059c9be MOV ECX,EDI */
    {   /* 0059c9c0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c9c5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59c9c0u; recomp_jump(c, 0x59c9c5u); return;
}
__attribute__((noinline)) void fn_0059c9c5(X86 *RECOMP_CTX c) {
    {   /* 0059c9c5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c9c6 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059c9c9 PUSH 0xfbe */
        uint32_t v_ = 0xfbeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059c9ce MOV ECX,EDI */
    {   /* 0059c9d0 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c9d5u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59c9d0u; recomp_jump(c, 0x59c9d5u); return;
}
__attribute__((noinline)) void fn_0059c9d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059c9d5 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059c9d8 PUSH 0xfbd */
        uint32_t v_ = 0xfbdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059c9dd CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59c9e2u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59c9ddu; recomp_jump(c, 0x59c9e2u); return;
}
__attribute__((noinline)) void fn_0059c9e2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059c9e2 FLD float ptr [0x9fb130] */
    {   /* 0059c9e8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059c9ea FNSTSW AX */
    {   /* 0059c9ec TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59c9efu; recomp_jump(c, 0x59ca10u); return; }  /* 0059c9ef JP 0x59ca10 */
    c->eip = 0x59c9efu; recomp_jump(c, 0x59c9f1u); return;
}
__attribute__((noinline)) void fn_0059c9f1(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0059c9f1 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0059c9f4 PUSH 0xfbe */
        uint32_t v_ = 0xfbeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059c9f9 MOV ECX,EDI */
    {   /* 0059c9fb CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ca00u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59c9fbu; recomp_jump(c, 0x59ca00u); return;
}
__attribute__((noinline)) void fn_0059ca00(X86 *RECOMP_CTX c) {
    {   /* 0059ca00 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ca01 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059ca04 PUSH 0xfbd */
        uint32_t v_ = 0xfbdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059ca09 MOV ECX,EDI */
    {   /* 0059ca0b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ca10u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ca0bu; recomp_jump(c, 0x59ca10u); return;
}
__attribute__((noinline)) void fn_0059ca10(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059ca10 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059ca13 PUSH 0xfbc */
        uint32_t v_ = 0xfbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ca18 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ca1du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59ca18u; recomp_jump(c, 0x59ca1du); return;
}
__attribute__((noinline)) void fn_0059ca1d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059ca1d FLD float ptr [0x9fb130] */
    {   /* 0059ca23 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059ca25 FNSTSW AX */
    {   /* 0059ca27 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59ca2au; recomp_jump(c, 0x59ca4bu); return; }  /* 0059ca2a JP 0x59ca4b */
    c->eip = 0x59ca2au; recomp_jump(c, 0x59ca2cu); return;
}
__attribute__((noinline)) void fn_0059ca2c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0059ca2c MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0059ca2f PUSH 0xfbd */
        uint32_t v_ = 0xfbdu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059ca34 MOV ECX,EDI */
    {   /* 0059ca36 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ca3bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59ca36u; recomp_jump(c, 0x59ca3bu); return;
}
__attribute__((noinline)) void fn_0059ca3b(X86 *RECOMP_CTX c) {
    {   /* 0059ca3b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ca3c FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059ca3f PUSH 0xfbc */
        uint32_t v_ = 0xfbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059ca44 MOV ECX,EDI */
    {   /* 0059ca46 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ca4bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ca46u; recomp_jump(c, 0x59ca4bu); return;
}
__attribute__((noinline)) void fn_0059ca4b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059ca4b MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059ca4e PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ca53 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ca58u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59ca53u; recomp_jump(c, 0x59ca58u); return;
}
__attribute__((noinline)) void fn_0059ca58(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059ca58 FLD float ptr [0x9fb130] */
    {   /* 0059ca5e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059ca60 FNSTSW AX */
    {   /* 0059ca62 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59ca65u; recomp_jump(c, 0x59ca86u); return; }  /* 0059ca65 JP 0x59ca86 */
    c->eip = 0x59ca65u; recomp_jump(c, 0x59ca67u); return;
}
__attribute__((noinline)) void fn_0059ca67(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0059ca67 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0059ca6a PUSH 0xfbc */
        uint32_t v_ = 0xfbcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059ca6f MOV ECX,EDI */
    {   /* 0059ca71 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ca76u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59ca71u; recomp_jump(c, 0x59ca76u); return;
}
__attribute__((noinline)) void fn_0059ca76(X86 *RECOMP_CTX c) {
    {   /* 0059ca76 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ca77 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059ca7a PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059ca7f MOV ECX,EDI */
    {   /* 0059ca81 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ca86u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ca81u; recomp_jump(c, 0x59ca86u); return;
}
__attribute__((noinline)) void fn_0059ca86(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059ca86 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059ca89 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ca8e CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ca93u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59ca8eu; recomp_jump(c, 0x59ca93u); return;
}
__attribute__((noinline)) void fn_0059ca93(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059ca93 FLD float ptr [0x9fb130] */
    {   /* 0059ca99 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059ca9b FNSTSW AX */
    {   /* 0059ca9d TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59caa0u; recomp_jump(c, 0x59cac1u); return; }  /* 0059caa0 JP 0x59cac1 */
    c->eip = 0x59caa0u; recomp_jump(c, 0x59caa2u); return;
}
__attribute__((noinline)) void fn_0059caa2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0059caa2 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0059caa5 PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059caaa MOV ECX,EDI */
    {   /* 0059caac CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cab1u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59caacu; recomp_jump(c, 0x59cab1u); return;
}
__attribute__((noinline)) void fn_0059cab1(X86 *RECOMP_CTX c) {
    {   /* 0059cab1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cab2 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059cab5 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059caba MOV ECX,EDI */
    {   /* 0059cabc CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cac1u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59cabcu; recomp_jump(c, 0x59cac1u); return;
}
__attribute__((noinline)) void fn_0059cac1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059cac1 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059cac4 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cac9 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59caceu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cac9u; recomp_jump(c, 0x59caceu); return;
}
__attribute__((noinline)) void fn_0059cace(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059cace FLD float ptr [0x9fb130] */
    {   /* 0059cad4 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059cad6 FNSTSW AX */
    {   /* 0059cad8 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59cadbu; recomp_jump(c, 0x59cafcu); return; }  /* 0059cadb JP 0x59cafc */
    c->eip = 0x59cadbu; recomp_jump(c, 0x59caddu); return;
}
__attribute__((noinline)) void fn_0059cadd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0059cadd MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0059cae0 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059cae5 MOV ECX,EDI */
    {   /* 0059cae7 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59caecu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cae7u; recomp_jump(c, 0x59caecu); return;
}
__attribute__((noinline)) void fn_0059caec(X86 *RECOMP_CTX c) {
    {   /* 0059caec PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059caed FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059caf0 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059caf5 MOV ECX,EDI */
    {   /* 0059caf7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cafcu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59caf7u; recomp_jump(c, 0x59cafcu); return;
}
__attribute__((noinline)) void fn_0059cafc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059cafc MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059caff PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cb04 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cb09u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cb04u; recomp_jump(c, 0x59cb09u); return;
}
__attribute__((noinline)) void fn_0059cb09(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059cb09 FLD float ptr [0x9fb130] */
    {   /* 0059cb0f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059cb11 FNSTSW AX */
    {   /* 0059cb13 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59cb16u; recomp_jump(c, 0x59cb37u); return; }  /* 0059cb16 JP 0x59cb37 */
    c->eip = 0x59cb16u; recomp_jump(c, 0x59cb18u); return;
}
__attribute__((noinline)) void fn_0059cb18(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0059cb18 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0059cb1b PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059cb20 MOV ECX,EDI */
    {   /* 0059cb22 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cb27u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cb22u; recomp_jump(c, 0x59cb27u); return;
}
__attribute__((noinline)) void fn_0059cb27(X86 *RECOMP_CTX c) {
    {   /* 0059cb27 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cb28 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059cb2b PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059cb30 MOV ECX,EDI */
    {   /* 0059cb32 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cb37u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59cb32u; recomp_jump(c, 0x59cb37u); return;
}
__attribute__((noinline)) void fn_0059cb37(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059cb37 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059cb3a PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cb3f CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cb44u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cb3fu; recomp_jump(c, 0x59cb44u); return;
}
__attribute__((noinline)) void fn_0059cb44(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059cb44 FLD float ptr [0x9fb130] */
    {   /* 0059cb4a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059cb4c FNSTSW AX */
    {   /* 0059cb4e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59cb51u; recomp_jump(c, 0x59cb72u); return; }  /* 0059cb51 JP 0x59cb72 */
    c->eip = 0x59cb51u; recomp_jump(c, 0x59cb53u); return;
}
__attribute__((noinline)) void fn_0059cb53(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0059cb53 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0059cb56 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059cb5b MOV ECX,EDI */
    {   /* 0059cb5d CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cb62u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cb5du; recomp_jump(c, 0x59cb62u); return;
}
__attribute__((noinline)) void fn_0059cb62(X86 *RECOMP_CTX c) {
    {   /* 0059cb62 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cb63 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059cb66 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059cb6b MOV ECX,EDI */
    {   /* 0059cb6d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cb72u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59cb6du; recomp_jump(c, 0x59cb72u); return;
}
__attribute__((noinline)) void fn_0059cb72(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059cb72 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059cb75 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cb7a CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cb7fu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cb7au; recomp_jump(c, 0x59cb7fu); return;
}
__attribute__((noinline)) void fn_0059cb7f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059cb7f FLD float ptr [0x9fb130] */
    {   /* 0059cb85 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059cb87 FNSTSW AX */
    {   /* 0059cb89 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59cb8cu; recomp_jump(c, 0x59cbacu); return; }  /* 0059cb8c JP 0x59cbac */
    c->eip = 0x59cb8cu; recomp_jump(c, 0x59cb8eu); return;
}
__attribute__((noinline)) void fn_0059cb8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059cb8e MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059cb91 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cb96 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cb9bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cb96u; recomp_jump(c, 0x59cb9bu); return;
}
__attribute__((noinline)) void fn_0059cb9b(X86 *RECOMP_CTX c) {
    {   /* 0059cb9b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059cb9c MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059cb9f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059cba2 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cba7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cbacu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59cba7u; recomp_jump(c, 0x59cbacu); return;
}
__attribute__((noinline)) void fn_0059cbac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059cbac MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059cbaf PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cbb4 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cbb9u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cbb4u; recomp_jump(c, 0x59cbb9u); return;
}
__attribute__((noinline)) void fn_0059cbb9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059cbb9 FLD float ptr [0x9fb130] */
    {   /* 0059cbbf FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059cbc1 FNSTSW AX */
    {   /* 0059cbc3 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59cbc6u; recomp_jump(c, 0x59cbe6u); return; }  /* 0059cbc6 JP 0x59cbe6 */
    c->eip = 0x59cbc6u; recomp_jump(c, 0x59cbc8u); return;
}
__attribute__((noinline)) void fn_0059cbc8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059cbc8 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059cbcb PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cbd0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cbd5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cbd0u; recomp_jump(c, 0x59cbd5u); return;
}
__attribute__((noinline)) void fn_0059cbd5(X86 *RECOMP_CTX c) {
    {   /* 0059cbd5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059cbd6 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059cbd9 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059cbdc PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cbe1 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cbe6u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59cbe1u; recomp_jump(c, 0x59cbe6u); return;
}
__attribute__((noinline)) void fn_0059cbe6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059cbe6 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059cbe9 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cbee CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cbf3u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cbeeu; recomp_jump(c, 0x59cbf3u); return;
}
__attribute__((noinline)) void fn_0059cbf3(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059cbf3 FLD float ptr [0x9fb130] */
    {   /* 0059cbf9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059cbfb FNSTSW AX */
    {   /* 0059cbfd TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59cc00u; recomp_jump(c, 0x59cc20u); return; }  /* 0059cc00 JP 0x59cc20 */
    c->eip = 0x59cc00u; recomp_jump(c, 0x59cc02u); return;
}
__attribute__((noinline)) void fn_0059cc02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059cc02 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059cc05 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cc0a CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cc0fu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cc0au; recomp_jump(c, 0x59cc0fu); return;
}
__attribute__((noinline)) void fn_0059cc0f(X86 *RECOMP_CTX c) {
    {   /* 0059cc0f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059cc10 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059cc13 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059cc16 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cc1b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cc20u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59cc1bu; recomp_jump(c, 0x59cc20u); return;
}
__attribute__((noinline)) void fn_0059cc20(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059cc20 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059cc23 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cc28 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cc2du);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cc28u; recomp_jump(c, 0x59cc2du); return;
}
__attribute__((noinline)) void fn_0059cc2d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9fb130u));  /* 0059cc2d FLD float ptr [0x9fb130] */
    {   /* 0059cc33 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059cc35 FNSTSW AX */
    {   /* 0059cc37 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59cc3au; recomp_jump(c, 0x59cc5au); return; }  /* 0059cc3a JP 0x59cc5a */
    c->eip = 0x59cc3au; recomp_jump(c, 0x59cc3cu); return;
}
__attribute__((noinline)) void fn_0059cc3c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059cc3c MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059cc3f PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cc44 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cc49u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cc44u; recomp_jump(c, 0x59cc49u); return;
}
__attribute__((noinline)) void fn_0059cc49(X86 *RECOMP_CTX c) {
    {   /* 0059cc49 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059cc4a MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 0059cc4d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059cc50 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cc55 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cc5au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59cc55u; recomp_jump(c, 0x59cc5au); return;
}
__attribute__((noinline)) void fn_0059cc5a(X86 *RECOMP_CTX c) {
    {   /* 0059cc5a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059cc5b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059cc5c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059cc5d ADD ESP,0x20 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0059cc60 RET 0x4 */
}
__attribute__((noinline)) void fn_0059cc70(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x4u)));  /* 0059cc70 FILD dword ptr [ESP + 0x4] */
    {   /* 0059cc74 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cc75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0059cc76 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059cc78 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059cc7b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059cc7e PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cc83 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cc88u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59cc83u; recomp_jump(c, 0x59cc88u); return;
}
__attribute__((noinline)) void fn_0059cc88(X86 *RECOMP_CTX c) {
    {   /* 0059cc88 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cc8a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cc8c CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cc91u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59cc8cu; recomp_jump(c, 0x59cc91u); return;
}
__attribute__((noinline)) void fn_0059cc91(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0059cc91 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0059cc95 ADD ESP,0x8 */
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
    {   /* 0059cc98 CMP ECX,0x1 */
        uint32_t a_ = c->r[1], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[0] + 0xbu), (uint8_t)((uint8_t)c->r[1]));  /* 0059cc9b MOV byte ptr [EAX + 0xb],CL */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59cc9eu; recomp_jump(c, 0x59ccafu); return; }  /* 0059cc9e JLE 0x59ccaf */
    c->eip = 0x59cc9eu; recomp_jump(c, 0x59cca0u); return;
}
__attribute__((noinline)) void fn_0059cca0(X86 *RECOMP_CTX c) {
    {   /* 0059cca0 ADD ECX,-0x2 */
        uint32_t a_ = c->r[1], b_ = 0xfffffffeu;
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
    c->r[0] = 0x1u;  /* 0059cca3 MOV EAX,0x1 */
    c->r[0] = shl32_f(c, c->r[0], (uint32_t)(uint8_t)c->r[1]);  /* 0059cca8 SHL EAX,CL */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 0059ccaa MOV dword ptr [ESI + 0x40],EAX */
    c->eip = 0x59ccadu; recomp_jump(c, 0x59ccb6u); return;  /* 0059ccad JMP 0x59ccb6 */
}
__attribute__((noinline)) void fn_0059ccaf(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x40u), (uint32_t)(0x1fu));  /* 0059ccaf MOV dword ptr [ESI + 0x40],0x1f */
    c->eip = 0x59ccafu; recomp_jump(c, 0x59ccb6u); return;
}
__attribute__((noinline)) void fn_0059ccb6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0059ccb6 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 0059ccb9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ccba MOV ECX,ESI */
    {   /* 0059ccbc CALL 0x59c4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ccc1u);
        recomp_call(c, 0x59c4e0u);
    }
    c->eip = 0x59ccbcu; recomp_jump(c, 0x59ccc1u); return;
}
__attribute__((noinline)) void fn_0059ccc1(X86 *RECOMP_CTX c) {
    {   /* 0059ccc1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ccc3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ccc5 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cccau);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59ccc5u; recomp_jump(c, 0x59cccau); return;
}
__attribute__((noinline)) void fn_0059ccca(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0xb9u))) & 0xffu);  /* 0059ccca MOV CL,byte ptr [EAX + 0xb9] */
    {   /* 0059ccd0 ADD ESP,0x8 */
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
    {   /* 0059ccd3 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59ccd5u; recomp_jump(c, 0x59ccf8u); return; }  /* 0059ccd5 JE 0x59ccf8 */
    c->eip = 0x59ccd5u; recomp_jump(c, 0x59ccd7u); return;
}
__attribute__((noinline)) void fn_0059ccd7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 0059ccd7 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 0059ccda PUSH 0xcb18967f */
        uint32_t v_ = 0xcb18967fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ccdf PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cce4 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cce9u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59cce4u; recomp_jump(c, 0x59cce9u); return;
}
__attribute__((noinline)) void fn_0059cce9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 0059cce9 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 0059ccec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ccee PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ccf3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ccf8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ccf3u; recomp_jump(c, 0x59ccf8u); return;
}
__attribute__((noinline)) void fn_0059ccf8(X86 *RECOMP_CTX c) {
    {   /* 0059ccf8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ccfa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ccfc CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cd01u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59ccfcu; recomp_jump(c, 0x59cd01u); return;
}
__attribute__((noinline)) void fn_0059cd01(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x88u));  /* 0059cd01 MOV ECX,dword ptr [EAX + 0x88] */
    {   /* 0059cd07 ADD ESP,0x8 */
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
    {   /* 0059cd0a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59cd0cu; recomp_jump(c, 0x59cd28u); return; }  /* 0059cd0c JE 0x59cd28 */
    c->eip = 0x59cd0cu; recomp_jump(c, 0x59cd0eu); return;
}
__attribute__((noinline)) void fn_0059cd0e(X86 *RECOMP_CTX c) {
    {   /* 0059cd0e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[6]);  /* 0059cd0f MOV EDI,dword ptr [ESI] */
    {   /* 0059cd11 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cd12 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cd17 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cd1cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59cd17u; recomp_jump(c, 0x59cd1cu); return;
}
__attribute__((noinline)) void fn_0059cd1c(X86 *RECOMP_CTX c) {
    {   /* 0059cd1c CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cd21u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59cd1cu; recomp_jump(c, 0x59cd21u); return;
}
__attribute__((noinline)) void fn_0059cd21(X86 *RECOMP_CTX c) {
    {   /* 0059cd21 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059cd22 MOV ECX,ESI */
    {   /* 0059cd24 CALL dword ptr [EDI + 0x14] */
        uint32_t t_ = rd32((c->r[7] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x59cd27u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59cd24u; recomp_jump(c, 0x59cd27u); return;
}
__attribute__((noinline)) void fn_0059cd27(X86 *RECOMP_CTX c) {
    {   /* 0059cd27 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x59cd27u; recomp_jump(c, 0x59cd28u); return;
}
__attribute__((noinline)) void fn_0059cd28(X86 *RECOMP_CTX c) {
    {   /* 0059cd28 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059cd29 RET 0x8 */
}
__attribute__((noinline)) void fn_0059cd30(X86 *RECOMP_CTX c) {
    {   /* 0059cd30 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cd32 PUSH 0x9827f6 */
        uint32_t v_ = 0x9827f6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0059cd37 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0059cd3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0059cd3e MOV dword ptr FS:[0x0],ESP */
    {   /* 0059cd45 SUB ESP,0x114 */
        uint32_t a_ = c->r[4], b_ = 0x114u;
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
    c->r[0] = rd32(0xad3404u);  /* 0059cd4b MOV EAX,dword ptr [0xad3404] */
    {   /* 0059cd50 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cd51 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cd52 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cd53 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x11cu), (uint32_t)(c->r[0]));  /* 0059cd55 MOV dword ptr [ESP + 0x11c],EAX */
    c->r[0] = rd32((c->r[4] + 0x130u));  /* 0059cd5c MOV EAX,dword ptr [ESP + 0x130] */
    {   /* 0059cd63 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0059cd64 MOV ESI,ECX */
    {   /* 0059cd66 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0059cd67 LEA ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0059cd6b MOV dword ptr [ESP + 0x1c],EBX */
    wr16((c->r[4] + 0x20u), (uint16_t)((uint16_t)c->r[3]));  /* 0059cd6f MOV word ptr [ESP + 0x20],BX */
    wr16((c->r[4] + 0x22u), (uint16_t)((uint16_t)c->r[3]));  /* 0059cd74 MOV word ptr [ESP + 0x22],BX */
    {   /* 0059cd79 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cd7eu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x59cd79u; recomp_jump(c, 0x59cd7eu); return;
}
__attribute__((noinline)) void fn_0059cd7e(X86 *RECOMP_CTX c) {
    {   /* 0059cd7e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cd7f PUSH 0xa27ba0 */
        uint32_t v_ = 0xa27ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0059cd84 LEA ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x130u), (uint32_t)(c->r[3]));  /* 0059cd88 MOV dword ptr [ESP + 0x130],EBX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0059cd8f MOV dword ptr [ESP + 0x14],EBX */
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[3]));  /* 0059cd93 MOV word ptr [ESP + 0x18],BX */
    wr16((c->r[4] + 0x1au), (uint16_t)((uint16_t)c->r[3]));  /* 0059cd98 MOV word ptr [ESP + 0x1a],BX */
    {   /* 0059cd9d CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cda2u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x59cd9du; recomp_jump(c, 0x59cda2u); return;
}
__attribute__((noinline)) void fn_0059cda2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0059cda2 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[6] + 0x2cu));  /* 0059cda6 MOV EDX,dword ptr [ESI + 0x2c] */
    {   /* 0059cda9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cdaa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cdab PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059cdac MOV ECX,ESI */
    wr8((c->r[4] + 0x134u), (uint8_t)(0x1u));  /* 0059cdae MOV byte ptr [ESP + 0x134],0x1 */
    {   /* 0059cdb6 CALL 0x578a80 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cdbbu);
        recomp_call(c, 0x578a80u);
    }
    c->eip = 0x59cdb6u; recomp_jump(c, 0x59cdbbu); return;
}
__attribute__((noinline)) void fn_0059cdbb(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 0059cdbb MOV EBP,dword ptr [ESP + 0x14] */
    c->r[6] = c->r[0];  /* 0059cdbf MOV ESI,EAX */
    {   /* 0059cdc1 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x59cdc3u; recomp_jump(c, 0x59ce6cu); return; }  /* 0059cdc3 JE 0x59ce6c */
    c->eip = 0x59cdc3u; recomp_jump(c, 0x59cdc9u); return;
}
__attribute__((noinline)) void fn_0059cdc9(X86 *RECOMP_CTX c) {
    {   /* 0059cdc9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x138u));  /* 0059cdca MOV EDI,dword ptr [ESP + 0x138] */
    {   /* 0059cdd1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cdd2 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059cdd7 MOV ECX,ESI */
    {   /* 0059cdd9 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cddeu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59cdd9u; recomp_jump(c, 0x59cddeu); return;
}
__attribute__((noinline)) void fn_0059cdde(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x20u);  /* 0059cdde LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 0059cde2 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059cde4 SUB EDI,EAX */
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
    c->eip = 0x59cde4u; recomp_jump(c, 0x59cde6u); return;
}
__attribute__((noinline)) void fn_0059cde6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + c->r[2] + 0x20u);  /* 0059cde6 LEA EAX,dword ptr [ESP + EDX*0x1 + 0x20] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + c->r[0]))) & 0xffu);  /* 0059cdea MOV CL,byte ptr [EDI + EAX*0x1] */
    {   /* 0059cded CMP CL,0x20 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(c->r[0], (uint8_t)((uint8_t)c->r[1]));  /* 0059cdf0 MOV byte ptr [EAX],CL */
    if (!c->eflags_zf) { c->eip = 0x59cdf2u; recomp_jump(c, 0x59cdf7u); return; }  /* 0059cdf2 JNE 0x59cdf7 */
    c->eip = 0x59cdf2u; recomp_jump(c, 0x59cdf4u); return;
}
__attribute__((noinline)) void fn_0059cdf4(X86 *RECOMP_CTX c) {
    wr8(c->r[0], (uint8_t)(0x5fu));  /* 0059cdf4 MOV byte ptr [EAX],0x5f */
    c->eip = 0x59cdf4u; recomp_jump(c, 0x59cdf7u); return;
}
__attribute__((noinline)) void fn_0059cdf7(X86 *RECOMP_CTX c) {
    {   /* 0059cdf7 CMP byte ptr [EAX],BL */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x59cdf9u; recomp_jump(c, 0x59ce04u); return; }  /* 0059cdf9 JE 0x59ce04 */
    c->eip = 0x59cdf9u; recomp_jump(c, 0x59cdfbu); return;
}
__attribute__((noinline)) void fn_0059cdfb(X86 *RECOMP_CTX c) {
    {   /* 0059cdfb INC EDX */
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
    {   /* 0059cdfc CMP EDX,0x100 */
        uint32_t a_ = c->r[2], b_ = 0x100u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59ce02u; recomp_jump(c, 0x59cde6u); return; }  /* 0059ce02 JL 0x59cde6 */
    c->eip = 0x59ce02u; recomp_jump(c, 0x59ce04u); return;
}
__attribute__((noinline)) void fn_0059ce04(X86 *RECOMP_CTX c) {
    {   /* 0059ce04 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0059ce05 LEA EDX,dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[6] + 0x8u);  /* 0059ce09 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0059ce0c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x127u), (uint8_t)((uint8_t)c->r[3]));  /* 0059ce0d MOV byte ptr [ESP + 0x127],BL */
    {   /* 0059ce14 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ce19u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x59ce14u; recomp_jump(c, 0x59ce19u); return;
}
__attribute__((noinline)) void fn_0059ce19(X86 *RECOMP_CTX c) {
    {   /* 0059ce19 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ce1a PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ce1f MOV ECX,ESI */
    {   /* 0059ce21 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ce26u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59ce21u; recomp_jump(c, 0x59ce26u); return;
}
__attribute__((noinline)) void fn_0059ce26(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x13cu)));  /* 0059ce26 FILD dword ptr [ESP + 0x13c] */
    {   /* 0059ce2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ce2e MOV ECX,ESI */
    {   /* 0059ce30 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059ce33 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ce38 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ce3du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ce38u; recomp_jump(c, 0x59ce3du); return;
}
__attribute__((noinline)) void fn_0059ce3d(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x140u)));  /* 0059ce3d FILD dword ptr [ESP + 0x140] */
    {   /* 0059ce44 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ce45 MOV ECX,ESI */
    {   /* 0059ce47 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059ce4a PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ce4f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ce54u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ce4fu; recomp_jump(c, 0x59ce54u); return;
}
__attribute__((noinline)) void fn_0059ce54(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x144u)));  /* 0059ce54 FILD dword ptr [ESP + 0x144] */
    {   /* 0059ce5b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ce5c MOV ECX,ESI */
    {   /* 0059ce5e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059ce61 PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ce66 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ce6bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ce66u; recomp_jump(c, 0x59ce6bu); return;
}
__attribute__((noinline)) void fn_0059ce6b(X86 *RECOMP_CTX c) {
    {   /* 0059ce6b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x59ce6bu; recomp_jump(c, 0x59ce6cu); return;
}
__attribute__((noinline)) void fn_0059ce6c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0059ce6c MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0059ce70 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ce71 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ce76u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59ce71u; recomp_jump(c, 0x59ce76u); return;
}
__attribute__((noinline)) void fn_0059ce76(X86 *RECOMP_CTX c) {
    {   /* 0059ce76 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ce77 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ce7cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59ce77u; recomp_jump(c, 0x59ce7cu); return;
}
__attribute__((noinline)) void fn_0059ce7c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x128u));  /* 0059ce7c MOV ECX,dword ptr [ESP + 0x128] */
    {   /* 0059ce83 ADD ESP,0x8 */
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
    c->r[0] = c->r[6];  /* 0059ce86 MOV EAX,ESI */
    {   /* 0059ce88 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059ce89 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0059ce8a MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x114u));  /* 0059ce91 MOV ECX,dword ptr [ESP + 0x114] */
    {   /* 0059ce98 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059ce99 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x59ce9eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x59ce99u; recomp_jump(c, 0x59ce9eu); return;
}
__attribute__((noinline)) void fn_0059ce9e(X86 *RECOMP_CTX c) {
    {   /* 0059ce9e ADD ESP,0x120 */
        uint32_t a_ = c->r[4], b_ = 0x120u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 24u; recomp_return(c); return;  /* 0059cea4 RET 0x14 */
}
__attribute__((noinline)) void fn_0059ceb0(X86 *RECOMP_CTX c) {
    {   /* 0059ceb0 SUB ESP,0x144 */
        uint32_t a_ = c->r[4], b_ = 0x144u;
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
    c->r[0] = rd32(0xad3404u);  /* 0059ceb6 MOV EAX,dword ptr [0xad3404] */
    {   /* 0059cebb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cebc PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x148u), (uint32_t)(c->r[0]));  /* 0059cec1 MOV dword ptr [ESP + 0x148],EAX */
    {   /* 0059cec8 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cecdu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59cec8u; recomp_jump(c, 0x59cecdu); return;
}
__attribute__((noinline)) void fn_0059cecd(X86 *RECOMP_CTX c) {
    {   /* 0059cecd XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059cecf ADD ESP,0x4 */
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
    {   /* 0059ced2 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0059ced4 MOV dword ptr [ESP + 0x8],EAX */
    if (c->eflags_zf) { c->eip = 0x59ced8u; recomp_jump(c, 0x59d48cu); return; }  /* 0059ced8 JE 0x59d48c */
    c->eip = 0x59ced8u; recomp_jump(c, 0x59cedeu); return;
}
__attribute__((noinline)) void fn_0059cede(X86 *RECOMP_CTX c) {
    {   /* 0059cede PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cedf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0059cee0 MOV ECX,EAX */
    {   /* 0059cee2 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cee7u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59cee2u; recomp_jump(c, 0x59cee7u); return;
}
__attribute__((noinline)) void fn_0059cee7(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0059cee7 MOV EDI,EAX */
    c->r[6] = rd32((c->r[7] + 0x50u));  /* 0059cee9 MOV ESI,dword ptr [EDI + 0x50] */
    {   /* 0059ceec CMP ESI,EBX */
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
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 0059ceee MOV dword ptr [ESP + 0x24],EDI */
    if (c->eflags_zf) { c->eip = 0x59cef2u; recomp_jump(c, 0x59cf04u); return; }  /* 0059cef2 JE 0x59cf04 */
    c->eip = 0x59cef2u; recomp_jump(c, 0x59cef4u); return;
}
__attribute__((noinline)) void fn_0059cef4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059cef4 MOV ECX,ESI */
    {   /* 0059cef6 CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cefbu);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x59cef6u; recomp_jump(c, 0x59cefbu); return;
}
__attribute__((noinline)) void fn_0059cefb(X86 *RECOMP_CTX c) {
    {   /* 0059cefb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cefc CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cf01u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59cefcu; recomp_jump(c, 0x59cf01u); return;
}
__attribute__((noinline)) void fn_0059cf01(X86 *RECOMP_CTX c) {
    {   /* 0059cf01 ADD ESP,0x4 */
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
    c->eip = 0x59cf01u; recomp_jump(c, 0x59cf04u); return;
}
__attribute__((noinline)) void fn_0059cf04(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x50u), (uint32_t)(c->r[3]));  /* 0059cf04 MOV dword ptr [EDI + 0x50],EBX */
    c->r[1] = rd32(0xad51d4u);  /* 0059cf07 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059cf0d CMP ECX,EBX */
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
    wr8(0xae2c98u, (uint8_t)(0x0u));  /* 0059cf0f MOV byte ptr [0xae2c98],0x0 */
    wr32(0xabf5a4u, (uint32_t)(0xffffffffu));  /* 0059cf16 MOV dword ptr [0xabf5a4],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x59cf20u; recomp_jump(c, 0x59d48au); return; }  /* 0059cf20 JE 0x59d48a */
    c->eip = 0x59cf20u; recomp_jump(c, 0x59cf26u); return;
}
__attribute__((noinline)) void fn_0059cf26(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x2cu));  /* 0059cf26 MOV EAX,dword ptr [EDI + 0x2c] */
    {   /* 0059cf29 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cf2a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0059cf2b MOV dword ptr [ESP + 0x28],EAX */
    {   /* 0059cf2f CALL 0x4ced20 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cf34u);
        recomp_call(c, 0x4ced20u);
    }
    c->eip = 0x59cf2fu; recomp_jump(c, 0x59cf34u); return;
}
__attribute__((noinline)) void fn_0059cf34(X86 *RECOMP_CTX c) {
    {   /* 0059cf34 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059cf36 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059cf38 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0059cf3a MOV dword ptr [ESP + 0x20],EAX */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[3]));  /* 0059cf3e MOV dword ptr [ESP + 0x40],EBX */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 0059cf42 MOV dword ptr [ESP + 0x44],EBX */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59cf46u; recomp_jump(c, 0x59cfdbu); return; }  /* 0059cf46 JLE 0x59cfdb */
    c->eip = 0x59cf46u; recomp_jump(c, 0x59cf4cu); return;
}
__attribute__((noinline)) void fn_0059cf4c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0059cf4c LEA ESP,dword ptr [ESP] */
    c->eip = 0x59cf4cu; recomp_jump(c, 0x59cf50u); return;
}
__attribute__((noinline)) void fn_0059cf50(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059cf50 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059cf56 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cf57 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cf58 CALL 0x4cecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cf5du);
        recomp_call(c, 0x4cecc0u);
    }
    c->eip = 0x59cf58u; recomp_jump(c, 0x59cf5du); return;
}
__attribute__((noinline)) void fn_0059cf5d(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0059cf5d MOV EBX,EAX */
    {   /* 0059cf5f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59cf61u; recomp_jump(c, 0x59cfccu); return; }  /* 0059cf61 JE 0x59cfcc */
    c->eip = 0x59cf61u; recomp_jump(c, 0x59cf63u); return;
}
__attribute__((noinline)) void fn_0059cf63(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059cf63 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059cf69 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cf6b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cf6d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cf6f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cf71 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0059cf72 MOV ECX,EBX */
    {   /* 0059cf74 CALL 0x47eb50 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cf79u);
        recomp_call(c, 0x47eb50u);
    }
    c->eip = 0x59cf74u; recomp_jump(c, 0x59cf79u); return;
}
__attribute__((noinline)) void fn_0059cf79(X86 *RECOMP_CTX c) {
    {   /* 0059cf79 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59cf7bu; recomp_jump(c, 0x59cfbcu); return; }  /* 0059cf7b JE 0x59cfbc */
    c->eip = 0x59cf7bu; recomp_jump(c, 0x59cf7du); return;
}
__attribute__((noinline)) void fn_0059cf7d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0059cf7d MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 0059cf80 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cf81 CALL 0x463230 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cf86u);
        recomp_call(c, 0x463230u);
    }
    c->eip = 0x59cf81u; recomp_jump(c, 0x59cf86u); return;
}
__attribute__((noinline)) void fn_0059cf86(X86 *RECOMP_CTX c) {
    {   /* 0059cf86 ADD ESP,0x4 */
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
    {   /* 0059cf89 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59cf8bu; recomp_jump(c, 0x59cfbcu); return; }  /* 0059cf8b JNE 0x59cfbc */
    c->eip = 0x59cf8bu; recomp_jump(c, 0x59cf8du); return;
}
__attribute__((noinline)) void fn_0059cf8d(X86 *RECOMP_CTX c) {
    {   /* 0059cf8d PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cf8f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cf94u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x59cf8fu; recomp_jump(c, 0x59cf94u); return;
}
__attribute__((noinline)) void fn_0059cf94(X86 *RECOMP_CTX c) {
    {   /* 0059cf94 ADD ESP,0x4 */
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
    {   /* 0059cf97 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59cf99u; recomp_jump(c, 0x59cfadu); return; }  /* 0059cf99 JE 0x59cfad */
    c->eip = 0x59cf99u; recomp_jump(c, 0x59cf9bu); return;
}
__attribute__((noinline)) void fn_0059cf9b(X86 *RECOMP_CTX c) {
    {   /* 0059cf9b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 0059cf9c LEA ECX,dword ptr [ESP + 0x44] */
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0059cfa0 MOV dword ptr [EAX],EBX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[5]));  /* 0059cfa2 MOV dword ptr [EAX + 0x4],EBP */
    {   /* 0059cfa5 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cfaau);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x59cfa5u; recomp_jump(c, 0x59cfaau); return;
}
__attribute__((noinline)) void fn_0059cfaa(X86 *RECOMP_CTX c) {
    {   /* 0059cfaa INC ESI */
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
    c->eip = 0x59cfabu; recomp_jump(c, 0x59cfccu); return;  /* 0059cfab JMP 0x59cfcc */
}
__attribute__((noinline)) void fn_0059cfad(X86 *RECOMP_CTX c) {
    {   /* 0059cfad XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059cfaf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 0059cfb0 LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 0059cfb4 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cfb9u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x59cfb4u; recomp_jump(c, 0x59cfb9u); return;
}
__attribute__((noinline)) void fn_0059cfb9(X86 *RECOMP_CTX c) {
    {   /* 0059cfb9 INC ESI */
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
    c->eip = 0x59cfbau; recomp_jump(c, 0x59cfccu); return;  /* 0059cfba JMP 0x59cfcc */
}
__attribute__((noinline)) void fn_0059cfbc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0059cfbc MOV ECX,EBX */
    {   /* 0059cfbe CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cfc3u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x59cfbeu; recomp_jump(c, 0x59cfc3u); return;
}
__attribute__((noinline)) void fn_0059cfc3(X86 *RECOMP_CTX c) {
    {   /* 0059cfc3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cfc4 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cfc9u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59cfc4u; recomp_jump(c, 0x59cfc9u); return;
}
__attribute__((noinline)) void fn_0059cfc9(X86 *RECOMP_CTX c) {
    {   /* 0059cfc9 ADD ESP,0x4 */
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
    c->eip = 0x59cfc9u; recomp_jump(c, 0x59cfccu); return;
}
__attribute__((noinline)) void fn_0059cfcc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0059cfcc MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0059cfd0 INC EBP */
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
    {   /* 0059cfd1 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059cfd3 CMP EBP,EAX */
        uint32_t a_ = c->r[5], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59cfd5u; recomp_jump(c, 0x59cf50u); return; }  /* 0059cfd5 JL 0x59cf50 */
    c->eip = 0x59cfd5u; recomp_jump(c, 0x59cfdbu); return;
}
__attribute__((noinline)) void fn_0059cfdb(X86 *RECOMP_CTX c) {
    {   /* 0059cfdb PUSH 0x59c3e0 */
        uint32_t v_ = 0x59c3e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x44u);  /* 0059cfe0 LEA ECX,dword ptr [ESP + 0x44] */
    {   /* 0059cfe4 CALL 0x4e4c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cfe9u);
        recomp_call(c, 0x4e4c90u);
    }
    c->eip = 0x59cfe4u; recomp_jump(c, 0x59cfe9u); return;
}
__attribute__((noinline)) void fn_0059cfe9(X86 *RECOMP_CTX c) {
    {   /* 0059cfe9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cfeb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059cfec CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59cff1u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59cfecu; recomp_jump(c, 0x59cff1u); return;
}
__attribute__((noinline)) void fn_0059cff1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x88u));  /* 0059cff1 MOV ECX,dword ptr [EAX + 0x88] */
    {   /* 0059cff7 ADD ESP,0x8 */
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
    {   /* 0059cffa CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x59cffcu; recomp_jump(c, 0x59d03bu); return; }  /* 0059cffc JE 0x59d03b */
    c->eip = 0x59cffcu; recomp_jump(c, 0x59cffeu); return;
}
__attribute__((noinline)) void fn_0059cffe(X86 *RECOMP_CTX c) {
    {   /* 0059cffe PUSH 0xfa8 */
        uint32_t v_ = 0xfa8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d003 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d008u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59d003u; recomp_jump(c, 0x59d008u); return;
}
__attribute__((noinline)) void fn_0059d008(X86 *RECOMP_CTX c) {
    {   /* 0059d008 FCOMP float ptr [0xa287e8] */
        fcom(c, ST(c, 0), (double)rdf32(0xa287e8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059d00e FNSTSW AX */
    {   /* 0059d010 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59d013u; recomp_jump(c, 0x59d03bu); return; }  /* 0059d013 JNE 0x59d03b */
    c->eip = 0x59d013u; recomp_jump(c, 0x59d015u); return;
}
__attribute__((noinline)) void fn_0059d015(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x28u));  /* 0059d015 MOV ECX,dword ptr [EDI + 0x28] */
    {   /* 0059d018 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d01d PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[7] + 0x3cu), (uint32_t)(c->r[3]));  /* 0059d022 MOV dword ptr [EDI + 0x3c],EBX */
    {   /* 0059d025 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d02au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d025u; recomp_jump(c, 0x59d02au); return;
}
__attribute__((noinline)) void fn_0059d02a(X86 *RECOMP_CTX c) {
    {   /* 0059d02a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d02c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d02d CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d032u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59d02du; recomp_jump(c, 0x59d032u); return;
}
__attribute__((noinline)) void fn_0059d032(X86 *RECOMP_CTX c) {
    {   /* 0059d032 ADD ESP,0x8 */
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
    wr32((c->r[0] + 0x88u), (uint32_t)(c->r[3]));  /* 0059d035 MOV dword ptr [EAX + 0x88],EBX */
    c->eip = 0x59d035u; recomp_jump(c, 0x59d03bu); return;
}
__attribute__((noinline)) void fn_0059d03b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0059d03b MOV EDX,dword ptr [ESP + 0x24] */
    c->r[3] = rd32((c->r[2] + 0x34u));  /* 0059d03f MOV EBX,dword ptr [EDX + 0x34] */
    {   /* 0059d042 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d044u; recomp_jump(c, 0x59d073u); return; }  /* 0059d044 JE 0x59d073 */
    c->eip = 0x59d044u; recomp_jump(c, 0x59d046u); return;
}
__attribute__((noinline)) void fn_0059d046(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[3] + 0x8u));  /* 0059d046 MOV EBP,dword ptr [EBX + 0x8] */
    c->r[0] = (c->r[3] + 0x8u);  /* 0059d049 LEA EAX,dword ptr [EBX + 0x8] */
    c->r[3] = rd32(c->r[3]);  /* 0059d04c MOV EBX,dword ptr [EBX] */
    {   /* 0059d04e PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059d053 MOV ECX,EBP */
    {   /* 0059d055 CALL 0x57c620 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d05au);
        recomp_call(c, 0x57c620u);
    }
    c->eip = 0x59d055u; recomp_jump(c, 0x59d05au); return;
}
__attribute__((noinline)) void fn_0059d05a(X86 *RECOMP_CTX c) {
    {   /* 0059d05a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d05cu; recomp_jump(c, 0x59d06fu); return; }  /* 0059d05c JE 0x59d06f */
    c->eip = 0x59d05cu; recomp_jump(c, 0x59d05eu); return;
}
__attribute__((noinline)) void fn_0059d05e(X86 *RECOMP_CTX c) {
    {   /* 0059d05e PUSH 0xc2c60000 */
        uint32_t v_ = 0xc2c60000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d063 PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059d068 MOV ECX,EBP */
    {   /* 0059d06a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d06fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d06au; recomp_jump(c, 0x59d06fu); return;
}
__attribute__((noinline)) void fn_0059d06f(X86 *RECOMP_CTX c) {
    {   /* 0059d06f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59d071u; recomp_jump(c, 0x59d046u); return; }  /* 0059d071 JNE 0x59d046 */
    c->eip = 0x59d071u; recomp_jump(c, 0x59d073u); return;
}
__attribute__((noinline)) void fn_0059d073(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0059d073 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0059d076 PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d07b PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d080 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d085u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d080u; recomp_jump(c, 0x59d085u); return;
}
__attribute__((noinline)) void fn_0059d085(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0059d085 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0059d088 PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d08d PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d092 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d097u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d092u; recomp_jump(c, 0x59d097u); return;
}
__attribute__((noinline)) void fn_0059d097(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0059d097 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0059d09a PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d09f PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d0a4 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d0a9u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d0a4u; recomp_jump(c, 0x59d0a9u); return;
}
__attribute__((noinline)) void fn_0059d0a9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0059d0a9 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0059d0ac PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d0b1 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d0b6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d0bbu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d0b6u; recomp_jump(c, 0x59d0bbu); return;
}
__attribute__((noinline)) void fn_0059d0bb(X86 *RECOMP_CTX c) {
    {   /* 0059d0bb NEG ESI */
        uint32_t b_ = c->r[6], a_ = 0u;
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
    {   /* 0059d0bd SBB ESI,ESI */
        uint32_t a_ = c->r[6], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[4] + 0x40u);  /* 0059d0bf LEA EAX,dword ptr [ESP + 0x40] */
    {   /* 0059d0c3 AND ESI,EAX */
        uint32_t r_ = (c->r[6] & c->r[0]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[6];  /* 0059d0c5 MOV EAX,ESI */
    {   /* 0059d0c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 0059d0c9 MOV dword ptr [ESP + 0x18],0xffffffff */
    wr32((c->r[4] + 0x34u), (uint32_t)(0x0u));  /* 0059d0d1 MOV dword ptr [ESP + 0x34],0x0 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 0059d0d9 MOV dword ptr [ESP + 0x1c],ESI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0059d0dd MOV dword ptr [ESP + 0x2c],EAX */
    if (c->eflags_zf) { c->eip = 0x59d0e1u; recomp_jump(c, 0x59d329u); return; }  /* 0059d0e1 JE 0x59d329 */
    c->eip = 0x59d0e1u; recomp_jump(c, 0x59d0e7u); return;
}
__attribute__((noinline)) void fn_0059d0e7(X86 *RECOMP_CTX c) {
    c->eip = 0x59d0e7u; recomp_jump(c, 0x59d0f0u); return;  /* 0059d0e7 JMP 0x59d0f0 */
}
__attribute__((noinline)) void fn_0059d0e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0059d0e9 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[1] = c->r[1];  /* 0059d0ed LEA ECX,dword ptr [ECX] */
    c->eip = 0x59d0edu; recomp_jump(c, 0x59d0f0u); return;
}
__attribute__((noinline)) void fn_0059d0f0(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[0]);  /* 0059d0f0 MOV EBX,dword ptr [EAX] */
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0059d0f2 MOV ECX,dword ptr [EBX + 0x4] */
    c->r[6] = rd32(c->r[3]);  /* 0059d0f5 MOV ESI,dword ptr [EBX] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0059d0f7 MOV dword ptr [ESP + 0x20],ECX */
    c->r[1] = c->r[6];  /* 0059d0fb MOV ECX,ESI */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[3]));  /* 0059d0fd MOV dword ptr [ESP + 0x48],EBX */
    {   /* 0059d101 CALL 0x47d3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d106u);
        recomp_call(c, 0x47d3a0u);
    }
    c->eip = 0x59d101u; recomp_jump(c, 0x59d106u); return;
}
__attribute__((noinline)) void fn_0059d106(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[6] + 0x8u));  /* 0059d106 MOV EBP,dword ptr [ESI + 0x8] */
    c->r[2] = (c->r[4] + 0x3cu);  /* 0059d109 LEA EDX,dword ptr [ESP + 0x3c] */
    {   /* 0059d10d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d10e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0059d10f MOV dword ptr [ESP + 0x18],EAX */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[0]));  /* 0059d113 MOV dword ptr [ESP + 0x44],EAX */
    {   /* 0059d117 CALL 0x58b480 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d11cu);
        recomp_call(c, 0x58b480u);
    }
    c->eip = 0x59d117u; recomp_jump(c, 0x59d11cu); return;
}
__attribute__((noinline)) void fn_0059d11c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x44u));  /* 0059d11c MOV EAX,dword ptr [ESP + 0x44] */
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0059d120 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 0059d124 ADD ESP,0x8 */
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
    {   /* 0059d127 CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x59d129u; recomp_jump(c, 0x59d133u); return; }  /* 0059d129 JE 0x59d133 */
    c->eip = 0x59d129u; recomp_jump(c, 0x59d12bu); return;
}
__attribute__((noinline)) void fn_0059d12b(X86 *RECOMP_CTX c) {
    {   /* 0059d12b INC dword ptr [ESP + 0x18] */
        uint32_t ad_ = (c->r[4] + 0x18u);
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
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0059d12f MOV dword ptr [ESP + 0x34],EAX */
    c->eip = 0x59d12fu; recomp_jump(c, 0x59d133u); return;
}
__attribute__((noinline)) void fn_0059d133(X86 *RECOMP_CTX c) {
    {   /* 0059d133 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d134 CALL 0x5b2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d139u);
        recomp_call(c, 0x5b2150u);
    }
    c->eip = 0x59d134u; recomp_jump(c, 0x59d139u); return;
}
__attribute__((noinline)) void fn_0059d139(X86 *RECOMP_CTX c) {
    {   /* 0059d139 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d13a PUSH 0x9f74e0 */
        uint32_t v_ = 0x9f74e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x58u);  /* 0059d13f LEA EAX,dword ptr [ESP + 0x58] */
    {   /* 0059d143 PUSH 0x9f2870 */
        uint32_t v_ = 0x9f2870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d148 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d149 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d14eu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x59d149u; recomp_jump(c, 0x59d14eu); return;
}
__attribute__((noinline)) void fn_0059d14e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 0059d14e MOV ECX,dword ptr [ESP + 0x38] */
    c->r[5] = rd32((c->r[1] + 0x38u));  /* 0059d152 MOV EBP,dword ptr [ECX + 0x38] */
    {   /* 0059d155 ADD ESP,0x14 */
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
    {   /* 0059d158 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d15au; recomp_jump(c, 0x59d1d2u); return; }  /* 0059d15a JE 0x59d1d2 */
    c->eip = 0x59d15au; recomp_jump(c, 0x59d15cu); return;
}
__attribute__((noinline)) void fn_0059d15c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0059d15c LEA ESP,dword ptr [ESP] */
    c->eip = 0x59d15cu; recomp_jump(c, 0x59d160u); return;
}
__attribute__((noinline)) void fn_0059d160(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 0059d160 MOV EDI,dword ptr [EBP + 0x8] */
    c->r[0] = (c->r[5] + 0x8u);  /* 0059d163 LEA EAX,dword ptr [EBP + 0x8] */
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0059d166 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 0059d169 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d16e MOV ECX,EDI */
    {   /* 0059d170 CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d175u);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x59d170u; recomp_jump(c, 0x59d175u); return;
}
__attribute__((noinline)) void fn_0059d175(X86 *RECOMP_CTX c) {
    {   /* 0059d175 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d177u; recomp_jump(c, 0x59d1cau); return; }  /* 0059d177 JE 0x59d1ca */
    c->eip = 0x59d177u; recomp_jump(c, 0x59d179u); return;
}
__attribute__((noinline)) void fn_0059d179(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0059d179 MOV ECX,dword ptr [EBX] */
    {   /* 0059d17b CALL 0x47e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d180u);
        recomp_call(c, 0x47e300u);
    }
    c->eip = 0x59d17bu; recomp_jump(c, 0x59d180u); return;
}
__attribute__((noinline)) void fn_0059d180(X86 *RECOMP_CTX c) {
    {   /* 0059d180 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d182u; recomp_jump(c, 0x59d1cau); return; }  /* 0059d182 JE 0x59d1ca */
    c->eip = 0x59d182u; recomp_jump(c, 0x59d184u); return;
}
__attribute__((noinline)) void fn_0059d184(X86 *RECOMP_CTX c) {
    {   /* 0059d184 PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d189 MOV ECX,EDI */
    {   /* 0059d18b CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d190u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59d18bu; recomp_jump(c, 0x59d190u); return;
}
__attribute__((noinline)) void fn_0059d190(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa256f0u));  /* 0059d190 FLD float ptr [0xa256f0] */
    {   /* 0059d196 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059d198 FNSTSW AX */
    {   /* 0059d19a TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59d19du; recomp_jump(c, 0x59d1cau); return; }  /* 0059d19d JP 0x59d1ca */
    c->eip = 0x59d19du; recomp_jump(c, 0x59d19fu); return;
}
__attribute__((noinline)) void fn_0059d19f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[3]);  /* 0059d19f MOV ECX,dword ptr [EBX] */
    {   /* 0059d1a1 CALL 0x47e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d1a6u);
        recomp_call(c, 0x47e300u);
    }
    c->eip = 0x59d1a1u; recomp_jump(c, 0x59d1a6u); return;
}
__attribute__((noinline)) void fn_0059d1a6(X86 *RECOMP_CTX c) {
    {   /* 0059d1a6 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d1ab MOV ECX,EDI */
    c->r[3] = c->r[0];  /* 0059d1ad MOV EBX,EAX */
    {   /* 0059d1af CALL 0x57c6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d1b4u);
        recomp_call(c, 0x57c6f0u);
    }
    c->eip = 0x59d1afu; recomp_jump(c, 0x59d1b4u); return;
}
__attribute__((noinline)) void fn_0059d1b4(X86 *RECOMP_CTX c) {
    {   /* 0059d1b4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d1b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d1b6 CALL 0x963037 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d1bbu);
        recomp_call(c, 0x963037u);
    }
    c->eip = 0x59d1b6u; recomp_jump(c, 0x59d1bbu); return;
}
__attribute__((noinline)) void fn_0059d1bb(X86 *RECOMP_CTX c) {
    {   /* 0059d1bb ADD ESP,0x8 */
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
    {   /* 0059d1be TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d1c0u; recomp_jump(c, 0x59d4a0u); return; }  /* 0059d1c0 JE 0x59d4a0 */
    c->eip = 0x59d1c0u; recomp_jump(c, 0x59d1c6u); return;
}
__attribute__((noinline)) void fn_0059d1c6(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x48u));  /* 0059d1c6 MOV EBX,dword ptr [ESP + 0x48] */
    c->eip = 0x59d1c6u; recomp_jump(c, 0x59d1cau); return;
}
__attribute__((noinline)) void fn_0059d1ca(X86 *RECOMP_CTX c) {
    {   /* 0059d1ca TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59d1ccu; recomp_jump(c, 0x59d160u); return; }  /* 0059d1cc JNE 0x59d160 */
    c->eip = 0x59d1ccu; recomp_jump(c, 0x59d1ceu); return;
}
__attribute__((noinline)) void fn_0059d1ce(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0059d1ce MOV EDI,dword ptr [ESP + 0x28] */
    c->eip = 0x59d1ceu; recomp_jump(c, 0x59d1d2u); return;
}
__attribute__((noinline)) void fn_0059d1d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0059d1d2 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[2] = (c->r[0] + 0x3e9u);  /* 0059d1d6 LEA EDX,dword ptr [EAX + 0x3e9] */
    {   /* 0059d1dc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d1dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d1de MOV ECX,ESI */
    {   /* 0059d1e0 CALL 0x47d3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d1e5u);
        recomp_call(c, 0x47d3a0u);
    }
    c->eip = 0x59d1e0u; recomp_jump(c, 0x59d1e5u); return;
}
__attribute__((noinline)) void fn_0059d1e5(X86 *RECOMP_CTX c) {
    {   /* 0059d1e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d1e6 MOV ECX,ESI */
    {   /* 0059d1e8 CALL 0x47e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d1edu);
        recomp_call(c, 0x47e300u);
    }
    c->eip = 0x59d1e8u; recomp_jump(c, 0x59d1edu); return;
}
__attribute__((noinline)) void fn_0059d1ed(X86 *RECOMP_CTX c) {
    {   /* 0059d1ed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x5cu);  /* 0059d1ee LEA EAX,dword ptr [ESP + 0x5c] */
    {   /* 0059d1f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d1f3 MOV ECX,EDI */
    {   /* 0059d1f5 CALL 0x59cd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d1fau);
        recomp_call(c, 0x59cd30u);
    }
    c->eip = 0x59d1f5u; recomp_jump(c, 0x59d1fau); return;
}
__attribute__((noinline)) void fn_0059d1fa(X86 *RECOMP_CTX c) {
    {   /* 0059d1fa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d1fc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d1fe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d200 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d202 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d204 MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0059d206 MOV EDI,EAX */
    {   /* 0059d208 CALL 0x48c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d20du);
        recomp_call(c, 0x48c220u);
    }
    c->eip = 0x59d208u; recomp_jump(c, 0x59d20du); return;
}
__attribute__((noinline)) void fn_0059d20d(X86 *RECOMP_CTX c) {
    {   /* 0059d20d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d20e PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d213 MOV ECX,EDI */
    {   /* 0059d215 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d21au);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d215u; recomp_jump(c, 0x59d21au); return;
}
__attribute__((noinline)) void fn_0059d21a(X86 *RECOMP_CTX c) {
    {   /* 0059d21a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d21c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d21e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d220 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d222 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d224 MOV ECX,ESI */
    {   /* 0059d226 CALL 0x48c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d22bu);
        recomp_call(c, 0x48c220u);
    }
    c->eip = 0x59d226u; recomp_jump(c, 0x59d22bu); return;
}
__attribute__((noinline)) void fn_0059d22b(X86 *RECOMP_CTX c) {
    {   /* 0059d22b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d22c PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d231 MOV ECX,EDI */
    {   /* 0059d233 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d238u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d233u; recomp_jump(c, 0x59d238u); return;
}
__attribute__((noinline)) void fn_0059d238(X86 *RECOMP_CTX c) {
    {   /* 0059d238 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d23a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d23c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d23e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d240 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d242 MOV ECX,ESI */
    {   /* 0059d244 CALL 0x48c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d249u);
        recomp_call(c, 0x48c220u);
    }
    c->eip = 0x59d244u; recomp_jump(c, 0x59d249u); return;
}
__attribute__((noinline)) void fn_0059d249(X86 *RECOMP_CTX c) {
    {   /* 0059d249 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d24a PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d24f MOV ECX,EDI */
    {   /* 0059d251 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d256u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d251u; recomp_jump(c, 0x59d256u); return;
}
__attribute__((noinline)) void fn_0059d256(X86 *RECOMP_CTX c) {
    {   /* 0059d256 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d258 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d25a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d25c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d25e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d260 MOV ECX,ESI */
    {   /* 0059d262 CALL 0x48c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d267u);
        recomp_call(c, 0x48c220u);
    }
    c->eip = 0x59d262u; recomp_jump(c, 0x59d267u); return;
}
__attribute__((noinline)) void fn_0059d267(X86 *RECOMP_CTX c) {
    {   /* 0059d267 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d268 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d26d MOV ECX,EDI */
    {   /* 0059d26f CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d274u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d26fu; recomp_jump(c, 0x59d274u); return;
}
__attribute__((noinline)) void fn_0059d274(X86 *RECOMP_CTX c) {
    {   /* 0059d274 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d276 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d278 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d27a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d27c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d27e MOV ECX,ESI */
    {   /* 0059d280 CALL 0x48c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d285u);
        recomp_call(c, 0x48c220u);
    }
    c->eip = 0x59d280u; recomp_jump(c, 0x59d285u); return;
}
__attribute__((noinline)) void fn_0059d285(X86 *RECOMP_CTX c) {
    {   /* 0059d285 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d286 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d28b MOV ECX,EDI */
    {   /* 0059d28d CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d292u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d28du; recomp_jump(c, 0x59d292u); return;
}
__attribute__((noinline)) void fn_0059d292(X86 *RECOMP_CTX c) {
    {   /* 0059d292 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d294 MOV ECX,ESI */
    {   /* 0059d296 CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d29bu);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x59d296u; recomp_jump(c, 0x59d29bu); return;
}
__attribute__((noinline)) void fn_0059d29b(X86 *RECOMP_CTX c) {
    {   /* 0059d29b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059d29d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0059d29f SETNE CL */
    {   /* 0059d2a2 INC ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0059d2a3 MOV dword ptr [ESP + 0x10],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0059d2a7 FILD dword ptr [ESP + 0x10] */
    {   /* 0059d2ab PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d2ac FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d2af PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d2b4 MOV ECX,EDI */
    {   /* 0059d2b6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d2bbu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d2b6u; recomp_jump(c, 0x59d2bbu); return;
}
__attribute__((noinline)) void fn_0059d2bb(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0059d2bb FILD dword ptr [ESP + 0x20] */
    {   /* 0059d2bf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d2c0 MOV ECX,EDI */
    {   /* 0059d2c2 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d2c5 PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d2ca CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d2cfu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d2cau; recomp_jump(c, 0x59d2cfu); return;
}
__attribute__((noinline)) void fn_0059d2cf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059d2cf MOV ECX,ESI */
    {   /* 0059d2d1 CALL 0x47f240 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d2d6u);
        recomp_call(c, 0x47f240u);
    }
    c->eip = 0x59d2d1u; recomp_jump(c, 0x59d2d6u); return;
}
__attribute__((noinline)) void fn_0059d2d6(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0059d2d6 MOV EBP,EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0059d2d8 MOV dword ptr [ESP + 0x10],EBP */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0059d2dc FILD dword ptr [ESP + 0x10] */
    {   /* 0059d2e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d2e1 MOV ECX,EDI */
    {   /* 0059d2e3 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d2e6 PUSH 0xfba */
        uint32_t v_ = 0xfbau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d2eb CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d2f0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d2ebu; recomp_jump(c, 0x59d2f0u); return;
}
__attribute__((noinline)) void fn_0059d2f0(X86 *RECOMP_CTX c) {
    {   /* 0059d2f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d2f1 MOV ECX,ESI */
    {   /* 0059d2f3 CALL 0x48c440 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d2f8u);
        recomp_call(c, 0x48c440u);
    }
    c->eip = 0x59d2f3u; recomp_jump(c, 0x59d2f8u); return;
}
__attribute__((noinline)) void fn_0059d2f8(X86 *RECOMP_CTX c) {
    {   /* 0059d2f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d2f9 PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d2fe MOV ECX,EDI */
    {   /* 0059d300 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d305u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d300u; recomp_jump(c, 0x59d305u); return;
}
__attribute__((noinline)) void fn_0059d305(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0059d305 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0059d309 MOV EDI,dword ptr [ESP + 0x28] */
    {   /* 0059d30d INC EDX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0059d30e MOV dword ptr [ESP + 0x18],EDX */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0059d312 MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[0] = rd32((c->r[2] + 0x4u));  /* 0059d316 MOV EAX,dword ptr [EDX + 0x4] */
    {   /* 0059d319 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0059d31b MOV dword ptr [ESP + 0x2c],EAX */
    if (!c->eflags_zf) { c->eip = 0x59d31fu; recomp_jump(c, 0x59d0e9u); return; }  /* 0059d31f JNE 0x59d0e9 */
    c->eip = 0x59d31fu; recomp_jump(c, 0x59d325u); return;
}
__attribute__((noinline)) void fn_0059d325(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 0059d325 MOV ESI,dword ptr [ESP + 0x1c] */
    c->eip = 0x59d325u; recomp_jump(c, 0x59d329u); return;
}
__attribute__((noinline)) void fn_0059d329(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0059d329 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0059d32d DEC EAX */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0059d32e MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0059d332 FILD dword ptr [ESP + 0x1c] */
    {   /* 0059d336 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[7] + 0x2cu));  /* 0059d337 MOV ECX,dword ptr [EDI + 0x2c] */
    {   /* 0059d33a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d33d PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d342 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d347u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d342u; recomp_jump(c, 0x59d347u); return;
}
__attribute__((noinline)) void fn_0059d347(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0059d347 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[3] = rd32((c->r[1] + 0x34u));  /* 0059d34b MOV EBX,dword ptr [ECX + 0x34] */
    {   /* 0059d34e TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d350u; recomp_jump(c, 0x59d386u); return; }  /* 0059d350 JE 0x59d386 */
    c->eip = 0x59d350u; recomp_jump(c, 0x59d352u); return;
}
__attribute__((noinline)) void fn_0059d352(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[3] + 0x8u));  /* 0059d352 MOV EBP,dword ptr [EBX + 0x8] */
    c->r[0] = (c->r[3] + 0x8u);  /* 0059d355 LEA EAX,dword ptr [EBX + 0x8] */
    c->r[3] = rd32(c->r[3]);  /* 0059d358 MOV EBX,dword ptr [EBX] */
    {   /* 0059d35a PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059d35f MOV ECX,EBP */
    {   /* 0059d361 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d366u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59d361u; recomp_jump(c, 0x59d366u); return;
}
__attribute__((noinline)) void fn_0059d366(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa256f0u));  /* 0059d366 FLD float ptr [0xa256f0] */
    {   /* 0059d36c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059d36e FNSTSW AX */
    {   /* 0059d370 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59d373u; recomp_jump(c, 0x59d382u); return; }  /* 0059d373 JP 0x59d382 */
    c->eip = 0x59d373u; recomp_jump(c, 0x59d375u); return;
}
__attribute__((noinline)) void fn_0059d375(X86 *RECOMP_CTX c) {
    {   /* 0059d375 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d377u; recomp_jump(c, 0x59d382u); return; }  /* 0059d377 JE 0x59d382 */
    c->eip = 0x59d377u; recomp_jump(c, 0x59d379u); return;
}
__attribute__((noinline)) void fn_0059d379(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0059d379 MOV EDX,dword ptr [EBP] */
    {   /* 0059d37c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059d37e MOV ECX,EBP */
    {   /* 0059d380 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x59d382u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59d380u; recomp_jump(c, 0x59d382u); return;
}
__attribute__((noinline)) void fn_0059d382(X86 *RECOMP_CTX c) {
    {   /* 0059d382 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59d384u; recomp_jump(c, 0x59d352u); return; }  /* 0059d384 JNE 0x59d352 */
    c->eip = 0x59d384u; recomp_jump(c, 0x59d386u); return;
}
__attribute__((noinline)) void fn_0059d386(X86 *RECOMP_CTX c) {
    {   /* 0059d386 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d388u; recomp_jump(c, 0x59d3bcu); return; }  /* 0059d388 JE 0x59d3bc */
    c->eip = 0x59d388u; recomp_jump(c, 0x59d38au); return;
}
__attribute__((noinline)) void fn_0059d38a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0059d38a LEA EBX,dword ptr [EBX] */
    c->eip = 0x59d38au; recomp_jump(c, 0x59d390u); return;
}
__attribute__((noinline)) void fn_0059d390(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(c->r[6]);  /* 0059d390 MOV EBX,dword ptr [ESI] */
    {   /* 0059d392 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0059d394 MOV ESI,dword ptr [ESI + 0x4] */
    if (c->eflags_zf) { c->eip = 0x59d397u; recomp_jump(c, 0x59d3b8u); return; }  /* 0059d397 JE 0x59d3b8 */
    c->eip = 0x59d397u; recomp_jump(c, 0x59d399u); return;
}
__attribute__((noinline)) void fn_0059d399(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[3]);  /* 0059d399 MOV EBP,dword ptr [EBX] */
    {   /* 0059d39b TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d39du; recomp_jump(c, 0x59d3afu); return; }  /* 0059d39d JE 0x59d3af */
    c->eip = 0x59d39du; recomp_jump(c, 0x59d39fu); return;
}
__attribute__((noinline)) void fn_0059d39f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0059d39f MOV ECX,EBP */
    {   /* 0059d3a1 CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d3a6u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x59d3a1u; recomp_jump(c, 0x59d3a6u); return;
}
__attribute__((noinline)) void fn_0059d3a6(X86 *RECOMP_CTX c) {
    {   /* 0059d3a6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d3a7 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d3acu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59d3a7u; recomp_jump(c, 0x59d3acu); return;
}
__attribute__((noinline)) void fn_0059d3ac(X86 *RECOMP_CTX c) {
    {   /* 0059d3ac ADD ESP,0x4 */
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
    c->eip = 0x59d3acu; recomp_jump(c, 0x59d3afu); return;
}
__attribute__((noinline)) void fn_0059d3af(X86 *RECOMP_CTX c) {
    {   /* 0059d3af PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d3b0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d3b5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59d3b0u; recomp_jump(c, 0x59d3b5u); return;
}
__attribute__((noinline)) void fn_0059d3b5(X86 *RECOMP_CTX c) {
    {   /* 0059d3b5 ADD ESP,0x4 */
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
    c->eip = 0x59d3b5u; recomp_jump(c, 0x59d3b8u); return;
}
__attribute__((noinline)) void fn_0059d3b8(X86 *RECOMP_CTX c) {
    {   /* 0059d3b8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59d3bau; recomp_jump(c, 0x59d390u); return; }  /* 0059d3ba JNE 0x59d390 */
    c->eip = 0x59d3bau; recomp_jump(c, 0x59d3bcu); return;
}
__attribute__((noinline)) void fn_0059d3bc(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x40u);  /* 0059d3bc LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 0059d3c0 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d3c5u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x59d3c0u; recomp_jump(c, 0x59d3c5u); return;
}
__attribute__((noinline)) void fn_0059d3c5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x40u));  /* 0059d3c5 MOV EAX,dword ptr [EDI + 0x40] */
    {   /* 0059d3c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d3c9 MOV ECX,EDI */
    {   /* 0059d3cb CALL 0x59c4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d3d0u);
        recomp_call(c, 0x59c4e0u);
    }
    c->eip = 0x59d3cbu; recomp_jump(c, 0x59d3d0u); return;
}
__attribute__((noinline)) void fn_0059d3d0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x38u);  /* 0059d3d0 LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 0059d3d4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 0059d3d5 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = (c->r[4] + 0x34u);  /* 0059d3db LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 0059d3df PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 0059d3e0 MOV dword ptr [ESP + 0x38],0x0 */
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 0059d3e8 MOV dword ptr [ESP + 0x40],0x0 */
    {   /* 0059d3f0 CALL 0x64b2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d3f5u);
        recomp_call(c, 0x64b2a0u);
    }
    c->eip = 0x59d3f0u; recomp_jump(c, 0x59d3f5u); return;
}
__attribute__((noinline)) void fn_0059d3f5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0059d3f5 FLD float ptr [ESP + 0x30] */
    {   /* 0059d3f9 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d3feu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59d3f9u; recomp_jump(c, 0x59d3feu); return;
}
__attribute__((noinline)) void fn_0059d3fe(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0059d3fe MOV ESI,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0059d402 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0059d406 FILD dword ptr [ESP + 0x1c] */
    {   /* 0059d40a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d40b MOV ECX,ESI */
    {   /* 0059d40d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d410 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d415 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d41au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d415u; recomp_jump(c, 0x59d41au); return;
}
__attribute__((noinline)) void fn_0059d41a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 0059d41a FLD float ptr [ESP + 0x38] */
    {   /* 0059d41e CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d423u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59d41eu; recomp_jump(c, 0x59d423u); return;
}
__attribute__((noinline)) void fn_0059d423(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0059d423 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0059d427 FILD dword ptr [ESP + 0x14] */
    {   /* 0059d42b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d42c MOV ECX,ESI */
    {   /* 0059d42e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d431 PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d436 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d43bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d436u; recomp_jump(c, 0x59d43bu); return;
}
__attribute__((noinline)) void fn_0059d43b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059d43b MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 0059d441 MOV EAX,dword ptr [ECX] */
    {   /* 0059d443 CALL dword ptr [EAX + 0x348] */
        uint32_t t_ = rd32((c->r[0] + 0x348u));
        c->r[4] -= 4; wr32(c->r[4], 0x59d449u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59d443u; recomp_jump(c, 0x59d449u); return;
}
__attribute__((noinline)) void fn_0059d449(X86 *RECOMP_CTX c) {
    {   /* 0059d449 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d44eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59d449u; recomp_jump(c, 0x59d44eu); return;
}
__attribute__((noinline)) void fn_0059d44e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0059d44e MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0059d452 FILD dword ptr [ESP + 0x14] */
    {   /* 0059d456 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d457 MOV ECX,ESI */
    {   /* 0059d459 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d45c PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d461 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d466u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d461u; recomp_jump(c, 0x59d466u); return;
}
__attribute__((noinline)) void fn_0059d466(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059d466 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059d46c CALL 0x5d3470 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d471u);
        recomp_call(c, 0x5d3470u);
    }
    c->eip = 0x59d46cu; recomp_jump(c, 0x59d471u); return;
}
__attribute__((noinline)) void fn_0059d471(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0059d471 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0059d475 FILD dword ptr [ESP + 0x14] */
    {   /* 0059d479 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d47a MOV ECX,ESI */
    {   /* 0059d47c FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d47f PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d484 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d489u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d484u; recomp_jump(c, 0x59d489u); return;
}
__attribute__((noinline)) void fn_0059d489(X86 *RECOMP_CTX c) {
    {   /* 0059d489 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x59d489u; recomp_jump(c, 0x59d48au); return;
}
__attribute__((noinline)) void fn_0059d48a(X86 *RECOMP_CTX c) {
    {   /* 0059d48a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059d48b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x59d48bu; recomp_jump(c, 0x59d48cu); return;
}
__attribute__((noinline)) void fn_0059d48c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x144u));  /* 0059d48c MOV ECX,dword ptr [ESP + 0x144] */
    {   /* 0059d493 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059d494 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x59d499u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x59d494u; recomp_jump(c, 0x59d499u); return;
}
__attribute__((noinline)) void fn_0059d499(X86 *RECOMP_CTX c) {
    {   /* 0059d499 ADD ESP,0x144 */
        uint32_t a_ = c->r[4], b_ = 0x144u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059d49f RET */
}
__attribute__((noinline)) void fn_0059d4a0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059d4a0 MOV ECX,ESI */
    {   /* 0059d4a2 CALL 0x47e300 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d4a7u);
        recomp_call(c, 0x47e300u);
    }
    c->eip = 0x59d4a2u; recomp_jump(c, 0x59d4a7u); return;
}
__attribute__((noinline)) void fn_0059d4a7(X86 *RECOMP_CTX c) {
    {   /* 0059d4a7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4a8 PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d4ad MOV ECX,EDI */
    {   /* 0059d4af CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d4b4u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d4afu; recomp_jump(c, 0x59d4b4u); return;
}
__attribute__((noinline)) void fn_0059d4b4(X86 *RECOMP_CTX c) {
    {   /* 0059d4b4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4b6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4b8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4ba PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4bc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d4be MOV ECX,ESI */
    {   /* 0059d4c0 CALL 0x48c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d4c5u);
        recomp_call(c, 0x48c220u);
    }
    c->eip = 0x59d4c0u; recomp_jump(c, 0x59d4c5u); return;
}
__attribute__((noinline)) void fn_0059d4c5(X86 *RECOMP_CTX c) {
    {   /* 0059d4c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4c6 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d4cb MOV ECX,EDI */
    {   /* 0059d4cd CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d4d2u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d4cdu; recomp_jump(c, 0x59d4d2u); return;
}
__attribute__((noinline)) void fn_0059d4d2(X86 *RECOMP_CTX c) {
    {   /* 0059d4d2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4d4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4d6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4d8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4da PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d4dc MOV ECX,ESI */
    {   /* 0059d4de CALL 0x48c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d4e3u);
        recomp_call(c, 0x48c220u);
    }
    c->eip = 0x59d4deu; recomp_jump(c, 0x59d4e3u); return;
}
__attribute__((noinline)) void fn_0059d4e3(X86 *RECOMP_CTX c) {
    {   /* 0059d4e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4e4 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d4e9 MOV ECX,EDI */
    {   /* 0059d4eb CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d4f0u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d4ebu; recomp_jump(c, 0x59d4f0u); return;
}
__attribute__((noinline)) void fn_0059d4f0(X86 *RECOMP_CTX c) {
    {   /* 0059d4f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4f4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4f6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d4f8 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d4fa MOV ECX,ESI */
    {   /* 0059d4fc CALL 0x48c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d501u);
        recomp_call(c, 0x48c220u);
    }
    c->eip = 0x59d4fcu; recomp_jump(c, 0x59d501u); return;
}
__attribute__((noinline)) void fn_0059d501(X86 *RECOMP_CTX c) {
    {   /* 0059d501 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d502 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d507 MOV ECX,EDI */
    {   /* 0059d509 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d50eu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d509u; recomp_jump(c, 0x59d50eu); return;
}
__attribute__((noinline)) void fn_0059d50e(X86 *RECOMP_CTX c) {
    {   /* 0059d50e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d510 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d512 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d514 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d516 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d518 MOV ECX,ESI */
    {   /* 0059d51a CALL 0x48c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d51fu);
        recomp_call(c, 0x48c220u);
    }
    c->eip = 0x59d51au; recomp_jump(c, 0x59d51fu); return;
}
__attribute__((noinline)) void fn_0059d51f(X86 *RECOMP_CTX c) {
    {   /* 0059d51f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d520 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d525 MOV ECX,EDI */
    {   /* 0059d527 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d52cu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d527u; recomp_jump(c, 0x59d52cu); return;
}
__attribute__((noinline)) void fn_0059d52c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x4cu);  /* 0059d52c LEA EDX,dword ptr [ESP + 0x4c] */
    {   /* 0059d530 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d531 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d536 MOV ECX,EDI */
    {   /* 0059d538 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d53du);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d538u; recomp_jump(c, 0x59d53du); return;
}
__attribute__((noinline)) void fn_0059d53d(X86 *RECOMP_CTX c) {
    {   /* 0059d53d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d53f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d541 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d543 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d545 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d547 MOV ECX,ESI */
    {   /* 0059d549 CALL 0x48c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d54eu);
        recomp_call(c, 0x48c220u);
    }
    c->eip = 0x59d549u; recomp_jump(c, 0x59d54eu); return;
}
__attribute__((noinline)) void fn_0059d54e(X86 *RECOMP_CTX c) {
    {   /* 0059d54e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d54f PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d554 MOV ECX,EDI */
    {   /* 0059d556 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d55bu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d556u; recomp_jump(c, 0x59d55bu); return;
}
__attribute__((noinline)) void fn_0059d55b(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0059d55b FILD dword ptr [ESP + 0x10] */
    {   /* 0059d55f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d560 MOV ECX,EDI */
    {   /* 0059d562 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d565 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d56a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d56fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d56au; recomp_jump(c, 0x59d56fu); return;
}
__attribute__((noinline)) void fn_0059d56f(X86 *RECOMP_CTX c) {
    {   /* 0059d56f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d571 MOV ECX,ESI */
    {   /* 0059d573 CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d578u);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x59d573u; recomp_jump(c, 0x59d578u); return;
}
__attribute__((noinline)) void fn_0059d578(X86 *RECOMP_CTX c) {
    {   /* 0059d578 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059d57a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0059d57c SETNE CL */
    {   /* 0059d57f INC ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0059d580 MOV dword ptr [ESP + 0x10],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0059d584 FILD dword ptr [ESP + 0x10] */
    {   /* 0059d588 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d589 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d58c PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d591 MOV ECX,EDI */
    {   /* 0059d593 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d598u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d593u; recomp_jump(c, 0x59d598u); return;
}
__attribute__((noinline)) void fn_0059d598(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0059d598 FILD dword ptr [ESP + 0x20] */
    {   /* 0059d59c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d59d MOV ECX,EDI */
    {   /* 0059d59f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d5a2 PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d5a7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d5acu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d5a7u; recomp_jump(c, 0x59d5acu); return;
}
__attribute__((noinline)) void fn_0059d5ac(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059d5ac MOV ECX,ESI */
    {   /* 0059d5ae CALL 0x47f240 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d5b3u);
        recomp_call(c, 0x47f240u);
    }
    c->eip = 0x59d5aeu; recomp_jump(c, 0x59d5b3u); return;
}
__attribute__((noinline)) void fn_0059d5b3(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0059d5b3 MOV EBP,EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0059d5b5 MOV dword ptr [ESP + 0x10],EBP */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0059d5b9 FILD dword ptr [ESP + 0x10] */
    {   /* 0059d5bd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d5be MOV ECX,EDI */
    {   /* 0059d5c0 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d5c3 PUSH 0xfba */
        uint32_t v_ = 0xfbau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d5c8 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d5cdu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d5c8u; recomp_jump(c, 0x59d5cdu); return;
}
__attribute__((noinline)) void fn_0059d5cd(X86 *RECOMP_CTX c) {
    {   /* 0059d5cd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d5ce MOV ECX,ESI */
    {   /* 0059d5d0 CALL 0x48c440 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d5d5u);
        recomp_call(c, 0x48c440u);
    }
    c->eip = 0x59d5d0u; recomp_jump(c, 0x59d5d5u); return;
}
__attribute__((noinline)) void fn_0059d5d5(X86 *RECOMP_CTX c) {
    {   /* 0059d5d5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d5d6 PUSH 0xfbb */
        uint32_t v_ = 0xfbbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d5db MOV ECX,EDI */
    {   /* 0059d5dd CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d5e2u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59d5ddu; recomp_jump(c, 0x59d5e2u); return;
}
__attribute__((noinline)) void fn_0059d5e2(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0059d5e2 FILD dword ptr [ESP + 0x18] */
    {   /* 0059d5e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d5e7 MOV ECX,EDI */
    {   /* 0059d5e9 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059d5ec PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d5f1 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d5f6u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d5f1u; recomp_jump(c, 0x59d5f6u); return;
}
__attribute__((noinline)) void fn_0059d5f6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 0059d5f6 MOV ESI,dword ptr [ESP + 0x24] */
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 0059d5fa MOV EAX,dword ptr [ESI + 0x34] */
    {   /* 0059d5fd ADD ESI,0x30 */
        uint32_t a_ = c->r[6], b_ = 0x30u;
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
    {   /* 0059d600 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d602u; recomp_jump(c, 0x59d616u); return; }  /* 0059d602 JE 0x59d616 */
    c->eip = 0x59d602u; recomp_jump(c, 0x59d604u); return;
}
__attribute__((noinline)) void fn_0059d604(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0x8u));  /* 0059d604 MOV EBX,dword ptr [EAX + 0x8] */
    {   /* 0059d607 CMP EDI,EBX */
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
    c->r[1] = (c->r[0] + 0x8u);  /* 0059d609 LEA ECX,dword ptr [EAX + 0x8] */
    c->r[2] = c->r[0];  /* 0059d60c MOV EDX,EAX */
    c->r[0] = rd32(c->r[0]);  /* 0059d60e MOV EAX,dword ptr [EAX] */
    if (c->eflags_zf) { c->eip = 0x59d610u; recomp_jump(c, 0x59d618u); return; }  /* 0059d610 JE 0x59d618 */
    c->eip = 0x59d610u; recomp_jump(c, 0x59d612u); return;
}
__attribute__((noinline)) void fn_0059d612(X86 *RECOMP_CTX c) {
    {   /* 0059d612 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59d614u; recomp_jump(c, 0x59d604u); return; }  /* 0059d614 JNE 0x59d604 */
    c->eip = 0x59d614u; recomp_jump(c, 0x59d616u); return;
}
__attribute__((noinline)) void fn_0059d616(X86 *RECOMP_CTX c) {
    {   /* 0059d616 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x59d616u; recomp_jump(c, 0x59d618u); return;
}
__attribute__((noinline)) void fn_0059d618(X86 *RECOMP_CTX c) {
    {   /* 0059d618 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0059d61a MOV dword ptr [ESP + 0x10],EDX */
    if (c->eflags_zf) { c->eip = 0x59d61eu; recomp_jump(c, 0x59d62cu); return; }  /* 0059d61e JE 0x59d62c */
    c->eip = 0x59d61eu; recomp_jump(c, 0x59d620u); return;
}
__attribute__((noinline)) void fn_0059d620(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 0059d620 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0059d624 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d625 MOV ECX,ESI */
    {   /* 0059d627 CALL 0x6d28b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d62cu);
        recomp_call(c, 0x6d28b0u);
    }
    c->eip = 0x59d627u; recomp_jump(c, 0x59d62cu); return;
}
__attribute__((noinline)) void fn_0059d62c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0059d62c MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0059d62e MOV ECX,ESI */
    {   /* 0059d630 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x59d633u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59d630u; recomp_jump(c, 0x59d633u); return;
}
__attribute__((noinline)) void fn_0059d633(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[7]));  /* 0059d633 MOV dword ptr [EAX + 0x8],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 0059d636 MOV dword ptr [EAX + 0x4],0x0 */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059d63d MOV ECX,dword ptr [ESI + 0x4] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0059d640 MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059d642 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0059d645 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d647u; recomp_jump(c, 0x59d657u); return; }  /* 0059d647 JE 0x59d657 */
    c->eip = 0x59d647u; recomp_jump(c, 0x59d649u); return;
}
__attribute__((noinline)) void fn_0059d649(X86 *RECOMP_CTX c) {
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0059d649 MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0059d64c MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0059d64f INC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->eip = 0x59d652u; recomp_jump(c, 0x59d305u); return;  /* 0059d652 JMP 0x59d305 */
}
__attribute__((noinline)) void fn_0059d657(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0059d657 MOV dword ptr [ESI + 0x8],EAX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0059d65a MOV dword ptr [ESI + 0x4],EAX */
    {   /* 0059d65d INC dword ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->eip = 0x59d660u; recomp_jump(c, 0x59d305u); return;  /* 0059d660 JMP 0x59d305 */
}
__attribute__((noinline)) void fn_0059d670(X86 *RECOMP_CTX c) {
    {   /* 0059d670 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d671 PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d676 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d67bu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59d676u; recomp_jump(c, 0x59d67bu); return;
}
__attribute__((noinline)) void fn_0059d67b(X86 *RECOMP_CTX c) {
    {   /* 0059d67b ADD ESP,0x4 */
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
    {   /* 0059d67e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d680u; recomp_jump(c, 0x59d68au); return; }  /* 0059d680 JE 0x59d68a */
    c->eip = 0x59d680u; recomp_jump(c, 0x59d682u); return;
}
__attribute__((noinline)) void fn_0059d682(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0059d682 MOV EDX,dword ptr [EAX] */
    {   /* 0059d684 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0059d686 MOV ECX,EAX */
    {   /* 0059d688 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x59d68au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59d688u; recomp_jump(c, 0x59d68au); return;
}
__attribute__((noinline)) void fn_0059d68a(X86 *RECOMP_CTX c) {
    {   /* 0059d68a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d68b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d68c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d68e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d690 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d695u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59d690u; recomp_jump(c, 0x59d695u); return;
}
__attribute__((noinline)) void fn_0059d695(X86 *RECOMP_CTX c) {
    {   /* 0059d695 ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 0059d698 MOV ESI,EAX */
    {   /* 0059d69a CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d69fu);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x59d69au; recomp_jump(c, 0x59d69fu); return;
}
__attribute__((noinline)) void fn_0059d69f(X86 *RECOMP_CTX c) {
    {   /* 0059d69f FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[6] + 0x68u));  /* 0059d6a3 MOV ECX,dword ptr [ESI + 0x68] */
    {   /* 0059d6a6 PUSH 0xa28840 */
        uint32_t v_ = 0xa28840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d6ab CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d6b0u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x59d6abu; recomp_jump(c, 0x59d6b0u); return;
}
__attribute__((noinline)) void fn_0059d6b0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059d6b0 MOV ESI,EAX */
    c->r[1] = c->r[6];  /* 0059d6b2 MOV ECX,ESI */
    {   /* 0059d6b4 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d6b9u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59d6b4u; recomp_jump(c, 0x59d6b9u); return;
}
__attribute__((noinline)) void fn_0059d6b9(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0059d6b9 MOV EDI,EAX */
    {   /* 0059d6bb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d6bc PUSH 0xa28840 */
        uint32_t v_ = 0xa28840u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d6c1 CALL 0x577e20 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d6c6u);
        recomp_call(c, 0x577e20u);
    }
    c->eip = 0x59d6c1u; recomp_jump(c, 0x59d6c6u); return;
}
__attribute__((noinline)) void fn_0059d6c6(X86 *RECOMP_CTX c) {
    {   /* 0059d6c6 ADD ESP,0x8 */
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
    {   /* 0059d6c9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d6cbu; recomp_jump(c, 0x59d890u); return; }  /* 0059d6cb JE 0x59d890 */
    c->eip = 0x59d6cbu; recomp_jump(c, 0x59d6d1u); return;
}
__attribute__((noinline)) void fn_0059d6d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0059d6d1 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0059d6d3 MOV ECX,EDI */
    {   /* 0059d6d5 CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x59d6d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59d6d5u; recomp_jump(c, 0x59d6d8u); return;
}
__attribute__((noinline)) void fn_0059d6d8(X86 *RECOMP_CTX c) {
    {   /* 0059d6d8 CMP EAX,0x3ea */
        uint32_t a_ = c->r[0], b_ = 0x3eau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59d6ddu; recomp_jump(c, 0x59d881u); return; }  /* 0059d6dd JNE 0x59d881 */
    c->eip = 0x59d6ddu; recomp_jump(c, 0x59d6e3u); return;
}
__attribute__((noinline)) void fn_0059d6e3(X86 *RECOMP_CTX c) {
    {   /* 0059d6e3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d6e4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d6e6 PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d6eb PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d6f0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d6f2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d6f3 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x59d6f8u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x59d6f3u; recomp_jump(c, 0x59d6f8u); return;
}
__attribute__((noinline)) void fn_0059d6f8(X86 *RECOMP_CTX c) {
    {   /* 0059d6f8 ADD ESP,0x14 */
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
    {   /* 0059d6fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d6fc MOV ECX,EDI */
    {   /* 0059d6fe CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d703u);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x59d6feu; recomp_jump(c, 0x59d703u); return;
}
__attribute__((noinline)) void fn_0059d703(X86 *RECOMP_CTX c) {
    {   /* 0059d703 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d705 PUSH 0xabf5a8 */
        uint32_t v_ = 0xabf5a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d70a PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d70f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d711 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d712 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x59d717u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x59d712u; recomp_jump(c, 0x59d717u); return;
}
__attribute__((noinline)) void fn_0059d717(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0059d717 MOV EBX,EAX */
    c->r[0] = rd32((c->r[3] + 0x2cu));  /* 0059d719 MOV EAX,dword ptr [EBX + 0x2c] */
    {   /* 0059d71c ADD ESP,0x14 */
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
    {   /* 0059d71f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d721u; recomp_jump(c, 0x59d73fu); return; }  /* 0059d721 JE 0x59d73f */
    c->eip = 0x59d721u; recomp_jump(c, 0x59d723u); return;
}
__attribute__((noinline)) void fn_0059d723(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x28u));  /* 0059d723 MOV EAX,dword ptr [EBX + 0x28] */
    {   /* 0059d726 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d728u; recomp_jump(c, 0x59d73fu); return; }  /* 0059d728 JE 0x59d73f */
    c->eip = 0x59d728u; recomp_jump(c, 0x59d72au); return;
}
__attribute__((noinline)) void fn_0059d72a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x30u));  /* 0059d72a MOV EAX,dword ptr [EBX + 0x30] */
    {   /* 0059d72d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d72fu; recomp_jump(c, 0x59d73fu); return; }  /* 0059d72f JE 0x59d73f */
    c->eip = 0x59d72fu; recomp_jump(c, 0x59d731u); return;
}
__attribute__((noinline)) void fn_0059d731(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x34u));  /* 0059d731 MOV EAX,dword ptr [EBX + 0x34] */
    {   /* 0059d734 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d736u; recomp_jump(c, 0x59d73fu); return; }  /* 0059d736 JE 0x59d73f */
    c->eip = 0x59d736u; recomp_jump(c, 0x59d738u); return;
}
__attribute__((noinline)) void fn_0059d738(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x38u));  /* 0059d738 MOV EAX,dword ptr [EBX + 0x38] */
    {   /* 0059d73b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59d73du; recomp_jump(c, 0x59d753u); return; }  /* 0059d73d JNE 0x59d753 */
    c->eip = 0x59d73du; recomp_jump(c, 0x59d73fu); return;
}
__attribute__((noinline)) void fn_0059d73f(X86 *RECOMP_CTX c) {
    {   /* 0059d73f PUSH 0xa287f0 */
        uint32_t v_ = 0xa287f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d744 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d749u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x59d744u; recomp_jump(c, 0x59d749u); return;
}
__attribute__((noinline)) void fn_0059d749(X86 *RECOMP_CTX c) {
    {   /* 0059d749 ADD ESP,0x4 */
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
    {   /* 0059d74c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059d74d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059d74e XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059d750 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059d751 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059d752 RET */
}
__attribute__((noinline)) void fn_0059d753(X86 *RECOMP_CTX c) {
    {   /* 0059d753 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d758 MOV ECX,ESI */
    {   /* 0059d75a CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d75fu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59d75au; recomp_jump(c, 0x59d75fu); return;
}
__attribute__((noinline)) void fn_0059d75f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 0059d75f FLD float ptr [0xa25b74] */
    {   /* 0059d765 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059d767 FNSTSW AX */
    {   /* 0059d769 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x59d76cu; recomp_jump(c, 0x59d789u); return; }  /* 0059d76c JNP 0x59d789 */
    c->eip = 0x59d76cu; recomp_jump(c, 0x59d76eu); return;
}
__attribute__((noinline)) void fn_0059d76e(X86 *RECOMP_CTX c) {
    {   /* 0059d76e PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d773 MOV ECX,ESI */
    {   /* 0059d775 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d77au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59d775u; recomp_jump(c, 0x59d77au); return;
}
__attribute__((noinline)) void fn_0059d77a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 0059d77a FLD float ptr [0xa25b78] */
    {   /* 0059d780 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059d782 FNSTSW AX */
    {   /* 0059d784 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59d787u; recomp_jump(c, 0x59d79au); return; }  /* 0059d787 JP 0x59d79a */
    c->eip = 0x59d787u; recomp_jump(c, 0x59d789u); return;
}
__attribute__((noinline)) void fn_0059d789(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0059d789 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0059d78d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d78e PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d793 MOV ECX,ESI */
    {   /* 0059d795 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d79au);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d795u; recomp_jump(c, 0x59d79au); return;
}
__attribute__((noinline)) void fn_0059d79a(X86 *RECOMP_CTX c) {
    {   /* 0059d79a PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d79f PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d7a4 MOV ECX,ESI */
    {   /* 0059d7a6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d7abu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d7a6u; recomp_jump(c, 0x59d7abu); return;
}
__attribute__((noinline)) void fn_0059d7ab(X86 *RECOMP_CTX c) {
    {   /* 0059d7ab PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d7b0 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d7b5 MOV ECX,ESI */
    {   /* 0059d7b7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d7bcu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d7b7u; recomp_jump(c, 0x59d7bcu); return;
}
__attribute__((noinline)) void fn_0059d7bc(X86 *RECOMP_CTX c) {
    {   /* 0059d7bc PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d7c1 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d7c6 MOV ECX,ESI */
    {   /* 0059d7c8 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d7cdu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d7c8u; recomp_jump(c, 0x59d7cdu); return;
}
__attribute__((noinline)) void fn_0059d7cd(X86 *RECOMP_CTX c) {
    {   /* 0059d7cd PUSH 0xc0000000 */
        uint32_t v_ = 0xc0000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d7d2 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d7d7 MOV ECX,ESI */
    {   /* 0059d7d9 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d7deu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d7d9u; recomp_jump(c, 0x59d7deu); return;
}
__attribute__((noinline)) void fn_0059d7de(X86 *RECOMP_CTX c) {
    {   /* 0059d7de PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d7e0 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d7e5 MOV ECX,ESI */
    {   /* 0059d7e7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d7ecu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d7e7u; recomp_jump(c, 0x59d7ecu); return;
}
__attribute__((noinline)) void fn_0059d7ec(X86 *RECOMP_CTX c) {
    {   /* 0059d7ec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d7ee PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d7f3 MOV ECX,ESI */
    {   /* 0059d7f5 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d7fau);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d7f5u; recomp_jump(c, 0x59d7fau); return;
}
__attribute__((noinline)) void fn_0059d7fa(X86 *RECOMP_CTX c) {
    {   /* 0059d7fa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d7fc PUSH 0xfb5 */
        uint32_t v_ = 0xfb5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d801 MOV ECX,ESI */
    {   /* 0059d803 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d808u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d803u; recomp_jump(c, 0x59d808u); return;
}
__attribute__((noinline)) void fn_0059d808(X86 *RECOMP_CTX c) {
    {   /* 0059d808 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d80a PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d80f MOV ECX,ESI */
    {   /* 0059d811 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d816u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d811u; recomp_jump(c, 0x59d816u); return;
}
__attribute__((noinline)) void fn_0059d816(X86 *RECOMP_CTX c) {
    {   /* 0059d816 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d818 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059d81d MOV ECX,ESI */
    {   /* 0059d81f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d824u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d81fu; recomp_jump(c, 0x59d824u); return;
}
__attribute__((noinline)) void fn_0059d824(X86 *RECOMP_CTX c) {
    {   /* 0059d824 CALL 0x59ceb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d829u);
        recomp_call(c, 0x59ceb0u);
    }
    c->eip = 0x59d824u; recomp_jump(c, 0x59d829u); return;
}
__attribute__((noinline)) void fn_0059d829(X86 *RECOMP_CTX c) {
    {   /* 0059d829 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d82b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8(0xae2c99u, (uint8_t)(0x0u));  /* 0059d82d MOV byte ptr [0xae2c99],0x0 */
    {   /* 0059d834 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d839u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59d834u; recomp_jump(c, 0x59d839u); return;
}
__attribute__((noinline)) void fn_0059d839(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0xbu))) & 0xffu);  /* 0059d839 MOV AL,byte ptr [EAX + 0xb] */
    {   /* 0059d83c ADD ESP,0x8 */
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
    {   /* 0059d83f CMP AL,0xff */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d841u; recomp_jump(c, 0x59d850u); return; }  /* 0059d841 JE 0x59d850 */
    c->eip = 0x59d841u; recomp_jump(c, 0x59d843u); return;
}
__attribute__((noinline)) void fn_0059d843(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[0]);  /* 0059d843 MOVSX EDX,AL */
    {   /* 0059d846 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d848 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0059d849 MOV ECX,EBX */
    {   /* 0059d84b CALL 0x59cc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d850u);
        recomp_call(c, 0x59cc70u);
    }
    c->eip = 0x59d84bu; recomp_jump(c, 0x59d850u); return;
}
__attribute__((noinline)) void fn_0059d850(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x30u));  /* 0059d850 MOV ECX,dword ptr [EBX + 0x30] */
    {   /* 0059d853 PUSH 0xc97423f0 */
        uint32_t v_ = 0xc97423f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d858 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d85d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d862u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d85du; recomp_jump(c, 0x59d862u); return;
}
__attribute__((noinline)) void fn_0059d862(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x30u));  /* 0059d862 MOV ECX,dword ptr [EBX + 0x30] */
    {   /* 0059d865 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d867 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d86c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d871u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59d86cu; recomp_jump(c, 0x59d871u); return;
}
__attribute__((noinline)) void fn_0059d871(X86 *RECOMP_CTX c) {
    {   /* 0059d871 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d873 MOV ECX,EDI */
    {   /* 0059d875 CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d87au);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x59d875u; recomp_jump(c, 0x59d87au); return;
}
__attribute__((noinline)) void fn_0059d87a(X86 *RECOMP_CTX c) {
    {   /* 0059d87a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059d87b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0059d87c MOV EAX,ESI */
    {   /* 0059d87e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059d87f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059d880 RET */
}
__attribute__((noinline)) void fn_0059d881(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0059d881 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0059d884 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d886u; recomp_jump(c, 0x59d890u); return; }  /* 0059d886 JE 0x59d890 */
    c->eip = 0x59d886u; recomp_jump(c, 0x59d888u); return;
}
__attribute__((noinline)) void fn_0059d888(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0059d888 MOV EAX,dword ptr [EDI] */
    {   /* 0059d88a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059d88c MOV ECX,EDI */
    {   /* 0059d88e CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x59d890u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59d88eu; recomp_jump(c, 0x59d890u); return;
}
__attribute__((noinline)) void fn_0059d890(X86 *RECOMP_CTX c) {
    {   /* 0059d890 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059d891 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059d893 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059d894 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059d895 RET */
}
__attribute__((noinline)) void fn_0059d8a0(X86 *RECOMP_CTX c) {
    {   /* 0059d8a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d8a1 PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d8a6 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d8abu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59d8a6u; recomp_jump(c, 0x59d8abu); return;
}
__attribute__((noinline)) void fn_0059d8ab(X86 *RECOMP_CTX c) {
    {   /* 0059d8ab ADD ESP,0x4 */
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
    {   /* 0059d8ae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d8b0u; recomp_jump(c, 0x59da10u); return; }  /* 0059d8b0 JE 0x59da10 */
    c->eip = 0x59d8b0u; recomp_jump(c, 0x59d8b6u); return;
}
__attribute__((noinline)) void fn_0059d8b6(X86 *RECOMP_CTX c) {
    {   /* 0059d8b6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0059d8b7 MOV ECX,EAX */
    {   /* 0059d8b9 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d8beu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59d8b9u; recomp_jump(c, 0x59d8beu); return;
}
__attribute__((noinline)) void fn_0059d8be(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0059d8be MOV EBX,EAX */
    {   /* 0059d8c0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d8c2u; recomp_jump(c, 0x59da0fu); return; }  /* 0059d8c2 JE 0x59da0f */
    c->eip = 0x59d8c2u; recomp_jump(c, 0x59d8c8u); return;
}
__attribute__((noinline)) void fn_0059d8c8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x50u));  /* 0059d8c8 MOV ECX,dword ptr [EBX + 0x50] */
    {   /* 0059d8cb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d8cdu; recomp_jump(c, 0x59da0fu); return; }  /* 0059d8cd JE 0x59da0f */
    c->eip = 0x59d8cdu; recomp_jump(c, 0x59d8d3u); return;
}
__attribute__((noinline)) void fn_0059d8d3(X86 *RECOMP_CTX c) {
    {   /* 0059d8d3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d8d4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d8d5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d8d6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d8d8 CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d8ddu);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x59d8d8u; recomp_jump(c, 0x59d8ddu); return;
}
__attribute__((noinline)) void fn_0059d8dd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x50u));  /* 0059d8dd MOV EAX,dword ptr [EBX + 0x50] */
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 0059d8e0 MOV ESI,dword ptr [EAX + 0x8] */
    c->r[0] = rd32(c->r[0]);  /* 0059d8e3 MOV EAX,dword ptr [EAX] */
    c->r[2] = rd32(0xabf5a4u);  /* 0059d8e5 MOV EDX,dword ptr [0xabf5a4] */
    {   /* 0059d8eb XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059d8ed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0059d8ef MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x59d8f3u; recomp_jump(c, 0x59d99bu); return; }  /* 0059d8f3 JE 0x59d99b */
    c->eip = 0x59d8f3u; recomp_jump(c, 0x59d8f9u); return;
}
__attribute__((noinline)) void fn_0059d8f9(X86 *RECOMP_CTX c) {
    {   /* 0059d8f9 CMP EDX,0x1 */
        uint32_t a_ = c->r[2], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59d8fcu; recomp_jump(c, 0x59d927u); return; }  /* 0059d8fc JNE 0x59d927 */
    c->eip = 0x59d8fcu; recomp_jump(c, 0x59d8feu); return;
}
__attribute__((noinline)) void fn_0059d8fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x50u));  /* 0059d8fe MOV EAX,dword ptr [EBX + 0x50] */
    c->r[1] = rd32(c->r[0]);  /* 0059d901 MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32(c->r[1]);  /* 0059d903 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0059d905 MOV EAX,dword ptr [EAX + 0x8] */
    c->r[1] = rd32(0xad51d4u);  /* 0059d908 MOV ECX,dword ptr [0xad51d4] */
    c->r[7] = rd32(c->r[1]);  /* 0059d90e MOV EDI,dword ptr [ECX] */
    {   /* 0059d910 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[4] + 0x1cu);  /* 0059d911 LEA EBX,dword ptr [ESP + 0x1c] */
    {   /* 0059d915 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d916 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d918 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d919 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d91a CALL dword ptr [EDI + 0x2c8] */
        uint32_t t_ = rd32((c->r[7] + 0x2c8u));
        c->r[4] -= 4; wr32(c->r[4], 0x59d920u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59d91au; recomp_jump(c, 0x59d920u); return;
}
__attribute__((noinline)) void fn_0059d920(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0059d920 MOV EBP,EAX */
    c->eip = 0x59d922u; recomp_jump(c, 0x59d9c2u); return;  /* 0059d922 JMP 0x59d9c2 */
}
__attribute__((noinline)) void fn_0059d927(X86 *RECOMP_CTX c) {
    {   /* 0059d927 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d929u; recomp_jump(c, 0x59d99bu); return; }  /* 0059d929 JE 0x59d99b */
    c->eip = 0x59d929u; recomp_jump(c, 0x59d92bu); return;
}
__attribute__((noinline)) void fn_0059d92b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0059d92b MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0059d92e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59d930u; recomp_jump(c, 0x59d937u); return; }  /* 0059d930 JNE 0x59d937 */
    c->eip = 0x59d930u; recomp_jump(c, 0x59d932u); return;
}
__attribute__((noinline)) void fn_0059d932(X86 *RECOMP_CTX c) {
    {   /* 0059d932 CMP dword ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x59d935u; recomp_jump(c, 0x59d99bu); return; }  /* 0059d935 JE 0x59d99b */
    c->eip = 0x59d935u; recomp_jump(c, 0x59d937u); return;
}
__attribute__((noinline)) void fn_0059d937(X86 *RECOMP_CTX c) {
    {   /* 0059d937 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 0059d939 MOV ESI,EAX */
    if (c->eflags_zf) { c->eip = 0x59d93bu; recomp_jump(c, 0x59d9beu); return; }  /* 0059d93b JE 0x59d9be */
    c->eip = 0x59d93bu; recomp_jump(c, 0x59d941u); return;
}
__attribute__((noinline)) void fn_0059d941(X86 *RECOMP_CTX c) {
    {   /* 0059d941 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d943u; recomp_jump(c, 0x59d99bu); return; }  /* 0059d943 JE 0x59d99b */
    c->eip = 0x59d943u; recomp_jump(c, 0x59d945u); return;
}
__attribute__((noinline)) void fn_0059d945(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0059d945 MOV ECX,dword ptr [ESI] */
    {   /* 0059d947 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d949u; recomp_jump(c, 0x59d99bu); return; }  /* 0059d949 JE 0x59d99b */
    c->eip = 0x59d949u; recomp_jump(c, 0x59d94bu); return;
}
__attribute__((noinline)) void fn_0059d94b(X86 *RECOMP_CTX c) {
    {   /* 0059d94b CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d950u);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x59d94bu; recomp_jump(c, 0x59d950u); return;
}
__attribute__((noinline)) void fn_0059d950(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0059d950 MOV ECX,dword ptr [ESI] */
    c->r[7] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 0059d952 MOVSX EDI,AX */
    {   /* 0059d955 CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d95au);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x59d955u; recomp_jump(c, 0x59d95au); return;
}
__attribute__((noinline)) void fn_0059d95a(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 0059d95a MOVSX EDX,AX */
    c->r[0] = rd32(0xabf5a4u);  /* 0059d95d MOV EAX,dword ptr [0xabf5a4] */
    {   /* 0059d962 CMP EAX,EDX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59d964u; recomp_jump(c, 0x59d968u); return; }  /* 0059d964 JGE 0x59d968 */
    c->eip = 0x59d964u; recomp_jump(c, 0x59d966u); return;
}
__attribute__((noinline)) void fn_0059d966(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0059d966 MOV EDI,EAX */
    c->eip = 0x59d966u; recomp_jump(c, 0x59d968u); return;
}
__attribute__((noinline)) void fn_0059d968(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059d968 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 0059d96e MOV EAX,dword ptr [ECX] */
    {   /* 0059d970 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0059d972 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0059d976 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32(c->r[6]);  /* 0059d977 MOV EDX,dword ptr [ESI] */
    {   /* 0059d979 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d97a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[3] + 0x50u));  /* 0059d97b MOV EDX,dword ptr [EBX + 0x50] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0059d97e MOV EDX,dword ptr [EDX + 0x8] */
    {   /* 0059d981 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d982 CALL dword ptr [EAX + 0x2c8] */
        uint32_t t_ = rd32((c->r[0] + 0x2c8u));
        c->r[4] -= 4; wr32(c->r[4], 0x59d988u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59d982u; recomp_jump(c, 0x59d988u); return;
}
__attribute__((noinline)) void fn_0059d988(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xabf5a4u);  /* 0059d988 MOV EDX,dword ptr [0xabf5a4] */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0059d98e MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0059d991 SUB EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    wr32(0xabf5a4u, (uint32_t)(c->r[2]));  /* 0059d993 MOV dword ptr [0xabf5a4],EDX */
    if (!c->eflags_zf) { c->eip = 0x59d999u; recomp_jump(c, 0x59d941u); return; }  /* 0059d999 JNE 0x59d941 */
    c->eip = 0x59d999u; recomp_jump(c, 0x59d99bu); return;
}
__attribute__((noinline)) void fn_0059d99b(X86 *RECOMP_CTX c) {
    {   /* 0059d99b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59d99du; recomp_jump(c, 0x59d9beu); return; }  /* 0059d99d JLE 0x59d9be */
    c->eip = 0x59d99du; recomp_jump(c, 0x59d99fu); return;
}
__attribute__((noinline)) void fn_0059d99f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059d99f MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 0059d9a5 MOV EAX,dword ptr [ECX] */
    {   /* 0059d9a7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[4] + 0x1cu);  /* 0059d9a9 LEA ESI,dword ptr [ESP + 0x1c] */
    {   /* 0059d9ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d9ae PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[3] + 0x50u));  /* 0059d9af MOV EDX,dword ptr [EBX + 0x50] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0059d9b2 MOV EDX,dword ptr [EDX + 0x8] */
    {   /* 0059d9b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d9b7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d9b8 CALL dword ptr [EAX + 0x2c8] */
        uint32_t t_ = rd32((c->r[0] + 0x2c8u));
        c->r[4] -= 4; wr32(c->r[4], 0x59d9beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59d9b8u; recomp_jump(c, 0x59d9beu); return;
}
__attribute__((noinline)) void fn_0059d9be(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0059d9be MOV ESI,dword ptr [ESP + 0x10] */
    c->eip = 0x59d9beu; recomp_jump(c, 0x59d9c2u); return;
}
__attribute__((noinline)) void fn_0059d9c2(X86 *RECOMP_CTX c) {
    {   /* 0059d9c2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d9c4u; recomp_jump(c, 0x59d9efu); return; }  /* 0059d9c4 JE 0x59d9ef */
    c->eip = 0x59d9c4u; recomp_jump(c, 0x59d9c6u); return;
}
__attribute__((noinline)) void fn_0059d9c6(X86 *RECOMP_CTX c) {
    {   /* 0059d9c6 CMP byte ptr [ESI + 0x4],0x22 */
        uint32_t ad_ = (c->r[6] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x22u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59d9cau; recomp_jump(c, 0x59d9efu); return; }  /* 0059d9ca JNE 0x59d9ef */
    c->eip = 0x59d9cau; recomp_jump(c, 0x59d9ccu); return;
}
__attribute__((noinline)) void fn_0059d9cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae3ec0u);  /* 0059d9cc MOV EAX,dword ptr [0xae3ec0] */
    {   /* 0059d9d1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59d9d3u; recomp_jump(c, 0x59d9efu); return; }  /* 0059d9d3 JLE 0x59d9ef */
    c->eip = 0x59d9d3u; recomp_jump(c, 0x59d9d5u); return;
}
__attribute__((noinline)) void fn_0059d9d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0059d9d5 MOV EAX,dword ptr [0xad51d4] */
    c->r[1] = rd32(0xabf5a4u);  /* 0059d9da MOV ECX,dword ptr [0xabf5a4] */
    {   /* 0059d9e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d9e2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d9e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d9e5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d9e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059d9e7 CALL 0x5f9720 */
        c->r[4] -= 4; wr32(c->r[4], 0x59d9ecu);
        recomp_call(c, 0x5f9720u);
    }
    c->eip = 0x59d9e7u; recomp_jump(c, 0x59d9ecu); return;
}
__attribute__((noinline)) void fn_0059d9ec(X86 *RECOMP_CTX c) {
    {   /* 0059d9ec ADD ESP,0x14 */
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
    c->eip = 0x59d9ecu; recomp_jump(c, 0x59d9efu); return;
}
__attribute__((noinline)) void fn_0059d9ef(X86 *RECOMP_CTX c) {
    {   /* 0059d9ef TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d9f1u; recomp_jump(c, 0x59da07u); return; }  /* 0059d9f1 JE 0x59da07 */
    c->eip = 0x59d9f1u; recomp_jump(c, 0x59d9f3u); return;
}
__attribute__((noinline)) void fn_0059d9f3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x24u))) & 0xffu);  /* 0059d9f3 MOV AL,byte ptr [ESP + 0x24] */
    {   /* 0059d9f7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59d9f9u; recomp_jump(c, 0x59da07u); return; }  /* 0059d9f9 JE 0x59da07 */
    c->eip = 0x59d9f9u; recomp_jump(c, 0x59d9fbu); return;
}
__attribute__((noinline)) void fn_0059d9fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059d9fb MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059da01 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059da02 CALL 0x657990 */
        c->r[4] -= 4; wr32(c->r[4], 0x59da07u);
        recomp_call(c, 0x657990u);
    }
    c->eip = 0x59da02u; recomp_jump(c, 0x59da07u); return;
}
__attribute__((noinline)) void fn_0059da07(X86 *RECOMP_CTX c) {
    {   /* 0059da07 CALL 0x59ceb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59da0cu);
        recomp_call(c, 0x59ceb0u);
    }
    c->eip = 0x59da07u; recomp_jump(c, 0x59da0cu); return;
}
__attribute__((noinline)) void fn_0059da0c(X86 *RECOMP_CTX c) {
    {   /* 0059da0c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059da0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059da0e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x59da0eu; recomp_jump(c, 0x59da0fu); return;
}
__attribute__((noinline)) void fn_0059da0f(X86 *RECOMP_CTX c) {
    {   /* 0059da0f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x59da0fu; recomp_jump(c, 0x59da10u); return;
}
__attribute__((noinline)) void fn_0059da10(X86 *RECOMP_CTX c) {
    {   /* 0059da10 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059da11 RET */
}
__attribute__((noinline)) void fn_0059da20(X86 *RECOMP_CTX c) {
    {   /* 0059da20 SUB ESP,0xc */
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
    {   /* 0059da23 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059da24 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059da26 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059da28 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59da2du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59da28u; recomp_jump(c, 0x59da2du); return;
}
__attribute__((noinline)) void fn_0059da2d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x88u));  /* 0059da2d MOV ECX,dword ptr [EAX + 0x88] */
    {   /* 0059da33 ADD ESP,0x8 */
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
    {   /* 0059da36 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59da38u; recomp_jump(c, 0x59da46u); return; }  /* 0059da38 JNE 0x59da46 */
    c->eip = 0x59da38u; recomp_jump(c, 0x59da3au); return;
}
__attribute__((noinline)) void fn_0059da3a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0059da3a MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0059da3e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59da40u; recomp_jump(c, 0x59dc0du); return; }  /* 0059da40 JE 0x59dc0d */
    c->eip = 0x59da40u; recomp_jump(c, 0x59da46u); return;
}
__attribute__((noinline)) void fn_0059da46(X86 *RECOMP_CTX c) {
    {   /* 0059da46 PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059da4b CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59da50u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59da4bu; recomp_jump(c, 0x59da50u); return;
}
__attribute__((noinline)) void fn_0059da50(X86 *RECOMP_CTX c) {
    {   /* 0059da50 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59da55u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59da50u; recomp_jump(c, 0x59da55u); return;
}
__attribute__((noinline)) void fn_0059da55(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059da55 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059da5b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059da5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059da5e CALL 0x4cecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59da63u);
        recomp_call(c, 0x4cecc0u);
    }
    c->eip = 0x59da5eu; recomp_jump(c, 0x59da63u); return;
}
__attribute__((noinline)) void fn_0059da63(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059da63 MOV ESI,EAX */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0059da65 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 0059da68 MOV EAX,dword ptr [ECX] */
    {   /* 0059da6a CALL dword ptr [EAX + 0x78] */
        uint32_t t_ = rd32((c->r[0] + 0x78u));
        c->r[4] -= 4; wr32(c->r[4], 0x59da6du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59da6au; recomp_jump(c, 0x59da6du); return;
}
__attribute__((noinline)) void fn_0059da6d(X86 *RECOMP_CTX c) {
    {   /* 0059da6d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59da6fu; recomp_jump(c, 0x59da7cu); return; }  /* 0059da6f JE 0x59da7c */
    c->eip = 0x59da6fu; recomp_jump(c, 0x59da71u); return;
}
__attribute__((noinline)) void fn_0059da71(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadeb20u);  /* 0059da71 MOV ECX,dword ptr [0xadeb20] */
    c->eip = 0x59da77u; recomp_jump(c, 0x59dbfbu); return;  /* 0059da77 JMP 0x59dbfb */
}
__attribute__((noinline)) void fn_0059da7c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059da7c MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059da82 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x59da87u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x59da82u; recomp_jump(c, 0x59da87u); return;
}
__attribute__((noinline)) void fn_0059da87(X86 *RECOMP_CTX c) {
    {   /* 0059da87 CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x59da8au; recomp_jump(c, 0x59dab6u); return; }  /* 0059da8a JE 0x59dab6 */
    c->eip = 0x59da8au; recomp_jump(c, 0x59da8cu); return;
}
__attribute__((noinline)) void fn_0059da8c(X86 *RECOMP_CTX c) {
    {   /* 0059da8c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059da8e MOV ECX,ESI */
    {   /* 0059da90 CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59da95u);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x59da90u; recomp_jump(c, 0x59da95u); return;
}
__attribute__((noinline)) void fn_0059da95(X86 *RECOMP_CTX c) {
    {   /* 0059da95 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59da97u; recomp_jump(c, 0x59dab6u); return; }  /* 0059da97 JE 0x59dab6 */
    c->eip = 0x59da97u; recomp_jump(c, 0x59da99u); return;
}
__attribute__((noinline)) void fn_0059da99(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xaded78u);  /* 0059da99 MOV EDX,dword ptr [0xaded78] */
    {   /* 0059da9f PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059daa4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059daa6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059daa8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059daa9 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x59daaeu);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x59daa9u; recomp_jump(c, 0x59daaeu); return;
}
__attribute__((noinline)) void fn_0059daae(X86 *RECOMP_CTX c) {
    {   /* 0059daae ADD ESP,0x10 */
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
    {   /* 0059dab1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059dab2 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059dab5 RET */
}
__attribute__((noinline)) void fn_0059dab6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0059dab6 MOV EAX,dword ptr [ESI] */
    {   /* 0059dab8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59dabau; recomp_jump(c, 0x59dae7u); return; }  /* 0059daba JE 0x59dae7 */
    c->eip = 0x59dabau; recomp_jump(c, 0x59dabcu); return;
}
__attribute__((noinline)) void fn_0059dabc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0059dabc MOV EAX,dword ptr [EAX] */
    {   /* 0059dabe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59dac0u; recomp_jump(c, 0x59dae7u); return; }  /* 0059dac0 JE 0x59dae7 */
    c->eip = 0x59dac0u; recomp_jump(c, 0x59dac2u); return;
}
__attribute__((noinline)) void fn_0059dac2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0059dac2 MOV ECX,EAX */
    {   /* 0059dac4 CALL 0x41d4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dac9u);
        recomp_call(c, 0x41d4d0u);
    }
    c->eip = 0x59dac4u; recomp_jump(c, 0x59dac9u); return;
}
__attribute__((noinline)) void fn_0059dac9(X86 *RECOMP_CTX c) {
    {   /* 0059dac9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59dacbu; recomp_jump(c, 0x59dae7u); return; }  /* 0059dacb JE 0x59dae7 */
    c->eip = 0x59dacbu; recomp_jump(c, 0x59dacdu); return;
}
__attribute__((noinline)) void fn_0059dacd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0059dacd MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32(c->r[0]);  /* 0059dacf MOV ECX,dword ptr [EAX] */
    {   /* 0059dad1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dad3 CALL 0x41d4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dad8u);
        recomp_call(c, 0x41d4a0u);
    }
    c->eip = 0x59dad3u; recomp_jump(c, 0x59dad8u); return;
}
__attribute__((noinline)) void fn_0059dad8(X86 *RECOMP_CTX c) {
    {   /* 0059dad8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59dadau; recomp_jump(c, 0x59dae7u); return; }  /* 0059dada JE 0x59dae7 */
    c->eip = 0x59dadau; recomp_jump(c, 0x59dadcu); return;
}
__attribute__((noinline)) void fn_0059dadc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadef98u);  /* 0059dadc MOV ECX,dword ptr [0xadef98] */
    c->eip = 0x59dae2u; recomp_jump(c, 0x59dbfbu); return;  /* 0059dae2 JMP 0x59dbfb */
}
__attribute__((noinline)) void fn_0059dae7(X86 *RECOMP_CTX c) {
    {   /* 0059dae7 PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059daec CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59daf1u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59daecu; recomp_jump(c, 0x59daf1u); return;
}
__attribute__((noinline)) void fn_0059daf1(X86 *RECOMP_CTX c) {
    {   /* 0059daf1 ADD ESP,0x4 */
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
    {   /* 0059daf4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59daf6u; recomp_jump(c, 0x59dc0du); return; }  /* 0059daf6 JE 0x59dc0d */
    c->eip = 0x59daf6u; recomp_jump(c, 0x59dafcu); return;
}
__attribute__((noinline)) void fn_0059dafc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0059dafc MOV ECX,EAX */
    {   /* 0059dafe CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59db03u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59dafeu; recomp_jump(c, 0x59db03u); return;
}
__attribute__((noinline)) void fn_0059db03(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x50u), (uint32_t)(c->r[6]));  /* 0059db03 MOV dword ptr [EAX + 0x50],ESI */
    c->r[1] = rd32(0xad51d4u);  /* 0059db06 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059db0c CALL 0x646760 */
        c->r[4] -= 4; wr32(c->r[4], 0x59db11u);
        recomp_call(c, 0x646760u);
    }
    c->eip = 0x59db0cu; recomp_jump(c, 0x59db11u); return;
}
__attribute__((noinline)) void fn_0059db11(X86 *RECOMP_CTX c) {
    {   /* 0059db11 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59db13u; recomp_jump(c, 0x59db32u); return; }  /* 0059db13 JE 0x59db32 */
    c->eip = 0x59db13u; recomp_jump(c, 0x59db15u); return;
}
__attribute__((noinline)) void fn_0059db15(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf4b8u);  /* 0059db15 MOV EDX,dword ptr [0xadf4b8] */
    {   /* 0059db1b PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db20 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db22 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db24 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db25 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x59db2au);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x59db25u; recomp_jump(c, 0x59db2au); return;
}
__attribute__((noinline)) void fn_0059db2a(X86 *RECOMP_CTX c) {
    {   /* 0059db2a ADD ESP,0x10 */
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
    {   /* 0059db2d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059db2e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059db31 RET */
}
__attribute__((noinline)) void fn_0059db32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0059db32 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0059db35 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db37 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 0059db39 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0059db3d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 0059db3e MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059db44 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db45 CALL 0x65b270 */
        c->r[4] -= 4; wr32(c->r[4], 0x59db4au);
        recomp_call(c, 0x65b270u);
    }
    c->eip = 0x59db45u; recomp_jump(c, 0x59db4au); return;
}
__attribute__((noinline)) void fn_0059db4a(X86 *RECOMP_CTX c) {
    {   /* 0059db4a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59db4cu; recomp_jump(c, 0x59dbf5u); return; }  /* 0059db4c JE 0x59dbf5 */
    c->eip = 0x59db4cu; recomp_jump(c, 0x59db52u); return;
}
__attribute__((noinline)) void fn_0059db52(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059db52 MOV ECX,ESI */
    wr8(0xae2c9au, (uint8_t)(0x1u));  /* 0059db54 MOV byte ptr [0xae2c9a],0x1 */
    {   /* 0059db5b CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x59db60u);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x59db5bu; recomp_jump(c, 0x59db60u); return;
}
__attribute__((noinline)) void fn_0059db60(X86 *RECOMP_CTX c) {
    {   /* 0059db60 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db62 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db64 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db66 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xabf5a4u, (uint32_t)(c->r[0]));  /* 0059db68 MOV dword ptr [0xabf5a4],EAX */
    {   /* 0059db6d CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59db72u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59db6du; recomp_jump(c, 0x59db72u); return;
}
__attribute__((noinline)) void fn_0059db72(X86 *RECOMP_CTX c) {
    {   /* 0059db72 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0059db75 MOV ECX,EAX */
    {   /* 0059db77 CALL 0x5708e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59db7cu);
        recomp_call(c, 0x5708e0u);
    }
    c->eip = 0x59db77u; recomp_jump(c, 0x59db7cu); return;
}
__attribute__((noinline)) void fn_0059db7c(X86 *RECOMP_CTX c) {
    {   /* 0059db7c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db7e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db80 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59db85u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59db80u; recomp_jump(c, 0x59db85u); return;
}
__attribute__((noinline)) void fn_0059db85(X86 *RECOMP_CTX c) {
    {   /* 0059db85 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0059db88 MOV ECX,EAX */
    {   /* 0059db8a CALL 0x5772c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59db8fu);
        recomp_call(c, 0x5772c0u);
    }
    c->eip = 0x59db8au; recomp_jump(c, 0x59db8fu); return;
}
__attribute__((noinline)) void fn_0059db8f(X86 *RECOMP_CTX c) {
    {   /* 0059db8f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db91 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059db93 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59db98u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59db93u; recomp_jump(c, 0x59db98u); return;
}
__attribute__((noinline)) void fn_0059db98(X86 *RECOMP_CTX c) {
    {   /* 0059db98 ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0059db9b MOV ECX,EAX */
    {   /* 0059db9d CALL 0x5756b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dba2u);
        recomp_call(c, 0x5756b0u);
    }
    c->eip = 0x59db9du; recomp_jump(c, 0x59dba2u); return;
}
__attribute__((noinline)) void fn_0059dba2(X86 *RECOMP_CTX c) {
    {   /* 0059dba2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dba4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dba6 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dbabu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59dba6u; recomp_jump(c, 0x59dbabu); return;
}
__attribute__((noinline)) void fn_0059dbab(X86 *RECOMP_CTX c) {
    {   /* 0059dbab ADD ESP,0x8 */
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
    c->r[1] = c->r[0];  /* 0059dbae MOV ECX,EAX */
    {   /* 0059dbb0 CALL 0x5773a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dbb5u);
        recomp_call(c, 0x5773a0u);
    }
    c->eip = 0x59dbb0u; recomp_jump(c, 0x59dbb5u); return;
}
__attribute__((noinline)) void fn_0059dbb5(X86 *RECOMP_CTX c) {
    {   /* 0059dbb5 CALL 0x56feb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dbbau);
        recomp_call(c, 0x56feb0u);
    }
    c->eip = 0x59dbb5u; recomp_jump(c, 0x59dbbau); return;
}
__attribute__((noinline)) void fn_0059dbba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0059dbba MOV EAX,dword ptr [ESP + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0059dbbe MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0059dbc2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dbc4 SUB ESP,0xc */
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
    c->r[2] = c->r[4];  /* 0059dbc7 MOV EDX,ESP */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0059dbc9 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0059dbcb MOV EAX,dword ptr [ESP + 0x1c] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0059dbcf MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0059dbd2 MOV dword ptr [EDX + 0x8],EAX */
    {   /* 0059dbd5 CALL 0x59d8a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dbdau);
        recomp_call(c, 0x59d8a0u);
    }
    c->eip = 0x59dbd5u; recomp_jump(c, 0x59dbdau); return;
}
__attribute__((noinline)) void fn_0059dbda(X86 *RECOMP_CTX c) {
    {   /* 0059dbda PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dbdc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dbde CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dbe3u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59dbdeu; recomp_jump(c, 0x59dbe3u); return;
}
__attribute__((noinline)) void fn_0059dbe3(X86 *RECOMP_CTX c) {
    {   /* 0059dbe3 ADD ESP,0x18 */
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
    wr32((c->r[0] + 0x90u), (uint32_t)(0x1u));  /* 0059dbe6 MOV dword ptr [EAX + 0x90],0x1 */
    {   /* 0059dbf0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059dbf1 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059dbf4 RET */
}
__attribute__((noinline)) void fn_0059dbf5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadf928u);  /* 0059dbf5 MOV ECX,dword ptr [0xadf928] */
    c->eip = 0x59dbf5u; recomp_jump(c, 0x59dbfbu); return;
}
__attribute__((noinline)) void fn_0059dbfb(X86 *RECOMP_CTX c) {
    {   /* 0059dbfb PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dc00 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dc02 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dc04 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dc05 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dc0au);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x59dc05u; recomp_jump(c, 0x59dc0au); return;
}
__attribute__((noinline)) void fn_0059dc0a(X86 *RECOMP_CTX c) {
    {   /* 0059dc0a ADD ESP,0x10 */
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
    c->eip = 0x59dc0au; recomp_jump(c, 0x59dc0du); return;
}
__attribute__((noinline)) void fn_0059dc0d(X86 *RECOMP_CTX c) {
    {   /* 0059dc0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059dc0e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059dc11 RET */
}
__attribute__((noinline)) void fn_0059dc20(X86 *RECOMP_CTX c) {
    {   /* 0059dc20 SUB ESP,0xc */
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
    {   /* 0059dc23 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dc24 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dc25 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dc26 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dc27 PUSH 0x416 */
        uint32_t v_ = 0x416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0059dc2c MOV EBX,ECX */
    {   /* 0059dc2e CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dc33u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59dc2eu; recomp_jump(c, 0x59dc33u); return;
}
__attribute__((noinline)) void fn_0059dc33(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 0059dc33 MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 0059dc37 ADD ESP,0x4 */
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
    {   /* 0059dc3a CMP EDI,0x1 */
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
    c->r[5] = c->r[0];  /* 0059dc3d MOV EBP,EAX */
    wr8(0xae2c99u, (uint8_t)(0x0u));  /* 0059dc3f MOV byte ptr [0xae2c99],0x0 */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59dc46u; recomp_jump(c, 0x59dc64u); return; }  /* 0059dc46 JL 0x59dc64 */
    c->eip = 0x59dc46u; recomp_jump(c, 0x59dc48u); return;
}
__attribute__((noinline)) void fn_0059dc48(X86 *RECOMP_CTX c) {
    {   /* 0059dc48 CMP EDI,0x5 */
        uint32_t a_ = c->r[7], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x59dc4bu; recomp_jump(c, 0x59dc64u); return; }  /* 0059dc4b JG 0x59dc64 */
    c->eip = 0x59dc4bu; recomp_jump(c, 0x59dc4du); return;
}
__attribute__((noinline)) void fn_0059dc4d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0059dc4d MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0059dc51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dc52 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0059dc53 MOV ECX,EBX */
    {   /* 0059dc55 CALL 0x59cc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dc5au);
        recomp_call(c, 0x59cc70u);
    }
    c->eip = 0x59dc55u; recomp_jump(c, 0x59dc5au); return;
}
__attribute__((noinline)) void fn_0059dc5a(X86 *RECOMP_CTX c) {
    {   /* 0059dc5a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059dc5b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059dc5c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059dc5d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059dc5e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059dc61 RET 0x8 */
}
__attribute__((noinline)) void fn_0059dc64(X86 *RECOMP_CTX c) {
    {   /* 0059dc64 CMP EDI,0x7 */
        uint32_t a_ = c->r[7], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59dc67u; recomp_jump(c, 0x59e38bu); return; }  /* 0059dc67 JE 0x59e38b */
    c->eip = 0x59dc67u; recomp_jump(c, 0x59dc6du); return;
}
__attribute__((noinline)) void fn_0059dc6d(X86 *RECOMP_CTX c) {
    {   /* 0059dc6d CMP EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59dc70u; recomp_jump(c, 0x59e38bu); return; }  /* 0059dc70 JE 0x59e38b */
    c->eip = 0x59dc70u; recomp_jump(c, 0x59dc76u); return;
}
__attribute__((noinline)) void fn_0059dc76(X86 *RECOMP_CTX c) {
    {   /* 0059dc76 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59dc78u; recomp_jump(c, 0x59dd44u); return; }  /* 0059dc78 JE 0x59dd44 */
    c->eip = 0x59dc78u; recomp_jump(c, 0x59dc7eu); return;
}
__attribute__((noinline)) void fn_0059dc7e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae32a5u)) & 0xffu);  /* 0059dc7e MOV AL,byte ptr [0xae32a5] */
    {   /* 0059dc83 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59dc85u; recomp_jump(c, 0x59dd44u); return; }  /* 0059dc85 JE 0x59dd44 */
    c->eip = 0x59dc85u; recomp_jump(c, 0x59dc8bu); return;
}
__attribute__((noinline)) void fn_0059dc8b(X86 *RECOMP_CTX c) {
    {   /* 0059dc8b CMP EDI,0x3e9 */
        uint32_t a_ = c->r[7], b_ = 0x3e9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59dc91u; recomp_jump(c, 0x59dd44u); return; }  /* 0059dc91 JL 0x59dd44 */
    c->eip = 0x59dc91u; recomp_jump(c, 0x59dc97u); return;
}
__attribute__((noinline)) void fn_0059dc97(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0059dc97 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0059dc9b PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dca0 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dca5u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59dca0u; recomp_jump(c, 0x59dca5u); return;
}
__attribute__((noinline)) void fn_0059dca5(X86 *RECOMP_CTX c) {
    {   /* 0059dca5 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dcaau);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59dca5u; recomp_jump(c, 0x59dcaau); return;
}
__attribute__((noinline)) void fn_0059dcaa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059dcaa MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059dcb0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dcb2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dcb3 CALL 0x4cecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dcb8u);
        recomp_call(c, 0x4cecc0u);
    }
    c->eip = 0x59dcb3u; recomp_jump(c, 0x59dcb8u); return;
}
__attribute__((noinline)) void fn_0059dcb8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059dcb8 MOV ESI,EAX */
    {   /* 0059dcba TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59dcbcu; recomp_jump(c, 0x59e3e5u); return; }  /* 0059dcbc JE 0x59e3e5 */
    c->eip = 0x59dcbcu; recomp_jump(c, 0x59dcc2u); return;
}
__attribute__((noinline)) void fn_0059dcc2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0059dcc2 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0059dcc5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059dcc6 MOV ECX,EBP */
    {   /* 0059dcc8 CALL 0x5b3dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dccdu);
        recomp_call(c, 0x5b3dc0u);
    }
    c->eip = 0x59dcc8u; recomp_jump(c, 0x59dccdu); return;
}
__attribute__((noinline)) void fn_0059dccd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059dccd MOV ECX,ESI */
    {   /* 0059dccf CALL 0x47dbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dcd4u);
        recomp_call(c, 0x47dbc0u);
    }
    c->eip = 0x59dccfu; recomp_jump(c, 0x59dcd4u); return;
}
__attribute__((noinline)) void fn_0059dcd4(X86 *RECOMP_CTX c) {
    {   /* 0059dcd4 CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x59dcd7u; recomp_jump(c, 0x59dcedu); return; }  /* 0059dcd7 JE 0x59dced */
    c->eip = 0x59dcd7u; recomp_jump(c, 0x59dcd9u); return;
}
__attribute__((noinline)) void fn_0059dcd9(X86 *RECOMP_CTX c) {
    {   /* 0059dcd9 CALL 0x5b2210 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dcdeu);
        recomp_call(c, 0x5b2210u);
    }
    c->eip = 0x59dcd9u; recomp_jump(c, 0x59dcdeu); return;
}
__attribute__((noinline)) void fn_0059dcde(X86 *RECOMP_CTX c) {
    {   /* 0059dcde PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059dcdf MOV ECX,ESI */
    {   /* 0059dce1 CALL 0x47dbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dce6u);
        recomp_call(c, 0x47dbe0u);
    }
    c->eip = 0x59dce1u; recomp_jump(c, 0x59dce6u); return;
}
__attribute__((noinline)) void fn_0059dce6(X86 *RECOMP_CTX c) {
    {   /* 0059dce6 CALL 0x5b2d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dcebu);
        recomp_call(c, 0x5b2d00u);
    }
    c->eip = 0x59dce6u; recomp_jump(c, 0x59dcebu); return;
}
__attribute__((noinline)) void fn_0059dceb(X86 *RECOMP_CTX c) {
    c->eip = 0x59dcebu; recomp_jump(c, 0x59dd2au); return;  /* 0059dceb JMP 0x59dd2a */
}
__attribute__((noinline)) void fn_0059dced(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059dced MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059dcf3 CALL 0x4cd4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dcf8u);
        recomp_call(c, 0x4cd4d0u);
    }
    c->eip = 0x59dcf3u; recomp_jump(c, 0x59dcf8u); return;
}
__attribute__((noinline)) void fn_0059dcf8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51d4u);  /* 0059dcf8 MOV EDX,dword ptr [0xad51d4] */
    {   /* 0059dcfe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dcff PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dd00 CALL 0x47f440 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dd05u);
        recomp_call(c, 0x47f440u);
    }
    c->eip = 0x59dd00u; recomp_jump(c, 0x59dd05u); return;
}
__attribute__((noinline)) void fn_0059dd05(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0059dd05 MOV EBP,EAX */
    {   /* 0059dd07 ADD ESP,0x8 */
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
    {   /* 0059dd0a TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59dd0cu; recomp_jump(c, 0x59dd2au); return; }  /* 0059dd0c JE 0x59dd2a */
    c->eip = 0x59dd0cu; recomp_jump(c, 0x59dd0eu); return;
}
__attribute__((noinline)) void fn_0059dd0e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0059dd0e MOV EAX,dword ptr [ESI] */
    {   /* 0059dd10 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059dd12 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59dd14u; recomp_jump(c, 0x59dd18u); return; }  /* 0059dd14 JE 0x59dd18 */
    c->eip = 0x59dd14u; recomp_jump(c, 0x59dd16u); return;
}
__attribute__((noinline)) void fn_0059dd16(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 0059dd16 MOV EDI,dword ptr [EAX] */
    c->eip = 0x59dd16u; recomp_jump(c, 0x59dd18u); return;
}
__attribute__((noinline)) void fn_0059dd18(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x8u));  /* 0059dd18 MOV EBX,dword ptr [ESI + 0x8] */
    {   /* 0059dd1b CALL 0x5b2210 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dd20u);
        recomp_call(c, 0x5b2210u);
    }
    c->eip = 0x59dd1bu; recomp_jump(c, 0x59dd20u); return;
}
__attribute__((noinline)) void fn_0059dd20(X86 *RECOMP_CTX c) {
    {   /* 0059dd20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dd21 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dd22 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059dd23 MOV ECX,EBP */
    {   /* 0059dd25 CALL 0x485c80 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dd2au);
        recomp_call(c, 0x485c80u);
    }
    c->eip = 0x59dd25u; recomp_jump(c, 0x59dd2au); return;
}
__attribute__((noinline)) void fn_0059dd2a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059dd2a MOV ECX,ESI */
    {   /* 0059dd2c CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dd31u);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x59dd2cu; recomp_jump(c, 0x59dd31u); return;
}
__attribute__((noinline)) void fn_0059dd31(X86 *RECOMP_CTX c) {
    {   /* 0059dd31 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dd32 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dd37u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59dd32u; recomp_jump(c, 0x59dd37u); return;
}
__attribute__((noinline)) void fn_0059dd37(X86 *RECOMP_CTX c) {
    {   /* 0059dd37 ADD ESP,0x4 */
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
    {   /* 0059dd3a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059dd3b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059dd3c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059dd3d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059dd3e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059dd41 RET 0x8 */
}
__attribute__((noinline)) void fn_0059dd44(X86 *RECOMP_CTX c) {
    {   /* 0059dd44 CMP EDI,0xe */
        uint32_t a_ = c->r[7], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59dd47u; recomp_jump(c, 0x59dd95u); return; }  /* 0059dd47 JL 0x59dd95 */
    c->eip = 0x59dd47u; recomp_jump(c, 0x59dd49u); return;
}
__attribute__((noinline)) void fn_0059dd49(X86 *RECOMP_CTX c) {
    {   /* 0059dd49 CMP EDI,0x12 */
        uint32_t a_ = c->r[7], b_ = 0x12u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x59dd4cu; recomp_jump(c, 0x59dd95u); return; }  /* 0059dd4c JG 0x59dd95 */
    c->eip = 0x59dd4cu; recomp_jump(c, 0x59dd4eu); return;
}
__attribute__((noinline)) void fn_0059dd4e(X86 *RECOMP_CTX c) {
    {   /* 0059dd4e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae2c9bu)) & 0xffu);  /* 0059dd50 MOV CL,byte ptr [0xae2c9b] */
    c->r[0] = (c->r[7] + 0xfffffff2u);  /* 0059dd56 LEA EAX,dword ptr [EDI + -0xe] */
    {   /* 0059dd59 AND ECX,0x7f */
        uint32_t r_ = (c->r[1] & 0x7fu) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059dd5c CMP ECX,EAX */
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
    c->r[1] = 0xae2c9bu;  /* 0059dd5e MOV ECX,0xae2c9b */
    if (!c->eflags_zf) { c->eip = 0x59dd63u; recomp_jump(c, 0x59dd79u); return; }  /* 0059dd63 JNE 0x59dd79 */
    c->eip = 0x59dd63u; recomp_jump(c, 0x59dd65u); return;
}
__attribute__((noinline)) void fn_0059dd65(X86 *RECOMP_CTX c) {
    {   /* 0059dd65 CALL 0x58a7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dd6au);
        recomp_call(c, 0x58a7e0u);
    }
    c->eip = 0x59dd65u; recomp_jump(c, 0x59dd6au); return;
}
__attribute__((noinline)) void fn_0059dd6a(X86 *RECOMP_CTX c) {
    {   /* 0059dd6a CALL 0x59ceb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dd6fu);
        recomp_call(c, 0x59ceb0u);
    }
    c->eip = 0x59dd6au; recomp_jump(c, 0x59dd6fu); return;
}
__attribute__((noinline)) void fn_0059dd6f(X86 *RECOMP_CTX c) {
    {   /* 0059dd6f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059dd70 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059dd71 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059dd72 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059dd73 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059dd76 RET 0x8 */
}
__attribute__((noinline)) void fn_0059dd79(X86 *RECOMP_CTX c) {
    {   /* 0059dd79 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dd7a CALL 0x58a7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dd7fu);
        recomp_call(c, 0x58a7c0u);
    }
    c->eip = 0x59dd7au; recomp_jump(c, 0x59dd7fu); return;
}
__attribute__((noinline)) void fn_0059dd7f(X86 *RECOMP_CTX c) {
    {   /* 0059dd7f AND byte ptr [0xae2c9b],0x7f */
        uint32_t ad_ = 0xae2c9bu;
        uint32_t r_ = (rd8(ad_) & 0x7fu) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059dd86 CALL 0x59ceb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dd8bu);
        recomp_call(c, 0x59ceb0u);
    }
    c->eip = 0x59dd86u; recomp_jump(c, 0x59dd8bu); return;
}
__attribute__((noinline)) void fn_0059dd8b(X86 *RECOMP_CTX c) {
    {   /* 0059dd8b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059dd8c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059dd8d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059dd8e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059dd8f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059dd92 RET 0x8 */
}
__attribute__((noinline)) void fn_0059dd95(X86 *RECOMP_CTX c) {
    {   /* 0059dd95 CMP EDI,0x3e9 */
        uint32_t a_ = c->r[7], b_ = 0x3e9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59dd9bu; recomp_jump(c, 0x59e3e5u); return; }  /* 0059dd9b JL 0x59e3e5 */
    c->eip = 0x59dd9bu; recomp_jump(c, 0x59dda1u); return;
}
__attribute__((noinline)) void fn_0059dda1(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x24u));  /* 0059dda1 MOV EBP,dword ptr [ESP + 0x24] */
    {   /* 0059dda5 PUSH 0xfb9 */
        uint32_t v_ = 0xfb9u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059ddaa MOV ECX,EBP */
    {   /* 0059ddac CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ddb1u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59ddacu; recomp_jump(c, 0x59ddb1u); return;
}
__attribute__((noinline)) void fn_0059ddb1(X86 *RECOMP_CTX c) {
    {   /* 0059ddb1 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ddb6u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59ddb1u; recomp_jump(c, 0x59ddb6u); return;
}
__attribute__((noinline)) void fn_0059ddb6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059ddb6 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059ddbc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ddbe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ddbf CALL 0x4cecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ddc4u);
        recomp_call(c, 0x4cecc0u);
    }
    c->eip = 0x59ddbfu; recomp_jump(c, 0x59ddc4u); return;
}
__attribute__((noinline)) void fn_0059ddc4(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059ddc4 MOV ESI,EAX */
    {   /* 0059ddc6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59ddc8u; recomp_jump(c, 0x59e3e5u); return; }  /* 0059ddc8 JE 0x59e3e5 */
    c->eip = 0x59ddc8u; recomp_jump(c, 0x59ddceu); return;
}
__attribute__((noinline)) void fn_0059ddce(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb482d0u);  /* 0059ddce MOV EDX,dword ptr [0xb482d0] */
    c->r[0] = rd32(0xb482d4u);  /* 0059ddd4 MOV EAX,dword ptr [0xb482d4] */
    c->r[1] = rd32(0xb482d8u);  /* 0059ddd9 MOV ECX,dword ptr [0xb482d8] */
    {   /* 0059dddf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dde1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0059dde3 MOV dword ptr [ESP + 0x18],EDX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0059dde7 MOV dword ptr [ESP + 0x1c],EAX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[1]));  /* 0059ddeb MOV dword ptr [ESP + 0x20],ECX */
    {   /* 0059ddef CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ddf4u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59ddefu; recomp_jump(c, 0x59ddf4u); return;
}
__attribute__((noinline)) void fn_0059ddf4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x118u));  /* 0059ddf4 MOV EDX,dword ptr [EAX + 0x118] */
    c->r[2] = shr32_f(c, c->r[2], 0x2u);  /* 0059ddfa SHR EDX,0x2 */
    {   /* 0059ddfd ADD ESP,0x8 */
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
    {   /* 0059de00 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59de03u; recomp_jump(c, 0x59de12u); return; }  /* 0059de03 JNE 0x59de12 */
    c->eip = 0x59de03u; recomp_jump(c, 0x59de05u); return;
}
__attribute__((noinline)) void fn_0059de05(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae2c98u)) & 0xffu);  /* 0059de05 MOV AL,byte ptr [0xae2c98] */
    {   /* 0059de0a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59de0cu; recomp_jump(c, 0x59def7u); return; }  /* 0059de0c JE 0x59def7 */
    c->eip = 0x59de0cu; recomp_jump(c, 0x59de12u); return;
}
__attribute__((noinline)) void fn_0059de12(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0059de12 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32(c->r[1]);  /* 0059de15 MOV EAX,dword ptr [ECX] */
    {   /* 0059de17 CALL dword ptr [EAX + 0x78] */
        uint32_t t_ = rd32((c->r[0] + 0x78u));
        c->r[4] -= 4; wr32(c->r[4], 0x59de1au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59de17u; recomp_jump(c, 0x59de1au); return;
}
__attribute__((noinline)) void fn_0059de1a(X86 *RECOMP_CTX c) {
    {   /* 0059de1a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59de1cu; recomp_jump(c, 0x59de40u); return; }  /* 0059de1c JE 0x59de40 */
    c->eip = 0x59de1cu; recomp_jump(c, 0x59de1eu); return;
}
__attribute__((noinline)) void fn_0059de1e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadeb20u);  /* 0059de1e MOV ECX,dword ptr [0xadeb20] */
    {   /* 0059de24 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059de29 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059de2b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059de2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059de2e CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x59de33u);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x59de2eu; recomp_jump(c, 0x59de33u); return;
}
__attribute__((noinline)) void fn_0059de33(X86 *RECOMP_CTX c) {
    {   /* 0059de33 ADD ESP,0x10 */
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
    {   /* 0059de36 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059de37 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059de38 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059de39 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059de3a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059de3d RET 0x8 */
}
__attribute__((noinline)) void fn_0059de40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059de40 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059de46 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x59de4bu);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x59de46u; recomp_jump(c, 0x59de4bu); return;
}
__attribute__((noinline)) void fn_0059de4b(X86 *RECOMP_CTX c) {
    {   /* 0059de4b CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x59de4eu; recomp_jump(c, 0x59de7fu); return; }  /* 0059de4e JE 0x59de7f */
    c->eip = 0x59de4eu; recomp_jump(c, 0x59de50u); return;
}
__attribute__((noinline)) void fn_0059de50(X86 *RECOMP_CTX c) {
    {   /* 0059de50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059de52 MOV ECX,ESI */
    {   /* 0059de54 CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59de59u);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x59de54u; recomp_jump(c, 0x59de59u); return;
}
__attribute__((noinline)) void fn_0059de59(X86 *RECOMP_CTX c) {
    {   /* 0059de59 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59de5bu; recomp_jump(c, 0x59de7fu); return; }  /* 0059de5b JE 0x59de7f */
    c->eip = 0x59de5bu; recomp_jump(c, 0x59de5du); return;
}
__attribute__((noinline)) void fn_0059de5d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xaded78u);  /* 0059de5d MOV EDX,dword ptr [0xaded78] */
    {   /* 0059de63 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059de68 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059de6a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059de6c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059de6d CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x59de72u);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x59de6du; recomp_jump(c, 0x59de72u); return;
}
__attribute__((noinline)) void fn_0059de72(X86 *RECOMP_CTX c) {
    {   /* 0059de72 ADD ESP,0x10 */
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
    {   /* 0059de75 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059de76 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059de77 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059de78 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059de79 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059de7c RET 0x8 */
}
__attribute__((noinline)) void fn_0059de7f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059de7f MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059de85 CALL 0x646760 */
        c->r[4] -= 4; wr32(c->r[4], 0x59de8au);
        recomp_call(c, 0x646760u);
    }
    c->eip = 0x59de85u; recomp_jump(c, 0x59de8au); return;
}
__attribute__((noinline)) void fn_0059de8a(X86 *RECOMP_CTX c) {
    {   /* 0059de8a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59de8cu; recomp_jump(c, 0x59deafu); return; }  /* 0059de8c JE 0x59deaf */
    c->eip = 0x59de8cu; recomp_jump(c, 0x59de8eu); return;
}
__attribute__((noinline)) void fn_0059de8e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf4b8u);  /* 0059de8e MOV EAX,dword ptr [0xadf4b8] */
    {   /* 0059de93 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059de98 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059de9a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059de9c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059de9d CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dea2u);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x59de9du; recomp_jump(c, 0x59dea2u); return;
}
__attribute__((noinline)) void fn_0059dea2(X86 *RECOMP_CTX c) {
    {   /* 0059dea2 ADD ESP,0x10 */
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
    {   /* 0059dea5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059dea6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059dea7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059dea8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059dea9 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059deac RET 0x8 */
}
__attribute__((noinline)) void fn_0059deaf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xabf5a4u);  /* 0059deaf MOV ECX,dword ptr [0xabf5a4] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0059deb5 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0059deb8 CMP ECX,-0x1 */
        uint32_t a_ = c->r[1], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0059debb SETE CL */
    c->r[2] = (c->r[4] + 0x10u);  /* 0059debe LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 0059dec2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 0059dec3 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059dec9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059decb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059decc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059decd CALL 0x65b270 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ded2u);
        recomp_call(c, 0x65b270u);
    }
    c->eip = 0x59decdu; recomp_jump(c, 0x59ded2u); return;
}
__attribute__((noinline)) void fn_0059ded2(X86 *RECOMP_CTX c) {
    {   /* 0059ded2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59ded4u; recomp_jump(c, 0x59def7u); return; }  /* 0059ded4 JNE 0x59def7 */
    c->eip = 0x59ded4u; recomp_jump(c, 0x59ded6u); return;
}
__attribute__((noinline)) void fn_0059ded6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf928u);  /* 0059ded6 MOV EAX,dword ptr [0xadf928] */
    {   /* 0059dedb PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dee0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dee2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dee4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dee5 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x59deeau);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x59dee5u; recomp_jump(c, 0x59deeau); return;
}
__attribute__((noinline)) void fn_0059deea(X86 *RECOMP_CTX c) {
    {   /* 0059deea ADD ESP,0x10 */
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
    {   /* 0059deed POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059deee POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059deef POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059def0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059def1 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059def4 RET 0x8 */
}
__attribute__((noinline)) void fn_0059def7(X86 *RECOMP_CTX c) {
    {   /* 0059def7 CMP dword ptr [0xabf5a4],-0x1 */
        uint32_t ad_ = 0xabf5a4u;
        uint32_t a_ = rd32(ad_), b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59defeu; recomp_jump(c, 0x59dfcfu); return; }  /* 0059defe JNE 0x59dfcf */
    c->eip = 0x59defeu; recomp_jump(c, 0x59df04u); return;
}
__attribute__((noinline)) void fn_0059df04(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059df04 MOV ECX,ESI */
    {   /* 0059df06 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x59df0bu);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x59df06u; recomp_jump(c, 0x59df0bu); return;
}
__attribute__((noinline)) void fn_0059df0b(X86 *RECOMP_CTX c) {
    {   /* 0059df0b CMP EAX,0x1 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59df0eu; recomp_jump(c, 0x59dfbcu); return; }  /* 0059df0e JLE 0x59dfbc */
    c->eip = 0x59df0eu; recomp_jump(c, 0x59df14u); return;
}
__attribute__((noinline)) void fn_0059df14(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0059df14 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0059df17 CMP byte ptr [ECX + 0x4],0x19 */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x19u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59df1bu; recomp_jump(c, 0x59df65u); return; }  /* 0059df1b JNE 0x59df65 */
    c->eip = 0x59df1bu; recomp_jump(c, 0x59df1du); return;
}
__attribute__((noinline)) void fn_0059df1d(X86 *RECOMP_CTX c) {
    {   /* 0059df1d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059df1f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059df21 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59df26u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59df21u; recomp_jump(c, 0x59df26u); return;
}
__attribute__((noinline)) void fn_0059df26(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x118u));  /* 0059df26 MOV EDX,dword ptr [EAX + 0x118] */
    c->r[2] = shr32_f(c, c->r[2], 0x2u);  /* 0059df2c SHR EDX,0x2 */
    {   /* 0059df2f ADD ESP,0x8 */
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
    {   /* 0059df32 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59df35u; recomp_jump(c, 0x59dfc5u); return; }  /* 0059df35 JE 0x59dfc5 */
    c->eip = 0x59df35u; recomp_jump(c, 0x59df3bu); return;
}
__attribute__((noinline)) void fn_0059df3b(X86 *RECOMP_CTX c) {
    {   /* 0059df3b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059df3d MOV ECX,ESI */
    wr8(0xae2c98u, (uint8_t)(0x1u));  /* 0059df3f MOV byte ptr [0xae2c98],0x1 */
    {   /* 0059df46 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x59df4bu);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x59df46u; recomp_jump(c, 0x59df4bu); return;
}
__attribute__((noinline)) void fn_0059df4b(X86 *RECOMP_CTX c) {
    {   /* 0059df4b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059df4c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059df4d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059df4e PUSH 0xabf5a4 */
        uint32_t v_ = 0xabf5a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059df53 CALL 0x5b1db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59df58u);
        recomp_call(c, 0x5b1db0u);
    }
    c->eip = 0x59df53u; recomp_jump(c, 0x59df58u); return;
}
__attribute__((noinline)) void fn_0059df58(X86 *RECOMP_CTX c) {
    {   /* 0059df58 ADD ESP,0x14 */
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
    {   /* 0059df5b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059df5c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059df5d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059df5e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059df5f ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059df62 RET 0x8 */
}
__attribute__((noinline)) void fn_0059df65(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059df65 MOV ECX,ESI */
    {   /* 0059df67 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x59df6cu);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x59df67u; recomp_jump(c, 0x59df6cu); return;
}
__attribute__((noinline)) void fn_0059df6c(X86 *RECOMP_CTX c) {
    {   /* 0059df6c CMP EAX,dword ptr [0xadef08] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadef08u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59df72u; recomp_jump(c, 0x59df8du); return; }  /* 0059df72 JL 0x59df8d */
    c->eip = 0x59df72u; recomp_jump(c, 0x59df74u); return;
}
__attribute__((noinline)) void fn_0059df74(X86 *RECOMP_CTX c) {
    {   /* 0059df74 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059df76 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059df78 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59df7du);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59df78u; recomp_jump(c, 0x59df7du); return;
}
__attribute__((noinline)) void fn_0059df7d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x118u));  /* 0059df7d MOV EAX,dword ptr [EAX + 0x118] */
    c->r[0] = shr32_f(c, c->r[0], 0x2u);  /* 0059df83 SHR EAX,0x2 */
    {   /* 0059df86 ADD ESP,0x8 */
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
    {   /* 0059df89 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59df8bu; recomp_jump(c, 0x59df3bu); return; }  /* 0059df8b JNE 0x59df3b */
    c->eip = 0x59df8bu; recomp_jump(c, 0x59df8du); return;
}
__attribute__((noinline)) void fn_0059df8d(X86 *RECOMP_CTX c) {
    {   /* 0059df8d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059df8f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059df91 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59df96u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59df91u; recomp_jump(c, 0x59df96u); return;
}
__attribute__((noinline)) void fn_0059df96(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x118u));  /* 0059df96 MOV ECX,dword ptr [EAX + 0x118] */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 0059df9c SHR ECX,0x2 */
    {   /* 0059df9f ADD ESP,0x8 */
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
    {   /* 0059dfa2 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59dfa5u; recomp_jump(c, 0x59dfc5u); return; }  /* 0059dfa5 JNE 0x59dfc5 */
    c->eip = 0x59dfa5u; recomp_jump(c, 0x59dfa7u); return;
}
__attribute__((noinline)) void fn_0059dfa7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae2c98u)) & 0xffu);  /* 0059dfa7 MOV AL,byte ptr [0xae2c98] */
    {   /* 0059dfac TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59dfaeu; recomp_jump(c, 0x59dfc5u); return; }  /* 0059dfae JNE 0x59dfc5 */
    c->eip = 0x59dfaeu; recomp_jump(c, 0x59dfb0u); return;
}
__attribute__((noinline)) void fn_0059dfb0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059dfb0 MOV ECX,ESI */
    {   /* 0059dfb2 CALL 0x7ff000 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dfb7u);
        recomp_call(c, 0x7ff000u);
    }
    c->eip = 0x59dfb2u; recomp_jump(c, 0x59dfb7u); return;
}
__attribute__((noinline)) void fn_0059dfb7(X86 *RECOMP_CTX c) {
    wr32(0xabf5a4u, (uint32_t)(c->r[0]));  /* 0059dfb7 MOV dword ptr [0xabf5a4],EAX */
    c->eip = 0x59dfb7u; recomp_jump(c, 0x59dfbcu); return;
}
__attribute__((noinline)) void fn_0059dfbc(X86 *RECOMP_CTX c) {
    {   /* 0059dfbc CMP dword ptr [0xabf5a4],-0x1 */
        uint32_t ad_ = 0xabf5a4u;
        uint32_t a_ = rd32(ad_), b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59dfc3u; recomp_jump(c, 0x59dfcfu); return; }  /* 0059dfc3 JNE 0x59dfcf */
    c->eip = 0x59dfc3u; recomp_jump(c, 0x59dfc5u); return;
}
__attribute__((noinline)) void fn_0059dfc5(X86 *RECOMP_CTX c) {
    wr32(0xabf5a4u, (uint32_t)(0x1u));  /* 0059dfc5 MOV dword ptr [0xabf5a4],0x1 */
    c->eip = 0x59dfc5u; recomp_jump(c, 0x59dfcfu); return;
}
__attribute__((noinline)) void fn_0059dfcf(X86 *RECOMP_CTX c) {
    {   /* 0059dfcf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dfd1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059dfd3 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59dfd8u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59dfd3u; recomp_jump(c, 0x59dfd8u); return;
}
__attribute__((noinline)) void fn_0059dfd8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x118u));  /* 0059dfd8 MOV EDX,dword ptr [EAX + 0x118] */
    c->r[2] = shr32_f(c, c->r[2], 0x2u);  /* 0059dfde SHR EDX,0x2 */
    {   /* 0059dfe1 ADD ESP,0x8 */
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
    {   /* 0059dfe4 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59dfe7u; recomp_jump(c, 0x59e2aau); return; }  /* 0059dfe7 JNE 0x59e2aa */
    c->eip = 0x59dfe7u; recomp_jump(c, 0x59dfedu); return;
}
__attribute__((noinline)) void fn_0059dfed(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae2c98u)) & 0xffu);  /* 0059dfed MOV AL,byte ptr [0xae2c98] */
    {   /* 0059dff2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59dff4u; recomp_jump(c, 0x59e2aau); return; }  /* 0059dff4 JNE 0x59e2aa */
    c->eip = 0x59dff4u; recomp_jump(c, 0x59dffau); return;
}
__attribute__((noinline)) void fn_0059dffa(X86 *RECOMP_CTX c) {
    {   /* 0059dffa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059dffc MOV ECX,ESI */
    {   /* 0059dffe CALL 0x47de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e003u);
        recomp_call(c, 0x47de90u);
    }
    c->eip = 0x59dffeu; recomp_jump(c, 0x59e003u); return;
}
__attribute__((noinline)) void fn_0059e003(X86 *RECOMP_CTX c) {
    {   /* 0059e003 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e005u; recomp_jump(c, 0x59e178u); return; }  /* 0059e005 JNE 0x59e178 */
    c->eip = 0x59e005u; recomp_jump(c, 0x59e00bu); return;
}
__attribute__((noinline)) void fn_0059e00b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0059e00b MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0059e00e CMP byte ptr [EAX + 0x4],0x15 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x15u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e012u; recomp_jump(c, 0x59e04fu); return; }  /* 0059e012 JNE 0x59e04f */
    c->eip = 0x59e012u; recomp_jump(c, 0x59e014u); return;
}
__attribute__((noinline)) void fn_0059e014(X86 *RECOMP_CTX c) {
    {   /* 0059e014 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e016 PUSH 0xaafd30 */
        uint32_t v_ = 0xaafd30u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e01b PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e020 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e022 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e023 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x59e028u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x59e023u; recomp_jump(c, 0x59e028u); return;
}
__attribute__((noinline)) void fn_0059e028(X86 *RECOMP_CTX c) {
    {   /* 0059e028 ADD ESP,0x14 */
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
    {   /* 0059e02b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e02du; recomp_jump(c, 0x59e04fu); return; }  /* 0059e02d JE 0x59e04f */
    c->eip = 0x59e02du; recomp_jump(c, 0x59e02fu); return;
}
__attribute__((noinline)) void fn_0059e02f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0059e02f MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0059e032 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e034u; recomp_jump(c, 0x59e04fu); return; }  /* 0059e034 JE 0x59e04f */
    c->eip = 0x59e034u; recomp_jump(c, 0x59e036u); return;
}
__attribute__((noinline)) void fn_0059e036(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0059e036 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32(0xad51d4u);  /* 0059e039 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e03f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e040 CALL 0x651010 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e045u);
        recomp_call(c, 0x651010u);
    }
    c->eip = 0x59e040u; recomp_jump(c, 0x59e045u); return;
}
__attribute__((noinline)) void fn_0059e045(X86 *RECOMP_CTX c) {
    {   /* 0059e045 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059e046 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059e047 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059e048 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059e049 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e04c RET 0x8 */
}
__attribute__((noinline)) void fn_0059e04f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e04f MOV ECX,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 0059e055 MOV ECX,dword ptr [ECX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0059e058 MOV EDX,dword ptr [ECX] */
    {   /* 0059e05a CALL dword ptr [EDX + 0x300] */
        uint32_t t_ = rd32((c->r[2] + 0x300u));
        c->r[4] -= 4; wr32(c->r[4], 0x59e060u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59e05au; recomp_jump(c, 0x59e060u); return;
}
__attribute__((noinline)) void fn_0059e060(X86 *RECOMP_CTX c) {
    {   /* 0059e060 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e062u; recomp_jump(c, 0x59e09fu); return; }  /* 0059e062 JE 0x59e09f */
    c->eip = 0x59e062u; recomp_jump(c, 0x59e064u); return;
}
__attribute__((noinline)) void fn_0059e064(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0059e064 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0059e067 CMP byte ptr [EAX + 0x4],0x21 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x21u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e06bu; recomp_jump(c, 0x59e09fu); return; }  /* 0059e06b JNE 0x59e09f */
    c->eip = 0x59e06bu; recomp_jump(c, 0x59e06du); return;
}
__attribute__((noinline)) void fn_0059e06d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e06d MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e073 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e078u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x59e073u; recomp_jump(c, 0x59e078u); return;
}
__attribute__((noinline)) void fn_0059e078(X86 *RECOMP_CTX c) {
    {   /* 0059e078 CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x59e07bu; recomp_jump(c, 0x59e09fu); return; }  /* 0059e07b JE 0x59e09f */
    c->eip = 0x59e07bu; recomp_jump(c, 0x59e07du); return;
}
__attribute__((noinline)) void fn_0059e07d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadead0u);  /* 0059e07d MOV ECX,dword ptr [0xadead0] */
    {   /* 0059e083 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e088 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e08a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e08c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e08d CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e092u);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x59e08du; recomp_jump(c, 0x59e092u); return;
}
__attribute__((noinline)) void fn_0059e092(X86 *RECOMP_CTX c) {
    {   /* 0059e092 ADD ESP,0x10 */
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
    {   /* 0059e095 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059e096 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059e097 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059e098 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059e099 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e09c RET 0x8 */
}
__attribute__((noinline)) void fn_0059e09f(X86 *RECOMP_CTX c) {
    {   /* 0059e09f PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059e0a4 MOV ECX,EBP */
    {   /* 0059e0a6 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e0abu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59e0a6u; recomp_jump(c, 0x59e0abu); return;
}
__attribute__((noinline)) void fn_0059e0ab(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0059e0ab FLD float ptr [0x9f5b50] */
    {   /* 0059e0b1 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059e0b3 FNSTSW AX */
    {   /* 0059e0b5 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x59e0b8u; recomp_jump(c, 0x59e0beu); return; }  /* 0059e0b8 JNP 0x59e0be */
    c->eip = 0x59e0b8u; recomp_jump(c, 0x59e0bau); return;
}
__attribute__((noinline)) void fn_0059e0ba(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0059e0ba MOV AL,0x1 */
    c->eip = 0x59e0bcu; recomp_jump(c, 0x59e0c0u); return;  /* 0059e0bc JMP 0x59e0c0 */
}
__attribute__((noinline)) void fn_0059e0be(X86 *RECOMP_CTX c) {
    {   /* 0059e0be XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x59e0beu; recomp_jump(c, 0x59e0c0u); return;
}
__attribute__((noinline)) void fn_0059e0c0(X86 *RECOMP_CTX c) {
    {   /* 0059e0c0 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059e0c2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0059e0c4 SETNE DL */
    {   /* 0059e0c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059e0c8 MOV ECX,EBP */
    {   /* 0059e0ca INC EDX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 0059e0cb MOV dword ptr [ESP + 0x28],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x28u)));  /* 0059e0cf FILD dword ptr [ESP + 0x28] */
    {   /* 0059e0d3 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059e0d6 PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e0db CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e0e0u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e0dbu; recomp_jump(c, 0x59e0e0u); return;
}
__attribute__((noinline)) void fn_0059e0e0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 0059e0e0 MOV EDI,dword ptr [ESI] */
    {   /* 0059e0e2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e0e4u; recomp_jump(c, 0x59e139u); return; }  /* 0059e0e4 JE 0x59e139 */
    c->eip = 0x59e0e4u; recomp_jump(c, 0x59e0e6u); return;
}
__attribute__((noinline)) void fn_0059e0e6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0059e0e6 MOV ECX,EDI */
    {   /* 0059e0e8 CALL 0x668f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e0edu);
        recomp_call(c, 0x668f40u);
    }
    c->eip = 0x59e0e8u; recomp_jump(c, 0x59e0edu); return;
}
__attribute__((noinline)) void fn_0059e0ed(X86 *RECOMP_CTX c) {
    {   /* 0059e0ed TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e0efu; recomp_jump(c, 0x59e139u); return; }  /* 0059e0ef JNE 0x59e139 */
    c->eip = 0x59e0efu; recomp_jump(c, 0x59e0f1u); return;
}
__attribute__((noinline)) void fn_0059e0f1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 0059e0f1 MOV ECX,dword ptr [EDI] */
    {   /* 0059e0f3 CALL 0x41d4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e0f8u);
        recomp_call(c, 0x41d4d0u);
    }
    c->eip = 0x59e0f3u; recomp_jump(c, 0x59e0f8u); return;
}
__attribute__((noinline)) void fn_0059e0f8(X86 *RECOMP_CTX c) {
    {   /* 0059e0f8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e0fau; recomp_jump(c, 0x59e12eu); return; }  /* 0059e0fa JE 0x59e12e */
    c->eip = 0x59e0fau; recomp_jump(c, 0x59e0fcu); return;
}
__attribute__((noinline)) void fn_0059e0fc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf588u);  /* 0059e0fc MOV EAX,dword ptr [0xadf588] */
    {   /* 0059e101 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e106 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e108 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e10a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e10b CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e110u);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x59e10bu; recomp_jump(c, 0x59e110u); return;
}
__attribute__((noinline)) void fn_0059e110(X86 *RECOMP_CTX c) {
    {   /* 0059e110 ADD ESP,0x10 */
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
    {   /* 0059e113 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e118 PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059e11d MOV ECX,EBP */
    {   /* 0059e11f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e124u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e11fu; recomp_jump(c, 0x59e124u); return;
}
__attribute__((noinline)) void fn_0059e124(X86 *RECOMP_CTX c) {
    {   /* 0059e124 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059e125 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059e126 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059e127 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059e128 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e12b RET 0x8 */
}
__attribute__((noinline)) void fn_0059e12e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0059e12e MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32(c->r[1]);  /* 0059e130 MOV EDX,dword ptr [ECX] */
    {   /* 0059e132 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e134 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e136 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59e137u; recomp_jump(c, 0x59e15eu); return;  /* 0059e137 JMP 0x59e15e */
}
__attribute__((noinline)) void fn_0059e139(X86 *RECOMP_CTX c) {
    {   /* 0059e139 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059e13b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e13du; recomp_jump(c, 0x59e159u); return; }  /* 0059e13d JE 0x59e159 */
    c->eip = 0x59e13du; recomp_jump(c, 0x59e13fu); return;
}
__attribute__((noinline)) void fn_0059e13f(X86 *RECOMP_CTX c) {
    c->r[5] = rd32(c->r[7]);  /* 0059e13f MOV EBP,dword ptr [EDI] */
    {   /* 0059e141 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e143u; recomp_jump(c, 0x59e159u); return; }  /* 0059e143 JE 0x59e159 */
    c->eip = 0x59e143u; recomp_jump(c, 0x59e145u); return;
}
__attribute__((noinline)) void fn_0059e145(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0059e145 MOV ECX,EBP */
    {   /* 0059e147 CALL 0x41d370 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e14cu);
        recomp_call(c, 0x41d370u);
    }
    c->eip = 0x59e147u; recomp_jump(c, 0x59e14cu); return;
}
__attribute__((noinline)) void fn_0059e14c(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int16_t)((uint16_t)c->r[0]);  /* 0059e14c MOVSX EDX,AX */
    {   /* 0059e14f CMP EDX,dword ptr [0xabf5a4] */
        uint32_t a_ = c->r[2], b_ = rd32(0xabf5a4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59e155u; recomp_jump(c, 0x59e159u); return; }  /* 0059e155 JGE 0x59e159 */
    c->eip = 0x59e155u; recomp_jump(c, 0x59e157u); return;
}
__attribute__((noinline)) void fn_0059e157(X86 *RECOMP_CTX c) {
    {   /* 0059e157 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x59e157u; recomp_jump(c, 0x59e159u); return;
}
__attribute__((noinline)) void fn_0059e159(X86 *RECOMP_CTX c) {
    {   /* 0059e159 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e15b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e15d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59e15du; recomp_jump(c, 0x59e15eu); return;
}
__attribute__((noinline)) void fn_0059e15e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xabf5a4u);  /* 0059e15e MOV EAX,dword ptr [0xabf5a4] */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0059e163 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0059e166 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e167 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 0059e168 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e16e CALL 0x5e64c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e173u);
        recomp_call(c, 0x5e64c0u);
    }
    c->eip = 0x59e16eu; recomp_jump(c, 0x59e173u); return;
}
__attribute__((noinline)) void fn_0059e173(X86 *RECOMP_CTX c) {
    c->eip = 0x59e173u; recomp_jump(c, 0x59e25fu); return;  /* 0059e173 JMP 0x59e25f */
}
__attribute__((noinline)) void fn_0059e178(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0059e178 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0059e17b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e17d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e17f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 0059e180 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e186 CALL 0x5d5ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e18bu);
        recomp_call(c, 0x5d5ca0u);
    }
    c->eip = 0x59e186u; recomp_jump(c, 0x59e18bu); return;
}
__attribute__((noinline)) void fn_0059e18b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0059e18b MOV EDX,dword ptr [ESI + 0x8] */
    c->r[0] = (uint32_t)(rd8((c->r[2] + 0x4u)));  /* 0059e18e MOVZX EAX,byte ptr [EDX + 0x4] */
    {   /* 0059e192 ADD EAX,-0x14 */
        uint32_t a_ = c->r[0], b_ = 0xffffffecu;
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
    {   /* 0059e195 CMP EAX,0xe */
        uint32_t a_ = c->r[0], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x59e198u; recomp_jump(c, 0x59e1dau); return; }  /* 0059e198 JA 0x59e1da */
    c->eip = 0x59e198u; recomp_jump(c, 0x59e19au); return;
}
__attribute__((noinline)) void fn_0059e19a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x59e3f8u)));  /* 0059e19a MOVZX EAX,byte ptr [EAX + 0x59e3f8] */
    {   /* 0059e1a1 JMP dword ptr [EAX*0x4 + 0x59e3f0] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x59e3f0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0059e1a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e1a8 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e1ae CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e1b3u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x59e1aeu; recomp_jump(c, 0x59e1b3u); return;
}
__attribute__((noinline)) void fn_0059e1b3(X86 *RECOMP_CTX c) {
    {   /* 0059e1b3 CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x59e1b6u; recomp_jump(c, 0x59e1dau); return; }  /* 0059e1b6 JE 0x59e1da */
    c->eip = 0x59e1b6u; recomp_jump(c, 0x59e1b8u); return;
}
__attribute__((noinline)) void fn_0059e1b8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadec38u);  /* 0059e1b8 MOV ECX,dword ptr [0xadec38] */
    {   /* 0059e1be PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e1c3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e1c5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e1c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e1c8 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e1cdu);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x59e1c8u; recomp_jump(c, 0x59e1cdu); return;
}
__attribute__((noinline)) void fn_0059e1cd(X86 *RECOMP_CTX c) {
    {   /* 0059e1cd ADD ESP,0x10 */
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
    {   /* 0059e1d0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059e1d1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059e1d2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059e1d3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059e1d4 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e1d7 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e1da(X86 *RECOMP_CTX c) {
    {   /* 0059e1da PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059e1df MOV ECX,EBP */
    {   /* 0059e1e1 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e1e6u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59e1e1u; recomp_jump(c, 0x59e1e6u); return;
}
__attribute__((noinline)) void fn_0059e1e6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0059e1e6 FLD float ptr [0x9f5b50] */
    {   /* 0059e1ec FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059e1ee FNSTSW AX */
    {   /* 0059e1f0 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x59e1f3u; recomp_jump(c, 0x59e1f9u); return; }  /* 0059e1f3 JNP 0x59e1f9 */
    c->eip = 0x59e1f3u; recomp_jump(c, 0x59e1f5u); return;
}
__attribute__((noinline)) void fn_0059e1f5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0059e1f5 MOV AL,0x1 */
    c->eip = 0x59e1f7u; recomp_jump(c, 0x59e1fbu); return;  /* 0059e1f7 JMP 0x59e1fb */
}
__attribute__((noinline)) void fn_0059e1f9(X86 *RECOMP_CTX c) {
    {   /* 0059e1f9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x59e1f9u; recomp_jump(c, 0x59e1fbu); return;
}
__attribute__((noinline)) void fn_0059e1fb(X86 *RECOMP_CTX c) {
    {   /* 0059e1fb XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059e1fd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0059e1ff SETNE DL */
    {   /* 0059e202 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059e203 MOV ECX,EBP */
    {   /* 0059e205 INC EDX */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 0059e206 MOV dword ptr [ESP + 0x28],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x28u)));  /* 0059e20a FILD dword ptr [ESP + 0x28] */
    {   /* 0059e20e FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059e211 PUSH 0xfb8 */
        uint32_t v_ = 0xfb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e216 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e21bu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e216u; recomp_jump(c, 0x59e21bu); return;
}
__attribute__((noinline)) void fn_0059e21b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0059e21b MOV EAX,dword ptr [ESI] */
    {   /* 0059e21d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059e21f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e221 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e223 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x59e225u; recomp_jump(c, 0x59e237u); return; }  /* 0059e225 JE 0x59e237 */
    c->eip = 0x59e225u; recomp_jump(c, 0x59e227u); return;
}
__attribute__((noinline)) void fn_0059e227(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0059e227 MOV EAX,dword ptr [EAX] */
    c->r[1] = rd32(0xabf5a4u);  /* 0059e229 MOV ECX,dword ptr [0xabf5a4] */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0059e22f MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0059e232 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e233 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e234 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59e235u; recomp_jump(c, 0x59e243u); return;  /* 0059e235 JMP 0x59e243 */
}
__attribute__((noinline)) void fn_0059e237(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xabf5a4u);  /* 0059e237 MOV EAX,dword ptr [0xabf5a4] */
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 0059e23c MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 0059e23f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e241 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e242 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59e242u; recomp_jump(c, 0x59e243u); return;
}
__attribute__((noinline)) void fn_0059e243(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e243 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e249 CALL 0x5e0010 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e24eu);
        recomp_call(c, 0x5e0010u);
    }
    c->eip = 0x59e249u; recomp_jump(c, 0x59e24eu); return;
}
__attribute__((noinline)) void fn_0059e24e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0059e24e MOV EDX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32(0xad51d4u);  /* 0059e251 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e257 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e259 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e25a CALL 0x5db140 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e25fu);
        recomp_call(c, 0x5db140u);
    }
    c->eip = 0x59e25au; recomp_jump(c, 0x59e25fu); return;
}
__attribute__((noinline)) void fn_0059e25f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e25f MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e265 CALL 0x651ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e26au);
        recomp_call(c, 0x651ac0u);
    }
    c->eip = 0x59e265u; recomp_jump(c, 0x59e26au); return;
}
__attribute__((noinline)) void fn_0059e26a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0059e26a MOV EAX,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0059e26f MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0059e272 MOV EDX,dword ptr [ECX] */
    {   /* 0059e274 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e276 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e278 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e27a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e27b CALL dword ptr [EDX + 0x428] */
        uint32_t t_ = rd32((c->r[2] + 0x428u));
        c->r[4] -= 4; wr32(c->r[4], 0x59e281u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59e27bu; recomp_jump(c, 0x59e281u); return;
}
__attribute__((noinline)) void fn_0059e281(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e281 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 0059e287 MOV EAX,dword ptr [ECX] */
    {   /* 0059e289 CALL dword ptr [EAX + 0x2c0] */
        uint32_t t_ = rd32((c->r[0] + 0x2c0u));
        c->r[4] -= 4; wr32(c->r[4], 0x59e28fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59e289u; recomp_jump(c, 0x59e28fu); return;
}
__attribute__((noinline)) void fn_0059e28f(X86 *RECOMP_CTX c) {
    {   /* 0059e28f CALL 0x59ceb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e294u);
        recomp_call(c, 0x59ceb0u);
    }
    c->eip = 0x59e28fu; recomp_jump(c, 0x59e294u); return;
}
__attribute__((noinline)) void fn_0059e294(X86 *RECOMP_CTX c) {
    wr32(0xabf5a4u, (uint32_t)(0xffffffffu));  /* 0059e294 MOV dword ptr [0xabf5a4],0xffffffff */
    wr8(0xae2c98u, (uint8_t)(0x0u));  /* 0059e29e MOV byte ptr [0xae2c98],0x0 */
    c->eip = 0x59e2a5u; recomp_jump(c, 0x59dd2au); return;  /* 0059e2a5 JMP 0x59dd2a */
}
__attribute__((noinline)) void fn_0059e2aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0059e2aa MOV EAX,dword ptr [ESI] */
    {   /* 0059e2ac TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e2aeu; recomp_jump(c, 0x59e2f2u); return; }  /* 0059e2ae JE 0x59e2f2 */
    c->eip = 0x59e2aeu; recomp_jump(c, 0x59e2b0u); return;
}
__attribute__((noinline)) void fn_0059e2b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0059e2b0 MOV EAX,dword ptr [EAX] */
    {   /* 0059e2b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e2b4u; recomp_jump(c, 0x59e2f2u); return; }  /* 0059e2b4 JE 0x59e2f2 */
    c->eip = 0x59e2b4u; recomp_jump(c, 0x59e2b6u); return;
}
__attribute__((noinline)) void fn_0059e2b6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0059e2b6 MOV ECX,EAX */
    {   /* 0059e2b8 CALL 0x41d4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e2bdu);
        recomp_call(c, 0x41d4d0u);
    }
    c->eip = 0x59e2b8u; recomp_jump(c, 0x59e2bdu); return;
}
__attribute__((noinline)) void fn_0059e2bd(X86 *RECOMP_CTX c) {
    {   /* 0059e2bd TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e2bfu; recomp_jump(c, 0x59e2f2u); return; }  /* 0059e2bf JE 0x59e2f2 */
    c->eip = 0x59e2bfu; recomp_jump(c, 0x59e2c1u); return;
}
__attribute__((noinline)) void fn_0059e2c1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 0059e2c1 MOV ECX,dword ptr [ESI] */
    c->r[1] = rd32(c->r[1]);  /* 0059e2c3 MOV ECX,dword ptr [ECX] */
    {   /* 0059e2c5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e2c7 CALL 0x41d4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e2ccu);
        recomp_call(c, 0x41d4a0u);
    }
    c->eip = 0x59e2c7u; recomp_jump(c, 0x59e2ccu); return;
}
__attribute__((noinline)) void fn_0059e2cc(X86 *RECOMP_CTX c) {
    {   /* 0059e2cc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e2ceu; recomp_jump(c, 0x59e2f2u); return; }  /* 0059e2ce JE 0x59e2f2 */
    c->eip = 0x59e2ceu; recomp_jump(c, 0x59e2d0u); return;
}
__attribute__((noinline)) void fn_0059e2d0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadef98u);  /* 0059e2d0 MOV EDX,dword ptr [0xadef98] */
    {   /* 0059e2d6 PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e2db PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e2dd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e2df PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e2e0 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e2e5u);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x59e2e0u; recomp_jump(c, 0x59e2e5u); return;
}
__attribute__((noinline)) void fn_0059e2e5(X86 *RECOMP_CTX c) {
    {   /* 0059e2e5 ADD ESP,0x10 */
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
    {   /* 0059e2e8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059e2e9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059e2ea POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059e2eb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059e2ec ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e2ef RET 0x8 */
}
__attribute__((noinline)) void fn_0059e2f2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0059e2f2 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32(0xad51d4u);  /* 0059e2f5 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e2fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e2fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e2ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e300 CALL 0x5d5ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e305u);
        recomp_call(c, 0x5d5ca0u);
    }
    c->eip = 0x59e300u; recomp_jump(c, 0x59e305u); return;
}
__attribute__((noinline)) void fn_0059e305(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0059e305 MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0059e309 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0059e30d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e30f SUB ESP,0xc */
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
    c->r[1] = c->r[4];  /* 0059e312 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0059e314 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0059e316 MOV EDX,dword ptr [ESP + 0x28] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 0059e31a MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[3] + 0x50u), (uint32_t)(c->r[6]));  /* 0059e31d MOV dword ptr [EBX + 0x50],ESI */
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0059e320 MOV ESI,dword ptr [ESI + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0059e323 MOV dword ptr [ECX + 0x8],EDX */
    {   /* 0059e326 CALL 0x59d8a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e32bu);
        recomp_call(c, 0x59d8a0u);
    }
    c->eip = 0x59e326u; recomp_jump(c, 0x59e32bu); return;
}
__attribute__((noinline)) void fn_0059e32b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x4u))) & 0xffu);  /* 0059e32b MOV AL,byte ptr [ESI + 0x4] */
    {   /* 0059e32e ADD ESP,0x10 */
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
    {   /* 0059e331 CMP AL,0x15 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x15u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e333u; recomp_jump(c, 0x59e351u); return; }  /* 0059e333 JNE 0x59e351 */
    c->eip = 0x59e333u; recomp_jump(c, 0x59e335u); return;
}
__attribute__((noinline)) void fn_0059e335(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e335 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e33b CALL 0x6494c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e340u);
        recomp_call(c, 0x6494c0u);
    }
    c->eip = 0x59e33bu; recomp_jump(c, 0x59e340u); return;
}
__attribute__((noinline)) void fn_0059e340(X86 *RECOMP_CTX c) {
    {   /* 0059e340 CMP ESI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x59e342u; recomp_jump(c, 0x59e351u); return; }  /* 0059e342 JNE 0x59e351 */
    c->eip = 0x59e342u; recomp_jump(c, 0x59e344u); return;
}
__attribute__((noinline)) void fn_0059e344(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e344 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e34a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e34c CALL 0x651010 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e351u);
        recomp_call(c, 0x651010u);
    }
    c->eip = 0x59e34cu; recomp_jump(c, 0x59e351u); return;
}
__attribute__((noinline)) void fn_0059e351(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e351 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e357 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e359 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e35a CALL 0x5db140 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e35fu);
        recomp_call(c, 0x5db140u);
    }
    c->eip = 0x59e35au; recomp_jump(c, 0x59e35fu); return;
}
__attribute__((noinline)) void fn_0059e35f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e35f MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e365 CALL 0x651ac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e36au);
        recomp_call(c, 0x651ac0u);
    }
    c->eip = 0x59e365u; recomp_jump(c, 0x59e36au); return;
}
__attribute__((noinline)) void fn_0059e36a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0059e36a MOV EAX,dword ptr [0xad51d4] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0059e36f MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0059e372 MOV EDX,dword ptr [ECX] */
    {   /* 0059e374 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e376 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e378 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e37a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e37b CALL dword ptr [EDX + 0x428] */
        uint32_t t_ = rd32((c->r[2] + 0x428u));
        c->r[4] -= 4; wr32(c->r[4], 0x59e381u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59e37bu; recomp_jump(c, 0x59e381u); return;
}
__attribute__((noinline)) void fn_0059e381(X86 *RECOMP_CTX c) {
    {   /* 0059e381 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059e382 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059e383 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059e384 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059e385 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e388 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e38b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0059e38b MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 0059e38e PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e393 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e398u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59e393u; recomp_jump(c, 0x59e398u); return;
}
__attribute__((noinline)) void fn_0059e398(X86 *RECOMP_CTX c) {
    {   /* 0059e398 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e39du);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59e398u; recomp_jump(c, 0x59e39du); return;
}
__attribute__((noinline)) void fn_0059e39d(X86 *RECOMP_CTX c) {
    {   /* 0059e39d CMP EDI,0x7 */
        uint32_t a_ = c->r[7], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 0059e3a0 MOV ESI,EAX */
    if (!c->eflags_zf) { c->eip = 0x59e3a2u; recomp_jump(c, 0x59e3a7u); return; }  /* 0059e3a2 JNE 0x59e3a7 */
    c->eip = 0x59e3a2u; recomp_jump(c, 0x59e3a4u); return;
}
__attribute__((noinline)) void fn_0059e3a4(X86 *RECOMP_CTX c) {
    {   /* 0059e3a4 DEC ESI */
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
    c->eip = 0x59e3a5u; recomp_jump(c, 0x59e3a8u); return;  /* 0059e3a5 JMP 0x59e3a8 */
}
__attribute__((noinline)) void fn_0059e3a7(X86 *RECOMP_CTX c) {
    {   /* 0059e3a7 INC ESI */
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
    c->eip = 0x59e3a7u; recomp_jump(c, 0x59e3a8u); return;
}
__attribute__((noinline)) void fn_0059e3a8(X86 *RECOMP_CTX c) {
    {   /* 0059e3a8 CMP ESI,0x1 */
        uint32_t a_ = c->r[6], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 0059e3ab MOV dword ptr [ESP + 0x24],ESI */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59e3afu; recomp_jump(c, 0x59e3b8u); return; }  /* 0059e3af JGE 0x59e3b8 */
    c->eip = 0x59e3afu; recomp_jump(c, 0x59e3b1u); return;
}
__attribute__((noinline)) void fn_0059e3b1(X86 *RECOMP_CTX c) {
    c->r[6] = 0x5u;  /* 0059e3b1 MOV ESI,0x5 */
    c->eip = 0x59e3b6u; recomp_jump(c, 0x59e3c2u); return;  /* 0059e3b6 JMP 0x59e3c2 */
}
__attribute__((noinline)) void fn_0059e3b8(X86 *RECOMP_CTX c) {
    {   /* 0059e3b8 CMP ESI,0x5 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59e3bbu; recomp_jump(c, 0x59e3c6u); return; }  /* 0059e3bb JLE 0x59e3c6 */
    c->eip = 0x59e3bbu; recomp_jump(c, 0x59e3bdu); return;
}
__attribute__((noinline)) void fn_0059e3bd(X86 *RECOMP_CTX c) {
    c->r[6] = 0x1u;  /* 0059e3bd MOV ESI,0x1 */
    c->eip = 0x59e3bdu; recomp_jump(c, 0x59e3c2u); return;
}
__attribute__((noinline)) void fn_0059e3c2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 0059e3c2 MOV dword ptr [ESP + 0x24],ESI */
    c->eip = 0x59e3c2u; recomp_jump(c, 0x59e3c6u); return;
}
__attribute__((noinline)) void fn_0059e3c6(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x24u)));  /* 0059e3c6 FILD dword ptr [ESP + 0x24] */
    {   /* 0059e3ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0059e3cb MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 0059e3ce FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059e3d1 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e3d6 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e3dbu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e3d6u; recomp_jump(c, 0x59e3dbu); return;
}
__attribute__((noinline)) void fn_0059e3db(X86 *RECOMP_CTX c) {
    {   /* 0059e3db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e3dd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0059e3de MOV ECX,EBX */
    {   /* 0059e3e0 CALL 0x59cc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e3e5u);
        recomp_call(c, 0x59cc70u);
    }
    c->eip = 0x59e3e0u; recomp_jump(c, 0x59e3e5u); return;
}
__attribute__((noinline)) void fn_0059e3e5(X86 *RECOMP_CTX c) {
    {   /* 0059e3e5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059e3e6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059e3e7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059e3e8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059e3e9 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e3ec RET 0x8 */
}
__attribute__((noinline)) void fn_0059e410(X86 *RECOMP_CTX c) {
    {   /* 0059e410 PUSH 0x3ea */
        uint32_t v_ = 0x3eau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e415 CALL 0x56f700 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e41au);
        recomp_call(c, 0x56f700u);
    }
    c->eip = 0x59e415u; recomp_jump(c, 0x59e41au); return;
}
__attribute__((noinline)) void fn_0059e41a(X86 *RECOMP_CTX c) {
    {   /* 0059e41a ADD ESP,0x4 */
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
    {   /* 0059e41d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e41fu; recomp_jump(c, 0x59e4b5u); return; }  /* 0059e41f JE 0x59e4b5 */
    c->eip = 0x59e41fu; recomp_jump(c, 0x59e425u); return;
}
__attribute__((noinline)) void fn_0059e425(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0059e425 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0059e429 CMP EAX,0xf */
        uint32_t a_ = c->r[0], b_ = 0xfu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e42cu; recomp_jump(c, 0x59e466u); return; }  /* 0059e42c JNE 0x59e466 */
    c->eip = 0x59e42cu; recomp_jump(c, 0x59e42eu); return;
}
__attribute__((noinline)) void fn_0059e42e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 0059e42e MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0059e433 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 0059e436 PUSH 0xf */
        uint32_t v_ = 0xfu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e438 CALL 0x758ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e43du);
        recomp_call(c, 0x758ec0u);
    }
    c->eip = 0x59e438u; recomp_jump(c, 0x59e43du); return;
}
__attribute__((noinline)) void fn_0059e43d(X86 *RECOMP_CTX c) {
    {   /* 0059e43d CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x59e440u; recomp_jump(c, 0x59e4b5u); return; }  /* 0059e440 JNE 0x59e4b5 */
    c->eip = 0x59e440u; recomp_jump(c, 0x59e442u); return;
}
__attribute__((noinline)) void fn_0059e442(X86 *RECOMP_CTX c) {
    {   /* 0059e442 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e444 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e446 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e44bu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59e446u; recomp_jump(c, 0x59e44bu); return;
}
__attribute__((noinline)) void fn_0059e44b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x88u));  /* 0059e44b MOV EAX,dword ptr [EAX + 0x88] */
    {   /* 0059e451 ADD ESP,0x8 */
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
    {   /* 0059e454 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e456u; recomp_jump(c, 0x59e461u); return; }  /* 0059e456 JE 0x59e461 */
    c->eip = 0x59e456u; recomp_jump(c, 0x59e458u); return;
}
__attribute__((noinline)) void fn_0059e458(X86 *RECOMP_CTX c) {
    {   /* 0059e458 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e459 CALL 0x59da20 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e45eu);
        recomp_call(c, 0x59da20u);
    }
    c->eip = 0x59e459u; recomp_jump(c, 0x59e45eu); return;
}
__attribute__((noinline)) void fn_0059e45e(X86 *RECOMP_CTX c) {
    {   /* 0059e45e ADD ESP,0x4 */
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
    c->eip = 0x59e45eu; recomp_jump(c, 0x59e461u); return;
}
__attribute__((noinline)) void fn_0059e461(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0059e461 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e463 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e466(X86 *RECOMP_CTX c) {
    {   /* 0059e466 CMP EAX,0xd */
        uint32_t a_ = c->r[0], b_ = 0xdu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e469u; recomp_jump(c, 0x59e486u); return; }  /* 0059e469 JNE 0x59e486 */
    c->eip = 0x59e469u; recomp_jump(c, 0x59e46bu); return;
}
__attribute__((noinline)) void fn_0059e46b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0059e46b FLD float ptr [ESP + 0x8] */
    {   /* 0059e46f FCOMP double ptr [0x9ebfb8] */
        fcom(c, ST(c, 0), rdf64(0x9ebfb8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059e475 FNSTSW AX */
    {   /* 0059e477 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e47au; recomp_jump(c, 0x59e4b5u); return; }  /* 0059e47a JNE 0x59e4b5 */
    c->eip = 0x59e47au; recomp_jump(c, 0x59e47cu); return;
}
__attribute__((noinline)) void fn_0059e47c(X86 *RECOMP_CTX c) {
    {   /* 0059e47c CALL 0x598b80 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e481u);
        recomp_call(c, 0x598b80u);
    }
    c->eip = 0x59e47cu; recomp_jump(c, 0x59e481u); return;
}
__attribute__((noinline)) void fn_0059e481(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0059e481 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e483 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e486(X86 *RECOMP_CTX c) {
    {   /* 0059e486 CMP EAX,0xe */
        uint32_t a_ = c->r[0], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e489u; recomp_jump(c, 0x59e4a6u); return; }  /* 0059e489 JNE 0x59e4a6 */
    c->eip = 0x59e489u; recomp_jump(c, 0x59e48bu); return;
}
__attribute__((noinline)) void fn_0059e48b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0059e48b FLD float ptr [ESP + 0x8] */
    {   /* 0059e48f FCOMP double ptr [0x9ebfb8] */
        fcom(c, ST(c, 0), rdf64(0x9ebfb8u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059e495 FNSTSW AX */
    {   /* 0059e497 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e49au; recomp_jump(c, 0x59e4b5u); return; }  /* 0059e49a JNE 0x59e4b5 */
    c->eip = 0x59e49au; recomp_jump(c, 0x59e49cu); return;
}
__attribute__((noinline)) void fn_0059e49c(X86 *RECOMP_CTX c) {
    {   /* 0059e49c CALL 0x598c60 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e4a1u);
        recomp_call(c, 0x598c60u);
    }
    c->eip = 0x59e49cu; recomp_jump(c, 0x59e4a1u); return;
}
__attribute__((noinline)) void fn_0059e4a1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0059e4a1 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e4a3 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e4a6(X86 *RECOMP_CTX c) {
    {   /* 0059e4a6 CMP EAX,0xc */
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
    if (!c->eflags_zf) { c->eip = 0x59e4a9u; recomp_jump(c, 0x59e4b5u); return; }  /* 0059e4a9 JNE 0x59e4b5 */
    c->eip = 0x59e4a9u; recomp_jump(c, 0x59e4abu); return;
}
__attribute__((noinline)) void fn_0059e4ab(X86 *RECOMP_CTX c) {
    {   /* 0059e4ab CALL 0x5b33f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e4b0u);
        recomp_call(c, 0x5b33f0u);
    }
    c->eip = 0x59e4abu; recomp_jump(c, 0x59e4b0u); return;
}
__attribute__((noinline)) void fn_0059e4b0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0059e4b0 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e4b2 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e4b5(X86 *RECOMP_CTX c) {
    {   /* 0059e4b5 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e4b7 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e4c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0059e4c0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0059e4c4 CMP EAX,0xc */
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
    {   /* 0059e4c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0059e4c8 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x59e4cau; recomp_jump(c, 0x59e57bu); return; }  /* 0059e4ca JNE 0x59e57b */
    c->eip = 0x59e4cau; recomp_jump(c, 0x59e4d0u); return;
}
__attribute__((noinline)) void fn_0059e4d0(X86 *RECOMP_CTX c) {
    {   /* 0059e4d0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e4d1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e4d3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e4d5 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e4dau);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59e4d5u; recomp_jump(c, 0x59e4dau); return;
}
__attribute__((noinline)) void fn_0059e4da(X86 *RECOMP_CTX c) {
    {   /* 0059e4da ADD ESP,0x8 */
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
    c->r[7] = c->r[0];  /* 0059e4dd MOV EDI,EAX */
    {   /* 0059e4df CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e4e4u);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x59e4dfu; recomp_jump(c, 0x59e4e4u); return;
}
__attribute__((noinline)) void fn_0059e4e4(X86 *RECOMP_CTX c) {
    {   /* 0059e4e4 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059e4e8 CALL 0x570b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e4edu);
        recomp_call(c, 0x570b60u);
    }
    c->eip = 0x59e4e8u; recomp_jump(c, 0x59e4edu); return;
}
__attribute__((noinline)) void fn_0059e4ed(X86 *RECOMP_CTX c) {
    {   /* 0059e4ed FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0059e4f3 FADD float ptr [EDI + 0x28] */
        double v_ = (double)rdf32((c->r[7] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0059e4f6 FSUBR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 0059e4fa CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e4ffu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59e4fau; recomp_jump(c, 0x59e4ffu); return;
}
__attribute__((noinline)) void fn_0059e4ff(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0059e4ff MOV ECX,dword ptr [ESI + 0x30] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0059e502 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0059e506 FILD dword ptr [ESP + 0xc] */
    {   /* 0059e50a FADD float ptr [ESI + 0x48] */
        double v_ = (double)rdf32((c->r[6] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0059e50d FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059e511 CALL 0x57c7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e516u);
        recomp_call(c, 0x57c7c0u);
    }
    c->eip = 0x59e511u; recomp_jump(c, 0x59e516u); return;
}
__attribute__((noinline)) void fn_0059e516(X86 *RECOMP_CTX c) {
    {   /* 0059e516 FSUBR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 0059e51a MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 0059e51d PUSH 0xfb6 */
        uint32_t v_ = 0xfb6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e522 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059e526 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e52bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59e526u; recomp_jump(c, 0x59e52bu); return;
}
__attribute__((noinline)) void fn_0059e52b(X86 *RECOMP_CTX c) {
    {   /* 0059e52b FDIVR float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, fdivz(c, v_, ST(c, 0))));
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 0059e52f MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 0059e532 PUSH 0xce6e6b28 */
        uint32_t v_ = 0xce6e6b28u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e537 PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e53c FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059e540 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e545u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e540u; recomp_jump(c, 0x59e545u); return;
}
__attribute__((noinline)) void fn_0059e545(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0059e545 FLD float ptr [ESP + 0xc] */
    {   /* 0059e549 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e54eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59e549u; recomp_jump(c, 0x59e54eu); return;
}
__attribute__((noinline)) void fn_0059e54e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0059e54e MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 0059e552 FILD dword ptr [ESP + 0xc] */
    {   /* 0059e556 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 0059e557 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 0059e55a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059e55d PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e562 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e567u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e562u; recomp_jump(c, 0x59e567u); return;
}
__attribute__((noinline)) void fn_0059e567(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 0059e567 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 0059e56a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e56c PUSH 0xfb7 */
        uint32_t v_ = 0xfb7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e571 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e576u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e571u; recomp_jump(c, 0x59e576u); return;
}
__attribute__((noinline)) void fn_0059e576(X86 *RECOMP_CTX c) {
    {   /* 0059e576 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059e577 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e578 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e57b(X86 *RECOMP_CTX c) {
    {   /* 0059e57b CMP EAX,0x3e9 */
        uint32_t a_ = c->r[0], b_ = 0x3e9u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59e580u; recomp_jump(c, 0x59e5b4u); return; }  /* 0059e580 JL 0x59e5b4 */
    c->eip = 0x59e580u; recomp_jump(c, 0x59e582u); return;
}
__attribute__((noinline)) void fn_0059e582(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae2c99u)) & 0xffu);  /* 0059e582 MOV AL,byte ptr [0xae2c99] */
    {   /* 0059e587 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e589u; recomp_jump(c, 0x59e5b4u); return; }  /* 0059e589 JE 0x59e5b4 */
    c->eip = 0x59e589u; recomp_jump(c, 0x59e58bu); return;
}
__attribute__((noinline)) void fn_0059e58b(X86 *RECOMP_CTX c) {
    {   /* 0059e58b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e58d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e58f CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e594u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59e58fu; recomp_jump(c, 0x59e594u); return;
}
__attribute__((noinline)) void fn_0059e594(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x3cu)));  /* 0059e594 FLD float ptr [EAX + 0x3c] */
    {   /* 0059e597 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    {   /* 0059e59d ADD ESP,0x8 */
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
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059e5a0 FNSTSW AX */
    {   /* 0059e5a2 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e5a5u; recomp_jump(c, 0x59e5b4u); return; }  /* 0059e5a5 JNE 0x59e5b4 */
    c->eip = 0x59e5a5u; recomp_jump(c, 0x59e5a7u); return;
}
__attribute__((noinline)) void fn_0059e5a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0059e5a7 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0059e5ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e5ac CALL 0x59da20 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e5b1u);
        recomp_call(c, 0x59da20u);
    }
    c->eip = 0x59e5acu; recomp_jump(c, 0x59e5b1u); return;
}
__attribute__((noinline)) void fn_0059e5b1(X86 *RECOMP_CTX c) {
    {   /* 0059e5b1 ADD ESP,0x4 */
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
    c->eip = 0x59e5b1u; recomp_jump(c, 0x59e5b4u); return;
}
__attribute__((noinline)) void fn_0059e5b4(X86 *RECOMP_CTX c) {
    {   /* 0059e5b4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e5b5 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e5c0(X86 *RECOMP_CTX c) {
    {   /* 0059e5c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0059e5c1 MOV ESI,ECX */
    {   /* 0059e5c3 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e5c8u);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x59e5c3u; recomp_jump(c, 0x59e5c8u); return;
}
__attribute__((noinline)) void fn_0059e5c8(X86 *RECOMP_CTX c) {
    {   /* 0059e5c8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 0059e5ca MOV dword ptr [ESI + 0x28],EAX */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 0059e5cd MOV dword ptr [ESI + 0x30],EAX */
    wr32(c->r[6], (uint32_t)(0xa28874u));  /* 0059e5d0 MOV dword ptr [ESI],0xa28874 */
    wr32((c->r[6] + 0x2cu), (uint32_t)(0x3u));  /* 0059e5d6 MOV dword ptr [ESI + 0x2c],0x3 */
    c->r[0] = c->r[6];  /* 0059e5dd MOV EAX,ESI */
    {   /* 0059e5df POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059e5e0 RET */
}
__attribute__((noinline)) void fn_0059e5f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0x403u;  /* 0059e5f0 MOV EAX,0x403 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059e5f5 RET */
}
__attribute__((noinline)) void fn_0059e600(X86 *RECOMP_CTX c) {
    wr32(c->r[1], (uint32_t)(0xa28874u));  /* 0059e600 MOV dword ptr [ECX],0xa28874 */
    c->eip = 0x59e606u; recomp_jump(c, 0x578930u); return;  /* 0059e606 JMP 0x578930 */
}
__attribute__((noinline)) void fn_0059e610(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0059e610 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0059e614 SUB EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    if (!c->eflags_zf) { c->eip = 0x59e617u; recomp_jump(c, 0x59e620u); return; }  /* 0059e617 JNE 0x59e620 */
    c->eip = 0x59e617u; recomp_jump(c, 0x59e619u); return;
}
__attribute__((noinline)) void fn_0059e619(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0059e619 MOV EAX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x28u), (uint32_t)(c->r[0]));  /* 0059e61d MOV dword ptr [ECX + 0x28],EAX */
    c->eip = 0x59e61du; recomp_jump(c, 0x59e620u); return;
}
__attribute__((noinline)) void fn_0059e620(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e620 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e630(X86 *RECOMP_CTX c) {
    {   /* 0059e630 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0059e631 MOV ESI,ECX */
    c->r[0] = rd32(c->r[6]);  /* 0059e633 MOV EAX,dword ptr [ESI] */
    {   /* 0059e635 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e636 CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x59e639u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59e636u; recomp_jump(c, 0x59e639u); return;
}
__attribute__((noinline)) void fn_0059e639(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0059e639 MOV EDI,EAX */
    {   /* 0059e63b CALL 0x56c360 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e640u);
        recomp_call(c, 0x56c360u);
    }
    c->eip = 0x59e63bu; recomp_jump(c, 0x59e640u); return;
}
__attribute__((noinline)) void fn_0059e640(X86 *RECOMP_CTX c) {
    {   /* 0059e640 CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x59e642u; recomp_jump(c, 0x59e675u); return; }  /* 0059e642 JNE 0x59e675 */
    c->eip = 0x59e642u; recomp_jump(c, 0x59e644u); return;
}
__attribute__((noinline)) void fn_0059e644(X86 *RECOMP_CTX c) {
    {   /* 0059e644 CMP dword ptr [ESP + 0xc],0xa */
        uint32_t ad_ = (c->r[4] + 0xcu);
        uint32_t a_ = rd32(ad_), b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e649u; recomp_jump(c, 0x59e675u); return; }  /* 0059e649 JNE 0x59e675 */
    c->eip = 0x59e649u; recomp_jump(c, 0x59e64bu); return;
}
__attribute__((noinline)) void fn_0059e64b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 0059e64b MOV EAX,dword ptr [ESI + 0x2c] */
    {   /* 0059e64e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59e650u; recomp_jump(c, 0x59e675u); return; }  /* 0059e650 JLE 0x59e675 */
    c->eip = 0x59e650u; recomp_jump(c, 0x59e652u); return;
}
__attribute__((noinline)) void fn_0059e652(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade800u);  /* 0059e652 MOV ECX,dword ptr [0xade800] */
    c->r[2] = rd32(0xadf428u);  /* 0059e658 MOV EDX,dword ptr [0xadf428] */
    {   /* 0059e65e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e660 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e661 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e663 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e665 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e666 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e66bu);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x59e666u; recomp_jump(c, 0x59e66bu); return;
}
__attribute__((noinline)) void fn_0059e66b(X86 *RECOMP_CTX c) {
    {   /* 0059e66b ADD ESP,0x14 */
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
    {   /* 0059e66e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0059e66f MOV AL,0x1 */
    {   /* 0059e671 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e672 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e675(X86 *RECOMP_CTX c) {
    {   /* 0059e675 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059e676 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059e678 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e679 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e680(X86 *RECOMP_CTX c) {
    {   /* 0059e680 CMP dword ptr [ESP + 0x4],0x3 */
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
    {   /* 0059e685 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0059e686 MOV EDI,ECX */
    if (!c->eflags_zf) { c->eip = 0x59e688u; recomp_jump(c, 0x59e6e7u); return; }  /* 0059e688 JNE 0x59e6e7 */
    c->eip = 0x59e688u; recomp_jump(c, 0x59e68au); return;
}
__attribute__((noinline)) void fn_0059e68a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0059e68a MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0059e68e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e68f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e690 PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e695 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e69au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59e695u; recomp_jump(c, 0x59e69au); return;
}
__attribute__((noinline)) void fn_0059e69a(X86 *RECOMP_CTX c) {
    {   /* 0059e69a CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e69fu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59e69au; recomp_jump(c, 0x59e69fu); return;
}
__attribute__((noinline)) void fn_0059e69f(X86 *RECOMP_CTX c) {
    {   /* 0059e69f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e6a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e6a2 CALL 0x559c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e6a7u);
        recomp_call(c, 0x559c90u);
    }
    c->eip = 0x59e6a2u; recomp_jump(c, 0x59e6a7u); return;
}
__attribute__((noinline)) void fn_0059e6a7(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 0059e6a7 MOV EBX,dword ptr [EDI + 0x4] */
    c->r[6] = c->r[0];  /* 0059e6aa MOV ESI,EAX */
    {   /* 0059e6ac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e6ad CALL 0x559c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e6b2u);
        recomp_call(c, 0x559c00u);
    }
    c->eip = 0x59e6adu; recomp_jump(c, 0x59e6b2u); return;
}
__attribute__((noinline)) void fn_0059e6b2(X86 *RECOMP_CTX c) {
    {   /* 0059e6b2 ADD ESP,0xc */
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
    {   /* 0059e6b5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e6b6 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0059e6bb MOV ECX,EBX */
    {   /* 0059e6bd CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e6c2u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59e6bdu; recomp_jump(c, 0x59e6c2u); return;
}
__attribute__((noinline)) void fn_0059e6c2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0059e6c2 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0059e6c5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e6c6 CALL 0x559be0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e6cbu);
        recomp_call(c, 0x559be0u);
    }
    c->eip = 0x59e6c6u; recomp_jump(c, 0x59e6cbu); return;
}
__attribute__((noinline)) void fn_0059e6cb(X86 *RECOMP_CTX c) {
    {   /* 0059e6cb ADD ESP,0x4 */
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
    {   /* 0059e6ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e6cf PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059e6d4 MOV ECX,EDI */
    {   /* 0059e6d6 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e6dbu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59e6d6u; recomp_jump(c, 0x59e6dbu); return;
}
__attribute__((noinline)) void fn_0059e6db(X86 *RECOMP_CTX c) {
    {   /* 0059e6db PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e6dd CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e6e2u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x59e6ddu; recomp_jump(c, 0x59e6e2u); return;
}
__attribute__((noinline)) void fn_0059e6e2(X86 *RECOMP_CTX c) {
    {   /* 0059e6e2 ADD ESP,0x4 */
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
    {   /* 0059e6e5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059e6e6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x59e6e6u; recomp_jump(c, 0x59e6e7u); return;
}
__attribute__((noinline)) void fn_0059e6e7(X86 *RECOMP_CTX c) {
    {   /* 0059e6e7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e6e8 RET 0x8 */
}
__attribute__((noinline)) void fn_0059e6f0(X86 *RECOMP_CTX c) {
    {   /* 0059e6f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0059e6f1 MOV ESI,ECX */
    {   /* 0059e6f3 CALL 0x59e600 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e6f8u);
        recomp_call(c, 0x59e600u);
    }
    c->eip = 0x59e6f3u; recomp_jump(c, 0x59e6f8u); return;
}
__attribute__((noinline)) void fn_0059e6f8(X86 *RECOMP_CTX c) {
    {   /* 0059e6f8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e6fdu; recomp_jump(c, 0x59e708u); return; }  /* 0059e6fd JE 0x59e708 */
    c->eip = 0x59e6fdu; recomp_jump(c, 0x59e6ffu); return;
}
__attribute__((noinline)) void fn_0059e6ff(X86 *RECOMP_CTX c) {
    {   /* 0059e6ff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e700 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e705u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59e700u; recomp_jump(c, 0x59e705u); return;
}
__attribute__((noinline)) void fn_0059e705(X86 *RECOMP_CTX c) {
    {   /* 0059e705 ADD ESP,0x4 */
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
    c->eip = 0x59e705u; recomp_jump(c, 0x59e708u); return;
}
__attribute__((noinline)) void fn_0059e708(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0059e708 MOV EAX,ESI */
    {   /* 0059e70a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0059e70b RET 0x4 */
}
__attribute__((noinline)) void fn_0059e710(X86 *RECOMP_CTX c) {
    {   /* 0059e710 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[1] + 0x28u));  /* 0059e711 MOV EAX,dword ptr [ECX + 0x28] */
    {   /* 0059e714 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e715 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e716 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x34u));  /* 0059e717 MOV EDI,dword ptr [EAX + 0x34] */
    {   /* 0059e71a OR EBP,0xffffffff */
        uint32_t r_ = (c->r[5] | 0xffffffffu) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059e71d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[5];  /* 0059e71f MOV EBX,EBP */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[5]));  /* 0059e721 MOV dword ptr [ESP + 0xc],EBP */
    if (c->eflags_zf) { c->eip = 0x59e725u; recomp_jump(c, 0x59e789u); return; }  /* 0059e725 JE 0x59e789 */
    c->eip = 0x59e725u; recomp_jump(c, 0x59e727u); return;
}
__attribute__((noinline)) void fn_0059e727(X86 *RECOMP_CTX c) {
    {   /* 0059e727 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59e727u; recomp_jump(c, 0x59e728u); return;
}
__attribute__((noinline)) void fn_0059e728(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 0059e728 MOV ESI,dword ptr [EDI + 0x8] */
    c->r[0] = (c->r[7] + 0x8u);  /* 0059e72b LEA EAX,dword ptr [EDI + 0x8] */
    c->r[7] = rd32(c->r[7]);  /* 0059e72e MOV EDI,dword ptr [EDI] */
    {   /* 0059e730 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059e735 MOV ECX,ESI */
    {   /* 0059e737 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e73cu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59e737u; recomp_jump(c, 0x59e73cu); return;
}
__attribute__((noinline)) void fn_0059e73c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0059e73c FLD float ptr [0x9f5b50] */
    {   /* 0059e742 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059e744 FNSTSW AX */
    {   /* 0059e746 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59e749u; recomp_jump(c, 0x59e784u); return; }  /* 0059e749 JP 0x59e784 */
    c->eip = 0x59e749u; recomp_jump(c, 0x59e74bu); return;
}
__attribute__((noinline)) void fn_0059e74b(X86 *RECOMP_CTX c) {
    {   /* 0059e74b PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059e750 MOV ECX,ESI */
    {   /* 0059e752 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e757u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59e752u; recomp_jump(c, 0x59e757u); return;
}
__attribute__((noinline)) void fn_0059e757(X86 *RECOMP_CTX c) {
    {   /* 0059e757 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e75cu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59e757u; recomp_jump(c, 0x59e75cu); return;
}
__attribute__((noinline)) void fn_0059e75c(X86 *RECOMP_CTX c) {
    {   /* 0059e75c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e75d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e75f CALL 0x559c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e764u);
        recomp_call(c, 0x559c90u);
    }
    c->eip = 0x59e75fu; recomp_jump(c, 0x59e764u); return;
}
__attribute__((noinline)) void fn_0059e764(X86 *RECOMP_CTX c) {
    {   /* 0059e764 ADD ESP,0x8 */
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
    {   /* 0059e767 CMP EBX,-0x1 */
        uint32_t a_ = c->r[3], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e76au; recomp_jump(c, 0x59e770u); return; }  /* 0059e76a JNE 0x59e770 */
    c->eip = 0x59e76au; recomp_jump(c, 0x59e76cu); return;
}
__attribute__((noinline)) void fn_0059e76c(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0059e76c MOV EBX,EAX */
    c->eip = 0x59e76eu; recomp_jump(c, 0x59e784u); return;  /* 0059e76e JMP 0x59e784 */
}
__attribute__((noinline)) void fn_0059e770(X86 *RECOMP_CTX c) {
    {   /* 0059e770 CMP dword ptr [ESP + 0x10],-0x1 */
        uint32_t ad_ = (c->r[4] + 0x10u);
        uint32_t a_ = rd32(ad_), b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e775u; recomp_jump(c, 0x59e77du); return; }  /* 0059e775 JNE 0x59e77d */
    c->eip = 0x59e775u; recomp_jump(c, 0x59e777u); return;
}
__attribute__((noinline)) void fn_0059e777(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0059e777 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x59e77bu; recomp_jump(c, 0x59e784u); return;  /* 0059e77b JMP 0x59e784 */
}
__attribute__((noinline)) void fn_0059e77d(X86 *RECOMP_CTX c) {
    {   /* 0059e77d CMP EBP,-0x1 */
        uint32_t a_ = c->r[5], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e780u; recomp_jump(c, 0x59e784u); return; }  /* 0059e780 JNE 0x59e784 */
    c->eip = 0x59e780u; recomp_jump(c, 0x59e782u); return;
}
__attribute__((noinline)) void fn_0059e782(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0059e782 MOV EBP,EAX */
    c->eip = 0x59e782u; recomp_jump(c, 0x59e784u); return;
}
__attribute__((noinline)) void fn_0059e784(X86 *RECOMP_CTX c) {
    {   /* 0059e784 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59e786u; recomp_jump(c, 0x59e728u); return; }  /* 0059e786 JNE 0x59e728 */
    c->eip = 0x59e786u; recomp_jump(c, 0x59e788u); return;
}
__attribute__((noinline)) void fn_0059e788(X86 *RECOMP_CTX c) {
    {   /* 0059e788 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x59e788u; recomp_jump(c, 0x59e789u); return;
}
__attribute__((noinline)) void fn_0059e789(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0059e789 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0059e78d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e78e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 0059e78f MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e795 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e796 CALL 0x659b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e79bu);
        recomp_call(c, 0x659b30u);
    }
    c->eip = 0x59e796u; recomp_jump(c, 0x59e79bu); return;
}
__attribute__((noinline)) void fn_0059e79b(X86 *RECOMP_CTX c) {
    {   /* 0059e79b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059e79c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059e79d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0059e79e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059e79f RET */
}
__attribute__((noinline)) void fn_0059e7a0(X86 *RECOMP_CTX c) {
    {   /* 0059e7a0 CMP word ptr [0xabee72],0x1a */
        uint32_t ad_ = 0xabee72u;
        uint32_t a_ = rd16(ad_), b_ = 0x1au;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x59e7a8u; recomp_jump(c, 0x59e7bcu); return; }  /* 0059e7a8 JBE 0x59e7bc */
    c->eip = 0x59e7a8u; recomp_jump(c, 0x59e7aau); return;
}
__attribute__((noinline)) void fn_0059e7aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xabee6cu);  /* 0059e7aa MOV EAX,dword ptr [0xabee6c] */
    c->r[1] = rd32((c->r[0] + 0x68u));  /* 0059e7af MOV ECX,dword ptr [EAX + 0x68] */
    {   /* 0059e7b2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e7b4u; recomp_jump(c, 0x59e7bcu); return; }  /* 0059e7b4 JE 0x59e7bc */
    c->eip = 0x59e7b4u; recomp_jump(c, 0x59e7b6u); return;
}
__attribute__((noinline)) void fn_0059e7b6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0059e7b6 MOV EDX,dword ptr [ECX] */
    {   /* 0059e7b8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e7ba CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x59e7bcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59e7bau; recomp_jump(c, 0x59e7bcu); return;
}
__attribute__((noinline)) void fn_0059e7bc(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059e7bc RET */
}
__attribute__((noinline)) void fn_0059e7c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 0059e7c0 MOV EAX,dword ptr [0xad51a8] */
    {   /* 0059e7c5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x20u));  /* 0059e7c6 MOV ESI,dword ptr [EAX + 0x20] */
    {   /* 0059e7c9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059e7cb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x59e7ccu; recomp_jump(c, 0x59e7e9u); return; }  /* 0059e7cc JE 0x59e7e9 */
    c->eip = 0x59e7ccu; recomp_jump(c, 0x59e7ceu); return;
}
__attribute__((noinline)) void fn_0059e7ce(X86 *RECOMP_CTX c) {
    {   /* 0059e7ce PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e7d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e7d2 PUSH 0xffff */
        uint32_t v_ = 0xffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059e7d7 MOV ECX,ESI */
    {   /* 0059e7d9 CALL 0x692e00 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e7deu);
        recomp_call(c, 0x692e00u);
    }
    c->eip = 0x59e7d9u; recomp_jump(c, 0x59e7deu); return;
}
__attribute__((noinline)) void fn_0059e7de(X86 *RECOMP_CTX c) {
    {   /* 0059e7de TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e7e0u; recomp_jump(c, 0x59e7e9u); return; }  /* 0059e7e0 JE 0x59e7e9 */
    c->eip = 0x59e7e0u; recomp_jump(c, 0x59e7e2u); return;
}
__attribute__((noinline)) void fn_0059e7e2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059e7e2 MOV ECX,ESI */
    {   /* 0059e7e4 CALL 0x692360 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e7e9u);
        recomp_call(c, 0x692360u);
    }
    c->eip = 0x59e7e4u; recomp_jump(c, 0x59e7e9u); return;
}
__attribute__((noinline)) void fn_0059e7e9(X86 *RECOMP_CTX c) {
    {   /* 0059e7e9 PUSH 0x403 */
        uint32_t v_ = 0x403u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e7ee CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e7f3u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59e7eeu; recomp_jump(c, 0x59e7f3u); return;
}
__attribute__((noinline)) void fn_0059e7f3(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0059e7f3 MOV EDI,EAX */
    {   /* 0059e7f5 ADD ESP,0x4 */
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
    {   /* 0059e7f8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e7fau; recomp_jump(c, 0x59e82au); return; }  /* 0059e7fa JE 0x59e82a */
    c->eip = 0x59e7fau; recomp_jump(c, 0x59e7fcu); return;
}
__attribute__((noinline)) void fn_0059e7fc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0059e7fc MOV ECX,EDI */
    {   /* 0059e7fe CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e803u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59e7feu; recomp_jump(c, 0x59e803u); return;
}
__attribute__((noinline)) void fn_0059e803(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059e803 MOV ESI,EAX */
    {   /* 0059e805 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e807u; recomp_jump(c, 0x59e82au); return; }  /* 0059e807 JE 0x59e82a */
    c->eip = 0x59e807u; recomp_jump(c, 0x59e809u); return;
}
__attribute__((noinline)) void fn_0059e809(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059e809 MOV ECX,ESI */
    {   /* 0059e80b CALL 0x59e710 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e810u);
        recomp_call(c, 0x59e710u);
    }
    c->eip = 0x59e80bu; recomp_jump(c, 0x59e810u); return;
}
__attribute__((noinline)) void fn_0059e810(X86 *RECOMP_CTX c) {
    {   /* 0059e810 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e815 PUSH 0x1772 */
        uint32_t v_ = 0x1772u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059e81a MOV ECX,EDI */
    {   /* 0059e81c CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e821u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e81cu; recomp_jump(c, 0x59e821u); return;
}
__attribute__((noinline)) void fn_0059e821(X86 *RECOMP_CTX c) {
    {   /* 0059e821 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = c->r[6];  /* 0059e822 MOV ECX,ESI */
    {   /* 0059e824 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x59e825u; recomp_jump(c, 0x5779c0u); return;  /* 0059e825 JMP 0x5779c0 */
}
__attribute__((noinline)) void fn_0059e82a(X86 *RECOMP_CTX c) {
    {   /* 0059e82a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059e82b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059e82c RET */
}
__attribute__((noinline)) void fn_0059e830(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0059e830 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0059e834 CMP EAX,0x1 */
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
    {   /* 0059e837 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0059e838 MOV EBP,ECX */
    if (!c->eflags_zf) { c->eip = 0x59e83au; recomp_jump(c, 0x59e84fu); return; }  /* 0059e83a JNE 0x59e84f */
    c->eip = 0x59e83au; recomp_jump(c, 0x59e83cu); return;
}
__attribute__((noinline)) void fn_0059e83c(X86 *RECOMP_CTX c) {
    {   /* 0059e83c CALL 0x59e7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e841u);
        recomp_call(c, 0x59e7c0u);
    }
    c->eip = 0x59e83cu; recomp_jump(c, 0x59e841u); return;
}
__attribute__((noinline)) void fn_0059e841(X86 *RECOMP_CTX c) {
    {   /* 0059e841 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e843 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e848u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x59e843u; recomp_jump(c, 0x59e848u); return;
}
__attribute__((noinline)) void fn_0059e848(X86 *RECOMP_CTX c) {
    {   /* 0059e848 ADD ESP,0x4 */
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
    {   /* 0059e84b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059e84c RET 0x8 */
}
__attribute__((noinline)) void fn_0059e84f(X86 *RECOMP_CTX c) {
    {   /* 0059e84f CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x59e852u; recomp_jump(c, 0x59ea0cu); return; }  /* 0059e852 JNE 0x59ea0c */
    c->eip = 0x59e852u; recomp_jump(c, 0x59e858u); return;
}
__attribute__((noinline)) void fn_0059e858(X86 *RECOMP_CTX c) {
    {   /* 0059e858 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0059e859 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0059e85d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e85e PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059e863 MOV ECX,ESI */
    {   /* 0059e865 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e86au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59e865u; recomp_jump(c, 0x59e86au); return;
}
__attribute__((noinline)) void fn_0059e86a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0059e86a FLD float ptr [0x9eb4e0] */
    {   /* 0059e870 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0059e872 MOV ECX,ESI */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059e874 FNSTSW AX */
    {   /* 0059e876 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59e879u; recomp_jump(c, 0x59e8ffu); return; }  /* 0059e879 JP 0x59e8ff */
    c->eip = 0x59e879u; recomp_jump(c, 0x59e87fu); return;
}
__attribute__((noinline)) void fn_0059e87f(X86 *RECOMP_CTX c) {
    {   /* 0059e87f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e880 PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e885 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e88au);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59e885u; recomp_jump(c, 0x59e88au); return;
}
__attribute__((noinline)) void fn_0059e88a(X86 *RECOMP_CTX c) {
    {   /* 0059e88a CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e88fu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59e88au; recomp_jump(c, 0x59e88fu); return;
}
__attribute__((noinline)) void fn_0059e88f(X86 *RECOMP_CTX c) {
    {   /* 0059e88f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e890 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e892 CALL 0x559c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e897u);
        recomp_call(c, 0x559c90u);
    }
    c->eip = 0x59e892u; recomp_jump(c, 0x59e897u); return;
}
__attribute__((noinline)) void fn_0059e897(X86 *RECOMP_CTX c) {
    {   /* 0059e897 ADD ESP,0x8 */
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
    {   /* 0059e89a PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e89f PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059e8a4 MOV ECX,ESI */
    c->r[3] = c->r[0];  /* 0059e8a6 MOV EBX,EAX */
    {   /* 0059e8a8 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e8adu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e8a8u; recomp_jump(c, 0x59e8adu); return;
}
__attribute__((noinline)) void fn_0059e8ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e8ad MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e8b3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e8b4 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e8b9u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x59e8b4u; recomp_jump(c, 0x59e8b9u); return;
}
__attribute__((noinline)) void fn_0059e8b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e8b9 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e8bf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0059e8c0 MOV EDI,EAX */
    {   /* 0059e8c2 CALL 0x64c760 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e8c7u);
        recomp_call(c, 0x64c760u);
    }
    c->eip = 0x59e8c2u; recomp_jump(c, 0x59e8c7u); return;
}
__attribute__((noinline)) void fn_0059e8c7(X86 *RECOMP_CTX c) {
    {   /* 0059e8c7 ADD EDI,EAX */
        uint32_t a_ = c->r[7], b_ = c->r[0];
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
    {   /* 0059e8c9 CMP EDI,0x64 */
        uint32_t a_ = c->r[7], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059e8cc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 0059e8cd MOV dword ptr [ESP + 0x10],EDI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59e8d1u; recomp_jump(c, 0x59e8dbu); return; }  /* 0059e8d1 JLE 0x59e8db */
    c->eip = 0x59e8d1u; recomp_jump(c, 0x59e8d3u); return;
}
__attribute__((noinline)) void fn_0059e8d3(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(0x64u));  /* 0059e8d3 MOV dword ptr [ESP + 0x10],0x64 */
    c->eip = 0x59e8d3u; recomp_jump(c, 0x59e8dbu); return;
}
__attribute__((noinline)) void fn_0059e8db(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0059e8db FILD dword ptr [ESP + 0x10] */
    {   /* 0059e8df PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059e8e0 MOV ECX,ESI */
    {   /* 0059e8e2 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059e8e5 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e8ea CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e8efu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e8eau; recomp_jump(c, 0x59e8efu); return;
}
__attribute__((noinline)) void fn_0059e8ef(X86 *RECOMP_CTX c) {
    {   /* 0059e8ef PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e8f1 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e8f6u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x59e8f1u; recomp_jump(c, 0x59e8f6u); return;
}
__attribute__((noinline)) void fn_0059e8f6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x2cu));  /* 0059e8f6 MOV EAX,dword ptr [EBP + 0x2c] */
    {   /* 0059e8f9 ADD ESP,0x4 */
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
    {   /* 0059e8fc DEC EAX */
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
    c->eip = 0x59e8fdu; recomp_jump(c, 0x59e95eu); return;  /* 0059e8fd JMP 0x59e95e */
}
__attribute__((noinline)) void fn_0059e8ff(X86 *RECOMP_CTX c) {
    {   /* 0059e8ff PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e904 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e909u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59e904u; recomp_jump(c, 0x59e909u); return;
}
__attribute__((noinline)) void fn_0059e909(X86 *RECOMP_CTX c) {
    {   /* 0059e909 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e90eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59e909u; recomp_jump(c, 0x59e90eu); return;
}
__attribute__((noinline)) void fn_0059e90e(X86 *RECOMP_CTX c) {
    {   /* 0059e90e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e90f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e911 CALL 0x559c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e916u);
        recomp_call(c, 0x559c90u);
    }
    c->eip = 0x59e911u; recomp_jump(c, 0x59e916u); return;
}
__attribute__((noinline)) void fn_0059e916(X86 *RECOMP_CTX c) {
    {   /* 0059e916 ADD ESP,0x8 */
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
    {   /* 0059e919 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e91e PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059e923 MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0059e925 MOV EDI,EAX */
    {   /* 0059e927 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e92cu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e927u; recomp_jump(c, 0x59e92cu); return;
}
__attribute__((noinline)) void fn_0059e92c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e92c MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e932 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e933 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e938u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x59e933u; recomp_jump(c, 0x59e938u); return;
}
__attribute__((noinline)) void fn_0059e938(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0059e938 MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0059e93c FILD dword ptr [ESP + 0x10] */
    {   /* 0059e940 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059e941 MOV ECX,ESI */
    {   /* 0059e943 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059e946 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e94b CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e950u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e94bu; recomp_jump(c, 0x59e950u); return;
}
__attribute__((noinline)) void fn_0059e950(X86 *RECOMP_CTX c) {
    {   /* 0059e950 PUSH 0x15 */
        uint32_t v_ = 0x15u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e952 CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e957u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x59e952u; recomp_jump(c, 0x59e957u); return;
}
__attribute__((noinline)) void fn_0059e957(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x2cu));  /* 0059e957 MOV EAX,dword ptr [EBP + 0x2c] */
    {   /* 0059e95a ADD ESP,0x4 */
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
    {   /* 0059e95d INC EAX */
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
    c->eip = 0x59e95du; recomp_jump(c, 0x59e95eu); return;
}
__attribute__((noinline)) void fn_0059e95e(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x2cu), (uint32_t)(c->r[0]));  /* 0059e95e MOV dword ptr [EBP + 0x2c],EAX */
    c->r[7] = rd32((c->r[5] + 0x2cu));  /* 0059e961 MOV EDI,dword ptr [EBP + 0x2c] */
    {   /* 0059e964 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059e966 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0059e968 SETE AL */
    {   /* 0059e96b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 0059e96c MOV ECX,dword ptr [EBP + 0x4] */
    {   /* 0059e96f INC EAX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0059e970 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0059e974 FILD dword ptr [ESP + 0x14] */
    {   /* 0059e978 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059e97b PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e980 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e985u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59e980u; recomp_jump(c, 0x59e985u); return;
}
__attribute__((noinline)) void fn_0059e985(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x28u));  /* 0059e985 MOV ECX,dword ptr [EBP + 0x28] */
    c->r[7] = rd32((c->r[1] + 0x34u));  /* 0059e988 MOV EDI,dword ptr [ECX + 0x34] */
    {   /* 0059e98b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59e98du; recomp_jump(c, 0x59ea0au); return; }  /* 0059e98d JE 0x59ea0a */
    c->eip = 0x59e98du; recomp_jump(c, 0x59e98fu); return;
}
__attribute__((noinline)) void fn_0059e98f(X86 *RECOMP_CTX c) {
    ;  /* 0059e98f NOP */
    c->eip = 0x59e98fu; recomp_jump(c, 0x59e990u); return;
}
__attribute__((noinline)) void fn_0059e990(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[7] + 0x8u));  /* 0059e990 MOV ESI,dword ptr [EDI + 0x8] */
    c->r[0] = (c->r[7] + 0x8u);  /* 0059e993 LEA EAX,dword ptr [EDI + 0x8] */
    c->r[0] = rd32((c->r[5] + 0x2cu));  /* 0059e996 MOV EAX,dword ptr [EBP + 0x2c] */
    {   /* 0059e999 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(c->r[7]);  /* 0059e99b MOV EDI,dword ptr [EDI] */
    c->r[1] = c->r[6];  /* 0059e99d MOV ECX,ESI */
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59e99fu; recomp_jump(c, 0x59e9d5u); return; }  /* 0059e99f JLE 0x59e9d5 */
    c->eip = 0x59e99fu; recomp_jump(c, 0x59e9a1u); return;
}
__attribute__((noinline)) void fn_0059e9a1(X86 *RECOMP_CTX c) {
    {   /* 0059e9a1 PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e9a6 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e9abu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59e9a6u; recomp_jump(c, 0x59e9abu); return;
}
__attribute__((noinline)) void fn_0059e9ab(X86 *RECOMP_CTX c) {
    {   /* 0059e9ab CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e9b0u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x59e9abu; recomp_jump(c, 0x59e9b0u); return;
}
__attribute__((noinline)) void fn_0059e9b0(X86 *RECOMP_CTX c) {
    {   /* 0059e9b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e9b1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e9b3 CALL 0x559c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e9b8u);
        recomp_call(c, 0x559c90u);
    }
    c->eip = 0x59e9b3u; recomp_jump(c, 0x59e9b8u); return;
}
__attribute__((noinline)) void fn_0059e9b8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059e9b8 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059e9be ADD ESP,0x8 */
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
    {   /* 0059e9c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e9c2 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e9c7u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x59e9c2u; recomp_jump(c, 0x59e9c7u); return;
}
__attribute__((noinline)) void fn_0059e9c7(X86 *RECOMP_CTX c) {
    {   /* 0059e9c7 CMP EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0059e9ca MOV ECX,ESI */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59e9ccu; recomp_jump(c, 0x59e9f7u); return; }  /* 0059e9cc JGE 0x59e9f7 */
    c->eip = 0x59e9ccu; recomp_jump(c, 0x59e9ceu); return;
}
__attribute__((noinline)) void fn_0059e9ce(X86 *RECOMP_CTX c) {
    {   /* 0059e9ce PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59e9d3u; recomp_jump(c, 0x59e9fcu); return;  /* 0059e9d3 JMP 0x59e9fc */
}
__attribute__((noinline)) void fn_0059e9d5(X86 *RECOMP_CTX c) {
    {   /* 0059e9d5 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059e9da CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59e9dfu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59e9dau; recomp_jump(c, 0x59e9dfu); return;
}
__attribute__((noinline)) void fn_0059e9df(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9f5b50u));  /* 0059e9df FLD float ptr [0x9f5b50] */
    {   /* 0059e9e5 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0059e9e7 MOV ECX,ESI */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059e9e9 FNSTSW AX */
    {   /* 0059e9eb TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59e9eeu; recomp_jump(c, 0x59e9f7u); return; }  /* 0059e9ee JP 0x59e9f7 */
    c->eip = 0x59e9eeu; recomp_jump(c, 0x59e9f0u); return;
}
__attribute__((noinline)) void fn_0059e9f0(X86 *RECOMP_CTX c) {
    {   /* 0059e9f0 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59e9f5u; recomp_jump(c, 0x59e9fcu); return;  /* 0059e9f5 JMP 0x59e9fc */
}
__attribute__((noinline)) void fn_0059e9f7(X86 *RECOMP_CTX c) {
    {   /* 0059e9f7 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59e9f7u; recomp_jump(c, 0x59e9fcu); return;
}
__attribute__((noinline)) void fn_0059e9fc(X86 *RECOMP_CTX c) {
    {   /* 0059e9fc PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ea01 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ea06u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ea01u; recomp_jump(c, 0x59ea06u); return;
}
__attribute__((noinline)) void fn_0059ea06(X86 *RECOMP_CTX c) {
    {   /* 0059ea06 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59ea08u; recomp_jump(c, 0x59e990u); return; }  /* 0059ea08 JNE 0x59e990 */
    c->eip = 0x59ea08u; recomp_jump(c, 0x59ea0au); return;
}
__attribute__((noinline)) void fn_0059ea0a(X86 *RECOMP_CTX c) {
    {   /* 0059ea0a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059ea0b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x59ea0bu; recomp_jump(c, 0x59ea0cu); return;
}
__attribute__((noinline)) void fn_0059ea0c(X86 *RECOMP_CTX c) {
    {   /* 0059ea0c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0059ea0d RET 0x8 */
}
__attribute__((noinline)) void fn_0059ea10(X86 *RECOMP_CTX c) {
    {   /* 0059ea10 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0059ea11 MOV EBP,ESP */
    {   /* 0059ea13 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059ea16 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ea18 PUSH 0x982808 */
        uint32_t v_ = 0x982808u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0059ea1d MOV EAX,dword ptr FS:[0x0] */
    {   /* 0059ea23 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0059ea24 MOV dword ptr FS:[0x0],ESP */
    {   /* 0059ea2b SUB ESP,0x10 */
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
    {   /* 0059ea2e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0059ea2f MOV ESI,ECX */
    c->r[1] = rd32(0xad51d4u);  /* 0059ea31 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059ea37 CALL 0x5d6bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ea3cu);
        recomp_call(c, 0x5d6bc0u);
    }
    c->eip = 0x59ea37u; recomp_jump(c, 0x59ea3cu); return;
}
__attribute__((noinline)) void fn_0059ea3c(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0059ea3c MOVZX EAX,AX */
    {   /* 0059ea3f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059ea41 INC EAX */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 0059ea42 MOV dword ptr [ESP + 0x8],ECX */
    wr16((c->r[4] + 0xcu), (uint16_t)((uint16_t)c->r[1]));  /* 0059ea46 MOV word ptr [ESP + 0xc],CX */
    wr16((c->r[4] + 0xeu), (uint16_t)((uint16_t)c->r[1]));  /* 0059ea4b MOV word ptr [ESP + 0xe],CX */
    {   /* 0059ea50 ADD EAX,-0x2 */
        uint32_t a_ = c->r[0], b_ = 0xfffffffeu;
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
    {   /* 0059ea53 CMP EAX,0x12 */
        uint32_t a_ = c->r[0], b_ = 0x12u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 0059ea56 MOV dword ptr [ESP + 0x1c],ECX */
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x59ea5au; recomp_jump(c, 0x59eb2au); return; }  /* 0059ea5a JA 0x59eb2a */
    c->eip = 0x59ea5au; recomp_jump(c, 0x59ea60u); return;
}
__attribute__((noinline)) void fn_0059ea60(X86 *RECOMP_CTX c) {
    {   /* 0059ea60 JMP dword ptr [EAX*0x4 + 0x59eb68] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x59eb68u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0059ea67(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf4e8u);  /* 0059ea67 MOV EAX,dword ptr [0xadf4e8] */
    {   /* 0059ea6c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ea6d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59ea6eu; recomp_jump(c, 0x59eb32u); return;  /* 0059ea6e JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059ea73(X86 *RECOMP_CTX c) {
    {   /* 0059ea73 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xadf4d0u);  /* 0059ea74 MOV ECX,dword ptr [0xadf4d0] */
    c->eip = 0x59ea7au; recomp_jump(c, 0x59eb31u); return;  /* 0059ea7a JMP 0x59eb31 */
}
__attribute__((noinline)) void fn_0059ea7f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf6f0u);  /* 0059ea7f MOV EDX,dword ptr [0xadf6f0] */
    {   /* 0059ea85 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ea86 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59ea87u; recomp_jump(c, 0x59eb32u); return;  /* 0059ea87 JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059ea8c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade838u);  /* 0059ea8c MOV EAX,dword ptr [0xade838] */
    {   /* 0059ea91 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ea92 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59ea93u; recomp_jump(c, 0x59eb32u); return;  /* 0059ea93 JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059ea98(X86 *RECOMP_CTX c) {
    {   /* 0059ea98 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xadf380u);  /* 0059ea99 MOV ECX,dword ptr [0xadf380] */
    c->eip = 0x59ea9fu; recomp_jump(c, 0x59eb31u); return;  /* 0059ea9f JMP 0x59eb31 */
}
__attribute__((noinline)) void fn_0059eaa4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xaded38u);  /* 0059eaa4 MOV EDX,dword ptr [0xaded38] */
    {   /* 0059eaaa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eaab PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59eaacu; recomp_jump(c, 0x59eb32u); return;  /* 0059eaac JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059eab1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf560u);  /* 0059eab1 MOV EAX,dword ptr [0xadf560] */
    {   /* 0059eab6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eab7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59eab8u; recomp_jump(c, 0x59eb32u); return;  /* 0059eab8 JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059eaba(X86 *RECOMP_CTX c) {
    {   /* 0059eaba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xadeeb8u);  /* 0059eabb MOV ECX,dword ptr [0xadeeb8] */
    c->eip = 0x59eac1u; recomp_jump(c, 0x59eb31u); return;  /* 0059eac1 JMP 0x59eb31 */
}
__attribute__((noinline)) void fn_0059eac3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf528u);  /* 0059eac3 MOV EDX,dword ptr [0xadf528] */
    {   /* 0059eac9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eaca PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59eacbu; recomp_jump(c, 0x59eb32u); return;  /* 0059eacb JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059eacd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf0a8u);  /* 0059eacd MOV EAX,dword ptr [0xadf0a8] */
    {   /* 0059ead2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ead3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59ead4u; recomp_jump(c, 0x59eb32u); return;  /* 0059ead4 JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059ead6(X86 *RECOMP_CTX c) {
    {   /* 0059ead6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xade770u);  /* 0059ead7 MOV ECX,dword ptr [0xade770] */
    c->eip = 0x59eaddu; recomp_jump(c, 0x59eb31u); return;  /* 0059eadd JMP 0x59eb31 */
}
__attribute__((noinline)) void fn_0059eadf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf7e0u);  /* 0059eadf MOV EDX,dword ptr [0xadf7e0] */
    {   /* 0059eae5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eae6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59eae7u; recomp_jump(c, 0x59eb32u); return;  /* 0059eae7 JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059eae9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf438u);  /* 0059eae9 MOV EAX,dword ptr [0xadf438] */
    {   /* 0059eaee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eaef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59eaf0u; recomp_jump(c, 0x59eb32u); return;  /* 0059eaf0 JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059eaf2(X86 *RECOMP_CTX c) {
    {   /* 0059eaf2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xadef40u);  /* 0059eaf3 MOV ECX,dword ptr [0xadef40] */
    c->eip = 0x59eaf9u; recomp_jump(c, 0x59eb31u); return;  /* 0059eaf9 JMP 0x59eb31 */
}
__attribute__((noinline)) void fn_0059eafb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf028u);  /* 0059eafb MOV EDX,dword ptr [0xadf028] */
    {   /* 0059eb01 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eb02 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59eb03u; recomp_jump(c, 0x59eb32u); return;  /* 0059eb03 JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059eb05(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade938u);  /* 0059eb05 MOV EAX,dword ptr [0xade938] */
    {   /* 0059eb0a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eb0b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59eb0cu; recomp_jump(c, 0x59eb32u); return;  /* 0059eb0c JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059eb0e(X86 *RECOMP_CTX c) {
    {   /* 0059eb0e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xade970u);  /* 0059eb0f MOV ECX,dword ptr [0xade970] */
    c->eip = 0x59eb15u; recomp_jump(c, 0x59eb31u); return;  /* 0059eb15 JMP 0x59eb31 */
}
__attribute__((noinline)) void fn_0059eb17(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadf170u);  /* 0059eb17 MOV EDX,dword ptr [0xadf170] */
    {   /* 0059eb1d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eb1e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59eb1fu; recomp_jump(c, 0x59eb32u); return;  /* 0059eb1f JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059eb21(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xade980u);  /* 0059eb21 MOV EAX,dword ptr [0xade980] */
    {   /* 0059eb26 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eb27 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59eb28u; recomp_jump(c, 0x59eb32u); return;  /* 0059eb28 JMP 0x59eb32 */
}
__attribute__((noinline)) void fn_0059eb2a(X86 *RECOMP_CTX c) {
    {   /* 0059eb2a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xadeb70u);  /* 0059eb2b MOV ECX,dword ptr [0xadeb70] */
    c->eip = 0x59eb2bu; recomp_jump(c, 0x59eb31u); return;
}
__attribute__((noinline)) void fn_0059eb31(X86 *RECOMP_CTX c) {
    {   /* 0059eb31 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x59eb31u; recomp_jump(c, 0x59eb32u); return;
}
__attribute__((noinline)) void fn_0059eb32(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 0059eb32 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0059eb36 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59eb3bu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x59eb36u; recomp_jump(c, 0x59eb3bu); return;
}
__attribute__((noinline)) void fn_0059eb3b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0059eb3b MOV ECX,dword ptr [ESI + 0x4] */
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0059eb3e MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0059eb42 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eb43 PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eb48 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59eb4du);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59eb48u; recomp_jump(c, 0x59eb4du); return;
}
__attribute__((noinline)) void fn_0059eb4d(X86 *RECOMP_CTX c) {
    {   /* 0059eb4d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eb4e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59eb53u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59eb4eu; recomp_jump(c, 0x59eb53u); return;
}
__attribute__((noinline)) void fn_0059eb53(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0059eb53 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0059eb57 ADD ESP,0x4 */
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
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0059eb5a MOV dword ptr FS:[0x0],ECX */
    {   /* 0059eb61 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[4] = c->r[5];  /* 0059eb62 MOV ESP,EBP */
    {   /* 0059eb64 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059eb65 RET */
}
__attribute__((noinline)) void fn_0059ebc0(X86 *RECOMP_CTX c) {
    {   /* 0059ebc0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0059ebc1 MOV EBP,ESP */
    {   /* 0059ebc3 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059ebc6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ebc8 PUSH 0x982836 */
        uint32_t v_ = 0x982836u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0059ebcd MOV EAX,dword ptr FS:[0x0] */
    {   /* 0059ebd3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0059ebd4 MOV dword ptr FS:[0x0],ESP */
    {   /* 0059ebdb SUB ESP,0x130 */
        uint32_t a_ = c->r[4], b_ = 0x130u;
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
    c->r[0] = rd32(0xad3404u);  /* 0059ebe1 MOV EAX,dword ptr [0xad3404] */
    {   /* 0059ebe6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ebe7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ebe8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0059ebe9 MOV EDI,ECX */
    {   /* 0059ebeb XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x134u), (uint32_t)(c->r[0]));  /* 0059ebed MOV dword ptr [ESP + 0x134],EAX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[7]));  /* 0059ebf4 MOV dword ptr [ESP + 0x2c],EDI */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x8u));  /* 0059ebf8 MOV dword ptr [ESP + 0x28],0x8 */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0059ec00 MOV dword ptr [ESP + 0x14],EBX */
    c->eip = 0x59ec00u; recomp_jump(c, 0x59ec04u); return;
}
__attribute__((noinline)) void fn_0059ec04(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x28u));  /* 0059ec04 MOV EAX,dword ptr [EDI + 0x28] */
    {   /* 0059ec07 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ec08 PUSH 0xa288b4 */
        uint32_t v_ = 0xa288b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ec0d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059ec0e MOV ECX,EDI */
    {   /* 0059ec10 CALL 0x578a80 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ec15u);
        recomp_call(c, 0x578a80u);
    }
    c->eip = 0x59ec10u; recomp_jump(c, 0x59ec15u); return;
}
__attribute__((noinline)) void fn_0059ec15(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059ec15 MOV ESI,EAX */
    {   /* 0059ec17 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x59ec19u; recomp_jump(c, 0x59ee1cu); return; }  /* 0059ec19 JE 0x59ee1c */
    c->eip = 0x59ec19u; recomp_jump(c, 0x59ec1fu); return;
}
__attribute__((noinline)) void fn_0059ec1f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0059ec1f MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0059ec23 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ec24 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ec25 CALL 0x559c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ec2au);
        recomp_call(c, 0x559c90u);
    }
    c->eip = 0x59ec25u; recomp_jump(c, 0x59ec2au); return;
}
__attribute__((noinline)) void fn_0059ec2a(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0059ec2a FILD dword ptr [ESP + 0x1c] */
    {   /* 0059ec2e ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 0059ec31 MOV ECX,ESI */
    {   /* 0059ec33 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059ec36 PUSH 0xfaa */
        uint32_t v_ = 0xfaau;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0059ec3b MOV EDI,EAX */
    {   /* 0059ec3d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ec42u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ec3du; recomp_jump(c, 0x59ec42u); return;
}
__attribute__((noinline)) void fn_0059ec42(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059ec42 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059ec48 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ec49 CALL 0x64c760 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ec4eu);
        recomp_call(c, 0x64c760u);
    }
    c->eip = 0x59ec49u; recomp_jump(c, 0x59ec4eu); return;
}
__attribute__((noinline)) void fn_0059ec4e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059ec4e MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059ec54 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0059ec55 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0059ec59 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ec5eu);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x59ec59u; recomp_jump(c, 0x59ec5eu); return;
}
__attribute__((noinline)) void fn_0059ec5e(X86 *RECOMP_CTX c) {
    {   /* 0059ec5e ADD EAX,dword ptr [ESP + 0x10] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[4] + 0x10u));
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
    {   /* 0059ec62 CMP EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59ec65u; recomp_jump(c, 0x59ec7eu); return; }  /* 0059ec65 JLE 0x59ec7e */
    c->eip = 0x59ec65u; recomp_jump(c, 0x59ec67u); return;
}
__attribute__((noinline)) void fn_0059ec67(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059ec67 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059ec6d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ec6e CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ec73u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x59ec6eu; recomp_jump(c, 0x59ec73u); return;
}
__attribute__((noinline)) void fn_0059ec73(X86 *RECOMP_CTX c) {
    c->r[1] = 0x64u;  /* 0059ec73 MOV ECX,0x64 */
    {   /* 0059ec78 SUB ECX,EAX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0059ec7a MOV dword ptr [ESP + 0x10],ECX */
    c->eip = 0x59ec7au; recomp_jump(c, 0x59ec7eu); return;
}
__attribute__((noinline)) void fn_0059ec7e(X86 *RECOMP_CTX c) {
    {   /* 0059ec7e CMP dword ptr [ESP + 0x10],0x1 */
        uint32_t ad_ = (c->r[4] + 0x10u);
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x59ec83u; recomp_jump(c, 0x59ed0eu); return; }  /* 0059ec83 JLE 0x59ed0e */
    c->eip = 0x59ec83u; recomp_jump(c, 0x59ec89u); return;
}
__attribute__((noinline)) void fn_0059ec89(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059ec89 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059ec8f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ec90 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ec95u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x59ec90u; recomp_jump(c, 0x59ec95u); return;
}
__attribute__((noinline)) void fn_0059ec95(X86 *RECOMP_CTX c) {
    {   /* 0059ec95 CMP EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59ec98u; recomp_jump(c, 0x59ed0eu); return; }  /* 0059ec98 JGE 0x59ed0e */
    c->eip = 0x59ec98u; recomp_jump(c, 0x59ec9au); return;
}
__attribute__((noinline)) void fn_0059ec9a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0059ec9a MOV dword ptr [ESP + 0x20],EBX */
    wr16((c->r[4] + 0x24u), (uint16_t)((uint16_t)c->r[3]));  /* 0059ec9e MOV word ptr [ESP + 0x24],BX */
    wr16((c->r[4] + 0x26u), (uint16_t)((uint16_t)c->r[3]));  /* 0059eca3 MOV word ptr [ESP + 0x26],BX */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0059eca8 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 0059ecac PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 0059ecad LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 0059ecb1 PUSH 0xa288b0 */
        uint32_t v_ = 0xa288b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ecb6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x150u), (uint32_t)(c->r[3]));  /* 0059ecb7 MOV dword ptr [ESP + 0x150],EBX */
    {   /* 0059ecbe CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ecc3u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x59ecbeu; recomp_jump(c, 0x59ecc3u); return;
}
__attribute__((noinline)) void fn_0059ecc3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0059ecc3 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0059ecc7 ADD ESP,0xc */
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
    {   /* 0059ecca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eccb PUSH 0xfb0 */
        uint32_t v_ = 0xfb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ecd0 MOV ECX,ESI */
    {   /* 0059ecd2 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ecd7u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59ecd2u; recomp_jump(c, 0x59ecd7u); return;
}
__attribute__((noinline)) void fn_0059ecd7(X86 *RECOMP_CTX c) {
    {   /* 0059ecd7 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ecdc PUSH 0xfaf */
        uint32_t v_ = 0xfafu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ece1 MOV ECX,ESI */
    {   /* 0059ece3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ece8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ece3u; recomp_jump(c, 0x59ece8u); return;
}
__attribute__((noinline)) void fn_0059ece8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0059ece8 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0059ecec PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x148u), (uint32_t)(0xffffffffu));  /* 0059eced MOV dword ptr [ESP + 0x148],0xffffffff */
    {   /* 0059ecf8 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ecfdu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59ecf8u; recomp_jump(c, 0x59ecfdu); return;
}
__attribute__((noinline)) void fn_0059ecfd(X86 *RECOMP_CTX c) {
    {   /* 0059ecfd ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0059ed00 MOV dword ptr [ESP + 0x20],EBX */
    wr16((c->r[4] + 0x26u), (uint16_t)((uint16_t)c->r[3]));  /* 0059ed04 MOV word ptr [ESP + 0x26],BX */
    wr16((c->r[4] + 0x24u), (uint16_t)((uint16_t)c->r[3]));  /* 0059ed09 MOV word ptr [ESP + 0x24],BX */
    c->eip = 0x59ed09u; recomp_jump(c, 0x59ed0eu); return;
}
__attribute__((noinline)) void fn_0059ed0e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059ed0e MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059ed14 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ed15 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ed1au);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x59ed15u; recomp_jump(c, 0x59ed1au); return;
}
__attribute__((noinline)) void fn_0059ed1a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0059ed1a MOV dword ptr [ESP + 0x10],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0059ed1e FILD dword ptr [ESP + 0x10] */
    {   /* 0059ed22 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ed23 MOV ECX,ESI */
    {   /* 0059ed25 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059ed28 PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ed2d CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ed32u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ed2du; recomp_jump(c, 0x59ed32u); return;
}
__attribute__((noinline)) void fn_0059ed32(X86 *RECOMP_CTX c) {
    {   /* 0059ed32 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ed33 CALL 0x559bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ed38u);
        recomp_call(c, 0x559bb0u);
    }
    c->eip = 0x59ed33u; recomp_jump(c, 0x59ed38u); return;
}
__attribute__((noinline)) void fn_0059ed38(X86 *RECOMP_CTX c) {
    {   /* 0059ed38 ADD ESP,0x4 */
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
    {   /* 0059ed3b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ed3c PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ed41 MOV ECX,ESI */
    {   /* 0059ed43 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ed48u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59ed43u; recomp_jump(c, 0x59ed48u); return;
}
__attribute__((noinline)) void fn_0059ed48(X86 *RECOMP_CTX c) {
    {   /* 0059ed48 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ed49 CALL 0x559c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ed4eu);
        recomp_call(c, 0x559c20u);
    }
    c->eip = 0x59ed49u; recomp_jump(c, 0x59ed4eu); return;
}
__attribute__((noinline)) void fn_0059ed4e(X86 *RECOMP_CTX c) {
    {   /* 0059ed4e ADD ESP,0x4 */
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
    {   /* 0059ed51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ed52 PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ed57 MOV ECX,ESI */
    {   /* 0059ed59 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ed5eu);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59ed59u; recomp_jump(c, 0x59ed5eu); return;
}
__attribute__((noinline)) void fn_0059ed5e(X86 *RECOMP_CTX c) {
    {   /* 0059ed5e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ed5f CALL 0x559bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ed64u);
        recomp_call(c, 0x559bb0u);
    }
    c->eip = 0x59ed5fu; recomp_jump(c, 0x59ed64u); return;
}
__attribute__((noinline)) void fn_0059ed64(X86 *RECOMP_CTX c) {
    {   /* 0059ed64 ADD ESP,0x4 */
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
    {   /* 0059ed67 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ed68 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0059ed69 LEA ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0059ed6d MOV dword ptr [ESP + 0x20],EBX */
    wr16((c->r[4] + 0x24u), (uint16_t)((uint16_t)c->r[3]));  /* 0059ed71 MOV word ptr [ESP + 0x24],BX */
    wr16((c->r[4] + 0x26u), (uint16_t)((uint16_t)c->r[3]));  /* 0059ed76 MOV word ptr [ESP + 0x26],BX */
    {   /* 0059ed7b CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ed80u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x59ed7bu; recomp_jump(c, 0x59ed80u); return;
}
__attribute__((noinline)) void fn_0059ed80(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x144u), (uint32_t)(0x1u));  /* 0059ed80 MOV dword ptr [ESP + 0x144],0x1 */
    {   /* 0059ed8b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[1];  /* 0059ed8d LEA ECX,dword ptr [ECX] */
    c->eip = 0x59ed8du; recomp_jump(c, 0x59ed90u); return;
}
__attribute__((noinline)) void fn_0059ed90(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0059ed90 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = c->r[1];  /* 0059ed94 MOV EDX,ECX */
    {   /* 0059ed96 NEG EDX */
        uint32_t b_ = c->r[2], a_ = 0u;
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
    {   /* 0059ed98 SBB EDX,EDX */
        uint32_t a_ = c->r[2], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059ed9a AND EDX,EAX */
        uint32_t r_ = (c->r[2] & c->r[0]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[2] + c->r[1]))) & 0xffu);  /* 0059ed9c MOV CL,byte ptr [EDX + ECX*0x1] */
    {   /* 0059ed9f CMP CL,0x20 */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + c->r[0] + 0x30u), (uint8_t)((uint8_t)c->r[1]));  /* 0059eda2 MOV byte ptr [ESP + EAX*0x1 + 0x30],CL */
    if (!c->eflags_zf) { c->eip = 0x59eda6u; recomp_jump(c, 0x59edadu); return; }  /* 0059eda6 JNE 0x59edad */
    c->eip = 0x59eda6u; recomp_jump(c, 0x59eda8u); return;
}
__attribute__((noinline)) void fn_0059eda8(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + c->r[0] + 0x30u), (uint8_t)(0x5fu));  /* 0059eda8 MOV byte ptr [ESP + EAX*0x1 + 0x30],0x5f */
    c->eip = 0x59eda8u; recomp_jump(c, 0x59edadu); return;
}
__attribute__((noinline)) void fn_0059edad(X86 *RECOMP_CTX c) {
    {   /* 0059edad CMP byte ptr [ESP + EAX*0x1 + 0x30],BL */
        uint32_t ad_ = (c->r[4] + c->r[0] + 0x30u);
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
    if (c->eflags_zf) { c->eip = 0x59edb1u; recomp_jump(c, 0x59edbbu); return; }  /* 0059edb1 JE 0x59edbb */
    c->eip = 0x59edb1u; recomp_jump(c, 0x59edb3u); return;
}
__attribute__((noinline)) void fn_0059edb3(X86 *RECOMP_CTX c) {
    {   /* 0059edb3 INC EAX */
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
    {   /* 0059edb4 CMP EAX,0x100 */
        uint32_t a_ = c->r[0], b_ = 0x100u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59edb9u; recomp_jump(c, 0x59ed90u); return; }  /* 0059edb9 JL 0x59ed90 */
    c->eip = 0x59edb9u; recomp_jump(c, 0x59edbbu); return;
}
__attribute__((noinline)) void fn_0059edbb(X86 *RECOMP_CTX c) {
    {   /* 0059edbb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x34u);  /* 0059edbc LEA EAX,dword ptr [ESP + 0x34] */
    c->r[1] = (c->r[6] + 0x8u);  /* 0059edc0 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 0059edc3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x137u), (uint8_t)((uint8_t)c->r[3]));  /* 0059edc4 MOV byte ptr [ESP + 0x137],BL */
    {   /* 0059edcb CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59edd0u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x59edcbu; recomp_jump(c, 0x59edd0u); return;
}
__attribute__((noinline)) void fn_0059edd0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0059edd0 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0059edd6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059edd7 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59eddcu);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x59edd7u; recomp_jump(c, 0x59eddcu); return;
}
__attribute__((noinline)) void fn_0059eddc(X86 *RECOMP_CTX c) {
    {   /* 0059eddc CMP EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59eddfu; recomp_jump(c, 0x59edf2u); return; }  /* 0059eddf JL 0x59edf2 */
    c->eip = 0x59eddfu; recomp_jump(c, 0x59ede1u); return;
}
__attribute__((noinline)) void fn_0059ede1(X86 *RECOMP_CTX c) {
    {   /* 0059ede1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ede2 PUSH 0xfb4 */
        uint32_t v_ = 0xfb4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ede7 MOV ECX,ESI */
    {   /* 0059ede9 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59edeeu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ede9u; recomp_jump(c, 0x59edeeu); return;
}
__attribute__((noinline)) void fn_0059edee(X86 *RECOMP_CTX c) {
    {   /* 0059edee DEC dword ptr [ESP + 0x28] */
        uint32_t ad_ = (c->r[4] + 0x28u);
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
    c->eip = 0x59edeeu; recomp_jump(c, 0x59edf2u); return;
}
__attribute__((noinline)) void fn_0059edf2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0059edf2 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 0059edf6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x148u), (uint32_t)(0xffffffffu));  /* 0059edf7 MOV dword ptr [ESP + 0x148],0xffffffff */
    {   /* 0059ee02 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ee07u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59ee02u; recomp_jump(c, 0x59ee07u); return;
}
__attribute__((noinline)) void fn_0059ee07(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x30u));  /* 0059ee07 MOV EDI,dword ptr [ESP + 0x30] */
    {   /* 0059ee0b ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 0059ee0e MOV dword ptr [ESP + 0x18],EBX */
    wr16((c->r[4] + 0x1eu), (uint16_t)((uint16_t)c->r[3]));  /* 0059ee12 MOV word ptr [ESP + 0x1e],BX */
    wr16((c->r[4] + 0x1cu), (uint16_t)((uint16_t)c->r[3]));  /* 0059ee17 MOV word ptr [ESP + 0x1c],BX */
    c->eip = 0x59ee17u; recomp_jump(c, 0x59ee1cu); return;
}
__attribute__((noinline)) void fn_0059ee1c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0059ee1c MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0059ee20 INC EAX */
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
    {   /* 0059ee21 CMP EAX,0x8 */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0059ee24 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59ee28u; recomp_jump(c, 0x59ec04u); return; }  /* 0059ee28 JL 0x59ec04 */
    c->eip = 0x59ee28u; recomp_jump(c, 0x59ee2eu); return;
}
__attribute__((noinline)) void fn_0059ee2e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x2cu));  /* 0059ee2e MOV EAX,dword ptr [EDI + 0x2c] */
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0059ee31 MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0059ee35 CMP EAX,ECX */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x59ee37u; recomp_jump(c, 0x59ee3eu); return; }  /* 0059ee37 JGE 0x59ee3e */
    c->eip = 0x59ee37u; recomp_jump(c, 0x59ee39u); return;
}
__attribute__((noinline)) void fn_0059ee39(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x2cu), (uint32_t)(c->r[0]));  /* 0059ee39 MOV dword ptr [EDI + 0x2c],EAX */
    c->eip = 0x59ee3cu; recomp_jump(c, 0x59ee41u); return;  /* 0059ee3c JMP 0x59ee41 */
}
__attribute__((noinline)) void fn_0059ee3e(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x2cu), (uint32_t)(c->r[1]));  /* 0059ee3e MOV dword ptr [EDI + 0x2c],ECX */
    c->eip = 0x59ee3eu; recomp_jump(c, 0x59ee41u); return;
}
__attribute__((noinline)) void fn_0059ee41(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x13cu));  /* 0059ee41 MOV ECX,dword ptr [ESP + 0x13c] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0059ee48 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x134u));  /* 0059ee4f MOV ECX,dword ptr [ESP + 0x134] */
    {   /* 0059ee56 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x59ee5bu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x59ee56u; recomp_jump(c, 0x59ee5bu); return;
}
__attribute__((noinline)) void fn_0059ee5b(X86 *RECOMP_CTX c) {
    {   /* 0059ee5b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059ee5c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059ee5d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0059ee5e MOV ESP,EBP */
    {   /* 0059ee60 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059ee61 RET */
}
__attribute__((noinline)) void fn_0059ee70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0059ee70 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0059ee76 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ee78 PUSH 0x982848 */
        uint32_t v_ = 0x982848u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ee7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0059ee7e MOV dword ptr FS:[0x0],ESP */
    {   /* 0059ee85 SUB ESP,0x8 */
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
    {   /* 0059ee88 PUSH 0x403 */
        uint32_t v_ = 0x403u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ee8d CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ee92u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59ee8du; recomp_jump(c, 0x59ee92u); return;
}
__attribute__((noinline)) void fn_0059ee92(X86 *RECOMP_CTX c) {
    {   /* 0059ee92 ADD ESP,0x4 */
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
    {   /* 0059ee95 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59ee97u; recomp_jump(c, 0x59eea1u); return; }  /* 0059ee97 JE 0x59eea1 */
    c->eip = 0x59ee97u; recomp_jump(c, 0x59ee99u); return;
}
__attribute__((noinline)) void fn_0059ee99(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0059ee99 MOV EDX,dword ptr [EAX] */
    {   /* 0059ee9b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0059ee9d MOV ECX,EAX */
    {   /* 0059ee9f CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x59eea1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59ee9fu; recomp_jump(c, 0x59eea1u); return;
}
__attribute__((noinline)) void fn_0059eea1(X86 *RECOMP_CTX c) {
    {   /* 0059eea1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eea2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eea3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eea4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eea6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eea8 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59eeadu);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x59eea8u; recomp_jump(c, 0x59eeadu); return;
}
__attribute__((noinline)) void fn_0059eead(X86 *RECOMP_CTX c) {
    {   /* 0059eead ADD ESP,0x8 */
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
    c->r[5] = c->r[0];  /* 0059eeb0 MOV EBP,EAX */
    {   /* 0059eeb2 CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x59eeb7u);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x59eeb2u; recomp_jump(c, 0x59eeb7u); return;
}
__attribute__((noinline)) void fn_0059eeb7(X86 *RECOMP_CTX c) {
    {   /* 0059eeb7 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[5] + 0x68u));  /* 0059eebb MOV ECX,dword ptr [EBP + 0x68] */
    {   /* 0059eebe PUSH 0xa2605c */
        uint32_t v_ = 0xa2605cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eec3 CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59eec8u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x59eec3u; recomp_jump(c, 0x59eec8u); return;
}
__attribute__((noinline)) void fn_0059eec8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059eec8 MOV ESI,EAX */
    c->r[1] = c->r[6];  /* 0059eeca MOV ECX,ESI */
    {   /* 0059eecc CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59eed1u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59eeccu; recomp_jump(c, 0x59eed1u); return;
}
__attribute__((noinline)) void fn_0059eed1(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0059eed1 MOV EBX,EAX */
    {   /* 0059eed3 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59eed5u; recomp_jump(c, 0x59f0fdu); return; }  /* 0059eed5 JE 0x59f0fd */
    c->eip = 0x59eed5u; recomp_jump(c, 0x59eedbu); return;
}
__attribute__((noinline)) void fn_0059eedb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 0059eedb MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0059eedd MOV ECX,EBX */
    {   /* 0059eedf CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x59eee2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59eedfu; recomp_jump(c, 0x59eee2u); return;
}
__attribute__((noinline)) void fn_0059eee2(X86 *RECOMP_CTX c) {
    {   /* 0059eee2 CMP EAX,0x403 */
        uint32_t a_ = c->r[0], b_ = 0x403u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59eee7u; recomp_jump(c, 0x59f0eeu); return; }  /* 0059eee7 JNE 0x59f0ee */
    c->eip = 0x59eee7u; recomp_jump(c, 0x59eeedu); return;
}
__attribute__((noinline)) void fn_0059eeed(X86 *RECOMP_CTX c) {
    {   /* 0059eeed PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eeee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eef0 PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eef5 PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eefa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eefc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059eefd CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x59ef02u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x59eefdu; recomp_jump(c, 0x59ef02u); return;
}
__attribute__((noinline)) void fn_0059ef02(X86 *RECOMP_CTX c) {
    {   /* 0059ef02 ADD ESP,0x14 */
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
    {   /* 0059ef05 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0059ef06 MOV ECX,EBX */
    {   /* 0059ef08 CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ef0du);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x59ef08u; recomp_jump(c, 0x59ef0du); return;
}
__attribute__((noinline)) void fn_0059ef0d(X86 *RECOMP_CTX c) {
    {   /* 0059ef0d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ef0f PUSH 0xabf5c4 */
        uint32_t v_ = 0xabf5c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ef14 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ef19 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ef1b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ef1c CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x59ef21u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x59ef1cu; recomp_jump(c, 0x59ef21u); return;
}
__attribute__((noinline)) void fn_0059ef21(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0059ef21 MOV EDI,EAX */
    c->r[0] = rd32((c->r[7] + 0x28u));  /* 0059ef23 MOV EAX,dword ptr [EDI + 0x28] */
    {   /* 0059ef26 ADD ESP,0x14 */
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
    {   /* 0059ef29 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59ef2bu; recomp_jump(c, 0x59ef4fu); return; }  /* 0059ef2b JNE 0x59ef4f */
    c->eip = 0x59ef2bu; recomp_jump(c, 0x59ef2du); return;
}
__attribute__((noinline)) void fn_0059ef2d(X86 *RECOMP_CTX c) {
    {   /* 0059ef2d PUSH 0xa288f0 */
        uint32_t v_ = 0xa288f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ef32 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ef37u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x59ef32u; recomp_jump(c, 0x59ef37u); return;
}
__attribute__((noinline)) void fn_0059ef37(X86 *RECOMP_CTX c) {
    {   /* 0059ef37 ADD ESP,0x4 */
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
    {   /* 0059ef3a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059ef3b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059ef3c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059ef3d XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059ef3f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0059ef40 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0059ef44 MOV dword ptr FS:[0x0],ECX */
    {   /* 0059ef4b ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059ef4e RET */
}
__attribute__((noinline)) void fn_0059ef4f(X86 *RECOMP_CTX c) {
    {   /* 0059ef4f PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ef54 MOV ECX,ESI */
    {   /* 0059ef56 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ef5bu);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59ef56u; recomp_jump(c, 0x59ef5bu); return;
}
__attribute__((noinline)) void fn_0059ef5b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 0059ef5b FLD float ptr [0xa25b74] */
    {   /* 0059ef61 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059ef63 FNSTSW AX */
    {   /* 0059ef65 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x59ef68u; recomp_jump(c, 0x59ef85u); return; }  /* 0059ef68 JNP 0x59ef85 */
    c->eip = 0x59ef68u; recomp_jump(c, 0x59ef6au); return;
}
__attribute__((noinline)) void fn_0059ef6a(X86 *RECOMP_CTX c) {
    {   /* 0059ef6a PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ef6f MOV ECX,ESI */
    {   /* 0059ef71 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ef76u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x59ef71u; recomp_jump(c, 0x59ef76u); return;
}
__attribute__((noinline)) void fn_0059ef76(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 0059ef76 FLD float ptr [0xa25b78] */
    {   /* 0059ef7c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059ef7e FNSTSW AX */
    {   /* 0059ef80 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x59ef83u; recomp_jump(c, 0x59ef96u); return; }  /* 0059ef83 JP 0x59ef96 */
    c->eip = 0x59ef83u; recomp_jump(c, 0x59ef85u); return;
}
__attribute__((noinline)) void fn_0059ef85(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0059ef85 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0059ef89 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059ef8a PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059ef8f MOV ECX,ESI */
    {   /* 0059ef91 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59ef96u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59ef91u; recomp_jump(c, 0x59ef96u); return;
}
__attribute__((noinline)) void fn_0059ef96(X86 *RECOMP_CTX c) {
    {   /* 0059ef96 CMP byte ptr [EBP + 0x8],0x1 */
        uint32_t ad_ = (c->r[5] + 0x8u);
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0059ef9a SETNE DL */
    c->r[0] = (uint32_t)((uint8_t)c->r[2]);  /* 0059ef9d MOVZX EAX,DL */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0059efa0 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0059efa4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0059efa5 FILD dword ptr [ESP + 0x14] */
    c->r[1] = c->r[6];  /* 0059efa9 MOV ECX,ESI */
    {   /* 0059efab FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059efae PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059efb3 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59efb8u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59efb3u; recomp_jump(c, 0x59efb8u); return;
}
__attribute__((noinline)) void fn_0059efb8(X86 *RECOMP_CTX c) {
    {   /* 0059efb8 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059efba PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059efbb CALL 0x559c00 */
        c->r[4] -= 4; wr32(c->r[4], 0x59efc0u);
        recomp_call(c, 0x559c00u);
    }
    c->eip = 0x59efbbu; recomp_jump(c, 0x59efc0u); return;
}
__attribute__((noinline)) void fn_0059efc0(X86 *RECOMP_CTX c) {
    {   /* 0059efc0 ADD ESP,0x4 */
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
    {   /* 0059efc3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059efc4 PUSH 0xfb2 */
        uint32_t v_ = 0xfb2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059efc9 MOV ECX,ESI */
    {   /* 0059efcb CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59efd0u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59efcbu; recomp_jump(c, 0x59efd0u); return;
}
__attribute__((noinline)) void fn_0059efd0(X86 *RECOMP_CTX c) {
    {   /* 0059efd0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059efd1 CALL 0x559be0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59efd6u);
        recomp_call(c, 0x559be0u);
    }
    c->eip = 0x59efd1u; recomp_jump(c, 0x59efd6u); return;
}
__attribute__((noinline)) void fn_0059efd6(X86 *RECOMP_CTX c) {
    {   /* 0059efd6 ADD ESP,0x4 */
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
    {   /* 0059efd9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059efda PUSH 0xfb3 */
        uint32_t v_ = 0xfb3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059efdf MOV ECX,ESI */
    {   /* 0059efe1 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59efe6u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59efe1u; recomp_jump(c, 0x59efe6u); return;
}
__attribute__((noinline)) void fn_0059efe6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0059efe6 MOV ECX,EDI */
    {   /* 0059efe8 CALL 0x59ea10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59efedu);
        recomp_call(c, 0x59ea10u);
    }
    c->eip = 0x59efe8u; recomp_jump(c, 0x59efedu); return;
}
__attribute__((noinline)) void fn_0059efed(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0059efed MOV dword ptr [ESP + 0x10],EBP */
    wr16((c->r[4] + 0x14u), (uint16_t)((uint16_t)c->r[5]));  /* 0059eff1 MOV word ptr [ESP + 0x14],BP */
    wr16((c->r[4] + 0x16u), (uint16_t)((uint16_t)c->r[5]));  /* 0059eff6 MOV word ptr [ESP + 0x16],BP */
    c->r[1] = rd32(0xad51d4u);  /* 0059effb MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[5]));  /* 0059f001 MOV dword ptr [ESP + 0x20],EBP */
    {   /* 0059f005 CALL 0x5d6bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f00au);
        recomp_call(c, 0x5d6bc0u);
    }
    c->eip = 0x59f005u; recomp_jump(c, 0x59f00au); return;
}
__attribute__((noinline)) void fn_0059f00a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadeea8u);  /* 0059f00a MOV ECX,dword ptr [0xadeea8] */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0059f010 MOVZX EAX,AX */
    {   /* 0059f013 INC EAX */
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
    {   /* 0059f014 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f015 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 0059f016 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 0059f01a PUSH 0x9f6ce4 */
        uint32_t v_ = 0x9f6ce4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f01f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f020 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f025u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x59f020u; recomp_jump(c, 0x59f025u); return;
}
__attribute__((noinline)) void fn_0059f025(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0059f025 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0059f029 ADD ESP,0x10 */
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
    {   /* 0059f02c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f02d PUSH 0xfb1 */
        uint32_t v_ = 0xfb1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f032 MOV ECX,ESI */
    {   /* 0059f034 CALL 0x5800c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f039u);
        recomp_call(c, 0x5800c0u);
    }
    c->eip = 0x59f034u; recomp_jump(c, 0x59f039u); return;
}
__attribute__((noinline)) void fn_0059f039(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0059f039 MOV ECX,EDI */
    wr32((c->r[7] + 0x2cu), (uint32_t)(0x3u));  /* 0059f03b MOV dword ptr [EDI + 0x2c],0x3 */
    {   /* 0059f042 CALL 0x59ebc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f047u);
        recomp_call(c, 0x59ebc0u);
    }
    c->eip = 0x59f042u; recomp_jump(c, 0x59f047u); return;
}
__attribute__((noinline)) void fn_0059f047(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 0059f047 MOV ECX,dword ptr [0xad51a8] */
    c->r[5] = rd32((c->r[1] + 0x20u));  /* 0059f04d MOV EBP,dword ptr [ECX + 0x20] */
    {   /* 0059f050 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f052u; recomp_jump(c, 0x59f06bu); return; }  /* 0059f052 JE 0x59f06b */
    c->eip = 0x59f052u; recomp_jump(c, 0x59f054u); return;
}
__attribute__((noinline)) void fn_0059f054(X86 *RECOMP_CTX c) {
    {   /* 0059f054 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f056 PUSH 0xa288c8 */
        uint32_t v_ = 0xa288c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f05b PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0059f05d MOV ECX,EBP */
    {   /* 0059f05f CALL 0x692e00 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f064u);
        recomp_call(c, 0x692e00u);
    }
    c->eip = 0x59f05fu; recomp_jump(c, 0x59f064u); return;
}
__attribute__((noinline)) void fn_0059f064(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0059f064 MOV ECX,EBP */
    {   /* 0059f066 CALL 0x692360 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f06bu);
        recomp_call(c, 0x692360u);
    }
    c->eip = 0x59f066u; recomp_jump(c, 0x59f06bu); return;
}
__attribute__((noinline)) void fn_0059f06b(X86 *RECOMP_CTX c) {
    {   /* 0059f06b PUSH 0x16 */
        uint32_t v_ = 0x16u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f06d CALL 0x572650 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f072u);
        recomp_call(c, 0x572650u);
    }
    c->eip = 0x59f06du; recomp_jump(c, 0x59f072u); return;
}
__attribute__((noinline)) void fn_0059f072(X86 *RECOMP_CTX c) {
    {   /* 0059f072 ADD ESP,0x4 */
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
    {   /* 0059f075 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0059f077 MOV ECX,EBX */
    {   /* 0059f079 CALL 0x578780 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f07eu);
        recomp_call(c, 0x578780u);
    }
    c->eip = 0x59f079u; recomp_jump(c, 0x59f07eu); return;
}
__attribute__((noinline)) void fn_0059f07e(X86 *RECOMP_CTX c) {
    {   /* 0059f07e PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f083 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f088 MOV ECX,ESI */
    {   /* 0059f08a CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f08fu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59f08au; recomp_jump(c, 0x59f08fu); return;
}
__attribute__((noinline)) void fn_0059f08f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x2cu));  /* 0059f08f MOV EAX,dword ptr [EDI + 0x2c] */
    {   /* 0059f092 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59f094u; recomp_jump(c, 0x59f0ccu); return; }  /* 0059f094 JNE 0x59f0cc */
    c->eip = 0x59f094u; recomp_jump(c, 0x59f096u); return;
}
__attribute__((noinline)) void fn_0059f096(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xade800u);  /* 0059f096 MOV EDX,dword ptr [0xade800] */
    c->r[0] = rd32(0xade840u);  /* 0059f09c MOV EAX,dword ptr [0xade840] */
    {   /* 0059f0a1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f0a3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f0a4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f0a6 PUSH 0x59e7a0 */
        uint32_t v_ = 0x59e7a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f0ab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f0ac CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f0b1u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x59f0acu; recomp_jump(c, 0x59f0b1u); return;
}
__attribute__((noinline)) void fn_0059f0b1(X86 *RECOMP_CTX c) {
    {   /* 0059f0b1 ADD ESP,0x14 */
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
    {   /* 0059f0b4 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f0b9 PUSH 0xfa1 */
        uint32_t v_ = 0xfa1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f0be MOV ECX,ESI */
    wr32((c->r[3] + 0x24u), (uint32_t)(0x4u));  /* 0059f0c0 MOV dword ptr [EBX + 0x24],0x4 */
    {   /* 0059f0c7 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f0ccu);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59f0c7u; recomp_jump(c, 0x59f0ccu); return;
}
__attribute__((noinline)) void fn_0059f0cc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0059f0cc MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 0059f0d0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f0d1 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f0d6u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x59f0d1u; recomp_jump(c, 0x59f0d6u); return;
}
__attribute__((noinline)) void fn_0059f0d6(X86 *RECOMP_CTX c) {
    {   /* 0059f0d6 ADD ESP,0x4 */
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
    {   /* 0059f0d9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059f0da POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059f0db POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0059f0dc MOV AL,0x1 */
    {   /* 0059f0de POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0059f0df MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0059f0e3 MOV dword ptr FS:[0x0],ECX */
    {   /* 0059f0ea ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059f0ed RET */
}
__attribute__((noinline)) void fn_0059f0ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0059f0ee MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0059f0f1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f0f3u; recomp_jump(c, 0x59f0fdu); return; }  /* 0059f0f3 JE 0x59f0fd */
    c->eip = 0x59f0f3u; recomp_jump(c, 0x59f0f5u); return;
}
__attribute__((noinline)) void fn_0059f0f5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0059f0f5 MOV EDX,dword ptr [EBX] */
    {   /* 0059f0f7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0059f0f9 MOV ECX,EBX */
    {   /* 0059f0fb CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x59f0fdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59f0fbu; recomp_jump(c, 0x59f0fdu); return;
}
__attribute__((noinline)) void fn_0059f0fd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0059f0fd MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0059f101 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059f102 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0059f103 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059f105 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0059f106 MOV dword ptr FS:[0x0],ECX */
    {   /* 0059f10d ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059f110 RET */
}
__attribute__((noinline)) void fn_0059f120(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0059f120 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32(c->r[0]);  /* 0059f124 MOV EDX,dword ptr [EAX] */
    wr32(0xae2d4cu, (uint32_t)(c->r[2]));  /* 0059f126 MOV dword ptr [0xae2d4c],EDX */
    fpush(c, (double)rdf32(c->r[0]));  /* 0059f12c FLD float ptr [EAX] */
    {   /* 0059f12e XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[2]));  /* 0059f130 MOV dword ptr [ECX + 0x2c],EDX */
    {   /* 0059f133 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 0059f134 MOV ESI,dword ptr [EAX + 0x4] */
    wr32(0xae2d50u, (uint32_t)(c->r[6]));  /* 0059f137 MOV dword ptr [0xae2d50],ESI */
    {   /* 0059f13d FADD float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[2]));  /* 0059f140 MOV dword ptr [ECX + 0x30],EDX */
    c->r[6] = rd32((c->r[0] + 0x8u));  /* 0059f143 MOV ESI,dword ptr [EAX + 0x8] */
    wr32(0xae2d54u, (uint32_t)(c->r[6]));  /* 0059f146 MOV dword ptr [0xae2d54],ESI */
    {   /* 0059f14c FADD float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[2]));  /* 0059f14f MOV dword ptr [ECX + 0x34],EDX */
    c->r[6] = rd32((c->r[0] + 0xcu));  /* 0059f152 MOV ESI,dword ptr [EAX + 0xc] */
    wr32(0xae2d58u, (uint32_t)(c->r[6]));  /* 0059f155 MOV dword ptr [0xae2d58],ESI */
    {   /* 0059f15b FADD float ptr [EAX + 0xc] */
        double v_ = (double)rdf32((c->r[0] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0059f15e FLD float ptr [0x9eb4e0] */
    wr32((c->r[1] + 0x38u), (uint32_t)(c->r[2]));  /* 0059f164 MOV dword ptr [ECX + 0x38],EDX */
    {   /* 0059f167 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    fpush_st(c, 1);  /* 0059f168 FLD ST1 */
    {   /* 0059f16a FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059f16c FNSTSW AX */
    {   /* 0059f16e TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x59f171u; recomp_jump(c, 0x59f189u); return; }  /* 0059f171 JNP 0x59f189 */
    c->eip = 0x59f171u; recomp_jump(c, 0x59f173u); return;
}
__attribute__((noinline)) void fn_0059f173(X86 *RECOMP_CTX c) {
    {   /* 0059f173 SUB ESP,0x8 */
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
    {   /* 0059f176 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0059f179 PUSH 0xa28950 */
        uint32_t v_ = 0xa28950u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f17e CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f183u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x59f17eu; recomp_jump(c, 0x59f183u); return;
}
__attribute__((noinline)) void fn_0059f183(X86 *RECOMP_CTX c) {
    {   /* 0059f183 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0059f186 RET 0x4 */
}
__attribute__((noinline)) void fn_0059f189(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0059f189 FSTP ST0 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0059f18b RET 0x4 */
}
__attribute__((noinline)) void fn_0059f190(X86 *RECOMP_CTX c) {
    {   /* 0059f190 PUSH 0x3ef */
        uint32_t v_ = 0x3efu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f195 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f19au);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x59f195u; recomp_jump(c, 0x59f19au); return;
}
__attribute__((noinline)) void fn_0059f19a(X86 *RECOMP_CTX c) {
    {   /* 0059f19a ADD ESP,0x4 */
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
    {   /* 0059f19d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f19fu; recomp_jump(c, 0x59f1afu); return; }  /* 0059f19f JE 0x59f1af */
    c->eip = 0x59f19fu; recomp_jump(c, 0x59f1a1u); return;
}
__attribute__((noinline)) void fn_0059f1a1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0059f1a1 MOV ECX,EAX */
    {   /* 0059f1a3 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f1a8u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x59f1a3u; recomp_jump(c, 0x59f1a8u); return;
}
__attribute__((noinline)) void fn_0059f1a8(X86 *RECOMP_CTX c) {
    {   /* 0059f1a8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f1aau; recomp_jump(c, 0x59f1afu); return; }  /* 0059f1aa JE 0x59f1af */
    c->eip = 0x59f1aau; recomp_jump(c, 0x59f1acu); return;
}
__attribute__((noinline)) void fn_0059f1ac(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0059f1ac MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059f1ae RET */
}
__attribute__((noinline)) void fn_0059f1af(X86 *RECOMP_CTX c) {
    {   /* 0059f1af XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059f1b1 RET */
}
__attribute__((noinline)) void fn_0059f1c0(X86 *RECOMP_CTX c) {
    {   /* 0059f1c0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 0059f1c1 MOV EBP,ESP */
    {   /* 0059f1c3 AND ESP,0xfffffff8 */
        uint32_t r_ = (c->r[4] & 0xfffffff8u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059f1c6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f1c8 PUSH 0x982879 */
        uint32_t v_ = 0x982879u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0059f1cd MOV EAX,dword ptr FS:[0x0] */
    {   /* 0059f1d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0059f1d4 MOV dword ptr FS:[0x0],ESP */
    {   /* 0059f1db SUB ESP,0x520 */
        uint32_t a_ = c->r[4], b_ = 0x520u;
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
    c->r[0] = rd32(0xad3404u);  /* 0059f1e1 MOV EAX,dword ptr [0xad3404] */
    {   /* 0059f1e6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f1e7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f1e8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0059f1e9 MOV EDI,ECX */
    wr32((c->r[4] + 0x524u), (uint32_t)(c->r[0]));  /* 0059f1eb MOV dword ptr [ESP + 0x524],EAX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 0059f1f2 MOV dword ptr [ESP + 0x14],EDI */
    {   /* 0059f1f6 CALL 0x577ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f1fbu);
        recomp_call(c, 0x577ca0u);
    }
    c->eip = 0x59f1f6u; recomp_jump(c, 0x59f1fbu); return;
}
__attribute__((noinline)) void fn_0059f1fb(X86 *RECOMP_CTX c) {
    {   /* 0059f1fb XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(0xa28a9cu));  /* 0059f1fd MOV dword ptr [EDI],0xa28a9c */
    wr32((c->r[7] + 0x4cu), (uint32_t)(c->r[6]));  /* 0059f203 MOV dword ptr [EDI + 0x4c],ESI */
    wr32((c->r[7] + 0x50u), (uint32_t)(c->r[6]));  /* 0059f206 MOV dword ptr [EDI + 0x50],ESI */
    {   /* 0059f209 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[7] + 0x40u), (uint32_t)(c->r[6]));  /* 0059f20c MOV dword ptr [EDI + 0x40],ESI */
    wr32((c->r[7] + 0x3cu), (uint32_t)(c->r[0]));  /* 0059f20f MOV dword ptr [EDI + 0x3c],EAX */
    wr32((c->r[7] + 0x28u), (uint32_t)(c->r[0]));  /* 0059f212 MOV dword ptr [EDI + 0x28],EAX */
    wr32((c->r[7] + 0x60u), (uint32_t)(c->r[6]));  /* 0059f215 MOV dword ptr [EDI + 0x60],ESI */
    wr32((c->r[7] + 0x64u), (uint32_t)(c->r[6]));  /* 0059f218 MOV dword ptr [EDI + 0x64],ESI */
    wr8((c->r[7] + 0x70u), (uint8_t)(0x0u));  /* 0059f21b MOV byte ptr [EDI + 0x70],0x0 */
    c->r[0] = rd32(0xad51a8u);  /* 0059f21f MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 0059f224 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 0059f227 CMP ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x534u), (uint32_t)(c->r[6]));  /* 0059f229 MOV dword ptr [ESP + 0x534],ESI */
    if (c->eflags_zf) { c->eip = 0x59f230u; recomp_jump(c, 0x59f237u); return; }  /* 0059f230 JE 0x59f237 */
    c->eip = 0x59f230u; recomp_jump(c, 0x59f232u); return;
}
__attribute__((noinline)) void fn_0059f232(X86 *RECOMP_CTX c) {
    {   /* 0059f232 CALL 0x6914d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f237u);
        recomp_call(c, 0x6914d0u);
    }
    c->eip = 0x59f232u; recomp_jump(c, 0x59f237u); return;
}
__attribute__((noinline)) void fn_0059f237(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 0059f237 MOV dword ptr [ESP + 0x10],0x0 */
    c->r[3] = (c->r[7] + 0x2cu);  /* 0059f23f LEA EBX,dword ptr [EDI + 0x2c] */
    c->eip = 0x59f23fu; recomp_jump(c, 0x59f242u); return;
}
__attribute__((noinline)) void fn_0059f242(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] * 4u + 0xabf5e0u));  /* 0059f242 MOV EAX,dword ptr [ESI*0x4 + 0xabf5e0] */
    {   /* 0059f249 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59f24bu; recomp_jump(c, 0x59f25du); return; }  /* 0059f24b JNE 0x59f25d */
    c->eip = 0x59f24bu; recomp_jump(c, 0x59f24du); return;
}
__attribute__((noinline)) void fn_0059f24d(X86 *RECOMP_CTX c) {
    {   /* 0059f24d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f24e PUSH 0xa28a48 */
        uint32_t v_ = 0xa28a48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f253 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f258u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x59f253u; recomp_jump(c, 0x59f258u); return;
}
__attribute__((noinline)) void fn_0059f258(X86 *RECOMP_CTX c) {
    {   /* 0059f258 ADD ESP,0x8 */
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
    c->eip = 0x59f25bu; recomp_jump(c, 0x59f270u); return;  /* 0059f25b JMP 0x59f270 */
}
__attribute__((noinline)) void fn_0059f25d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0059f25d MOV ECX,dword ptr [EAX] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0059f25f FLD float ptr [ESP + 0x10] */
    wr32((c->r[6] * 4u + 0xae2d4cu), (uint32_t)(c->r[1]));  /* 0059f263 MOV dword ptr [ESI*0x4 + 0xae2d4c],ECX */
    {   /* 0059f26a FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0059f26c FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x59f26cu; recomp_jump(c, 0x59f270u); return;
}
__attribute__((noinline)) void fn_0059f270(X86 *RECOMP_CTX c) {
    wr32(c->r[3], (uint32_t)(0x0u));  /* 0059f270 MOV dword ptr [EBX],0x0 */
    {   /* 0059f276 INC ESI */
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
    {   /* 0059f277 ADD EBX,0x4 */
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
    {   /* 0059f27a CMP ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59f27du; recomp_jump(c, 0x59f242u); return; }  /* 0059f27d JL 0x59f242 */
    c->eip = 0x59f27du; recomp_jump(c, 0x59f27fu); return;
}
__attribute__((noinline)) void fn_0059f27f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0059f27f FLD float ptr [ESP + 0x10] */
    {   /* 0059f283 FCOMP float ptr [0x9eb4e0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb4e0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059f289 FNSTSW AX */
    {   /* 0059f28b TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59f28eu; recomp_jump(c, 0x59f29cu); return; }  /* 0059f28e JNE 0x59f29c */
    c->eip = 0x59f28eu; recomp_jump(c, 0x59f290u); return;
}
__attribute__((noinline)) void fn_0059f290(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0059f290 FLD float ptr [ESP + 0x10] */
    {   /* 0059f294 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->eip = 0x59f29au; recomp_jump(c, 0x59f2a6u); return;  /* 0059f29a JMP 0x59f2a6 */
}
__attribute__((noinline)) void fn_0059f29c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0059f29c FLD float ptr [0x9eb4e0] */
    {   /* 0059f2a2 FSUB float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->eip = 0x59f2a2u; recomp_jump(c, 0x59f2a6u); return;
}
__attribute__((noinline)) void fn_0059f2a6(X86 *RECOMP_CTX c) {
    {   /* 0059f2a6 FCOMP float ptr [0x9f2a94] */
        fcom(c, ST(c, 0), (double)rdf32(0x9f2a94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059f2ac FNSTSW AX */
    {   /* 0059f2ae TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x59f2b1u; recomp_jump(c, 0x59f3b9u); return; }  /* 0059f2b1 JNP 0x59f3b9 */
    c->eip = 0x59f2b1u; recomp_jump(c, 0x59f2b7u); return;
}
__attribute__((noinline)) void fn_0059f2b7(X86 *RECOMP_CTX c) {
    {   /* 0059f2b7 PUSH 0xa289f8 */
        uint32_t v_ = 0xa289f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x124u);  /* 0059f2bc LEA EDX,dword ptr [ESP + 0x124] */
    {   /* 0059f2c3 PUSH 0x400 */
        uint32_t v_ = 0x400u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f2c8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f2c9 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x59f2ceu);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x59f2c9u; recomp_jump(c, 0x59f2ceu); return;
}
__attribute__((noinline)) void fn_0059f2ce(X86 *RECOMP_CTX c) {
    {   /* 0059f2ce ADD ESP,0xc */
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
    c->r[6] = 0xabf5e0u;  /* 0059f2d1 MOV ESI,0xabf5e0 */
    c->eip = 0x59f2d1u; recomp_jump(c, 0x59f2d6u); return;
}
__attribute__((noinline)) void fn_0059f2d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0059f2d6 MOV EAX,dword ptr [ESI] */
    {   /* 0059f2d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f2dau; recomp_jump(c, 0x59f301u); return; }  /* 0059f2da JE 0x59f301 */
    c->eip = 0x59f2dau; recomp_jump(c, 0x59f2dcu); return;
}
__attribute__((noinline)) void fn_0059f2dc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[0]));  /* 0059f2dc FLD float ptr [EAX] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0059f2de MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0059f2e1 SUB ESP,0x8 */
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
    {   /* 0059f2e4 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0059f2e7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f2e8 PUSH 0xa289e8 */
        uint32_t v_ = 0xa289e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 0059f2ed LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0059f2f1 PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f2f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f2f7 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x59f2fcu);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x59f2f7u; recomp_jump(c, 0x59f2fcu); return;
}
__attribute__((noinline)) void fn_0059f2fc(X86 *RECOMP_CTX c) {
    {   /* 0059f2fc ADD ESP,0x18 */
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
    c->eip = 0x59f2ffu; recomp_jump(c, 0x59f31cu); return;  /* 0059f2ff JMP 0x59f31c */
}
__attribute__((noinline)) void fn_0059f301(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0059f301 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0059f304 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f305 PUSH 0xa289d4 */
        uint32_t v_ = 0xa289d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 0059f30a LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 0059f30e PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f313 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f314 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x59f319u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x59f314u; recomp_jump(c, 0x59f319u); return;
}
__attribute__((noinline)) void fn_0059f319(X86 *RECOMP_CTX c) {
    {   /* 0059f319 ADD ESP,0x10 */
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
    c->eip = 0x59f319u; recomp_jump(c, 0x59f31cu); return;
}
__attribute__((noinline)) void fn_0059f31c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x120u);  /* 0059f31c LEA EAX,dword ptr [ESP + 0x120] */
    c->r[2] = (c->r[0] + 0x1u);  /* 0059f323 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x59f323u; recomp_jump(c, 0x59f326u); return;
}
__attribute__((noinline)) void fn_0059f326(X86 *RECOMP_CTX c) {
L_0059f326: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0059f326 MOV CL,byte ptr [EAX] */
    {   /* 0059f328 INC EAX */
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
    {   /* 0059f329 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0059f326u); }  /* 0059f32b JNE 0x59f326 */
    c->eip = 0x59f32bu; recomp_jump(c, 0x59f32du); return;
}
__attribute__((noinline)) void fn_0059f32d(X86 *RECOMP_CTX c) {
    {   /* 0059f32d SUB EAX,EDX */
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
    c->r[2] = 0x400u;  /* 0059f32f MOV EDX,0x400 */
    {   /* 0059f334 SUB EDX,EAX */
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
    {   /* 0059f336 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 0059f337 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0059f33b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x128u);  /* 0059f33c LEA ECX,dword ptr [ESP + 0x128] */
    {   /* 0059f343 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f344 CALL 0x963dab */
        c->r[4] -= 4; wr32(c->r[4], 0x59f349u);
        recomp_call(c, 0x963dabu);
    }
    c->eip = 0x59f344u; recomp_jump(c, 0x59f349u); return;
}
__attribute__((noinline)) void fn_0059f349(X86 *RECOMP_CTX c) {
    {   /* 0059f349 ADD ESI,0x4 */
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
    {   /* 0059f34c ADD ESP,0xc */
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
    {   /* 0059f34f CMP ESI,0xabf5f0 */
        uint32_t a_ = c->r[6], b_ = 0xabf5f0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x59f355u; recomp_jump(c, 0x59f2d6u); return; }  /* 0059f355 JL 0x59f2d6 */
    c->eip = 0x59f355u; recomp_jump(c, 0x59f35bu); return;
}
__attribute__((noinline)) void fn_0059f35b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0059f35b FLD float ptr [ESP + 0x10] */
    {   /* 0059f35f SUB ESP,0x8 */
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
    {   /* 0059f362 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0059f365 PUSH 0xa289c0 */
        uint32_t v_ = 0xa289c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x24u);  /* 0059f36a LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0059f36e PUSH 0x104 */
        uint32_t v_ = 0x104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f373 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f374 CALL 0x96191e */
        c->r[4] -= 4; wr32(c->r[4], 0x59f379u);
        recomp_call(c, 0x96191eu);
    }
    c->eip = 0x59f374u; recomp_jump(c, 0x59f379u); return;
}
__attribute__((noinline)) void fn_0059f379(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x134u);  /* 0059f379 LEA EAX,dword ptr [ESP + 0x134] */
    {   /* 0059f380 ADD ESP,0x14 */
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
    c->r[2] = (c->r[0] + 0x1u);  /* 0059f383 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x59f383u; recomp_jump(c, 0x59f386u); return;
}
__attribute__((noinline)) void fn_0059f386(X86 *RECOMP_CTX c) {
L_0059f386: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0059f386 MOV CL,byte ptr [EAX] */
    {   /* 0059f388 INC EAX */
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
    {   /* 0059f389 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0059f386u); }  /* 0059f38b JNE 0x59f386 */
    c->eip = 0x59f38bu; recomp_jump(c, 0x59f38du); return;
}
__attribute__((noinline)) void fn_0059f38d(X86 *RECOMP_CTX c) {
    {   /* 0059f38d SUB EAX,EDX */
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
    c->r[1] = 0x400u;  /* 0059f38f MOV ECX,0x400 */
    {   /* 0059f394 SUB ECX,EAX */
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
    {   /* 0059f396 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0059f397 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0059f39b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x128u);  /* 0059f39c LEA EAX,dword ptr [ESP + 0x128] */
    {   /* 0059f3a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f3a4 CALL 0x963dab */
        c->r[4] -= 4; wr32(c->r[4], 0x59f3a9u);
        recomp_call(c, 0x963dabu);
    }
    c->eip = 0x59f3a4u; recomp_jump(c, 0x59f3a9u); return;
}
__attribute__((noinline)) void fn_0059f3a9(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x12cu);  /* 0059f3a9 LEA ECX,dword ptr [ESP + 0x12c] */
    {   /* 0059f3b0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f3b1 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f3b6u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x59f3b1u; recomp_jump(c, 0x59f3b6u); return;
}
__attribute__((noinline)) void fn_0059f3b6(X86 *RECOMP_CTX c) {
    {   /* 0059f3b6 ADD ESP,0x10 */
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
    c->eip = 0x59f3b6u; recomp_jump(c, 0x59f3b9u); return;
}
__attribute__((noinline)) void fn_0059f3b9(X86 *RECOMP_CTX c) {
    {   /* 0059f3b9 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f3bb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f3c0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x59f3bbu; recomp_jump(c, 0x59f3c0u); return;
}
__attribute__((noinline)) void fn_0059f3c0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059f3c0 MOV ESI,EAX */
    {   /* 0059f3c2 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0059f3c5 MOV dword ptr [ESP + 0x10],ESI */
    {   /* 0059f3c9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32(0x9eb0bcu);  /* 0059f3cb MOV EBX,dword ptr [0x9eb0bc] */
    wr8((c->r[4] + 0x534u), (uint8_t)(0x1u));  /* 0059f3d1 MOV byte ptr [ESP + 0x534],0x1 */
    if (c->eflags_zf) { c->eip = 0x59f3d9u; recomp_jump(c, 0x59f3e7u); return; }  /* 0059f3d9 JE 0x59f3e7 */
    c->eip = 0x59f3d9u; recomp_jump(c, 0x59f3dbu); return;
}
__attribute__((noinline)) void fn_0059f3db(X86 *RECOMP_CTX c) {
    {   /* 0059f3db CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x59f3ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59f3dbu; recomp_jump(c, 0x59f3ddu); return;
}
__attribute__((noinline)) void fn_0059f3dd(X86 *RECOMP_CTX c) {
    {   /* 0059f3dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f3de MOV ECX,ESI */
    {   /* 0059f3e0 CALL 0x475fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f3e5u);
        recomp_call(c, 0x475fe0u);
    }
    c->eip = 0x59f3e0u; recomp_jump(c, 0x59f3e5u); return;
}
__attribute__((noinline)) void fn_0059f3e5(X86 *RECOMP_CTX c) {
    c->eip = 0x59f3e5u; recomp_jump(c, 0x59f3e9u); return;  /* 0059f3e5 JMP 0x59f3e9 */
}
__attribute__((noinline)) void fn_0059f3e7(X86 *RECOMP_CTX c) {
    {   /* 0059f3e7 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x59f3e7u; recomp_jump(c, 0x59f3e9u); return;
}
__attribute__((noinline)) void fn_0059f3e9(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x534u), (uint8_t)(0x0u));  /* 0059f3e9 MOV byte ptr [ESP + 0x534],0x0 */
    wr32((c->r[7] + 0x54u), (uint32_t)(c->r[6]));  /* 0059f3f1 MOV dword ptr [EDI + 0x54],ESI */
    {   /* 0059f3f4 CALL EBX */
        uint32_t t_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], 0x59f3f6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59f3f4u; recomp_jump(c, 0x59f3f6u); return;
}
__attribute__((noinline)) void fn_0059f3f6(X86 *RECOMP_CTX c) {
    {   /* 0059f3f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f3f7 MOV ECX,ESI */
    {   /* 0059f3f9 CALL 0x475ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f3feu);
        recomp_call(c, 0x475ea0u);
    }
    c->eip = 0x59f3f9u; recomp_jump(c, 0x59f3feu); return;
}
__attribute__((noinline)) void fn_0059f3fe(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x54u));  /* 0059f3fe MOV EDX,dword ptr [EDI + 0x54] */
    c->r[0] = rd32((c->r[2] + 0x10u));  /* 0059f401 MOV EAX,dword ptr [EDX + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x52cu));  /* 0059f404 MOV ECX,dword ptr [ESP + 0x52c] */
    wr32((c->r[7] + 0x68u), (uint32_t)(c->r[0]));  /* 0059f40b MOV dword ptr [EDI + 0x68],EAX */
    wr32((c->r[7] + 0x6cu), (uint32_t)(c->r[0]));  /* 0059f40e MOV dword ptr [EDI + 0x6c],EAX */
    c->r[0] = rd32(0xae2da4u);  /* 0059f411 MOV EAX,dword ptr [0xae2da4] */
    wr32((c->r[7] + 0x40u), (uint32_t)(c->r[0]));  /* 0059f416 MOV dword ptr [EDI + 0x40],EAX */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0059f419 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x524u));  /* 0059f420 MOV ECX,dword ptr [ESP + 0x524] */
    c->r[0] = c->r[7];  /* 0059f427 MOV EAX,EDI */
    {   /* 0059f429 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x59f42eu);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x59f429u; recomp_jump(c, 0x59f42eu); return;
}
__attribute__((noinline)) void fn_0059f42e(X86 *RECOMP_CTX c) {
    {   /* 0059f42e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0059f42f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059f430 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0059f431 MOV ESP,EBP */
    {   /* 0059f433 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059f434 RET */
}
__attribute__((noinline)) void fn_0059f440(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3efu;  /* 0059f440 MOV EAX,0x3ef */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059f445 RET */
}
__attribute__((noinline)) void fn_0059f450(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad76b4u);  /* 0059f450 MOV EAX,dword ptr [0xad76b4] */
    {   /* 0059f455 SUB ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    {   /* 0059f458 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f459 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059f45b CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x59f45du; recomp_jump(c, 0x59f474u); return; }  /* 0059f45d JNE 0x59f474 */
    c->eip = 0x59f45du; recomp_jump(c, 0x59f45fu); return;
}
__attribute__((noinline)) void fn_0059f45f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 0059f45f MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 0059f462 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f463 PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f468 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f46du);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59f468u; recomp_jump(c, 0x59f46du); return;
}
__attribute__((noinline)) void fn_0059f46d(X86 *RECOMP_CTX c) {
    {   /* 0059f46d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0059f46e ADD ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0059f471 RET 0x4 */
}
__attribute__((noinline)) void fn_0059f474(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x50u));  /* 0059f474 MOV EAX,dword ptr [ECX + 0x50] */
    {   /* 0059f477 ADD ECX,0x4c */
        uint32_t a_ = c->r[1], b_ = 0x4cu;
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
    {   /* 0059f47a CMP EAX,ESI */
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0059f47c MOV dword ptr [ESP + 0xc],ECX */
    if (!c->eflags_zf) { c->eip = 0x59f480u; recomp_jump(c, 0x59f69du); return; }  /* 0059f480 JNE 0x59f69d */
    c->eip = 0x59f480u; recomp_jump(c, 0x59f486u); return;
}
__attribute__((noinline)) void fn_0059f486(X86 *RECOMP_CTX c) {
    {   /* 0059f486 CMP dword ptr [ECX],ESI */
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
    if (!c->eflags_zf) { c->eip = 0x59f488u; recomp_jump(c, 0x59f69du); return; }  /* 0059f488 JNE 0x59f69d */
    c->eip = 0x59f488u; recomp_jump(c, 0x59f48eu); return;
}
__attribute__((noinline)) void fn_0059f48e(X86 *RECOMP_CTX c) {
    {   /* 0059f48e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f48f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f490 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x3cu));  /* 0059f491 MOV EDI,dword ptr [ESP + 0x3c] */
    {   /* 0059f495 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059f497 CMP EDI,ESI */
        uint32_t a_ = c->r[7], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f499u; recomp_jump(c, 0x59f4e4u); return; }  /* 0059f499 JE 0x59f4e4 */
    c->eip = 0x59f499u; recomp_jump(c, 0x59f49bu); return;
}
__attribute__((noinline)) void fn_0059f49b(X86 *RECOMP_CTX c) {
    {   /* 0059f49b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f49c CALL 0x4ef7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f4a1u);
        recomp_call(c, 0x4ef7f0u);
    }
    c->eip = 0x59f49cu; recomp_jump(c, 0x59f4a1u); return;
}
__attribute__((noinline)) void fn_0059f4a1(X86 *RECOMP_CTX c) {
    {   /* 0059f4a1 ADD ESP,0x4 */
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
    {   /* 0059f4a4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59f4a6u; recomp_jump(c, 0x59f4bbu); return; }  /* 0059f4a6 JNE 0x59f4bb */
    c->eip = 0x59f4a6u; recomp_jump(c, 0x59f4a8u); return;
}
__attribute__((noinline)) void fn_0059f4a8(X86 *RECOMP_CTX c) {
    {   /* 0059f4a8 PUSH 0x283 */
        uint32_t v_ = 0x283u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f4ad PUSH 0xa28ad8 */
        uint32_t v_ = 0xa28ad8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f4b2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f4b3 CALL 0x818730 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f4b8u);
        recomp_call(c, 0x818730u);
    }
    c->eip = 0x59f4b3u; recomp_jump(c, 0x59f4b8u); return;
}
__attribute__((noinline)) void fn_0059f4b8(X86 *RECOMP_CTX c) {
    {   /* 0059f4b8 ADD ESP,0xc */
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
    c->eip = 0x59f4b8u; recomp_jump(c, 0x59f4bbu); return;
}
__attribute__((noinline)) void fn_0059f4bb(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[7] + 0x4u)));  /* 0059f4bb MOVZX EAX,byte ptr [EDI + 0x4] */
    {   /* 0059f4bf ADD EAX,-0x30 */
        uint32_t a_ = c->r[0], b_ = 0xffffffd0u;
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
    {   /* 0059f4c2 CMP EAX,0x5 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x59f4c5u; recomp_jump(c, 0x59f4e4u); return; }  /* 0059f4c5 JA 0x59f4e4 */
    c->eip = 0x59f4c5u; recomp_jump(c, 0x59f4c7u); return;
}
__attribute__((noinline)) void fn_0059f4c7(X86 *RECOMP_CTX c) {
    {   /* 0059f4c7 JMP dword ptr [EAX*0x4 + 0x59f6a4] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x59f6a4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0059f4ce(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[7];  /* 0059f4ce MOV EBP,EDI */
    c->eip = 0x59f4d0u; recomp_jump(c, 0x59f4e4u); return;  /* 0059f4d0 JMP 0x59f4e4 */
}
__attribute__((noinline)) void fn_0059f4d2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0059f4d2 MOV ECX,EDI */
    {   /* 0059f4d4 CALL 0x4c1220 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f4d9u);
        recomp_call(c, 0x4c1220u);
    }
    c->eip = 0x59f4d4u; recomp_jump(c, 0x59f4d9u); return;
}
__attribute__((noinline)) void fn_0059f4d9(X86 *RECOMP_CTX c) {
    c->eip = 0x59f4d9u; recomp_jump(c, 0x59f4e2u); return;  /* 0059f4d9 JMP 0x59f4e2 */
}
__attribute__((noinline)) void fn_0059f4db(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0059f4db MOV ECX,EDI */
    {   /* 0059f4dd CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f4e2u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x59f4ddu; recomp_jump(c, 0x59f4e2u); return;
}
__attribute__((noinline)) void fn_0059f4e2(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0059f4e2 MOV EBP,EAX */
    c->eip = 0x59f4e2u; recomp_jump(c, 0x59f4e4u); return;
}
__attribute__((noinline)) void fn_0059f4e4(X86 *RECOMP_CTX c) {
    c->r[3] = rd32(0xad76b4u);  /* 0059f4e4 MOV EBX,dword ptr [0xad76b4] */
    {   /* 0059f4ea XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059f4ec ADD EBX,0x9c */
        uint32_t a_ = c->r[3], b_ = 0x9cu;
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
    {   /* 0059f4f2 CMP EBX,ESI */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[6]));  /* 0059f4f4 MOV dword ptr [ESP + 0x30],ESI */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[6]));  /* 0059f4f8 MOV dword ptr [ESP + 0x34],ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 0059f4fc MOV dword ptr [ESP + 0x20],ESI */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 0059f500 MOV dword ptr [ESP + 0x24],ESI */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[6]));  /* 0059f504 MOV dword ptr [ESP + 0x28],ESI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 0059f508 MOV dword ptr [ESP + 0x2c],ESI */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 0059f50c MOV dword ptr [ESP + 0x3c],ECX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0059f510 MOV dword ptr [ESP + 0x14],ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 0059f514 MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x59f518u; recomp_jump(c, 0x59f580u); return; }  /* 0059f518 JE 0x59f580 */
    c->eip = 0x59f518u; recomp_jump(c, 0x59f51au); return;
}
__attribute__((noinline)) void fn_0059f51a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0059f51a LEA EBX,dword ptr [EBX] */
    c->eip = 0x59f51au; recomp_jump(c, 0x59f520u); return;
}
__attribute__((noinline)) void fn_0059f520(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 0059f520 MOV ESI,dword ptr [EBX] */
    {   /* 0059f522 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f524u; recomp_jump(c, 0x59f573u); return; }  /* 0059f524 JE 0x59f573 */
    c->eip = 0x59f524u; recomp_jump(c, 0x59f526u); return;
}
__attribute__((noinline)) void fn_0059f526(X86 *RECOMP_CTX c) {
    {   /* 0059f526 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f527 MOV ECX,ESI */
    {   /* 0059f529 CALL 0x4efb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f52eu);
        recomp_call(c, 0x4efb70u);
    }
    c->eip = 0x59f529u; recomp_jump(c, 0x59f52eu); return;
}
__attribute__((noinline)) void fn_0059f52e(X86 *RECOMP_CTX c) {
    {   /* 0059f52e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f530u; recomp_jump(c, 0x59f555u); return; }  /* 0059f530 JE 0x59f555 */
    c->eip = 0x59f530u; recomp_jump(c, 0x59f532u); return;
}
__attribute__((noinline)) void fn_0059f532(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0059f532 MOV ECX,ESI */
    {   /* 0059f534 CALL 0x4ef990 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f539u);
        recomp_call(c, 0x4ef990u);
    }
    c->eip = 0x59f534u; recomp_jump(c, 0x59f539u); return;
}
__attribute__((noinline)) void fn_0059f539(X86 *RECOMP_CTX c) {
    {   /* 0059f539 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f53bu; recomp_jump(c, 0x59f547u); return; }  /* 0059f53b JE 0x59f547 */
    c->eip = 0x59f53bu; recomp_jump(c, 0x59f53du); return;
}
__attribute__((noinline)) void fn_0059f53d(X86 *RECOMP_CTX c) {
    {   /* 0059f53d INC dword ptr [ESP + 0x3c] */
        uint32_t ad_ = (c->r[4] + 0x3cu);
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
    c->r[1] = (c->r[4] + 0x30u);  /* 0059f541 LEA ECX,dword ptr [ESP + 0x30] */
    c->eip = 0x59f545u; recomp_jump(c, 0x59f56du); return;  /* 0059f545 JMP 0x59f56d */
}
__attribute__((noinline)) void fn_0059f547(X86 *RECOMP_CTX c) {
    {   /* 0059f547 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f549u; recomp_jump(c, 0x59f573u); return; }  /* 0059f549 JE 0x59f573 */
    c->eip = 0x59f549u; recomp_jump(c, 0x59f54bu); return;
}
__attribute__((noinline)) void fn_0059f54b(X86 *RECOMP_CTX c) {
    {   /* 0059f54b INC dword ptr [ESP + 0x14] */
        uint32_t ad_ = (c->r[4] + 0x14u);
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
    c->r[1] = (c->r[4] + 0x20u);  /* 0059f54f LEA ECX,dword ptr [ESP + 0x20] */
    c->eip = 0x59f553u; recomp_jump(c, 0x59f56du); return;  /* 0059f553 JMP 0x59f56d */
}
__attribute__((noinline)) void fn_0059f555(X86 *RECOMP_CTX c) {
    {   /* 0059f555 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f557u; recomp_jump(c, 0x59f573u); return; }  /* 0059f557 JE 0x59f573 */
    c->eip = 0x59f557u; recomp_jump(c, 0x59f559u); return;
}
__attribute__((noinline)) void fn_0059f559(X86 *RECOMP_CTX c) {
    {   /* 0059f559 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0059f55a MOV ECX,ESI */
    {   /* 0059f55c CALL 0x4efb70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f561u);
        recomp_call(c, 0x4efb70u);
    }
    c->eip = 0x59f55cu; recomp_jump(c, 0x59f561u); return;
}
__attribute__((noinline)) void fn_0059f561(X86 *RECOMP_CTX c) {
    {   /* 0059f561 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59f563u; recomp_jump(c, 0x59f573u); return; }  /* 0059f563 JE 0x59f573 */
    c->eip = 0x59f563u; recomp_jump(c, 0x59f565u); return;
}
__attribute__((noinline)) void fn_0059f565(X86 *RECOMP_CTX c) {
    {   /* 0059f565 INC dword ptr [ESP + 0x10] */
        uint32_t ad_ = (c->r[4] + 0x10u);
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
    c->r[1] = (c->r[4] + 0x28u);  /* 0059f569 LEA ECX,dword ptr [ESP + 0x28] */
    c->eip = 0x59f569u; recomp_jump(c, 0x59f56du); return;
}
__attribute__((noinline)) void fn_0059f56d(X86 *RECOMP_CTX c) {
    {   /* 0059f56d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059f56e CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x59f573u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x59f56eu; recomp_jump(c, 0x59f573u); return;
}
__attribute__((noinline)) void fn_0059f573(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0059f573 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0059f576 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x59f578u; recomp_jump(c, 0x59f520u); return; }  /* 0059f578 JNE 0x59f520 */
    c->eip = 0x59f578u; recomp_jump(c, 0x59f57au); return;
}
__attribute__((noinline)) void fn_0059f57a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0059f57a MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 0059f57e XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x59f57eu; recomp_jump(c, 0x59f580u); return;
}
__attribute__((noinline)) void fn_0059f580(X86 *RECOMP_CTX c) {
    {   /* 0059f580 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x59f582u; recomp_jump(c, 0x59f590u); return;  /* 0059f582 JMP 0x59f590 */
}
__attribute__((noinline)) void fn_0059f584(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 0059f584 MOV ECX,dword ptr [ESP + 0x3c] */
    {   /* 0059f588 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[3];  /* 0059f58a LEA EBX,dword ptr [EBX] */
    c->eip = 0x59f58au; recomp_jump(c, 0x59f590u); return;
}
__attribute__((noinline)) void fn_0059f590(X86 *RECOMP_CTX c) {
    {   /* 0059f590 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = c->r[2];  /* 0059f592 MOV EAX,EDX */
    {   /* 0059f594 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0059f596 SUB EAX,EDI */
        uint32_t a_ = c->r[0], b_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x59f598u; recomp_jump(c, 0x59f5b4u); return; }  /* 0059f598 JE 0x59f5b4 */
    c->eip = 0x59f598u; recomp_jump(c, 0x59f59au); return;
}
__attribute__((noinline)) void fn_0059f59a(X86 *RECOMP_CTX c) {
    {   /* 0059f59a DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x59f59bu; recomp_jump(c, 0x59f5aau); return; }  /* 0059f59b JE 0x59f5aa */
    c->eip = 0x59f59bu; recomp_jump(c, 0x59f59du); return;
}
__attribute__((noinline)) void fn_0059f59d(X86 *RECOMP_CTX c) {
    {   /* 0059f59d DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x59f59eu; recomp_jump(c, 0x59f5c1u); return; }  /* 0059f59e JNE 0x59f5c1 */
    c->eip = 0x59f59eu; recomp_jump(c, 0x59f5a0u); return;
}
__attribute__((noinline)) void fn_0059f5a0(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[4] + 0x30u);  /* 0059f5a0 LEA EBX,dword ptr [ESP + 0x30] */
    c->r[7] = c->r[1];  /* 0059f5a4 MOV EDI,ECX */
    c->r[5] = c->r[1];  /* 0059f5a6 MOV EBP,ECX */
    c->eip = 0x59f5a8u; recomp_jump(c, 0x59f5c1u); return;  /* 0059f5a8 JMP 0x59f5c1 */
}
bool unit_0059c7c9(X86* c, uint32_t va) {
    switch (va) {
    case 0x59c7c9: fn_0059c7c9(c); return true;
    case 0x59c7db: fn_0059c7db(c); return true;
    case 0x59c7e0: fn_0059c7e0(c); return true;
    case 0x59c7f2: fn_0059c7f2(c); return true;
    case 0x59c7f7: fn_0059c7f7(c); return true;
    case 0x59c809: fn_0059c809(c); return true;
    case 0x59c80e: fn_0059c80e(c); return true;
    case 0x59c820: fn_0059c820(c); return true;
    case 0x59c825: fn_0059c825(c); return true;
    case 0x59c829: fn_0059c829(c); return true;
    case 0x59c835: fn_0059c835(c); return true;
    case 0x59c83a: fn_0059c83a(c); return true;
    case 0x59c83f: fn_0059c83f(c); return true;
    case 0x59c853: fn_0059c853(c); return true;
    case 0x59c862: fn_0059c862(c); return true;
    case 0x59c876: fn_0059c876(c); return true;
    case 0x59c887: fn_0059c887(c); return true;
    case 0x59c88f: fn_0059c88f(c); return true;
    case 0x59c898: fn_0059c898(c); return true;
    case 0x59c8a1: fn_0059c8a1(c); return true;
    case 0x59c8bd: fn_0059c8bd(c); return true;
    case 0x59c8c3: fn_0059c8c3(c); return true;
    case 0x59c8d5: fn_0059c8d5(c); return true;
    case 0x59c8dc: fn_0059c8dc(c); return true;
    case 0x59c8eb: fn_0059c8eb(c); return true;
    case 0x59c8f3: fn_0059c8f3(c); return true;
    case 0x59c8fa: fn_0059c8fa(c); return true;
    case 0x59c8ff: fn_0059c8ff(c); return true;
    case 0x59c909: fn_0059c909(c); return true;
    case 0x59c915: fn_0059c915(c); return true;
    case 0x59c916: fn_0059c916(c); return true;
    case 0x59c93c: fn_0059c93c(c); return true;
    case 0x59c95f: fn_0059c95f(c); return true;
    case 0x59c96c: fn_0059c96c(c); return true;
    case 0x59c97b: fn_0059c97b(c); return true;
    case 0x59c98a: fn_0059c98a(c); return true;
    case 0x59c99a: fn_0059c99a(c); return true;
    case 0x59c9a7: fn_0059c9a7(c); return true;
    case 0x59c9b6: fn_0059c9b6(c); return true;
    case 0x59c9c5: fn_0059c9c5(c); return true;
    case 0x59c9d5: fn_0059c9d5(c); return true;
    case 0x59c9e2: fn_0059c9e2(c); return true;
    case 0x59c9f1: fn_0059c9f1(c); return true;
    case 0x59ca00: fn_0059ca00(c); return true;
    case 0x59ca10: fn_0059ca10(c); return true;
    case 0x59ca1d: fn_0059ca1d(c); return true;
    case 0x59ca2c: fn_0059ca2c(c); return true;
    case 0x59ca3b: fn_0059ca3b(c); return true;
    case 0x59ca4b: fn_0059ca4b(c); return true;
    case 0x59ca58: fn_0059ca58(c); return true;
    case 0x59ca67: fn_0059ca67(c); return true;
    case 0x59ca76: fn_0059ca76(c); return true;
    case 0x59ca86: fn_0059ca86(c); return true;
    case 0x59ca93: fn_0059ca93(c); return true;
    case 0x59caa2: fn_0059caa2(c); return true;
    case 0x59cab1: fn_0059cab1(c); return true;
    case 0x59cac1: fn_0059cac1(c); return true;
    case 0x59cace: fn_0059cace(c); return true;
    case 0x59cadd: fn_0059cadd(c); return true;
    case 0x59caec: fn_0059caec(c); return true;
    case 0x59cafc: fn_0059cafc(c); return true;
    case 0x59cb09: fn_0059cb09(c); return true;
    case 0x59cb18: fn_0059cb18(c); return true;
    case 0x59cb27: fn_0059cb27(c); return true;
    case 0x59cb37: fn_0059cb37(c); return true;
    case 0x59cb44: fn_0059cb44(c); return true;
    case 0x59cb53: fn_0059cb53(c); return true;
    case 0x59cb62: fn_0059cb62(c); return true;
    case 0x59cb72: fn_0059cb72(c); return true;
    case 0x59cb7f: fn_0059cb7f(c); return true;
    case 0x59cb8e: fn_0059cb8e(c); return true;
    case 0x59cb9b: fn_0059cb9b(c); return true;
    case 0x59cbac: fn_0059cbac(c); return true;
    case 0x59cbb9: fn_0059cbb9(c); return true;
    case 0x59cbc8: fn_0059cbc8(c); return true;
    case 0x59cbd5: fn_0059cbd5(c); return true;
    case 0x59cbe6: fn_0059cbe6(c); return true;
    case 0x59cbf3: fn_0059cbf3(c); return true;
    case 0x59cc02: fn_0059cc02(c); return true;
    case 0x59cc0f: fn_0059cc0f(c); return true;
    case 0x59cc20: fn_0059cc20(c); return true;
    case 0x59cc2d: fn_0059cc2d(c); return true;
    case 0x59cc3c: fn_0059cc3c(c); return true;
    case 0x59cc49: fn_0059cc49(c); return true;
    case 0x59cc5a: fn_0059cc5a(c); return true;
    case 0x59cc70: fn_0059cc70(c); return true;
    case 0x59cc88: fn_0059cc88(c); return true;
    case 0x59cc91: fn_0059cc91(c); return true;
    case 0x59cca0: fn_0059cca0(c); return true;
    case 0x59ccaf: fn_0059ccaf(c); return true;
    case 0x59ccb6: fn_0059ccb6(c); return true;
    case 0x59ccc1: fn_0059ccc1(c); return true;
    case 0x59ccca: fn_0059ccca(c); return true;
    case 0x59ccd7: fn_0059ccd7(c); return true;
    case 0x59cce9: fn_0059cce9(c); return true;
    case 0x59ccf8: fn_0059ccf8(c); return true;
    case 0x59cd01: fn_0059cd01(c); return true;
    case 0x59cd0e: fn_0059cd0e(c); return true;
    case 0x59cd1c: fn_0059cd1c(c); return true;
    case 0x59cd21: fn_0059cd21(c); return true;
    case 0x59cd27: fn_0059cd27(c); return true;
    case 0x59cd28: fn_0059cd28(c); return true;
    case 0x59cd30: fn_0059cd30(c); return true;
    case 0x59cd7e: fn_0059cd7e(c); return true;
    case 0x59cda2: fn_0059cda2(c); return true;
    case 0x59cdbb: fn_0059cdbb(c); return true;
    case 0x59cdc9: fn_0059cdc9(c); return true;
    case 0x59cdde: fn_0059cdde(c); return true;
    case 0x59cde6: fn_0059cde6(c); return true;
    case 0x59cdf4: fn_0059cdf4(c); return true;
    case 0x59cdf7: fn_0059cdf7(c); return true;
    case 0x59cdfb: fn_0059cdfb(c); return true;
    case 0x59ce04: fn_0059ce04(c); return true;
    case 0x59ce19: fn_0059ce19(c); return true;
    case 0x59ce26: fn_0059ce26(c); return true;
    case 0x59ce3d: fn_0059ce3d(c); return true;
    case 0x59ce54: fn_0059ce54(c); return true;
    case 0x59ce6b: fn_0059ce6b(c); return true;
    case 0x59ce6c: fn_0059ce6c(c); return true;
    case 0x59ce76: fn_0059ce76(c); return true;
    case 0x59ce7c: fn_0059ce7c(c); return true;
    case 0x59ce9e: fn_0059ce9e(c); return true;
    case 0x59ceb0: fn_0059ceb0(c); return true;
    case 0x59cecd: fn_0059cecd(c); return true;
    case 0x59cede: fn_0059cede(c); return true;
    case 0x59cee7: fn_0059cee7(c); return true;
    case 0x59cef4: fn_0059cef4(c); return true;
    case 0x59cefb: fn_0059cefb(c); return true;
    case 0x59cf01: fn_0059cf01(c); return true;
    case 0x59cf04: fn_0059cf04(c); return true;
    case 0x59cf26: fn_0059cf26(c); return true;
    case 0x59cf34: fn_0059cf34(c); return true;
    case 0x59cf4c: fn_0059cf4c(c); return true;
    case 0x59cf50: fn_0059cf50(c); return true;
    case 0x59cf5d: fn_0059cf5d(c); return true;
    case 0x59cf63: fn_0059cf63(c); return true;
    case 0x59cf79: fn_0059cf79(c); return true;
    case 0x59cf7d: fn_0059cf7d(c); return true;
    case 0x59cf86: fn_0059cf86(c); return true;
    case 0x59cf8d: fn_0059cf8d(c); return true;
    case 0x59cf94: fn_0059cf94(c); return true;
    case 0x59cf9b: fn_0059cf9b(c); return true;
    case 0x59cfaa: fn_0059cfaa(c); return true;
    case 0x59cfad: fn_0059cfad(c); return true;
    case 0x59cfb9: fn_0059cfb9(c); return true;
    case 0x59cfbc: fn_0059cfbc(c); return true;
    case 0x59cfc3: fn_0059cfc3(c); return true;
    case 0x59cfc9: fn_0059cfc9(c); return true;
    case 0x59cfcc: fn_0059cfcc(c); return true;
    case 0x59cfdb: fn_0059cfdb(c); return true;
    case 0x59cfe9: fn_0059cfe9(c); return true;
    case 0x59cff1: fn_0059cff1(c); return true;
    case 0x59cffe: fn_0059cffe(c); return true;
    case 0x59d008: fn_0059d008(c); return true;
    case 0x59d015: fn_0059d015(c); return true;
    case 0x59d02a: fn_0059d02a(c); return true;
    case 0x59d032: fn_0059d032(c); return true;
    case 0x59d03b: fn_0059d03b(c); return true;
    case 0x59d046: fn_0059d046(c); return true;
    case 0x59d05a: fn_0059d05a(c); return true;
    case 0x59d05e: fn_0059d05e(c); return true;
    case 0x59d06f: fn_0059d06f(c); return true;
    case 0x59d073: fn_0059d073(c); return true;
    case 0x59d085: fn_0059d085(c); return true;
    case 0x59d097: fn_0059d097(c); return true;
    case 0x59d0a9: fn_0059d0a9(c); return true;
    case 0x59d0bb: fn_0059d0bb(c); return true;
    case 0x59d0e7: fn_0059d0e7(c); return true;
    case 0x59d0e9: fn_0059d0e9(c); return true;
    case 0x59d0f0: fn_0059d0f0(c); return true;
    case 0x59d106: fn_0059d106(c); return true;
    case 0x59d11c: fn_0059d11c(c); return true;
    case 0x59d12b: fn_0059d12b(c); return true;
    case 0x59d133: fn_0059d133(c); return true;
    case 0x59d139: fn_0059d139(c); return true;
    case 0x59d14e: fn_0059d14e(c); return true;
    case 0x59d15c: fn_0059d15c(c); return true;
    case 0x59d160: fn_0059d160(c); return true;
    case 0x59d175: fn_0059d175(c); return true;
    case 0x59d179: fn_0059d179(c); return true;
    case 0x59d180: fn_0059d180(c); return true;
    case 0x59d184: fn_0059d184(c); return true;
    case 0x59d190: fn_0059d190(c); return true;
    case 0x59d19f: fn_0059d19f(c); return true;
    case 0x59d1a6: fn_0059d1a6(c); return true;
    case 0x59d1b4: fn_0059d1b4(c); return true;
    case 0x59d1bb: fn_0059d1bb(c); return true;
    case 0x59d1c6: fn_0059d1c6(c); return true;
    case 0x59d1ca: fn_0059d1ca(c); return true;
    case 0x59d1ce: fn_0059d1ce(c); return true;
    case 0x59d1d2: fn_0059d1d2(c); return true;
    case 0x59d1e5: fn_0059d1e5(c); return true;
    case 0x59d1ed: fn_0059d1ed(c); return true;
    case 0x59d1fa: fn_0059d1fa(c); return true;
    case 0x59d20d: fn_0059d20d(c); return true;
    case 0x59d21a: fn_0059d21a(c); return true;
    case 0x59d22b: fn_0059d22b(c); return true;
    case 0x59d238: fn_0059d238(c); return true;
    case 0x59d249: fn_0059d249(c); return true;
    case 0x59d256: fn_0059d256(c); return true;
    case 0x59d267: fn_0059d267(c); return true;
    case 0x59d274: fn_0059d274(c); return true;
    case 0x59d285: fn_0059d285(c); return true;
    case 0x59d292: fn_0059d292(c); return true;
    case 0x59d29b: fn_0059d29b(c); return true;
    case 0x59d2bb: fn_0059d2bb(c); return true;
    case 0x59d2cf: fn_0059d2cf(c); return true;
    case 0x59d2d6: fn_0059d2d6(c); return true;
    case 0x59d2f0: fn_0059d2f0(c); return true;
    case 0x59d2f8: fn_0059d2f8(c); return true;
    case 0x59d305: fn_0059d305(c); return true;
    case 0x59d325: fn_0059d325(c); return true;
    case 0x59d329: fn_0059d329(c); return true;
    case 0x59d347: fn_0059d347(c); return true;
    case 0x59d352: fn_0059d352(c); return true;
    case 0x59d366: fn_0059d366(c); return true;
    case 0x59d375: fn_0059d375(c); return true;
    case 0x59d379: fn_0059d379(c); return true;
    case 0x59d382: fn_0059d382(c); return true;
    case 0x59d386: fn_0059d386(c); return true;
    case 0x59d38a: fn_0059d38a(c); return true;
    case 0x59d390: fn_0059d390(c); return true;
    case 0x59d399: fn_0059d399(c); return true;
    case 0x59d39f: fn_0059d39f(c); return true;
    case 0x59d3a6: fn_0059d3a6(c); return true;
    case 0x59d3ac: fn_0059d3ac(c); return true;
    case 0x59d3af: fn_0059d3af(c); return true;
    case 0x59d3b5: fn_0059d3b5(c); return true;
    case 0x59d3b8: fn_0059d3b8(c); return true;
    case 0x59d3bc: fn_0059d3bc(c); return true;
    case 0x59d3c5: fn_0059d3c5(c); return true;
    case 0x59d3d0: fn_0059d3d0(c); return true;
    case 0x59d3f5: fn_0059d3f5(c); return true;
    case 0x59d3fe: fn_0059d3fe(c); return true;
    case 0x59d41a: fn_0059d41a(c); return true;
    case 0x59d423: fn_0059d423(c); return true;
    case 0x59d43b: fn_0059d43b(c); return true;
    case 0x59d449: fn_0059d449(c); return true;
    case 0x59d44e: fn_0059d44e(c); return true;
    case 0x59d466: fn_0059d466(c); return true;
    case 0x59d471: fn_0059d471(c); return true;
    case 0x59d489: fn_0059d489(c); return true;
    case 0x59d48a: fn_0059d48a(c); return true;
    case 0x59d48c: fn_0059d48c(c); return true;
    case 0x59d499: fn_0059d499(c); return true;
    case 0x59d4a0: fn_0059d4a0(c); return true;
    case 0x59d4a7: fn_0059d4a7(c); return true;
    case 0x59d4b4: fn_0059d4b4(c); return true;
    case 0x59d4c5: fn_0059d4c5(c); return true;
    case 0x59d4d2: fn_0059d4d2(c); return true;
    case 0x59d4e3: fn_0059d4e3(c); return true;
    case 0x59d4f0: fn_0059d4f0(c); return true;
    case 0x59d501: fn_0059d501(c); return true;
    case 0x59d50e: fn_0059d50e(c); return true;
    case 0x59d51f: fn_0059d51f(c); return true;
    case 0x59d52c: fn_0059d52c(c); return true;
    case 0x59d53d: fn_0059d53d(c); return true;
    case 0x59d54e: fn_0059d54e(c); return true;
    case 0x59d55b: fn_0059d55b(c); return true;
    case 0x59d56f: fn_0059d56f(c); return true;
    case 0x59d578: fn_0059d578(c); return true;
    case 0x59d598: fn_0059d598(c); return true;
    case 0x59d5ac: fn_0059d5ac(c); return true;
    case 0x59d5b3: fn_0059d5b3(c); return true;
    case 0x59d5cd: fn_0059d5cd(c); return true;
    case 0x59d5d5: fn_0059d5d5(c); return true;
    case 0x59d5e2: fn_0059d5e2(c); return true;
    case 0x59d5f6: fn_0059d5f6(c); return true;
    case 0x59d604: fn_0059d604(c); return true;
    case 0x59d612: fn_0059d612(c); return true;
    case 0x59d616: fn_0059d616(c); return true;
    case 0x59d618: fn_0059d618(c); return true;
    case 0x59d620: fn_0059d620(c); return true;
    case 0x59d62c: fn_0059d62c(c); return true;
    case 0x59d633: fn_0059d633(c); return true;
    case 0x59d649: fn_0059d649(c); return true;
    case 0x59d657: fn_0059d657(c); return true;
    case 0x59d670: fn_0059d670(c); return true;
    case 0x59d67b: fn_0059d67b(c); return true;
    case 0x59d682: fn_0059d682(c); return true;
    case 0x59d68a: fn_0059d68a(c); return true;
    case 0x59d695: fn_0059d695(c); return true;
    case 0x59d69f: fn_0059d69f(c); return true;
    case 0x59d6b0: fn_0059d6b0(c); return true;
    case 0x59d6b9: fn_0059d6b9(c); return true;
    case 0x59d6c6: fn_0059d6c6(c); return true;
    case 0x59d6d1: fn_0059d6d1(c); return true;
    case 0x59d6d8: fn_0059d6d8(c); return true;
    case 0x59d6e3: fn_0059d6e3(c); return true;
    case 0x59d6f8: fn_0059d6f8(c); return true;
    case 0x59d703: fn_0059d703(c); return true;
    case 0x59d717: fn_0059d717(c); return true;
    case 0x59d723: fn_0059d723(c); return true;
    case 0x59d72a: fn_0059d72a(c); return true;
    case 0x59d731: fn_0059d731(c); return true;
    case 0x59d738: fn_0059d738(c); return true;
    case 0x59d73f: fn_0059d73f(c); return true;
    case 0x59d749: fn_0059d749(c); return true;
    case 0x59d753: fn_0059d753(c); return true;
    case 0x59d75f: fn_0059d75f(c); return true;
    case 0x59d76e: fn_0059d76e(c); return true;
    case 0x59d77a: fn_0059d77a(c); return true;
    case 0x59d789: fn_0059d789(c); return true;
    case 0x59d79a: fn_0059d79a(c); return true;
    case 0x59d7ab: fn_0059d7ab(c); return true;
    case 0x59d7bc: fn_0059d7bc(c); return true;
    case 0x59d7cd: fn_0059d7cd(c); return true;
    case 0x59d7de: fn_0059d7de(c); return true;
    case 0x59d7ec: fn_0059d7ec(c); return true;
    case 0x59d7fa: fn_0059d7fa(c); return true;
    case 0x59d808: fn_0059d808(c); return true;
    case 0x59d816: fn_0059d816(c); return true;
    case 0x59d824: fn_0059d824(c); return true;
    case 0x59d829: fn_0059d829(c); return true;
    case 0x59d839: fn_0059d839(c); return true;
    case 0x59d843: fn_0059d843(c); return true;
    case 0x59d850: fn_0059d850(c); return true;
    case 0x59d862: fn_0059d862(c); return true;
    case 0x59d871: fn_0059d871(c); return true;
    case 0x59d87a: fn_0059d87a(c); return true;
    case 0x59d881: fn_0059d881(c); return true;
    case 0x59d888: fn_0059d888(c); return true;
    case 0x59d890: fn_0059d890(c); return true;
    case 0x59d8a0: fn_0059d8a0(c); return true;
    case 0x59d8ab: fn_0059d8ab(c); return true;
    case 0x59d8b6: fn_0059d8b6(c); return true;
    case 0x59d8be: fn_0059d8be(c); return true;
    case 0x59d8c8: fn_0059d8c8(c); return true;
    case 0x59d8d3: fn_0059d8d3(c); return true;
    case 0x59d8dd: fn_0059d8dd(c); return true;
    case 0x59d8f9: fn_0059d8f9(c); return true;
    case 0x59d8fe: fn_0059d8fe(c); return true;
    case 0x59d920: fn_0059d920(c); return true;
    case 0x59d927: fn_0059d927(c); return true;
    case 0x59d92b: fn_0059d92b(c); return true;
    case 0x59d932: fn_0059d932(c); return true;
    case 0x59d937: fn_0059d937(c); return true;
    case 0x59d941: fn_0059d941(c); return true;
    case 0x59d945: fn_0059d945(c); return true;
    case 0x59d94b: fn_0059d94b(c); return true;
    case 0x59d950: fn_0059d950(c); return true;
    case 0x59d95a: fn_0059d95a(c); return true;
    case 0x59d966: fn_0059d966(c); return true;
    case 0x59d968: fn_0059d968(c); return true;
    case 0x59d988: fn_0059d988(c); return true;
    case 0x59d99b: fn_0059d99b(c); return true;
    case 0x59d99f: fn_0059d99f(c); return true;
    case 0x59d9be: fn_0059d9be(c); return true;
    case 0x59d9c2: fn_0059d9c2(c); return true;
    case 0x59d9c6: fn_0059d9c6(c); return true;
    case 0x59d9cc: fn_0059d9cc(c); return true;
    case 0x59d9d5: fn_0059d9d5(c); return true;
    case 0x59d9ec: fn_0059d9ec(c); return true;
    case 0x59d9ef: fn_0059d9ef(c); return true;
    case 0x59d9f3: fn_0059d9f3(c); return true;
    case 0x59d9fb: fn_0059d9fb(c); return true;
    case 0x59da07: fn_0059da07(c); return true;
    case 0x59da0c: fn_0059da0c(c); return true;
    case 0x59da0f: fn_0059da0f(c); return true;
    case 0x59da10: fn_0059da10(c); return true;
    case 0x59da20: fn_0059da20(c); return true;
    case 0x59da2d: fn_0059da2d(c); return true;
    case 0x59da3a: fn_0059da3a(c); return true;
    case 0x59da46: fn_0059da46(c); return true;
    case 0x59da50: fn_0059da50(c); return true;
    case 0x59da55: fn_0059da55(c); return true;
    case 0x59da63: fn_0059da63(c); return true;
    case 0x59da6d: fn_0059da6d(c); return true;
    case 0x59da71: fn_0059da71(c); return true;
    case 0x59da7c: fn_0059da7c(c); return true;
    case 0x59da87: fn_0059da87(c); return true;
    case 0x59da8c: fn_0059da8c(c); return true;
    case 0x59da95: fn_0059da95(c); return true;
    case 0x59da99: fn_0059da99(c); return true;
    case 0x59daae: fn_0059daae(c); return true;
    case 0x59dab6: fn_0059dab6(c); return true;
    case 0x59dabc: fn_0059dabc(c); return true;
    case 0x59dac2: fn_0059dac2(c); return true;
    case 0x59dac9: fn_0059dac9(c); return true;
    case 0x59dacd: fn_0059dacd(c); return true;
    case 0x59dad8: fn_0059dad8(c); return true;
    case 0x59dadc: fn_0059dadc(c); return true;
    case 0x59dae7: fn_0059dae7(c); return true;
    case 0x59daf1: fn_0059daf1(c); return true;
    case 0x59dafc: fn_0059dafc(c); return true;
    case 0x59db03: fn_0059db03(c); return true;
    case 0x59db11: fn_0059db11(c); return true;
    case 0x59db15: fn_0059db15(c); return true;
    case 0x59db2a: fn_0059db2a(c); return true;
    case 0x59db32: fn_0059db32(c); return true;
    case 0x59db4a: fn_0059db4a(c); return true;
    case 0x59db52: fn_0059db52(c); return true;
    case 0x59db60: fn_0059db60(c); return true;
    case 0x59db72: fn_0059db72(c); return true;
    case 0x59db7c: fn_0059db7c(c); return true;
    case 0x59db85: fn_0059db85(c); return true;
    case 0x59db8f: fn_0059db8f(c); return true;
    case 0x59db98: fn_0059db98(c); return true;
    case 0x59dba2: fn_0059dba2(c); return true;
    case 0x59dbab: fn_0059dbab(c); return true;
    case 0x59dbb5: fn_0059dbb5(c); return true;
    case 0x59dbba: fn_0059dbba(c); return true;
    case 0x59dbda: fn_0059dbda(c); return true;
    case 0x59dbe3: fn_0059dbe3(c); return true;
    case 0x59dbf5: fn_0059dbf5(c); return true;
    case 0x59dbfb: fn_0059dbfb(c); return true;
    case 0x59dc0a: fn_0059dc0a(c); return true;
    case 0x59dc0d: fn_0059dc0d(c); return true;
    case 0x59dc20: fn_0059dc20(c); return true;
    case 0x59dc33: fn_0059dc33(c); return true;
    case 0x59dc48: fn_0059dc48(c); return true;
    case 0x59dc4d: fn_0059dc4d(c); return true;
    case 0x59dc5a: fn_0059dc5a(c); return true;
    case 0x59dc64: fn_0059dc64(c); return true;
    case 0x59dc6d: fn_0059dc6d(c); return true;
    case 0x59dc76: fn_0059dc76(c); return true;
    case 0x59dc7e: fn_0059dc7e(c); return true;
    case 0x59dc8b: fn_0059dc8b(c); return true;
    case 0x59dc97: fn_0059dc97(c); return true;
    case 0x59dca5: fn_0059dca5(c); return true;
    case 0x59dcaa: fn_0059dcaa(c); return true;
    case 0x59dcb8: fn_0059dcb8(c); return true;
    case 0x59dcc2: fn_0059dcc2(c); return true;
    case 0x59dccd: fn_0059dccd(c); return true;
    case 0x59dcd4: fn_0059dcd4(c); return true;
    case 0x59dcd9: fn_0059dcd9(c); return true;
    case 0x59dcde: fn_0059dcde(c); return true;
    case 0x59dce6: fn_0059dce6(c); return true;
    case 0x59dceb: fn_0059dceb(c); return true;
    case 0x59dced: fn_0059dced(c); return true;
    case 0x59dcf8: fn_0059dcf8(c); return true;
    case 0x59dd05: fn_0059dd05(c); return true;
    case 0x59dd0e: fn_0059dd0e(c); return true;
    case 0x59dd16: fn_0059dd16(c); return true;
    case 0x59dd18: fn_0059dd18(c); return true;
    case 0x59dd20: fn_0059dd20(c); return true;
    case 0x59dd2a: fn_0059dd2a(c); return true;
    case 0x59dd31: fn_0059dd31(c); return true;
    case 0x59dd37: fn_0059dd37(c); return true;
    case 0x59dd44: fn_0059dd44(c); return true;
    case 0x59dd49: fn_0059dd49(c); return true;
    case 0x59dd4e: fn_0059dd4e(c); return true;
    case 0x59dd65: fn_0059dd65(c); return true;
    case 0x59dd6a: fn_0059dd6a(c); return true;
    case 0x59dd6f: fn_0059dd6f(c); return true;
    case 0x59dd79: fn_0059dd79(c); return true;
    case 0x59dd7f: fn_0059dd7f(c); return true;
    case 0x59dd8b: fn_0059dd8b(c); return true;
    case 0x59dd95: fn_0059dd95(c); return true;
    case 0x59dda1: fn_0059dda1(c); return true;
    case 0x59ddb1: fn_0059ddb1(c); return true;
    case 0x59ddb6: fn_0059ddb6(c); return true;
    case 0x59ddc4: fn_0059ddc4(c); return true;
    case 0x59ddce: fn_0059ddce(c); return true;
    case 0x59ddf4: fn_0059ddf4(c); return true;
    case 0x59de05: fn_0059de05(c); return true;
    case 0x59de12: fn_0059de12(c); return true;
    case 0x59de1a: fn_0059de1a(c); return true;
    case 0x59de1e: fn_0059de1e(c); return true;
    case 0x59de33: fn_0059de33(c); return true;
    case 0x59de40: fn_0059de40(c); return true;
    case 0x59de4b: fn_0059de4b(c); return true;
    case 0x59de50: fn_0059de50(c); return true;
    case 0x59de59: fn_0059de59(c); return true;
    case 0x59de5d: fn_0059de5d(c); return true;
    case 0x59de72: fn_0059de72(c); return true;
    case 0x59de7f: fn_0059de7f(c); return true;
    case 0x59de8a: fn_0059de8a(c); return true;
    case 0x59de8e: fn_0059de8e(c); return true;
    case 0x59dea2: fn_0059dea2(c); return true;
    case 0x59deaf: fn_0059deaf(c); return true;
    case 0x59ded2: fn_0059ded2(c); return true;
    case 0x59ded6: fn_0059ded6(c); return true;
    case 0x59deea: fn_0059deea(c); return true;
    case 0x59def7: fn_0059def7(c); return true;
    case 0x59df04: fn_0059df04(c); return true;
    case 0x59df0b: fn_0059df0b(c); return true;
    case 0x59df14: fn_0059df14(c); return true;
    case 0x59df1d: fn_0059df1d(c); return true;
    case 0x59df26: fn_0059df26(c); return true;
    case 0x59df3b: fn_0059df3b(c); return true;
    case 0x59df4b: fn_0059df4b(c); return true;
    case 0x59df58: fn_0059df58(c); return true;
    case 0x59df65: fn_0059df65(c); return true;
    case 0x59df6c: fn_0059df6c(c); return true;
    case 0x59df74: fn_0059df74(c); return true;
    case 0x59df7d: fn_0059df7d(c); return true;
    case 0x59df8d: fn_0059df8d(c); return true;
    case 0x59df96: fn_0059df96(c); return true;
    case 0x59dfa7: fn_0059dfa7(c); return true;
    case 0x59dfb0: fn_0059dfb0(c); return true;
    case 0x59dfb7: fn_0059dfb7(c); return true;
    case 0x59dfbc: fn_0059dfbc(c); return true;
    case 0x59dfc5: fn_0059dfc5(c); return true;
    case 0x59dfcf: fn_0059dfcf(c); return true;
    case 0x59dfd8: fn_0059dfd8(c); return true;
    case 0x59dfed: fn_0059dfed(c); return true;
    case 0x59dffa: fn_0059dffa(c); return true;
    case 0x59e003: fn_0059e003(c); return true;
    case 0x59e00b: fn_0059e00b(c); return true;
    case 0x59e014: fn_0059e014(c); return true;
    case 0x59e028: fn_0059e028(c); return true;
    case 0x59e02f: fn_0059e02f(c); return true;
    case 0x59e036: fn_0059e036(c); return true;
    case 0x59e045: fn_0059e045(c); return true;
    case 0x59e04f: fn_0059e04f(c); return true;
    case 0x59e060: fn_0059e060(c); return true;
    case 0x59e064: fn_0059e064(c); return true;
    case 0x59e06d: fn_0059e06d(c); return true;
    case 0x59e078: fn_0059e078(c); return true;
    case 0x59e07d: fn_0059e07d(c); return true;
    case 0x59e092: fn_0059e092(c); return true;
    case 0x59e09f: fn_0059e09f(c); return true;
    case 0x59e0ab: fn_0059e0ab(c); return true;
    case 0x59e0ba: fn_0059e0ba(c); return true;
    case 0x59e0be: fn_0059e0be(c); return true;
    case 0x59e0c0: fn_0059e0c0(c); return true;
    case 0x59e0e0: fn_0059e0e0(c); return true;
    case 0x59e0e6: fn_0059e0e6(c); return true;
    case 0x59e0ed: fn_0059e0ed(c); return true;
    case 0x59e0f1: fn_0059e0f1(c); return true;
    case 0x59e0f8: fn_0059e0f8(c); return true;
    case 0x59e0fc: fn_0059e0fc(c); return true;
    case 0x59e110: fn_0059e110(c); return true;
    case 0x59e124: fn_0059e124(c); return true;
    case 0x59e12e: fn_0059e12e(c); return true;
    case 0x59e139: fn_0059e139(c); return true;
    case 0x59e13f: fn_0059e13f(c); return true;
    case 0x59e145: fn_0059e145(c); return true;
    case 0x59e14c: fn_0059e14c(c); return true;
    case 0x59e157: fn_0059e157(c); return true;
    case 0x59e159: fn_0059e159(c); return true;
    case 0x59e15e: fn_0059e15e(c); return true;
    case 0x59e173: fn_0059e173(c); return true;
    case 0x59e178: fn_0059e178(c); return true;
    case 0x59e18b: fn_0059e18b(c); return true;
    case 0x59e19a: fn_0059e19a(c); return true;
    case 0x59e1a8: fn_0059e1a8(c); return true;
    case 0x59e1b3: fn_0059e1b3(c); return true;
    case 0x59e1b8: fn_0059e1b8(c); return true;
    case 0x59e1cd: fn_0059e1cd(c); return true;
    case 0x59e1da: fn_0059e1da(c); return true;
    case 0x59e1e6: fn_0059e1e6(c); return true;
    case 0x59e1f5: fn_0059e1f5(c); return true;
    case 0x59e1f9: fn_0059e1f9(c); return true;
    case 0x59e1fb: fn_0059e1fb(c); return true;
    case 0x59e21b: fn_0059e21b(c); return true;
    case 0x59e227: fn_0059e227(c); return true;
    case 0x59e237: fn_0059e237(c); return true;
    case 0x59e243: fn_0059e243(c); return true;
    case 0x59e24e: fn_0059e24e(c); return true;
    case 0x59e25f: fn_0059e25f(c); return true;
    case 0x59e26a: fn_0059e26a(c); return true;
    case 0x59e281: fn_0059e281(c); return true;
    case 0x59e28f: fn_0059e28f(c); return true;
    case 0x59e294: fn_0059e294(c); return true;
    case 0x59e2aa: fn_0059e2aa(c); return true;
    case 0x59e2b0: fn_0059e2b0(c); return true;
    case 0x59e2b6: fn_0059e2b6(c); return true;
    case 0x59e2bd: fn_0059e2bd(c); return true;
    case 0x59e2c1: fn_0059e2c1(c); return true;
    case 0x59e2cc: fn_0059e2cc(c); return true;
    case 0x59e2d0: fn_0059e2d0(c); return true;
    case 0x59e2e5: fn_0059e2e5(c); return true;
    case 0x59e2f2: fn_0059e2f2(c); return true;
    case 0x59e305: fn_0059e305(c); return true;
    case 0x59e32b: fn_0059e32b(c); return true;
    case 0x59e335: fn_0059e335(c); return true;
    case 0x59e340: fn_0059e340(c); return true;
    case 0x59e344: fn_0059e344(c); return true;
    case 0x59e351: fn_0059e351(c); return true;
    case 0x59e35f: fn_0059e35f(c); return true;
    case 0x59e36a: fn_0059e36a(c); return true;
    case 0x59e381: fn_0059e381(c); return true;
    case 0x59e38b: fn_0059e38b(c); return true;
    case 0x59e398: fn_0059e398(c); return true;
    case 0x59e39d: fn_0059e39d(c); return true;
    case 0x59e3a4: fn_0059e3a4(c); return true;
    case 0x59e3a7: fn_0059e3a7(c); return true;
    case 0x59e3a8: fn_0059e3a8(c); return true;
    case 0x59e3b1: fn_0059e3b1(c); return true;
    case 0x59e3b8: fn_0059e3b8(c); return true;
    case 0x59e3bd: fn_0059e3bd(c); return true;
    case 0x59e3c2: fn_0059e3c2(c); return true;
    case 0x59e3c6: fn_0059e3c6(c); return true;
    case 0x59e3db: fn_0059e3db(c); return true;
    case 0x59e3e5: fn_0059e3e5(c); return true;
    case 0x59e410: fn_0059e410(c); return true;
    case 0x59e41a: fn_0059e41a(c); return true;
    case 0x59e425: fn_0059e425(c); return true;
    case 0x59e42e: fn_0059e42e(c); return true;
    case 0x59e43d: fn_0059e43d(c); return true;
    case 0x59e442: fn_0059e442(c); return true;
    case 0x59e44b: fn_0059e44b(c); return true;
    case 0x59e458: fn_0059e458(c); return true;
    case 0x59e45e: fn_0059e45e(c); return true;
    case 0x59e461: fn_0059e461(c); return true;
    case 0x59e466: fn_0059e466(c); return true;
    case 0x59e46b: fn_0059e46b(c); return true;
    case 0x59e47c: fn_0059e47c(c); return true;
    case 0x59e481: fn_0059e481(c); return true;
    case 0x59e486: fn_0059e486(c); return true;
    case 0x59e48b: fn_0059e48b(c); return true;
    case 0x59e49c: fn_0059e49c(c); return true;
    case 0x59e4a1: fn_0059e4a1(c); return true;
    case 0x59e4a6: fn_0059e4a6(c); return true;
    case 0x59e4ab: fn_0059e4ab(c); return true;
    case 0x59e4b0: fn_0059e4b0(c); return true;
    case 0x59e4b5: fn_0059e4b5(c); return true;
    case 0x59e4c0: fn_0059e4c0(c); return true;
    case 0x59e4d0: fn_0059e4d0(c); return true;
    case 0x59e4da: fn_0059e4da(c); return true;
    case 0x59e4e4: fn_0059e4e4(c); return true;
    case 0x59e4ed: fn_0059e4ed(c); return true;
    case 0x59e4ff: fn_0059e4ff(c); return true;
    case 0x59e516: fn_0059e516(c); return true;
    case 0x59e52b: fn_0059e52b(c); return true;
    case 0x59e545: fn_0059e545(c); return true;
    case 0x59e54e: fn_0059e54e(c); return true;
    case 0x59e567: fn_0059e567(c); return true;
    case 0x59e576: fn_0059e576(c); return true;
    case 0x59e57b: fn_0059e57b(c); return true;
    case 0x59e582: fn_0059e582(c); return true;
    case 0x59e58b: fn_0059e58b(c); return true;
    case 0x59e594: fn_0059e594(c); return true;
    case 0x59e5a7: fn_0059e5a7(c); return true;
    case 0x59e5b1: fn_0059e5b1(c); return true;
    case 0x59e5b4: fn_0059e5b4(c); return true;
    case 0x59e5c0: fn_0059e5c0(c); return true;
    case 0x59e5c8: fn_0059e5c8(c); return true;
    case 0x59e5f0: fn_0059e5f0(c); return true;
    case 0x59e600: fn_0059e600(c); return true;
    case 0x59e610: fn_0059e610(c); return true;
    case 0x59e619: fn_0059e619(c); return true;
    case 0x59e620: fn_0059e620(c); return true;
    case 0x59e630: fn_0059e630(c); return true;
    case 0x59e639: fn_0059e639(c); return true;
    case 0x59e640: fn_0059e640(c); return true;
    case 0x59e644: fn_0059e644(c); return true;
    case 0x59e64b: fn_0059e64b(c); return true;
    case 0x59e652: fn_0059e652(c); return true;
    case 0x59e66b: fn_0059e66b(c); return true;
    case 0x59e675: fn_0059e675(c); return true;
    case 0x59e680: fn_0059e680(c); return true;
    case 0x59e68a: fn_0059e68a(c); return true;
    case 0x59e69a: fn_0059e69a(c); return true;
    case 0x59e69f: fn_0059e69f(c); return true;
    case 0x59e6a7: fn_0059e6a7(c); return true;
    case 0x59e6b2: fn_0059e6b2(c); return true;
    case 0x59e6c2: fn_0059e6c2(c); return true;
    case 0x59e6cb: fn_0059e6cb(c); return true;
    case 0x59e6db: fn_0059e6db(c); return true;
    case 0x59e6e2: fn_0059e6e2(c); return true;
    case 0x59e6e7: fn_0059e6e7(c); return true;
    case 0x59e6f0: fn_0059e6f0(c); return true;
    case 0x59e6f8: fn_0059e6f8(c); return true;
    case 0x59e6ff: fn_0059e6ff(c); return true;
    case 0x59e705: fn_0059e705(c); return true;
    case 0x59e708: fn_0059e708(c); return true;
    case 0x59e710: fn_0059e710(c); return true;
    case 0x59e727: fn_0059e727(c); return true;
    case 0x59e728: fn_0059e728(c); return true;
    case 0x59e73c: fn_0059e73c(c); return true;
    case 0x59e74b: fn_0059e74b(c); return true;
    case 0x59e757: fn_0059e757(c); return true;
    case 0x59e75c: fn_0059e75c(c); return true;
    case 0x59e764: fn_0059e764(c); return true;
    case 0x59e76c: fn_0059e76c(c); return true;
    case 0x59e770: fn_0059e770(c); return true;
    case 0x59e777: fn_0059e777(c); return true;
    case 0x59e77d: fn_0059e77d(c); return true;
    case 0x59e782: fn_0059e782(c); return true;
    case 0x59e784: fn_0059e784(c); return true;
    case 0x59e788: fn_0059e788(c); return true;
    case 0x59e789: fn_0059e789(c); return true;
    case 0x59e79b: fn_0059e79b(c); return true;
    case 0x59e7a0: fn_0059e7a0(c); return true;
    case 0x59e7aa: fn_0059e7aa(c); return true;
    case 0x59e7b6: fn_0059e7b6(c); return true;
    case 0x59e7bc: fn_0059e7bc(c); return true;
    case 0x59e7c0: fn_0059e7c0(c); return true;
    case 0x59e7ce: fn_0059e7ce(c); return true;
    case 0x59e7de: fn_0059e7de(c); return true;
    case 0x59e7e2: fn_0059e7e2(c); return true;
    case 0x59e7e9: fn_0059e7e9(c); return true;
    case 0x59e7f3: fn_0059e7f3(c); return true;
    case 0x59e7fc: fn_0059e7fc(c); return true;
    case 0x59e803: fn_0059e803(c); return true;
    case 0x59e809: fn_0059e809(c); return true;
    case 0x59e810: fn_0059e810(c); return true;
    case 0x59e821: fn_0059e821(c); return true;
    case 0x59e82a: fn_0059e82a(c); return true;
    case 0x59e830: fn_0059e830(c); return true;
    case 0x59e83c: fn_0059e83c(c); return true;
    case 0x59e841: fn_0059e841(c); return true;
    case 0x59e848: fn_0059e848(c); return true;
    case 0x59e84f: fn_0059e84f(c); return true;
    case 0x59e858: fn_0059e858(c); return true;
    case 0x59e86a: fn_0059e86a(c); return true;
    case 0x59e87f: fn_0059e87f(c); return true;
    case 0x59e88a: fn_0059e88a(c); return true;
    case 0x59e88f: fn_0059e88f(c); return true;
    case 0x59e897: fn_0059e897(c); return true;
    case 0x59e8ad: fn_0059e8ad(c); return true;
    case 0x59e8b9: fn_0059e8b9(c); return true;
    case 0x59e8c7: fn_0059e8c7(c); return true;
    case 0x59e8d3: fn_0059e8d3(c); return true;
    case 0x59e8db: fn_0059e8db(c); return true;
    case 0x59e8ef: fn_0059e8ef(c); return true;
    case 0x59e8f6: fn_0059e8f6(c); return true;
    case 0x59e8ff: fn_0059e8ff(c); return true;
    case 0x59e909: fn_0059e909(c); return true;
    case 0x59e90e: fn_0059e90e(c); return true;
    case 0x59e916: fn_0059e916(c); return true;
    case 0x59e92c: fn_0059e92c(c); return true;
    case 0x59e938: fn_0059e938(c); return true;
    case 0x59e950: fn_0059e950(c); return true;
    case 0x59e957: fn_0059e957(c); return true;
    case 0x59e95e: fn_0059e95e(c); return true;
    case 0x59e985: fn_0059e985(c); return true;
    case 0x59e98f: fn_0059e98f(c); return true;
    case 0x59e990: fn_0059e990(c); return true;
    case 0x59e9a1: fn_0059e9a1(c); return true;
    case 0x59e9ab: fn_0059e9ab(c); return true;
    case 0x59e9b0: fn_0059e9b0(c); return true;
    case 0x59e9b8: fn_0059e9b8(c); return true;
    case 0x59e9c7: fn_0059e9c7(c); return true;
    case 0x59e9ce: fn_0059e9ce(c); return true;
    case 0x59e9d5: fn_0059e9d5(c); return true;
    case 0x59e9df: fn_0059e9df(c); return true;
    case 0x59e9f0: fn_0059e9f0(c); return true;
    case 0x59e9f7: fn_0059e9f7(c); return true;
    case 0x59e9fc: fn_0059e9fc(c); return true;
    case 0x59ea06: fn_0059ea06(c); return true;
    case 0x59ea0a: fn_0059ea0a(c); return true;
    case 0x59ea0c: fn_0059ea0c(c); return true;
    case 0x59ea10: fn_0059ea10(c); return true;
    case 0x59ea3c: fn_0059ea3c(c); return true;
    case 0x59ea60: fn_0059ea60(c); return true;
    case 0x59ea67: fn_0059ea67(c); return true;
    case 0x59ea73: fn_0059ea73(c); return true;
    case 0x59ea7f: fn_0059ea7f(c); return true;
    case 0x59ea8c: fn_0059ea8c(c); return true;
    case 0x59ea98: fn_0059ea98(c); return true;
    case 0x59eaa4: fn_0059eaa4(c); return true;
    case 0x59eab1: fn_0059eab1(c); return true;
    case 0x59eaba: fn_0059eaba(c); return true;
    case 0x59eac3: fn_0059eac3(c); return true;
    case 0x59eacd: fn_0059eacd(c); return true;
    case 0x59ead6: fn_0059ead6(c); return true;
    case 0x59eadf: fn_0059eadf(c); return true;
    case 0x59eae9: fn_0059eae9(c); return true;
    case 0x59eaf2: fn_0059eaf2(c); return true;
    case 0x59eafb: fn_0059eafb(c); return true;
    case 0x59eb05: fn_0059eb05(c); return true;
    case 0x59eb0e: fn_0059eb0e(c); return true;
    case 0x59eb17: fn_0059eb17(c); return true;
    case 0x59eb21: fn_0059eb21(c); return true;
    case 0x59eb2a: fn_0059eb2a(c); return true;
    case 0x59eb31: fn_0059eb31(c); return true;
    case 0x59eb32: fn_0059eb32(c); return true;
    case 0x59eb3b: fn_0059eb3b(c); return true;
    case 0x59eb4d: fn_0059eb4d(c); return true;
    case 0x59eb53: fn_0059eb53(c); return true;
    case 0x59ebc0: fn_0059ebc0(c); return true;
    case 0x59ec04: fn_0059ec04(c); return true;
    case 0x59ec15: fn_0059ec15(c); return true;
    case 0x59ec1f: fn_0059ec1f(c); return true;
    case 0x59ec2a: fn_0059ec2a(c); return true;
    case 0x59ec42: fn_0059ec42(c); return true;
    case 0x59ec4e: fn_0059ec4e(c); return true;
    case 0x59ec5e: fn_0059ec5e(c); return true;
    case 0x59ec67: fn_0059ec67(c); return true;
    case 0x59ec73: fn_0059ec73(c); return true;
    case 0x59ec7e: fn_0059ec7e(c); return true;
    case 0x59ec89: fn_0059ec89(c); return true;
    case 0x59ec95: fn_0059ec95(c); return true;
    case 0x59ec9a: fn_0059ec9a(c); return true;
    case 0x59ecc3: fn_0059ecc3(c); return true;
    case 0x59ecd7: fn_0059ecd7(c); return true;
    case 0x59ece8: fn_0059ece8(c); return true;
    case 0x59ecfd: fn_0059ecfd(c); return true;
    case 0x59ed0e: fn_0059ed0e(c); return true;
    case 0x59ed1a: fn_0059ed1a(c); return true;
    case 0x59ed32: fn_0059ed32(c); return true;
    case 0x59ed38: fn_0059ed38(c); return true;
    case 0x59ed48: fn_0059ed48(c); return true;
    case 0x59ed4e: fn_0059ed4e(c); return true;
    case 0x59ed5e: fn_0059ed5e(c); return true;
    case 0x59ed64: fn_0059ed64(c); return true;
    case 0x59ed80: fn_0059ed80(c); return true;
    case 0x59ed90: fn_0059ed90(c); return true;
    case 0x59eda8: fn_0059eda8(c); return true;
    case 0x59edad: fn_0059edad(c); return true;
    case 0x59edb3: fn_0059edb3(c); return true;
    case 0x59edbb: fn_0059edbb(c); return true;
    case 0x59edd0: fn_0059edd0(c); return true;
    case 0x59eddc: fn_0059eddc(c); return true;
    case 0x59ede1: fn_0059ede1(c); return true;
    case 0x59edee: fn_0059edee(c); return true;
    case 0x59edf2: fn_0059edf2(c); return true;
    case 0x59ee07: fn_0059ee07(c); return true;
    case 0x59ee1c: fn_0059ee1c(c); return true;
    case 0x59ee2e: fn_0059ee2e(c); return true;
    case 0x59ee39: fn_0059ee39(c); return true;
    case 0x59ee3e: fn_0059ee3e(c); return true;
    case 0x59ee41: fn_0059ee41(c); return true;
    case 0x59ee5b: fn_0059ee5b(c); return true;
    case 0x59ee70: fn_0059ee70(c); return true;
    case 0x59ee92: fn_0059ee92(c); return true;
    case 0x59ee99: fn_0059ee99(c); return true;
    case 0x59eea1: fn_0059eea1(c); return true;
    case 0x59eead: fn_0059eead(c); return true;
    case 0x59eeb7: fn_0059eeb7(c); return true;
    case 0x59eec8: fn_0059eec8(c); return true;
    case 0x59eed1: fn_0059eed1(c); return true;
    case 0x59eedb: fn_0059eedb(c); return true;
    case 0x59eee2: fn_0059eee2(c); return true;
    case 0x59eeed: fn_0059eeed(c); return true;
    case 0x59ef02: fn_0059ef02(c); return true;
    case 0x59ef0d: fn_0059ef0d(c); return true;
    case 0x59ef21: fn_0059ef21(c); return true;
    case 0x59ef2d: fn_0059ef2d(c); return true;
    case 0x59ef37: fn_0059ef37(c); return true;
    case 0x59ef4f: fn_0059ef4f(c); return true;
    case 0x59ef5b: fn_0059ef5b(c); return true;
    case 0x59ef6a: fn_0059ef6a(c); return true;
    case 0x59ef76: fn_0059ef76(c); return true;
    case 0x59ef85: fn_0059ef85(c); return true;
    case 0x59ef96: fn_0059ef96(c); return true;
    case 0x59efb8: fn_0059efb8(c); return true;
    case 0x59efc0: fn_0059efc0(c); return true;
    case 0x59efd0: fn_0059efd0(c); return true;
    case 0x59efd6: fn_0059efd6(c); return true;
    case 0x59efe6: fn_0059efe6(c); return true;
    case 0x59efed: fn_0059efed(c); return true;
    case 0x59f00a: fn_0059f00a(c); return true;
    case 0x59f025: fn_0059f025(c); return true;
    case 0x59f039: fn_0059f039(c); return true;
    case 0x59f047: fn_0059f047(c); return true;
    case 0x59f054: fn_0059f054(c); return true;
    case 0x59f064: fn_0059f064(c); return true;
    case 0x59f06b: fn_0059f06b(c); return true;
    case 0x59f072: fn_0059f072(c); return true;
    case 0x59f07e: fn_0059f07e(c); return true;
    case 0x59f08f: fn_0059f08f(c); return true;
    case 0x59f096: fn_0059f096(c); return true;
    case 0x59f0b1: fn_0059f0b1(c); return true;
    case 0x59f0cc: fn_0059f0cc(c); return true;
    case 0x59f0d6: fn_0059f0d6(c); return true;
    case 0x59f0ee: fn_0059f0ee(c); return true;
    case 0x59f0f5: fn_0059f0f5(c); return true;
    case 0x59f0fd: fn_0059f0fd(c); return true;
    case 0x59f120: fn_0059f120(c); return true;
    case 0x59f173: fn_0059f173(c); return true;
    case 0x59f183: fn_0059f183(c); return true;
    case 0x59f189: fn_0059f189(c); return true;
    case 0x59f190: fn_0059f190(c); return true;
    case 0x59f19a: fn_0059f19a(c); return true;
    case 0x59f1a1: fn_0059f1a1(c); return true;
    case 0x59f1a8: fn_0059f1a8(c); return true;
    case 0x59f1ac: fn_0059f1ac(c); return true;
    case 0x59f1af: fn_0059f1af(c); return true;
    case 0x59f1c0: fn_0059f1c0(c); return true;
    case 0x59f1fb: fn_0059f1fb(c); return true;
    case 0x59f232: fn_0059f232(c); return true;
    case 0x59f237: fn_0059f237(c); return true;
    case 0x59f242: fn_0059f242(c); return true;
    case 0x59f24d: fn_0059f24d(c); return true;
    case 0x59f258: fn_0059f258(c); return true;
    case 0x59f25d: fn_0059f25d(c); return true;
    case 0x59f270: fn_0059f270(c); return true;
    case 0x59f27f: fn_0059f27f(c); return true;
    case 0x59f290: fn_0059f290(c); return true;
    case 0x59f29c: fn_0059f29c(c); return true;
    case 0x59f2a6: fn_0059f2a6(c); return true;
    case 0x59f2b7: fn_0059f2b7(c); return true;
    case 0x59f2ce: fn_0059f2ce(c); return true;
    case 0x59f2d6: fn_0059f2d6(c); return true;
    case 0x59f2dc: fn_0059f2dc(c); return true;
    case 0x59f2fc: fn_0059f2fc(c); return true;
    case 0x59f301: fn_0059f301(c); return true;
    case 0x59f319: fn_0059f319(c); return true;
    case 0x59f31c: fn_0059f31c(c); return true;
    case 0x59f326: fn_0059f326(c); return true;
    case 0x59f32d: fn_0059f32d(c); return true;
    case 0x59f349: fn_0059f349(c); return true;
    case 0x59f35b: fn_0059f35b(c); return true;
    case 0x59f379: fn_0059f379(c); return true;
    case 0x59f386: fn_0059f386(c); return true;
    case 0x59f38d: fn_0059f38d(c); return true;
    case 0x59f3a9: fn_0059f3a9(c); return true;
    case 0x59f3b6: fn_0059f3b6(c); return true;
    case 0x59f3b9: fn_0059f3b9(c); return true;
    case 0x59f3c0: fn_0059f3c0(c); return true;
    case 0x59f3db: fn_0059f3db(c); return true;
    case 0x59f3dd: fn_0059f3dd(c); return true;
    case 0x59f3e5: fn_0059f3e5(c); return true;
    case 0x59f3e7: fn_0059f3e7(c); return true;
    case 0x59f3e9: fn_0059f3e9(c); return true;
    case 0x59f3f6: fn_0059f3f6(c); return true;
    case 0x59f3fe: fn_0059f3fe(c); return true;
    case 0x59f42e: fn_0059f42e(c); return true;
    case 0x59f440: fn_0059f440(c); return true;
    case 0x59f450: fn_0059f450(c); return true;
    case 0x59f45f: fn_0059f45f(c); return true;
    case 0x59f46d: fn_0059f46d(c); return true;
    case 0x59f474: fn_0059f474(c); return true;
    case 0x59f486: fn_0059f486(c); return true;
    case 0x59f48e: fn_0059f48e(c); return true;
    case 0x59f49b: fn_0059f49b(c); return true;
    case 0x59f4a1: fn_0059f4a1(c); return true;
    case 0x59f4a8: fn_0059f4a8(c); return true;
    case 0x59f4b8: fn_0059f4b8(c); return true;
    case 0x59f4bb: fn_0059f4bb(c); return true;
    case 0x59f4c7: fn_0059f4c7(c); return true;
    case 0x59f4ce: fn_0059f4ce(c); return true;
    case 0x59f4d2: fn_0059f4d2(c); return true;
    case 0x59f4d9: fn_0059f4d9(c); return true;
    case 0x59f4db: fn_0059f4db(c); return true;
    case 0x59f4e2: fn_0059f4e2(c); return true;
    case 0x59f4e4: fn_0059f4e4(c); return true;
    case 0x59f51a: fn_0059f51a(c); return true;
    case 0x59f520: fn_0059f520(c); return true;
    case 0x59f526: fn_0059f526(c); return true;
    case 0x59f52e: fn_0059f52e(c); return true;
    case 0x59f532: fn_0059f532(c); return true;
    case 0x59f539: fn_0059f539(c); return true;
    case 0x59f53d: fn_0059f53d(c); return true;
    case 0x59f547: fn_0059f547(c); return true;
    case 0x59f54b: fn_0059f54b(c); return true;
    case 0x59f555: fn_0059f555(c); return true;
    case 0x59f559: fn_0059f559(c); return true;
    case 0x59f561: fn_0059f561(c); return true;
    case 0x59f565: fn_0059f565(c); return true;
    case 0x59f56d: fn_0059f56d(c); return true;
    case 0x59f573: fn_0059f573(c); return true;
    case 0x59f57a: fn_0059f57a(c); return true;
    case 0x59f580: fn_0059f580(c); return true;
    case 0x59f584: fn_0059f584(c); return true;
    case 0x59f590: fn_0059f590(c); return true;
    case 0x59f59a: fn_0059f59a(c); return true;
    case 0x59f59d: fn_0059f59d(c); return true;
    case 0x59f5a0: fn_0059f5a0(c); return true;
    default: return false;
    }
}
