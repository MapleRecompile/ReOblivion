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
__attribute__((noinline)) void fn_004ec0e9(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004ec0e9 FSTP ST0 */
    c->eip = 0x4ec0e9u; recomp_jump(c, 0x4ec0ebu); return;
}
__attribute__((noinline)) void fn_004ec0eb(X86 *RECOMP_CTX c) {
    {   /* 004ec0eb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec0ec MOV AL,0x1 */
    {   /* 004ec0ee POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec0ef RET */
}
__attribute__((noinline)) void fn_004ec0f0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec0f0 FLD double ptr [0x9fb158] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ec0f6 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004ec0fa FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 004ec0fc MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x5c0u))) & 0xffu);  /* 004ec102 MOV DL,byte ptr [ECX + 0x5c0] */
    {   /* 004ec108 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec10au; recomp_jump(c, 0x4ec114u); return; }  /* 004ec10a JE 0x4ec114 */
    c->eip = 0x4ec10au; recomp_jump(c, 0x4ec10cu); return;
}
__attribute__((noinline)) void fn_004ec10c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ec10c FLD double ptr [0x9ebfb8] */
    {   /* 004ec112 FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec112u; recomp_jump(c, 0x4ec114u); return;
}
__attribute__((noinline)) void fn_004ec114(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec114 MOV CL,byte ptr [0xadb894] */
    {   /* 004ec11a TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec11cu; recomp_jump(c, 0x4ec133u); return; }  /* 004ec11c JE 0x4ec133 */
    c->eip = 0x4ec11cu; recomp_jump(c, 0x4ec11eu); return;
}
__attribute__((noinline)) void fn_004ec11e(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[0]));  /* 004ec11e FLD double ptr [EAX] */
    {   /* 004ec120 SUB ESP,0x8 */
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
    {   /* 004ec123 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec126 PUSH 0xa04cc8 */
        uint32_t v_ = 0xa04cc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec12b CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec130u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec12bu; recomp_jump(c, 0x4ec130u); return;
}
__attribute__((noinline)) void fn_004ec130(X86 *RECOMP_CTX c) {
    {   /* 004ec130 ADD ESP,0xc */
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
    c->eip = 0x4ec130u; recomp_jump(c, 0x4ec133u); return;
}
__attribute__((noinline)) void fn_004ec133(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec133 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec135 RET */
}
__attribute__((noinline)) void fn_004ec140(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec140 FLD double ptr [0x9fb158] */
    {   /* 004ec146 SUB ESP,0xc */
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
    {   /* 004ec149 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x20u));  /* 004ec14a MOV EBX,dword ptr [ESP + 0x20] */
    {   /* 004ec14e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec14f FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 004ec151 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 004ec155 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec157u; recomp_jump(c, 0x4ec230u); return; }  /* 004ec157 JE 0x4ec230 */
    c->eip = 0x4ec157u; recomp_jump(c, 0x4ec15du); return;
}
__attribute__((noinline)) void fn_004ec15d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ec15d MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec15f MOV ECX,ESI */
    {   /* 004ec161 CALL dword ptr [EAX + 0x188] */
        uint32_t t_ = rd32((c->r[0] + 0x188u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec167u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec161u; recomp_jump(c, 0x4ec167u); return;
}
__attribute__((noinline)) void fn_004ec167(X86 *RECOMP_CTX c) {
    {   /* 004ec167 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec169u; recomp_jump(c, 0x4ec230u); return; }  /* 004ec169 JE 0x4ec230 */
    c->eip = 0x4ec169u; recomp_jump(c, 0x4ec16fu); return;
}
__attribute__((noinline)) void fn_004ec16f(X86 *RECOMP_CTX c) {
    {   /* 004ec16f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 004ec170 MOV EBP,dword ptr [ESP + 0x20] */
    {   /* 004ec174 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec176u; recomp_jump(c, 0x4ec22fu); return; }  /* 004ec176 JE 0x4ec22f */
    c->eip = 0x4ec176u; recomp_jump(c, 0x4ec17cu); return;
}
__attribute__((noinline)) void fn_004ec17c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ec17c MOV EDX,dword ptr [ESI] */
    {   /* 004ec17e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ec17f MOV ECX,ESI */
    {   /* 004ec181 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec187u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec181u; recomp_jump(c, 0x4ec187u); return;
}
__attribute__((noinline)) void fn_004ec187(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004ec187 MOV EDI,EAX */
    c->r[0] = rd32(c->r[5]);  /* 004ec189 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 004ec18c MOV ECX,EBP */
    {   /* 004ec18e CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec194u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec18eu; recomp_jump(c, 0x4ec194u); return;
}
__attribute__((noinline)) void fn_004ec194(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 004ec194 FLD float ptr [EAX + 0x8] */
    {   /* 004ec197 FSUB float ptr [EDI + 0x8] */
        double v_ = (double)rdf32((c->r[7] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 004ec19a LEA ECX,dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 004ec19e FLD float ptr [EAX + 0x4] */
    {   /* 004ec1a1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec1a2 FSUB float ptr [EDI + 0x4] */
        double v_ = (double)rdf32((c->r[7] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 004ec1a5 FLD float ptr [EAX] */
    {   /* 004ec1a7 FSUB float ptr [EDI] */
        double v_ = (double)rdf32(c->r[7]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 004ec1a9 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004ec1ad FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004ec1b1 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004ec1b5 CALL 0x66da20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec1bau);
        recomp_call(c, 0x66da20u);
    }
    c->eip = 0x4ec1b5u; recomp_jump(c, 0x4ec1bau); return;
}
__attribute__((noinline)) void fn_004ec1ba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ec1ba MOV EDX,dword ptr [ESI] */
    {   /* 004ec1bc FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004ec1c0 ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 004ec1c3 MOV ECX,ESI */
    {   /* 004ec1c5 CALL dword ptr [EDX + 0x1e0] */
        uint32_t t_ = rd32((c->r[2] + 0x1e0u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec1cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec1c5u; recomp_jump(c, 0x4ec1cbu); return;
}
__attribute__((noinline)) void fn_004ec1cb(X86 *RECOMP_CTX c) {
    {   /* 004ec1cb FSUBR float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    {   /* 004ec1cf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wrf64(c->r[3], ST(c, 0));  /* 004ec1d0 FST double ptr [EBX] */
    {   /* 004ec1d2 FCOMP double ptr [0xa04d18] */
        fcom(c, ST(c, 0), rdf64(0xa04d18u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ec1d8 FNSTSW AX */
    {   /* 004ec1da TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4ec1ddu; recomp_jump(c, 0x4ec1f6u); return; }  /* 004ec1dd JP 0x4ec1f6 */
    c->eip = 0x4ec1ddu; recomp_jump(c, 0x4ec1dfu); return;
}
__attribute__((noinline)) void fn_004ec1df(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[3]));  /* 004ec1df FLD double ptr [EBX] */
    c->eip = 0x4ec1dfu; recomp_jump(c, 0x4ec1e1u); return;
}
__attribute__((noinline)) void fn_004ec1e1(X86 *RECOMP_CTX c) {
L_004ec1e1: ;
    {   /* 004ec1e1 FADD double ptr [0xa02b80] */
        double v_ = rdf64(0xa02b80u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fcom(c, ST(c, 0), rdf64(0xa04d18u));  /* 004ec1e7 FCOM double ptr [0xa04d18] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ec1ed FNSTSW AX */
    {   /* 004ec1ef TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { recomp_jump(c, 0x004ec1e1u); }  /* 004ec1f2 JNP 0x4ec1e1 */
    c->eip = 0x4ec1f2u; recomp_jump(c, 0x4ec1f4u); return;
}
__attribute__((noinline)) void fn_004ec1f4(X86 *RECOMP_CTX c) {
    {   /* 004ec1f4 FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec1f4u; recomp_jump(c, 0x4ec1f6u); return;
}
__attribute__((noinline)) void fn_004ec1f6(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[3]));  /* 004ec1f6 FLD double ptr [EBX] */
    {   /* 004ec1f8 FCOMP double ptr [0xa04d10] */
        fcom(c, ST(c, 0), rdf64(0xa04d10u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ec1fe FNSTSW AX */
    {   /* 004ec200 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ec203u; recomp_jump(c, 0x4ec225u); return; }  /* 004ec203 JNE 0x4ec225 */
    c->eip = 0x4ec203u; recomp_jump(c, 0x4ec205u); return;
}
__attribute__((noinline)) void fn_004ec205(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[3]));  /* 004ec205 FLD double ptr [EBX] */
    c->eip = 0x4ec207u; recomp_jump(c, 0x4ec210u); return;  /* 004ec207 JMP 0x4ec210 */
}
__attribute__((noinline)) void fn_004ec210(X86 *RECOMP_CTX c) {
L_004ec210: ;
    {   /* 004ec210 FSUB double ptr [0xa02b80] */
        double v_ = rdf64(0xa02b80u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fcom(c, ST(c, 0), rdf64(0xa04d10u));  /* 004ec216 FCOM double ptr [0xa04d10] */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ec21c FNSTSW AX */
    {   /* 004ec21e TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { recomp_jump(c, 0x004ec210u); }  /* 004ec221 JE 0x4ec210 */
    c->eip = 0x4ec221u; recomp_jump(c, 0x4ec223u); return;
}
__attribute__((noinline)) void fn_004ec223(X86 *RECOMP_CTX c) {
    {   /* 004ec223 FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec223u; recomp_jump(c, 0x4ec225u); return;
}
__attribute__((noinline)) void fn_004ec225(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[3]));  /* 004ec225 FLD double ptr [EBX] */
    {   /* 004ec227 FMUL double ptr [0xa04d08] */
        double v_ = rdf64(0xa04d08u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004ec22d FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec22du; recomp_jump(c, 0x4ec22fu); return;
}
__attribute__((noinline)) void fn_004ec22f(X86 *RECOMP_CTX c) {
    {   /* 004ec22f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x4ec22fu; recomp_jump(c, 0x4ec230u); return;
}
__attribute__((noinline)) void fn_004ec230(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec230 MOV AL,byte ptr [0xadb894] */
    {   /* 004ec235 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec237u; recomp_jump(c, 0x4ec24eu); return; }  /* 004ec237 JE 0x4ec24e */
    c->eip = 0x4ec237u; recomp_jump(c, 0x4ec239u); return;
}
__attribute__((noinline)) void fn_004ec239(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[3]));  /* 004ec239 FLD double ptr [EBX] */
    {   /* 004ec23b SUB ESP,0x8 */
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
    {   /* 004ec23e FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec241 PUSH 0xa04cec */
        uint32_t v_ = 0xa04cecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec246 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec24bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec246u; recomp_jump(c, 0x4ec24bu); return;
}
__attribute__((noinline)) void fn_004ec24b(X86 *RECOMP_CTX c) {
    {   /* 004ec24b ADD ESP,0xc */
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
    c->eip = 0x4ec24bu; recomp_jump(c, 0x4ec24eu); return;
}
__attribute__((noinline)) void fn_004ec24e(X86 *RECOMP_CTX c) {
    {   /* 004ec24e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec24f MOV AL,0x1 */
    {   /* 004ec251 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004ec252 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec255 RET */
}
__attribute__((noinline)) void fn_004ec260(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec260 FLD double ptr [0x9fb158] */
    {   /* 004ec266 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ec267 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ec26b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ec26d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ec26e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ec272 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ec274u; recomp_jump(c, 0x4ec297u); return; }  /* 004ec274 JE 0x4ec297 */
    c->eip = 0x4ec274u; recomp_jump(c, 0x4ec276u); return;
}
__attribute__((noinline)) void fn_004ec276(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ec276 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec278 MOV ECX,ESI */
    {   /* 004ec27a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec280u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec27au; recomp_jump(c, 0x4ec280u); return;
}
__attribute__((noinline)) void fn_004ec280(X86 *RECOMP_CTX c) {
    {   /* 004ec280 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec282u; recomp_jump(c, 0x4ec297u); return; }  /* 004ec282 JE 0x4ec297 */
    c->eip = 0x4ec282u; recomp_jump(c, 0x4ec284u); return;
}
__attribute__((noinline)) void fn_004ec284(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ec284 MOV ECX,ESI */
    {   /* 004ec286 CALL 0x5d47c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec28bu);
        recomp_call(c, 0x5d47c0u);
    }
    c->eip = 0x4ec286u; recomp_jump(c, 0x4ec28bu); return;
}
__attribute__((noinline)) void fn_004ec28b(X86 *RECOMP_CTX c) {
    {   /* 004ec28b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec28du; recomp_jump(c, 0x4ec297u); return; }  /* 004ec28d JE 0x4ec297 */
    c->eip = 0x4ec28du; recomp_jump(c, 0x4ec28fu); return;
}
__attribute__((noinline)) void fn_004ec28f(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ec28f FLD double ptr [0x9ebfb8] */
    {   /* 004ec295 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec295u; recomp_jump(c, 0x4ec297u); return;
}
__attribute__((noinline)) void fn_004ec297(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec297 MOV AL,byte ptr [0xadb894] */
    {   /* 004ec29c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec29eu; recomp_jump(c, 0x4ec2b5u); return; }  /* 004ec29e JE 0x4ec2b5 */
    c->eip = 0x4ec29eu; recomp_jump(c, 0x4ec2a0u); return;
}
__attribute__((noinline)) void fn_004ec2a0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ec2a0 FLD double ptr [EDI] */
    {   /* 004ec2a2 SUB ESP,0x8 */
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
    {   /* 004ec2a5 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec2a8 PUSH 0xa04d20 */
        uint32_t v_ = 0xa04d20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec2ad CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec2b2u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec2adu; recomp_jump(c, 0x4ec2b2u); return;
}
__attribute__((noinline)) void fn_004ec2b2(X86 *RECOMP_CTX c) {
    {   /* 004ec2b2 ADD ESP,0xc */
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
    c->eip = 0x4ec2b2u; recomp_jump(c, 0x4ec2b5u); return;
}
__attribute__((noinline)) void fn_004ec2b5(X86 *RECOMP_CTX c) {
    {   /* 004ec2b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec2b6 MOV AL,0x1 */
    {   /* 004ec2b8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec2b9 RET */
}
__attribute__((noinline)) void fn_004ec2c0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec2c0 FLD double ptr [0x9fb158] */
    {   /* 004ec2c6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ec2c7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ec2cb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ec2cd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ec2ce MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ec2d2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ec2d4u; recomp_jump(c, 0x4ec301u); return; }  /* 004ec2d4 JE 0x4ec301 */
    c->eip = 0x4ec2d4u; recomp_jump(c, 0x4ec2d6u); return;
}
__attribute__((noinline)) void fn_004ec2d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ec2d6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec2d8 MOV ECX,ESI */
    {   /* 004ec2da CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec2e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec2dau; recomp_jump(c, 0x4ec2e0u); return;
}
__attribute__((noinline)) void fn_004ec2e0(X86 *RECOMP_CTX c) {
    {   /* 004ec2e0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec2e2u; recomp_jump(c, 0x4ec301u); return; }  /* 004ec2e2 JE 0x4ec301 */
    c->eip = 0x4ec2e2u; recomp_jump(c, 0x4ec2e4u); return;
}
__attribute__((noinline)) void fn_004ec2e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 004ec2e4 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 004ec2e7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec2e9u; recomp_jump(c, 0x4ec301u); return; }  /* 004ec2e9 JE 0x4ec301 */
    c->eip = 0x4ec2e9u; recomp_jump(c, 0x4ec2ebu); return;
}
__attribute__((noinline)) void fn_004ec2eb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 004ec2eb MOV EDX,dword ptr [ECX] */
    {   /* 004ec2ed PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec2ef CALL dword ptr [EDX + 0xec] */
        uint32_t t_ = rd32((c->r[2] + 0xecu));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec2f5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec2efu; recomp_jump(c, 0x4ec2f5u); return;
}
__attribute__((noinline)) void fn_004ec2f5(X86 *RECOMP_CTX c) {
    {   /* 004ec2f5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec2f7u; recomp_jump(c, 0x4ec301u); return; }  /* 004ec2f7 JE 0x4ec301 */
    c->eip = 0x4ec2f7u; recomp_jump(c, 0x4ec2f9u); return;
}
__attribute__((noinline)) void fn_004ec2f9(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ec2f9 FLD double ptr [0x9ebfb8] */
    {   /* 004ec2ff FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec2ffu; recomp_jump(c, 0x4ec301u); return;
}
__attribute__((noinline)) void fn_004ec301(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec301 MOV AL,byte ptr [0xadb894] */
    {   /* 004ec306 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec308u; recomp_jump(c, 0x4ec31fu); return; }  /* 004ec308 JE 0x4ec31f */
    c->eip = 0x4ec308u; recomp_jump(c, 0x4ec30au); return;
}
__attribute__((noinline)) void fn_004ec30a(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ec30a FLD double ptr [EDI] */
    {   /* 004ec30c SUB ESP,0x8 */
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
    {   /* 004ec30f FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec312 PUSH 0xa04d38 */
        uint32_t v_ = 0xa04d38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec317 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec31cu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec317u; recomp_jump(c, 0x4ec31cu); return;
}
__attribute__((noinline)) void fn_004ec31c(X86 *RECOMP_CTX c) {
    {   /* 004ec31c ADD ESP,0xc */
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
    c->eip = 0x4ec31cu; recomp_jump(c, 0x4ec31fu); return;
}
__attribute__((noinline)) void fn_004ec31f(X86 *RECOMP_CTX c) {
    {   /* 004ec31f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec320 MOV AL,0x1 */
    {   /* 004ec322 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec323 RET */
}
__attribute__((noinline)) void fn_004ec330(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec330 FLD double ptr [0x9fb158] */
    {   /* 004ec336 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ec337 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ec33b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ec33d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ec33e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ec342 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ec344u; recomp_jump(c, 0x4ec371u); return; }  /* 004ec344 JE 0x4ec371 */
    c->eip = 0x4ec344u; recomp_jump(c, 0x4ec346u); return;
}
__attribute__((noinline)) void fn_004ec346(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ec346 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec348 MOV ECX,ESI */
    {   /* 004ec34a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec350u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec34au; recomp_jump(c, 0x4ec350u); return;
}
__attribute__((noinline)) void fn_004ec350(X86 *RECOMP_CTX c) {
    {   /* 004ec350 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec352u; recomp_jump(c, 0x4ec371u); return; }  /* 004ec352 JE 0x4ec371 */
    c->eip = 0x4ec352u; recomp_jump(c, 0x4ec354u); return;
}
__attribute__((noinline)) void fn_004ec354(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 004ec354 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 004ec357 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec359u; recomp_jump(c, 0x4ec371u); return; }  /* 004ec359 JE 0x4ec371 */
    c->eip = 0x4ec359u; recomp_jump(c, 0x4ec35bu); return;
}
__attribute__((noinline)) void fn_004ec35b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 004ec35b MOV EDX,dword ptr [ECX] */
    {   /* 004ec35d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec35f CALL dword ptr [EDX + 0xf4] */
        uint32_t t_ = rd32((c->r[2] + 0xf4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec365u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec35fu; recomp_jump(c, 0x4ec365u); return;
}
__attribute__((noinline)) void fn_004ec365(X86 *RECOMP_CTX c) {
    {   /* 004ec365 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec367u; recomp_jump(c, 0x4ec371u); return; }  /* 004ec367 JE 0x4ec371 */
    c->eip = 0x4ec367u; recomp_jump(c, 0x4ec369u); return;
}
__attribute__((noinline)) void fn_004ec369(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ec369 FLD double ptr [0x9ebfb8] */
    {   /* 004ec36f FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec36fu; recomp_jump(c, 0x4ec371u); return;
}
__attribute__((noinline)) void fn_004ec371(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec371 MOV AL,byte ptr [0xadb894] */
    {   /* 004ec376 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec378u; recomp_jump(c, 0x4ec38fu); return; }  /* 004ec378 JE 0x4ec38f */
    c->eip = 0x4ec378u; recomp_jump(c, 0x4ec37au); return;
}
__attribute__((noinline)) void fn_004ec37a(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ec37a FLD double ptr [EDI] */
    {   /* 004ec37c SUB ESP,0x8 */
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
    {   /* 004ec37f FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec382 PUSH 0xa04d50 */
        uint32_t v_ = 0xa04d50u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec387 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec38cu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec387u; recomp_jump(c, 0x4ec38cu); return;
}
__attribute__((noinline)) void fn_004ec38c(X86 *RECOMP_CTX c) {
    {   /* 004ec38c ADD ESP,0xc */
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
    c->eip = 0x4ec38cu; recomp_jump(c, 0x4ec38fu); return;
}
__attribute__((noinline)) void fn_004ec38f(X86 *RECOMP_CTX c) {
    {   /* 004ec38f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec390 MOV AL,0x1 */
    {   /* 004ec392 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec393 RET */
}
__attribute__((noinline)) void fn_004ec3a0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec3a0 FLD double ptr [0x9fb158] */
    {   /* 004ec3a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ec3a7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ec3ab TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ec3ad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ec3ae MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ec3b2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ec3b4u; recomp_jump(c, 0x4ec3dau); return; }  /* 004ec3b4 JE 0x4ec3da */
    c->eip = 0x4ec3b4u; recomp_jump(c, 0x4ec3b6u); return;
}
__attribute__((noinline)) void fn_004ec3b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ec3b6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec3b8 MOV ECX,ESI */
    {   /* 004ec3ba CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec3c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec3bau; recomp_jump(c, 0x4ec3c0u); return;
}
__attribute__((noinline)) void fn_004ec3c0(X86 *RECOMP_CTX c) {
    {   /* 004ec3c0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec3c2u; recomp_jump(c, 0x4ec3dau); return; }  /* 004ec3c2 JE 0x4ec3da */
    c->eip = 0x4ec3c2u; recomp_jump(c, 0x4ec3c4u); return;
}
__attribute__((noinline)) void fn_004ec3c4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ec3c4 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec3c6 MOV ECX,ESI */
    {   /* 004ec3c8 CALL dword ptr [EDX + 0x350] */
        uint32_t t_ = rd32((c->r[2] + 0x350u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec3ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec3c8u; recomp_jump(c, 0x4ec3ceu); return;
}
__attribute__((noinline)) void fn_004ec3ce(X86 *RECOMP_CTX c) {
    {   /* 004ec3ce TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec3d0u; recomp_jump(c, 0x4ec3dau); return; }  /* 004ec3d0 JE 0x4ec3da */
    c->eip = 0x4ec3d0u; recomp_jump(c, 0x4ec3d2u); return;
}
__attribute__((noinline)) void fn_004ec3d2(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ec3d2 FLD double ptr [0x9ebfb8] */
    {   /* 004ec3d8 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec3d8u; recomp_jump(c, 0x4ec3dau); return;
}
__attribute__((noinline)) void fn_004ec3da(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec3da MOV AL,byte ptr [0xadb894] */
    {   /* 004ec3df TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec3e1u; recomp_jump(c, 0x4ec3f8u); return; }  /* 004ec3e1 JE 0x4ec3f8 */
    c->eip = 0x4ec3e1u; recomp_jump(c, 0x4ec3e3u); return;
}
__attribute__((noinline)) void fn_004ec3e3(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ec3e3 FLD double ptr [EDI] */
    {   /* 004ec3e5 SUB ESP,0x8 */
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
    {   /* 004ec3e8 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec3eb PUSH 0xa04d68 */
        uint32_t v_ = 0xa04d68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec3f0 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec3f5u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec3f0u; recomp_jump(c, 0x4ec3f5u); return;
}
__attribute__((noinline)) void fn_004ec3f5(X86 *RECOMP_CTX c) {
    {   /* 004ec3f5 ADD ESP,0xc */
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
    c->eip = 0x4ec3f5u; recomp_jump(c, 0x4ec3f8u); return;
}
__attribute__((noinline)) void fn_004ec3f8(X86 *RECOMP_CTX c) {
    {   /* 004ec3f8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec3f9 MOV AL,0x1 */
    {   /* 004ec3fb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec3fc RET */
}
__attribute__((noinline)) void fn_004ec400(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec400 FLD double ptr [0x9fb158] */
    {   /* 004ec406 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ec407 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ec40b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ec40d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ec40e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ec412 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ec414u; recomp_jump(c, 0x4ec46fu); return; }  /* 004ec414 JE 0x4ec46f */
    c->eip = 0x4ec414u; recomp_jump(c, 0x4ec416u); return;
}
__attribute__((noinline)) void fn_004ec416(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ec416 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec418 MOV ECX,ESI */
    {   /* 004ec41a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec420u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec41au; recomp_jump(c, 0x4ec420u); return;
}
__attribute__((noinline)) void fn_004ec420(X86 *RECOMP_CTX c) {
    {   /* 004ec420 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec422u; recomp_jump(c, 0x4ec46fu); return; }  /* 004ec422 JE 0x4ec46f */
    c->eip = 0x4ec422u; recomp_jump(c, 0x4ec424u); return;
}
__attribute__((noinline)) void fn_004ec424(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x58u));  /* 004ec424 MOV ESI,dword ptr [ESI + 0x58] */
    {   /* 004ec427 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec429 PUSH 0xab58dc */
        uint32_t v_ = 0xab58dcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec42e PUSH 0xab1f40 */
        uint32_t v_ = 0xab1f40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec433 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec435 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec436 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec43bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4ec436u; recomp_jump(c, 0x4ec43bu); return;
}
__attribute__((noinline)) void fn_004ec43b(X86 *RECOMP_CTX c) {
    {   /* 004ec43b ADD ESP,0x14 */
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
    {   /* 004ec43e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec440u; recomp_jump(c, 0x4ec46fu); return; }  /* 004ec440 JE 0x4ec46f */
    c->eip = 0x4ec440u; recomp_jump(c, 0x4ec442u); return;
}
__attribute__((noinline)) void fn_004ec442(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004ec442 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 004ec444 MOV ECX,EAX */
    {   /* 004ec446 CALL dword ptr [EDX + 0x2e0] */
        uint32_t t_ = rd32((c->r[2] + 0x2e0u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec44cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec446u; recomp_jump(c, 0x4ec44cu); return;
}
__attribute__((noinline)) void fn_004ec44c(X86 *RECOMP_CTX c) {
    {   /* 004ec44c CMP EAX,0x6 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4ec44fu; recomp_jump(c, 0x4ec46fu); return; }  /* 004ec44f JA 0x4ec46f */
    c->eip = 0x4ec44fu; recomp_jump(c, 0x4ec451u); return;
}
__attribute__((noinline)) void fn_004ec451(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x4ec4a0u)));  /* 004ec451 MOVZX EAX,byte ptr [EAX + 0x4ec4a0] */
    {   /* 004ec458 JMP dword ptr [EAX*0x4 + 0x4ec494] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x4ec494u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_004ec45f(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec45f FLD double ptr [0x9fb158] */
    c->eip = 0x4ec465u; recomp_jump(c, 0x4ec46du); return;  /* 004ec465 JMP 0x4ec46d */
}
__attribute__((noinline)) void fn_004ec467(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ec467 FLD double ptr [0x9ebfb8] */
    c->eip = 0x4ec467u; recomp_jump(c, 0x4ec46du); return;
}
__attribute__((noinline)) void fn_004ec46d(X86 *RECOMP_CTX c) {
    {   /* 004ec46d FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec46du; recomp_jump(c, 0x4ec46fu); return;
}
__attribute__((noinline)) void fn_004ec46f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec46f MOV AL,byte ptr [0xadb894] */
    {   /* 004ec474 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec476u; recomp_jump(c, 0x4ec48du); return; }  /* 004ec476 JE 0x4ec48d */
    c->eip = 0x4ec476u; recomp_jump(c, 0x4ec478u); return;
}
__attribute__((noinline)) void fn_004ec478(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ec478 FLD double ptr [EDI] */
    {   /* 004ec47a SUB ESP,0x8 */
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
    {   /* 004ec47d FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec480 PUSH 0xa04d80 */
        uint32_t v_ = 0xa04d80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec485 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec48au);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec485u; recomp_jump(c, 0x4ec48au); return;
}
__attribute__((noinline)) void fn_004ec48a(X86 *RECOMP_CTX c) {
    {   /* 004ec48a ADD ESP,0xc */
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
    c->eip = 0x4ec48au; recomp_jump(c, 0x4ec48du); return;
}
__attribute__((noinline)) void fn_004ec48d(X86 *RECOMP_CTX c) {
    {   /* 004ec48d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec48e MOV AL,0x1 */
    {   /* 004ec490 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec491 RET */
}
__attribute__((noinline)) void fn_004ec4b0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec4b0 FLD double ptr [0x9fb158] */
    {   /* 004ec4b6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ec4b7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ec4bb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ec4bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ec4be MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ec4c2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ec4c4u; recomp_jump(c, 0x4ec521u); return; }  /* 004ec4c4 JE 0x4ec521 */
    c->eip = 0x4ec4c4u; recomp_jump(c, 0x4ec4c6u); return;
}
__attribute__((noinline)) void fn_004ec4c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ec4c6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec4c8 MOV ECX,ESI */
    {   /* 004ec4ca CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec4d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec4cau; recomp_jump(c, 0x4ec4d0u); return;
}
__attribute__((noinline)) void fn_004ec4d0(X86 *RECOMP_CTX c) {
    {   /* 004ec4d0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec4d2u; recomp_jump(c, 0x4ec521u); return; }  /* 004ec4d2 JE 0x4ec521 */
    c->eip = 0x4ec4d2u; recomp_jump(c, 0x4ec4d4u); return;
}
__attribute__((noinline)) void fn_004ec4d4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 004ec4d4 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 004ec4d7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec4d9u; recomp_jump(c, 0x4ec521u); return; }  /* 004ec4d9 JE 0x4ec521 */
    c->eip = 0x4ec4d9u; recomp_jump(c, 0x4ec4dbu); return;
}
__attribute__((noinline)) void fn_004ec4db(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 004ec4db MOV EDX,dword ptr [ECX] */
    {   /* 004ec4dd PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec4df CALL dword ptr [EDX + 0xe8] */
        uint32_t t_ = rd32((c->r[2] + 0xe8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec4e5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec4dfu; recomp_jump(c, 0x4ec4e5u); return;
}
__attribute__((noinline)) void fn_004ec4e5(X86 *RECOMP_CTX c) {
    {   /* 004ec4e5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec4e7u; recomp_jump(c, 0x4ec521u); return; }  /* 004ec4e7 JE 0x4ec521 */
    c->eip = 0x4ec4e7u; recomp_jump(c, 0x4ec4e9u); return;
}
__attribute__((noinline)) void fn_004ec4e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 004ec4e9 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 004ec4ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec4eeu; recomp_jump(c, 0x4ec521u); return; }  /* 004ec4ee JE 0x4ec521 */
    c->eip = 0x4ec4eeu; recomp_jump(c, 0x4ec4f0u); return;
}
__attribute__((noinline)) void fn_004ec4f0(X86 *RECOMP_CTX c) {
    {   /* 004ec4f0 CMP byte ptr [EAX + 0x4],0x21 */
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
    if (!c->eflags_zf) { c->eip = 0x4ec4f4u; recomp_jump(c, 0x4ec521u); return; }  /* 004ec4f4 JNE 0x4ec521 */
    c->eip = 0x4ec4f4u; recomp_jump(c, 0x4ec4f6u); return;
}
__attribute__((noinline)) void fn_004ec4f6(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0x90u)));  /* 004ec4f6 MOVSX EAX,byte ptr [EAX + 0x90] */
    {   /* 004ec4fd CMP EAX,0x5 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4ec500u; recomp_jump(c, 0x4ec521u); return; }  /* 004ec500 JA 0x4ec521 */
    c->eip = 0x4ec500u; recomp_jump(c, 0x4ec502u); return;
}
__attribute__((noinline)) void fn_004ec502(X86 *RECOMP_CTX c) {
    {   /* 004ec502 JMP dword ptr [EAX*0x4 + 0x4ec544] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x4ec544u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_004ec509(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ec509 FLD double ptr [0x9ebfb8] */
    c->eip = 0x4ec50fu; recomp_jump(c, 0x4ec51fu); return;  /* 004ec50f JMP 0x4ec51f */
}
__attribute__((noinline)) void fn_004ec511(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fc1b8u));  /* 004ec511 FLD double ptr [0x9fc1b8] */
    c->eip = 0x4ec517u; recomp_jump(c, 0x4ec51fu); return;  /* 004ec517 JMP 0x4ec51f */
}
__attribute__((noinline)) void fn_004ec519(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04db8u));  /* 004ec519 FLD double ptr [0xa04db8] */
    c->eip = 0x4ec519u; recomp_jump(c, 0x4ec51fu); return;
}
__attribute__((noinline)) void fn_004ec51f(X86 *RECOMP_CTX c) {
    {   /* 004ec51f FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec51fu; recomp_jump(c, 0x4ec521u); return;
}
__attribute__((noinline)) void fn_004ec521(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec521 MOV AL,byte ptr [0xadb894] */
    {   /* 004ec526 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec528u; recomp_jump(c, 0x4ec53fu); return; }  /* 004ec528 JE 0x4ec53f */
    c->eip = 0x4ec528u; recomp_jump(c, 0x4ec52au); return;
}
__attribute__((noinline)) void fn_004ec52a(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ec52a FLD double ptr [EDI] */
    {   /* 004ec52c SUB ESP,0x8 */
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
    {   /* 004ec52f FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec532 PUSH 0xa04d9c */
        uint32_t v_ = 0xa04d9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec537 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec53cu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec537u; recomp_jump(c, 0x4ec53cu); return;
}
__attribute__((noinline)) void fn_004ec53c(X86 *RECOMP_CTX c) {
    {   /* 004ec53c ADD ESP,0xc */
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
    c->eip = 0x4ec53cu; recomp_jump(c, 0x4ec53fu); return;
}
__attribute__((noinline)) void fn_004ec53f(X86 *RECOMP_CTX c) {
    {   /* 004ec53f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec540 MOV AL,0x1 */
    {   /* 004ec542 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec543 RET */
}
__attribute__((noinline)) void fn_004ec560(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec560 FLD double ptr [0x9fb158] */
    {   /* 004ec566 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ec567 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ec56b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ec56d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ec56e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ec572 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ec574u; recomp_jump(c, 0x4ec5d1u); return; }  /* 004ec574 JE 0x4ec5d1 */
    c->eip = 0x4ec574u; recomp_jump(c, 0x4ec576u); return;
}
__attribute__((noinline)) void fn_004ec576(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ec576 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec578 MOV ECX,ESI */
    {   /* 004ec57a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec580u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec57au; recomp_jump(c, 0x4ec580u); return;
}
__attribute__((noinline)) void fn_004ec580(X86 *RECOMP_CTX c) {
    {   /* 004ec580 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec582u; recomp_jump(c, 0x4ec5d1u); return; }  /* 004ec582 JE 0x4ec5d1 */
    c->eip = 0x4ec582u; recomp_jump(c, 0x4ec584u); return;
}
__attribute__((noinline)) void fn_004ec584(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 004ec584 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 004ec587 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec589u; recomp_jump(c, 0x4ec5d1u); return; }  /* 004ec589 JE 0x4ec5d1 */
    c->eip = 0x4ec589u; recomp_jump(c, 0x4ec58bu); return;
}
__attribute__((noinline)) void fn_004ec58b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 004ec58b MOV EDX,dword ptr [ECX] */
    {   /* 004ec58d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec58f CALL dword ptr [EDX + 0xe8] */
        uint32_t t_ = rd32((c->r[2] + 0xe8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec595u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec58fu; recomp_jump(c, 0x4ec595u); return;
}
__attribute__((noinline)) void fn_004ec595(X86 *RECOMP_CTX c) {
    {   /* 004ec595 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec597u; recomp_jump(c, 0x4ec5d1u); return; }  /* 004ec597 JE 0x4ec5d1 */
    c->eip = 0x4ec597u; recomp_jump(c, 0x4ec599u); return;
}
__attribute__((noinline)) void fn_004ec599(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 004ec599 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 004ec59c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec59eu; recomp_jump(c, 0x4ec5d1u); return; }  /* 004ec59e JE 0x4ec5d1 */
    c->eip = 0x4ec59eu; recomp_jump(c, 0x4ec5a0u); return;
}
__attribute__((noinline)) void fn_004ec5a0(X86 *RECOMP_CTX c) {
    {   /* 004ec5a0 CMP byte ptr [EAX + 0x4],0x21 */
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
    if (!c->eflags_zf) { c->eip = 0x4ec5a4u; recomp_jump(c, 0x4ec5d1u); return; }  /* 004ec5a4 JNE 0x4ec5d1 */
    c->eip = 0x4ec5a4u; recomp_jump(c, 0x4ec5a6u); return;
}
__attribute__((noinline)) void fn_004ec5a6(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0x90u)));  /* 004ec5a6 MOVSX EAX,byte ptr [EAX + 0x90] */
    {   /* 004ec5ad CMP EAX,0x5 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4ec5b0u; recomp_jump(c, 0x4ec5d1u); return; }  /* 004ec5b0 JA 0x4ec5d1 */
    c->eip = 0x4ec5b0u; recomp_jump(c, 0x4ec5b2u); return;
}
__attribute__((noinline)) void fn_004ec5b2(X86 *RECOMP_CTX c) {
    {   /* 004ec5b2 JMP dword ptr [EAX*0x4 + 0x4ec5f4] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x4ec5f4u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_004ec5b9(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ec5b9 FLD double ptr [0x9ebfb8] */
    c->eip = 0x4ec5bfu; recomp_jump(c, 0x4ec5cfu); return;  /* 004ec5bf JMP 0x4ec5cf */
}
__attribute__((noinline)) void fn_004ec5c1(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fc1b8u));  /* 004ec5c1 FLD double ptr [0x9fc1b8] */
    c->eip = 0x4ec5c7u; recomp_jump(c, 0x4ec5cfu); return;  /* 004ec5c7 JMP 0x4ec5cf */
}
__attribute__((noinline)) void fn_004ec5c9(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04db8u));  /* 004ec5c9 FLD double ptr [0xa04db8] */
    c->eip = 0x4ec5c9u; recomp_jump(c, 0x4ec5cfu); return;
}
__attribute__((noinline)) void fn_004ec5cf(X86 *RECOMP_CTX c) {
    {   /* 004ec5cf FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec5cfu; recomp_jump(c, 0x4ec5d1u); return;
}
__attribute__((noinline)) void fn_004ec5d1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec5d1 MOV AL,byte ptr [0xadb894] */
    {   /* 004ec5d6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec5d8u; recomp_jump(c, 0x4ec5efu); return; }  /* 004ec5d8 JE 0x4ec5ef */
    c->eip = 0x4ec5d8u; recomp_jump(c, 0x4ec5dau); return;
}
__attribute__((noinline)) void fn_004ec5da(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ec5da FLD double ptr [EDI] */
    {   /* 004ec5dc SUB ESP,0x8 */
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
    {   /* 004ec5df FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec5e2 PUSH 0xa04dc0 */
        uint32_t v_ = 0xa04dc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec5e7 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec5ecu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec5e7u; recomp_jump(c, 0x4ec5ecu); return;
}
__attribute__((noinline)) void fn_004ec5ec(X86 *RECOMP_CTX c) {
    {   /* 004ec5ec ADD ESP,0xc */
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
    c->eip = 0x4ec5ecu; recomp_jump(c, 0x4ec5efu); return;
}
__attribute__((noinline)) void fn_004ec5ef(X86 *RECOMP_CTX c) {
    {   /* 004ec5ef POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec5f0 MOV AL,0x1 */
    {   /* 004ec5f2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec5f3 RET */
}
__attribute__((noinline)) void fn_004ec610(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec610 FLD double ptr [0x9fb158] */
    {   /* 004ec616 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ec617 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004ec61b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec61c FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 004ec61e MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 004ec622 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec624u; recomp_jump(c, 0x4ec7b4u); return; }  /* 004ec624 JE 0x4ec7b4 */
    c->eip = 0x4ec624u; recomp_jump(c, 0x4ec62au); return;
}
__attribute__((noinline)) void fn_004ec62a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004ec62a MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004ec62c MOV ECX,EDI */
    {   /* 004ec62e CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec634u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec62eu; recomp_jump(c, 0x4ec634u); return;
}
__attribute__((noinline)) void fn_004ec634(X86 *RECOMP_CTX c) {
    {   /* 004ec634 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec636u; recomp_jump(c, 0x4ec7b4u); return; }  /* 004ec636 JE 0x4ec7b4 */
    c->eip = 0x4ec636u; recomp_jump(c, 0x4ec63cu); return;
}
__attribute__((noinline)) void fn_004ec63c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 004ec63c MOV EAX,dword ptr [EDI + 0x58] */
    {   /* 004ec63f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec641u; recomp_jump(c, 0x4ec7b4u); return; }  /* 004ec641 JE 0x4ec7b4 */
    c->eip = 0x4ec641u; recomp_jump(c, 0x4ec647u); return;
}
__attribute__((noinline)) void fn_004ec647(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004ec647 MOV ECX,EDI */
    {   /* 004ec649 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec64eu);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x4ec649u; recomp_jump(c, 0x4ec64eu); return;
}
__attribute__((noinline)) void fn_004ec64e(X86 *RECOMP_CTX c) {
    {   /* 004ec64e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec650u; recomp_jump(c, 0x4ec7b4u); return; }  /* 004ec650 JE 0x4ec7b4 */
    c->eip = 0x4ec650u; recomp_jump(c, 0x4ec656u); return;
}
__attribute__((noinline)) void fn_004ec656(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004ec656 MOV ECX,EDI */
    {   /* 004ec658 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec65du);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x4ec658u; recomp_jump(c, 0x4ec65du); return;
}
__attribute__((noinline)) void fn_004ec65d(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0x20u)));  /* 004ec65d MOVSX EAX,byte ptr [EAX + 0x20] */
    {   /* 004ec661 CMP EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4ec664u; recomp_jump(c, 0x4ec7acu); return; }  /* 004ec664 JA 0x4ec7ac */
    c->eip = 0x4ec664u; recomp_jump(c, 0x4ec66au); return;
}
__attribute__((noinline)) void fn_004ec66a(X86 *RECOMP_CTX c) {
    {   /* 004ec66a JMP dword ptr [EAX*0x4 + 0x4ec7d8] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x4ec7d8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_004ec671(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec671 FLD double ptr [0x9fb158] */
    c->eip = 0x4ec677u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec677 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec67c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ec67c FLD double ptr [0x9ebfb8] */
    c->eip = 0x4ec682u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec682 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec687(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fc1b8u));  /* 004ec687 FLD double ptr [0x9fc1b8] */
    c->eip = 0x4ec68du; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec68d JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec692(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04db8u));  /* 004ec692 FLD double ptr [0xa04db8] */
    c->eip = 0x4ec698u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec698 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec69d(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04ed0u));  /* 004ec69d FLD double ptr [0xa04ed0] */
    c->eip = 0x4ec6a3u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec6a3 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec6a8(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04ec8u));  /* 004ec6a8 FLD double ptr [0xa04ec8] */
    c->eip = 0x4ec6aeu; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec6ae JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec6b3(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04ec0u));  /* 004ec6b3 FLD double ptr [0xa04ec0] */
    c->eip = 0x4ec6b9u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec6b9 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec6be(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04eb8u));  /* 004ec6be FLD double ptr [0xa04eb8] */
    c->eip = 0x4ec6c4u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec6c4 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec6c9(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04eb0u));  /* 004ec6c9 FLD double ptr [0xa04eb0] */
    c->eip = 0x4ec6cfu; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec6cf JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec6d4(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04ea8u));  /* 004ec6d4 FLD double ptr [0xa04ea8] */
    c->eip = 0x4ec6dau; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec6da JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec6df(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa048d0u));  /* 004ec6df FLD double ptr [0xa048d0] */
    c->eip = 0x4ec6e5u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec6e5 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec6ea(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04ea0u));  /* 004ec6ea FLD double ptr [0xa04ea0] */
    c->eip = 0x4ec6f0u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec6f0 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec6f5(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e98u));  /* 004ec6f5 FLD double ptr [0xa04e98] */
    c->eip = 0x4ec6fbu; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec6fb JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec700(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e90u));  /* 004ec700 FLD double ptr [0xa04e90] */
    c->eip = 0x4ec706u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec706 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec70b(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e88u));  /* 004ec70b FLD double ptr [0xa04e88] */
    c->eip = 0x4ec711u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec711 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec716(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e80u));  /* 004ec716 FLD double ptr [0xa04e80] */
    c->eip = 0x4ec71cu; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec71c JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec721(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e78u));  /* 004ec721 FLD double ptr [0xa04e78] */
    c->eip = 0x4ec727u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec727 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec72c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e70u));  /* 004ec72c FLD double ptr [0xa04e70] */
    c->eip = 0x4ec732u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec732 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec734(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e68u));  /* 004ec734 FLD double ptr [0xa04e68] */
    c->eip = 0x4ec73au; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec73a JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec73c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e60u));  /* 004ec73c FLD double ptr [0xa04e60] */
    c->eip = 0x4ec742u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec742 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec744(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e58u));  /* 004ec744 FLD double ptr [0xa04e58] */
    c->eip = 0x4ec74au; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec74a JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec74c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e50u));  /* 004ec74c FLD double ptr [0xa04e50] */
    c->eip = 0x4ec752u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec752 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec754(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e48u));  /* 004ec754 FLD double ptr [0xa04e48] */
    c->eip = 0x4ec75au; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec75a JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec75c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e40u));  /* 004ec75c FLD double ptr [0xa04e40] */
    c->eip = 0x4ec762u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec762 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec764(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e38u));  /* 004ec764 FLD double ptr [0xa04e38] */
    c->eip = 0x4ec76au; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec76a JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec76c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e30u));  /* 004ec76c FLD double ptr [0xa04e30] */
    c->eip = 0x4ec772u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec772 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec774(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e28u));  /* 004ec774 FLD double ptr [0xa04e28] */
    c->eip = 0x4ec77au; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec77a JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec77c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e20u));  /* 004ec77c FLD double ptr [0xa04e20] */
    c->eip = 0x4ec782u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec782 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec784(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e18u));  /* 004ec784 FLD double ptr [0xa04e18] */
    c->eip = 0x4ec78au; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec78a JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec78c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e10u));  /* 004ec78c FLD double ptr [0xa04e10] */
    c->eip = 0x4ec792u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec792 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec794(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e08u));  /* 004ec794 FLD double ptr [0xa04e08] */
    c->eip = 0x4ec79au; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec79a JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec79c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e00u));  /* 004ec79c FLD double ptr [0xa04e00] */
    c->eip = 0x4ec7a2u; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec7a2 JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec7a4(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04df8u));  /* 004ec7a4 FLD double ptr [0xa04df8] */
    c->eip = 0x4ec7aau; recomp_jump(c, 0x4ec7b2u); return;  /* 004ec7aa JMP 0x4ec7b2 */
}
__attribute__((noinline)) void fn_004ec7ac(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04bd8u));  /* 004ec7ac FLD double ptr [0xa04bd8] */
    c->eip = 0x4ec7acu; recomp_jump(c, 0x4ec7b2u); return;
}
__attribute__((noinline)) void fn_004ec7b2(X86 *RECOMP_CTX c) {
    {   /* 004ec7b2 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec7b2u; recomp_jump(c, 0x4ec7b4u); return;
}
__attribute__((noinline)) void fn_004ec7b4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec7b4 MOV AL,byte ptr [0xadb894] */
    {   /* 004ec7b9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec7bbu; recomp_jump(c, 0x4ec7d2u); return; }  /* 004ec7bb JE 0x4ec7d2 */
    c->eip = 0x4ec7bbu; recomp_jump(c, 0x4ec7bdu); return;
}
__attribute__((noinline)) void fn_004ec7bd(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 004ec7bd FLD double ptr [ESI] */
    {   /* 004ec7bf SUB ESP,0x8 */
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
    {   /* 004ec7c2 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec7c5 PUSH 0xa04ddc */
        uint32_t v_ = 0xa04ddcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec7ca CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec7cfu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec7cau; recomp_jump(c, 0x4ec7cfu); return;
}
__attribute__((noinline)) void fn_004ec7cf(X86 *RECOMP_CTX c) {
    {   /* 004ec7cf ADD ESP,0xc */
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
    c->eip = 0x4ec7cfu; recomp_jump(c, 0x4ec7d2u); return;
}
__attribute__((noinline)) void fn_004ec7d2(X86 *RECOMP_CTX c) {
    {   /* 004ec7d2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec7d3 MOV AL,0x1 */
    {   /* 004ec7d5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec7d6 RET */
}
__attribute__((noinline)) void fn_004ec860(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec860 FLD double ptr [0x9fb158] */
    {   /* 004ec866 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ec867 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ec86b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ec86d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ec86e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ec872 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ec874u; recomp_jump(c, 0x4ec897u); return; }  /* 004ec874 JE 0x4ec897 */
    c->eip = 0x4ec874u; recomp_jump(c, 0x4ec876u); return;
}
__attribute__((noinline)) void fn_004ec876(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ec876 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec878 MOV ECX,ESI */
    {   /* 004ec87a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec880u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec87au; recomp_jump(c, 0x4ec880u); return;
}
__attribute__((noinline)) void fn_004ec880(X86 *RECOMP_CTX c) {
    {   /* 004ec880 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec882u; recomp_jump(c, 0x4ec897u); return; }  /* 004ec882 JE 0x4ec897 */
    c->eip = 0x4ec882u; recomp_jump(c, 0x4ec884u); return;
}
__attribute__((noinline)) void fn_004ec884(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ec884 MOV ECX,ESI */
    {   /* 004ec886 CALL 0x5d4af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec88bu);
        recomp_call(c, 0x5d4af0u);
    }
    c->eip = 0x4ec886u; recomp_jump(c, 0x4ec88bu); return;
}
__attribute__((noinline)) void fn_004ec88b(X86 *RECOMP_CTX c) {
    {   /* 004ec88b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec88du; recomp_jump(c, 0x4ec897u); return; }  /* 004ec88d JE 0x4ec897 */
    c->eip = 0x4ec88du; recomp_jump(c, 0x4ec88fu); return;
}
__attribute__((noinline)) void fn_004ec88f(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ec88f FLD double ptr [0x9ebfb8] */
    {   /* 004ec895 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec895u; recomp_jump(c, 0x4ec897u); return;
}
__attribute__((noinline)) void fn_004ec897(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec897 MOV AL,byte ptr [0xadb894] */
    {   /* 004ec89c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec89eu; recomp_jump(c, 0x4ec8b5u); return; }  /* 004ec89e JE 0x4ec8b5 */
    c->eip = 0x4ec89eu; recomp_jump(c, 0x4ec8a0u); return;
}
__attribute__((noinline)) void fn_004ec8a0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ec8a0 FLD double ptr [EDI] */
    {   /* 004ec8a2 SUB ESP,0x8 */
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
    {   /* 004ec8a5 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec8a8 PUSH 0xa04ed8 */
        uint32_t v_ = 0xa04ed8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec8ad CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec8b2u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec8adu; recomp_jump(c, 0x4ec8b2u); return;
}
__attribute__((noinline)) void fn_004ec8b2(X86 *RECOMP_CTX c) {
    {   /* 004ec8b2 ADD ESP,0xc */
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
    c->eip = 0x4ec8b2u; recomp_jump(c, 0x4ec8b5u); return;
}
__attribute__((noinline)) void fn_004ec8b5(X86 *RECOMP_CTX c) {
    {   /* 004ec8b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec8b6 MOV AL,0x1 */
    {   /* 004ec8b8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec8b9 RET */
}
__attribute__((noinline)) void fn_004ec8c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 004ec8c0 MOV ECX,dword ptr [ESP + 0x4] */
    fpush(c, rdf64(0x9fb158u));  /* 004ec8c4 FLD double ptr [0x9fb158] */
    {   /* 004ec8ca TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ec8cc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ec8cd MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004ec8d1 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ec8d3u; recomp_jump(c, 0x4ec8f4u); return; }  /* 004ec8d3 JE 0x4ec8f4 */
    c->eip = 0x4ec8d3u; recomp_jump(c, 0x4ec8d5u); return;
}
__attribute__((noinline)) void fn_004ec8d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 004ec8d5 MOV EAX,dword ptr [ECX] */
    {   /* 004ec8d7 CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec8ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec8d7u; recomp_jump(c, 0x4ec8ddu); return;
}
__attribute__((noinline)) void fn_004ec8dd(X86 *RECOMP_CTX c) {
    {   /* 004ec8dd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec8dfu; recomp_jump(c, 0x4ec8f4u); return; }  /* 004ec8df JE 0x4ec8f4 */
    c->eip = 0x4ec8dfu; recomp_jump(c, 0x4ec8e1u); return;
}
__attribute__((noinline)) void fn_004ec8e1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ec8e1 MOV ECX,EAX */
    {   /* 004ec8e3 CALL 0x46bd60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec8e8u);
        recomp_call(c, 0x46bd60u);
    }
    c->eip = 0x4ec8e3u; recomp_jump(c, 0x4ec8e8u); return;
}
__attribute__((noinline)) void fn_004ec8e8(X86 *RECOMP_CTX c) {
    {   /* 004ec8e8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ec8eau; recomp_jump(c, 0x4ec8f4u); return; }  /* 004ec8ea JNE 0x4ec8f4 */
    c->eip = 0x4ec8eau; recomp_jump(c, 0x4ec8ecu); return;
}
__attribute__((noinline)) void fn_004ec8ec(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ec8ec FLD double ptr [0x9ebfb8] */
    {   /* 004ec8f2 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec8f2u; recomp_jump(c, 0x4ec8f4u); return;
}
__attribute__((noinline)) void fn_004ec8f4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec8f4 MOV AL,byte ptr [0xadb894] */
    {   /* 004ec8f9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec8fbu; recomp_jump(c, 0x4ec912u); return; }  /* 004ec8fb JE 0x4ec912 */
    c->eip = 0x4ec8fbu; recomp_jump(c, 0x4ec8fdu); return;
}
__attribute__((noinline)) void fn_004ec8fd(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 004ec8fd FLD double ptr [ESI] */
    {   /* 004ec8ff SUB ESP,0x8 */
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
    {   /* 004ec902 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec905 PUSH 0xa04eec */
        uint32_t v_ = 0xa04eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec90a CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec90fu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec90au; recomp_jump(c, 0x4ec90fu); return;
}
__attribute__((noinline)) void fn_004ec90f(X86 *RECOMP_CTX c) {
    {   /* 004ec90f ADD ESP,0xc */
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
    c->eip = 0x4ec90fu; recomp_jump(c, 0x4ec912u); return;
}
__attribute__((noinline)) void fn_004ec912(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec912 MOV AL,0x1 */
    {   /* 004ec914 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec915 RET */
}
__attribute__((noinline)) void fn_004ec920(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 004ec920 MOV EAX,dword ptr [ESP + 0x8] */
    fpush(c, rdf64(0x9fb158u));  /* 004ec924 FLD double ptr [0x9fb158] */
    {   /* 004ec92a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 004ec92b MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 004ec92f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec930 FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec932 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ec934 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec936u; recomp_jump(c, 0x4ec948u); return; }  /* 004ec936 JE 0x4ec948 */
    c->eip = 0x4ec936u; recomp_jump(c, 0x4ec938u); return;
}
__attribute__((noinline)) void fn_004ec938(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x4u)));  /* 004ec938 MOVZX ECX,byte ptr [EAX + 0x4] */
    {   /* 004ec93c CMP ECX,0x31 */
        uint32_t a_ = c->r[1], b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4ec93fu; recomp_jump(c, 0x4ec948u); return; }  /* 004ec93f JL 0x4ec948 */
    c->eip = 0x4ec93fu; recomp_jump(c, 0x4ec941u); return;
}
__attribute__((noinline)) void fn_004ec941(X86 *RECOMP_CTX c) {
    {   /* 004ec941 CMP ECX,0x33 */
        uint32_t a_ = c->r[1], b_ = 0x33u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4ec944u; recomp_jump(c, 0x4ec948u); return; }  /* 004ec944 JG 0x4ec948 */
    c->eip = 0x4ec944u; recomp_jump(c, 0x4ec946u); return;
}
__attribute__((noinline)) void fn_004ec946(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004ec946 MOV EDI,EAX */
    c->eip = 0x4ec946u; recomp_jump(c, 0x4ec948u); return;
}
__attribute__((noinline)) void fn_004ec948(X86 *RECOMP_CTX c) {
    {   /* 004ec948 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004ec949 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 004ec94d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec94fu; recomp_jump(c, 0x4ec997u); return; }  /* 004ec94f JE 0x4ec997 */
    c->eip = 0x4ec94fu; recomp_jump(c, 0x4ec951u); return;
}
__attribute__((noinline)) void fn_004ec951(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ec951 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec953 MOV ECX,ESI */
    {   /* 004ec955 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec95bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec955u; recomp_jump(c, 0x4ec95bu); return;
}
__attribute__((noinline)) void fn_004ec95b(X86 *RECOMP_CTX c) {
    {   /* 004ec95b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec95du; recomp_jump(c, 0x4ec997u); return; }  /* 004ec95d JE 0x4ec997 */
    c->eip = 0x4ec95du; recomp_jump(c, 0x4ec95fu); return;
}
__attribute__((noinline)) void fn_004ec95f(X86 *RECOMP_CTX c) {
    {   /* 004ec95f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec961u; recomp_jump(c, 0x4ec997u); return; }  /* 004ec961 JE 0x4ec997 */
    c->eip = 0x4ec961u; recomp_jump(c, 0x4ec963u); return;
}
__attribute__((noinline)) void fn_004ec963(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004ec963 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 004ec967 CMP EAX,-0x1 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x4ec96au; recomp_jump(c, 0x4ec978u); return; }  /* 004ec96a JLE 0x4ec978 */
    c->eip = 0x4ec96au; recomp_jump(c, 0x4ec96cu); return;
}
__attribute__((noinline)) void fn_004ec96c(X86 *RECOMP_CTX c) {
    {   /* 004ec96c CMP EAX,0x6 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4ec96fu; recomp_jump(c, 0x4ec978u); return; }  /* 004ec96f JGE 0x4ec978 */
    c->eip = 0x4ec96fu; recomp_jump(c, 0x4ec971u); return;
}
__attribute__((noinline)) void fn_004ec971(X86 *RECOMP_CTX c) {
    {   /* 004ec971 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec973 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec975 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4ec976u; recomp_jump(c, 0x4ec97eu); return;  /* 004ec976 JMP 0x4ec97e */
}
__attribute__((noinline)) void fn_004ec978(X86 *RECOMP_CTX c) {
    {   /* 004ec978 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec97a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec97c PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4ec97cu; recomp_jump(c, 0x4ec97eu); return;
}
__attribute__((noinline)) void fn_004ec97e(X86 *RECOMP_CTX c) {
    {   /* 004ec97e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec97f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 004ec980 MOV ECX,0xae4c60 */
    {   /* 004ec985 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec986 CALL 0x6602c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec98bu);
        recomp_call(c, 0x6602c0u);
    }
    c->eip = 0x4ec986u; recomp_jump(c, 0x4ec98bu); return;
}
__attribute__((noinline)) void fn_004ec98b(X86 *RECOMP_CTX c) {
    {   /* 004ec98b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec98du; recomp_jump(c, 0x4ec997u); return; }  /* 004ec98d JE 0x4ec997 */
    c->eip = 0x4ec98du; recomp_jump(c, 0x4ec98fu); return;
}
__attribute__((noinline)) void fn_004ec98f(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ec98f FLD double ptr [0x9ebfb8] */
    {   /* 004ec995 FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec995u; recomp_jump(c, 0x4ec997u); return;
}
__attribute__((noinline)) void fn_004ec997(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec997 MOV AL,byte ptr [0xadb894] */
    {   /* 004ec99c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ec99e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4ec99fu; recomp_jump(c, 0x4ec9b6u); return; }  /* 004ec99f JE 0x4ec9b6 */
    c->eip = 0x4ec99fu; recomp_jump(c, 0x4ec9a1u); return;
}
__attribute__((noinline)) void fn_004ec9a1(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[3]));  /* 004ec9a1 FLD double ptr [EBX] */
    {   /* 004ec9a3 SUB ESP,0x8 */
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
    {   /* 004ec9a6 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ec9a9 PUSH 0xa04f08 */
        uint32_t v_ = 0xa04f08u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ec9ae CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ec9b3u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ec9aeu; recomp_jump(c, 0x4ec9b3u); return;
}
__attribute__((noinline)) void fn_004ec9b3(X86 *RECOMP_CTX c) {
    {   /* 004ec9b3 ADD ESP,0xc */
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
    c->eip = 0x4ec9b3u; recomp_jump(c, 0x4ec9b6u); return;
}
__attribute__((noinline)) void fn_004ec9b6(X86 *RECOMP_CTX c) {
    {   /* 004ec9b6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ec9b7 MOV AL,0x1 */
    {   /* 004ec9b9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ec9ba RET */
}
__attribute__((noinline)) void fn_004ec9c0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ec9c0 FLD double ptr [0x9fb158] */
    {   /* 004ec9c6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ec9c7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ec9cb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ec9cd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ec9ce MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ec9d2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ec9d4u; recomp_jump(c, 0x4ec9f0u); return; }  /* 004ec9d4 JE 0x4ec9f0 */
    c->eip = 0x4ec9d4u; recomp_jump(c, 0x4ec9d6u); return;
}
__attribute__((noinline)) void fn_004ec9d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ec9d6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec9d8 MOV ECX,ESI */
    {   /* 004ec9da CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec9e0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec9dau; recomp_jump(c, 0x4ec9e0u); return;
}
__attribute__((noinline)) void fn_004ec9e0(X86 *RECOMP_CTX c) {
    {   /* 004ec9e0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec9e2u; recomp_jump(c, 0x4ec9f0u); return; }  /* 004ec9e2 JE 0x4ec9f0 */
    c->eip = 0x4ec9e2u; recomp_jump(c, 0x4ec9e4u); return;
}
__attribute__((noinline)) void fn_004ec9e4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ec9e4 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ec9e6 MOV ECX,ESI */
    {   /* 004ec9e8 CALL dword ptr [EDX + 0x250] */
        uint32_t t_ = rd32((c->r[2] + 0x250u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ec9eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ec9e8u; recomp_jump(c, 0x4ec9eeu); return;
}
__attribute__((noinline)) void fn_004ec9ee(X86 *RECOMP_CTX c) {
    {   /* 004ec9ee FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ec9eeu; recomp_jump(c, 0x4ec9f0u); return;
}
__attribute__((noinline)) void fn_004ec9f0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ec9f0 MOV AL,byte ptr [0xadb894] */
    {   /* 004ec9f5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ec9f7u; recomp_jump(c, 0x4eca0eu); return; }  /* 004ec9f7 JE 0x4eca0e */
    c->eip = 0x4ec9f7u; recomp_jump(c, 0x4ec9f9u); return;
}
__attribute__((noinline)) void fn_004ec9f9(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ec9f9 FLD double ptr [EDI] */
    {   /* 004ec9fb SUB ESP,0x8 */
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
    {   /* 004ec9fe FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004eca01 PUSH 0xa04f1c */
        uint32_t v_ = 0xa04f1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eca06 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eca0bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eca06u; recomp_jump(c, 0x4eca0bu); return;
}
__attribute__((noinline)) void fn_004eca0b(X86 *RECOMP_CTX c) {
    {   /* 004eca0b ADD ESP,0xc */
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
    c->eip = 0x4eca0bu; recomp_jump(c, 0x4eca0eu); return;
}
__attribute__((noinline)) void fn_004eca0e(X86 *RECOMP_CTX c) {
    {   /* 004eca0e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eca0f MOV AL,0x1 */
    {   /* 004eca11 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eca12 RET */
}
__attribute__((noinline)) void fn_004eca20(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eca20 FLD double ptr [0x9fb158] */
    {   /* 004eca26 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004eca27 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004eca2b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004eca2d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004eca2e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004eca32 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4eca34u; recomp_jump(c, 0x4eca71u); return; }  /* 004eca34 JE 0x4eca71 */
    c->eip = 0x4eca34u; recomp_jump(c, 0x4eca36u); return;
}
__attribute__((noinline)) void fn_004eca36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004eca36 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004eca38 MOV ECX,ESI */
    {   /* 004eca3a CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eca40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eca3au; recomp_jump(c, 0x4eca40u); return;
}
__attribute__((noinline)) void fn_004eca40(X86 *RECOMP_CTX c) {
    {   /* 004eca40 CMP byte ptr [EAX + 0x4],0x23 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x23u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eca44u; recomp_jump(c, 0x4eca71u); return; }  /* 004eca44 JNE 0x4eca71 */
    c->eip = 0x4eca44u; recomp_jump(c, 0x4eca46u); return;
}
__attribute__((noinline)) void fn_004eca46(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004eca46 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004eca48 MOV ECX,ESI */
    {   /* 004eca4a CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eca50u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eca4au; recomp_jump(c, 0x4eca50u); return;
}
__attribute__((noinline)) void fn_004eca50(X86 *RECOMP_CTX c) {
    {   /* 004eca50 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eca52u; recomp_jump(c, 0x4eca71u); return; }  /* 004eca52 JE 0x4eca71 */
    c->eip = 0x4eca52u; recomp_jump(c, 0x4eca54u); return;
}
__attribute__((noinline)) void fn_004eca54(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x104u));  /* 004eca54 MOV EAX,dword ptr [EAX + 0x104] */
    {   /* 004eca5a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eca5cu; recomp_jump(c, 0x4eca71u); return; }  /* 004eca5c JE 0x4eca71 */
    c->eip = 0x4eca5cu; recomp_jump(c, 0x4eca5eu); return;
}
__attribute__((noinline)) void fn_004eca5e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004eca5e MOV ECX,EAX */
    {   /* 004eca60 CALL 0x511710 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eca65u);
        recomp_call(c, 0x511710u);
    }
    c->eip = 0x4eca60u; recomp_jump(c, 0x4eca65u); return;
}
__attribute__((noinline)) void fn_004eca65(X86 *RECOMP_CTX c) {
    {   /* 004eca65 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eca67u; recomp_jump(c, 0x4eca71u); return; }  /* 004eca67 JE 0x4eca71 */
    c->eip = 0x4eca67u; recomp_jump(c, 0x4eca69u); return;
}
__attribute__((noinline)) void fn_004eca69(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004eca69 FLD double ptr [0x9ebfb8] */
    {   /* 004eca6f FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4eca6fu; recomp_jump(c, 0x4eca71u); return;
}
__attribute__((noinline)) void fn_004eca71(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eca71 MOV AL,byte ptr [0xadb894] */
    {   /* 004eca76 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eca78u; recomp_jump(c, 0x4eca8fu); return; }  /* 004eca78 JE 0x4eca8f */
    c->eip = 0x4eca78u; recomp_jump(c, 0x4eca7au); return;
}
__attribute__((noinline)) void fn_004eca7a(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004eca7a FLD double ptr [EDI] */
    {   /* 004eca7c SUB ESP,0x8 */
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
    {   /* 004eca7f FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004eca82 PUSH 0xa04f38 */
        uint32_t v_ = 0xa04f38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eca87 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eca8cu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eca87u; recomp_jump(c, 0x4eca8cu); return;
}
__attribute__((noinline)) void fn_004eca8c(X86 *RECOMP_CTX c) {
    {   /* 004eca8c ADD ESP,0xc */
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
    c->eip = 0x4eca8cu; recomp_jump(c, 0x4eca8fu); return;
}
__attribute__((noinline)) void fn_004eca8f(X86 *RECOMP_CTX c) {
    {   /* 004eca8f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eca90 MOV AL,0x1 */
    {   /* 004eca92 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eca93 RET */
}
__attribute__((noinline)) void fn_004ecaa0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ecaa0 FLD double ptr [0x9fb158] */
    {   /* 004ecaa6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ecaa7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ecaab TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ecaad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ecaae MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ecab2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ecab4u; recomp_jump(c, 0x4ecaf4u); return; }  /* 004ecab4 JE 0x4ecaf4 */
    c->eip = 0x4ecab4u; recomp_jump(c, 0x4ecab6u); return;
}
__attribute__((noinline)) void fn_004ecab6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ecab6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ecab8 MOV ECX,ESI */
    {   /* 004ecaba CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ecac0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ecabau; recomp_jump(c, 0x4ecac0u); return;
}
__attribute__((noinline)) void fn_004ecac0(X86 *RECOMP_CTX c) {
    {   /* 004ecac0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecac2u; recomp_jump(c, 0x4ecaf4u); return; }  /* 004ecac2 JE 0x4ecaf4 */
    c->eip = 0x4ecac2u; recomp_jump(c, 0x4ecac4u); return;
}
__attribute__((noinline)) void fn_004ecac4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ecac4 MOV ECX,ESI */
    {   /* 004ecac6 CALL 0x5d3470 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecacbu);
        recomp_call(c, 0x5d3470u);
    }
    c->eip = 0x4ecac6u; recomp_jump(c, 0x4ecacbu); return;
}
__attribute__((noinline)) void fn_004ecacb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ecacb MOV EDX,dword ptr [ESI] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004ecacd MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 004ecad1 FILD dword ptr [ESP + 0x18] */
    c->r[1] = c->r[6];  /* 004ecad5 MOV ECX,ESI */
    {   /* 004ecad7 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004ecadb CALL dword ptr [EDX + 0x250] */
        uint32_t t_ = rd32((c->r[2] + 0x250u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ecae1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ecadbu; recomp_jump(c, 0x4ecae1u); return;
}
__attribute__((noinline)) void fn_004ecae1(X86 *RECOMP_CTX c) {
    {   /* 004ecae1 FCOMP float ptr [ESP + 0x18] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x18u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ecae5 FNSTSW AX */
    {   /* 004ecae7 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x4ecaeau; recomp_jump(c, 0x4ecaf4u); return; }  /* 004ecaea JP 0x4ecaf4 */
    c->eip = 0x4ecaeau; recomp_jump(c, 0x4ecaecu); return;
}
__attribute__((noinline)) void fn_004ecaec(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ecaec FLD double ptr [0x9ebfb8] */
    {   /* 004ecaf2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ecaf2u; recomp_jump(c, 0x4ecaf4u); return;
}
__attribute__((noinline)) void fn_004ecaf4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ecaf4 MOV AL,byte ptr [0xadb894] */
    {   /* 004ecaf9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecafbu; recomp_jump(c, 0x4ecb12u); return; }  /* 004ecafb JE 0x4ecb12 */
    c->eip = 0x4ecafbu; recomp_jump(c, 0x4ecafdu); return;
}
__attribute__((noinline)) void fn_004ecafd(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ecafd FLD double ptr [EDI] */
    {   /* 004ecaff SUB ESP,0x8 */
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
    {   /* 004ecb02 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ecb05 PUSH 0xa04f4c */
        uint32_t v_ = 0xa04f4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ecb0a CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecb0fu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ecb0au; recomp_jump(c, 0x4ecb0fu); return;
}
__attribute__((noinline)) void fn_004ecb0f(X86 *RECOMP_CTX c) {
    {   /* 004ecb0f ADD ESP,0xc */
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
    c->eip = 0x4ecb0fu; recomp_jump(c, 0x4ecb12u); return;
}
__attribute__((noinline)) void fn_004ecb12(X86 *RECOMP_CTX c) {
    {   /* 004ecb12 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ecb13 MOV AL,0x1 */
    {   /* 004ecb15 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ecb16 RET */
}
__attribute__((noinline)) void fn_004ecb20(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ecb20 FLD double ptr [0x9fb158] */
    {   /* 004ecb26 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ecb27 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ecb2b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ecb2d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ecb2e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ecb32 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ecb34u; recomp_jump(c, 0x4ecb57u); return; }  /* 004ecb34 JE 0x4ecb57 */
    c->eip = 0x4ecb34u; recomp_jump(c, 0x4ecb36u); return;
}
__attribute__((noinline)) void fn_004ecb36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ecb36 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ecb38 MOV ECX,ESI */
    {   /* 004ecb3a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ecb40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ecb3au; recomp_jump(c, 0x4ecb40u); return;
}
__attribute__((noinline)) void fn_004ecb40(X86 *RECOMP_CTX c) {
    {   /* 004ecb40 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecb42u; recomp_jump(c, 0x4ecb57u); return; }  /* 004ecb42 JE 0x4ecb57 */
    c->eip = 0x4ecb42u; recomp_jump(c, 0x4ecb44u); return;
}
__attribute__((noinline)) void fn_004ecb44(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ecb44 MOV ECX,ESI */
    {   /* 004ecb46 CALL 0x5d4ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecb4bu);
        recomp_call(c, 0x5d4ca0u);
    }
    c->eip = 0x4ecb46u; recomp_jump(c, 0x4ecb4bu); return;
}
__attribute__((noinline)) void fn_004ecb4b(X86 *RECOMP_CTX c) {
    {   /* 004ecb4b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecb4du; recomp_jump(c, 0x4ecb57u); return; }  /* 004ecb4d JE 0x4ecb57 */
    c->eip = 0x4ecb4du; recomp_jump(c, 0x4ecb4fu); return;
}
__attribute__((noinline)) void fn_004ecb4f(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ecb4f FLD double ptr [0x9ebfb8] */
    {   /* 004ecb55 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ecb55u; recomp_jump(c, 0x4ecb57u); return;
}
__attribute__((noinline)) void fn_004ecb57(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ecb57 MOV AL,byte ptr [0xadb894] */
    {   /* 004ecb5c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecb5eu; recomp_jump(c, 0x4ecb75u); return; }  /* 004ecb5e JE 0x4ecb75 */
    c->eip = 0x4ecb5eu; recomp_jump(c, 0x4ecb60u); return;
}
__attribute__((noinline)) void fn_004ecb60(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ecb60 FLD double ptr [EDI] */
    {   /* 004ecb62 SUB ESP,0x8 */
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
    {   /* 004ecb65 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ecb68 PUSH 0xa04f68 */
        uint32_t v_ = 0xa04f68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ecb6d CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecb72u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ecb6du; recomp_jump(c, 0x4ecb72u); return;
}
__attribute__((noinline)) void fn_004ecb72(X86 *RECOMP_CTX c) {
    {   /* 004ecb72 ADD ESP,0xc */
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
    c->eip = 0x4ecb72u; recomp_jump(c, 0x4ecb75u); return;
}
__attribute__((noinline)) void fn_004ecb75(X86 *RECOMP_CTX c) {
    {   /* 004ecb75 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ecb76 MOV AL,0x1 */
    {   /* 004ecb78 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ecb79 RET */
}
__attribute__((noinline)) void fn_004ecb80(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ecb80 FLD double ptr [0x9fb158] */
    {   /* 004ecb86 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ecb87 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004ecb8b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ecb8c FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 004ecb8e MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 004ecb92 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecb94u; recomp_jump(c, 0x4ecd94u); return; }  /* 004ecb94 JE 0x4ecd94 */
    c->eip = 0x4ecb94u; recomp_jump(c, 0x4ecb9au); return;
}
__attribute__((noinline)) void fn_004ecb9a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004ecb9a MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004ecb9c MOV ECX,EDI */
    {   /* 004ecb9e CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ecba4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ecb9eu; recomp_jump(c, 0x4ecba4u); return;
}
__attribute__((noinline)) void fn_004ecba4(X86 *RECOMP_CTX c) {
    {   /* 004ecba4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecba6u; recomp_jump(c, 0x4ecd94u); return; }  /* 004ecba6 JE 0x4ecd94 */
    c->eip = 0x4ecba6u; recomp_jump(c, 0x4ecbacu); return;
}
__attribute__((noinline)) void fn_004ecbac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 004ecbac MOV EAX,dword ptr [EDI + 0x58] */
    {   /* 004ecbaf TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecbb1u; recomp_jump(c, 0x4ecd94u); return; }  /* 004ecbb1 JE 0x4ecd94 */
    c->eip = 0x4ecbb1u; recomp_jump(c, 0x4ecbb7u); return;
}
__attribute__((noinline)) void fn_004ecbb7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004ecbb7 MOV ECX,EDI */
    {   /* 004ecbb9 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecbbeu);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x4ecbb9u; recomp_jump(c, 0x4ecbbeu); return;
}
__attribute__((noinline)) void fn_004ecbbe(X86 *RECOMP_CTX c) {
    {   /* 004ecbbe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecbc0u; recomp_jump(c, 0x4ecd94u); return; }  /* 004ecbc0 JE 0x4ecd94 */
    c->eip = 0x4ecbc0u; recomp_jump(c, 0x4ecbc6u); return;
}
__attribute__((noinline)) void fn_004ecbc6(X86 *RECOMP_CTX c) {
    {   /* 004ecbc6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[7] + 0x58u));  /* 004ecbc7 MOV EBX,dword ptr [EDI + 0x58] */
    c->r[1] = c->r[7];  /* 004ecbca MOV ECX,EDI */
    {   /* 004ecbcc CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecbd1u);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x4ecbccu; recomp_jump(c, 0x4ecbd1u); return;
}
__attribute__((noinline)) void fn_004ecbd1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 004ecbd1 MOV EDX,dword ptr [EBX] */
    c->r[7] = rd32((c->r[0] + 0x18u));  /* 004ecbd3 MOV EDI,dword ptr [EAX + 0x18] */
    c->r[1] = c->r[3];  /* 004ecbd6 MOV ECX,EBX */
    {   /* 004ecbd8 CALL dword ptr [EDX + 0x17c] */
        uint32_t t_ = rd32((c->r[2] + 0x17cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4ecbdeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ecbd8u; recomp_jump(c, 0x4ecbdeu); return;
}
__attribute__((noinline)) void fn_004ecbde(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] * 4u + 0xac03f8u));  /* 004ecbde MOV ECX,dword ptr [EDI*0x4 + 0xac03f8] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 004ecbe5 MOV EAX,dword ptr [ECX + EAX*0x4] */
    {   /* 004ecbe8 CMP EAX,0x2c */
        uint32_t a_ = c->r[0], b_ = 0x2cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ecbeb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4ecbecu; recomp_jump(c, 0x4ecd8cu); return; }  /* 004ecbec JA 0x4ecd8c */
    c->eip = 0x4ecbecu; recomp_jump(c, 0x4ecbf2u); return;
}
__attribute__((noinline)) void fn_004ecbf2(X86 *RECOMP_CTX c) {
    {   /* 004ecbf2 JMP dword ptr [EAX*0x4 + 0x4ecdb8] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x4ecdb8u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_004ecbf9(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ecbf9 FLD double ptr [0x9fb158] */
    c->eip = 0x4ecbffu; recomp_jump(c, 0x4ecd92u); return;  /* 004ecbff JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc04(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ecc04 FLD double ptr [0x9ebfb8] */
    c->eip = 0x4ecc0au; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc0a JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc0f(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fc1b8u));  /* 004ecc0f FLD double ptr [0x9fc1b8] */
    c->eip = 0x4ecc15u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc15 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc1a(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04db8u));  /* 004ecc1a FLD double ptr [0xa04db8] */
    c->eip = 0x4ecc20u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc20 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc25(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04ed0u));  /* 004ecc25 FLD double ptr [0xa04ed0] */
    c->eip = 0x4ecc2bu; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc2b JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc30(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04ec8u));  /* 004ecc30 FLD double ptr [0xa04ec8] */
    c->eip = 0x4ecc36u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc36 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc3b(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04ec0u));  /* 004ecc3b FLD double ptr [0xa04ec0] */
    c->eip = 0x4ecc41u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc41 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc46(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04eb8u));  /* 004ecc46 FLD double ptr [0xa04eb8] */
    c->eip = 0x4ecc4cu; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc4c JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc51(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04eb0u));  /* 004ecc51 FLD double ptr [0xa04eb0] */
    c->eip = 0x4ecc57u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc57 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc5c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04ea8u));  /* 004ecc5c FLD double ptr [0xa04ea8] */
    c->eip = 0x4ecc62u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc62 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc67(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa048d0u));  /* 004ecc67 FLD double ptr [0xa048d0] */
    c->eip = 0x4ecc6du; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc6d JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc72(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04ea0u));  /* 004ecc72 FLD double ptr [0xa04ea0] */
    c->eip = 0x4ecc78u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc78 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc7d(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e98u));  /* 004ecc7d FLD double ptr [0xa04e98] */
    c->eip = 0x4ecc83u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc83 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc88(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e90u));  /* 004ecc88 FLD double ptr [0xa04e90] */
    c->eip = 0x4ecc8eu; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc8e JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc93(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e88u));  /* 004ecc93 FLD double ptr [0xa04e88] */
    c->eip = 0x4ecc99u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecc99 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecc9e(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e80u));  /* 004ecc9e FLD double ptr [0xa04e80] */
    c->eip = 0x4ecca4u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecca4 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecca9(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e78u));  /* 004ecca9 FLD double ptr [0xa04e78] */
    c->eip = 0x4eccafu; recomp_jump(c, 0x4ecd92u); return;  /* 004eccaf JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004eccb4(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e70u));  /* 004eccb4 FLD double ptr [0xa04e70] */
    c->eip = 0x4eccbau; recomp_jump(c, 0x4ecd92u); return;  /* 004eccba JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004eccbf(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e68u));  /* 004eccbf FLD double ptr [0xa04e68] */
    c->eip = 0x4eccc5u; recomp_jump(c, 0x4ecd92u); return;  /* 004eccc5 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004eccca(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e60u));  /* 004eccca FLD double ptr [0xa04e60] */
    c->eip = 0x4eccd0u; recomp_jump(c, 0x4ecd92u); return;  /* 004eccd0 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004eccd5(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e58u));  /* 004eccd5 FLD double ptr [0xa04e58] */
    c->eip = 0x4eccdbu; recomp_jump(c, 0x4ecd92u); return;  /* 004eccdb JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecce0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e50u));  /* 004ecce0 FLD double ptr [0xa04e50] */
    c->eip = 0x4ecce6u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecce6 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecceb(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e48u));  /* 004ecceb FLD double ptr [0xa04e48] */
    c->eip = 0x4eccf1u; recomp_jump(c, 0x4ecd92u); return;  /* 004eccf1 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004eccf6(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e40u));  /* 004eccf6 FLD double ptr [0xa04e40] */
    c->eip = 0x4eccfcu; recomp_jump(c, 0x4ecd92u); return;  /* 004eccfc JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd01(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e38u));  /* 004ecd01 FLD double ptr [0xa04e38] */
    c->eip = 0x4ecd07u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd07 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd0c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e30u));  /* 004ecd0c FLD double ptr [0xa04e30] */
    c->eip = 0x4ecd12u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd12 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd14(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e28u));  /* 004ecd14 FLD double ptr [0xa04e28] */
    c->eip = 0x4ecd1au; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd1a JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd1c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e20u));  /* 004ecd1c FLD double ptr [0xa04e20] */
    c->eip = 0x4ecd22u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd22 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd24(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e18u));  /* 004ecd24 FLD double ptr [0xa04e18] */
    c->eip = 0x4ecd2au; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd2a JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd2c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e10u));  /* 004ecd2c FLD double ptr [0xa04e10] */
    c->eip = 0x4ecd32u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd32 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd34(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e08u));  /* 004ecd34 FLD double ptr [0xa04e08] */
    c->eip = 0x4ecd3au; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd3a JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd3c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04e00u));  /* 004ecd3c FLD double ptr [0xa04e00] */
    c->eip = 0x4ecd42u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd42 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd44(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04df8u));  /* 004ecd44 FLD double ptr [0xa04df8] */
    c->eip = 0x4ecd4au; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd4a JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd4c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04fc8u));  /* 004ecd4c FLD double ptr [0xa04fc8] */
    c->eip = 0x4ecd52u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd52 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd54(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04fc0u));  /* 004ecd54 FLD double ptr [0xa04fc0] */
    c->eip = 0x4ecd5au; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd5a JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd5c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04fb8u));  /* 004ecd5c FLD double ptr [0xa04fb8] */
    c->eip = 0x4ecd62u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd62 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd64(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04fb0u));  /* 004ecd64 FLD double ptr [0xa04fb0] */
    c->eip = 0x4ecd6au; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd6a JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd6c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04fa8u));  /* 004ecd6c FLD double ptr [0xa04fa8] */
    c->eip = 0x4ecd72u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd72 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd74(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04fa0u));  /* 004ecd74 FLD double ptr [0xa04fa0] */
    c->eip = 0x4ecd7au; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd7a JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd7c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04f98u));  /* 004ecd7c FLD double ptr [0xa04f98] */
    c->eip = 0x4ecd82u; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd82 JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd84(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04f90u));  /* 004ecd84 FLD double ptr [0xa04f90] */
    c->eip = 0x4ecd8au; recomp_jump(c, 0x4ecd92u); return;  /* 004ecd8a JMP 0x4ecd92 */
}
__attribute__((noinline)) void fn_004ecd8c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04bd8u));  /* 004ecd8c FLD double ptr [0xa04bd8] */
    c->eip = 0x4ecd8cu; recomp_jump(c, 0x4ecd92u); return;
}
__attribute__((noinline)) void fn_004ecd92(X86 *RECOMP_CTX c) {
    {   /* 004ecd92 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ecd92u; recomp_jump(c, 0x4ecd94u); return;
}
__attribute__((noinline)) void fn_004ecd94(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ecd94 MOV AL,byte ptr [0xadb894] */
    {   /* 004ecd99 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecd9bu; recomp_jump(c, 0x4ecdb2u); return; }  /* 004ecd9b JE 0x4ecdb2 */
    c->eip = 0x4ecd9bu; recomp_jump(c, 0x4ecd9du); return;
}
__attribute__((noinline)) void fn_004ecd9d(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 004ecd9d FLD double ptr [ESI] */
    {   /* 004ecd9f SUB ESP,0x8 */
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
    {   /* 004ecda2 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ecda5 PUSH 0xa04f7c */
        uint32_t v_ = 0xa04f7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ecdaa CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecdafu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ecdaau; recomp_jump(c, 0x4ecdafu); return;
}
__attribute__((noinline)) void fn_004ecdaf(X86 *RECOMP_CTX c) {
    {   /* 004ecdaf ADD ESP,0xc */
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
    c->eip = 0x4ecdafu; recomp_jump(c, 0x4ecdb2u); return;
}
__attribute__((noinline)) void fn_004ecdb2(X86 *RECOMP_CTX c) {
    {   /* 004ecdb2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ecdb3 MOV AL,0x1 */
    {   /* 004ecdb5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ecdb6 RET */
}
__attribute__((noinline)) void fn_004ece70(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04bd8u));  /* 004ece70 FLD double ptr [0xa04bd8] */
    {   /* 004ece76 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ece77 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ece7b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ece7d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ece7e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ece82 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ece84u; recomp_jump(c, 0x4eceaau); return; }  /* 004ece84 JE 0x4eceaa */
    c->eip = 0x4ece84u; recomp_jump(c, 0x4ece86u); return;
}
__attribute__((noinline)) void fn_004ece86(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ece86 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ece88 MOV ECX,ESI */
    {   /* 004ece8a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ece90u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ece8au; recomp_jump(c, 0x4ece90u); return;
}
__attribute__((noinline)) void fn_004ece90(X86 *RECOMP_CTX c) {
    {   /* 004ece90 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ece92u; recomp_jump(c, 0x4eceaau); return; }  /* 004ece92 JE 0x4eceaa */
    c->eip = 0x4ece92u; recomp_jump(c, 0x4ece94u); return;
}
__attribute__((noinline)) void fn_004ece94(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ece94 MOV ECX,ESI */
    {   /* 004ece96 CALL 0x5d2030 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ece9bu);
        recomp_call(c, 0x5d2030u);
    }
    c->eip = 0x4ece96u; recomp_jump(c, 0x4ece9bu); return;
}
__attribute__((noinline)) void fn_004ece9b(X86 *RECOMP_CTX c) {
    {   /* 004ece9b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ece9du; recomp_jump(c, 0x4eceaau); return; }  /* 004ece9d JE 0x4eceaa */
    c->eip = 0x4ece9du; recomp_jump(c, 0x4ece9fu); return;
}
__attribute__((noinline)) void fn_004ece9f(X86 *RECOMP_CTX c) {
    {   /* 004ece9f CMP byte ptr [EAX + 0x20],0x11 */
        uint32_t ad_ = (c->r[0] + 0x20u);
        uint32_t a_ = rd8(ad_), b_ = 0x11u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ecea3u; recomp_jump(c, 0x4eceaau); return; }  /* 004ecea3 JNE 0x4eceaa */
    c->eip = 0x4ecea3u; recomp_jump(c, 0x4ecea5u); return;
}
__attribute__((noinline)) void fn_004ecea5(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[0] + 0x40u)));  /* 004ecea5 FILD dword ptr [EAX + 0x40] */
    {   /* 004ecea8 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ecea8u; recomp_jump(c, 0x4eceaau); return;
}
__attribute__((noinline)) void fn_004eceaa(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eceaa MOV AL,byte ptr [0xadb894] */
    {   /* 004eceaf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eceb1u; recomp_jump(c, 0x4ecec8u); return; }  /* 004eceb1 JE 0x4ecec8 */
    c->eip = 0x4eceb1u; recomp_jump(c, 0x4eceb3u); return;
}
__attribute__((noinline)) void fn_004eceb3(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004eceb3 FLD double ptr [EDI] */
    {   /* 004eceb5 SUB ESP,0x8 */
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
    {   /* 004eceb8 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ecebb PUSH 0xa04f7c */
        uint32_t v_ = 0xa04f7cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ecec0 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecec5u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ecec0u; recomp_jump(c, 0x4ecec5u); return;
}
__attribute__((noinline)) void fn_004ecec5(X86 *RECOMP_CTX c) {
    {   /* 004ecec5 ADD ESP,0xc */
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
    c->eip = 0x4ecec5u; recomp_jump(c, 0x4ecec8u); return;
}
__attribute__((noinline)) void fn_004ecec8(X86 *RECOMP_CTX c) {
    {   /* 004ecec8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ecec9 MOV AL,0x1 */
    {   /* 004ececb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ececc RET */
}
__attribute__((noinline)) void fn_004eced0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eced0 FLD double ptr [0x9fb158] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004eced6 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004eceda FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    c->r[0] = rd32(0xad51b0u);  /* 004ecedc MOV EAX,dword ptr [0xad51b0] */
    {   /* 004ecee1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecee3u; recomp_jump(c, 0x4ecf18u); return; }  /* 004ecee3 JE 0x4ecf18 */
    c->eip = 0x4ecee3u; recomp_jump(c, 0x4ecee5u); return;
}
__attribute__((noinline)) void fn_004ecee5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x5cu));  /* 004ecee5 MOV EAX,dword ptr [EAX + 0x5c] */
    {   /* 004ecee8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eceeau; recomp_jump(c, 0x4ecf18u); return; }  /* 004eceea JE 0x4ecf18 */
    c->eip = 0x4eceeau; recomp_jump(c, 0x4eceecu); return;
}
__attribute__((noinline)) void fn_004eceec(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0xc0u)));  /* 004eceec FLD float ptr [EAX + 0xc0] */
    wrf64(c->r[1], ST(c, 0));  /* 004ecef2 FST double ptr [ECX] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ecef4 MOV AL,byte ptr [0xadb894] */
    {   /* 004ecef9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecefbu; recomp_jump(c, 0x4ecf13u); return; }  /* 004ecefb JE 0x4ecf13 */
    c->eip = 0x4ecefbu; recomp_jump(c, 0x4ecefdu); return;
}
__attribute__((noinline)) void fn_004ecefd(X86 *RECOMP_CTX c) {
    {   /* 004ecefd SUB ESP,0x8 */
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
    {   /* 004ecf00 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ecf03 PUSH 0xa04fd0 */
        uint32_t v_ = 0xa04fd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ecf08 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecf0du);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ecf08u; recomp_jump(c, 0x4ecf0du); return;
}
__attribute__((noinline)) void fn_004ecf0d(X86 *RECOMP_CTX c) {
    {   /* 004ecf0d ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ecf10 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ecf12 RET */
}
__attribute__((noinline)) void fn_004ecf13(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004ecf13 FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ecf15 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ecf17 RET */
}
__attribute__((noinline)) void fn_004ecf18(X86 *RECOMP_CTX c) {
    {   /* 004ecf18 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ecf1a RET */
}
__attribute__((noinline)) void fn_004ecf20(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ecf20 FLD double ptr [0x9fb158] */
    {   /* 004ecf26 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ecf27 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ecf2b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ecf2d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ecf2e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ecf32 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ecf34u; recomp_jump(c, 0x4ecf5au); return; }  /* 004ecf34 JE 0x4ecf5a */
    c->eip = 0x4ecf34u; recomp_jump(c, 0x4ecf36u); return;
}
__attribute__((noinline)) void fn_004ecf36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ecf36 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ecf38 MOV ECX,ESI */
    {   /* 004ecf3a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ecf40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ecf3au; recomp_jump(c, 0x4ecf40u); return;
}
__attribute__((noinline)) void fn_004ecf40(X86 *RECOMP_CTX c) {
    {   /* 004ecf40 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecf42u; recomp_jump(c, 0x4ecf5au); return; }  /* 004ecf42 JE 0x4ecf5a */
    c->eip = 0x4ecf42u; recomp_jump(c, 0x4ecf44u); return;
}
__attribute__((noinline)) void fn_004ecf44(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ecf44 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ecf46 MOV ECX,ESI */
    {   /* 004ecf48 CALL dword ptr [EDX + 0x354] */
        uint32_t t_ = rd32((c->r[2] + 0x354u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ecf4eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ecf48u; recomp_jump(c, 0x4ecf4eu); return;
}
__attribute__((noinline)) void fn_004ecf4e(X86 *RECOMP_CTX c) {
    {   /* 004ecf4e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecf50u; recomp_jump(c, 0x4ecf5au); return; }  /* 004ecf50 JE 0x4ecf5a */
    c->eip = 0x4ecf50u; recomp_jump(c, 0x4ecf52u); return;
}
__attribute__((noinline)) void fn_004ecf52(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ecf52 FLD double ptr [0x9ebfb8] */
    {   /* 004ecf58 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ecf58u; recomp_jump(c, 0x4ecf5au); return;
}
__attribute__((noinline)) void fn_004ecf5a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ecf5a MOV AL,byte ptr [0xadb894] */
    {   /* 004ecf5f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecf61u; recomp_jump(c, 0x4ecf78u); return; }  /* 004ecf61 JE 0x4ecf78 */
    c->eip = 0x4ecf61u; recomp_jump(c, 0x4ecf63u); return;
}
__attribute__((noinline)) void fn_004ecf63(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ecf63 FLD double ptr [EDI] */
    {   /* 004ecf65 SUB ESP,0x8 */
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
    {   /* 004ecf68 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ecf6b PUSH 0xa04fe8 */
        uint32_t v_ = 0xa04fe8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ecf70 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecf75u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ecf70u; recomp_jump(c, 0x4ecf75u); return;
}
__attribute__((noinline)) void fn_004ecf75(X86 *RECOMP_CTX c) {
    {   /* 004ecf75 ADD ESP,0xc */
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
    c->eip = 0x4ecf75u; recomp_jump(c, 0x4ecf78u); return;
}
__attribute__((noinline)) void fn_004ecf78(X86 *RECOMP_CTX c) {
    {   /* 004ecf78 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ecf79 MOV AL,0x1 */
    {   /* 004ecf7b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ecf7c RET */
}
__attribute__((noinline)) void fn_004ecf80(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ecf80 FLD double ptr [0x9fb158] */
    {   /* 004ecf86 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ecf87 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ecf8b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ecf8d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ecf8e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ecf92 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ecf94u; recomp_jump(c, 0x4ecfcau); return; }  /* 004ecf94 JE 0x4ecfca */
    c->eip = 0x4ecf94u; recomp_jump(c, 0x4ecf96u); return;
}
__attribute__((noinline)) void fn_004ecf96(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ecf96 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ecf98 MOV ECX,ESI */
    {   /* 004ecf9a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ecfa0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ecf9au; recomp_jump(c, 0x4ecfa0u); return;
}
__attribute__((noinline)) void fn_004ecfa0(X86 *RECOMP_CTX c) {
    {   /* 004ecfa0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecfa2u; recomp_jump(c, 0x4ecfcau); return; }  /* 004ecfa2 JE 0x4ecfca */
    c->eip = 0x4ecfa2u; recomp_jump(c, 0x4ecfa4u); return;
}
__attribute__((noinline)) void fn_004ecfa4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ecfa4 MOV ECX,ESI */
    {   /* 004ecfa6 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecfabu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4ecfa6u; recomp_jump(c, 0x4ecfabu); return;
}
__attribute__((noinline)) void fn_004ecfab(X86 *RECOMP_CTX c) {
    {   /* 004ecfab TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecfadu; recomp_jump(c, 0x4ecfcau); return; }  /* 004ecfad JE 0x4ecfca */
    c->eip = 0x4ecfadu; recomp_jump(c, 0x4ecfafu); return;
}
__attribute__((noinline)) void fn_004ecfaf(X86 *RECOMP_CTX c) {
    {   /* 004ecfaf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ecfb0 MOV ECX,ESI */
    {   /* 004ecfb2 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecfb7u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4ecfb2u; recomp_jump(c, 0x4ecfb7u); return;
}
__attribute__((noinline)) void fn_004ecfb7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ecfb7 MOV ECX,EAX */
    {   /* 004ecfb9 CALL 0x4c0d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecfbeu);
        recomp_call(c, 0x4c0d00u);
    }
    c->eip = 0x4ecfb9u; recomp_jump(c, 0x4ecfbeu); return;
}
__attribute__((noinline)) void fn_004ecfbe(X86 *RECOMP_CTX c) {
    {   /* 004ecfbe TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecfc0u; recomp_jump(c, 0x4ecfcau); return; }  /* 004ecfc0 JE 0x4ecfca */
    c->eip = 0x4ecfc0u; recomp_jump(c, 0x4ecfc2u); return;
}
__attribute__((noinline)) void fn_004ecfc2(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ecfc2 FLD double ptr [0x9ebfb8] */
    {   /* 004ecfc8 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ecfc8u; recomp_jump(c, 0x4ecfcau); return;
}
__attribute__((noinline)) void fn_004ecfca(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ecfca MOV AL,byte ptr [0xadb894] */
    {   /* 004ecfcf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ecfd1u; recomp_jump(c, 0x4ecfe8u); return; }  /* 004ecfd1 JE 0x4ecfe8 */
    c->eip = 0x4ecfd1u; recomp_jump(c, 0x4ecfd3u); return;
}
__attribute__((noinline)) void fn_004ecfd3(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ecfd3 FLD double ptr [EDI] */
    {   /* 004ecfd5 SUB ESP,0x8 */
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
    {   /* 004ecfd8 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ecfdb PUSH 0xa05004 */
        uint32_t v_ = 0xa05004u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ecfe0 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ecfe5u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ecfe0u; recomp_jump(c, 0x4ecfe5u); return;
}
__attribute__((noinline)) void fn_004ecfe5(X86 *RECOMP_CTX c) {
    {   /* 004ecfe5 ADD ESP,0xc */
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
    c->eip = 0x4ecfe5u; recomp_jump(c, 0x4ecfe8u); return;
}
__attribute__((noinline)) void fn_004ecfe8(X86 *RECOMP_CTX c) {
    {   /* 004ecfe8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ecfe9 MOV AL,0x1 */
    {   /* 004ecfeb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ecfec RET */
}
__attribute__((noinline)) void fn_004ecff0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ecff0 FLD double ptr [0x9fb158] */
    {   /* 004ecff6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ecff7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ecffb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ecffd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ecffe MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ed002 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed004u; recomp_jump(c, 0x4ed028u); return; }  /* 004ed004 JE 0x4ed028 */
    c->eip = 0x4ed004u; recomp_jump(c, 0x4ed006u); return;
}
__attribute__((noinline)) void fn_004ed006(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ed006 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ed008 MOV ECX,ESI */
    {   /* 004ed00a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed010u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed00au; recomp_jump(c, 0x4ed010u); return;
}
__attribute__((noinline)) void fn_004ed010(X86 *RECOMP_CTX c) {
    {   /* 004ed010 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed012u; recomp_jump(c, 0x4ed028u); return; }  /* 004ed012 JE 0x4ed028 */
    c->eip = 0x4ed012u; recomp_jump(c, 0x4ed014u); return;
}
__attribute__((noinline)) void fn_004ed014(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ed014 MOV ECX,ESI */
    {   /* 004ed016 CALL 0x5d4d30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed01bu);
        recomp_call(c, 0x5d4d30u);
    }
    c->eip = 0x4ed016u; recomp_jump(c, 0x4ed01bu); return;
}
__attribute__((noinline)) void fn_004ed01b(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 004ed01b MOVZX ECX,AL */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 004ed01e MOV dword ptr [ESP + 0x18],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 004ed022 FILD dword ptr [ESP + 0x18] */
    {   /* 004ed026 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed026u; recomp_jump(c, 0x4ed028u); return;
}
__attribute__((noinline)) void fn_004ed028(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed028 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed02d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed02fu; recomp_jump(c, 0x4ed046u); return; }  /* 004ed02f JE 0x4ed046 */
    c->eip = 0x4ed02fu; recomp_jump(c, 0x4ed031u); return;
}
__attribute__((noinline)) void fn_004ed031(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ed031 FLD double ptr [EDI] */
    {   /* 004ed033 SUB ESP,0x8 */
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
    {   /* 004ed036 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed039 PUSH 0xa05024 */
        uint32_t v_ = 0xa05024u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed03e CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed043u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed03eu; recomp_jump(c, 0x4ed043u); return;
}
__attribute__((noinline)) void fn_004ed043(X86 *RECOMP_CTX c) {
    {   /* 004ed043 ADD ESP,0xc */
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
    c->eip = 0x4ed043u; recomp_jump(c, 0x4ed046u); return;
}
__attribute__((noinline)) void fn_004ed046(X86 *RECOMP_CTX c) {
    {   /* 004ed046 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed047 MOV AL,0x1 */
    {   /* 004ed049 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed04a RET */
}
__attribute__((noinline)) void fn_004ed050(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed050 FLD double ptr [0x9fb158] */
    {   /* 004ed056 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ed057 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ed05b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed05d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ed05e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ed062 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed064u; recomp_jump(c, 0x4ed0a6u); return; }  /* 004ed064 JE 0x4ed0a6 */
    c->eip = 0x4ed064u; recomp_jump(c, 0x4ed066u); return;
}
__attribute__((noinline)) void fn_004ed066(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ed066 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ed068 MOV ECX,ESI */
    {   /* 004ed06a CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed070u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed06au; recomp_jump(c, 0x4ed070u); return;
}
__attribute__((noinline)) void fn_004ed070(X86 *RECOMP_CTX c) {
    {   /* 004ed070 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed072u; recomp_jump(c, 0x4ed0a6u); return; }  /* 004ed072 JE 0x4ed0a6 */
    c->eip = 0x4ed072u; recomp_jump(c, 0x4ed074u); return;
}
__attribute__((noinline)) void fn_004ed074(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ed074 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ed076 MOV ECX,ESI */
    {   /* 004ed078 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed07eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed078u; recomp_jump(c, 0x4ed07eu); return;
}
__attribute__((noinline)) void fn_004ed07e(X86 *RECOMP_CTX c) {
    {   /* 004ed07e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed080u; recomp_jump(c, 0x4ed0a6u); return; }  /* 004ed080 JE 0x4ed0a6 */
    c->eip = 0x4ed080u; recomp_jump(c, 0x4ed082u); return;
}
__attribute__((noinline)) void fn_004ed082(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004ed082 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 004ed084 MOV ECX,EAX */
    {   /* 004ed086 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed089u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed086u; recomp_jump(c, 0x4ed089u); return;
}
__attribute__((noinline)) void fn_004ed089(X86 *RECOMP_CTX c) {
    {   /* 004ed089 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed08a CALL 0x4d3290 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed08fu);
        recomp_call(c, 0x4d3290u);
    }
    c->eip = 0x4ed08au; recomp_jump(c, 0x4ed08fu); return;
}
__attribute__((noinline)) void fn_004ed08f(X86 *RECOMP_CTX c) {
    {   /* 004ed08f ADD ESP,0x4 */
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
    {   /* 004ed092 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed094u; recomp_jump(c, 0x4ed09eu); return; }  /* 004ed094 JE 0x4ed09e */
    c->eip = 0x4ed094u; recomp_jump(c, 0x4ed096u); return;
}
__attribute__((noinline)) void fn_004ed096(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 004ed096 FLD float ptr [0x9eb4e0] */
    c->eip = 0x4ed09cu; recomp_jump(c, 0x4ed0a4u); return;  /* 004ed09c JMP 0x4ed0a4 */
}
__attribute__((noinline)) void fn_004ed09e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 004ed09e FLD float ptr [0xa60f94] */
    c->eip = 0x4ed09eu; recomp_jump(c, 0x4ed0a4u); return;
}
__attribute__((noinline)) void fn_004ed0a4(X86 *RECOMP_CTX c) {
    {   /* 004ed0a4 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed0a4u; recomp_jump(c, 0x4ed0a6u); return;
}
__attribute__((noinline)) void fn_004ed0a6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed0a6 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed0ab TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed0adu; recomp_jump(c, 0x4ed0c4u); return; }  /* 004ed0ad JE 0x4ed0c4 */
    c->eip = 0x4ed0adu; recomp_jump(c, 0x4ed0afu); return;
}
__attribute__((noinline)) void fn_004ed0af(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ed0af FLD double ptr [EDI] */
    {   /* 004ed0b1 SUB ESP,0x8 */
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
    {   /* 004ed0b4 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed0b7 PUSH 0xa05050 */
        uint32_t v_ = 0xa05050u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed0bc CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed0c1u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed0bcu; recomp_jump(c, 0x4ed0c1u); return;
}
__attribute__((noinline)) void fn_004ed0c1(X86 *RECOMP_CTX c) {
    {   /* 004ed0c1 ADD ESP,0xc */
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
    c->eip = 0x4ed0c1u; recomp_jump(c, 0x4ed0c4u); return;
}
__attribute__((noinline)) void fn_004ed0c4(X86 *RECOMP_CTX c) {
    {   /* 004ed0c4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed0c5 MOV AL,0x1 */
    {   /* 004ed0c7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed0c8 RET */
}
__attribute__((noinline)) void fn_004ed0d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 004ed0d0 MOV ECX,dword ptr [ESP + 0x4] */
    fpush(c, rdf64(0x9fb158u));  /* 004ed0d4 FLD double ptr [0x9fb158] */
    {   /* 004ed0da TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed0dc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ed0dd MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004ed0e1 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed0e3u; recomp_jump(c, 0x4ed0f4u); return; }  /* 004ed0e3 JE 0x4ed0f4 */
    c->eip = 0x4ed0e3u; recomp_jump(c, 0x4ed0e5u); return;
}
__attribute__((noinline)) void fn_004ed0e5(X86 *RECOMP_CTX c) {
    {   /* 004ed0e5 CALL 0x4d3590 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed0eau);
        recomp_call(c, 0x4d3590u);
    }
    c->eip = 0x4ed0e5u; recomp_jump(c, 0x4ed0eau); return;
}
__attribute__((noinline)) void fn_004ed0ea(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 004ed0ea MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 004ed0ee FILD dword ptr [ESP + 0x14] */
    {   /* 004ed0f2 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed0f2u; recomp_jump(c, 0x4ed0f4u); return;
}
__attribute__((noinline)) void fn_004ed0f4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed0f4 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed0f9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed0fbu; recomp_jump(c, 0x4ed112u); return; }  /* 004ed0fb JE 0x4ed112 */
    c->eip = 0x4ed0fbu; recomp_jump(c, 0x4ed0fdu); return;
}
__attribute__((noinline)) void fn_004ed0fd(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 004ed0fd FLD double ptr [ESI] */
    {   /* 004ed0ff SUB ESP,0x8 */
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
    {   /* 004ed102 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed105 PUSH 0xa05064 */
        uint32_t v_ = 0xa05064u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed10a CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed10fu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed10au; recomp_jump(c, 0x4ed10fu); return;
}
__attribute__((noinline)) void fn_004ed10f(X86 *RECOMP_CTX c) {
    {   /* 004ed10f ADD ESP,0xc */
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
    c->eip = 0x4ed10fu; recomp_jump(c, 0x4ed112u); return;
}
__attribute__((noinline)) void fn_004ed112(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed112 MOV AL,0x1 */
    {   /* 004ed114 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed115 RET */
}
__attribute__((noinline)) void fn_004ed120(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed120 FLD double ptr [0x9fb158] */
    {   /* 004ed126 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 004ed127 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 004ed12b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed12c FSTP double ptr [EBP] */
        wrf64(c->r[5], ST(c, 0));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 004ed12f MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 004ed133 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed134 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed136 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed138u; recomp_jump(c, 0x4ed14au); return; }  /* 004ed138 JE 0x4ed14a */
    c->eip = 0x4ed138u; recomp_jump(c, 0x4ed13au); return;
}
__attribute__((noinline)) void fn_004ed13a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ed13a MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ed13c MOV ECX,ESI */
    {   /* 004ed13e CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed144u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed13eu; recomp_jump(c, 0x4ed144u); return;
}
__attribute__((noinline)) void fn_004ed144(X86 *RECOMP_CTX c) {
    {   /* 004ed144 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed146u; recomp_jump(c, 0x4ed14au); return; }  /* 004ed146 JE 0x4ed14a */
    c->eip = 0x4ed146u; recomp_jump(c, 0x4ed148u); return;
}
__attribute__((noinline)) void fn_004ed148(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[6];  /* 004ed148 MOV EDI,ESI */
    c->eip = 0x4ed148u; recomp_jump(c, 0x4ed14au); return;
}
__attribute__((noinline)) void fn_004ed14a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004ed14a MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004ed14e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed14f XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed151 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed153u; recomp_jump(c, 0x4ed15du); return; }  /* 004ed153 JE 0x4ed15d */
    c->eip = 0x4ed153u; recomp_jump(c, 0x4ed155u); return;
}
__attribute__((noinline)) void fn_004ed155(X86 *RECOMP_CTX c) {
    {   /* 004ed155 CMP byte ptr [EAX + 0x4],0x3d */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x3du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ed159u; recomp_jump(c, 0x4ed15du); return; }  /* 004ed159 JNE 0x4ed15d */
    c->eip = 0x4ed159u; recomp_jump(c, 0x4ed15bu); return;
}
__attribute__((noinline)) void fn_004ed15b(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 004ed15b MOV EBX,EAX */
    c->eip = 0x4ed15bu; recomp_jump(c, 0x4ed15du); return;
}
__attribute__((noinline)) void fn_004ed15d(X86 *RECOMP_CTX c) {
    {   /* 004ed15d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed15fu; recomp_jump(c, 0x4ed1a1u); return; }  /* 004ed15f JE 0x4ed1a1 */
    c->eip = 0x4ed15fu; recomp_jump(c, 0x4ed161u); return;
}
__attribute__((noinline)) void fn_004ed161(X86 *RECOMP_CTX c) {
    {   /* 004ed161 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed163u; recomp_jump(c, 0x4ed1a1u); return; }  /* 004ed163 JE 0x4ed1a1 */
    c->eip = 0x4ed163u; recomp_jump(c, 0x4ed165u); return;
}
__attribute__((noinline)) void fn_004ed165(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004ed165 MOV ECX,EDI */
    {   /* 004ed167 CALL 0x5d2050 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed16cu);
        recomp_call(c, 0x5d2050u);
    }
    c->eip = 0x4ed167u; recomp_jump(c, 0x4ed16cu); return;
}
__attribute__((noinline)) void fn_004ed16c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004ed16c MOV ESI,EAX */
    {   /* 004ed16e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed170u; recomp_jump(c, 0x4ed194u); return; }  /* 004ed170 JE 0x4ed194 */
    c->eip = 0x4ed170u; recomp_jump(c, 0x4ed172u); return;
}
__attribute__((noinline)) void fn_004ed172(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ed172 MOV ECX,ESI */
    {   /* 004ed174 CALL 0x55a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed179u);
        recomp_call(c, 0x55a1c0u);
    }
    c->eip = 0x4ed174u; recomp_jump(c, 0x4ed179u); return;
}
__attribute__((noinline)) void fn_004ed179(X86 *RECOMP_CTX c) {
    {   /* 004ed179 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed17bu; recomp_jump(c, 0x4ed194u); return; }  /* 004ed17b JE 0x4ed194 */
    c->eip = 0x4ed17bu; recomp_jump(c, 0x4ed17du); return;
}
__attribute__((noinline)) void fn_004ed17d(X86 *RECOMP_CTX c) {
    {   /* 004ed17d ADD EDI,0x44 */
        uint32_t a_ = c->r[7], b_ = 0x44u;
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
    c->r[1] = c->r[7];  /* 004ed180 MOV ECX,EDI */
    {   /* 004ed182 CALL 0x41e380 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed187u);
        recomp_call(c, 0x41e380u);
    }
    c->eip = 0x4ed182u; recomp_jump(c, 0x4ed187u); return;
}
__attribute__((noinline)) void fn_004ed187(X86 *RECOMP_CTX c) {
    {   /* 004ed187 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed189u; recomp_jump(c, 0x4ed194u); return; }  /* 004ed189 JE 0x4ed194 */
    c->eip = 0x4ed189u; recomp_jump(c, 0x4ed18bu); return;
}
__attribute__((noinline)) void fn_004ed18b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004ed18b MOV ECX,EDI */
    {   /* 004ed18d CALL 0x41e380 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed192u);
        recomp_call(c, 0x41e380u);
    }
    c->eip = 0x4ed18du; recomp_jump(c, 0x4ed192u); return;
}
__attribute__((noinline)) void fn_004ed192(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004ed192 MOV ESI,EAX */
    c->eip = 0x4ed192u; recomp_jump(c, 0x4ed194u); return;
}
__attribute__((noinline)) void fn_004ed194(X86 *RECOMP_CTX c) {
    {   /* 004ed194 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4ed196u; recomp_jump(c, 0x4ed1a1u); return; }  /* 004ed196 JNE 0x4ed1a1 */
    c->eip = 0x4ed196u; recomp_jump(c, 0x4ed198u); return;
}
__attribute__((noinline)) void fn_004ed198(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed198 FLD double ptr [0x9ebfb8] */
    {   /* 004ed19e FSTP double ptr [EBP] */
        wrf64(c->r[5], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed19eu; recomp_jump(c, 0x4ed1a1u); return;
}
__attribute__((noinline)) void fn_004ed1a1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed1a1 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed1a6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed1a8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4ed1a9u; recomp_jump(c, 0x4ed1c1u); return; }  /* 004ed1a9 JE 0x4ed1c1 */
    c->eip = 0x4ed1a9u; recomp_jump(c, 0x4ed1abu); return;
}
__attribute__((noinline)) void fn_004ed1ab(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[5]));  /* 004ed1ab FLD double ptr [EBP] */
    {   /* 004ed1ae SUB ESP,0x8 */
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
    {   /* 004ed1b1 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed1b4 PUSH 0xa0507c */
        uint32_t v_ = 0xa0507cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed1b9 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed1beu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed1b9u; recomp_jump(c, 0x4ed1beu); return;
}
__attribute__((noinline)) void fn_004ed1be(X86 *RECOMP_CTX c) {
    {   /* 004ed1be ADD ESP,0xc */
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
    c->eip = 0x4ed1beu; recomp_jump(c, 0x4ed1c1u); return;
}
__attribute__((noinline)) void fn_004ed1c1(X86 *RECOMP_CTX c) {
    {   /* 004ed1c1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ed1c2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed1c3 MOV AL,0x1 */
    {   /* 004ed1c5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed1c6 RET */
}
__attribute__((noinline)) void fn_004ed1d0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed1d0 FLD double ptr [0x9fb158] */
    {   /* 004ed1d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ed1d7 MOV ESI,dword ptr [ESP + 0x14] */
    c->r[1] = 0xad5064u;  /* 004ed1db MOV ECX,0xad5064 */
    {   /* 004ed1e0 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed1e2 CALL 0x402a20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed1e7u);
        recomp_call(c, 0x402a20u);
    }
    c->eip = 0x4ed1e2u; recomp_jump(c, 0x4ed1e7u); return;
}
__attribute__((noinline)) void fn_004ed1e7(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 004ed1e7 MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 004ed1eb FILD dword ptr [ESP + 0x14] */
    wrf64(c->r[6], ST(c, 0));  /* 004ed1ef FST double ptr [ESI] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed1f1 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed1f6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed1f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4ed1f9u; recomp_jump(c, 0x4ed211u); return; }  /* 004ed1f9 JE 0x4ed211 */
    c->eip = 0x4ed1f9u; recomp_jump(c, 0x4ed1fbu); return;
}
__attribute__((noinline)) void fn_004ed1fb(X86 *RECOMP_CTX c) {
    {   /* 004ed1fb SUB ESP,0x8 */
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
    {   /* 004ed1fe FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed201 PUSH 0xa0509c */
        uint32_t v_ = 0xa0509cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed206 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed20bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed206u; recomp_jump(c, 0x4ed20bu); return;
}
__attribute__((noinline)) void fn_004ed20b(X86 *RECOMP_CTX c) {
    {   /* 004ed20b ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed20e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed210 RET */
}
__attribute__((noinline)) void fn_004ed211(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004ed211 FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed213 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed215 RET */
}
__attribute__((noinline)) void fn_004ed220(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed220 FLD double ptr [0x9fb158] */
    {   /* 004ed226 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ed227 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004ed22b FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 004ed22d MOV ECX,dword ptr [0xad51d4] */
    {   /* 004ed233 CALL 0x649db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed238u);
        recomp_call(c, 0x649db0u);
    }
    c->eip = 0x4ed233u; recomp_jump(c, 0x4ed238u); return;
}
__attribute__((noinline)) void fn_004ed238(X86 *RECOMP_CTX c) {
    {   /* 004ed238 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed23au; recomp_jump(c, 0x4ed244u); return; }  /* 004ed23a JE 0x4ed244 */
    c->eip = 0x4ed23au; recomp_jump(c, 0x4ed23cu); return;
}
__attribute__((noinline)) void fn_004ed23c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed23c FLD double ptr [0x9ebfb8] */
    {   /* 004ed242 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed242u; recomp_jump(c, 0x4ed244u); return;
}
__attribute__((noinline)) void fn_004ed244(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed244 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed249 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed24bu; recomp_jump(c, 0x4ed262u); return; }  /* 004ed24b JE 0x4ed262 */
    c->eip = 0x4ed24bu; recomp_jump(c, 0x4ed24du); return;
}
__attribute__((noinline)) void fn_004ed24d(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 004ed24d FLD double ptr [ESI] */
    {   /* 004ed24f SUB ESP,0x8 */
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
    {   /* 004ed252 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed255 PUSH 0xa050b4 */
        uint32_t v_ = 0xa050b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed25a CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed25fu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed25au; recomp_jump(c, 0x4ed25fu); return;
}
__attribute__((noinline)) void fn_004ed25f(X86 *RECOMP_CTX c) {
    {   /* 004ed25f ADD ESP,0xc */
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
    c->eip = 0x4ed25fu; recomp_jump(c, 0x4ed262u); return;
}
__attribute__((noinline)) void fn_004ed262(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed262 MOV AL,0x1 */
    {   /* 004ed264 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed265 RET */
}
__attribute__((noinline)) void fn_004ed270(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed270 FLD double ptr [0x9fb158] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ed276 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004ed27a FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 004ed27c MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x594u))) & 0xffu);  /* 004ed282 MOV DL,byte ptr [ECX + 0x594] */
    {   /* 004ed288 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed28au; recomp_jump(c, 0x4ed294u); return; }  /* 004ed28a JE 0x4ed294 */
    c->eip = 0x4ed28au; recomp_jump(c, 0x4ed28cu); return;
}
__attribute__((noinline)) void fn_004ed28c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 004ed28c FLD float ptr [0x9eb4e0] */
    c->eip = 0x4ed292u; recomp_jump(c, 0x4ed29au); return;  /* 004ed292 JMP 0x4ed29a */
}
__attribute__((noinline)) void fn_004ed294(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 004ed294 FLD float ptr [0xa60f94] */
    c->eip = 0x4ed294u; recomp_jump(c, 0x4ed29au); return;
}
__attribute__((noinline)) void fn_004ed29a(X86 *RECOMP_CTX c) {
    wrf64(c->r[0], ST(c, 0));  /* 004ed29a FST double ptr [EAX] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed29c MOV AL,byte ptr [0xadb894] */
    {   /* 004ed2a1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed2a3u; recomp_jump(c, 0x4ed2bbu); return; }  /* 004ed2a3 JE 0x4ed2bb */
    c->eip = 0x4ed2a3u; recomp_jump(c, 0x4ed2a5u); return;
}
__attribute__((noinline)) void fn_004ed2a5(X86 *RECOMP_CTX c) {
    {   /* 004ed2a5 SUB ESP,0x8 */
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
    {   /* 004ed2a8 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed2ab PUSH 0xa050cc */
        uint32_t v_ = 0xa050ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed2b0 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed2b5u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed2b0u; recomp_jump(c, 0x4ed2b5u); return;
}
__attribute__((noinline)) void fn_004ed2b5(X86 *RECOMP_CTX c) {
    {   /* 004ed2b5 ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed2b8 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed2ba RET */
}
__attribute__((noinline)) void fn_004ed2bb(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004ed2bb FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed2bd MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed2bf RET */
}
__attribute__((noinline)) void fn_004ed2c0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed2c0 FLD double ptr [0x9fb158] */
    {   /* 004ed2c6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ed2c7 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004ed2cb FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 004ed2cd MOV ECX,dword ptr [0xad51d4] */
    {   /* 004ed2d3 CALL 0x649e40 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed2d8u);
        recomp_call(c, 0x649e40u);
    }
    c->eip = 0x4ed2d3u; recomp_jump(c, 0x4ed2d8u); return;
}
__attribute__((noinline)) void fn_004ed2d8(X86 *RECOMP_CTX c) {
    {   /* 004ed2d8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed2dau; recomp_jump(c, 0x4ed2e4u); return; }  /* 004ed2da JE 0x4ed2e4 */
    c->eip = 0x4ed2dau; recomp_jump(c, 0x4ed2dcu); return;
}
__attribute__((noinline)) void fn_004ed2dc(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 004ed2dc FLD float ptr [0x9eb4e0] */
    c->eip = 0x4ed2e2u; recomp_jump(c, 0x4ed2eau); return;  /* 004ed2e2 JMP 0x4ed2ea */
}
__attribute__((noinline)) void fn_004ed2e4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 004ed2e4 FLD float ptr [0xa60f94] */
    c->eip = 0x4ed2e4u; recomp_jump(c, 0x4ed2eau); return;
}
__attribute__((noinline)) void fn_004ed2ea(X86 *RECOMP_CTX c) {
    wrf64(c->r[6], ST(c, 0));  /* 004ed2ea FST double ptr [ESI] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed2ec MOV AL,byte ptr [0xadb894] */
    {   /* 004ed2f1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed2f3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4ed2f4u; recomp_jump(c, 0x4ed30cu); return; }  /* 004ed2f4 JE 0x4ed30c */
    c->eip = 0x4ed2f4u; recomp_jump(c, 0x4ed2f6u); return;
}
__attribute__((noinline)) void fn_004ed2f6(X86 *RECOMP_CTX c) {
    {   /* 004ed2f6 SUB ESP,0x8 */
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
    {   /* 004ed2f9 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed2fc PUSH 0xa050e8 */
        uint32_t v_ = 0xa050e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed301 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed306u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed301u; recomp_jump(c, 0x4ed306u); return;
}
__attribute__((noinline)) void fn_004ed306(X86 *RECOMP_CTX c) {
    {   /* 004ed306 ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed309 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed30b RET */
}
__attribute__((noinline)) void fn_004ed30c(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004ed30c FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed30e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed310 RET */
}
__attribute__((noinline)) void fn_004ed320(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed320 FLD double ptr [0x9fb158] */
    {   /* 004ed326 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 004ed327 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 004ed32b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed32c FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 004ed32e MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 004ed332 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed334u; recomp_jump(c, 0x4ed39cu); return; }  /* 004ed334 JE 0x4ed39c */
    c->eip = 0x4ed334u; recomp_jump(c, 0x4ed336u); return;
}
__attribute__((noinline)) void fn_004ed336(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed336 FLD double ptr [0x9fb158] */
    c->r[1] = c->r[6];  /* 004ed33c MOV ECX,ESI */
    {   /* 004ed33e FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 004ed340 MOV EAX,dword ptr [ESI] */
    {   /* 004ed342 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed348u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed342u; recomp_jump(c, 0x4ed348u); return;
}
__attribute__((noinline)) void fn_004ed348(X86 *RECOMP_CTX c) {
    {   /* 004ed348 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed34au; recomp_jump(c, 0x4ed39cu); return; }  /* 004ed34a JE 0x4ed39c */
    c->eip = 0x4ed34au; recomp_jump(c, 0x4ed34cu); return;
}
__attribute__((noinline)) void fn_004ed34c(X86 *RECOMP_CTX c) {
    {   /* 004ed34c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 004ed34d MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 004ed351 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed353u; recomp_jump(c, 0x4ed39bu); return; }  /* 004ed353 JE 0x4ed39b */
    c->eip = 0x4ed353u; recomp_jump(c, 0x4ed355u); return;
}
__attribute__((noinline)) void fn_004ed355(X86 *RECOMP_CTX c) {
    {   /* 004ed355 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ed356 MOV ECX,ESI */
    {   /* 004ed358 CALL 0x5d5120 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed35du);
        recomp_call(c, 0x5d5120u);
    }
    c->eip = 0x4ed358u; recomp_jump(c, 0x4ed35du); return;
}
__attribute__((noinline)) void fn_004ed35d(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 004ed35d MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 004ed361 FILD dword ptr [ESP + 0x1c] */
    wrf64(c->r[3], ST(c, 0));  /* 004ed365 FST double ptr [EBX] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed367 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed36c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed36eu; recomp_jump(c, 0x4ed399u); return; }  /* 004ed36e JE 0x4ed399 */
    c->eip = 0x4ed36eu; recomp_jump(c, 0x4ed370u); return;
}
__attribute__((noinline)) void fn_004ed370(X86 *RECOMP_CTX c) {
    {   /* 004ed370 SUB ESP,0x8 */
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
    c->r[1] = c->r[7];  /* 004ed373 MOV ECX,EDI */
    {   /* 004ed375 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed378 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed37du);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x4ed378u; recomp_jump(c, 0x4ed37du); return;
}
__attribute__((noinline)) void fn_004ed37d(X86 *RECOMP_CTX c) {
    {   /* 004ed37d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ed37e MOV ECX,ESI */
    {   /* 004ed380 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed385u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x4ed380u; recomp_jump(c, 0x4ed385u); return;
}
__attribute__((noinline)) void fn_004ed385(X86 *RECOMP_CTX c) {
    {   /* 004ed385 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed386 PUSH 0xa05104 */
        uint32_t v_ = 0xa05104u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed38b CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed390u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed38bu; recomp_jump(c, 0x4ed390u); return;
}
__attribute__((noinline)) void fn_004ed390(X86 *RECOMP_CTX c) {
    {   /* 004ed390 ADD ESP,0x14 */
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
    {   /* 004ed393 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ed394 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed395 MOV AL,0x1 */
    {   /* 004ed397 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed398 RET */
}
__attribute__((noinline)) void fn_004ed399(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004ed399 FSTP ST0 */
    c->eip = 0x4ed399u; recomp_jump(c, 0x4ed39bu); return;
}
__attribute__((noinline)) void fn_004ed39b(X86 *RECOMP_CTX c) {
    {   /* 004ed39b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x4ed39bu; recomp_jump(c, 0x4ed39cu); return;
}
__attribute__((noinline)) void fn_004ed39c(X86 *RECOMP_CTX c) {
    {   /* 004ed39c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed39d MOV AL,0x1 */
    {   /* 004ed39f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed3a0 RET */
}
__attribute__((noinline)) void fn_004ed3b0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed3b0 FLD double ptr [0x9fb158] */
    {   /* 004ed3b6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ed3b7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ed3bb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed3bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ed3be MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ed3c2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed3c4u; recomp_jump(c, 0x4ed3e7u); return; }  /* 004ed3c4 JE 0x4ed3e7 */
    c->eip = 0x4ed3c4u; recomp_jump(c, 0x4ed3c6u); return;
}
__attribute__((noinline)) void fn_004ed3c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ed3c6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ed3c8 MOV ECX,ESI */
    {   /* 004ed3ca CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed3d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed3cau; recomp_jump(c, 0x4ed3d0u); return;
}
__attribute__((noinline)) void fn_004ed3d0(X86 *RECOMP_CTX c) {
    {   /* 004ed3d0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed3d2u; recomp_jump(c, 0x4ed3e7u); return; }  /* 004ed3d2 JE 0x4ed3e7 */
    c->eip = 0x4ed3d2u; recomp_jump(c, 0x4ed3d4u); return;
}
__attribute__((noinline)) void fn_004ed3d4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ed3d4 MOV ECX,ESI */
    {   /* 004ed3d6 CALL 0x5d2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed3dbu);
        recomp_call(c, 0x5d2450u);
    }
    c->eip = 0x4ed3d6u; recomp_jump(c, 0x4ed3dbu); return;
}
__attribute__((noinline)) void fn_004ed3db(X86 *RECOMP_CTX c) {
    {   /* 004ed3db TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed3ddu; recomp_jump(c, 0x4ed3e7u); return; }  /* 004ed3dd JE 0x4ed3e7 */
    c->eip = 0x4ed3ddu; recomp_jump(c, 0x4ed3dfu); return;
}
__attribute__((noinline)) void fn_004ed3df(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed3df FLD double ptr [0x9ebfb8] */
    {   /* 004ed3e5 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed3e5u; recomp_jump(c, 0x4ed3e7u); return;
}
__attribute__((noinline)) void fn_004ed3e7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed3e7 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed3ec TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed3eeu; recomp_jump(c, 0x4ed405u); return; }  /* 004ed3ee JE 0x4ed405 */
    c->eip = 0x4ed3eeu; recomp_jump(c, 0x4ed3f0u); return;
}
__attribute__((noinline)) void fn_004ed3f0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ed3f0 FLD double ptr [EDI] */
    {   /* 004ed3f2 SUB ESP,0x8 */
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
    {   /* 004ed3f5 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed3f8 PUSH 0xa05124 */
        uint32_t v_ = 0xa05124u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed3fd CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed402u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed3fdu; recomp_jump(c, 0x4ed402u); return;
}
__attribute__((noinline)) void fn_004ed402(X86 *RECOMP_CTX c) {
    {   /* 004ed402 ADD ESP,0xc */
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
    c->eip = 0x4ed402u; recomp_jump(c, 0x4ed405u); return;
}
__attribute__((noinline)) void fn_004ed405(X86 *RECOMP_CTX c) {
    {   /* 004ed405 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed406 MOV AL,0x1 */
    {   /* 004ed408 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed409 RET */
}
__attribute__((noinline)) void fn_004ed410(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ed410 MOV EAX,dword ptr [ESP + 0x10] */
    fpush(c, rdf64(0x9fb158u));  /* 004ed414 FLD double ptr [0x9fb158] */
    {   /* 004ed41a FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 004ed41c MOV ECX,dword ptr [0xad51d4] */
    fpush_int(c, (int32_t)rd32((c->r[1] + 0x614u)));  /* 004ed422 FILD dword ptr [ECX + 0x614] */
    wrf64(c->r[0], ST(c, 0));  /* 004ed428 FST double ptr [EAX] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed42a MOV AL,byte ptr [0xadb894] */
    {   /* 004ed42f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed431u; recomp_jump(c, 0x4ed449u); return; }  /* 004ed431 JE 0x4ed449 */
    c->eip = 0x4ed431u; recomp_jump(c, 0x4ed433u); return;
}
__attribute__((noinline)) void fn_004ed433(X86 *RECOMP_CTX c) {
    {   /* 004ed433 SUB ESP,0x8 */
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
    {   /* 004ed436 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed439 PUSH 0xa0513c */
        uint32_t v_ = 0xa0513cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed43e CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed443u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed43eu; recomp_jump(c, 0x4ed443u); return;
}
__attribute__((noinline)) void fn_004ed443(X86 *RECOMP_CTX c) {
    {   /* 004ed443 ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed446 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed448 RET */
}
__attribute__((noinline)) void fn_004ed449(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004ed449 FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed44b MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed44d RET */
}
__attribute__((noinline)) void fn_004ed450(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 004ed450 MOV EAX,dword ptr [ESP + 0x8] */
    fpush(c, rdf64(0x9fb158u));  /* 004ed454 FLD double ptr [0x9fb158] */
    {   /* 004ed45a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004ed45c MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004ed460 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed462u; recomp_jump(c, 0x4ed477u); return; }  /* 004ed462 JE 0x4ed477 */
    c->eip = 0x4ed462u; recomp_jump(c, 0x4ed464u); return;
}
__attribute__((noinline)) void fn_004ed464(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0x34u)));  /* 004ed464 MOVSX EAX,byte ptr [EAX + 0x34] */
    c->r[0] = shr32_f(c, c->r[0], 0x3u);  /* 004ed468 SHR EAX,0x3 */
    {   /* 004ed46b TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed46du; recomp_jump(c, 0x4ed477u); return; }  /* 004ed46d JE 0x4ed477 */
    c->eip = 0x4ed46du; recomp_jump(c, 0x4ed46fu); return;
}
__attribute__((noinline)) void fn_004ed46f(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed46f FLD double ptr [0x9ebfb8] */
    {   /* 004ed475 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed475u; recomp_jump(c, 0x4ed477u); return;
}
__attribute__((noinline)) void fn_004ed477(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed477 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed47c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed47eu; recomp_jump(c, 0x4ed4aeu); return; }  /* 004ed47e JE 0x4ed4ae */
    c->eip = 0x4ed47eu; recomp_jump(c, 0x4ed480u); return;
}
__attribute__((noinline)) void fn_004ed480(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed480 FLD double ptr [0x9fb158] */
    fpush(c, rdf64(c->r[1]));  /* 004ed486 FLD double ptr [ECX] */
    {   /* 004ed488 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ed48a FNSTSW AX */
    {   /* 004ed48c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4ed48fu; recomp_jump(c, 0x4ed4a1u); return; }  /* 004ed48f JNP 0x4ed4a1 */
    c->eip = 0x4ed48fu; recomp_jump(c, 0x4ed491u); return;
}
__attribute__((noinline)) void fn_004ed491(X86 *RECOMP_CTX c) {
    {   /* 004ed491 PUSH 0xa05178 */
        uint32_t v_ = 0xa05178u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed496 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed49bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed496u; recomp_jump(c, 0x4ed49bu); return;
}
__attribute__((noinline)) void fn_004ed49b(X86 *RECOMP_CTX c) {
    {   /* 004ed49b ADD ESP,0x4 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed49e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed4a0 RET */
}
__attribute__((noinline)) void fn_004ed4a1(X86 *RECOMP_CTX c) {
    {   /* 004ed4a1 PUSH 0xa05164 */
        uint32_t v_ = 0xa05164u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed4a6 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed4abu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed4a6u; recomp_jump(c, 0x4ed4abu); return;
}
__attribute__((noinline)) void fn_004ed4ab(X86 *RECOMP_CTX c) {
    {   /* 004ed4ab ADD ESP,0x4 */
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
    c->eip = 0x4ed4abu; recomp_jump(c, 0x4ed4aeu); return;
}
__attribute__((noinline)) void fn_004ed4ae(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed4ae MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed4b0 RET */
}
__attribute__((noinline)) void fn_004ed4c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 004ed4c0 MOV EAX,dword ptr [ESP + 0x8] */
    fpush(c, rdf64(0x9fb158u));  /* 004ed4c4 FLD double ptr [0x9fb158] */
    {   /* 004ed4ca TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004ed4cc MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004ed4d0 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed4d2u; recomp_jump(c, 0x4ed4e7u); return; }  /* 004ed4d2 JE 0x4ed4e7 */
    c->eip = 0x4ed4d2u; recomp_jump(c, 0x4ed4d4u); return;
}
__attribute__((noinline)) void fn_004ed4d4(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0x34u)));  /* 004ed4d4 MOVSX EAX,byte ptr [EAX + 0x34] */
    c->r[0] = shr32_f(c, c->r[0], 0x6u);  /* 004ed4d8 SHR EAX,0x6 */
    {   /* 004ed4db TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed4ddu; recomp_jump(c, 0x4ed4e7u); return; }  /* 004ed4dd JE 0x4ed4e7 */
    c->eip = 0x4ed4ddu; recomp_jump(c, 0x4ed4dfu); return;
}
__attribute__((noinline)) void fn_004ed4df(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed4df FLD double ptr [0x9ebfb8] */
    {   /* 004ed4e5 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed4e5u; recomp_jump(c, 0x4ed4e7u); return;
}
__attribute__((noinline)) void fn_004ed4e7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed4e7 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed4ec TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed4eeu; recomp_jump(c, 0x4ed51eu); return; }  /* 004ed4ee JE 0x4ed51e */
    c->eip = 0x4ed4eeu; recomp_jump(c, 0x4ed4f0u); return;
}
__attribute__((noinline)) void fn_004ed4f0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed4f0 FLD double ptr [0x9fb158] */
    fpush(c, rdf64(c->r[1]));  /* 004ed4f6 FLD double ptr [ECX] */
    {   /* 004ed4f8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ed4fa FNSTSW AX */
    {   /* 004ed4fc TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4ed4ffu; recomp_jump(c, 0x4ed511u); return; }  /* 004ed4ff JNP 0x4ed511 */
    c->eip = 0x4ed4ffu; recomp_jump(c, 0x4ed501u); return;
}
__attribute__((noinline)) void fn_004ed501(X86 *RECOMP_CTX c) {
    {   /* 004ed501 PUSH 0xa051ac */
        uint32_t v_ = 0xa051acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed506 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed50bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed506u; recomp_jump(c, 0x4ed50bu); return;
}
__attribute__((noinline)) void fn_004ed50b(X86 *RECOMP_CTX c) {
    {   /* 004ed50b ADD ESP,0x4 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed50e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed510 RET */
}
__attribute__((noinline)) void fn_004ed511(X86 *RECOMP_CTX c) {
    {   /* 004ed511 PUSH 0xa05188 */
        uint32_t v_ = 0xa05188u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed516 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed51bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed516u; recomp_jump(c, 0x4ed51bu); return;
}
__attribute__((noinline)) void fn_004ed51b(X86 *RECOMP_CTX c) {
    {   /* 004ed51b ADD ESP,0x4 */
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
    c->eip = 0x4ed51bu; recomp_jump(c, 0x4ed51eu); return;
}
__attribute__((noinline)) void fn_004ed51e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed51e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed520 RET */
}
__attribute__((noinline)) void fn_004ed530(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 004ed530 MOV EAX,dword ptr [ESP + 0x8] */
    fpush(c, rdf64(0x9fb158u));  /* 004ed534 FLD double ptr [0x9fb158] */
    {   /* 004ed53a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004ed53c MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004ed540 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed542u; recomp_jump(c, 0x4ed557u); return; }  /* 004ed542 JE 0x4ed557 */
    c->eip = 0x4ed542u; recomp_jump(c, 0x4ed544u); return;
}
__attribute__((noinline)) void fn_004ed544(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0x34u)));  /* 004ed544 MOVSX EAX,byte ptr [EAX + 0x34] */
    c->r[0] = shr32_f(c, c->r[0], 0x4u);  /* 004ed548 SHR EAX,0x4 */
    {   /* 004ed54b TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed54du; recomp_jump(c, 0x4ed557u); return; }  /* 004ed54d JE 0x4ed557 */
    c->eip = 0x4ed54du; recomp_jump(c, 0x4ed54fu); return;
}
__attribute__((noinline)) void fn_004ed54f(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed54f FLD double ptr [0x9ebfb8] */
    {   /* 004ed555 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed555u; recomp_jump(c, 0x4ed557u); return;
}
__attribute__((noinline)) void fn_004ed557(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed557 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed55c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed55eu; recomp_jump(c, 0x4ed58eu); return; }  /* 004ed55e JE 0x4ed58e */
    c->eip = 0x4ed55eu; recomp_jump(c, 0x4ed560u); return;
}
__attribute__((noinline)) void fn_004ed560(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed560 FLD double ptr [0x9fb158] */
    fpush(c, rdf64(c->r[1]));  /* 004ed566 FLD double ptr [ECX] */
    {   /* 004ed568 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ed56a FNSTSW AX */
    {   /* 004ed56c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4ed56fu; recomp_jump(c, 0x4ed581u); return; }  /* 004ed56f JNP 0x4ed581 */
    c->eip = 0x4ed56fu; recomp_jump(c, 0x4ed571u); return;
}
__attribute__((noinline)) void fn_004ed571(X86 *RECOMP_CTX c) {
    {   /* 004ed571 PUSH 0xa051f8 */
        uint32_t v_ = 0xa051f8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed576 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed57bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed576u; recomp_jump(c, 0x4ed57bu); return;
}
__attribute__((noinline)) void fn_004ed57b(X86 *RECOMP_CTX c) {
    {   /* 004ed57b ADD ESP,0x4 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed57e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed580 RET */
}
__attribute__((noinline)) void fn_004ed581(X86 *RECOMP_CTX c) {
    {   /* 004ed581 PUSH 0xa051cc */
        uint32_t v_ = 0xa051ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed586 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed58bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed586u; recomp_jump(c, 0x4ed58bu); return;
}
__attribute__((noinline)) void fn_004ed58b(X86 *RECOMP_CTX c) {
    {   /* 004ed58b ADD ESP,0x4 */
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
    c->eip = 0x4ed58bu; recomp_jump(c, 0x4ed58eu); return;
}
__attribute__((noinline)) void fn_004ed58e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed58e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed590 RET */
}
__attribute__((noinline)) void fn_004ed5a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 004ed5a0 MOV EAX,dword ptr [ESP + 0x8] */
    fpush(c, rdf64(0x9fb158u));  /* 004ed5a4 FLD double ptr [0x9fb158] */
    {   /* 004ed5aa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004ed5ac MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004ed5b0 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed5b2u; recomp_jump(c, 0x4ed5c7u); return; }  /* 004ed5b2 JE 0x4ed5c7 */
    c->eip = 0x4ed5b2u; recomp_jump(c, 0x4ed5b4u); return;
}
__attribute__((noinline)) void fn_004ed5b4(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0x34u)));  /* 004ed5b4 MOVSX EAX,byte ptr [EAX + 0x34] */
    c->r[0] = shr32_f(c, c->r[0], 0x5u);  /* 004ed5b8 SHR EAX,0x5 */
    {   /* 004ed5bb TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed5bdu; recomp_jump(c, 0x4ed5c7u); return; }  /* 004ed5bd JE 0x4ed5c7 */
    c->eip = 0x4ed5bdu; recomp_jump(c, 0x4ed5bfu); return;
}
__attribute__((noinline)) void fn_004ed5bf(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed5bf FLD double ptr [0x9ebfb8] */
    {   /* 004ed5c5 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed5c5u; recomp_jump(c, 0x4ed5c7u); return;
}
__attribute__((noinline)) void fn_004ed5c7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed5c7 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed5cc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed5ceu; recomp_jump(c, 0x4ed5feu); return; }  /* 004ed5ce JE 0x4ed5fe */
    c->eip = 0x4ed5ceu; recomp_jump(c, 0x4ed5d0u); return;
}
__attribute__((noinline)) void fn_004ed5d0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed5d0 FLD double ptr [0x9fb158] */
    fpush(c, rdf64(c->r[1]));  /* 004ed5d6 FLD double ptr [ECX] */
    {   /* 004ed5d8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ed5da FNSTSW AX */
    {   /* 004ed5dc TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4ed5dfu; recomp_jump(c, 0x4ed5f1u); return; }  /* 004ed5df JNP 0x4ed5f1 */
    c->eip = 0x4ed5dfu; recomp_jump(c, 0x4ed5e1u); return;
}
__attribute__((noinline)) void fn_004ed5e1(X86 *RECOMP_CTX c) {
    {   /* 004ed5e1 PUSH 0xa05240 */
        uint32_t v_ = 0xa05240u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed5e6 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed5ebu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed5e6u; recomp_jump(c, 0x4ed5ebu); return;
}
__attribute__((noinline)) void fn_004ed5eb(X86 *RECOMP_CTX c) {
    {   /* 004ed5eb ADD ESP,0x4 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed5ee MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed5f0 RET */
}
__attribute__((noinline)) void fn_004ed5f1(X86 *RECOMP_CTX c) {
    {   /* 004ed5f1 PUSH 0xa0521c */
        uint32_t v_ = 0xa0521cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed5f6 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed5fbu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed5f6u; recomp_jump(c, 0x4ed5fbu); return;
}
__attribute__((noinline)) void fn_004ed5fb(X86 *RECOMP_CTX c) {
    {   /* 004ed5fb ADD ESP,0x4 */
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
    c->eip = 0x4ed5fbu; recomp_jump(c, 0x4ed5feu); return;
}
__attribute__((noinline)) void fn_004ed5fe(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed5fe MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed600 RET */
}
__attribute__((noinline)) void fn_004ed610(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 004ed610 MOV EAX,dword ptr [ESP + 0x8] */
    fpush(c, rdf64(0x9fb158u));  /* 004ed614 FLD double ptr [0x9fb158] */
    {   /* 004ed61a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004ed61c MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004ed620 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed622u; recomp_jump(c, 0x4ed637u); return; }  /* 004ed622 JE 0x4ed637 */
    c->eip = 0x4ed622u; recomp_jump(c, 0x4ed624u); return;
}
__attribute__((noinline)) void fn_004ed624(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + 0x34u)));  /* 004ed624 MOVSX EAX,byte ptr [EAX + 0x34] */
    c->r[0] = shr32_f(c, c->r[0], 0x7u);  /* 004ed628 SHR EAX,0x7 */
    {   /* 004ed62b TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed62du; recomp_jump(c, 0x4ed637u); return; }  /* 004ed62d JE 0x4ed637 */
    c->eip = 0x4ed62du; recomp_jump(c, 0x4ed62fu); return;
}
__attribute__((noinline)) void fn_004ed62f(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed62f FLD double ptr [0x9ebfb8] */
    {   /* 004ed635 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed635u; recomp_jump(c, 0x4ed637u); return;
}
__attribute__((noinline)) void fn_004ed637(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed637 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed63c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed63eu; recomp_jump(c, 0x4ed66eu); return; }  /* 004ed63e JE 0x4ed66e */
    c->eip = 0x4ed63eu; recomp_jump(c, 0x4ed640u); return;
}
__attribute__((noinline)) void fn_004ed640(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed640 FLD double ptr [0x9fb158] */
    fpush(c, rdf64(c->r[1]));  /* 004ed646 FLD double ptr [ECX] */
    {   /* 004ed648 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ed64a FNSTSW AX */
    {   /* 004ed64c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4ed64fu; recomp_jump(c, 0x4ed661u); return; }  /* 004ed64f JNP 0x4ed661 */
    c->eip = 0x4ed64fu; recomp_jump(c, 0x4ed651u); return;
}
__attribute__((noinline)) void fn_004ed651(X86 *RECOMP_CTX c) {
    {   /* 004ed651 PUSH 0xa05284 */
        uint32_t v_ = 0xa05284u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed656 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed65bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed656u; recomp_jump(c, 0x4ed65bu); return;
}
__attribute__((noinline)) void fn_004ed65b(X86 *RECOMP_CTX c) {
    {   /* 004ed65b ADD ESP,0x4 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed65e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed660 RET */
}
__attribute__((noinline)) void fn_004ed661(X86 *RECOMP_CTX c) {
    {   /* 004ed661 PUSH 0xa05260 */
        uint32_t v_ = 0xa05260u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed666 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed66bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed666u; recomp_jump(c, 0x4ed66bu); return;
}
__attribute__((noinline)) void fn_004ed66b(X86 *RECOMP_CTX c) {
    {   /* 004ed66b ADD ESP,0x4 */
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
    c->eip = 0x4ed66bu; recomp_jump(c, 0x4ed66eu); return;
}
__attribute__((noinline)) void fn_004ed66e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed66e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed670 RET */
}
__attribute__((noinline)) void fn_004ed680(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004ed680 MOV EAX,dword ptr [ESP + 0x4] */
    fpush(c, rdf64(0x9fb158u));  /* 004ed684 FLD double ptr [0x9fb158] */
    {   /* 004ed68a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004ed68c MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004ed690 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed692u; recomp_jump(c, 0x4ed6a6u); return; }  /* 004ed692 JE 0x4ed6a6 */
    c->eip = 0x4ed692u; recomp_jump(c, 0x4ed694u); return;
}
__attribute__((noinline)) void fn_004ed694(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 004ed694 MOV EAX,dword ptr [EAX + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0xdu);  /* 004ed697 SHR EAX,0xd */
    {   /* 004ed69a TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed69cu; recomp_jump(c, 0x4ed6a6u); return; }  /* 004ed69c JE 0x4ed6a6 */
    c->eip = 0x4ed69cu; recomp_jump(c, 0x4ed69eu); return;
}
__attribute__((noinline)) void fn_004ed69e(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed69e FLD double ptr [0x9ebfb8] */
    {   /* 004ed6a4 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed6a4u; recomp_jump(c, 0x4ed6a6u); return;
}
__attribute__((noinline)) void fn_004ed6a6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed6a6 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed6ab TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed6adu; recomp_jump(c, 0x4ed6c4u); return; }  /* 004ed6ad JE 0x4ed6c4 */
    c->eip = 0x4ed6adu; recomp_jump(c, 0x4ed6afu); return;
}
__attribute__((noinline)) void fn_004ed6af(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[1]));  /* 004ed6af FLD double ptr [ECX] */
    {   /* 004ed6b1 SUB ESP,0x8 */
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
    {   /* 004ed6b4 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed6b7 PUSH 0xa052a0 */
        uint32_t v_ = 0xa052a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed6bc CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed6c1u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed6bcu; recomp_jump(c, 0x4ed6c1u); return;
}
__attribute__((noinline)) void fn_004ed6c1(X86 *RECOMP_CTX c) {
    {   /* 004ed6c1 ADD ESP,0xc */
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
    c->eip = 0x4ed6c1u; recomp_jump(c, 0x4ed6c4u); return;
}
__attribute__((noinline)) void fn_004ed6c4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed6c4 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed6c6 RET */
}
__attribute__((noinline)) void fn_004ed6d0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed6d0 FLD double ptr [0x9fb158] */
    {   /* 004ed6d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ed6d7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ed6db TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed6dd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ed6de MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ed6e2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed6e4u; recomp_jump(c, 0x4ed720u); return; }  /* 004ed6e4 JE 0x4ed720 */
    c->eip = 0x4ed6e4u; recomp_jump(c, 0x4ed6e6u); return;
}
__attribute__((noinline)) void fn_004ed6e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ed6e6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ed6e8 MOV ECX,ESI */
    {   /* 004ed6ea CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed6f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed6eau; recomp_jump(c, 0x4ed6f0u); return;
}
__attribute__((noinline)) void fn_004ed6f0(X86 *RECOMP_CTX c) {
    {   /* 004ed6f0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed6f2u; recomp_jump(c, 0x4ed720u); return; }  /* 004ed6f2 JE 0x4ed720 */
    c->eip = 0x4ed6f2u; recomp_jump(c, 0x4ed6f4u); return;
}
__attribute__((noinline)) void fn_004ed6f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ed6f4 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004ed6f8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed6fau; recomp_jump(c, 0x4ed720u); return; }  /* 004ed6fa JE 0x4ed720 */
    c->eip = 0x4ed6fau; recomp_jump(c, 0x4ed6fcu); return;
}
__attribute__((noinline)) void fn_004ed6fc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x98u));  /* 004ed6fc MOV EAX,dword ptr [EAX + 0x98] */
    c->r[2] = rd32(c->r[6]);  /* 004ed702 MOV EDX,dword ptr [ESI] */
    {   /* 004ed704 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ed705 MOV ECX,ESI */
    {   /* 004ed707 CALL dword ptr [EDX + 0x124] */
        uint32_t t_ = rd32((c->r[2] + 0x124u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed70du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed707u; recomp_jump(c, 0x4ed70du); return;
}
__attribute__((noinline)) void fn_004ed70d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ed70d MOV ECX,EAX */
    {   /* 004ed70f CALL 0x68a600 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed714u);
        recomp_call(c, 0x68a600u);
    }
    c->eip = 0x4ed70fu; recomp_jump(c, 0x4ed714u); return;
}
__attribute__((noinline)) void fn_004ed714(X86 *RECOMP_CTX c) {
    {   /* 004ed714 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed716u; recomp_jump(c, 0x4ed720u); return; }  /* 004ed716 JE 0x4ed720 */
    c->eip = 0x4ed716u; recomp_jump(c, 0x4ed718u); return;
}
__attribute__((noinline)) void fn_004ed718(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed718 FLD double ptr [0x9ebfb8] */
    {   /* 004ed71e FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed71eu; recomp_jump(c, 0x4ed720u); return;
}
__attribute__((noinline)) void fn_004ed720(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed720 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed725 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed727u; recomp_jump(c, 0x4ed73eu); return; }  /* 004ed727 JE 0x4ed73e */
    c->eip = 0x4ed727u; recomp_jump(c, 0x4ed729u); return;
}
__attribute__((noinline)) void fn_004ed729(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ed729 FLD double ptr [EDI] */
    {   /* 004ed72b SUB ESP,0x8 */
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
    {   /* 004ed72e FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed731 PUSH 0xa052b8 */
        uint32_t v_ = 0xa052b8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed736 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed73bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed736u; recomp_jump(c, 0x4ed73bu); return;
}
__attribute__((noinline)) void fn_004ed73b(X86 *RECOMP_CTX c) {
    {   /* 004ed73b ADD ESP,0xc */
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
    c->eip = 0x4ed73bu; recomp_jump(c, 0x4ed73eu); return;
}
__attribute__((noinline)) void fn_004ed73e(X86 *RECOMP_CTX c) {
    {   /* 004ed73e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed73f MOV AL,0x1 */
    {   /* 004ed741 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed742 RET */
}
__attribute__((noinline)) void fn_004ed750(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed750 FLD double ptr [0x9fb158] */
    {   /* 004ed756 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ed757 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ed75b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed75d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ed75e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ed762 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed764u; recomp_jump(c, 0x4ed79au); return; }  /* 004ed764 JE 0x4ed79a */
    c->eip = 0x4ed764u; recomp_jump(c, 0x4ed766u); return;
}
__attribute__((noinline)) void fn_004ed766(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ed766 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ed768 MOV ECX,ESI */
    {   /* 004ed76a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed770u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed76au; recomp_jump(c, 0x4ed770u); return;
}
__attribute__((noinline)) void fn_004ed770(X86 *RECOMP_CTX c) {
    {   /* 004ed770 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed772u; recomp_jump(c, 0x4ed79au); return; }  /* 004ed772 JE 0x4ed79a */
    c->eip = 0x4ed772u; recomp_jump(c, 0x4ed774u); return;
}
__attribute__((noinline)) void fn_004ed774(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ed774 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004ed778 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed77au; recomp_jump(c, 0x4ed79au); return; }  /* 004ed77a JE 0x4ed79a */
    c->eip = 0x4ed77au; recomp_jump(c, 0x4ed77cu); return;
}
__attribute__((noinline)) void fn_004ed77c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ed77c MOV EDX,dword ptr [ESI] */
    {   /* 004ed77e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ed77f MOV ECX,ESI */
    {   /* 004ed781 CALL dword ptr [EDX + 0x124] */
        uint32_t t_ = rd32((c->r[2] + 0x124u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed787u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed781u; recomp_jump(c, 0x4ed787u); return;
}
__attribute__((noinline)) void fn_004ed787(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ed787 MOV ECX,EAX */
    {   /* 004ed789 CALL 0x68a550 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed78eu);
        recomp_call(c, 0x68a550u);
    }
    c->eip = 0x4ed789u; recomp_jump(c, 0x4ed78eu); return;
}
__attribute__((noinline)) void fn_004ed78e(X86 *RECOMP_CTX c) {
    {   /* 004ed78e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed790u; recomp_jump(c, 0x4ed79au); return; }  /* 004ed790 JE 0x4ed79a */
    c->eip = 0x4ed790u; recomp_jump(c, 0x4ed792u); return;
}
__attribute__((noinline)) void fn_004ed792(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed792 FLD double ptr [0x9ebfb8] */
    {   /* 004ed798 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed798u; recomp_jump(c, 0x4ed79au); return;
}
__attribute__((noinline)) void fn_004ed79a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed79a MOV AL,byte ptr [0xadb894] */
    {   /* 004ed79f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed7a1u; recomp_jump(c, 0x4ed7b8u); return; }  /* 004ed7a1 JE 0x4ed7b8 */
    c->eip = 0x4ed7a1u; recomp_jump(c, 0x4ed7a3u); return;
}
__attribute__((noinline)) void fn_004ed7a3(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ed7a3 FLD double ptr [EDI] */
    {   /* 004ed7a5 SUB ESP,0x8 */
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
    {   /* 004ed7a8 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed7ab PUSH 0xa052d4 */
        uint32_t v_ = 0xa052d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed7b0 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed7b5u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed7b0u; recomp_jump(c, 0x4ed7b5u); return;
}
__attribute__((noinline)) void fn_004ed7b5(X86 *RECOMP_CTX c) {
    {   /* 004ed7b5 ADD ESP,0xc */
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
    c->eip = 0x4ed7b5u; recomp_jump(c, 0x4ed7b8u); return;
}
__attribute__((noinline)) void fn_004ed7b8(X86 *RECOMP_CTX c) {
    {   /* 004ed7b8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed7b9 MOV AL,0x1 */
    {   /* 004ed7bb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed7bc RET */
}
__attribute__((noinline)) void fn_004ed7c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 004ed7c0 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 004ed7c4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ed7c6u; recomp_jump(c, 0x4ed7cbu); return; }  /* 004ed7c6 JNE 0x4ed7cb */
    c->eip = 0x4ed7c6u; recomp_jump(c, 0x4ed7c8u); return;
}
__attribute__((noinline)) void fn_004ed7c8(X86 *RECOMP_CTX c) {
    {   /* 004ed7c8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed7ca RET */
}
__attribute__((noinline)) void fn_004ed7cb(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed7cb FLD double ptr [0x9fb158] */
    {   /* 004ed7d1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ed7d2 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004ed7d6 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed7d8 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed7da CALL 0x4ce650 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed7dfu);
        recomp_call(c, 0x4ce650u);
    }
    c->eip = 0x4ed7dau; recomp_jump(c, 0x4ed7dfu); return;
}
__attribute__((noinline)) void fn_004ed7df(X86 *RECOMP_CTX c) {
    {   /* 004ed7df TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed7e1u; recomp_jump(c, 0x4ed7ebu); return; }  /* 004ed7e1 JE 0x4ed7eb */
    c->eip = 0x4ed7e1u; recomp_jump(c, 0x4ed7e3u); return;
}
__attribute__((noinline)) void fn_004ed7e3(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed7e3 FLD double ptr [0x9ebfb8] */
    {   /* 004ed7e9 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed7e9u; recomp_jump(c, 0x4ed7ebu); return;
}
__attribute__((noinline)) void fn_004ed7eb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed7eb MOV AL,0x1 */
    {   /* 004ed7ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed7ee RET */
}
__attribute__((noinline)) void fn_004ed7f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 004ed7f0 MOV EAX,dword ptr [ESP + 0x8] */
    fpush(c, rdf64(0x9fb158u));  /* 004ed7f4 FLD double ptr [0x9fb158] */
    {   /* 004ed7fa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed7fb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ed7fc MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ed800 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed802 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed804 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed806u; recomp_jump(c, 0x4ed810u); return; }  /* 004ed806 JE 0x4ed810 */
    c->eip = 0x4ed806u; recomp_jump(c, 0x4ed808u); return;
}
__attribute__((noinline)) void fn_004ed808(X86 *RECOMP_CTX c) {
    {   /* 004ed808 CMP byte ptr [EAX + 0x4],0x11 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x11u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ed80cu; recomp_jump(c, 0x4ed810u); return; }  /* 004ed80c JNE 0x4ed810 */
    c->eip = 0x4ed80cu; recomp_jump(c, 0x4ed80eu); return;
}
__attribute__((noinline)) void fn_004ed80e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004ed80e MOV ESI,EAX */
    c->eip = 0x4ed80eu; recomp_jump(c, 0x4ed810u); return;
}
__attribute__((noinline)) void fn_004ed810(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004ed810 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 004ed816 MOV EAX,dword ptr [ECX] */
    {   /* 004ed818 CALL dword ptr [EAX + 0x268] */
        uint32_t t_ = rd32((c->r[0] + 0x268u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed81eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed818u; recomp_jump(c, 0x4ed81eu); return;
}
__attribute__((noinline)) void fn_004ed81e(X86 *RECOMP_CTX c) {
    {   /* 004ed81e CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x4ed820u; recomp_jump(c, 0x4ed82au); return; }  /* 004ed820 JNE 0x4ed82a */
    c->eip = 0x4ed820u; recomp_jump(c, 0x4ed822u); return;
}
__attribute__((noinline)) void fn_004ed822(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed822 FLD double ptr [0x9ebfb8] */
    {   /* 004ed828 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed828u; recomp_jump(c, 0x4ed82au); return;
}
__attribute__((noinline)) void fn_004ed82a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed82a MOV AL,byte ptr [0xadb894] */
    {   /* 004ed82f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed831u; recomp_jump(c, 0x4ed848u); return; }  /* 004ed831 JE 0x4ed848 */
    c->eip = 0x4ed831u; recomp_jump(c, 0x4ed833u); return;
}
__attribute__((noinline)) void fn_004ed833(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ed833 FLD double ptr [EDI] */
    {   /* 004ed835 SUB ESP,0x8 */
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
    {   /* 004ed838 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed83b PUSH 0xa052f0 */
        uint32_t v_ = 0xa052f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed840 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed845u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed840u; recomp_jump(c, 0x4ed845u); return;
}
__attribute__((noinline)) void fn_004ed845(X86 *RECOMP_CTX c) {
    {   /* 004ed845 ADD ESP,0xc */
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
    c->eip = 0x4ed845u; recomp_jump(c, 0x4ed848u); return;
}
__attribute__((noinline)) void fn_004ed848(X86 *RECOMP_CTX c) {
    {   /* 004ed848 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed849 MOV AL,0x1 */
    {   /* 004ed84b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed84c RET */
}
__attribute__((noinline)) void fn_004ed850(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed850 FLD double ptr [0x9fb158] */
    {   /* 004ed856 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ed857 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004ed85b FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed85d CALL 0x56f3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed862u);
        recomp_call(c, 0x56f3a0u);
    }
    c->eip = 0x4ed85du; recomp_jump(c, 0x4ed862u); return;
}
__attribute__((noinline)) void fn_004ed862(X86 *RECOMP_CTX c) {
    {   /* 004ed862 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed864u; recomp_jump(c, 0x4ed86eu); return; }  /* 004ed864 JE 0x4ed86e */
    c->eip = 0x4ed864u; recomp_jump(c, 0x4ed866u); return;
}
__attribute__((noinline)) void fn_004ed866(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[0] + 0xf4u)));  /* 004ed866 FILD dword ptr [EAX + 0xf4] */
    {   /* 004ed86c FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed86cu; recomp_jump(c, 0x4ed86eu); return;
}
__attribute__((noinline)) void fn_004ed86e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed86e MOV AL,0x1 */
    {   /* 004ed870 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed871 RET */
}
__attribute__((noinline)) void fn_004ed880(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed880 FLD double ptr [0x9fb158] */
    {   /* 004ed886 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ed887 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004ed88b FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed88d CALL 0x56f3a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed892u);
        recomp_call(c, 0x56f3a0u);
    }
    c->eip = 0x4ed88du; recomp_jump(c, 0x4ed892u); return;
}
__attribute__((noinline)) void fn_004ed892(X86 *RECOMP_CTX c) {
    {   /* 004ed892 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed894u; recomp_jump(c, 0x4ed89eu); return; }  /* 004ed894 JE 0x4ed89e */
    c->eip = 0x4ed894u; recomp_jump(c, 0x4ed896u); return;
}
__attribute__((noinline)) void fn_004ed896(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[0] + 0xf8u)));  /* 004ed896 FILD dword ptr [EAX + 0xf8] */
    {   /* 004ed89c FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed89cu; recomp_jump(c, 0x4ed89eu); return;
}
__attribute__((noinline)) void fn_004ed89e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed89e MOV AL,0x1 */
    {   /* 004ed8a0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed8a1 RET */
}
__attribute__((noinline)) void fn_004ed8b0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed8b0 FLD double ptr [0x9fb158] */
    {   /* 004ed8b6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ed8b7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ed8bb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed8bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ed8be MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ed8c2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ed8c4u; recomp_jump(c, 0x4ed8f6u); return; }  /* 004ed8c4 JE 0x4ed8f6 */
    c->eip = 0x4ed8c4u; recomp_jump(c, 0x4ed8c6u); return;
}
__attribute__((noinline)) void fn_004ed8c6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ed8c6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ed8c8 MOV ECX,ESI */
    {   /* 004ed8ca CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed8d0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed8cau; recomp_jump(c, 0x4ed8d0u); return;
}
__attribute__((noinline)) void fn_004ed8d0(X86 *RECOMP_CTX c) {
    {   /* 004ed8d0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed8d2u; recomp_jump(c, 0x4ed8f6u); return; }  /* 004ed8d2 JE 0x4ed8f6 */
    c->eip = 0x4ed8d2u; recomp_jump(c, 0x4ed8d4u); return;
}
__attribute__((noinline)) void fn_004ed8d4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ed8d4 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ed8d6 MOV ECX,ESI */
    {   /* 004ed8d8 CALL dword ptr [EDX + 0x260] */
        uint32_t t_ = rd32((c->r[2] + 0x260u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed8deu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed8d8u; recomp_jump(c, 0x4ed8deu); return;
}
__attribute__((noinline)) void fn_004ed8de(X86 *RECOMP_CTX c) {
    {   /* 004ed8de TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed8e0u; recomp_jump(c, 0x4ed8f6u); return; }  /* 004ed8e0 JE 0x4ed8f6 */
    c->eip = 0x4ed8e0u; recomp_jump(c, 0x4ed8e2u); return;
}
__attribute__((noinline)) void fn_004ed8e2(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed8e2 FLD double ptr [0x9ebfb8] */
    {   /* 004ed8e8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed8ea FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 004ed8ec MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ed8ee MOV ECX,ESI */
    {   /* 004ed8f0 CALL dword ptr [EAX + 0x264] */
        uint32_t t_ = rd32((c->r[0] + 0x264u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ed8f6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ed8f0u; recomp_jump(c, 0x4ed8f6u); return;
}
__attribute__((noinline)) void fn_004ed8f6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed8f6 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed8fb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed8fdu; recomp_jump(c, 0x4ed914u); return; }  /* 004ed8fd JE 0x4ed914 */
    c->eip = 0x4ed8fdu; recomp_jump(c, 0x4ed8ffu); return;
}
__attribute__((noinline)) void fn_004ed8ff(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ed8ff FLD double ptr [EDI] */
    {   /* 004ed901 SUB ESP,0x8 */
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
    {   /* 004ed904 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed907 PUSH 0xa05308 */
        uint32_t v_ = 0xa05308u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed90c CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed911u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed90cu; recomp_jump(c, 0x4ed911u); return;
}
__attribute__((noinline)) void fn_004ed911(X86 *RECOMP_CTX c) {
    {   /* 004ed911 ADD ESP,0xc */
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
    c->eip = 0x4ed911u; recomp_jump(c, 0x4ed914u); return;
}
__attribute__((noinline)) void fn_004ed914(X86 *RECOMP_CTX c) {
    {   /* 004ed914 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed915 MOV AL,0x1 */
    {   /* 004ed917 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed918 RET */
}
__attribute__((noinline)) void fn_004ed920(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed920 FLD double ptr [0x9fb158] */
    {   /* 004ed926 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ed927 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004ed92b FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 004ed92d MOV ECX,dword ptr [0xad51d4] */
    {   /* 004ed933 CALL 0x64a1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed938u);
        recomp_call(c, 0x64a1b0u);
    }
    c->eip = 0x4ed933u; recomp_jump(c, 0x4ed938u); return;
}
__attribute__((noinline)) void fn_004ed938(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 004ed938 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 004ed93c XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ed93e TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed940u; recomp_jump(c, 0x4ed94au); return; }  /* 004ed940 JE 0x4ed94a */
    c->eip = 0x4ed940u; recomp_jump(c, 0x4ed942u); return;
}
__attribute__((noinline)) void fn_004ed942(X86 *RECOMP_CTX c) {
    {   /* 004ed942 CMP byte ptr [EDX + 0x4],0x5 */
        uint32_t ad_ = (c->r[2] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ed946u; recomp_jump(c, 0x4ed94au); return; }  /* 004ed946 JNE 0x4ed94a */
    c->eip = 0x4ed946u; recomp_jump(c, 0x4ed948u); return;
}
__attribute__((noinline)) void fn_004ed948(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[2];  /* 004ed948 MOV ECX,EDX */
    c->eip = 0x4ed948u; recomp_jump(c, 0x4ed94au); return;
}
__attribute__((noinline)) void fn_004ed94a(X86 *RECOMP_CTX c) {
    {   /* 004ed94a CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x4ed94cu; recomp_jump(c, 0x4ed956u); return; }  /* 004ed94c JNE 0x4ed956 */
    c->eip = 0x4ed94cu; recomp_jump(c, 0x4ed94eu); return;
}
__attribute__((noinline)) void fn_004ed94e(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed94e FLD double ptr [0x9ebfb8] */
    {   /* 004ed954 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed954u; recomp_jump(c, 0x4ed956u); return;
}
__attribute__((noinline)) void fn_004ed956(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed956 MOV AL,byte ptr [0xadb894] */
    {   /* 004ed95b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed95du; recomp_jump(c, 0x4ed974u); return; }  /* 004ed95d JE 0x4ed974 */
    c->eip = 0x4ed95du; recomp_jump(c, 0x4ed95fu); return;
}
__attribute__((noinline)) void fn_004ed95f(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 004ed95f FLD double ptr [ESI] */
    {   /* 004ed961 SUB ESP,0x8 */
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
    {   /* 004ed964 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed967 PUSH 0xa04ad0 */
        uint32_t v_ = 0xa04ad0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed96c CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed971u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed96cu; recomp_jump(c, 0x4ed971u); return;
}
__attribute__((noinline)) void fn_004ed971(X86 *RECOMP_CTX c) {
    {   /* 004ed971 ADD ESP,0xc */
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
    c->eip = 0x4ed971u; recomp_jump(c, 0x4ed974u); return;
}
__attribute__((noinline)) void fn_004ed974(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed974 MOV AL,0x1 */
    {   /* 004ed976 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ed977 RET */
}
__attribute__((noinline)) void fn_004ed980(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ed980 FLD double ptr [0x9fb158] */
    {   /* 004ed986 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed987 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ed988 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ed98c FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 004ed98e MOV ECX,dword ptr [0xad51d4] */
    {   /* 004ed994 CALL 0x64a1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed999u);
        recomp_call(c, 0x64a1b0u);
    }
    c->eip = 0x4ed994u; recomp_jump(c, 0x4ed999u); return;
}
__attribute__((noinline)) void fn_004ed999(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004ed999 MOV ECX,dword ptr [0xad51d4] */
    c->r[6] = c->r[0];  /* 004ed99f MOV ESI,EAX */
    {   /* 004ed9a1 CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed9a6u);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x4ed9a1u; recomp_jump(c, 0x4ed9a6u); return;
}
__attribute__((noinline)) void fn_004ed9a6(X86 *RECOMP_CTX c) {
    {   /* 004ed9a6 CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x4ed9a8u; recomp_jump(c, 0x4ed9b2u); return; }  /* 004ed9a8 JNE 0x4ed9b2 */
    c->eip = 0x4ed9a8u; recomp_jump(c, 0x4ed9aau); return;
}
__attribute__((noinline)) void fn_004ed9aa(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fc1b8u));  /* 004ed9aa FLD double ptr [0x9fc1b8] */
    c->eip = 0x4ed9b0u; recomp_jump(c, 0x4ed9ddu); return;  /* 004ed9b0 JMP 0x4ed9dd */
}
__attribute__((noinline)) void fn_004ed9b2(X86 *RECOMP_CTX c) {
    {   /* 004ed9b2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed9b4u; recomp_jump(c, 0x4ed9dfu); return; }  /* 004ed9b4 JE 0x4ed9df */
    c->eip = 0x4ed9b4u; recomp_jump(c, 0x4ed9b6u); return;
}
__attribute__((noinline)) void fn_004ed9b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004ed9b6 MOV ECX,dword ptr [0xad51d4] */
    {   /* 004ed9bc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed9bd CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed9c2u);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x4ed9bdu; recomp_jump(c, 0x4ed9c2u); return;
}
__attribute__((noinline)) void fn_004ed9c2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ed9c2 MOV ECX,EAX */
    {   /* 004ed9c4 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed9c9u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4ed9c4u; recomp_jump(c, 0x4ed9c9u); return;
}
__attribute__((noinline)) void fn_004ed9c9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ed9c9 MOV ECX,ESI */
    c->r[3] = c->r[0];  /* 004ed9cb MOV EBX,EAX */
    {   /* 004ed9cd CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed9d2u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4ed9cdu; recomp_jump(c, 0x4ed9d2u); return;
}
__attribute__((noinline)) void fn_004ed9d2(X86 *RECOMP_CTX c) {
    {   /* 004ed9d2 CMP EAX,EBX */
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
    {   /* 004ed9d4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x4ed9d5u; recomp_jump(c, 0x4ed9dfu); return; }  /* 004ed9d5 JNE 0x4ed9df */
    c->eip = 0x4ed9d5u; recomp_jump(c, 0x4ed9d7u); return;
}
__attribute__((noinline)) void fn_004ed9d7(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ed9d7 FLD double ptr [0x9ebfb8] */
    c->eip = 0x4ed9d7u; recomp_jump(c, 0x4ed9ddu); return;
}
__attribute__((noinline)) void fn_004ed9dd(X86 *RECOMP_CTX c) {
    {   /* 004ed9dd FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ed9ddu; recomp_jump(c, 0x4ed9dfu); return;
}
__attribute__((noinline)) void fn_004ed9df(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ed9df MOV AL,byte ptr [0xadb894] */
    {   /* 004ed9e4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ed9e6u; recomp_jump(c, 0x4ed9fdu); return; }  /* 004ed9e6 JE 0x4ed9fd */
    c->eip = 0x4ed9e6u; recomp_jump(c, 0x4ed9e8u); return;
}
__attribute__((noinline)) void fn_004ed9e8(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004ed9e8 FLD double ptr [EDI] */
    {   /* 004ed9ea SUB ESP,0x8 */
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
    {   /* 004ed9ed FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ed9f0 PUSH 0xa05324 */
        uint32_t v_ = 0xa05324u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ed9f5 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ed9fau);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ed9f5u; recomp_jump(c, 0x4ed9fau); return;
}
__attribute__((noinline)) void fn_004ed9fa(X86 *RECOMP_CTX c) {
    {   /* 004ed9fa ADD ESP,0xc */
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
    c->eip = 0x4ed9fau; recomp_jump(c, 0x4ed9fdu); return;
}
__attribute__((noinline)) void fn_004ed9fd(X86 *RECOMP_CTX c) {
    {   /* 004ed9fd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ed9fe MOV AL,0x1 */
    {   /* 004eda00 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eda01 RET */
}
__attribute__((noinline)) void fn_004eda10(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eda10 FLD double ptr [0x9fb158] */
    {   /* 004eda16 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004eda17 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004eda1b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004eda1d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004eda1e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004eda22 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4eda24u; recomp_jump(c, 0x4eda47u); return; }  /* 004eda24 JE 0x4eda47 */
    c->eip = 0x4eda24u; recomp_jump(c, 0x4eda26u); return;
}
__attribute__((noinline)) void fn_004eda26(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004eda26 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004eda28 MOV ECX,ESI */
    {   /* 004eda2a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eda30u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eda2au; recomp_jump(c, 0x4eda30u); return;
}
__attribute__((noinline)) void fn_004eda30(X86 *RECOMP_CTX c) {
    {   /* 004eda30 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eda32u; recomp_jump(c, 0x4eda47u); return; }  /* 004eda32 JE 0x4eda47 */
    c->eip = 0x4eda32u; recomp_jump(c, 0x4eda34u); return;
}
__attribute__((noinline)) void fn_004eda34(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004eda34 MOV ECX,ESI */
    {   /* 004eda36 CALL 0x5d5820 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eda3bu);
        recomp_call(c, 0x5d5820u);
    }
    c->eip = 0x4eda36u; recomp_jump(c, 0x4eda3bu); return;
}
__attribute__((noinline)) void fn_004eda3b(X86 *RECOMP_CTX c) {
    {   /* 004eda3b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eda3du; recomp_jump(c, 0x4eda47u); return; }  /* 004eda3d JE 0x4eda47 */
    c->eip = 0x4eda3du; recomp_jump(c, 0x4eda3fu); return;
}
__attribute__((noinline)) void fn_004eda3f(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004eda3f FLD double ptr [0x9ebfb8] */
    {   /* 004eda45 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4eda45u; recomp_jump(c, 0x4eda47u); return;
}
__attribute__((noinline)) void fn_004eda47(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eda47 MOV AL,byte ptr [0xadb894] */
    {   /* 004eda4c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eda4eu; recomp_jump(c, 0x4eda65u); return; }  /* 004eda4e JE 0x4eda65 */
    c->eip = 0x4eda4eu; recomp_jump(c, 0x4eda50u); return;
}
__attribute__((noinline)) void fn_004eda50(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004eda50 FLD double ptr [EDI] */
    {   /* 004eda52 SUB ESP,0x8 */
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
    {   /* 004eda55 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004eda58 PUSH 0xa05344 */
        uint32_t v_ = 0xa05344u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eda5d CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eda62u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eda5du; recomp_jump(c, 0x4eda62u); return;
}
__attribute__((noinline)) void fn_004eda62(X86 *RECOMP_CTX c) {
    {   /* 004eda62 ADD ESP,0xc */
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
    c->eip = 0x4eda62u; recomp_jump(c, 0x4eda65u); return;
}
__attribute__((noinline)) void fn_004eda65(X86 *RECOMP_CTX c) {
    {   /* 004eda65 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eda66 MOV AL,0x1 */
    {   /* 004eda68 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eda69 RET */
}
__attribute__((noinline)) void fn_004eda70(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eda70 FLD double ptr [0x9fb158] */
    {   /* 004eda76 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004eda77 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004eda7b FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 004eda7d MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 004eda83 MOV EAX,dword ptr [ECX] */
    {   /* 004eda85 CALL dword ptr [EAX + 0x204] */
        uint32_t t_ = rd32((c->r[0] + 0x204u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eda8bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eda85u; recomp_jump(c, 0x4eda8bu); return;
}
__attribute__((noinline)) void fn_004eda8b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 004eda8b MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 004eda8f FILD dword ptr [ESP + 0x14] */
    wrf64(c->r[6], ST(c, 0));  /* 004eda93 FST double ptr [ESI] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eda95 MOV AL,byte ptr [0xadb894] */
    {   /* 004eda9a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004eda9c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4eda9du; recomp_jump(c, 0x4edab5u); return; }  /* 004eda9d JE 0x4edab5 */
    c->eip = 0x4eda9du; recomp_jump(c, 0x4eda9fu); return;
}
__attribute__((noinline)) void fn_004eda9f(X86 *RECOMP_CTX c) {
    {   /* 004eda9f SUB ESP,0x8 */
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
    {   /* 004edaa2 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004edaa5 PUSH 0xa05358 */
        uint32_t v_ = 0xa05358u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edaaa CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edaafu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4edaaau; recomp_jump(c, 0x4edaafu); return;
}
__attribute__((noinline)) void fn_004edaaf(X86 *RECOMP_CTX c) {
    {   /* 004edaaf ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edab2 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edab4 RET */
}
__attribute__((noinline)) void fn_004edab5(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004edab5 FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edab7 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edab9 RET */
}
__attribute__((noinline)) void fn_004edac0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004edac0 FLD double ptr [0x9fb158] */
    {   /* 004edac6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004edac7 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004edacb FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 004edacd MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 004edad3 MOV EAX,dword ptr [ECX] */
    {   /* 004edad5 CALL dword ptr [EAX + 0x208] */
        uint32_t t_ = rd32((c->r[0] + 0x208u));
        c->r[4] -= 4; wr32(c->r[4], 0x4edadbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4edad5u; recomp_jump(c, 0x4edadbu); return;
}
__attribute__((noinline)) void fn_004edadb(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 004edadb MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 004edadf FILD dword ptr [ESP + 0x14] */
    wrf64(c->r[6], ST(c, 0));  /* 004edae3 FST double ptr [ESI] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004edae5 MOV AL,byte ptr [0xadb894] */
    {   /* 004edaea TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004edaec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4edaedu; recomp_jump(c, 0x4edb05u); return; }  /* 004edaed JE 0x4edb05 */
    c->eip = 0x4edaedu; recomp_jump(c, 0x4edaefu); return;
}
__attribute__((noinline)) void fn_004edaef(X86 *RECOMP_CTX c) {
    {   /* 004edaef SUB ESP,0x8 */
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
    {   /* 004edaf2 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004edaf5 PUSH 0xa05370 */
        uint32_t v_ = 0xa05370u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edafa CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edaffu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4edafau; recomp_jump(c, 0x4edaffu); return;
}
__attribute__((noinline)) void fn_004edaff(X86 *RECOMP_CTX c) {
    {   /* 004edaff ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edb02 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edb04 RET */
}
__attribute__((noinline)) void fn_004edb05(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004edb05 FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edb07 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edb09 RET */
}
__attribute__((noinline)) void fn_004edb10(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004edb10 FLD double ptr [0x9fb158] */
    {   /* 004edb16 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 004edb17 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 004edb1b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edb1c FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 004edb1e MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 004edb22 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edb23 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004edb25 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edb27u; recomp_jump(c, 0x4edb4cu); return; }  /* 004edb27 JE 0x4edb4c */
    c->eip = 0x4edb27u; recomp_jump(c, 0x4edb29u); return;
}
__attribute__((noinline)) void fn_004edb29(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004edb29 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004edb2b MOV ECX,ESI */
    {   /* 004edb2d CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4edb33u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4edb2du; recomp_jump(c, 0x4edb33u); return;
}
__attribute__((noinline)) void fn_004edb33(X86 *RECOMP_CTX c) {
    {   /* 004edb33 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edb35u; recomp_jump(c, 0x4edb4cu); return; }  /* 004edb35 JE 0x4edb4c */
    c->eip = 0x4edb35u; recomp_jump(c, 0x4edb37u); return;
}
__attribute__((noinline)) void fn_004edb37(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004edb37 MOV ECX,ESI */
    c->r[7] = c->r[6];  /* 004edb39 MOV EDI,ESI */
    {   /* 004edb3b CALL 0x5d53b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edb40u);
        recomp_call(c, 0x5d53b0u);
    }
    c->eip = 0x4edb3bu; recomp_jump(c, 0x4edb40u); return;
}
__attribute__((noinline)) void fn_004edb40(X86 *RECOMP_CTX c) {
    {   /* 004edb40 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edb42u; recomp_jump(c, 0x4edb4cu); return; }  /* 004edb42 JE 0x4edb4c */
    c->eip = 0x4edb42u; recomp_jump(c, 0x4edb44u); return;
}
__attribute__((noinline)) void fn_004edb44(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004edb44 FLD double ptr [0x9ebfb8] */
    {   /* 004edb4a FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4edb4au; recomp_jump(c, 0x4edb4cu); return;
}
__attribute__((noinline)) void fn_004edb4c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004edb4c MOV AL,byte ptr [0xadb894] */
    {   /* 004edb51 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edb53u; recomp_jump(c, 0x4edb87u); return; }  /* 004edb53 JE 0x4edb87 */
    c->eip = 0x4edb53u; recomp_jump(c, 0x4edb55u); return;
}
__attribute__((noinline)) void fn_004edb55(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004edb55 FLD double ptr [0x9fb158] */
    {   /* 004edb5b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[3]));  /* 004edb5c FLD double ptr [EBX] */
    {   /* 004edb5e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004edb60 FNSTSW AX */
    {   /* 004edb62 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4edb65u; recomp_jump(c, 0x4edb7au); return; }  /* 004edb65 JNP 0x4edb7a */
    c->eip = 0x4edb65u; recomp_jump(c, 0x4edb67u); return;
}
__attribute__((noinline)) void fn_004edb67(X86 *RECOMP_CTX c) {
    {   /* 004edb67 PUSH 0xa053a4 */
        uint32_t v_ = 0xa053a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edb6c CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edb71u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4edb6cu; recomp_jump(c, 0x4edb71u); return;
}
__attribute__((noinline)) void fn_004edb71(X86 *RECOMP_CTX c) {
    {   /* 004edb71 ADD ESP,0x8 */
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
    {   /* 004edb74 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004edb75 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edb76 MOV AL,0x1 */
    {   /* 004edb78 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edb79 RET */
}
__attribute__((noinline)) void fn_004edb7a(X86 *RECOMP_CTX c) {
    {   /* 004edb7a PUSH 0xa05388 */
        uint32_t v_ = 0xa05388u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edb7f CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edb84u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4edb7fu; recomp_jump(c, 0x4edb84u); return;
}
__attribute__((noinline)) void fn_004edb84(X86 *RECOMP_CTX c) {
    {   /* 004edb84 ADD ESP,0x8 */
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
    c->eip = 0x4edb84u; recomp_jump(c, 0x4edb87u); return;
}
__attribute__((noinline)) void fn_004edb87(X86 *RECOMP_CTX c) {
    {   /* 004edb87 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004edb88 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edb89 MOV AL,0x1 */
    {   /* 004edb8b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edb8c RET */
}
__attribute__((noinline)) void fn_004edb90(X86 *RECOMP_CTX c) {
    {   /* 004edb90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004edb91 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004edb95 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edb97u; recomp_jump(c, 0x4edbe5u); return; }  /* 004edb97 JE 0x4edbe5 */
    c->eip = 0x4edb97u; recomp_jump(c, 0x4edb99u); return;
}
__attribute__((noinline)) void fn_004edb99(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004edb99 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004edb9b MOV ECX,ESI */
    {   /* 004edb9d CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4edba3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4edb9du; recomp_jump(c, 0x4edba3u); return;
}
__attribute__((noinline)) void fn_004edba3(X86 *RECOMP_CTX c) {
    {   /* 004edba3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edba5u; recomp_jump(c, 0x4edbe5u); return; }  /* 004edba5 JE 0x4edbe5 */
    c->eip = 0x4edba5u; recomp_jump(c, 0x4edba7u); return;
}
__attribute__((noinline)) void fn_004edba7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004edba7 MOV ECX,ESI */
    {   /* 004edba9 CALL 0x5ee470 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edbaeu);
        recomp_call(c, 0x5ee470u);
    }
    c->eip = 0x4edba9u; recomp_jump(c, 0x4edbaeu); return;
}
__attribute__((noinline)) void fn_004edbae(X86 *RECOMP_CTX c) {
    {   /* 004edbae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 004edbb0 MOV dword ptr [ESP + 0x8],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 004edbb4 FILD dword ptr [ESP + 0x8] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4edbb8u; recomp_jump(c, 0x4edbc0u); return; }  /* 004edbb8 JGE 0x4edbc0 */
    c->eip = 0x4edbb8u; recomp_jump(c, 0x4edbbau); return;
}
__attribute__((noinline)) void fn_004edbba(X86 *RECOMP_CTX c) {
    {   /* 004edbba FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x4edbbau; recomp_jump(c, 0x4edbc0u); return;
}
__attribute__((noinline)) void fn_004edbc0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004edbc0 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 004edbc4 FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004edbc6 MOV AL,byte ptr [0xadb894] */
    {   /* 004edbcb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edbcdu; recomp_jump(c, 0x4edbe5u); return; }  /* 004edbcd JE 0x4edbe5 */
    c->eip = 0x4edbcdu; recomp_jump(c, 0x4edbcfu); return;
}
__attribute__((noinline)) void fn_004edbcf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004edbcf MOV ECX,ESI */
    {   /* 004edbd1 CALL 0x5ee470 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edbd6u);
        recomp_call(c, 0x5ee470u);
    }
    c->eip = 0x4edbd1u; recomp_jump(c, 0x4edbd6u); return;
}
__attribute__((noinline)) void fn_004edbd6(X86 *RECOMP_CTX c) {
    {   /* 004edbd6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edbd7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edbd8 PUSH 0xa053c0 */
        uint32_t v_ = 0xa053c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edbdd CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edbe2u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4edbddu; recomp_jump(c, 0x4edbe2u); return;
}
__attribute__((noinline)) void fn_004edbe2(X86 *RECOMP_CTX c) {
    {   /* 004edbe2 ADD ESP,0xc */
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
    c->eip = 0x4edbe2u; recomp_jump(c, 0x4edbe5u); return;
}
__attribute__((noinline)) void fn_004edbe5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edbe5 MOV AL,0x1 */
    {   /* 004edbe7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edbe8 RET */
}
__attribute__((noinline)) void fn_004edbf0(X86 *RECOMP_CTX c) {
    {   /* 004edbf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004edbf1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004edbf5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edbf7u; recomp_jump(c, 0x4edc49u); return; }  /* 004edbf7 JE 0x4edc49 */
    c->eip = 0x4edbf7u; recomp_jump(c, 0x4edbf9u); return;
}
__attribute__((noinline)) void fn_004edbf9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004edbf9 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004edbfb MOV ECX,ESI */
    {   /* 004edbfd CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4edc03u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4edbfdu; recomp_jump(c, 0x4edc03u); return;
}
__attribute__((noinline)) void fn_004edc03(X86 *RECOMP_CTX c) {
    {   /* 004edc03 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edc05u; recomp_jump(c, 0x4edc49u); return; }  /* 004edc05 JE 0x4edc49 */
    c->eip = 0x4edc05u; recomp_jump(c, 0x4edc07u); return;
}
__attribute__((noinline)) void fn_004edc07(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 004edc07 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 004edc0a CALL 0x41d4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edc0fu);
        recomp_call(c, 0x41d4e0u);
    }
    c->eip = 0x4edc0au; recomp_jump(c, 0x4edc0fu); return;
}
__attribute__((noinline)) void fn_004edc0f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004edc0f MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 004edc13 MOV dword ptr [ESP + 0x8],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 004edc17 FILD dword ptr [ESP + 0x8] */
    fpush_st(c, 0);  /* 004edc1b FLD ST0 */
    {   /* 004edc1d FSTP double ptr [ECX] */
        wrf64(c->r[1], ST(c, 0));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004edc1f MOV AL,byte ptr [0xadb894] */
    {   /* 004edc24 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edc26u; recomp_jump(c, 0x4edc47u); return; }  /* 004edc26 JE 0x4edc47 */
    c->eip = 0x4edc26u; recomp_jump(c, 0x4edc28u); return;
}
__attribute__((noinline)) void fn_004edc28(X86 *RECOMP_CTX c) {
    {   /* 004edc28 SUB ESP,0x8 */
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
    c->r[1] = c->r[6];  /* 004edc2b MOV ECX,ESI */
    {   /* 004edc2d FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004edc30 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edc35u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x4edc30u; recomp_jump(c, 0x4edc35u); return;
}
__attribute__((noinline)) void fn_004edc35(X86 *RECOMP_CTX c) {
    {   /* 004edc35 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edc36 PUSH 0xa053e4 */
        uint32_t v_ = 0xa053e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edc3b CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edc40u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4edc3bu; recomp_jump(c, 0x4edc40u); return;
}
__attribute__((noinline)) void fn_004edc40(X86 *RECOMP_CTX c) {
    {   /* 004edc40 ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edc43 MOV AL,0x1 */
    {   /* 004edc45 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edc46 RET */
}
__attribute__((noinline)) void fn_004edc47(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004edc47 FSTP ST0 */
    c->eip = 0x4edc47u; recomp_jump(c, 0x4edc49u); return;
}
__attribute__((noinline)) void fn_004edc49(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edc49 MOV AL,0x1 */
    {   /* 004edc4b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edc4c RET */
}
__attribute__((noinline)) void fn_004edc50(X86 *RECOMP_CTX c) {
    {   /* 004edc50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edc51 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 004edc52 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 004edc56 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004edc58 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edc5au; recomp_jump(c, 0x4edc6cu); return; }  /* 004edc5a JE 0x4edc6c */
    c->eip = 0x4edc5au; recomp_jump(c, 0x4edc5cu); return;
}
__attribute__((noinline)) void fn_004edc5c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004edc5c MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004edc5e MOV ECX,EDI */
    {   /* 004edc60 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4edc66u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4edc60u; recomp_jump(c, 0x4edc66u); return;
}
__attribute__((noinline)) void fn_004edc66(X86 *RECOMP_CTX c) {
    {   /* 004edc66 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edc68u; recomp_jump(c, 0x4edc6cu); return; }  /* 004edc68 JE 0x4edc6c */
    c->eip = 0x4edc68u; recomp_jump(c, 0x4edc6au); return;
}
__attribute__((noinline)) void fn_004edc6a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 004edc6a MOV ESI,EDI */
    c->eip = 0x4edc6au; recomp_jump(c, 0x4edc6cu); return;
}
__attribute__((noinline)) void fn_004edc6c(X86 *RECOMP_CTX c) {
    {   /* 004edc6c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, rdf64(0x9fb158u));  /* 004edc6e FLD double ptr [0x9fb158] */
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004edc74 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004edc78 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4edc7au; recomp_jump(c, 0x4edcc4u); return; }  /* 004edc7a JE 0x4edcc4 */
    c->eip = 0x4edc7au; recomp_jump(c, 0x4edc7cu); return;
}
__attribute__((noinline)) void fn_004edc7c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 004edc7c MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 004edc7f MOV EDX,dword ptr [ECX] */
    {   /* 004edc81 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edc83 CALL dword ptr [EDX + 0xec] */
        uint32_t t_ = rd32((c->r[2] + 0xecu));
        c->r[4] -= 4; wr32(c->r[4], 0x4edc89u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4edc83u; recomp_jump(c, 0x4edc89u); return;
}
__attribute__((noinline)) void fn_004edc89(X86 *RECOMP_CTX c) {
    {   /* 004edc89 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edc8bu; recomp_jump(c, 0x4edc95u); return; }  /* 004edc8b JE 0x4edc95 */
    c->eip = 0x4edc8bu; recomp_jump(c, 0x4edc8du); return;
}
__attribute__((noinline)) void fn_004edc8d(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004edc8d FLD double ptr [0x9ebfb8] */
    {   /* 004edc93 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4edc93u; recomp_jump(c, 0x4edc95u); return;
}
__attribute__((noinline)) void fn_004edc95(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004edc95 MOV AL,byte ptr [0xadb894] */
    {   /* 004edc9a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edc9cu; recomp_jump(c, 0x4edcc4u); return; }  /* 004edc9c JE 0x4edcc4 */
    c->eip = 0x4edc9cu; recomp_jump(c, 0x4edc9eu); return;
}
__attribute__((noinline)) void fn_004edc9e(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004edc9e FLD double ptr [0x9fb158] */
    fpush(c, rdf64(c->r[7]));  /* 004edca4 FLD double ptr [EDI] */
    {   /* 004edca6 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004edca8 FNSTSW AX */
    {   /* 004edcaa TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4edcadu; recomp_jump(c, 0x4edcc4u); return; }  /* 004edcad JNP 0x4edcc4 */
    c->eip = 0x4edcadu; recomp_jump(c, 0x4edcafu); return;
}
__attribute__((noinline)) void fn_004edcaf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004edcaf MOV ECX,ESI */
    {   /* 004edcb1 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edcb6u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x4edcb1u; recomp_jump(c, 0x4edcb6u); return;
}
__attribute__((noinline)) void fn_004edcb6(X86 *RECOMP_CTX c) {
    {   /* 004edcb6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edcb7 PUSH 0xa05410 */
        uint32_t v_ = 0xa05410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edcbc CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edcc1u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4edcbcu; recomp_jump(c, 0x4edcc1u); return;
}
__attribute__((noinline)) void fn_004edcc1(X86 *RECOMP_CTX c) {
    {   /* 004edcc1 ADD ESP,0x8 */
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
    c->eip = 0x4edcc1u; recomp_jump(c, 0x4edcc4u); return;
}
__attribute__((noinline)) void fn_004edcc4(X86 *RECOMP_CTX c) {
    {   /* 004edcc4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edcc5 MOV AL,0x1 */
    {   /* 004edcc7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edcc8 RET */
}
__attribute__((noinline)) void fn_004edcd0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004edcd0 MOV ECX,dword ptr [0xad51d4] */
    {   /* 004edcd6 CALL 0x649540 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edcdbu);
        recomp_call(c, 0x649540u);
    }
    c->eip = 0x4edcd6u; recomp_jump(c, 0x4edcdbu); return;
}
__attribute__((noinline)) void fn_004edcdb(X86 *RECOMP_CTX c) {
    {   /* 004edcdb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004edcdd MOV EAX,dword ptr [ESP + 0x10] */
    if (c->eflags_zf) { c->eip = 0x4edce1u; recomp_jump(c, 0x4edcebu); return; }  /* 004edce1 JE 0x4edceb */
    c->eip = 0x4edce1u; recomp_jump(c, 0x4edce3u); return;
}
__attribute__((noinline)) void fn_004edce3(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004edce3 FLD double ptr [0x9ebfb8] */
    {   /* 004edce9 FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4edce9u; recomp_jump(c, 0x4edcebu); return;
}
__attribute__((noinline)) void fn_004edceb(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004edceb MOV CL,byte ptr [0xadb894] */
    {   /* 004edcf1 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edcf3u; recomp_jump(c, 0x4edd23u); return; }  /* 004edcf3 JE 0x4edd23 */
    c->eip = 0x4edcf3u; recomp_jump(c, 0x4edcf5u); return;
}
__attribute__((noinline)) void fn_004edcf5(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004edcf5 FLD double ptr [0x9fb158] */
    fpush(c, rdf64(c->r[0]));  /* 004edcfb FLD double ptr [EAX] */
    {   /* 004edcfd FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004edcff FNSTSW AX */
    {   /* 004edd01 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4edd04u; recomp_jump(c, 0x4edd16u); return; }  /* 004edd04 JNP 0x4edd16 */
    c->eip = 0x4edd04u; recomp_jump(c, 0x4edd06u); return;
}
__attribute__((noinline)) void fn_004edd06(X86 *RECOMP_CTX c) {
    {   /* 004edd06 PUSH 0xa0543c */
        uint32_t v_ = 0xa0543cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edd0b CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edd10u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4edd0bu; recomp_jump(c, 0x4edd10u); return;
}
__attribute__((noinline)) void fn_004edd10(X86 *RECOMP_CTX c) {
    {   /* 004edd10 ADD ESP,0x4 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edd13 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edd15 RET */
}
__attribute__((noinline)) void fn_004edd16(X86 *RECOMP_CTX c) {
    {   /* 004edd16 PUSH 0xa05428 */
        uint32_t v_ = 0xa05428u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edd1b CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edd20u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4edd1bu; recomp_jump(c, 0x4edd20u); return;
}
__attribute__((noinline)) void fn_004edd20(X86 *RECOMP_CTX c) {
    {   /* 004edd20 ADD ESP,0x4 */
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
    c->eip = 0x4edd20u; recomp_jump(c, 0x4edd23u); return;
}
__attribute__((noinline)) void fn_004edd23(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edd23 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edd25 RET */
}
__attribute__((noinline)) void fn_004edd30(X86 *RECOMP_CTX c) {
    {   /* 004edd30 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edd31 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edd32 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 004edd33 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 004edd37 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004edd39 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edd3bu; recomp_jump(c, 0x4edd4du); return; }  /* 004edd3b JE 0x4edd4d */
    c->eip = 0x4edd3bu; recomp_jump(c, 0x4edd3du); return;
}
__attribute__((noinline)) void fn_004edd3d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004edd3d MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004edd3f MOV ECX,EDI */
    {   /* 004edd41 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4edd47u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4edd41u; recomp_jump(c, 0x4edd47u); return;
}
__attribute__((noinline)) void fn_004edd47(X86 *RECOMP_CTX c) {
    {   /* 004edd47 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edd49u; recomp_jump(c, 0x4edd4du); return; }  /* 004edd49 JE 0x4edd4d */
    c->eip = 0x4edd49u; recomp_jump(c, 0x4edd4bu); return;
}
__attribute__((noinline)) void fn_004edd4b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 004edd4b MOV ESI,EDI */
    c->eip = 0x4edd4bu; recomp_jump(c, 0x4edd4du); return;
}
__attribute__((noinline)) void fn_004edd4d(X86 *RECOMP_CTX c) {
    {   /* 004edd4d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, rdf64(0x9fb158u));  /* 004edd4f FLD double ptr [0x9fb158] */
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 004edd55 MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 004edd59 FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4edd5bu; recomp_jump(c, 0x4eddadu); return; }  /* 004edd5b JE 0x4eddad */
    c->eip = 0x4edd5bu; recomp_jump(c, 0x4edd5du); return;
}
__attribute__((noinline)) void fn_004edd5d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004edd5d MOV ECX,ESI */
    {   /* 004edd5f CALL 0x4cd4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edd64u);
        recomp_call(c, 0x4cd4d0u);
    }
    c->eip = 0x4edd5fu; recomp_jump(c, 0x4edd64u); return;
}
__attribute__((noinline)) void fn_004edd64(X86 *RECOMP_CTX c) {
    {   /* 004edd64 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edd66u; recomp_jump(c, 0x4eddadu); return; }  /* 004edd66 JE 0x4eddad */
    c->eip = 0x4edd66u; recomp_jump(c, 0x4edd68u); return;
}
__attribute__((noinline)) void fn_004edd68(X86 *RECOMP_CTX c) {
    {   /* 004edd68 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edd69 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edd6a CALL 0x47f440 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edd6fu);
        recomp_call(c, 0x47f440u);
    }
    c->eip = 0x4edd6au; recomp_jump(c, 0x4edd6fu); return;
}
__attribute__((noinline)) void fn_004edd6f(X86 *RECOMP_CTX c) {
    {   /* 004edd6f ADD ESP,0x8 */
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
    {   /* 004edd72 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edd74u; recomp_jump(c, 0x4eddadu); return; }  /* 004edd74 JE 0x4eddad */
    c->eip = 0x4edd74u; recomp_jump(c, 0x4edd76u); return;
}
__attribute__((noinline)) void fn_004edd76(X86 *RECOMP_CTX c) {
    {   /* 004edd76 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edd78 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 004edd7a MOV ECX,EAX */
    {   /* 004edd7c CALL 0x481770 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edd81u);
        recomp_call(c, 0x481770u);
    }
    c->eip = 0x4edd7cu; recomp_jump(c, 0x4edd81u); return;
}
__attribute__((noinline)) void fn_004edd81(X86 *RECOMP_CTX c) {
    {   /* 004edd81 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edd83u; recomp_jump(c, 0x4eddadu); return; }  /* 004edd83 JE 0x4eddad */
    c->eip = 0x4edd83u; recomp_jump(c, 0x4edd85u); return;
}
__attribute__((noinline)) void fn_004edd85(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 004edd85 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 004edd88 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edd8au; recomp_jump(c, 0x4eddadu); return; }  /* 004edd8a JE 0x4eddad */
    c->eip = 0x4edd8au; recomp_jump(c, 0x4edd8cu); return;
}
__attribute__((noinline)) void fn_004edd8c(X86 *RECOMP_CTX c) {
    {   /* 004edd8c CMP byte ptr [EAX + 0x4],0x14 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4edd90u; recomp_jump(c, 0x4eddadu); return; }  /* 004edd90 JNE 0x4eddad */
    c->eip = 0x4edd90u; recomp_jump(c, 0x4edd92u); return;
}
__attribute__((noinline)) void fn_004edd92(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004edd92 MOV ECX,EAX */
    {   /* 004edd94 CALL 0x4ac370 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edd99u);
        recomp_call(c, 0x4ac370u);
    }
    c->eip = 0x4edd94u; recomp_jump(c, 0x4edd99u); return;
}
__attribute__((noinline)) void fn_004edd99(X86 *RECOMP_CTX c) {
    {   /* 004edd99 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4edd9bu; recomp_jump(c, 0x4edda5u); return; }  /* 004edd9b JNE 0x4edda5 */
    c->eip = 0x4edd9bu; recomp_jump(c, 0x4edd9du); return;
}
__attribute__((noinline)) void fn_004edd9d(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004edd9d FLD double ptr [0x9ebfb8] */
    c->eip = 0x4edda3u; recomp_jump(c, 0x4eddabu); return;  /* 004edda3 JMP 0x4eddab */
}
__attribute__((noinline)) void fn_004edda5(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fc1b8u));  /* 004edda5 FLD double ptr [0x9fc1b8] */
    c->eip = 0x4edda5u; recomp_jump(c, 0x4eddabu); return;
}
__attribute__((noinline)) void fn_004eddab(X86 *RECOMP_CTX c) {
    {   /* 004eddab FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4eddabu; recomp_jump(c, 0x4eddadu); return;
}
__attribute__((noinline)) void fn_004eddad(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eddad MOV AL,byte ptr [0xadb894] */
    {   /* 004eddb2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eddb4u; recomp_jump(c, 0x4eddcbu); return; }  /* 004eddb4 JE 0x4eddcb */
    c->eip = 0x4eddb4u; recomp_jump(c, 0x4eddb6u); return;
}
__attribute__((noinline)) void fn_004eddb6(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[3]));  /* 004eddb6 FLD double ptr [EBX] */
    {   /* 004eddb8 SUB ESP,0x8 */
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
    {   /* 004eddbb FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004eddbe PUSH 0xa0544c */
        uint32_t v_ = 0xa0544cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eddc3 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eddc8u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eddc3u; recomp_jump(c, 0x4eddc8u); return;
}
__attribute__((noinline)) void fn_004eddc8(X86 *RECOMP_CTX c) {
    {   /* 004eddc8 ADD ESP,0xc */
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
    c->eip = 0x4eddc8u; recomp_jump(c, 0x4eddcbu); return;
}
__attribute__((noinline)) void fn_004eddcb(X86 *RECOMP_CTX c) {
    {   /* 004eddcb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004eddcc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eddcd MOV AL,0x1 */
    {   /* 004eddcf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eddd0 RET */
}
__attribute__((noinline)) void fn_004edde0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 004edde0 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32(0xad51d4u);  /* 004edde4 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32((c->r[1] + c->r[0] * 4u + 0x658u));  /* 004eddea MOV EDX,dword ptr [ECX + EAX*0x4 + 0x658] */
    fpush_int(c, (int32_t)rd32((c->r[1] + c->r[0] * 4u + 0x658u)));  /* 004eddf1 FILD dword ptr [ECX + EAX*0x4 + 0x658] */
    {   /* 004eddf8 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4eddfau; recomp_jump(c, 0x4ede02u); return; }  /* 004eddfa JGE 0x4ede02 */
    c->eip = 0x4eddfau; recomp_jump(c, 0x4eddfcu); return;
}
__attribute__((noinline)) void fn_004eddfc(X86 *RECOMP_CTX c) {
    {   /* 004eddfc FADD double ptr [0x9ebfc0] */
        double v_ = rdf64(0x9ebfc0u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x4eddfcu; recomp_jump(c, 0x4ede02u); return;
}
__attribute__((noinline)) void fn_004ede02(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ede02 MOV EAX,dword ptr [ESP + 0x10] */
    fpush_st(c, 0);  /* 004ede06 FLD ST0 */
    {   /* 004ede08 FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ede0a MOV AL,byte ptr [0xadb894] */
    {   /* 004ede0f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ede11u; recomp_jump(c, 0x4ede29u); return; }  /* 004ede11 JE 0x4ede29 */
    c->eip = 0x4ede11u; recomp_jump(c, 0x4ede13u); return;
}
__attribute__((noinline)) void fn_004ede13(X86 *RECOMP_CTX c) {
    {   /* 004ede13 SUB ESP,0x8 */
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
    {   /* 004ede16 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ede19 PUSH 0xa05470 */
        uint32_t v_ = 0xa05470u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ede1e CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ede23u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ede1eu; recomp_jump(c, 0x4ede23u); return;
}
__attribute__((noinline)) void fn_004ede23(X86 *RECOMP_CTX c) {
    {   /* 004ede23 ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ede26 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ede28 RET */
}
__attribute__((noinline)) void fn_004ede29(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 004ede29 FSTP ST0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ede2b MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ede2d RET */
}
__attribute__((noinline)) void fn_004ede30(X86 *RECOMP_CTX c) {
    {   /* 004ede30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ede31 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 004ede32 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 004ede36 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ede38 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ede3au; recomp_jump(c, 0x4ede4cu); return; }  /* 004ede3a JE 0x4ede4c */
    c->eip = 0x4ede3au; recomp_jump(c, 0x4ede3cu); return;
}
__attribute__((noinline)) void fn_004ede3c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004ede3c MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004ede3e MOV ECX,EDI */
    {   /* 004ede40 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ede46u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ede40u; recomp_jump(c, 0x4ede46u); return;
}
__attribute__((noinline)) void fn_004ede46(X86 *RECOMP_CTX c) {
    {   /* 004ede46 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ede48u; recomp_jump(c, 0x4ede4cu); return; }  /* 004ede48 JE 0x4ede4c */
    c->eip = 0x4ede48u; recomp_jump(c, 0x4ede4au); return;
}
__attribute__((noinline)) void fn_004ede4a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 004ede4a MOV ESI,EDI */
    c->eip = 0x4ede4au; recomp_jump(c, 0x4ede4cu); return;
}
__attribute__((noinline)) void fn_004ede4c(X86 *RECOMP_CTX c) {
    {   /* 004ede4c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, rdf64(0x9fb158u));  /* 004ede4e FLD double ptr [0x9fb158] */
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ede54 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ede58 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ede5au; recomp_jump(c, 0x4edeb6u); return; }  /* 004ede5a JE 0x4edeb6 */
    c->eip = 0x4ede5au; recomp_jump(c, 0x4ede5cu); return;
}
__attribute__((noinline)) void fn_004ede5c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ede5c MOV ECX,ESI */
    {   /* 004ede5e CALL 0x4d1230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ede63u);
        recomp_call(c, 0x4d1230u);
    }
    c->eip = 0x4ede5eu; recomp_jump(c, 0x4ede63u); return;
}
__attribute__((noinline)) void fn_004ede63(X86 *RECOMP_CTX c) {
    {   /* 004ede63 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ede65u; recomp_jump(c, 0x4ede6fu); return; }  /* 004ede65 JE 0x4ede6f */
    c->eip = 0x4ede65u; recomp_jump(c, 0x4ede67u); return;
}
__attribute__((noinline)) void fn_004ede67(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ede67 FLD double ptr [0x9ebfb8] */
    {   /* 004ede6d FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ede6du; recomp_jump(c, 0x4ede6fu); return;
}
__attribute__((noinline)) void fn_004ede6f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ede6f MOV AL,byte ptr [0xadb894] */
    {   /* 004ede74 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ede76u; recomp_jump(c, 0x4edeb6u); return; }  /* 004ede76 JE 0x4edeb6 */
    c->eip = 0x4ede76u; recomp_jump(c, 0x4ede78u); return;
}
__attribute__((noinline)) void fn_004ede78(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ede78 FLD double ptr [0x9fb158] */
    c->r[1] = c->r[6];  /* 004ede7e MOV ECX,ESI */
    fpush(c, rdf64(c->r[7]));  /* 004ede80 FLD double ptr [EDI] */
    {   /* 004ede82 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ede84 FNSTSW AX */
    {   /* 004ede86 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4ede89u; recomp_jump(c, 0x4edea3u); return; }  /* 004ede89 JNP 0x4edea3 */
    c->eip = 0x4ede89u; recomp_jump(c, 0x4ede8bu); return;
}
__attribute__((noinline)) void fn_004ede8b(X86 *RECOMP_CTX c) {
    {   /* 004ede8b CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ede90u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x4ede8bu; recomp_jump(c, 0x4ede90u); return;
}
__attribute__((noinline)) void fn_004ede90(X86 *RECOMP_CTX c) {
    {   /* 004ede90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ede91 PUSH 0xa054a4 */
        uint32_t v_ = 0xa054a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ede96 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ede9bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ede96u; recomp_jump(c, 0x4ede9bu); return;
}
__attribute__((noinline)) void fn_004ede9b(X86 *RECOMP_CTX c) {
    {   /* 004ede9b ADD ESP,0x8 */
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
    {   /* 004ede9e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ede9f MOV AL,0x1 */
    {   /* 004edea1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edea2 RET */
}
__attribute__((noinline)) void fn_004edea3(X86 *RECOMP_CTX c) {
    {   /* 004edea3 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edea8u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x4edea3u; recomp_jump(c, 0x4edea8u); return;
}
__attribute__((noinline)) void fn_004edea8(X86 *RECOMP_CTX c) {
    {   /* 004edea8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edea9 PUSH 0xa05490 */
        uint32_t v_ = 0xa05490u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edeae CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edeb3u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4edeaeu; recomp_jump(c, 0x4edeb3u); return;
}
__attribute__((noinline)) void fn_004edeb3(X86 *RECOMP_CTX c) {
    {   /* 004edeb3 ADD ESP,0x8 */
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
    c->eip = 0x4edeb3u; recomp_jump(c, 0x4edeb6u); return;
}
__attribute__((noinline)) void fn_004edeb6(X86 *RECOMP_CTX c) {
    {   /* 004edeb6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edeb7 MOV AL,0x1 */
    {   /* 004edeb9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edeba RET */
}
__attribute__((noinline)) void fn_004edec0(X86 *RECOMP_CTX c) {
    {   /* 004edec0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edec1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 004edec2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 004edec6 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004edec8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edecau; recomp_jump(c, 0x4ededcu); return; }  /* 004edeca JE 0x4ededc */
    c->eip = 0x4edecau; recomp_jump(c, 0x4edeccu); return;
}
__attribute__((noinline)) void fn_004edecc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004edecc MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004edece MOV ECX,EDI */
    {   /* 004eded0 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eded6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eded0u; recomp_jump(c, 0x4eded6u); return;
}
__attribute__((noinline)) void fn_004eded6(X86 *RECOMP_CTX c) {
    {   /* 004eded6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eded8u; recomp_jump(c, 0x4ededcu); return; }  /* 004eded8 JE 0x4ededc */
    c->eip = 0x4eded8u; recomp_jump(c, 0x4ededau); return;
}
__attribute__((noinline)) void fn_004ededa(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 004ededa MOV ESI,EDI */
    c->eip = 0x4ededau; recomp_jump(c, 0x4ededcu); return;
}
__attribute__((noinline)) void fn_004ededc(X86 *RECOMP_CTX c) {
    {   /* 004ededc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, rdf64(0x9fb158u));  /* 004edede FLD double ptr [0x9fb158] */
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004edee4 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004edee8 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4edeeau; recomp_jump(c, 0x4edf5cu); return; }  /* 004edeea JE 0x4edf5c */
    c->eip = 0x4edeeau; recomp_jump(c, 0x4edeecu); return;
}
__attribute__((noinline)) void fn_004edeec(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004edeec MOV ECX,ESI */
    {   /* 004edeee CALL 0x4ce540 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edef3u);
        recomp_call(c, 0x4ce540u);
    }
    c->eip = 0x4edeeeu; recomp_jump(c, 0x4edef3u); return;
}
__attribute__((noinline)) void fn_004edef3(X86 *RECOMP_CTX c) {
    {   /* 004edef3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edef5u; recomp_jump(c, 0x4edf5cu); return; }  /* 004edef5 JE 0x4edf5c */
    c->eip = 0x4edef5u; recomp_jump(c, 0x4edef7u); return;
}
__attribute__((noinline)) void fn_004edef7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004edef7 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004edef9 MOV ECX,ESI */
    {   /* 004edefb CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4edf01u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4edefbu; recomp_jump(c, 0x4edf01u); return;
}
__attribute__((noinline)) void fn_004edf01(X86 *RECOMP_CTX c) {
    {   /* 004edf01 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edf03u; recomp_jump(c, 0x4edf15u); return; }  /* 004edf03 JE 0x4edf15 */
    c->eip = 0x4edf03u; recomp_jump(c, 0x4edf05u); return;
}
__attribute__((noinline)) void fn_004edf05(X86 *RECOMP_CTX c) {
    {   /* 004edf05 CMP EAX,dword ptr [0xadb8ac] */
        uint32_t a_ = c->r[0], b_ = rd32(0xadb8acu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4edf0bu; recomp_jump(c, 0x4edf15u); return; }  /* 004edf0b JNE 0x4edf15 */
    c->eip = 0x4edf0bu; recomp_jump(c, 0x4edf0du); return;
}
__attribute__((noinline)) void fn_004edf0d(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004edf0d FLD double ptr [0x9ebfb8] */
    {   /* 004edf13 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4edf13u; recomp_jump(c, 0x4edf15u); return;
}
__attribute__((noinline)) void fn_004edf15(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004edf15 MOV AL,byte ptr [0xadb894] */
    {   /* 004edf1a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edf1cu; recomp_jump(c, 0x4edf5cu); return; }  /* 004edf1c JE 0x4edf5c */
    c->eip = 0x4edf1cu; recomp_jump(c, 0x4edf1eu); return;
}
__attribute__((noinline)) void fn_004edf1e(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004edf1e FLD double ptr [0x9fb158] */
    c->r[1] = c->r[6];  /* 004edf24 MOV ECX,ESI */
    fpush(c, rdf64(c->r[7]));  /* 004edf26 FLD double ptr [EDI] */
    {   /* 004edf28 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004edf2a FNSTSW AX */
    {   /* 004edf2c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4edf2fu; recomp_jump(c, 0x4edf49u); return; }  /* 004edf2f JNP 0x4edf49 */
    c->eip = 0x4edf2fu; recomp_jump(c, 0x4edf31u); return;
}
__attribute__((noinline)) void fn_004edf31(X86 *RECOMP_CTX c) {
    {   /* 004edf31 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edf36u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x4edf31u; recomp_jump(c, 0x4edf36u); return;
}
__attribute__((noinline)) void fn_004edf36(X86 *RECOMP_CTX c) {
    {   /* 004edf36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edf37 PUSH 0xa054d0 */
        uint32_t v_ = 0xa054d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edf3c CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edf41u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4edf3cu; recomp_jump(c, 0x4edf41u); return;
}
__attribute__((noinline)) void fn_004edf41(X86 *RECOMP_CTX c) {
    {   /* 004edf41 ADD ESP,0x8 */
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
    {   /* 004edf44 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edf45 MOV AL,0x1 */
    {   /* 004edf47 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edf48 RET */
}
__attribute__((noinline)) void fn_004edf49(X86 *RECOMP_CTX c) {
    {   /* 004edf49 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edf4eu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x4edf49u; recomp_jump(c, 0x4edf4eu); return;
}
__attribute__((noinline)) void fn_004edf4e(X86 *RECOMP_CTX c) {
    {   /* 004edf4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edf4f PUSH 0xa054b4 */
        uint32_t v_ = 0xa054b4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004edf54 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edf59u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4edf54u; recomp_jump(c, 0x4edf59u); return;
}
__attribute__((noinline)) void fn_004edf59(X86 *RECOMP_CTX c) {
    {   /* 004edf59 ADD ESP,0x8 */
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
    c->eip = 0x4edf59u; recomp_jump(c, 0x4edf5cu); return;
}
__attribute__((noinline)) void fn_004edf5c(X86 *RECOMP_CTX c) {
    {   /* 004edf5c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edf5d MOV AL,0x1 */
    {   /* 004edf5f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edf60 RET */
}
__attribute__((noinline)) void fn_004edf70(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004edf70 FLD double ptr [0x9fb158] */
    {   /* 004edf76 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004edf77 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004edf7b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004edf7d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004edf7e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004edf82 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4edf84u; recomp_jump(c, 0x4edfb1u); return; }  /* 004edf84 JE 0x4edfb1 */
    c->eip = 0x4edf84u; recomp_jump(c, 0x4edf86u); return;
}
__attribute__((noinline)) void fn_004edf86(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004edf86 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004edf88 MOV ECX,ESI */
    {   /* 004edf8a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4edf90u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4edf8au; recomp_jump(c, 0x4edf90u); return;
}
__attribute__((noinline)) void fn_004edf90(X86 *RECOMP_CTX c) {
    {   /* 004edf90 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edf92u; recomp_jump(c, 0x4edfb1u); return; }  /* 004edf92 JE 0x4edfb1 */
    c->eip = 0x4edf92u; recomp_jump(c, 0x4edf94u); return;
}
__attribute__((noinline)) void fn_004edf94(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 004edf94 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 004edf97 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edf99u; recomp_jump(c, 0x4edfb1u); return; }  /* 004edf99 JE 0x4edfb1 */
    c->eip = 0x4edf99u; recomp_jump(c, 0x4edf9bu); return;
}
__attribute__((noinline)) void fn_004edf9b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 004edf9b MOV EDX,dword ptr [ECX] */
    {   /* 004edf9d CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x4edfa0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4edf9du; recomp_jump(c, 0x4edfa0u); return;
}
__attribute__((noinline)) void fn_004edfa0(X86 *RECOMP_CTX c) {
    {   /* 004edfa0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edfa2 MOV AL,0x1 */
    if (c->eflags_zf) { c->eip = 0x4edfa4u; recomp_jump(c, 0x4edfb3u); return; }  /* 004edfa4 JE 0x4edfb3 */
    c->eip = 0x4edfa4u; recomp_jump(c, 0x4edfa6u); return;
}
__attribute__((noinline)) void fn_004edfa6(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004edfa6 FLD double ptr [0x9ebfb8] */
    {   /* 004edfac FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    {   /* 004edfae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004edfaf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edfb0 RET */
}
__attribute__((noinline)) void fn_004edfb1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edfb1 MOV AL,0x1 */
    c->eip = 0x4edfb1u; recomp_jump(c, 0x4edfb3u); return;
}
__attribute__((noinline)) void fn_004edfb3(X86 *RECOMP_CTX c) {
    {   /* 004edfb3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004edfb4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edfb5 RET */
}
__attribute__((noinline)) void fn_004edfc0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004edfc0 FLD double ptr [0x9fb158] */
    {   /* 004edfc6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004edfc7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004edfcb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004edfcd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004edfce MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004edfd2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4edfd4u; recomp_jump(c, 0x4edffcu); return; }  /* 004edfd4 JE 0x4edffc */
    c->eip = 0x4edfd4u; recomp_jump(c, 0x4edfd6u); return;
}
__attribute__((noinline)) void fn_004edfd6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004edfd6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004edfd8 MOV ECX,ESI */
    {   /* 004edfda CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4edfe0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4edfdau; recomp_jump(c, 0x4edfe0u); return;
}
__attribute__((noinline)) void fn_004edfe0(X86 *RECOMP_CTX c) {
    {   /* 004edfe0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4edfe2u; recomp_jump(c, 0x4edffcu); return; }  /* 004edfe2 JE 0x4edffc */
    c->eip = 0x4edfe2u; recomp_jump(c, 0x4edfe4u); return;
}
__attribute__((noinline)) void fn_004edfe4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004edfe4 MOV ECX,ESI */
    {   /* 004edfe6 CALL 0x5d68c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4edfebu);
        recomp_call(c, 0x5d68c0u);
    }
    c->eip = 0x4edfe6u; recomp_jump(c, 0x4edfebu); return;
}
__attribute__((noinline)) void fn_004edfeb(X86 *RECOMP_CTX c) {
    {   /* 004edfeb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edfed MOV AL,0x1 */
    if (c->eflags_zf) { c->eip = 0x4edfefu; recomp_jump(c, 0x4edffeu); return; }  /* 004edfef JE 0x4edffe */
    c->eip = 0x4edfefu; recomp_jump(c, 0x4edff1u); return;
}
__attribute__((noinline)) void fn_004edff1(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004edff1 FLD double ptr [0x9ebfb8] */
    {   /* 004edff7 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    {   /* 004edff9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004edffa POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004edffb RET */
}
__attribute__((noinline)) void fn_004edffc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004edffc MOV AL,0x1 */
    c->eip = 0x4edffcu; recomp_jump(c, 0x4edffeu); return;
}
__attribute__((noinline)) void fn_004edffe(X86 *RECOMP_CTX c) {
    {   /* 004edffe POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004edfff POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee000 RET */
}
__attribute__((noinline)) void fn_004ee010(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ee010 MOV EAX,dword ptr [ESP + 0x10] */
    fpush(c, rdf64(0xa04bd8u));  /* 004ee014 FLD double ptr [0xa04bd8] */
    {   /* 004ee01a FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32(0xabe804u));  /* 004ee01c FILD dword ptr [0xabe804] */
    {   /* 004ee022 FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee024 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee026 RET */
}
__attribute__((noinline)) void fn_004ee030(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee030 FLD double ptr [0x9fb158] */
    {   /* 004ee036 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ee037 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ee03b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee03d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ee03e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ee042 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ee044u; recomp_jump(c, 0x4ee092u); return; }  /* 004ee044 JE 0x4ee092 */
    c->eip = 0x4ee044u; recomp_jump(c, 0x4ee046u); return;
}
__attribute__((noinline)) void fn_004ee046(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ee046 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ee048 MOV ECX,ESI */
    {   /* 004ee04a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee050u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee04au; recomp_jump(c, 0x4ee050u); return;
}
__attribute__((noinline)) void fn_004ee050(X86 *RECOMP_CTX c) {
    {   /* 004ee050 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee052u; recomp_jump(c, 0x4ee092u); return; }  /* 004ee052 JE 0x4ee092 */
    c->eip = 0x4ee052u; recomp_jump(c, 0x4ee054u); return;
}
__attribute__((noinline)) void fn_004ee054(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ee054 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ee056 MOV ECX,ESI */
    {   /* 004ee058 CALL dword ptr [EDX + 0x18c] */
        uint32_t t_ = rd32((c->r[2] + 0x18cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee05eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee058u; recomp_jump(c, 0x4ee05eu); return;
}
__attribute__((noinline)) void fn_004ee05e(X86 *RECOMP_CTX c) {
    {   /* 004ee05e CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x4ee061u; recomp_jump(c, 0x4ee06eu); return; }  /* 004ee061 JE 0x4ee06e */
    c->eip = 0x4ee061u; recomp_jump(c, 0x4ee063u); return;
}
__attribute__((noinline)) void fn_004ee063(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ee063 MOV ECX,ESI */
    {   /* 004ee065 CALL 0x5d2360 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee06au);
        recomp_call(c, 0x5d2360u);
    }
    c->eip = 0x4ee065u; recomp_jump(c, 0x4ee06au); return;
}
__attribute__((noinline)) void fn_004ee06a(X86 *RECOMP_CTX c) {
    {   /* 004ee06a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee06cu; recomp_jump(c, 0x4ee092u); return; }  /* 004ee06c JE 0x4ee092 */
    c->eip = 0x4ee06cu; recomp_jump(c, 0x4ee06eu); return;
}
__attribute__((noinline)) void fn_004ee06e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ee06e MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ee070 MOV ECX,ESI */
    {   /* 004ee072 CALL dword ptr [EAX + 0x380] */
        uint32_t t_ = rd32((c->r[0] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee078u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee072u; recomp_jump(c, 0x4ee078u); return;
}
__attribute__((noinline)) void fn_004ee078(X86 *RECOMP_CTX c) {
    {   /* 004ee078 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee07au; recomp_jump(c, 0x4ee08au); return; }  /* 004ee07a JNE 0x4ee08a */
    c->eip = 0x4ee07au; recomp_jump(c, 0x4ee07cu); return;
}
__attribute__((noinline)) void fn_004ee07c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ee07c MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ee07e MOV ECX,ESI */
    {   /* 004ee080 CALL dword ptr [EDX + 0x388] */
        uint32_t t_ = rd32((c->r[2] + 0x388u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee086u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee080u; recomp_jump(c, 0x4ee086u); return;
}
__attribute__((noinline)) void fn_004ee086(X86 *RECOMP_CTX c) {
    {   /* 004ee086 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee088u; recomp_jump(c, 0x4ee092u); return; }  /* 004ee088 JE 0x4ee092 */
    c->eip = 0x4ee088u; recomp_jump(c, 0x4ee08au); return;
}
__attribute__((noinline)) void fn_004ee08a(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ee08a FLD double ptr [0x9ebfb8] */
    {   /* 004ee090 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ee090u; recomp_jump(c, 0x4ee092u); return;
}
__attribute__((noinline)) void fn_004ee092(X86 *RECOMP_CTX c) {
    {   /* 004ee092 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee093 MOV AL,0x1 */
    {   /* 004ee095 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee096 RET */
}
__attribute__((noinline)) void fn_004ee0a0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee0a0 FLD double ptr [0x9fb158] */
    {   /* 004ee0a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ee0a7 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004ee0ab FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 004ee0ad MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 004ee0b3 MOV EAX,dword ptr [ECX] */
    {   /* 004ee0b5 CALL dword ptr [EAX + 0x380] */
        uint32_t t_ = rd32((c->r[0] + 0x380u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee0bbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee0b5u; recomp_jump(c, 0x4ee0bbu); return;
}
__attribute__((noinline)) void fn_004ee0bb(X86 *RECOMP_CTX c) {
    {   /* 004ee0bb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee0bdu; recomp_jump(c, 0x4ee0cfu); return; }  /* 004ee0bd JNE 0x4ee0cf */
    c->eip = 0x4ee0bdu; recomp_jump(c, 0x4ee0bfu); return;
}
__attribute__((noinline)) void fn_004ee0bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004ee0bf MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32((c->r[1] + 0x1e0u));  /* 004ee0c5 MOV EAX,dword ptr [ECX + 0x1e0] */
    {   /* 004ee0cb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee0cdu; recomp_jump(c, 0x4ee0d7u); return; }  /* 004ee0cd JE 0x4ee0d7 */
    c->eip = 0x4ee0cdu; recomp_jump(c, 0x4ee0cfu); return;
}
__attribute__((noinline)) void fn_004ee0cf(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ee0cf FLD double ptr [0x9ebfb8] */
    {   /* 004ee0d5 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ee0d5u; recomp_jump(c, 0x4ee0d7u); return;
}
__attribute__((noinline)) void fn_004ee0d7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ee0d7 MOV AL,byte ptr [0xadb894] */
    {   /* 004ee0dc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee0deu; recomp_jump(c, 0x4ee10fu); return; }  /* 004ee0de JE 0x4ee10f */
    c->eip = 0x4ee0deu; recomp_jump(c, 0x4ee0e0u); return;
}
__attribute__((noinline)) void fn_004ee0e0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee0e0 FLD double ptr [0x9fb158] */
    fpush(c, rdf64(c->r[6]));  /* 004ee0e6 FLD double ptr [ESI] */
    {   /* 004ee0e8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ee0ea FNSTSW AX */
    {   /* 004ee0ec TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4ee0efu; recomp_jump(c, 0x4ee102u); return; }  /* 004ee0ef JNP 0x4ee102 */
    c->eip = 0x4ee0efu; recomp_jump(c, 0x4ee0f1u); return;
}
__attribute__((noinline)) void fn_004ee0f1(X86 *RECOMP_CTX c) {
    {   /* 004ee0f1 PUSH 0xa05508 */
        uint32_t v_ = 0xa05508u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee0f6 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee0fbu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ee0f6u; recomp_jump(c, 0x4ee0fbu); return;
}
__attribute__((noinline)) void fn_004ee0fb(X86 *RECOMP_CTX c) {
    {   /* 004ee0fb ADD ESP,0x4 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee0fe MOV AL,0x1 */
    {   /* 004ee100 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee101 RET */
}
__attribute__((noinline)) void fn_004ee102(X86 *RECOMP_CTX c) {
    {   /* 004ee102 PUSH 0xa054e4 */
        uint32_t v_ = 0xa054e4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee107 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee10cu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ee107u; recomp_jump(c, 0x4ee10cu); return;
}
__attribute__((noinline)) void fn_004ee10c(X86 *RECOMP_CTX c) {
    {   /* 004ee10c ADD ESP,0x4 */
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
    c->eip = 0x4ee10cu; recomp_jump(c, 0x4ee10fu); return;
}
__attribute__((noinline)) void fn_004ee10f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee10f MOV AL,0x1 */
    {   /* 004ee111 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee112 RET */
}
__attribute__((noinline)) void fn_004ee120(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee120 FLD double ptr [0x9fb158] */
    {   /* 004ee126 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ee127 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ee12b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee12d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ee12e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ee132 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ee134u; recomp_jump(c, 0x4ee194u); return; }  /* 004ee134 JE 0x4ee194 */
    c->eip = 0x4ee134u; recomp_jump(c, 0x4ee136u); return;
}
__attribute__((noinline)) void fn_004ee136(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ee136 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ee138 MOV ECX,ESI */
    {   /* 004ee13a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee140u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee13au; recomp_jump(c, 0x4ee140u); return;
}
__attribute__((noinline)) void fn_004ee140(X86 *RECOMP_CTX c) {
    {   /* 004ee140 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee142u; recomp_jump(c, 0x4ee194u); return; }  /* 004ee142 JE 0x4ee194 */
    c->eip = 0x4ee142u; recomp_jump(c, 0x4ee144u); return;
}
__attribute__((noinline)) void fn_004ee144(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0xd8u))) & 0xffu);  /* 004ee144 MOV AL,byte ptr [ESI + 0xd8] */
    {   /* 004ee14a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee14cu; recomp_jump(c, 0x4ee194u); return; }  /* 004ee14c JE 0x4ee194 */
    c->eip = 0x4ee14cu; recomp_jump(c, 0x4ee14eu); return;
}
__attribute__((noinline)) void fn_004ee14e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ee14e MOV ECX,ESI */
    {   /* 004ee150 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee155u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4ee150u; recomp_jump(c, 0x4ee155u); return;
}
__attribute__((noinline)) void fn_004ee155(X86 *RECOMP_CTX c) {
    {   /* 004ee155 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee157u; recomp_jump(c, 0x4ee194u); return; }  /* 004ee157 JE 0x4ee194 */
    c->eip = 0x4ee157u; recomp_jump(c, 0x4ee159u); return;
}
__attribute__((noinline)) void fn_004ee159(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ee159 MOV ECX,ESI */
    {   /* 004ee15b CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee160u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4ee15bu; recomp_jump(c, 0x4ee160u); return;
}
__attribute__((noinline)) void fn_004ee160(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ee160 MOV ECX,EAX */
    {   /* 004ee162 CALL 0x4c27a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee167u);
        recomp_call(c, 0x4c27a0u);
    }
    c->eip = 0x4ee162u; recomp_jump(c, 0x4ee167u); return;
}
__attribute__((noinline)) void fn_004ee167(X86 *RECOMP_CTX c) {
    {   /* 004ee167 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee169u; recomp_jump(c, 0x4ee194u); return; }  /* 004ee169 JE 0x4ee194 */
    c->eip = 0x4ee169u; recomp_jump(c, 0x4ee16bu); return;
}
__attribute__((noinline)) void fn_004ee16b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ee16b MOV ECX,ESI */
    {   /* 004ee16d CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee172u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4ee16du; recomp_jump(c, 0x4ee172u); return;
}
__attribute__((noinline)) void fn_004ee172(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ee172 MOV ECX,EAX */
    {   /* 004ee174 CALL 0x4c27a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee179u);
        recomp_call(c, 0x4c27a0u);
    }
    c->eip = 0x4ee174u; recomp_jump(c, 0x4ee179u); return;
}
__attribute__((noinline)) void fn_004ee179(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004ee179 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 004ee17b MOV ECX,EAX */
    {   /* 004ee17d CALL dword ptr [EDX + 0x88] */
        uint32_t t_ = rd32((c->r[2] + 0x88u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee183u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee17du; recomp_jump(c, 0x4ee183u); return;
}
__attribute__((noinline)) void fn_004ee183(X86 *RECOMP_CTX c) {
    {   /* 004ee183 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee185 MOV AL,0x1 */
    if (c->eflags_zf) { c->eip = 0x4ee187u; recomp_jump(c, 0x4ee196u); return; }  /* 004ee187 JE 0x4ee196 */
    c->eip = 0x4ee187u; recomp_jump(c, 0x4ee189u); return;
}
__attribute__((noinline)) void fn_004ee189(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ee189 FLD double ptr [0x9ebfb8] */
    {   /* 004ee18f FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ee191 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ee192 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee193 RET */
}
__attribute__((noinline)) void fn_004ee194(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee194 MOV AL,0x1 */
    c->eip = 0x4ee194u; recomp_jump(c, 0x4ee196u); return;
}
__attribute__((noinline)) void fn_004ee196(X86 *RECOMP_CTX c) {
    {   /* 004ee196 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ee197 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee198 RET */
}
__attribute__((noinline)) void fn_004ee1a0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee1a0 FLD double ptr [0x9fb158] */
    {   /* 004ee1a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ee1a7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ee1ab TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee1ad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ee1ae MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ee1b2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ee1b4u; recomp_jump(c, 0x4ee1dfu); return; }  /* 004ee1b4 JE 0x4ee1df */
    c->eip = 0x4ee1b4u; recomp_jump(c, 0x4ee1b6u); return;
}
__attribute__((noinline)) void fn_004ee1b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ee1b6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ee1b8 MOV ECX,ESI */
    {   /* 004ee1ba CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee1c0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee1bau; recomp_jump(c, 0x4ee1c0u); return;
}
__attribute__((noinline)) void fn_004ee1c0(X86 *RECOMP_CTX c) {
    {   /* 004ee1c0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee1c2u; recomp_jump(c, 0x4ee1dfu); return; }  /* 004ee1c2 JE 0x4ee1df */
    c->eip = 0x4ee1c2u; recomp_jump(c, 0x4ee1c4u); return;
}
__attribute__((noinline)) void fn_004ee1c4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004ee1c4 MOV ECX,dword ptr [0xad51d4] */
    {   /* 004ee1ca CMP ESI,dword ptr [ECX + 0x1e0] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[1] + 0x1e0u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee1d0 MOV AL,0x1 */
    if (!c->eflags_zf) { c->eip = 0x4ee1d2u; recomp_jump(c, 0x4ee1e1u); return; }  /* 004ee1d2 JNE 0x4ee1e1 */
    c->eip = 0x4ee1d2u; recomp_jump(c, 0x4ee1d4u); return;
}
__attribute__((noinline)) void fn_004ee1d4(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ee1d4 FLD double ptr [0x9ebfb8] */
    {   /* 004ee1da FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ee1dc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ee1dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee1de RET */
}
__attribute__((noinline)) void fn_004ee1df(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee1df MOV AL,0x1 */
    c->eip = 0x4ee1dfu; recomp_jump(c, 0x4ee1e1u); return;
}
__attribute__((noinline)) void fn_004ee1e1(X86 *RECOMP_CTX c) {
    {   /* 004ee1e1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ee1e2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee1e3 RET */
}
__attribute__((noinline)) void fn_004ee1f0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee1f0 FLD double ptr [0x9fb158] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ee1f6 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004ee1fa FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae4774u)) & 0xffu);  /* 004ee1fc MOV CL,byte ptr [0xae4774] */
    {   /* 004ee202 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee204u; recomp_jump(c, 0x4ee215u); return; }  /* 004ee204 JE 0x4ee215 */
    c->eip = 0x4ee204u; recomp_jump(c, 0x4ee206u); return;
}
__attribute__((noinline)) void fn_004ee206(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ee206 FLD double ptr [0x9ebfb8] */
    {   /* 004ee20c FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    wr8(0xae4774u, (uint8_t)(0x0u));  /* 004ee20e MOV byte ptr [0xae4774],0x0 */
    c->eip = 0x4ee20eu; recomp_jump(c, 0x4ee215u); return;
}
__attribute__((noinline)) void fn_004ee215(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee215 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee217 RET */
}
__attribute__((noinline)) void fn_004ee220(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee220 FLD double ptr [0x9fb158] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ee226 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 004ee22a MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 004ee22e FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[1] + 0x8u));  /* 004ee230 MOV EDX,dword ptr [ECX + 0x8] */
    c->r[2] = shr32_f(c, c->r[2], 0x14u);  /* 004ee233 SHR EDX,0x14 */
    {   /* 004ee236 TEST DL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[2] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee239u; recomp_jump(c, 0x4ee243u); return; }  /* 004ee239 JE 0x4ee243 */
    c->eip = 0x4ee239u; recomp_jump(c, 0x4ee23bu); return;
}
__attribute__((noinline)) void fn_004ee23b(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ee23b FLD double ptr [0x9ebfb8] */
    {   /* 004ee241 FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ee241u; recomp_jump(c, 0x4ee243u); return;
}
__attribute__((noinline)) void fn_004ee243(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee243 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee245 RET */
}
__attribute__((noinline)) void fn_004ee250(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ee250 MOV EAX,dword ptr [ESP + 0x10] */
    fpush(c, rdf64(0x9fb158u));  /* 004ee254 FLD double ptr [0x9fb158] */
    {   /* 004ee25a FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ee25c MOV AL,byte ptr [0xadb894] */
    {   /* 004ee261 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee263u; recomp_jump(c, 0x4ee27eu); return; }  /* 004ee263 JE 0x4ee27e */
    c->eip = 0x4ee263u; recomp_jump(c, 0x4ee265u); return;
}
__attribute__((noinline)) void fn_004ee265(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee265 FLD double ptr [0x9fb158] */
    {   /* 004ee26b SUB ESP,0x8 */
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
    {   /* 004ee26e FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ee271 PUSH 0xa05528 */
        uint32_t v_ = 0xa05528u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee276 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee27bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ee276u; recomp_jump(c, 0x4ee27bu); return;
}
__attribute__((noinline)) void fn_004ee27b(X86 *RECOMP_CTX c) {
    {   /* 004ee27b ADD ESP,0xc */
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
    c->eip = 0x4ee27bu; recomp_jump(c, 0x4ee27eu); return;
}
__attribute__((noinline)) void fn_004ee27e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee27e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee280 RET */
}
__attribute__((noinline)) void fn_004ee290(X86 *RECOMP_CTX c) {
    {   /* 004ee290 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xadb810u, (uint32_t)(c->r[0]));  /* 004ee292 MOV dword ptr [0xadb810],EAX */
    wr32(0xadb814u, (uint32_t)(c->r[0]));  /* 004ee297 MOV dword ptr [0xadb814],EAX */
    wr32(0xadb818u, (uint32_t)(c->r[0]));  /* 004ee29c MOV dword ptr [0xadb818],EAX */
    wr32(0xadb81cu, (uint32_t)(c->r[0]));  /* 004ee2a1 MOV dword ptr [0xadb81c],EAX */
    wr32(0xadb820u, (uint32_t)(c->r[0]));  /* 004ee2a6 MOV dword ptr [0xadb820],EAX */
    wr32(0xadb824u, (uint32_t)(c->r[0]));  /* 004ee2ab MOV dword ptr [0xadb824],EAX */
    wr32(0xadb828u, (uint32_t)(c->r[0]));  /* 004ee2b0 MOV dword ptr [0xadb828],EAX */
    wr32(0xadb82cu, (uint32_t)(c->r[0]));  /* 004ee2b5 MOV dword ptr [0xadb82c],EAX */
    wr32(0xadb830u, (uint32_t)(c->r[0]));  /* 004ee2ba MOV dword ptr [0xadb830],EAX */
    wr32(0xadb834u, (uint32_t)(c->r[0]));  /* 004ee2bf MOV dword ptr [0xadb834],EAX */
    wr32(0xadb838u, (uint32_t)(c->r[0]));  /* 004ee2c4 MOV dword ptr [0xadb838],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee2c9 RET */
}
__attribute__((noinline)) void fn_004ee2d0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee2d0 FLD double ptr [0x9fb158] */
    {   /* 004ee2d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ee2d7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ee2db PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ee2dc MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ee2e0 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 004ee2e2 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ee2e4 MOV ECX,ESI */
    {   /* 004ee2e6 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee2ecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee2e6u; recomp_jump(c, 0x4ee2ecu); return;
}
__attribute__((noinline)) void fn_004ee2ec(X86 *RECOMP_CTX c) {
    {   /* 004ee2ec TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee2eeu; recomp_jump(c, 0x4ee308u); return; }  /* 004ee2ee JE 0x4ee308 */
    c->eip = 0x4ee2eeu; recomp_jump(c, 0x4ee2f0u); return;
}
__attribute__((noinline)) void fn_004ee2f0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ee2f0 MOV ECX,ESI */
    {   /* 004ee2f2 CALL 0x5d67e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee2f7u);
        recomp_call(c, 0x5d67e0u);
    }
    c->eip = 0x4ee2f2u; recomp_jump(c, 0x4ee2f7u); return;
}
__attribute__((noinline)) void fn_004ee2f7(X86 *RECOMP_CTX c) {
    {   /* 004ee2f7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee2f9 MOV AL,0x1 */
    if (c->eflags_zf) { c->eip = 0x4ee2fbu; recomp_jump(c, 0x4ee30au); return; }  /* 004ee2fb JE 0x4ee30a */
    c->eip = 0x4ee2fbu; recomp_jump(c, 0x4ee2fdu); return;
}
__attribute__((noinline)) void fn_004ee2fd(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ee2fd FLD double ptr [0x9ebfb8] */
    {   /* 004ee303 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ee305 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ee306 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee307 RET */
}
__attribute__((noinline)) void fn_004ee308(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee308 MOV AL,0x1 */
    c->eip = 0x4ee308u; recomp_jump(c, 0x4ee30au); return;
}
__attribute__((noinline)) void fn_004ee30a(X86 *RECOMP_CTX c) {
    {   /* 004ee30a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ee30b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee30c RET */
}
__attribute__((noinline)) void fn_004ee310(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee310 FLD double ptr [0x9fb158] */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 004ee316 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 004ee31a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004ee31b MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004ee31f FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[1]);  /* 004ee321 MOV EAX,dword ptr [ECX] */
    {   /* 004ee323 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee329u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee323u; recomp_jump(c, 0x4ee329u); return;
}
__attribute__((noinline)) void fn_004ee329(X86 *RECOMP_CTX c) {
    {   /* 004ee329 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee32b MOV AL,0x1 */
    if (c->eflags_zf) { c->eip = 0x4ee32du; recomp_jump(c, 0x4ee337u); return; }  /* 004ee32d JE 0x4ee337 */
    c->eip = 0x4ee32du; recomp_jump(c, 0x4ee32fu); return;
}
__attribute__((noinline)) void fn_004ee32f(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ee32f FLD double ptr [0x9ebfb8] */
    {   /* 004ee335 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ee335u; recomp_jump(c, 0x4ee337u); return;
}
__attribute__((noinline)) void fn_004ee337(X86 *RECOMP_CTX c) {
    {   /* 004ee337 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee338 RET */
}
__attribute__((noinline)) void fn_004ee340(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee340 FLD double ptr [0x9fb158] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ee346 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004ee34a FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 004ee34c MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[1] + 0x12cu))) & 0xffu);  /* 004ee352 MOV DL,byte ptr [ECX + 0x12c] */
    {   /* 004ee358 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee35au; recomp_jump(c, 0x4ee364u); return; }  /* 004ee35a JE 0x4ee364 */
    c->eip = 0x4ee35au; recomp_jump(c, 0x4ee35cu); return;
}
__attribute__((noinline)) void fn_004ee35c(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ee35c FLD double ptr [0x9ebfb8] */
    {   /* 004ee362 FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ee362u; recomp_jump(c, 0x4ee364u); return;
}
__attribute__((noinline)) void fn_004ee364(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee364 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee366 RET */
}
__attribute__((noinline)) void fn_004ee370(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee370 FLD double ptr [0x9fb158] */
    {   /* 004ee376 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ee377 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ee37b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee37d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ee37e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ee382 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ee384u; recomp_jump(c, 0x4ee3feu); return; }  /* 004ee384 JE 0x4ee3fe */
    c->eip = 0x4ee384u; recomp_jump(c, 0x4ee386u); return;
}
__attribute__((noinline)) void fn_004ee386(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ee386 MOV EAX,dword ptr [ESI] */
    {   /* 004ee388 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ee38a MOV ECX,ESI */
    {   /* 004ee38c CALL dword ptr [EAX + 0x198] */
        uint32_t t_ = rd32((c->r[0] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee392u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee38cu; recomp_jump(c, 0x4ee392u); return;
}
__attribute__((noinline)) void fn_004ee392(X86 *RECOMP_CTX c) {
    {   /* 004ee392 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee394u; recomp_jump(c, 0x4ee3feu); return; }  /* 004ee394 JE 0x4ee3fe */
    c->eip = 0x4ee394u; recomp_jump(c, 0x4ee396u); return;
}
__attribute__((noinline)) void fn_004ee396(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ee396 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ee398 MOV ECX,ESI */
    {   /* 004ee39a CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee3a0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee39au; recomp_jump(c, 0x4ee3a0u); return;
}
__attribute__((noinline)) void fn_004ee3a0(X86 *RECOMP_CTX c) {
    {   /* 004ee3a0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee3a2u; recomp_jump(c, 0x4ee3feu); return; }  /* 004ee3a2 JE 0x4ee3fe */
    c->eip = 0x4ee3a2u; recomp_jump(c, 0x4ee3a4u); return;
}
__attribute__((noinline)) void fn_004ee3a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 004ee3a4 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 004ee3a7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee3a9u; recomp_jump(c, 0x4ee3feu); return; }  /* 004ee3a9 JE 0x4ee3fe */
    c->eip = 0x4ee3a9u; recomp_jump(c, 0x4ee3abu); return;
}
__attribute__((noinline)) void fn_004ee3ab(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 004ee3ab MOV EAX,dword ptr [ECX] */
    {   /* 004ee3ad CALL dword ptr [EAX + 0x4ec] */
        uint32_t t_ = rd32((c->r[0] + 0x4ecu));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee3b3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee3adu; recomp_jump(c, 0x4ee3b3u); return;
}
__attribute__((noinline)) void fn_004ee3b3(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));  /* 004ee3b3 FST float ptr [ESP + 0xc] */
    {   /* 004ee3b7 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ee3bd FNSTSW AX */
    {   /* 004ee3bf TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee3c2u; recomp_jump(c, 0x4ee3feu); return; }  /* 004ee3c2 JNE 0x4ee3fe */
    c->eip = 0x4ee3c2u; recomp_jump(c, 0x4ee3c4u); return;
}
__attribute__((noinline)) void fn_004ee3c4(X86 *RECOMP_CTX c) {
    c->r[1] = 0xad5064u;  /* 004ee3c4 MOV ECX,0xad5064 */
    {   /* 004ee3c9 CALL 0x402a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee3ceu);
        recomp_call(c, 0x402a00u);
    }
    c->eip = 0x4ee3c9u; recomp_jump(c, 0x4ee3ceu); return;
}
__attribute__((noinline)) void fn_004ee3ce(X86 *RECOMP_CTX c) {
    {   /* 004ee3ce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004ee3d0 MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 004ee3d4 FILD dword ptr [ESP + 0x18] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4ee3d8u; recomp_jump(c, 0x4ee3e0u); return; }  /* 004ee3d8 JGE 0x4ee3e0 */
    c->eip = 0x4ee3d8u; recomp_jump(c, 0x4ee3dau); return;
}
__attribute__((noinline)) void fn_004ee3da(X86 *RECOMP_CTX c) {
    {   /* 004ee3da FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x4ee3dau; recomp_jump(c, 0x4ee3e0u); return;
}
__attribute__((noinline)) void fn_004ee3e0(X86 *RECOMP_CTX c) {
    {   /* 004ee3e0 FMUL float ptr [0x9eb4e4] */
        double v_ = (double)rdf32(0x9eb4e4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = 0xad5064u;  /* 004ee3e6 MOV ECX,0xad5064 */
    {   /* 004ee3eb FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004ee3ef CALL 0x4029e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee3f4u);
        recomp_call(c, 0x4029e0u);
    }
    c->eip = 0x4ee3efu; recomp_jump(c, 0x4ee3f4u); return;
}
__attribute__((noinline)) void fn_004ee3f4(X86 *RECOMP_CTX c) {
    {   /* 004ee3f4 FADD float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 004ee3f8 FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 004ee3fc FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ee3fcu; recomp_jump(c, 0x4ee3feu); return;
}
__attribute__((noinline)) void fn_004ee3fe(X86 *RECOMP_CTX c) {
    {   /* 004ee3fe POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee3ff MOV AL,0x1 */
    {   /* 004ee401 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee402 RET */
}
__attribute__((noinline)) void fn_004ee410(X86 *RECOMP_CTX c) {
    {   /* 004ee410 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004ee411 MOV EBP,ESP */
    {   /* 004ee413 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee416 SUB ESP,0x10 */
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
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 004ee419 MOV EAX,dword ptr [EBP + 0x8] */
    { const uint32_t left_ = rd32(c->r[0]);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 004ee424 FSTP float ptr [ESP] */
        wrf32(c->r[4], reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 004ee430 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x8u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 004ee43d FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004ee441 MOVAPS XMM0,xmmword ptr [ESP] */
        uint32_t s0_ = rd32(c->r[4] + 0u);
        uint32_t s1_ = rd32(c->r[4] + 4u);
        uint32_t s2_ = rd32(c->r[4] + 8u);
        uint32_t s3_ = rd32(c->r[4] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 004ee445 MOVAPS xmmword ptr [ECX],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32(c->r[1] + 0u, s0_);
        wr32(c->r[1] + 4u, s1_);
        wr32(c->r[1] + 8u, s2_);
        wr32(c->r[1] + 12u, s3_);
    }
    c->r[4] = c->r[5];  /* 004ee448 MOV ESP,EBP */
    {   /* 004ee44a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ee44b RET 0x4 */
}
__attribute__((noinline)) void fn_004ee450(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004ee450 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004ee454 SUB ESP,0xc */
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
    {   /* 004ee457 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee459u; recomp_jump(c, 0x4ee4bdu); return; }  /* 004ee459 JE 0x4ee4bd */
    c->eip = 0x4ee459u; recomp_jump(c, 0x4ee45bu); return;
}
__attribute__((noinline)) void fn_004ee45b(X86 *RECOMP_CTX c) {
    {   /* 004ee45b ADD EAX,0x20 */
        uint32_t a_ = c->r[0], b_ = 0x20u;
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
    c->r[1] = rd32(c->r[0]);  /* 004ee45e MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 004ee460 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 004ee463 MOV EAX,dword ptr [EAX + 0x8] */
    wr32(c->r[4], (uint32_t)(c->r[1]));  /* 004ee466 MOV dword ptr [ESP],ECX */
    c->r[1] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[4] + 0x14u)));  /* 004ee469 MOVSX ECX,byte ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 004ee46e MOV dword ptr [ESP + 0x8],EAX */
    c->r[0] = c->r[1];  /* 004ee472 MOV EAX,ECX */
    {   /* 004ee474 SUB EAX,0x58 */
        uint32_t a_ = c->r[0], b_ = 0x58u;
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
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 004ee477 MOV dword ptr [ESP + 0x4],EDX */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 004ee47b MOV EDX,dword ptr [ESP + 0x1c] */
    if (c->eflags_zf) { c->eip = 0x4ee47fu; recomp_jump(c, 0x4ee493u); return; }  /* 004ee47f JE 0x4ee493 */
    c->eip = 0x4ee47fu; recomp_jump(c, 0x4ee481u); return;
}
__attribute__((noinline)) void fn_004ee481(X86 *RECOMP_CTX c) {
    {   /* 004ee481 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x4ee482u; recomp_jump(c, 0x4ee48du); return; }  /* 004ee482 JE 0x4ee48d */
    c->eip = 0x4ee482u; recomp_jump(c, 0x4ee484u); return;
}
__attribute__((noinline)) void fn_004ee484(X86 *RECOMP_CTX c) {
    {   /* 004ee484 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x4ee485u; recomp_jump(c, 0x4ee49eu); return; }  /* 004ee485 JNE 0x4ee49e */
    c->eip = 0x4ee485u; recomp_jump(c, 0x4ee487u); return;
}
__attribute__((noinline)) void fn_004ee487(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 004ee487 FLD float ptr [ESP + 0x8] */
    c->eip = 0x4ee48bu; recomp_jump(c, 0x4ee496u); return;  /* 004ee48b JMP 0x4ee496 */
}
__attribute__((noinline)) void fn_004ee48d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 004ee48d FLD float ptr [ESP + 0x4] */
    c->eip = 0x4ee491u; recomp_jump(c, 0x4ee496u); return;  /* 004ee491 JMP 0x4ee496 */
}
__attribute__((noinline)) void fn_004ee493(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(c->r[4]));  /* 004ee493 FLD float ptr [ESP] */
    c->eip = 0x4ee493u; recomp_jump(c, 0x4ee496u); return;
}
__attribute__((noinline)) void fn_004ee496(X86 *RECOMP_CTX c) {
    {   /* 004ee496 FMUL float ptr [0x9ecd28] */
        double v_ = (double)rdf32(0x9ecd28u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004ee49c FSTP double ptr [EDX] */
        wrf64(c->r[2], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ee49cu; recomp_jump(c, 0x4ee49eu); return;
}
__attribute__((noinline)) void fn_004ee49e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ee49e MOV AL,byte ptr [0xadb894] */
    {   /* 004ee4a3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee4a5u; recomp_jump(c, 0x4ee4bdu); return; }  /* 004ee4a5 JE 0x4ee4bd */
    c->eip = 0x4ee4a5u; recomp_jump(c, 0x4ee4a7u); return;
}
__attribute__((noinline)) void fn_004ee4a7(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[2]));  /* 004ee4a7 FLD double ptr [EDX] */
    {   /* 004ee4a9 SUB ESP,0x8 */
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
    {   /* 004ee4ac FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ee4af PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee4b0 PUSH 0xa05538 */
        uint32_t v_ = 0xa05538u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee4b5 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee4bau);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ee4b5u; recomp_jump(c, 0x4ee4bau); return;
}
__attribute__((noinline)) void fn_004ee4ba(X86 *RECOMP_CTX c) {
    {   /* 004ee4ba ADD ESP,0x10 */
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
    c->eip = 0x4ee4bau; recomp_jump(c, 0x4ee4bdu); return;
}
__attribute__((noinline)) void fn_004ee4bd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee4bd MOV AL,0x1 */
    {   /* 004ee4bf ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee4c2 RET */
}
__attribute__((noinline)) void fn_004ee4d0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 004ee4d0 MOV dword ptr [ESP + 0xc],0x0 */
    c->r[1] = rd32(0xad51d4u);  /* 004ee4d8 MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 004ee4de MOV dword ptr [ESP + 0x8],ECX */
    c->eip = 0x4ee4e2u; recomp_jump(c, 0x4eaa50u); return;  /* 004ee4e2 JMP 0x4eaa50 */
}
__attribute__((noinline)) void fn_004ee4f0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 004ee4f0 MOV dword ptr [ESP + 0xc],0x0 */
    c->r[1] = rd32(0xad51d4u);  /* 004ee4f8 MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 004ee4fe MOV dword ptr [ESP + 0x8],ECX */
    c->eip = 0x4ee502u; recomp_jump(c, 0x4eab00u); return;  /* 004ee502 JMP 0x4eab00 */
}
__attribute__((noinline)) void fn_004ee510(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee510 FLD double ptr [0x9fb158] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ee516 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004ee51a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee51b FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ee51d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 004ee51e MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 004ee522 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee524u; recomp_jump(c, 0x4ee615u); return; }  /* 004ee524 JE 0x4ee615 */
    c->eip = 0x4ee524u; recomp_jump(c, 0x4ee52au); return;
}
__attribute__((noinline)) void fn_004ee52a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004ee52a MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004ee52c MOV ECX,EDI */
    {   /* 004ee52e CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee534u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee52eu; recomp_jump(c, 0x4ee534u); return;
}
__attribute__((noinline)) void fn_004ee534(X86 *RECOMP_CTX c) {
    {   /* 004ee534 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee536u; recomp_jump(c, 0x4ee615u); return; }  /* 004ee536 JE 0x4ee615 */
    c->eip = 0x4ee536u; recomp_jump(c, 0x4ee53cu); return;
}
__attribute__((noinline)) void fn_004ee53c(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 004ee53c MOV EBX,dword ptr [ESP + 0x10] */
    {   /* 004ee540 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee542u; recomp_jump(c, 0x4ee615u); return; }  /* 004ee542 JE 0x4ee615 */
    c->eip = 0x4ee542u; recomp_jump(c, 0x4ee548u); return;
}
__attribute__((noinline)) void fn_004ee548(X86 *RECOMP_CTX c) {
    {   /* 004ee548 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee549 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ee54b MOV ECX,EDI */
    {   /* 004ee54d CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee552u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x4ee54du; recomp_jump(c, 0x4ee552u); return;
}
__attribute__((noinline)) void fn_004ee552(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004ee552 MOV ESI,EAX */
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 004ee554 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 004ee557 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee559u; recomp_jump(c, 0x4ee56du); return; }  /* 004ee559 JNE 0x4ee56d */
    c->eip = 0x4ee559u; recomp_jump(c, 0x4ee55bu); return;
}
__attribute__((noinline)) void fn_004ee55b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 004ee55b MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 004ee55e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee560u; recomp_jump(c, 0x4ee56du); return; }  /* 004ee560 JNE 0x4ee56d */
    c->eip = 0x4ee560u; recomp_jump(c, 0x4ee562u); return;
}
__attribute__((noinline)) void fn_004ee562(X86 *RECOMP_CTX c) {
    {   /* 004ee562 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ee564 MOV ECX,EDI */
    {   /* 004ee566 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee56bu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x4ee566u; recomp_jump(c, 0x4ee56bu); return;
}
__attribute__((noinline)) void fn_004ee56b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004ee56b MOV ESI,EAX */
    c->eip = 0x4ee56bu; recomp_jump(c, 0x4ee56du); return;
}
__attribute__((noinline)) void fn_004ee56d(X86 *RECOMP_CTX c) {
    {   /* 004ee56d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004ee56f MOV ECX,EBX */
    {   /* 004ee571 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee576u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x4ee571u; recomp_jump(c, 0x4ee576u); return;
}
__attribute__((noinline)) void fn_004ee576(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004ee576 MOV EDI,EAX */
    c->r[0] = rd32((c->r[7] + 0x40u));  /* 004ee578 MOV EAX,dword ptr [EDI + 0x40] */
    {   /* 004ee57b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee57du; recomp_jump(c, 0x4ee591u); return; }  /* 004ee57d JNE 0x4ee591 */
    c->eip = 0x4ee57du; recomp_jump(c, 0x4ee57fu); return;
}
__attribute__((noinline)) void fn_004ee57f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x3cu));  /* 004ee57f MOV EAX,dword ptr [EDI + 0x3c] */
    {   /* 004ee582 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee584u; recomp_jump(c, 0x4ee591u); return; }  /* 004ee584 JNE 0x4ee591 */
    c->eip = 0x4ee584u; recomp_jump(c, 0x4ee586u); return;
}
__attribute__((noinline)) void fn_004ee586(X86 *RECOMP_CTX c) {
    {   /* 004ee586 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004ee588 MOV ECX,EBX */
    {   /* 004ee58a CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee58fu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x4ee58au; recomp_jump(c, 0x4ee58fu); return;
}
__attribute__((noinline)) void fn_004ee58f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004ee58f MOV EDI,EAX */
    c->eip = 0x4ee58fu; recomp_jump(c, 0x4ee591u); return;
}
__attribute__((noinline)) void fn_004ee591(X86 *RECOMP_CTX c) {
    {   /* 004ee591 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee593u; recomp_jump(c, 0x4ee5f1u); return; }  /* 004ee593 JE 0x4ee5f1 */
    c->eip = 0x4ee593u; recomp_jump(c, 0x4ee595u); return;
}
__attribute__((noinline)) void fn_004ee595(X86 *RECOMP_CTX c) {
    {   /* 004ee595 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee597u; recomp_jump(c, 0x4ee5f1u); return; }  /* 004ee597 JE 0x4ee5f1 */
    c->eip = 0x4ee597u; recomp_jump(c, 0x4ee599u); return;
}
__attribute__((noinline)) void fn_004ee599(X86 *RECOMP_CTX c) {
    {   /* 004ee599 ADD ESI,0x3c */
        uint32_t a_ = c->r[6], b_ = 0x3cu;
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
    if (c->eflags_zf) { c->eip = 0x4ee59cu; recomp_jump(c, 0x4ee5f1u); return; }  /* 004ee59c JE 0x4ee5f1 */
    c->eip = 0x4ee59cu; recomp_jump(c, 0x4ee59eu); return;
}
__attribute__((noinline)) void fn_004ee59e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 004ee59e MOV EDI,EDI */
    c->eip = 0x4ee59eu; recomp_jump(c, 0x4ee5a0u); return;
}
__attribute__((noinline)) void fn_004ee5a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004ee5a0 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004ee5a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee5a5u; recomp_jump(c, 0x4ee5acu); return; }  /* 004ee5a5 JNE 0x4ee5ac */
    c->eip = 0x4ee5a5u; recomp_jump(c, 0x4ee5a7u); return;
}
__attribute__((noinline)) void fn_004ee5a7(X86 *RECOMP_CTX c) {
    {   /* 004ee5a7 CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x4ee5aau; recomp_jump(c, 0x4ee5f1u); return; }  /* 004ee5aa JE 0x4ee5f1 */
    c->eip = 0x4ee5aau; recomp_jump(c, 0x4ee5acu); return;
}
__attribute__((noinline)) void fn_004ee5ac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 004ee5ac MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 004ee5b0 CMP dword ptr [EAX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x4ee5b3u; recomp_jump(c, 0x4ee5beu); return; }  /* 004ee5b3 JNE 0x4ee5be */
    c->eip = 0x4ee5b3u; recomp_jump(c, 0x4ee5b5u); return;
}
__attribute__((noinline)) void fn_004ee5b5(X86 *RECOMP_CTX c) {
    {   /* 004ee5b5 CMP dword ptr [EAX + 0x4],0x3ff00000 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = 0x3ff00000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee5bcu; recomp_jump(c, 0x4ee5f5u); return; }  /* 004ee5bc JE 0x4ee5f5 */
    c->eip = 0x4ee5bcu; recomp_jump(c, 0x4ee5beu); return;
}
__attribute__((noinline)) void fn_004ee5be(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ee5be MOV EAX,dword ptr [ESI] */
    c->r[0] = rd32(c->r[0]);  /* 004ee5c0 MOV EAX,dword ptr [EAX] */
    {   /* 004ee5c2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee5c4u; recomp_jump(c, 0x4ee5eau); return; }  /* 004ee5c4 JE 0x4ee5ea */
    c->eip = 0x4ee5c4u; recomp_jump(c, 0x4ee5c6u); return;
}
__attribute__((noinline)) void fn_004ee5c6(X86 *RECOMP_CTX c) {
    {   /* 004ee5c6 CMP EBX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[3], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004ee5cc SETE CL */
    {   /* 004ee5cf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee5d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x24u);  /* 004ee5d1 LEA ECX,dword ptr [EDI + 0x24] */
    {   /* 004ee5d4 CALL 0x461270 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee5d9u);
        recomp_call(c, 0x461270u);
    }
    c->eip = 0x4ee5d4u; recomp_jump(c, 0x4ee5d9u); return;
}
__attribute__((noinline)) void fn_004ee5d9(X86 *RECOMP_CTX c) {
    {   /* 004ee5d9 CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x4ee5dcu; recomp_jump(c, 0x4ee5eau); return; }  /* 004ee5dc JE 0x4ee5ea */
    c->eip = 0x4ee5dcu; recomp_jump(c, 0x4ee5deu); return;
}
__attribute__((noinline)) void fn_004ee5de(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ee5de FLD double ptr [0x9ebfb8] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 004ee5e4 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 004ee5e8 FSTP double ptr [EDX] */
        wrf64(c->r[2], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ee5e8u; recomp_jump(c, 0x4ee5eau); return;
}
__attribute__((noinline)) void fn_004ee5ea(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004ee5ea MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 004ee5ed TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee5efu; recomp_jump(c, 0x4ee5a0u); return; }  /* 004ee5ef JNE 0x4ee5a0 */
    c->eip = 0x4ee5efu; recomp_jump(c, 0x4ee5f1u); return;
}
__attribute__((noinline)) void fn_004ee5f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 004ee5f1 MOV EAX,dword ptr [ESP + 0x1c] */
    c->eip = 0x4ee5f1u; recomp_jump(c, 0x4ee5f5u); return;
}
__attribute__((noinline)) void fn_004ee5f5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ee5f5 MOV CL,byte ptr [0xadb894] */
    {   /* 004ee5fb TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee5fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4ee5feu; recomp_jump(c, 0x4ee615u); return; }  /* 004ee5fe JE 0x4ee615 */
    c->eip = 0x4ee5feu; recomp_jump(c, 0x4ee600u); return;
}
__attribute__((noinline)) void fn_004ee600(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[0]));  /* 004ee600 FLD double ptr [EAX] */
    {   /* 004ee602 SUB ESP,0x8 */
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
    {   /* 004ee605 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ee608 PUSH 0xa05550 */
        uint32_t v_ = 0xa05550u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee60d CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee612u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ee60du; recomp_jump(c, 0x4ee612u); return;
}
__attribute__((noinline)) void fn_004ee612(X86 *RECOMP_CTX c) {
    {   /* 004ee612 ADD ESP,0xc */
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
    c->eip = 0x4ee612u; recomp_jump(c, 0x4ee615u); return;
}
__attribute__((noinline)) void fn_004ee615(X86 *RECOMP_CTX c) {
    {   /* 004ee615 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee616 MOV AL,0x1 */
    {   /* 004ee618 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee619 RET */
}
__attribute__((noinline)) void fn_004ee620(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ee620 FLD double ptr [0x9fb158] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004ee626 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004ee62a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee62b FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x8u));  /* 004ee62d MOV EBP,dword ptr [ESP + 0x8] */
    {   /* 004ee631 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee633 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee634u; recomp_jump(c, 0x4ee72bu); return; }  /* 004ee634 JE 0x4ee72b */
    c->eip = 0x4ee634u; recomp_jump(c, 0x4ee63au); return;
}
__attribute__((noinline)) void fn_004ee63a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 004ee63a MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 004ee63d MOV ECX,EBP */
    {   /* 004ee63f CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee645u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee63fu; recomp_jump(c, 0x4ee645u); return;
}
__attribute__((noinline)) void fn_004ee645(X86 *RECOMP_CTX c) {
    {   /* 004ee645 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee647u; recomp_jump(c, 0x4ee72bu); return; }  /* 004ee647 JE 0x4ee72b */
    c->eip = 0x4ee647u; recomp_jump(c, 0x4ee64du); return;
}
__attribute__((noinline)) void fn_004ee64d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 004ee64d MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 004ee651 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee653u; recomp_jump(c, 0x4ee72bu); return; }  /* 004ee653 JE 0x4ee72b */
    c->eip = 0x4ee653u; recomp_jump(c, 0x4ee659u); return;
}
__attribute__((noinline)) void fn_004ee659(X86 *RECOMP_CTX c) {
    {   /* 004ee659 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee65a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee65b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004ee65d MOV ECX,EBP */
    {   /* 004ee65f CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee664u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x4ee65fu; recomp_jump(c, 0x4ee664u); return;
}
__attribute__((noinline)) void fn_004ee664(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004ee664 MOV ESI,EAX */
    c->r[0] = rd32((c->r[6] + 0x40u));  /* 004ee666 MOV EAX,dword ptr [ESI + 0x40] */
    {   /* 004ee669 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee66bu; recomp_jump(c, 0x4ee67fu); return; }  /* 004ee66b JNE 0x4ee67f */
    c->eip = 0x4ee66bu; recomp_jump(c, 0x4ee66du); return;
}
__attribute__((noinline)) void fn_004ee66d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 004ee66d MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 004ee670 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee672u; recomp_jump(c, 0x4ee67fu); return; }  /* 004ee672 JNE 0x4ee67f */
    c->eip = 0x4ee672u; recomp_jump(c, 0x4ee674u); return;
}
__attribute__((noinline)) void fn_004ee674(X86 *RECOMP_CTX c) {
    {   /* 004ee674 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004ee676 MOV ECX,EBP */
    {   /* 004ee678 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee67du);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x4ee678u; recomp_jump(c, 0x4ee67du); return;
}
__attribute__((noinline)) void fn_004ee67d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004ee67d MOV ESI,EAX */
    c->eip = 0x4ee67du; recomp_jump(c, 0x4ee67fu); return;
}
__attribute__((noinline)) void fn_004ee67f(X86 *RECOMP_CTX c) {
    {   /* 004ee67f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ee681 MOV ECX,EDI */
    {   /* 004ee683 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee688u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x4ee683u; recomp_jump(c, 0x4ee688u); return;
}
__attribute__((noinline)) void fn_004ee688(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 004ee688 MOV EBX,EAX */
    c->r[0] = rd32((c->r[3] + 0x40u));  /* 004ee68a MOV EAX,dword ptr [EBX + 0x40] */
    {   /* 004ee68d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee68fu; recomp_jump(c, 0x4ee6a3u); return; }  /* 004ee68f JNE 0x4ee6a3 */
    c->eip = 0x4ee68fu; recomp_jump(c, 0x4ee691u); return;
}
__attribute__((noinline)) void fn_004ee691(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x3cu));  /* 004ee691 MOV EAX,dword ptr [EBX + 0x3c] */
    {   /* 004ee694 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee696u; recomp_jump(c, 0x4ee6a3u); return; }  /* 004ee696 JNE 0x4ee6a3 */
    c->eip = 0x4ee696u; recomp_jump(c, 0x4ee698u); return;
}
__attribute__((noinline)) void fn_004ee698(X86 *RECOMP_CTX c) {
    {   /* 004ee698 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ee69a MOV ECX,EDI */
    {   /* 004ee69c CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee6a1u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x4ee69cu; recomp_jump(c, 0x4ee6a1u); return;
}
__attribute__((noinline)) void fn_004ee6a1(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 004ee6a1 MOV EBX,EAX */
    c->eip = 0x4ee6a1u; recomp_jump(c, 0x4ee6a3u); return;
}
__attribute__((noinline)) void fn_004ee6a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004ee6a3 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 004ee6a7 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee6a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee6abu; recomp_jump(c, 0x4ee6b5u); return; }  /* 004ee6ab JE 0x4ee6b5 */
    c->eip = 0x4ee6abu; recomp_jump(c, 0x4ee6adu); return;
}
__attribute__((noinline)) void fn_004ee6ad(X86 *RECOMP_CTX c) {
    {   /* 004ee6ad CMP byte ptr [EAX + 0x4],0x6 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee6b1u; recomp_jump(c, 0x4ee6b5u); return; }  /* 004ee6b1 JNE 0x4ee6b5 */
    c->eip = 0x4ee6b1u; recomp_jump(c, 0x4ee6b3u); return;
}
__attribute__((noinline)) void fn_004ee6b3(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004ee6b3 MOV EDI,EAX */
    c->eip = 0x4ee6b3u; recomp_jump(c, 0x4ee6b5u); return;
}
__attribute__((noinline)) void fn_004ee6b5(X86 *RECOMP_CTX c) {
    {   /* 004ee6b5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee6b7u; recomp_jump(c, 0x4ee707u); return; }  /* 004ee6b7 JE 0x4ee707 */
    c->eip = 0x4ee6b7u; recomp_jump(c, 0x4ee6b9u); return;
}
__attribute__((noinline)) void fn_004ee6b9(X86 *RECOMP_CTX c) {
    {   /* 004ee6b9 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee6bbu; recomp_jump(c, 0x4ee707u); return; }  /* 004ee6bb JE 0x4ee707 */
    c->eip = 0x4ee6bbu; recomp_jump(c, 0x4ee6bdu); return;
}
__attribute__((noinline)) void fn_004ee6bd(X86 *RECOMP_CTX c) {
    {   /* 004ee6bd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee6bfu; recomp_jump(c, 0x4ee707u); return; }  /* 004ee6bf JE 0x4ee707 */
    c->eip = 0x4ee6bfu; recomp_jump(c, 0x4ee6c1u); return;
}
__attribute__((noinline)) void fn_004ee6c1(X86 *RECOMP_CTX c) {
    {   /* 004ee6c1 CMP EBP,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[5], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004ee6c7 SETE AL */
    c->r[1] = (c->r[6] + 0x24u);  /* 004ee6ca LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 004ee6cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee6ce PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee6cf CALL 0x461270 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee6d4u);
        recomp_call(c, 0x461270u);
    }
    c->eip = 0x4ee6cfu; recomp_jump(c, 0x4ee6d4u); return;
}
__attribute__((noinline)) void fn_004ee6d4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004ee6d4 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[6] = c->r[0];  /* 004ee6d8 MOV ESI,EAX */
    {   /* 004ee6da CMP ECX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[1], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004ee6e0 SETE DL */
    c->r[1] = (c->r[3] + 0x24u);  /* 004ee6e3 LEA ECX,dword ptr [EBX + 0x24] */
    {   /* 004ee6e6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee6e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee6e8 CALL 0x461270 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee6edu);
        recomp_call(c, 0x461270u);
    }
    c->eip = 0x4ee6e8u; recomp_jump(c, 0x4ee6edu); return;
}
__attribute__((noinline)) void fn_004ee6ed(X86 *RECOMP_CTX c) {
    {   /* 004ee6ed CMP ESI,-0x1 */
        uint32_t a_ = c->r[6], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee6f0u; recomp_jump(c, 0x4ee707u); return; }  /* 004ee6f0 JE 0x4ee707 */
    c->eip = 0x4ee6f0u; recomp_jump(c, 0x4ee6f2u); return;
}
__attribute__((noinline)) void fn_004ee6f2(X86 *RECOMP_CTX c) {
    {   /* 004ee6f2 CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x4ee6f5u; recomp_jump(c, 0x4ee707u); return; }  /* 004ee6f5 JE 0x4ee707 */
    c->eip = 0x4ee6f5u; recomp_jump(c, 0x4ee6f7u); return;
}
__attribute__((noinline)) void fn_004ee6f7(X86 *RECOMP_CTX c) {
    {   /* 004ee6f7 SUB ESI,EAX */
        uint32_t a_ = c->r[6], b_ = c->r[0];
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
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 004ee6f9 MOV EAX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 004ee6fd MOV dword ptr [ESP + 0x1c],ESI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 004ee701 FILD dword ptr [ESP + 0x1c] */
    {   /* 004ee705 FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ee705u; recomp_jump(c, 0x4ee707u); return;
}
__attribute__((noinline)) void fn_004ee707(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ee707 MOV AL,byte ptr [0xadb894] */
    {   /* 004ee70c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee70e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004ee70f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4ee710u; recomp_jump(c, 0x4ee72bu); return; }  /* 004ee710 JE 0x4ee72b */
    c->eip = 0x4ee710u; recomp_jump(c, 0x4ee712u); return;
}
__attribute__((noinline)) void fn_004ee712(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 004ee712 MOV ECX,dword ptr [ESP + 0x18] */
    fpush(c, rdf64(c->r[1]));  /* 004ee716 FLD double ptr [ECX] */
    {   /* 004ee718 SUB ESP,0x8 */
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
    {   /* 004ee71b FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ee71e PUSH 0xa05568 */
        uint32_t v_ = 0xa05568u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee723 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee728u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ee723u; recomp_jump(c, 0x4ee728u); return;
}
__attribute__((noinline)) void fn_004ee728(X86 *RECOMP_CTX c) {
    {   /* 004ee728 ADD ESP,0xc */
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
    c->eip = 0x4ee728u; recomp_jump(c, 0x4ee72bu); return;
}
__attribute__((noinline)) void fn_004ee72b(X86 *RECOMP_CTX c) {
    {   /* 004ee72b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee72c MOV AL,0x1 */
    {   /* 004ee72e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee72f RET */
}
__attribute__((noinline)) void fn_004ee730(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 004ee730 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 004ee734 SUB ESP,0xc */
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
    {   /* 004ee737 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee738 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee739 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee73a XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee73c XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee73e XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee740 CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x4ee742u; recomp_jump(c, 0x4ee754u); return; }  /* 004ee742 JE 0x4ee754 */
    c->eip = 0x4ee742u; recomp_jump(c, 0x4ee744u); return;
}
__attribute__((noinline)) void fn_004ee744(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x4u)));  /* 004ee744 MOVZX ECX,byte ptr [EAX + 0x4] */
    {   /* 004ee748 CMP ECX,0x31 */
        uint32_t a_ = c->r[1], b_ = 0x31u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4ee74bu; recomp_jump(c, 0x4ee754u); return; }  /* 004ee74b JL 0x4ee754 */
    c->eip = 0x4ee74bu; recomp_jump(c, 0x4ee74du); return;
}
__attribute__((noinline)) void fn_004ee74d(X86 *RECOMP_CTX c) {
    {   /* 004ee74d CMP ECX,0x33 */
        uint32_t a_ = c->r[1], b_ = 0x33u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4ee750u; recomp_jump(c, 0x4ee754u); return; }  /* 004ee750 JG 0x4ee754 */
    c->eip = 0x4ee750u; recomp_jump(c, 0x4ee752u); return;
}
__attribute__((noinline)) void fn_004ee752(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004ee752 MOV EDI,EAX */
    c->eip = 0x4ee752u; recomp_jump(c, 0x4ee754u); return;
}
__attribute__((noinline)) void fn_004ee754(X86 *RECOMP_CTX c) {
    {   /* 004ee754 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 004ee755 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 004ee759 CMP ESI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x4ee75bu; recomp_jump(c, 0x4ee89cu); return; }  /* 004ee75b JE 0x4ee89c */
    c->eip = 0x4ee75bu; recomp_jump(c, 0x4ee761u); return;
}
__attribute__((noinline)) void fn_004ee761(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ee761 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ee763 MOV ECX,ESI */
    {   /* 004ee765 CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee76bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee765u; recomp_jump(c, 0x4ee76bu); return;
}
__attribute__((noinline)) void fn_004ee76b(X86 *RECOMP_CTX c) {
    {   /* 004ee76b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee76du; recomp_jump(c, 0x4ee89cu); return; }  /* 004ee76d JE 0x4ee89c */
    c->eip = 0x4ee76du; recomp_jump(c, 0x4ee773u); return;
}
__attribute__((noinline)) void fn_004ee773(X86 *RECOMP_CTX c) {
    {   /* 004ee773 CMP EDI,EBP */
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
    if (c->eflags_zf) { c->eip = 0x4ee775u; recomp_jump(c, 0x4ee89cu); return; }  /* 004ee775 JE 0x4ee89c */
    c->eip = 0x4ee775u; recomp_jump(c, 0x4ee77bu); return;
}
__attribute__((noinline)) void fn_004ee77b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004ee77b MOV EDX,dword ptr [EDI] */
    {   /* 004ee77d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ee77f MOV ECX,EDI */
    {   /* 004ee781 CALL dword ptr [EDX + 0x334] */
        uint32_t t_ = rd32((c->r[2] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee787u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee781u; recomp_jump(c, 0x4ee787u); return;
}
__attribute__((noinline)) void fn_004ee787(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 004ee787 MOV BL,AL */
    c->r[0] = rd32(c->r[6]);  /* 004ee789 MOV EAX,dword ptr [ESI] */
    {   /* 004ee78b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ee78c MOV ECX,ESI */
    wr8((c->r[4] + 0x18u), (uint8_t)((uint8_t)c->r[3]));  /* 004ee78e MOV byte ptr [ESP + 0x18],BL */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 004ee792 MOV dword ptr [ESP + 0x14],EBP */
    {   /* 004ee796 CALL dword ptr [EAX + 0x224] */
        uint32_t t_ = rd32((c->r[0] + 0x224u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee79cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee796u; recomp_jump(c, 0x4ee79cu); return;
}
__attribute__((noinline)) void fn_004ee79c(X86 *RECOMP_CTX c) {
    {   /* 004ee79c TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004ee79e MOV dword ptr [ESP + 0x18],EAX */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x0u));  /* 004ee7a2 MOV byte ptr [ESP + 0x20],0x0 */
    if (c->eflags_zf) { c->eip = 0x4ee7a7u; recomp_jump(c, 0x4ee840u); return; }  /* 004ee7a7 JE 0x4ee840 */
    c->eip = 0x4ee7a7u; recomp_jump(c, 0x4ee7adu); return;
}
__attribute__((noinline)) void fn_004ee7ad(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004ee7ad MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004ee7af MOV ECX,EDI */
    {   /* 004ee7b1 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee7b7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee7b1u; recomp_jump(c, 0x4ee7b7u); return;
}
__attribute__((noinline)) void fn_004ee7b7(X86 *RECOMP_CTX c) {
    {   /* 004ee7b7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee7b9u; recomp_jump(c, 0x4ee840u); return; }  /* 004ee7b9 JE 0x4ee840 */
    c->eip = 0x4ee7b9u; recomp_jump(c, 0x4ee7bfu); return;
}
__attribute__((noinline)) void fn_004ee7bf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad51cau)) & 0xffu);  /* 004ee7bf MOV AL,byte ptr [0xad51ca] */
    {   /* 004ee7c4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[5]));  /* 004ee7c6 MOV dword ptr [ESP + 0x24],EBP */
    if (!c->eflags_zf) { c->eip = 0x4ee7cau; recomp_jump(c, 0x4ee840u); return; }  /* 004ee7ca JNE 0x4ee840 */
    c->eip = 0x4ee7cau; recomp_jump(c, 0x4ee7ccu); return;
}
__attribute__((noinline)) void fn_004ee7cc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004ee7cc MOV EDX,dword ptr [EDI] */
    c->r[0] = (c->r[4] + 0x24u);  /* 004ee7ce LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 004ee7d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee7d3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ee7d4 MOV ECX,EDI */
    {   /* 004ee7d6 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee7dcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee7d6u; recomp_jump(c, 0x4ee7dcu); return;
}
__attribute__((noinline)) void fn_004ee7dc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ee7dc MOV ECX,EAX */
    {   /* 004ee7de CALL 0x605210 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee7e3u);
        recomp_call(c, 0x605210u);
    }
    c->eip = 0x4ee7deu; recomp_jump(c, 0x4ee7e3u); return;
}
__attribute__((noinline)) void fn_004ee7e3(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 004ee7e3 MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 004ee7e7 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 004ee7eb CMP EAX,EBP */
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
    if (c->eflags_zf) { c->eip = 0x4ee7edu; recomp_jump(c, 0x4ee840u); return; }  /* 004ee7ed JE 0x4ee840 */
    c->eip = 0x4ee7edu; recomp_jump(c, 0x4ee7efu); return;
}
__attribute__((noinline)) void fn_004ee7ef(X86 *RECOMP_CTX c) {
    {   /* 004ee7ef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee7f0 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4dc4u;  /* 004ee7f2 MOV ECX,0xae4dc4 */
    {   /* 004ee7f7 CALL 0x6671a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee7fcu);
        recomp_call(c, 0x6671a0u);
    }
    c->eip = 0x4ee7f7u; recomp_jump(c, 0x4ee7fcu); return;
}
__attribute__((noinline)) void fn_004ee7fc(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004ee7fc MOV EBP,EAX */
    {   /* 004ee7fe TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[5];  /* 004ee800 MOV EBX,EBP */
    if (c->eflags_zf) { c->eip = 0x4ee802u; recomp_jump(c, 0x4ee837u); return; }  /* 004ee802 JE 0x4ee837 */
    c->eip = 0x4ee802u; recomp_jump(c, 0x4ee804u); return;
}
__attribute__((noinline)) void fn_004ee804(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 004ee804 MOV ECX,dword ptr [EBP] */
    {   /* 004ee807 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee809u; recomp_jump(c, 0x4ee830u); return; }  /* 004ee809 JE 0x4ee830 */
    c->eip = 0x4ee809u; recomp_jump(c, 0x4ee80bu); return;
}
__attribute__((noinline)) void fn_004ee80b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 004ee80b MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 004ee80f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee811 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee812 CALL 0x665bf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee817u);
        recomp_call(c, 0x665bf0u);
    }
    c->eip = 0x4ee812u; recomp_jump(c, 0x4ee817u); return;
}
__attribute__((noinline)) void fn_004ee817(X86 *RECOMP_CTX c) {
    {   /* 004ee817 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee819u; recomp_jump(c, 0x4ee822u); return; }  /* 004ee819 JE 0x4ee822 */
    c->eip = 0x4ee819u; recomp_jump(c, 0x4ee81bu); return;
}
__attribute__((noinline)) void fn_004ee81b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[0] + 0x4u))) & 0xffu);  /* 004ee81b MOV CL,byte ptr [EAX + 0x4] */
    {   /* 004ee81e TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee820u; recomp_jump(c, 0x4ee82bu); return; }  /* 004ee820 JNE 0x4ee82b */
    c->eip = 0x4ee820u; recomp_jump(c, 0x4ee822u); return;
}
__attribute__((noinline)) void fn_004ee822(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 004ee822 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 004ee825 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee827u; recomp_jump(c, 0x4ee804u); return; }  /* 004ee827 JNE 0x4ee804 */
    c->eip = 0x4ee827u; recomp_jump(c, 0x4ee829u); return;
}
__attribute__((noinline)) void fn_004ee829(X86 *RECOMP_CTX c) {
    c->eip = 0x4ee829u; recomp_jump(c, 0x4ee830u); return;  /* 004ee829 JMP 0x4ee830 */
}
__attribute__((noinline)) void fn_004ee82b(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 004ee82b MOV byte ptr [ESP + 0x20],0x1 */
    c->eip = 0x4ee82bu; recomp_jump(c, 0x4ee830u); return;
}
__attribute__((noinline)) void fn_004ee830(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 004ee830 MOV ECX,EBX */
    {   /* 004ee832 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee837u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x4ee832u; recomp_jump(c, 0x4ee837u); return;
}
__attribute__((noinline)) void fn_004ee837(X86 *RECOMP_CTX c) {
    {   /* 004ee837 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee838 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee83du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4ee838u; recomp_jump(c, 0x4ee83du); return;
}
__attribute__((noinline)) void fn_004ee83d(X86 *RECOMP_CTX c) {
    {   /* 004ee83d ADD ESP,0x4 */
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
    c->eip = 0x4ee83du; recomp_jump(c, 0x4ee840u); return;
}
__attribute__((noinline)) void fn_004ee840(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ee840 MOV EDX,dword ptr [ESI] */
    {   /* 004ee842 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ee844 MOV ECX,ESI */
    {   /* 004ee846 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee84cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee846u; recomp_jump(c, 0x4ee84cu); return;
}
__attribute__((noinline)) void fn_004ee84c(X86 *RECOMP_CTX c) {
    {   /* 004ee84c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 004ee84d MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 004ee851 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ee852 MOV ECX,ESI */
    {   /* 004ee854 CALL 0x5d2350 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee859u);
        recomp_call(c, 0x5d2350u);
    }
    c->eip = 0x4ee854u; recomp_jump(c, 0x4ee859u); return;
}
__attribute__((noinline)) void fn_004ee859(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004ee859 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 004ee85d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee85e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee85f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee861 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ee862 MOV ECX,ESI */
    {   /* 004ee864 CALL 0x4d2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee869u);
        recomp_call(c, 0x4d2150u);
    }
    c->eip = 0x4ee864u; recomp_jump(c, 0x4ee869u); return;
}
__attribute__((noinline)) void fn_004ee869(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ee869 MOV EDX,dword ptr [ESI] */
    {   /* 004ee86b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee86c FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004ee86f PUSH 0x21 */
        uint32_t v_ = 0x21u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ee871 MOV ECX,ESI */
    {   /* 004ee873 CALL dword ptr [EDX + 0x284] */
        uint32_t t_ = rd32((c->r[2] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee879u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee873u; recomp_jump(c, 0x4ee879u); return;
}
__attribute__((noinline)) void fn_004ee879(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 004ee879 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 004ee87d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 004ee87e MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 004ee882 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee883 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee884 CALL 0x53ac50 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee889u);
        recomp_call(c, 0x53ac50u);
    }
    c->eip = 0x4ee884u; recomp_jump(c, 0x4ee889u); return;
}
__attribute__((noinline)) void fn_004ee889(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 004ee889 MOV EDX,dword ptr [ESP + 0x4c] */
    c->r[3] = c->r[0];  /* 004ee88d MOV EBX,EAX */
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[3]));  /* 004ee88f MOV dword ptr [ESP + 0x44],EBX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x44u)));  /* 004ee893 FILD dword ptr [ESP + 0x44] */
    {   /* 004ee897 ADD ESP,0x20 */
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
    {   /* 004ee89a FSTP double ptr [EDX] */
        wrf64(c->r[2], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ee89au; recomp_jump(c, 0x4ee89cu); return;
}
__attribute__((noinline)) void fn_004ee89c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ee89c MOV AL,byte ptr [0xadb894] */
    {   /* 004ee8a1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee8a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4ee8a4u; recomp_jump(c, 0x4ee8b4u); return; }  /* 004ee8a4 JE 0x4ee8b4 */
    c->eip = 0x4ee8a4u; recomp_jump(c, 0x4ee8a6u); return;
}
__attribute__((noinline)) void fn_004ee8a6(X86 *RECOMP_CTX c) {
    {   /* 004ee8a6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee8a7 PUSH 0xa0558c */
        uint32_t v_ = 0xa0558cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee8ac CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee8b1u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ee8acu; recomp_jump(c, 0x4ee8b1u); return;
}
__attribute__((noinline)) void fn_004ee8b1(X86 *RECOMP_CTX c) {
    {   /* 004ee8b1 ADD ESP,0x8 */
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
    c->eip = 0x4ee8b1u; recomp_jump(c, 0x4ee8b4u); return;
}
__attribute__((noinline)) void fn_004ee8b4(X86 *RECOMP_CTX c) {
    {   /* 004ee8b4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ee8b5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee8b6 MOV AL,0x1 */
    {   /* 004ee8b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004ee8b9 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee8bc RET */
}
__attribute__((noinline)) void fn_004ee8c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 004ee8c0 MOV EAX,dword ptr [ESP + 0x8] */
    fpush(c, rdf64(0x9fb158u));  /* 004ee8c4 FLD double ptr [0x9fb158] */
    {   /* 004ee8ca PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 004ee8cb MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 004ee8cf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee8d0 FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ee8d2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee8d3 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee8d5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee8d7u; recomp_jump(c, 0x4ee8e1u); return; }  /* 004ee8d7 JE 0x4ee8e1 */
    c->eip = 0x4ee8d7u; recomp_jump(c, 0x4ee8d9u); return;
}
__attribute__((noinline)) void fn_004ee8d9(X86 *RECOMP_CTX c) {
    {   /* 004ee8d9 CMP byte ptr [EAX + 0x4],0x6 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee8ddu; recomp_jump(c, 0x4ee8e1u); return; }  /* 004ee8dd JNE 0x4ee8e1 */
    c->eip = 0x4ee8ddu; recomp_jump(c, 0x4ee8dfu); return;
}
__attribute__((noinline)) void fn_004ee8df(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004ee8df MOV EDI,EAX */
    c->eip = 0x4ee8dfu; recomp_jump(c, 0x4ee8e1u); return;
}
__attribute__((noinline)) void fn_004ee8e1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004ee8e1 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 004ee8e5 CMP ESI,dword ptr [0xadb82c] */
        uint32_t a_ = c->r[6], b_ = rd32(0xadb82cu);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee8ebu; recomp_jump(c, 0x4ee8ffu); return; }  /* 004ee8eb JNE 0x4ee8ff */
    c->eip = 0x4ee8ebu; recomp_jump(c, 0x4ee8edu); return;
}
__attribute__((noinline)) void fn_004ee8ed(X86 *RECOMP_CTX c) {
    {   /* 004ee8ed CMP EDI,dword ptr [0xadb828] */
        uint32_t a_ = c->r[7], b_ = rd32(0xadb828u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee8f3u; recomp_jump(c, 0x4ee8ffu); return; }  /* 004ee8f3 JNE 0x4ee8ff */
    c->eip = 0x4ee8f3u; recomp_jump(c, 0x4ee8f5u); return;
}
__attribute__((noinline)) void fn_004ee8f5(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadb830u));  /* 004ee8f5 FLD float ptr [0xadb830] */
    {   /* 004ee8fb FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ee8fdu; recomp_jump(c, 0x4ee971u); return;  /* 004ee8fd JMP 0x4ee971 */
}
__attribute__((noinline)) void fn_004ee8ff(X86 *RECOMP_CTX c) {
    {   /* 004ee8ff TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee901u; recomp_jump(c, 0x4ee98fu); return; }  /* 004ee901 JE 0x4ee98f */
    c->eip = 0x4ee901u; recomp_jump(c, 0x4ee907u); return;
}
__attribute__((noinline)) void fn_004ee907(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ee907 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ee909 MOV ECX,ESI */
    {   /* 004ee90b CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee911u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee90bu; recomp_jump(c, 0x4ee911u); return;
}
__attribute__((noinline)) void fn_004ee911(X86 *RECOMP_CTX c) {
    {   /* 004ee911 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee913u; recomp_jump(c, 0x4ee98fu); return; }  /* 004ee913 JE 0x4ee98f */
    c->eip = 0x4ee913u; recomp_jump(c, 0x4ee915u); return;
}
__attribute__((noinline)) void fn_004ee915(X86 *RECOMP_CTX c) {
    {   /* 004ee915 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ee917 MOV ECX,ESI */
    {   /* 004ee919 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee91eu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x4ee919u; recomp_jump(c, 0x4ee91eu); return;
}
__attribute__((noinline)) void fn_004ee91e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x40u));  /* 004ee91e MOV ECX,dword ptr [EAX + 0x40] */
    {   /* 004ee921 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee923u; recomp_jump(c, 0x4ee935u); return; }  /* 004ee923 JNE 0x4ee935 */
    c->eip = 0x4ee923u; recomp_jump(c, 0x4ee925u); return;
}
__attribute__((noinline)) void fn_004ee925(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x3cu));  /* 004ee925 MOV ECX,dword ptr [EAX + 0x3c] */
    {   /* 004ee928 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee92au; recomp_jump(c, 0x4ee935u); return; }  /* 004ee92a JNE 0x4ee935 */
    c->eip = 0x4ee92au; recomp_jump(c, 0x4ee92cu); return;
}
__attribute__((noinline)) void fn_004ee92c(X86 *RECOMP_CTX c) {
    {   /* 004ee92c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ee92e MOV ECX,ESI */
    {   /* 004ee930 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee935u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x4ee930u; recomp_jump(c, 0x4ee935u); return;
}
__attribute__((noinline)) void fn_004ee935(X86 *RECOMP_CTX c) {
    {   /* 004ee935 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee937u; recomp_jump(c, 0x4ee95du); return; }  /* 004ee937 JE 0x4ee95d */
    c->eip = 0x4ee937u; recomp_jump(c, 0x4ee939u); return;
}
__attribute__((noinline)) void fn_004ee939(X86 *RECOMP_CTX c) {
    {   /* 004ee939 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee93bu; recomp_jump(c, 0x4ee95du); return; }  /* 004ee93b JE 0x4ee95d */
    c->eip = 0x4ee93bu; recomp_jump(c, 0x4ee93du); return;
}
__attribute__((noinline)) void fn_004ee93d(X86 *RECOMP_CTX c) {
    {   /* 004ee93d CMP ESI,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[6], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004ee943 SETE CL */
    {   /* 004ee946 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee947 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x24u);  /* 004ee948 LEA ECX,dword ptr [EAX + 0x24] */
    {   /* 004ee94b CALL 0x461270 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee950u);
        recomp_call(c, 0x461270u);
    }
    c->eip = 0x4ee94bu; recomp_jump(c, 0x4ee950u); return;
}
__attribute__((noinline)) void fn_004ee950(X86 *RECOMP_CTX c) {
    {   /* 004ee950 CMP EAX,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x4ee953u; recomp_jump(c, 0x4ee95du); return; }  /* 004ee953 JE 0x4ee95d */
    c->eip = 0x4ee953u; recomp_jump(c, 0x4ee955u); return;
}
__attribute__((noinline)) void fn_004ee955(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ee955 FLD double ptr [0x9ebfb8] */
    {   /* 004ee95b FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ee95bu; recomp_jump(c, 0x4ee95du); return;
}
__attribute__((noinline)) void fn_004ee95d(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[3]));  /* 004ee95d FLD double ptr [EBX] */
    wr32(0xadb82cu, (uint32_t)(c->r[6]));  /* 004ee95f MOV dword ptr [0xadb82c],ESI */
    {   /* 004ee965 FSTP float ptr [0xadb830] */
        wrf32(0xadb830u, fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32(0xadb828u, (uint32_t)(c->r[7]));  /* 004ee96b MOV dword ptr [0xadb828],EDI */
    c->eip = 0x4ee96bu; recomp_jump(c, 0x4ee971u); return;
}
__attribute__((noinline)) void fn_004ee971(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ee971 MOV AL,byte ptr [0xadb894] */
    {   /* 004ee976 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee978u; recomp_jump(c, 0x4ee98fu); return; }  /* 004ee978 JE 0x4ee98f */
    c->eip = 0x4ee978u; recomp_jump(c, 0x4ee97au); return;
}
__attribute__((noinline)) void fn_004ee97a(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[3]));  /* 004ee97a FLD double ptr [EBX] */
    {   /* 004ee97c SUB ESP,0x8 */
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
    {   /* 004ee97f FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ee982 PUSH 0xa055a4 */
        uint32_t v_ = 0xa055a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ee987 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee98cu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ee987u; recomp_jump(c, 0x4ee98cu); return;
}
__attribute__((noinline)) void fn_004ee98c(X86 *RECOMP_CTX c) {
    {   /* 004ee98c ADD ESP,0xc */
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
    c->eip = 0x4ee98cu; recomp_jump(c, 0x4ee98fu); return;
}
__attribute__((noinline)) void fn_004ee98f(X86 *RECOMP_CTX c) {
    {   /* 004ee98f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ee990 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ee991 MOV AL,0x1 */
    {   /* 004ee993 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ee994 RET */
}
__attribute__((noinline)) void fn_004ee9a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 004ee9a0 MOV EAX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 004ee9a5 MOV dword ptr [ESP + 0x4],EAX */
    c->eip = 0x4ee9a9u; recomp_jump(c, 0x4ee8c0u); return;  /* 004ee9a9 JMP 0x4ee8c0 */
}
__attribute__((noinline)) void fn_004ee9b0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0xa04bd8u));  /* 004ee9b0 FLD double ptr [0xa04bd8] */
    {   /* 004ee9b6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ee9b7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ee9bb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee9bd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ee9be MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ee9c2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ee9c4u; recomp_jump(c, 0x4eea4du); return; }  /* 004ee9c4 JE 0x4eea4d */
    c->eip = 0x4ee9c4u; recomp_jump(c, 0x4ee9cau); return;
}
__attribute__((noinline)) void fn_004ee9ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ee9ca MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ee9cc MOV ECX,ESI */
    {   /* 004ee9ce CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ee9d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ee9ceu; recomp_jump(c, 0x4ee9d4u); return;
}
__attribute__((noinline)) void fn_004ee9d4(X86 *RECOMP_CTX c) {
    {   /* 004ee9d4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ee9d6u; recomp_jump(c, 0x4eea4du); return; }  /* 004ee9d6 JE 0x4eea4d */
    c->eip = 0x4ee9d6u; recomp_jump(c, 0x4ee9d8u); return;
}
__attribute__((noinline)) void fn_004ee9d8(X86 *RECOMP_CTX c) {
    {   /* 004ee9d8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ee9da MOV ECX,ESI */
    {   /* 004ee9dc CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee9e1u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x4ee9dcu; recomp_jump(c, 0x4ee9e1u); return;
}
__attribute__((noinline)) void fn_004ee9e1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x40u));  /* 004ee9e1 MOV ECX,dword ptr [EAX + 0x40] */
    {   /* 004ee9e4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee9e6u; recomp_jump(c, 0x4ee9f8u); return; }  /* 004ee9e6 JNE 0x4ee9f8 */
    c->eip = 0x4ee9e6u; recomp_jump(c, 0x4ee9e8u); return;
}
__attribute__((noinline)) void fn_004ee9e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x3cu));  /* 004ee9e8 MOV ECX,dword ptr [EAX + 0x3c] */
    {   /* 004ee9eb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ee9edu; recomp_jump(c, 0x4ee9f8u); return; }  /* 004ee9ed JNE 0x4ee9f8 */
    c->eip = 0x4ee9edu; recomp_jump(c, 0x4ee9efu); return;
}
__attribute__((noinline)) void fn_004ee9ef(X86 *RECOMP_CTX c) {
    {   /* 004ee9ef PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ee9f1 MOV ECX,ESI */
    {   /* 004ee9f3 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ee9f8u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x4ee9f3u; recomp_jump(c, 0x4ee9f8u); return;
}
__attribute__((noinline)) void fn_004ee9f8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 004ee9f8 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 004ee9fc XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ee9fe TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eea00u; recomp_jump(c, 0x4eea0au); return; }  /* 004eea00 JE 0x4eea0a */
    c->eip = 0x4eea00u; recomp_jump(c, 0x4eea02u); return;
}
__attribute__((noinline)) void fn_004eea02(X86 *RECOMP_CTX c) {
    {   /* 004eea02 CMP byte ptr [EDX + 0x4],0x6 */
        uint32_t ad_ = (c->r[2] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eea06u; recomp_jump(c, 0x4eea0au); return; }  /* 004eea06 JNE 0x4eea0a */
    c->eip = 0x4eea06u; recomp_jump(c, 0x4eea08u); return;
}
__attribute__((noinline)) void fn_004eea08(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[2];  /* 004eea08 MOV ECX,EDX */
    c->eip = 0x4eea08u; recomp_jump(c, 0x4eea0au); return;
}
__attribute__((noinline)) void fn_004eea0a(X86 *RECOMP_CTX c) {
    {   /* 004eea0a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eea0cu; recomp_jump(c, 0x4eea2fu); return; }  /* 004eea0c JE 0x4eea2f */
    c->eip = 0x4eea0cu; recomp_jump(c, 0x4eea0eu); return;
}
__attribute__((noinline)) void fn_004eea0e(X86 *RECOMP_CTX c) {
    {   /* 004eea0e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eea10u; recomp_jump(c, 0x4eea2fu); return; }  /* 004eea10 JE 0x4eea2f */
    c->eip = 0x4eea10u; recomp_jump(c, 0x4eea12u); return;
}
__attribute__((noinline)) void fn_004eea12(X86 *RECOMP_CTX c) {
    {   /* 004eea12 CMP ESI,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[6], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004eea18 SETE DL */
    {   /* 004eea1b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eea1c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x24u);  /* 004eea1d LEA ECX,dword ptr [EAX + 0x24] */
    {   /* 004eea20 CALL 0x461270 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eea25u);
        recomp_call(c, 0x461270u);
    }
    c->eip = 0x4eea20u; recomp_jump(c, 0x4eea25u); return;
}
__attribute__((noinline)) void fn_004eea25(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004eea25 MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 004eea29 FILD dword ptr [ESP + 0x18] */
    {   /* 004eea2d FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4eea2du; recomp_jump(c, 0x4eea2fu); return;
}
__attribute__((noinline)) void fn_004eea2f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eea2f MOV AL,byte ptr [0xadb894] */
    {   /* 004eea34 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eea36u; recomp_jump(c, 0x4eea4du); return; }  /* 004eea36 JE 0x4eea4d */
    c->eip = 0x4eea36u; recomp_jump(c, 0x4eea38u); return;
}
__attribute__((noinline)) void fn_004eea38(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004eea38 FLD double ptr [EDI] */
    {   /* 004eea3a SUB ESP,0x8 */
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
    {   /* 004eea3d FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004eea40 PUSH 0xa055bc */
        uint32_t v_ = 0xa055bcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eea45 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eea4au);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eea45u; recomp_jump(c, 0x4eea4au); return;
}
__attribute__((noinline)) void fn_004eea4a(X86 *RECOMP_CTX c) {
    {   /* 004eea4a ADD ESP,0xc */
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
    c->eip = 0x4eea4au; recomp_jump(c, 0x4eea4du); return;
}
__attribute__((noinline)) void fn_004eea4d(X86 *RECOMP_CTX c) {
    {   /* 004eea4d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eea4e MOV AL,0x1 */
    {   /* 004eea50 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eea51 RET */
}
__attribute__((noinline)) void fn_004eea60(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eea60 FLD double ptr [0x9fb158] */
    {   /* 004eea66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004eea67 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004eea6b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004eea6d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004eea6e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004eea72 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4eea74u; recomp_jump(c, 0x4eeaafu); return; }  /* 004eea74 JE 0x4eeaaf */
    c->eip = 0x4eea74u; recomp_jump(c, 0x4eea76u); return;
}
__attribute__((noinline)) void fn_004eea76(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004eea76 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004eea78 MOV ECX,ESI */
    {   /* 004eea7a CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eea80u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eea7au; recomp_jump(c, 0x4eea80u); return;
}
__attribute__((noinline)) void fn_004eea80(X86 *RECOMP_CTX c) {
    {   /* 004eea80 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eea82u; recomp_jump(c, 0x4eeaafu); return; }  /* 004eea82 JE 0x4eeaaf */
    c->eip = 0x4eea82u; recomp_jump(c, 0x4eea84u); return;
}
__attribute__((noinline)) void fn_004eea84(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 004eea84 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 004eea87 PUSH 0x9f2734 */
        uint32_t v_ = 0x9f2734u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eea8c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004eea8d MOV ECX,ESI */
    {   /* 004eea8f CALL 0x4cf430 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eea94u);
        recomp_call(c, 0x4cf430u);
    }
    c->eip = 0x4eea8fu; recomp_jump(c, 0x4eea94u); return;
}
__attribute__((noinline)) void fn_004eea94(X86 *RECOMP_CTX c) {
    {   /* 004eea94 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eea96u; recomp_jump(c, 0x4eeaa7u); return; }  /* 004eea96 JE 0x4eeaa7 */
    c->eip = 0x4eea96u; recomp_jump(c, 0x4eea98u); return;
}
__attribute__((noinline)) void fn_004eea98(X86 *RECOMP_CTX c) {
    {   /* 004eea98 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eea9a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eea9b CALL 0x719000 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eeaa0u);
        recomp_call(c, 0x719000u);
    }
    c->eip = 0x4eea9bu; recomp_jump(c, 0x4eeaa0u); return;
}
__attribute__((noinline)) void fn_004eeaa0(X86 *RECOMP_CTX c) {
    {   /* 004eeaa0 ADD ESP,0x8 */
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
    {   /* 004eeaa3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eeaa5u; recomp_jump(c, 0x4eeaafu); return; }  /* 004eeaa5 JE 0x4eeaaf */
    c->eip = 0x4eeaa5u; recomp_jump(c, 0x4eeaa7u); return;
}
__attribute__((noinline)) void fn_004eeaa7(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004eeaa7 FLD double ptr [0x9ebfb8] */
    {   /* 004eeaad FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4eeaadu; recomp_jump(c, 0x4eeaafu); return;
}
__attribute__((noinline)) void fn_004eeaaf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eeaaf MOV AL,byte ptr [0xadb894] */
    {   /* 004eeab4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eeab6u; recomp_jump(c, 0x4eeacdu); return; }  /* 004eeab6 JE 0x4eeacd */
    c->eip = 0x4eeab6u; recomp_jump(c, 0x4eeab8u); return;
}
__attribute__((noinline)) void fn_004eeab8(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004eeab8 FLD double ptr [EDI] */
    {   /* 004eeaba SUB ESP,0x8 */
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
    {   /* 004eeabd FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004eeac0 PUSH 0xa055d4 */
        uint32_t v_ = 0xa055d4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeac5 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eeacau);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eeac5u; recomp_jump(c, 0x4eeacau); return;
}
__attribute__((noinline)) void fn_004eeaca(X86 *RECOMP_CTX c) {
    {   /* 004eeaca ADD ESP,0xc */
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
    c->eip = 0x4eeacau; recomp_jump(c, 0x4eeacdu); return;
}
__attribute__((noinline)) void fn_004eeacd(X86 *RECOMP_CTX c) {
    {   /* 004eeacd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eeace MOV AL,0x1 */
    {   /* 004eead0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eead1 RET */
}
__attribute__((noinline)) void fn_004eeae0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eeae0 FLD double ptr [0x9fb158] */
    {   /* 004eeae6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004eeae7 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004eeaeb TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004eeaed PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004eeaee MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004eeaf2 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4eeaf4u; recomp_jump(c, 0x4eeb2fu); return; }  /* 004eeaf4 JE 0x4eeb2f */
    c->eip = 0x4eeaf4u; recomp_jump(c, 0x4eeaf6u); return;
}
__attribute__((noinline)) void fn_004eeaf6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004eeaf6 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004eeaf8 MOV ECX,ESI */
    {   /* 004eeafa CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eeb00u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eeafau; recomp_jump(c, 0x4eeb00u); return;
}
__attribute__((noinline)) void fn_004eeb00(X86 *RECOMP_CTX c) {
    {   /* 004eeb00 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eeb02u; recomp_jump(c, 0x4eeb2fu); return; }  /* 004eeb02 JE 0x4eeb2f */
    c->eip = 0x4eeb02u; recomp_jump(c, 0x4eeb04u); return;
}
__attribute__((noinline)) void fn_004eeb04(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 004eeb04 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 004eeb07 PUSH 0x9f2734 */
        uint32_t v_ = 0x9f2734u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeb0c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004eeb0d MOV ECX,ESI */
    {   /* 004eeb0f CALL 0x4cf430 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eeb14u);
        recomp_call(c, 0x4cf430u);
    }
    c->eip = 0x4eeb0fu; recomp_jump(c, 0x4eeb14u); return;
}
__attribute__((noinline)) void fn_004eeb14(X86 *RECOMP_CTX c) {
    {   /* 004eeb14 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eeb16u; recomp_jump(c, 0x4eeb27u); return; }  /* 004eeb16 JE 0x4eeb27 */
    c->eip = 0x4eeb16u; recomp_jump(c, 0x4eeb18u); return;
}
__attribute__((noinline)) void fn_004eeb18(X86 *RECOMP_CTX c) {
    {   /* 004eeb18 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeb1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeb1b CALL 0x719040 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eeb20u);
        recomp_call(c, 0x719040u);
    }
    c->eip = 0x4eeb1bu; recomp_jump(c, 0x4eeb20u); return;
}
__attribute__((noinline)) void fn_004eeb20(X86 *RECOMP_CTX c) {
    {   /* 004eeb20 ADD ESP,0x8 */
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
    {   /* 004eeb23 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eeb25u; recomp_jump(c, 0x4eeb2fu); return; }  /* 004eeb25 JE 0x4eeb2f */
    c->eip = 0x4eeb25u; recomp_jump(c, 0x4eeb27u); return;
}
__attribute__((noinline)) void fn_004eeb27(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004eeb27 FLD double ptr [0x9ebfb8] */
    {   /* 004eeb2d FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4eeb2du; recomp_jump(c, 0x4eeb2fu); return;
}
__attribute__((noinline)) void fn_004eeb2f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eeb2f MOV AL,byte ptr [0xadb894] */
    {   /* 004eeb34 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eeb36u; recomp_jump(c, 0x4eeb4du); return; }  /* 004eeb36 JE 0x4eeb4d */
    c->eip = 0x4eeb36u; recomp_jump(c, 0x4eeb38u); return;
}
__attribute__((noinline)) void fn_004eeb38(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[7]));  /* 004eeb38 FLD double ptr [EDI] */
    {   /* 004eeb3a SUB ESP,0x8 */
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
    {   /* 004eeb3d FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004eeb40 PUSH 0xa055ec */
        uint32_t v_ = 0xa055ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeb45 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eeb4au);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eeb45u; recomp_jump(c, 0x4eeb4au); return;
}
__attribute__((noinline)) void fn_004eeb4a(X86 *RECOMP_CTX c) {
    {   /* 004eeb4a ADD ESP,0xc */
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
    c->eip = 0x4eeb4au; recomp_jump(c, 0x4eeb4du); return;
}
__attribute__((noinline)) void fn_004eeb4d(X86 *RECOMP_CTX c) {
    {   /* 004eeb4d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eeb4e MOV AL,0x1 */
    {   /* 004eeb50 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eeb51 RET */
}
__attribute__((noinline)) void fn_004eeb60(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 004eeb60 MOV ECX,dword ptr [ESP + 0x4] */
    fpush(c, rdf64(0x9fb158u));  /* 004eeb64 FLD double ptr [0x9fb158] */
    {   /* 004eeb6a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004eeb6c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004eeb6d MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004eeb71 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4eeb73u; recomp_jump(c, 0x4eebb6u); return; }  /* 004eeb73 JE 0x4eebb6 */
    c->eip = 0x4eeb73u; recomp_jump(c, 0x4eeb75u); return;
}
__attribute__((noinline)) void fn_004eeb75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 004eeb75 MOV EAX,dword ptr [ECX] */
    {   /* 004eeb77 PUSH 0xa3ccc0 */
        uint32_t v_ = 0xa3ccc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeb7c CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eeb82u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eeb7cu; recomp_jump(c, 0x4eeb82u); return;
}
__attribute__((noinline)) void fn_004eeb82(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004eeb82 MOV ECX,EAX */
    {   /* 004eeb84 CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eeb89u);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x4eeb84u; recomp_jump(c, 0x4eeb89u); return;
}
__attribute__((noinline)) void fn_004eeb89(X86 *RECOMP_CTX c) {
    {   /* 004eeb89 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eeb8bu; recomp_jump(c, 0x4eebb6u); return; }  /* 004eeb8b JE 0x4eebb6 */
    c->eip = 0x4eeb8bu; recomp_jump(c, 0x4eeb8du); return;
}
__attribute__((noinline)) void fn_004eeb8d(X86 *RECOMP_CTX c) {
    {   /* 004eeb8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeb8e PUSH 0xb48728 */
        uint32_t v_ = 0xb48728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeb93 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eeb98u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x4eeb93u; recomp_jump(c, 0x4eeb98u); return;
}
__attribute__((noinline)) void fn_004eeb98(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 004eeb98 MOV ECX,dword ptr [EAX + 0xc] */
    c->r[1] = shr32_f(c, c->r[1], 0x4u);  /* 004eeb9b SHR ECX,0x4 */
    {   /* 004eeb9e ADD ESP,0x8 */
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
    {   /* 004eeba1 TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eeba4u; recomp_jump(c, 0x4eebaeu); return; }  /* 004eeba4 JE 0x4eebae */
    c->eip = 0x4eeba4u; recomp_jump(c, 0x4eeba6u); return;
}
__attribute__((noinline)) void fn_004eeba6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 004eeba6 FLD float ptr [0x9eb4e0] */
    c->eip = 0x4eebacu; recomp_jump(c, 0x4eebb4u); return;  /* 004eebac JMP 0x4eebb4 */
}
__attribute__((noinline)) void fn_004eebae(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 004eebae FLD float ptr [0xa60f94] */
    c->eip = 0x4eebaeu; recomp_jump(c, 0x4eebb4u); return;
}
__attribute__((noinline)) void fn_004eebb4(X86 *RECOMP_CTX c) {
    {   /* 004eebb4 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4eebb4u; recomp_jump(c, 0x4eebb6u); return;
}
__attribute__((noinline)) void fn_004eebb6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eebb6 MOV AL,byte ptr [0xadb894] */
    {   /* 004eebbb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eebbdu; recomp_jump(c, 0x4eebd4u); return; }  /* 004eebbd JE 0x4eebd4 */
    c->eip = 0x4eebbdu; recomp_jump(c, 0x4eebbfu); return;
}
__attribute__((noinline)) void fn_004eebbf(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 004eebbf FLD double ptr [ESI] */
    {   /* 004eebc1 SUB ESP,0x8 */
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
    {   /* 004eebc4 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004eebc7 PUSH 0xa05600 */
        uint32_t v_ = 0xa05600u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eebcc CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eebd1u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eebccu; recomp_jump(c, 0x4eebd1u); return;
}
__attribute__((noinline)) void fn_004eebd1(X86 *RECOMP_CTX c) {
    {   /* 004eebd1 ADD ESP,0xc */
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
    c->eip = 0x4eebd1u; recomp_jump(c, 0x4eebd4u); return;
}
__attribute__((noinline)) void fn_004eebd4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eebd4 MOV AL,0x1 */
    {   /* 004eebd6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eebd7 RET */
}
__attribute__((noinline)) void fn_004eebe0(X86 *RECOMP_CTX c) {
    {   /* 004eebe0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 004eebe1 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 004eebe5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004eebe7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eebe8u; recomp_jump(c, 0x4eebfau); return; }  /* 004eebe8 JNE 0x4eebfa */
    c->eip = 0x4eebe8u; recomp_jump(c, 0x4eebeau); return;
}
__attribute__((noinline)) void fn_004eebea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004eebea MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 004eebf0 MOV EAX,dword ptr [ECX] */
    {   /* 004eebf2 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eebf8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eebf2u; recomp_jump(c, 0x4eebf8u); return;
}
__attribute__((noinline)) void fn_004eebf8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004eebf8 MOV ESI,EAX */
    c->eip = 0x4eebf8u; recomp_jump(c, 0x4eebfau); return;
}
__attribute__((noinline)) void fn_004eebfa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 004eebfa MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 004eebfe TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004eec00 MOV EDI,dword ptr [ESP + 0x18] */
    if (c->eflags_zf) { c->eip = 0x4eec04u; recomp_jump(c, 0x4eec1eu); return; }  /* 004eec04 JE 0x4eec1e */
    c->eip = 0x4eec04u; recomp_jump(c, 0x4eec06u); return;
}
__attribute__((noinline)) void fn_004eec06(X86 *RECOMP_CTX c) {
    {   /* 004eec06 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eec08u; recomp_jump(c, 0x4eec1eu); return; }  /* 004eec08 JE 0x4eec1e */
    c->eip = 0x4eec08u; recomp_jump(c, 0x4eec0au); return;
}
__attribute__((noinline)) void fn_004eec0a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x44u);  /* 004eec0a LEA ECX,dword ptr [EAX + 0x44] */
    {   /* 004eec0d CALL 0x41d2b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eec12u);
        recomp_call(c, 0x41d2b0u);
    }
    c->eip = 0x4eec0du; recomp_jump(c, 0x4eec12u); return;
}
__attribute__((noinline)) void fn_004eec12(X86 *RECOMP_CTX c) {
    {   /* 004eec12 CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x4eec14u; recomp_jump(c, 0x4eec1eu); return; }  /* 004eec14 JNE 0x4eec1e */
    c->eip = 0x4eec14u; recomp_jump(c, 0x4eec16u); return;
}
__attribute__((noinline)) void fn_004eec16(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004eec16 FLD double ptr [0x9ebfb8] */
    {   /* 004eec1c FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4eec1cu; recomp_jump(c, 0x4eec1eu); return;
}
__attribute__((noinline)) void fn_004eec1e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eec1e MOV AL,byte ptr [0xadb894] */
    {   /* 004eec23 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eec25u; recomp_jump(c, 0x4eec98u); return; }  /* 004eec25 JE 0x4eec98 */
    c->eip = 0x4eec25u; recomp_jump(c, 0x4eec27u); return;
}
__attribute__((noinline)) void fn_004eec27(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eec27 FLD double ptr [0x9fb158] */
    {   /* 004eec2d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[7]));  /* 004eec2f FLD double ptr [EDI] */
    {   /* 004eec31 PUSH 0xaaf928 */
        uint32_t v_ = 0xaaf928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eec36 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 004eec38 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eec3d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eec3f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004eec40 FNSTSW AX */
    {   /* 004eec42 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4eec45u; recomp_jump(c, 0x4eec72u); return; }  /* 004eec45 JNP 0x4eec72 */
    c->eip = 0x4eec45u; recomp_jump(c, 0x4eec47u); return;
}
__attribute__((noinline)) void fn_004eec47(X86 *RECOMP_CTX c) {
    {   /* 004eec47 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4eec4cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4eec47u; recomp_jump(c, 0x4eec4cu); return;
}
__attribute__((noinline)) void fn_004eec4c(X86 *RECOMP_CTX c) {
    {   /* 004eec4c ADD ESP,0x14 */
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
    {   /* 004eec4f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eec51u; recomp_jump(c, 0x4eec5au); return; }  /* 004eec51 JE 0x4eec5a */
    c->eip = 0x4eec51u; recomp_jump(c, 0x4eec53u); return;
}
__attribute__((noinline)) void fn_004eec53(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004eec53 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004eec56 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eec58u; recomp_jump(c, 0x4eec5fu); return; }  /* 004eec58 JNE 0x4eec5f */
    c->eip = 0x4eec58u; recomp_jump(c, 0x4eec5au); return;
}
__attribute__((noinline)) void fn_004eec5a(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004eec5a MOV EAX,0x9eb416 */
    c->eip = 0x4eec5au; recomp_jump(c, 0x4eec5fu); return;
}
__attribute__((noinline)) void fn_004eec5f(X86 *RECOMP_CTX c) {
    {   /* 004eec5f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eec60 PUSH 0xa0562c */
        uint32_t v_ = 0xa0562cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eec65 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eec6au);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eec65u; recomp_jump(c, 0x4eec6au); return;
}
__attribute__((noinline)) void fn_004eec6a(X86 *RECOMP_CTX c) {
    {   /* 004eec6a ADD ESP,0x8 */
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
    {   /* 004eec6d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eec6e MOV AL,0x1 */
    {   /* 004eec70 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eec71 RET */
}
__attribute__((noinline)) void fn_004eec72(X86 *RECOMP_CTX c) {
    {   /* 004eec72 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4eec77u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4eec72u; recomp_jump(c, 0x4eec77u); return;
}
__attribute__((noinline)) void fn_004eec77(X86 *RECOMP_CTX c) {
    {   /* 004eec77 ADD ESP,0x14 */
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
    {   /* 004eec7a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eec7cu; recomp_jump(c, 0x4eec85u); return; }  /* 004eec7c JE 0x4eec85 */
    c->eip = 0x4eec7cu; recomp_jump(c, 0x4eec7eu); return;
}
__attribute__((noinline)) void fn_004eec7e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004eec7e MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004eec81 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eec83u; recomp_jump(c, 0x4eec8au); return; }  /* 004eec83 JNE 0x4eec8a */
    c->eip = 0x4eec83u; recomp_jump(c, 0x4eec85u); return;
}
__attribute__((noinline)) void fn_004eec85(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004eec85 MOV EAX,0x9eb416 */
    c->eip = 0x4eec85u; recomp_jump(c, 0x4eec8au); return;
}
__attribute__((noinline)) void fn_004eec8a(X86 *RECOMP_CTX c) {
    {   /* 004eec8a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eec8b PUSH 0xa05618 */
        uint32_t v_ = 0xa05618u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eec90 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eec95u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eec90u; recomp_jump(c, 0x4eec95u); return;
}
__attribute__((noinline)) void fn_004eec95(X86 *RECOMP_CTX c) {
    {   /* 004eec95 ADD ESP,0x8 */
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
    c->eip = 0x4eec95u; recomp_jump(c, 0x4eec98u); return;
}
__attribute__((noinline)) void fn_004eec98(X86 *RECOMP_CTX c) {
    {   /* 004eec98 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eec99 MOV AL,0x1 */
    {   /* 004eec9b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eec9c RET */
}
__attribute__((noinline)) void fn_004eeca0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 004eeca0 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 004eeca4 CALL 0x4c0bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eeca9u);
        recomp_call(c, 0x4c0bd0u);
    }
    c->eip = 0x4eeca4u; recomp_jump(c, 0x4eeca9u); return;
}
__attribute__((noinline)) void fn_004eeca9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 004eeca9 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 004eecad CMP EAX,ECX */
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
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004eecaf MOV EAX,dword ptr [ESP + 0x10] */
    if (!c->eflags_zf) { c->eip = 0x4eecb3u; recomp_jump(c, 0x4eecbdu); return; }  /* 004eecb3 JNE 0x4eecbd */
    c->eip = 0x4eecb3u; recomp_jump(c, 0x4eecb5u); return;
}
__attribute__((noinline)) void fn_004eecb5(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004eecb5 FLD double ptr [0x9ebfb8] */
    {   /* 004eecbb FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4eecbbu; recomp_jump(c, 0x4eecbdu); return;
}
__attribute__((noinline)) void fn_004eecbd(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eecbd MOV DL,byte ptr [0xadb894] */
    {   /* 004eecc3 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eecc5u; recomp_jump(c, 0x4eed36u); return; }  /* 004eecc5 JE 0x4eed36 */
    c->eip = 0x4eecc5u; recomp_jump(c, 0x4eecc7u); return;
}
__attribute__((noinline)) void fn_004eecc7(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eecc7 FLD double ptr [0x9fb158] */
    {   /* 004eeccd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[0]));  /* 004eeccf FLD double ptr [EAX] */
    {   /* 004eecd1 PUSH 0xaaf928 */
        uint32_t v_ = 0xaaf928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eecd6 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 004eecd8 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eecdd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eecdf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004eece0 FNSTSW AX */
    {   /* 004eece2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4eece5u; recomp_jump(c, 0x4eed10u); return; }  /* 004eece5 JNP 0x4eed10 */
    c->eip = 0x4eece5u; recomp_jump(c, 0x4eece7u); return;
}
__attribute__((noinline)) void fn_004eece7(X86 *RECOMP_CTX c) {
    {   /* 004eece7 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4eececu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4eece7u; recomp_jump(c, 0x4eececu); return;
}
__attribute__((noinline)) void fn_004eecec(X86 *RECOMP_CTX c) {
    {   /* 004eecec ADD ESP,0x14 */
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
    {   /* 004eecef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eecf1u; recomp_jump(c, 0x4eecfau); return; }  /* 004eecf1 JE 0x4eecfa */
    c->eip = 0x4eecf1u; recomp_jump(c, 0x4eecf3u); return;
}
__attribute__((noinline)) void fn_004eecf3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004eecf3 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004eecf6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eecf8u; recomp_jump(c, 0x4eecffu); return; }  /* 004eecf8 JNE 0x4eecff */
    c->eip = 0x4eecf8u; recomp_jump(c, 0x4eecfau); return;
}
__attribute__((noinline)) void fn_004eecfa(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004eecfa MOV EAX,0x9eb416 */
    c->eip = 0x4eecfau; recomp_jump(c, 0x4eecffu); return;
}
__attribute__((noinline)) void fn_004eecff(X86 *RECOMP_CTX c) {
    {   /* 004eecff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eed00 PUSH 0xa0562c */
        uint32_t v_ = 0xa0562cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eed05 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eed0au);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eed05u; recomp_jump(c, 0x4eed0au); return;
}
__attribute__((noinline)) void fn_004eed0a(X86 *RECOMP_CTX c) {
    {   /* 004eed0a ADD ESP,0x8 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eed0d MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eed0f RET */
}
__attribute__((noinline)) void fn_004eed10(X86 *RECOMP_CTX c) {
    {   /* 004eed10 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4eed15u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4eed10u; recomp_jump(c, 0x4eed15u); return;
}
__attribute__((noinline)) void fn_004eed15(X86 *RECOMP_CTX c) {
    {   /* 004eed15 ADD ESP,0x14 */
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
    {   /* 004eed18 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eed1au; recomp_jump(c, 0x4eed23u); return; }  /* 004eed1a JE 0x4eed23 */
    c->eip = 0x4eed1au; recomp_jump(c, 0x4eed1cu); return;
}
__attribute__((noinline)) void fn_004eed1c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004eed1c MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004eed1f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eed21u; recomp_jump(c, 0x4eed28u); return; }  /* 004eed21 JNE 0x4eed28 */
    c->eip = 0x4eed21u; recomp_jump(c, 0x4eed23u); return;
}
__attribute__((noinline)) void fn_004eed23(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004eed23 MOV EAX,0x9eb416 */
    c->eip = 0x4eed23u; recomp_jump(c, 0x4eed28u); return;
}
__attribute__((noinline)) void fn_004eed28(X86 *RECOMP_CTX c) {
    {   /* 004eed28 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eed29 PUSH 0xa05618 */
        uint32_t v_ = 0xa05618u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eed2e CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eed33u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eed2eu; recomp_jump(c, 0x4eed33u); return;
}
__attribute__((noinline)) void fn_004eed33(X86 *RECOMP_CTX c) {
    {   /* 004eed33 ADD ESP,0x8 */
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
    c->eip = 0x4eed33u; recomp_jump(c, 0x4eed36u); return;
}
__attribute__((noinline)) void fn_004eed36(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eed36 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eed38 RET */
}
__attribute__((noinline)) void fn_004eed40(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eed40 FLD double ptr [0x9fb158] */
    {   /* 004eed46 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 004eed47 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 004eed4b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eed4c FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 004eed4e MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 004eed52 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eed53 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004eed55 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eed57u; recomp_jump(c, 0x4eed91u); return; }  /* 004eed57 JE 0x4eed91 */
    c->eip = 0x4eed57u; recomp_jump(c, 0x4eed59u); return;
}
__attribute__((noinline)) void fn_004eed59(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004eed59 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004eed5b MOV ECX,ESI */
    {   /* 004eed5d CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eed63u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eed5du; recomp_jump(c, 0x4eed63u); return;
}
__attribute__((noinline)) void fn_004eed63(X86 *RECOMP_CTX c) {
    {   /* 004eed63 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eed65u; recomp_jump(c, 0x4eed91u); return; }  /* 004eed65 JE 0x4eed91 */
    c->eip = 0x4eed65u; recomp_jump(c, 0x4eed67u); return;
}
__attribute__((noinline)) void fn_004eed67(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004eed67 MOV ECX,ESI */
    c->r[7] = c->r[6];  /* 004eed69 MOV EDI,ESI */
    {   /* 004eed6b CALL 0x5d2360 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eed70u);
        recomp_call(c, 0x5d2360u);
    }
    c->eip = 0x4eed6bu; recomp_jump(c, 0x4eed70u); return;
}
__attribute__((noinline)) void fn_004eed70(X86 *RECOMP_CTX c) {
    {   /* 004eed70 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eed72u; recomp_jump(c, 0x4eed91u); return; }  /* 004eed72 JE 0x4eed91 */
    c->eip = 0x4eed72u; recomp_jump(c, 0x4eed74u); return;
}
__attribute__((noinline)) void fn_004eed74(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 004eed74 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 004eed77 CALL 0x41e4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eed7cu);
        recomp_call(c, 0x41e4e0u);
    }
    c->eip = 0x4eed77u; recomp_jump(c, 0x4eed7cu); return;
}
__attribute__((noinline)) void fn_004eed7c(X86 *RECOMP_CTX c) {
    {   /* 004eed7c FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004eed82 FNSTSW AX */
    {   /* 004eed84 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eed87u; recomp_jump(c, 0x4eed91u); return; }  /* 004eed87 JNE 0x4eed91 */
    c->eip = 0x4eed87u; recomp_jump(c, 0x4eed89u); return;
}
__attribute__((noinline)) void fn_004eed89(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004eed89 FLD double ptr [0x9ebfb8] */
    {   /* 004eed8f FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4eed8fu; recomp_jump(c, 0x4eed91u); return;
}
__attribute__((noinline)) void fn_004eed91(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eed91 MOV AL,byte ptr [0xadb894] */
    {   /* 004eed96 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eed98u; recomp_jump(c, 0x4eee0cu); return; }  /* 004eed98 JE 0x4eee0c */
    c->eip = 0x4eed98u; recomp_jump(c, 0x4eed9au); return;
}
__attribute__((noinline)) void fn_004eed9a(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eed9a FLD double ptr [0x9fb158] */
    {   /* 004eeda0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[3]));  /* 004eeda2 FLD double ptr [EBX] */
    {   /* 004eeda4 PUSH 0xaaf928 */
        uint32_t v_ = 0xaaf928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeda9 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 004eedab PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eedb0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eedb2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004eedb3 FNSTSW AX */
    {   /* 004eedb5 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4eedb8u; recomp_jump(c, 0x4eede6u); return; }  /* 004eedb8 JNP 0x4eede6 */
    c->eip = 0x4eedb8u; recomp_jump(c, 0x4eedbau); return;
}
__attribute__((noinline)) void fn_004eedba(X86 *RECOMP_CTX c) {
    {   /* 004eedba CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4eedbfu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4eedbau; recomp_jump(c, 0x4eedbfu); return;
}
__attribute__((noinline)) void fn_004eedbf(X86 *RECOMP_CTX c) {
    {   /* 004eedbf ADD ESP,0x14 */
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
    {   /* 004eedc2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eedc4u; recomp_jump(c, 0x4eedcdu); return; }  /* 004eedc4 JE 0x4eedcd */
    c->eip = 0x4eedc4u; recomp_jump(c, 0x4eedc6u); return;
}
__attribute__((noinline)) void fn_004eedc6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004eedc6 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004eedc9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eedcbu; recomp_jump(c, 0x4eedd2u); return; }  /* 004eedcb JNE 0x4eedd2 */
    c->eip = 0x4eedcbu; recomp_jump(c, 0x4eedcdu); return;
}
__attribute__((noinline)) void fn_004eedcd(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004eedcd MOV EAX,0x9eb416 */
    c->eip = 0x4eedcdu; recomp_jump(c, 0x4eedd2u); return;
}
__attribute__((noinline)) void fn_004eedd2(X86 *RECOMP_CTX c) {
    {   /* 004eedd2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eedd3 PUSH 0xa05650 */
        uint32_t v_ = 0xa05650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eedd8 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eedddu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eedd8u; recomp_jump(c, 0x4eedddu); return;
}
__attribute__((noinline)) void fn_004eeddd(X86 *RECOMP_CTX c) {
    {   /* 004eeddd ADD ESP,0x8 */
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
    {   /* 004eede0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004eede1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eede2 MOV AL,0x1 */
    {   /* 004eede4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eede5 RET */
}
__attribute__((noinline)) void fn_004eede6(X86 *RECOMP_CTX c) {
    {   /* 004eede6 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4eedebu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4eede6u; recomp_jump(c, 0x4eedebu); return;
}
__attribute__((noinline)) void fn_004eedeb(X86 *RECOMP_CTX c) {
    {   /* 004eedeb ADD ESP,0x14 */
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
    {   /* 004eedee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eedf0u; recomp_jump(c, 0x4eedf9u); return; }  /* 004eedf0 JE 0x4eedf9 */
    c->eip = 0x4eedf0u; recomp_jump(c, 0x4eedf2u); return;
}
__attribute__((noinline)) void fn_004eedf2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004eedf2 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004eedf5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eedf7u; recomp_jump(c, 0x4eedfeu); return; }  /* 004eedf7 JNE 0x4eedfe */
    c->eip = 0x4eedf7u; recomp_jump(c, 0x4eedf9u); return;
}
__attribute__((noinline)) void fn_004eedf9(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004eedf9 MOV EAX,0x9eb416 */
    c->eip = 0x4eedf9u; recomp_jump(c, 0x4eedfeu); return;
}
__attribute__((noinline)) void fn_004eedfe(X86 *RECOMP_CTX c) {
    {   /* 004eedfe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eedff PUSH 0xa0563c */
        uint32_t v_ = 0xa0563cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eee04 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eee09u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eee04u; recomp_jump(c, 0x4eee09u); return;
}
__attribute__((noinline)) void fn_004eee09(X86 *RECOMP_CTX c) {
    {   /* 004eee09 ADD ESP,0x8 */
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
    c->eip = 0x4eee09u; recomp_jump(c, 0x4eee0cu); return;
}
__attribute__((noinline)) void fn_004eee0c(X86 *RECOMP_CTX c) {
    {   /* 004eee0c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004eee0d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eee0e MOV AL,0x1 */
    {   /* 004eee10 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eee11 RET */
}
__attribute__((noinline)) void fn_004eee20(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eee20 FLD double ptr [0x9fb158] */
    {   /* 004eee26 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 004eee27 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 004eee2b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eee2c FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    {   /* 004eee2e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 004eee2f MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 004eee33 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004eee35 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eee37u; recomp_jump(c, 0x4eee49u); return; }  /* 004eee37 JE 0x4eee49 */
    c->eip = 0x4eee37u; recomp_jump(c, 0x4eee39u); return;
}
__attribute__((noinline)) void fn_004eee39(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004eee39 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004eee3b MOV ECX,EDI */
    {   /* 004eee3d CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eee43u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eee3du; recomp_jump(c, 0x4eee43u); return;
}
__attribute__((noinline)) void fn_004eee43(X86 *RECOMP_CTX c) {
    {   /* 004eee43 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eee45u; recomp_jump(c, 0x4eee49u); return; }  /* 004eee45 JE 0x4eee49 */
    c->eip = 0x4eee45u; recomp_jump(c, 0x4eee47u); return;
}
__attribute__((noinline)) void fn_004eee47(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 004eee47 MOV ESI,EDI */
    c->eip = 0x4eee47u; recomp_jump(c, 0x4eee49u); return;
}
__attribute__((noinline)) void fn_004eee49(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004eee49 MOV ECX,ESI */
    {   /* 004eee4b CALL 0x5d2480 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eee50u);
        recomp_call(c, 0x5d2480u);
    }
    c->eip = 0x4eee4bu; recomp_jump(c, 0x4eee50u); return;
}
__attribute__((noinline)) void fn_004eee50(X86 *RECOMP_CTX c) {
    {   /* 004eee50 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eee52u; recomp_jump(c, 0x4eee5cu); return; }  /* 004eee52 JE 0x4eee5c */
    c->eip = 0x4eee52u; recomp_jump(c, 0x4eee54u); return;
}
__attribute__((noinline)) void fn_004eee54(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004eee54 FLD double ptr [0x9ebfb8] */
    {   /* 004eee5a FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4eee5au; recomp_jump(c, 0x4eee5cu); return;
}
__attribute__((noinline)) void fn_004eee5c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eee5c MOV AL,byte ptr [0xadb894] */
    {   /* 004eee61 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eee63u; recomp_jump(c, 0x4eeed7u); return; }  /* 004eee63 JE 0x4eeed7 */
    c->eip = 0x4eee63u; recomp_jump(c, 0x4eee65u); return;
}
__attribute__((noinline)) void fn_004eee65(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eee65 FLD double ptr [0x9fb158] */
    {   /* 004eee6b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[3]));  /* 004eee6d FLD double ptr [EBX] */
    {   /* 004eee6f PUSH 0xaaf928 */
        uint32_t v_ = 0xaaf928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eee74 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 004eee76 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eee7b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eee7d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004eee7e FNSTSW AX */
    {   /* 004eee80 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4eee83u; recomp_jump(c, 0x4eeeb1u); return; }  /* 004eee83 JNP 0x4eeeb1 */
    c->eip = 0x4eee83u; recomp_jump(c, 0x4eee85u); return;
}
__attribute__((noinline)) void fn_004eee85(X86 *RECOMP_CTX c) {
    {   /* 004eee85 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4eee8au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4eee85u; recomp_jump(c, 0x4eee8au); return;
}
__attribute__((noinline)) void fn_004eee8a(X86 *RECOMP_CTX c) {
    {   /* 004eee8a ADD ESP,0x14 */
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
    {   /* 004eee8d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eee8fu; recomp_jump(c, 0x4eee98u); return; }  /* 004eee8f JE 0x4eee98 */
    c->eip = 0x4eee8fu; recomp_jump(c, 0x4eee91u); return;
}
__attribute__((noinline)) void fn_004eee91(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004eee91 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004eee94 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eee96u; recomp_jump(c, 0x4eee9du); return; }  /* 004eee96 JNE 0x4eee9d */
    c->eip = 0x4eee96u; recomp_jump(c, 0x4eee98u); return;
}
__attribute__((noinline)) void fn_004eee98(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004eee98 MOV EAX,0x9eb416 */
    c->eip = 0x4eee98u; recomp_jump(c, 0x4eee9du); return;
}
__attribute__((noinline)) void fn_004eee9d(X86 *RECOMP_CTX c) {
    {   /* 004eee9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eee9e PUSH 0xa05674 */
        uint32_t v_ = 0xa05674u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeea3 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eeea8u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eeea3u; recomp_jump(c, 0x4eeea8u); return;
}
__attribute__((noinline)) void fn_004eeea8(X86 *RECOMP_CTX c) {
    {   /* 004eeea8 ADD ESP,0x8 */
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
    {   /* 004eeeab POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004eeeac POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eeead MOV AL,0x1 */
    {   /* 004eeeaf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eeeb0 RET */
}
__attribute__((noinline)) void fn_004eeeb1(X86 *RECOMP_CTX c) {
    {   /* 004eeeb1 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4eeeb6u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4eeeb1u; recomp_jump(c, 0x4eeeb6u); return;
}
__attribute__((noinline)) void fn_004eeeb6(X86 *RECOMP_CTX c) {
    {   /* 004eeeb6 ADD ESP,0x14 */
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
    {   /* 004eeeb9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eeebbu; recomp_jump(c, 0x4eeec4u); return; }  /* 004eeebb JE 0x4eeec4 */
    c->eip = 0x4eeebbu; recomp_jump(c, 0x4eeebdu); return;
}
__attribute__((noinline)) void fn_004eeebd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004eeebd MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004eeec0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eeec2u; recomp_jump(c, 0x4eeec9u); return; }  /* 004eeec2 JNE 0x4eeec9 */
    c->eip = 0x4eeec2u; recomp_jump(c, 0x4eeec4u); return;
}
__attribute__((noinline)) void fn_004eeec4(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004eeec4 MOV EAX,0x9eb416 */
    c->eip = 0x4eeec4u; recomp_jump(c, 0x4eeec9u); return;
}
__attribute__((noinline)) void fn_004eeec9(X86 *RECOMP_CTX c) {
    {   /* 004eeec9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeeca PUSH 0xa05660 */
        uint32_t v_ = 0xa05660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeecf CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eeed4u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eeecfu; recomp_jump(c, 0x4eeed4u); return;
}
__attribute__((noinline)) void fn_004eeed4(X86 *RECOMP_CTX c) {
    {   /* 004eeed4 ADD ESP,0x8 */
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
    c->eip = 0x4eeed4u; recomp_jump(c, 0x4eeed7u); return;
}
__attribute__((noinline)) void fn_004eeed7(X86 *RECOMP_CTX c) {
    {   /* 004eeed7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004eeed8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eeed9 MOV AL,0x1 */
    {   /* 004eeedb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eeedc RET */
}
__attribute__((noinline)) void fn_004eeee0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eeee0 FLD double ptr [0x9fb158] */
    {   /* 004eeee6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 004eeee7 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 004eeeeb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeeec FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    {   /* 004eeeee PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 004eeeef MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 004eeef3 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004eeef5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eeef7u; recomp_jump(c, 0x4eef09u); return; }  /* 004eeef7 JE 0x4eef09 */
    c->eip = 0x4eeef7u; recomp_jump(c, 0x4eeef9u); return;
}
__attribute__((noinline)) void fn_004eeef9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004eeef9 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004eeefb MOV ECX,EDI */
    {   /* 004eeefd CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eef03u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eeefdu; recomp_jump(c, 0x4eef03u); return;
}
__attribute__((noinline)) void fn_004eef03(X86 *RECOMP_CTX c) {
    {   /* 004eef03 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eef05u; recomp_jump(c, 0x4eef09u); return; }  /* 004eef05 JE 0x4eef09 */
    c->eip = 0x4eef05u; recomp_jump(c, 0x4eef07u); return;
}
__attribute__((noinline)) void fn_004eef07(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 004eef07 MOV ESI,EDI */
    c->eip = 0x4eef07u; recomp_jump(c, 0x4eef09u); return;
}
__attribute__((noinline)) void fn_004eef09(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 004eef09 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 004eef0c MOV EDX,dword ptr [ECX] */
    {   /* 004eef0e CALL dword ptr [EDX + 0x2bc] */
        uint32_t t_ = rd32((c->r[2] + 0x2bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x4eef14u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eef0eu; recomp_jump(c, 0x4eef14u); return;
}
__attribute__((noinline)) void fn_004eef14(X86 *RECOMP_CTX c) {
    {   /* 004eef14 TEST AH,0x2 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eef17u; recomp_jump(c, 0x4eef21u); return; }  /* 004eef17 JE 0x4eef21 */
    c->eip = 0x4eef17u; recomp_jump(c, 0x4eef19u); return;
}
__attribute__((noinline)) void fn_004eef19(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004eef19 FLD double ptr [0x9ebfb8] */
    {   /* 004eef1f FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4eef1fu; recomp_jump(c, 0x4eef21u); return;
}
__attribute__((noinline)) void fn_004eef21(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eef21 MOV AL,byte ptr [0xadb894] */
    {   /* 004eef26 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eef28u; recomp_jump(c, 0x4eef9cu); return; }  /* 004eef28 JE 0x4eef9c */
    c->eip = 0x4eef28u; recomp_jump(c, 0x4eef2au); return;
}
__attribute__((noinline)) void fn_004eef2a(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eef2a FLD double ptr [0x9fb158] */
    {   /* 004eef30 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[3]));  /* 004eef32 FLD double ptr [EBX] */
    {   /* 004eef34 PUSH 0xaaf928 */
        uint32_t v_ = 0xaaf928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eef39 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 004eef3b PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eef40 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eef42 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004eef43 FNSTSW AX */
    {   /* 004eef45 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4eef48u; recomp_jump(c, 0x4eef76u); return; }  /* 004eef48 JNP 0x4eef76 */
    c->eip = 0x4eef48u; recomp_jump(c, 0x4eef4au); return;
}
__attribute__((noinline)) void fn_004eef4a(X86 *RECOMP_CTX c) {
    {   /* 004eef4a CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4eef4fu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4eef4au; recomp_jump(c, 0x4eef4fu); return;
}
__attribute__((noinline)) void fn_004eef4f(X86 *RECOMP_CTX c) {
    {   /* 004eef4f ADD ESP,0x14 */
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
    {   /* 004eef52 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eef54u; recomp_jump(c, 0x4eef5du); return; }  /* 004eef54 JE 0x4eef5d */
    c->eip = 0x4eef54u; recomp_jump(c, 0x4eef56u); return;
}
__attribute__((noinline)) void fn_004eef56(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004eef56 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004eef59 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eef5bu; recomp_jump(c, 0x4eef62u); return; }  /* 004eef5b JNE 0x4eef62 */
    c->eip = 0x4eef5bu; recomp_jump(c, 0x4eef5du); return;
}
__attribute__((noinline)) void fn_004eef5d(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004eef5d MOV EAX,0x9eb416 */
    c->eip = 0x4eef5du; recomp_jump(c, 0x4eef62u); return;
}
__attribute__((noinline)) void fn_004eef62(X86 *RECOMP_CTX c) {
    {   /* 004eef62 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eef63 PUSH 0xa05698 */
        uint32_t v_ = 0xa05698u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eef68 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eef6du);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eef68u; recomp_jump(c, 0x4eef6du); return;
}
__attribute__((noinline)) void fn_004eef6d(X86 *RECOMP_CTX c) {
    {   /* 004eef6d ADD ESP,0x8 */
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
    {   /* 004eef70 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004eef71 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eef72 MOV AL,0x1 */
    {   /* 004eef74 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eef75 RET */
}
__attribute__((noinline)) void fn_004eef76(X86 *RECOMP_CTX c) {
    {   /* 004eef76 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4eef7bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4eef76u; recomp_jump(c, 0x4eef7bu); return;
}
__attribute__((noinline)) void fn_004eef7b(X86 *RECOMP_CTX c) {
    {   /* 004eef7b ADD ESP,0x14 */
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
    {   /* 004eef7e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eef80u; recomp_jump(c, 0x4eef89u); return; }  /* 004eef80 JE 0x4eef89 */
    c->eip = 0x4eef80u; recomp_jump(c, 0x4eef82u); return;
}
__attribute__((noinline)) void fn_004eef82(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004eef82 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004eef85 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4eef87u; recomp_jump(c, 0x4eef8eu); return; }  /* 004eef87 JNE 0x4eef8e */
    c->eip = 0x4eef87u; recomp_jump(c, 0x4eef89u); return;
}
__attribute__((noinline)) void fn_004eef89(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004eef89 MOV EAX,0x9eb416 */
    c->eip = 0x4eef89u; recomp_jump(c, 0x4eef8eu); return;
}
__attribute__((noinline)) void fn_004eef8e(X86 *RECOMP_CTX c) {
    {   /* 004eef8e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eef8f PUSH 0xa05684 */
        uint32_t v_ = 0xa05684u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eef94 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eef99u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4eef94u; recomp_jump(c, 0x4eef99u); return;
}
__attribute__((noinline)) void fn_004eef99(X86 *RECOMP_CTX c) {
    {   /* 004eef99 ADD ESP,0x8 */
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
    c->eip = 0x4eef99u; recomp_jump(c, 0x4eef9cu); return;
}
__attribute__((noinline)) void fn_004eef9c(X86 *RECOMP_CTX c) {
    {   /* 004eef9c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004eef9d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004eef9e MOV AL,0x1 */
    {   /* 004eefa0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004eefa1 RET */
}
__attribute__((noinline)) void fn_004eefb0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004eefb0 FLD double ptr [0x9fb158] */
    {   /* 004eefb6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 004eefb7 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 004eefbb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eefbc FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    {   /* 004eefbe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 004eefbf MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 004eefc3 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004eefc5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eefc7u; recomp_jump(c, 0x4eefd9u); return; }  /* 004eefc7 JE 0x4eefd9 */
    c->eip = 0x4eefc7u; recomp_jump(c, 0x4eefc9u); return;
}
__attribute__((noinline)) void fn_004eefc9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004eefc9 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004eefcb MOV ECX,EDI */
    {   /* 004eefcd CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4eefd3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4eefcdu; recomp_jump(c, 0x4eefd3u); return;
}
__attribute__((noinline)) void fn_004eefd3(X86 *RECOMP_CTX c) {
    {   /* 004eefd3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eefd5u; recomp_jump(c, 0x4eefd9u); return; }  /* 004eefd5 JE 0x4eefd9 */
    c->eip = 0x4eefd5u; recomp_jump(c, 0x4eefd7u); return;
}
__attribute__((noinline)) void fn_004eefd7(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 004eefd7 MOV ESI,EDI */
    c->eip = 0x4eefd7u; recomp_jump(c, 0x4eefd9u); return;
}
__attribute__((noinline)) void fn_004eefd9(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 004eefd9 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 004eefdd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 004eefde LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 004eefe1 CALL 0x41f5d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eefe6u);
        recomp_call(c, 0x41f5d0u);
    }
    c->eip = 0x4eefe1u; recomp_jump(c, 0x4eefe6u); return;
}
__attribute__((noinline)) void fn_004eefe6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 004eefe6 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 004eefea FILD dword ptr [ESP + 0x1c] */
    {   /* 004eefee FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004eeff0 MOV AL,byte ptr [0xadb894] */
    {   /* 004eeff5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eeff7u; recomp_jump(c, 0x4ef067u); return; }  /* 004eeff7 JE 0x4ef067 */
    c->eip = 0x4eeff7u; recomp_jump(c, 0x4eeff9u); return;
}
__attribute__((noinline)) void fn_004eeff9(X86 *RECOMP_CTX c) {
    {   /* 004eeff9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eeffb PUSH 0xaaf928 */
        uint32_t v_ = 0xaaf928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef000 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef005 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef007 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef008 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef00du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4ef008u; recomp_jump(c, 0x4ef00du); return;
}
__attribute__((noinline)) void fn_004ef00d(X86 *RECOMP_CTX c) {
    {   /* 004ef00d ADD ESP,0x14 */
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
    {   /* 004ef010 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef012u; recomp_jump(c, 0x4ef024u); return; }  /* 004ef012 JE 0x4ef024 */
    c->eip = 0x4ef012u; recomp_jump(c, 0x4ef014u); return;
}
__attribute__((noinline)) void fn_004ef014(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004ef014 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004ef017 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef019u; recomp_jump(c, 0x4ef020u); return; }  /* 004ef019 JNE 0x4ef020 */
    c->eip = 0x4ef019u; recomp_jump(c, 0x4ef01bu); return;
}
__attribute__((noinline)) void fn_004ef01b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004ef01b MOV EAX,0x9eb416 */
    c->eip = 0x4ef01bu; recomp_jump(c, 0x4ef020u); return;
}
__attribute__((noinline)) void fn_004ef020(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004ef020 MOV ESI,EAX */
    c->eip = 0x4ef022u; recomp_jump(c, 0x4ef029u); return;  /* 004ef022 JMP 0x4ef029 */
}
__attribute__((noinline)) void fn_004ef024(X86 *RECOMP_CTX c) {
    c->r[6] = 0x9eb416u;  /* 004ef024 MOV ESI,0x9eb416 */
    c->eip = 0x4ef024u; recomp_jump(c, 0x4ef029u); return;
}
__attribute__((noinline)) void fn_004ef029(X86 *RECOMP_CTX c) {
    {   /* 004ef029 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef02b PUSH 0xaaf928 */
        uint32_t v_ = 0xaaf928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef030 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef035 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef037 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef038 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef03du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4ef038u; recomp_jump(c, 0x4ef03du); return;
}
__attribute__((noinline)) void fn_004ef03d(X86 *RECOMP_CTX c) {
    {   /* 004ef03d ADD ESP,0x14 */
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
    {   /* 004ef040 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef042u; recomp_jump(c, 0x4ef04bu); return; }  /* 004ef042 JE 0x4ef04b */
    c->eip = 0x4ef042u; recomp_jump(c, 0x4ef044u); return;
}
__attribute__((noinline)) void fn_004ef044(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004ef044 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004ef047 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef049u; recomp_jump(c, 0x4ef050u); return; }  /* 004ef049 JNE 0x4ef050 */
    c->eip = 0x4ef049u; recomp_jump(c, 0x4ef04bu); return;
}
__attribute__((noinline)) void fn_004ef04b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004ef04b MOV EAX,0x9eb416 */
    c->eip = 0x4ef04bu; recomp_jump(c, 0x4ef050u); return;
}
__attribute__((noinline)) void fn_004ef050(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[3]));  /* 004ef050 FLD double ptr [EBX] */
    {   /* 004ef052 SUB ESP,0x8 */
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
    {   /* 004ef055 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ef058 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef059 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef05a PUSH 0xa056a8 */
        uint32_t v_ = 0xa056a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef05f CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef064u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ef05fu; recomp_jump(c, 0x4ef064u); return;
}
__attribute__((noinline)) void fn_004ef064(X86 *RECOMP_CTX c) {
    {   /* 004ef064 ADD ESP,0x14 */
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
    c->eip = 0x4ef064u; recomp_jump(c, 0x4ef067u); return;
}
__attribute__((noinline)) void fn_004ef067(X86 *RECOMP_CTX c) {
    {   /* 004ef067 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ef068 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef069 MOV AL,0x1 */
    {   /* 004ef06b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef06c RET */
}
__attribute__((noinline)) void fn_004ef070(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ef070 FLD double ptr [0x9fb158] */
    {   /* 004ef076 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 004ef077 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 004ef07b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef07c FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 004ef07e MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 004ef082 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef083 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef085 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef087u; recomp_jump(c, 0x4ef0b1u); return; }  /* 004ef087 JE 0x4ef0b1 */
    c->eip = 0x4ef087u; recomp_jump(c, 0x4ef089u); return;
}
__attribute__((noinline)) void fn_004ef089(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ef089 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ef08b MOV ECX,ESI */
    {   /* 004ef08d CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ef093u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ef08du; recomp_jump(c, 0x4ef093u); return;
}
__attribute__((noinline)) void fn_004ef093(X86 *RECOMP_CTX c) {
    {   /* 004ef093 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef095u; recomp_jump(c, 0x4ef0b1u); return; }  /* 004ef095 JE 0x4ef0b1 */
    c->eip = 0x4ef095u; recomp_jump(c, 0x4ef097u); return;
}
__attribute__((noinline)) void fn_004ef097(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ef097 MOV EDX,dword ptr [ESI] */
    {   /* 004ef099 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ef09b MOV ECX,ESI */
    c->r[7] = c->r[6];  /* 004ef09d MOV EDI,ESI */
    {   /* 004ef09f CALL dword ptr [EDX + 0x334] */
        uint32_t t_ = rd32((c->r[2] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ef0a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ef09fu; recomp_jump(c, 0x4ef0a5u); return;
}
__attribute__((noinline)) void fn_004ef0a5(X86 *RECOMP_CTX c) {
    {   /* 004ef0a5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef0a7u; recomp_jump(c, 0x4ef0b1u); return; }  /* 004ef0a7 JE 0x4ef0b1 */
    c->eip = 0x4ef0a7u; recomp_jump(c, 0x4ef0a9u); return;
}
__attribute__((noinline)) void fn_004ef0a9(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ef0a9 FLD double ptr [0x9ebfb8] */
    {   /* 004ef0af FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ef0afu; recomp_jump(c, 0x4ef0b1u); return;
}
__attribute__((noinline)) void fn_004ef0b1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004ef0b1 MOV ECX,dword ptr [0xad51d4] */
    {   /* 004ef0b7 CMP EDI,ECX */
        uint32_t a_ = c->r[7], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef0b9u; recomp_jump(c, 0x4ef0cfu); return; }  /* 004ef0b9 JNE 0x4ef0cf */
    c->eip = 0x4ef0b9u; recomp_jump(c, 0x4ef0bbu); return;
}
__attribute__((noinline)) void fn_004ef0bb(X86 *RECOMP_CTX c) {
    {   /* 004ef0bb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef0bd CALL 0x64d4a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef0c2u);
        recomp_call(c, 0x64d4a0u);
    }
    c->eip = 0x4ef0bdu; recomp_jump(c, 0x4ef0c2u); return;
}
__attribute__((noinline)) void fn_004ef0c2(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 004ef0c2 MOVZX EAX,AL */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 004ef0c5 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 004ef0c9 FILD dword ptr [ESP + 0x1c] */
    {   /* 004ef0cd FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ef0cdu; recomp_jump(c, 0x4ef0cfu); return;
}
__attribute__((noinline)) void fn_004ef0cf(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ef0cf MOV AL,byte ptr [0xadb894] */
    {   /* 004ef0d4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef0d6u; recomp_jump(c, 0x4ef14au); return; }  /* 004ef0d6 JE 0x4ef14a */
    c->eip = 0x4ef0d6u; recomp_jump(c, 0x4ef0d8u); return;
}
__attribute__((noinline)) void fn_004ef0d8(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ef0d8 FLD double ptr [0x9fb158] */
    {   /* 004ef0de PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[3]));  /* 004ef0e0 FLD double ptr [EBX] */
    {   /* 004ef0e2 PUSH 0xaaf928 */
        uint32_t v_ = 0xaaf928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef0e7 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 004ef0e9 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef0ee PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef0f0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ef0f1 FNSTSW AX */
    {   /* 004ef0f3 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4ef0f6u; recomp_jump(c, 0x4ef124u); return; }  /* 004ef0f6 JNP 0x4ef124 */
    c->eip = 0x4ef0f6u; recomp_jump(c, 0x4ef0f8u); return;
}
__attribute__((noinline)) void fn_004ef0f8(X86 *RECOMP_CTX c) {
    {   /* 004ef0f8 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef0fdu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4ef0f8u; recomp_jump(c, 0x4ef0fdu); return;
}
__attribute__((noinline)) void fn_004ef0fd(X86 *RECOMP_CTX c) {
    {   /* 004ef0fd ADD ESP,0x14 */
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
    {   /* 004ef100 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef102u; recomp_jump(c, 0x4ef10bu); return; }  /* 004ef102 JE 0x4ef10b */
    c->eip = 0x4ef102u; recomp_jump(c, 0x4ef104u); return;
}
__attribute__((noinline)) void fn_004ef104(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004ef104 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004ef107 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef109u; recomp_jump(c, 0x4ef110u); return; }  /* 004ef109 JNE 0x4ef110 */
    c->eip = 0x4ef109u; recomp_jump(c, 0x4ef10bu); return;
}
__attribute__((noinline)) void fn_004ef10b(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004ef10b MOV EAX,0x9eb416 */
    c->eip = 0x4ef10bu; recomp_jump(c, 0x4ef110u); return;
}
__attribute__((noinline)) void fn_004ef110(X86 *RECOMP_CTX c) {
    {   /* 004ef110 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef111 PUSH 0xa056d8 */
        uint32_t v_ = 0xa056d8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef116 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef11bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ef116u; recomp_jump(c, 0x4ef11bu); return;
}
__attribute__((noinline)) void fn_004ef11b(X86 *RECOMP_CTX c) {
    {   /* 004ef11b ADD ESP,0x8 */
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
    {   /* 004ef11e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ef11f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef120 MOV AL,0x1 */
    {   /* 004ef122 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef123 RET */
}
__attribute__((noinline)) void fn_004ef124(X86 *RECOMP_CTX c) {
    {   /* 004ef124 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef129u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4ef124u; recomp_jump(c, 0x4ef129u); return;
}
__attribute__((noinline)) void fn_004ef129(X86 *RECOMP_CTX c) {
    {   /* 004ef129 ADD ESP,0x14 */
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
    {   /* 004ef12c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef12eu; recomp_jump(c, 0x4ef137u); return; }  /* 004ef12e JE 0x4ef137 */
    c->eip = 0x4ef12eu; recomp_jump(c, 0x4ef130u); return;
}
__attribute__((noinline)) void fn_004ef130(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004ef130 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004ef133 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef135u; recomp_jump(c, 0x4ef13cu); return; }  /* 004ef135 JNE 0x4ef13c */
    c->eip = 0x4ef135u; recomp_jump(c, 0x4ef137u); return;
}
__attribute__((noinline)) void fn_004ef137(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004ef137 MOV EAX,0x9eb416 */
    c->eip = 0x4ef137u; recomp_jump(c, 0x4ef13cu); return;
}
__attribute__((noinline)) void fn_004ef13c(X86 *RECOMP_CTX c) {
    {   /* 004ef13c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef13d PUSH 0xa056c4 */
        uint32_t v_ = 0xa056c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef142 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef147u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ef142u; recomp_jump(c, 0x4ef147u); return;
}
__attribute__((noinline)) void fn_004ef147(X86 *RECOMP_CTX c) {
    {   /* 004ef147 ADD ESP,0x8 */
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
    c->eip = 0x4ef147u; recomp_jump(c, 0x4ef14au); return;
}
__attribute__((noinline)) void fn_004ef14a(X86 *RECOMP_CTX c) {
    {   /* 004ef14a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ef14b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef14c MOV AL,0x1 */
    {   /* 004ef14e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef14f RET */
}
__attribute__((noinline)) void fn_004ef150(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ef150 FLD double ptr [0x9fb158] */
    {   /* 004ef156 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004ef157 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004ef15b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef15d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004ef15e MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 004ef162 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x4ef164u; recomp_jump(c, 0x4ef18bu); return; }  /* 004ef164 JE 0x4ef18b */
    c->eip = 0x4ef164u; recomp_jump(c, 0x4ef166u); return;
}
__attribute__((noinline)) void fn_004ef166(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ef166 MOV ECX,ESI */
    {   /* 004ef168 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef16du);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4ef168u; recomp_jump(c, 0x4ef16du); return;
}
__attribute__((noinline)) void fn_004ef16d(X86 *RECOMP_CTX c) {
    {   /* 004ef16d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef16fu; recomp_jump(c, 0x4ef18bu); return; }  /* 004ef16f JE 0x4ef18b */
    c->eip = 0x4ef16fu; recomp_jump(c, 0x4ef171u); return;
}
__attribute__((noinline)) void fn_004ef171(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ef171 MOV ECX,ESI */
    {   /* 004ef173 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef178u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4ef173u; recomp_jump(c, 0x4ef178u); return;
}
__attribute__((noinline)) void fn_004ef178(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ef178 MOV ECX,EAX */
    {   /* 004ef17a CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef17fu);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x4ef17au; recomp_jump(c, 0x4ef17fu); return;
}
__attribute__((noinline)) void fn_004ef17f(X86 *RECOMP_CTX c) {
    {   /* 004ef17f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef181u; recomp_jump(c, 0x4ef18bu); return; }  /* 004ef181 JE 0x4ef18b */
    c->eip = 0x4ef181u; recomp_jump(c, 0x4ef183u); return;
}
__attribute__((noinline)) void fn_004ef183(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ef183 FLD double ptr [0x9ebfb8] */
    {   /* 004ef189 FSTP double ptr [EDI] */
        wrf64(c->r[7], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ef189u; recomp_jump(c, 0x4ef18bu); return;
}
__attribute__((noinline)) void fn_004ef18b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ef18b MOV AL,byte ptr [0xadb894] */
    {   /* 004ef190 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef192u; recomp_jump(c, 0x4ef205u); return; }  /* 004ef192 JE 0x4ef205 */
    c->eip = 0x4ef192u; recomp_jump(c, 0x4ef194u); return;
}
__attribute__((noinline)) void fn_004ef194(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 004ef194 FLD double ptr [0x9fb158] */
    {   /* 004ef19a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, rdf64(c->r[7]));  /* 004ef19c FLD double ptr [EDI] */
    {   /* 004ef19e PUSH 0xaaf928 */
        uint32_t v_ = 0xaaf928u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef1a3 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    {   /* 004ef1a5 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef1aa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef1ac PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ef1ad FNSTSW AX */
    {   /* 004ef1af TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4ef1b2u; recomp_jump(c, 0x4ef1dfu); return; }  /* 004ef1b2 JNP 0x4ef1df */
    c->eip = 0x4ef1b2u; recomp_jump(c, 0x4ef1b4u); return;
}
__attribute__((noinline)) void fn_004ef1b4(X86 *RECOMP_CTX c) {
    {   /* 004ef1b4 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef1b9u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4ef1b4u; recomp_jump(c, 0x4ef1b9u); return;
}
__attribute__((noinline)) void fn_004ef1b9(X86 *RECOMP_CTX c) {
    {   /* 004ef1b9 ADD ESP,0x14 */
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
    {   /* 004ef1bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef1beu; recomp_jump(c, 0x4ef1c7u); return; }  /* 004ef1be JE 0x4ef1c7 */
    c->eip = 0x4ef1beu; recomp_jump(c, 0x4ef1c0u); return;
}
__attribute__((noinline)) void fn_004ef1c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004ef1c0 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004ef1c3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef1c5u; recomp_jump(c, 0x4ef1ccu); return; }  /* 004ef1c5 JNE 0x4ef1cc */
    c->eip = 0x4ef1c5u; recomp_jump(c, 0x4ef1c7u); return;
}
__attribute__((noinline)) void fn_004ef1c7(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004ef1c7 MOV EAX,0x9eb416 */
    c->eip = 0x4ef1c7u; recomp_jump(c, 0x4ef1ccu); return;
}
__attribute__((noinline)) void fn_004ef1cc(X86 *RECOMP_CTX c) {
    {   /* 004ef1cc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef1cd PUSH 0xa05700 */
        uint32_t v_ = 0xa05700u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef1d2 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef1d7u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ef1d2u; recomp_jump(c, 0x4ef1d7u); return;
}
__attribute__((noinline)) void fn_004ef1d7(X86 *RECOMP_CTX c) {
    {   /* 004ef1d7 ADD ESP,0x8 */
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
    {   /* 004ef1da POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef1db MOV AL,0x1 */
    {   /* 004ef1dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef1de RET */
}
__attribute__((noinline)) void fn_004ef1df(X86 *RECOMP_CTX c) {
    {   /* 004ef1df CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef1e4u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4ef1dfu; recomp_jump(c, 0x4ef1e4u); return;
}
__attribute__((noinline)) void fn_004ef1e4(X86 *RECOMP_CTX c) {
    {   /* 004ef1e4 ADD ESP,0x14 */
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
    {   /* 004ef1e7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef1e9u; recomp_jump(c, 0x4ef1f2u); return; }  /* 004ef1e9 JE 0x4ef1f2 */
    c->eip = 0x4ef1e9u; recomp_jump(c, 0x4ef1ebu); return;
}
__attribute__((noinline)) void fn_004ef1eb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004ef1eb MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004ef1ee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef1f0u; recomp_jump(c, 0x4ef1f7u); return; }  /* 004ef1f0 JNE 0x4ef1f7 */
    c->eip = 0x4ef1f0u; recomp_jump(c, 0x4ef1f2u); return;
}
__attribute__((noinline)) void fn_004ef1f2(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004ef1f2 MOV EAX,0x9eb416 */
    c->eip = 0x4ef1f2u; recomp_jump(c, 0x4ef1f7u); return;
}
__attribute__((noinline)) void fn_004ef1f7(X86 *RECOMP_CTX c) {
    {   /* 004ef1f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef1f8 PUSH 0xa056e8 */
        uint32_t v_ = 0xa056e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef1fd CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef202u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ef1fdu; recomp_jump(c, 0x4ef202u); return;
}
__attribute__((noinline)) void fn_004ef202(X86 *RECOMP_CTX c) {
    {   /* 004ef202 ADD ESP,0x8 */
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
    c->eip = 0x4ef202u; recomp_jump(c, 0x4ef205u); return;
}
__attribute__((noinline)) void fn_004ef205(X86 *RECOMP_CTX c) {
    {   /* 004ef205 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef206 MOV AL,0x1 */
    {   /* 004ef208 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef209 RET */
}
__attribute__((noinline)) void fn_004ef210(X86 *RECOMP_CTX c) {
    {   /* 004ef210 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004ef211 MOV EBP,ESP */
    {   /* 004ef213 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef216 SUB ESP,0x10 */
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
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 004ef219 MOV EAX,dword ptr [EBP + 0x8] */
    fpush(c, (double)rdf32(c->r[0]));  /* 004ef21c FLD float ptr [EAX] */
    {   /* 004ef21e MOVAPS XMM0,xmmword ptr [0xb48740] */
        uint32_t s0_ = rd32(0xb48740u + 0u);
        uint32_t s1_ = rd32(0xb48740u + 4u);
        uint32_t s2_ = rd32(0xb48740u + 8u);
        uint32_t s3_ = rd32(0xb48740u + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 004ef225 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004ef22b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[0] + 0x4u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f4c34u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 004ef237 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 004ef23b FLD float ptr [EAX + 0x8] */
    {   /* 004ef23e MOVAPS xmmword ptr [ECX + 0x60],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[1] + 0x60u) + 0u, s0_);
        wr32((c->r[1] + 0x60u) + 4u, s1_);
        wr32((c->r[1] + 0x60u) + 8u, s2_);
        wr32((c->r[1] + 0x60u) + 12u, s3_);
    }
    {   /* 004ef242 FMUL float ptr [0x9f4c34] */
        double v_ = (double)rdf32(0x9f4c34u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004ef248 FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004ef24c MOVAPS XMM0,xmmword ptr [ESP] */
        uint32_t s0_ = rd32(c->r[4] + 0u);
        uint32_t s1_ = rd32(c->r[4] + 4u);
        uint32_t s2_ = rd32(c->r[4] + 8u);
        uint32_t s3_ = rd32(c->r[4] + 12u);
        c->xmm[0][0] = s0_;
        c->xmm[0][1] = s1_;
        c->xmm[0][2] = s2_;
        c->xmm[0][3] = s3_;
    }
    {   /* 004ef250 MOVAPS xmmword ptr [ECX + 0x10],XMM0 */
        uint32_t s0_ = c->xmm[0][0];
        uint32_t s1_ = c->xmm[0][1];
        uint32_t s2_ = c->xmm[0][2];
        uint32_t s3_ = c->xmm[0][3];
        wr32((c->r[1] + 0x10u) + 0u, s0_);
        wr32((c->r[1] + 0x10u) + 4u, s1_);
        wr32((c->r[1] + 0x10u) + 8u, s2_);
        wr32((c->r[1] + 0x10u) + 12u, s3_);
    }
    c->r[4] = c->r[5];  /* 004ef254 MOV ESP,EBP */
    {   /* 004ef256 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ef257 RET 0x4 */
}
__attribute__((noinline)) void fn_004ef260(X86 *RECOMP_CTX c) {
    {   /* 004ef260 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004ef261 MOV EBP,ESP */
    {   /* 004ef263 AND ESP,0xfffffff0 */
        uint32_t r_ = (c->r[4] & 0xfffffff0u) & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef266 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef268 PUSH 0x97bdf8 */
        uint32_t v_ = 0x97bdf8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004ef26d MOV EAX,dword ptr FS:[0x0] */
    {   /* 004ef273 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004ef274 MOV dword ptr FS:[0x0],ESP */
    {   /* 004ef27b SUB ESP,0x118 */
        uint32_t a_ = c->r[4], b_ = 0x118u;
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
    fpush(c, rdf64(0x9fb158u));  /* 004ef281 FLD double ptr [0x9fb158] */
    {   /* 004ef287 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[5] + 0x14u));  /* 004ef288 MOV EBX,dword ptr [EBP + 0x14] */
    {   /* 004ef28b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef28c FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    {   /* 004ef28e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 004ef28f MOV EDI,dword ptr [EBP + 0x8] */
    {   /* 004ef292 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef294u; recomp_jump(c, 0x4ef508u); return; }  /* 004ef294 JE 0x4ef508 */
    c->eip = 0x4ef294u; recomp_jump(c, 0x4ef29au); return;
}
__attribute__((noinline)) void fn_004ef29a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004ef29a MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004ef29c MOV ECX,EDI */
    {   /* 004ef29e CALL dword ptr [EAX + 0x190] */
        uint32_t t_ = rd32((c->r[0] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ef2a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ef29eu; recomp_jump(c, 0x4ef2a4u); return;
}
__attribute__((noinline)) void fn_004ef2a4(X86 *RECOMP_CTX c) {
    {   /* 004ef2a4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef2a6u; recomp_jump(c, 0x4ef508u); return; }  /* 004ef2a6 JE 0x4ef508 */
    c->eip = 0x4ef2a6u; recomp_jump(c, 0x4ef2acu); return;
}
__attribute__((noinline)) void fn_004ef2ac(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0xcu));  /* 004ef2ac MOV ESI,dword ptr [EBP + 0xc] */
    {   /* 004ef2af TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef2b1u; recomp_jump(c, 0x4ef508u); return; }  /* 004ef2b1 JE 0x4ef508 */
    c->eip = 0x4ef2b1u; recomp_jump(c, 0x4ef2b7u); return;
}
__attribute__((noinline)) void fn_004ef2b7(X86 *RECOMP_CTX c) {
    {   /* 004ef2b7 CMP EDI,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[7], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef2bdu; recomp_jump(c, 0x4ef4ceu); return; }  /* 004ef2bd JNE 0x4ef4ce */
    c->eip = 0x4ef2bdu; recomp_jump(c, 0x4ef2c3u); return;
}
__attribute__((noinline)) void fn_004ef2c3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ef2c3 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ef2c5 MOV ECX,ESI */
    {   /* 004ef2c7 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ef2cdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ef2c7u; recomp_jump(c, 0x4ef2cdu); return;
}
__attribute__((noinline)) void fn_004ef2cd(X86 *RECOMP_CTX c) {
    {   /* 004ef2cd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef2cfu; recomp_jump(c, 0x4ef48du); return; }  /* 004ef2cf JE 0x4ef48d */
    c->eip = 0x4ef2cfu; recomp_jump(c, 0x4ef2d5u); return;
}
__attribute__((noinline)) void fn_004ef2d5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xad52dcu);  /* 004ef2d5 MOV EDI,dword ptr [0xad52dc] */
    c->r[1] = c->r[7];  /* 004ef2db MOV ECX,EDI */
    {   /* 004ef2dd CALL 0x5581e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef2e2u);
        recomp_call(c, 0x5581e0u);
    }
    c->eip = 0x4ef2ddu; recomp_jump(c, 0x4ef2e2u); return;
}
__attribute__((noinline)) void fn_004ef2e2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x280u));  /* 004ef2e2 MOV EDI,dword ptr [EDI + 0x280] */
    c->r[3] = c->r[0];  /* 004ef2e8 MOV EBX,EAX */
    c->r[0] = rd32(c->r[6]);  /* 004ef2ea MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ef2ec MOV ECX,ESI */
    {   /* 004ef2ee CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ef2f4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ef2eeu; recomp_jump(c, 0x4ef2f4u); return;
}
__attribute__((noinline)) void fn_004ef2f4(X86 *RECOMP_CTX c) {
    {   /* 004ef2f4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef2f5 PUSH 0xb48418 */
        uint32_t v_ = 0xb48418u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef2fa CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef2ffu);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x4ef2fau; recomp_jump(c, 0x4ef2ffu); return;
}
__attribute__((noinline)) void fn_004ef2ff(X86 *RECOMP_CTX c) {
    {   /* 004ef2ff PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef300 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef301 CALL 0x478250 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef306u);
        recomp_call(c, 0x478250u);
    }
    c->eip = 0x4ef301u; recomp_jump(c, 0x4ef306u); return;
}
__attribute__((noinline)) void fn_004ef306(X86 *RECOMP_CTX c) {
    {   /* 004ef306 ADD ESP,0x10 */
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
    {   /* 004ef309 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef30bu; recomp_jump(c, 0x4ef48au); return; }  /* 004ef30b JE 0x4ef48a */
    c->eip = 0x4ef30bu; recomp_jump(c, 0x4ef311u); return;
}
__attribute__((noinline)) void fn_004ef311(X86 *RECOMP_CTX c) {
    {   /* 004ef311 ADD EBX,0x13c */
        uint32_t a_ = c->r[3], b_ = 0x13cu;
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
    c->r[1] = rd32(c->r[3]);  /* 004ef317 MOV ECX,dword ptr [EBX] */
    c->r[2] = rd32((c->r[3] + 0x4u));  /* 004ef319 MOV EDX,dword ptr [EBX + 0x4] */
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 004ef31c MOV EAX,dword ptr [EBX + 0x8] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 004ef31f MOV dword ptr [ESP + 0x1c],ECX */
    c->r[1] = (c->r[4] + 0x50u);  /* 004ef323 LEA ECX,dword ptr [ESP + 0x50] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 004ef327 MOV dword ptr [ESP + 0x20],EDX */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[0]));  /* 004ef32b MOV dword ptr [ESP + 0x24],EAX */
    {   /* 004ef32f CALL 0x4ea280 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef334u);
        recomp_call(c, 0x4ea280u);
    }
    c->eip = 0x4ef32fu; recomp_jump(c, 0x4ef334u); return;
}
__attribute__((noinline)) void fn_004ef334(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ef334 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ef336 MOV ECX,ESI */
    {   /* 004ef338 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef33a XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef33c CALL dword ptr [EDX + 0x188] */
        uint32_t t_ = rd32((c->r[2] + 0x188u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ef342u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ef33cu; recomp_jump(c, 0x4ef342u); return;
}
__attribute__((noinline)) void fn_004ef342(X86 *RECOMP_CTX c) {
    {   /* 004ef342 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef344u; recomp_jump(c, 0x4ef348u); return; }  /* 004ef344 JE 0x4ef348 */
    c->eip = 0x4ef344u; recomp_jump(c, 0x4ef346u); return;
}
__attribute__((noinline)) void fn_004ef346(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[6];  /* 004ef346 MOV EDI,ESI */
    c->eip = 0x4ef346u; recomp_jump(c, 0x4ef348u); return;
}
__attribute__((noinline)) void fn_004ef348(X86 *RECOMP_CTX c) {
    {   /* 004ef348 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef349 PUSH 0x1a */
        uint32_t v_ = 0x1au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xd8u);  /* 004ef34b LEA ECX,dword ptr [ESP + 0xd8] */
    {   /* 004ef352 CALL 0x52a910 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef357u);
        recomp_call(c, 0x52a910u);
    }
    c->eip = 0x4ef352u; recomp_jump(c, 0x4ef357u); return;
}
__attribute__((noinline)) void fn_004ef357(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ef357 MOV EDX,dword ptr [ESI] */
    c->r[0] = (c->r[4] + 0xd0u);  /* 004ef359 LEA EAX,dword ptr [ESP + 0xd0] */
    c->r[1] = c->r[6];  /* 004ef360 MOV ECX,ESI */
    wr32((c->r[4] + 0x12cu), (uint32_t)(c->r[3]));  /* 004ef362 MOV dword ptr [ESP + 0x12c],EBX */
    wr32((c->r[4] + 0xc4u), (uint32_t)(c->r[0]));  /* 004ef369 MOV dword ptr [ESP + 0xc4],EAX */
    wr32((c->r[4] + 0xc8u), (uint32_t)(c->r[3]));  /* 004ef370 MOV dword ptr [ESP + 0xc8],EBX */
    {   /* 004ef377 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ef37du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ef377u; recomp_jump(c, 0x4ef37du); return;
}
__attribute__((noinline)) void fn_004ef37d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 004ef37d MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 004ef37f MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 004ef382 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[1]));  /* 004ef385 MOV dword ptr [ESP + 0x28],ECX */
    c->r[1] = (c->r[4] + 0x1cu);  /* 004ef389 LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 004ef38d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 004ef38e LEA ECX,dword ptr [ESP + 0x54] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 004ef392 MOV dword ptr [ESP + 0x30],EDX */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 004ef396 MOV dword ptr [ESP + 0x34],EAX */
    {   /* 004ef39a CALL 0x4ee410 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef39fu);
        recomp_call(c, 0x4ee410u);
    }
    c->eip = 0x4ef39au; recomp_jump(c, 0x4ef39fu); return;
}
__attribute__((noinline)) void fn_004ef39f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004ef39f MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = (c->r[4] + 0x34u);  /* 004ef3a5 LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 004ef3a9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef3aa CALL 0x646350 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef3afu);
        recomp_call(c, 0x646350u);
    }
    c->eip = 0x4ef3aau; recomp_jump(c, 0x4ef3afu); return;
}
__attribute__((noinline)) void fn_004ef3af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 004ef3af MOV EAX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32(c->r[6]);  /* 004ef3b3 MOV EDX,dword ptr [ESI] */
    {   /* 004ef3b5 AND EAX,0xffff001a */
        uint32_t r_ = (c->r[0] & 0xffff001au) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef3ba OR EAX,0x1a */
        uint32_t r_ = (c->r[0] | 0x1au) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[0]));  /* 004ef3bd MOV dword ptr [ESP + 0x74],EAX */
    c->r[0] = (c->r[4] + 0x38u);  /* 004ef3c1 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 004ef3c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ef3c6 MOV ECX,ESI */
    {   /* 004ef3c8 CALL dword ptr [EDX + 0x15c] */
        uint32_t t_ = rd32((c->r[2] + 0x15cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4ef3ceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ef3c8u; recomp_jump(c, 0x4ef3ceu); return;
}
__attribute__((noinline)) void fn_004ef3ce(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004ef3ce MOV EDX,dword ptr [ESI] */
    c->r[7] = c->r[0];  /* 004ef3d0 MOV EDI,EAX */
    c->r[0] = (c->r[4] + 0x44u);  /* 004ef3d2 LEA EAX,dword ptr [ESP + 0x44] */
    {   /* 004ef3d6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ef3d7 MOV ECX,ESI */
    {   /* 004ef3d9 CALL dword ptr [EDX + 0x158] */
        uint32_t t_ = rd32((c->r[2] + 0x158u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ef3dfu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ef3d9u; recomp_jump(c, 0x4ef3dfu); return;
}
__attribute__((noinline)) void fn_004ef3df(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x8u)));  /* 004ef3df FLD float ptr [EDI + 0x8] */
    {   /* 004ef3e2 FSUB float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 004ef3e5 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    fpush(c, (double)rdf32(0x9edbf8u));  /* 004ef3e7 FLD float ptr [0x9edbf8] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 004ef3ed FMUL ST1 */
    {   /* 004ef3ef FADD float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 004ef3f3 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0x9eb534u));  /* 004ef3f7 FLD float ptr [0x9eb534] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 004ef3fd FMUL ST1 */
    {   /* 004ef3ff FADD float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 004ef403 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004ef407 FMUL float ptr [0x9f833c] */
        double v_ = (double)rdf32(0x9f833cu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 004ef40d FADD float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 004ef411 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x4ef411u; recomp_jump(c, 0x4ef415u); return;
}
__attribute__((noinline)) void fn_004ef415(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + c->r[7] * 4u + 0x1cu)));  /* 004ef415 FLD float ptr [ESP + EDI*0x4 + 0x1c] */
    c->r[1] = (c->r[4] + 0x28u);  /* 004ef419 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 004ef41d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef41e FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x54u);  /* 004ef422 LEA ECX,dword ptr [ESP + 0x54] */
    {   /* 004ef426 CALL 0x4ef210 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef42bu);
        recomp_call(c, 0x4ef210u);
    }
    c->eip = 0x4ef426u; recomp_jump(c, 0x4ef42bu); return;
}
__attribute__((noinline)) void fn_004ef42b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51b0u);  /* 004ef42b MOV ECX,dword ptr [0xad51b0] */
    c->r[2] = (c->r[4] + 0x50u);  /* 004ef431 LEA EDX,dword ptr [ESP + 0x50] */
    {   /* 004ef435 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef436 CALL 0x441970 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef43bu);
        recomp_call(c, 0x441970u);
    }
    c->eip = 0x4ef436u; recomp_jump(c, 0x4ef43bu); return;
}
__attribute__((noinline)) void fn_004ef43b(X86 *RECOMP_CTX c) {
    {   /* 004ef43b CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4ef43du; recomp_jump(c, 0x4ef4c1u); return; }  /* 004ef43d JE 0x4ef4c1 */
    c->eip = 0x4ef43du; recomp_jump(c, 0x4ef443u); return;
}
__attribute__((noinline)) void fn_004ef443(X86 *RECOMP_CTX c) {
    {   /* 004ef443 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef444 CALL 0x4d1b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef449u);
        recomp_call(c, 0x4d1b60u);
    }
    c->eip = 0x4ef444u; recomp_jump(c, 0x4ef449u); return;
}
__attribute__((noinline)) void fn_004ef449(X86 *RECOMP_CTX c) {
    {   /* 004ef449 ADD ESP,0x4 */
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
    {   /* 004ef44c CMP EAX,ESI */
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
    if (c->eflags_zf) { c->eip = 0x4ef44eu; recomp_jump(c, 0x4ef4c1u); return; }  /* 004ef44e JE 0x4ef4c1 */
    c->eip = 0x4ef44eu; recomp_jump(c, 0x4ef450u); return;
}
__attribute__((noinline)) void fn_004ef450(X86 *RECOMP_CTX c) {
    {   /* 004ef450 INC EDI */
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
    {   /* 004ef451 CMP EDI,0x3 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4ef454u; recomp_jump(c, 0x4ef415u); return; }  /* 004ef454 JL 0x4ef415 */
    c->eip = 0x4ef454u; recomp_jump(c, 0x4ef456u); return;
}
__attribute__((noinline)) void fn_004ef456(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 004ef456 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 004ef459 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef45a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef45b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef45d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef45e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef45f CALL 0x5dfa00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef464u);
        recomp_call(c, 0x5dfa00u);
    }
    c->eip = 0x4ef45fu; recomp_jump(c, 0x4ef464u); return;
}
__attribute__((noinline)) void fn_004ef464(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x14u));  /* 004ef464 MOV EDX,dword ptr [EBP + 0x14] */
    c->r[1] = (uint32_t)((uint8_t)c->r[0]);  /* 004ef467 MOVZX ECX,AL */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 004ef46a MOV dword ptr [ESP + 0x18],ECX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 004ef46e FILD dword ptr [ESP + 0x18] */
    {   /* 004ef472 FSTP double ptr [EDX] */
        wrf64(c->r[2], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ef472u; recomp_jump(c, 0x4ef474u); return;
}
__attribute__((noinline)) void fn_004ef474(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x12cu), (uint32_t)(0xffffffffu));  /* 004ef474 MOV dword ptr [ESP + 0x12c],0xffffffff */
    wr32((c->r[4] + 0xd0u), (uint32_t)(0xa04624u));  /* 004ef47f MOV dword ptr [ESP + 0xd0],0xa04624 */
    c->eip = 0x4ef47fu; recomp_jump(c, 0x4ef48au); return;
}
__attribute__((noinline)) void fn_004ef48a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 004ef48a MOV EDI,dword ptr [EBP + 0x8] */
    c->eip = 0x4ef48au; recomp_jump(c, 0x4ef48du); return;
}
__attribute__((noinline)) void fn_004ef48d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 004ef48d MOV AL,byte ptr [0xadb894] */
    {   /* 004ef492 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef494u; recomp_jump(c, 0x4ef508u); return; }  /* 004ef494 JE 0x4ef508 */
    c->eip = 0x4ef494u; recomp_jump(c, 0x4ef496u); return;
}
__attribute__((noinline)) void fn_004ef496(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 004ef496 MOV ECX,dword ptr [EBP + 0x14] */
    fpush(c, rdf64(0x9fb158u));  /* 004ef499 FLD double ptr [0x9fb158] */
    fpush(c, rdf64(c->r[1]));  /* 004ef49f FLD double ptr [ECX] */
    c->r[1] = c->r[6];  /* 004ef4a1 MOV ECX,ESI */
    {   /* 004ef4a3 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ef4a5 FNSTSW AX */
    {   /* 004ef4a7 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4ef4aau; recomp_jump(c, 0x4ef4edu); return; }  /* 004ef4aa JNP 0x4ef4ed */
    c->eip = 0x4ef4aau; recomp_jump(c, 0x4ef4acu); return;
}
__attribute__((noinline)) void fn_004ef4ac(X86 *RECOMP_CTX c) {
    {   /* 004ef4ac CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef4b1u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x4ef4acu; recomp_jump(c, 0x4ef4b1u); return;
}
__attribute__((noinline)) void fn_004ef4b1(X86 *RECOMP_CTX c) {
    {   /* 004ef4b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ef4b2 MOV ECX,EDI */
    {   /* 004ef4b4 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef4b9u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x4ef4b4u; recomp_jump(c, 0x4ef4b9u); return;
}
__attribute__((noinline)) void fn_004ef4b9(X86 *RECOMP_CTX c) {
    {   /* 004ef4b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef4ba PUSH 0xa05728 */
        uint32_t v_ = 0xa05728u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4ef4bfu; recomp_jump(c, 0x4ef500u); return;  /* 004ef4bf JMP 0x4ef500 */
}
__attribute__((noinline)) void fn_004ef4c1(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9ebfb8u));  /* 004ef4c1 FLD double ptr [0x9ebfb8] */
    c->r[0] = rd32((c->r[5] + 0x14u));  /* 004ef4c7 MOV EAX,dword ptr [EBP + 0x14] */
    {   /* 004ef4ca FSTP double ptr [EAX] */
        wrf64(c->r[0], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ef4ccu; recomp_jump(c, 0x4ef474u); return;  /* 004ef4cc JMP 0x4ef474 */
}
__attribute__((noinline)) void fn_004ef4ce(X86 *RECOMP_CTX c) {
    {   /* 004ef4ce PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef4d0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef4d2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef4d4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef4d5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ef4d7 MOV ECX,EDI */
    {   /* 004ef4d9 CALL 0x5dfa00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef4deu);
        recomp_call(c, 0x5dfa00u);
    }
    c->eip = 0x4ef4d9u; recomp_jump(c, 0x4ef4deu); return;
}
__attribute__((noinline)) void fn_004ef4de(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint8_t)c->r[0]);  /* 004ef4de MOVZX EAX,AL */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004ef4e1 MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 004ef4e5 FILD dword ptr [ESP + 0x18] */
    {   /* 004ef4e9 FSTP double ptr [EBX] */
        wrf64(c->r[3], ST(c, 0));
        fdrop(c);
    }
    c->eip = 0x4ef4ebu; recomp_jump(c, 0x4ef48du); return;  /* 004ef4eb JMP 0x4ef48d */
}
__attribute__((noinline)) void fn_004ef4ed(X86 *RECOMP_CTX c) {
    {   /* 004ef4ed CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef4f2u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x4ef4edu; recomp_jump(c, 0x4ef4f2u); return;
}
__attribute__((noinline)) void fn_004ef4f2(X86 *RECOMP_CTX c) {
    {   /* 004ef4f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ef4f3 MOV ECX,EDI */
    {   /* 004ef4f5 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef4fau);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x4ef4f5u; recomp_jump(c, 0x4ef4fau); return;
}
__attribute__((noinline)) void fn_004ef4fa(X86 *RECOMP_CTX c) {
    {   /* 004ef4fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef4fb PUSH 0xa05718 */
        uint32_t v_ = 0xa05718u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4ef4fbu; recomp_jump(c, 0x4ef500u); return;
}
__attribute__((noinline)) void fn_004ef500(X86 *RECOMP_CTX c) {
    {   /* 004ef500 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef505u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x4ef500u; recomp_jump(c, 0x4ef505u); return;
}
__attribute__((noinline)) void fn_004ef505(X86 *RECOMP_CTX c) {
    {   /* 004ef505 ADD ESP,0xc */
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
    c->eip = 0x4ef505u; recomp_jump(c, 0x4ef508u); return;
}
__attribute__((noinline)) void fn_004ef508(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x124u));  /* 004ef508 MOV ECX,dword ptr [ESP + 0x124] */
    {   /* 004ef50f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ef510 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef511 MOV AL,0x1 */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004ef513 MOV dword ptr FS:[0x0],ECX */
    {   /* 004ef51a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 004ef51b MOV ESP,EBP */
    {   /* 004ef51d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef51e RET */
}
__attribute__((noinline)) void fn_004ef520(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 004ef520 MOV dword ptr [ESP + 0xc],0x0 */
    c->r[1] = rd32(0xad51d4u);  /* 004ef528 MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[1]));  /* 004ef52e MOV dword ptr [ESP + 0x8],ECX */
    c->eip = 0x4ef532u; recomp_jump(c, 0x4ee510u); return;  /* 004ef532 JMP 0x4ee510 */
}
__attribute__((noinline)) void fn_004ef540(X86 *RECOMP_CTX c) {
    {   /* 004ef540 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004ef541 MOV ESI,ECX */
    {   /* 004ef543 CALL 0x465060 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef548u);
        recomp_call(c, 0x465060u);
    }
    c->eip = 0x4ef543u; recomp_jump(c, 0x4ef548u); return;
}
__attribute__((noinline)) void fn_004ef548(X86 *RECOMP_CTX c) {
    {   /* 004ef548 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x20u);  /* 004ef54a LEA EAX,dword ptr [ESI + 0x20] */
    {   /* 004ef54d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef54e PUSH 0x4d414e46 */
        uint32_t v_ = 0x4d414e46u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef553 CALL 0x465bc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef558u);
        recomp_call(c, 0x465bc0u);
    }
    c->eip = 0x4ef553u; recomp_jump(c, 0x4ef558u); return;
}
__attribute__((noinline)) void fn_004ef558(X86 *RECOMP_CTX c) {
    {   /* 004ef558 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x24u);  /* 004ef55a LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 004ef55d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef55e PUSH 0x56544c46 */
        uint32_t v_ = 0x56544c46u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef563 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef568u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4ef563u; recomp_jump(c, 0x4ef568u); return;
}
__attribute__((noinline)) void fn_004ef568(X86 *RECOMP_CTX c) {
    {   /* 004ef568 ADD ESP,0x18 */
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
    c->r[1] = c->r[6];  /* 004ef56b MOV ECX,ESI */
    {   /* 004ef56d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4ef56eu; recomp_jump(c, 0x4650c0u); return;  /* 004ef56e JMP 0x4650c0 */
}
__attribute__((noinline)) void fn_004ef580(X86 *RECOMP_CTX c) {
    {   /* 004ef580 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004ef581 MOV EBP,ESP */
    {   /* 004ef583 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef584 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 004ef585 MOV ESI,dword ptr [EBP + 0x8] */
    c->r[3] = c->r[1];  /* 004ef588 MOV EBX,ECX */
    {   /* 004ef58a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ef58b MOV ECX,ESI */
    {   /* 004ef58d CALL 0x44be10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef592u);
        recomp_call(c, 0x44be10u);
    }
    c->eip = 0x4ef58du; recomp_jump(c, 0x4ef592u); return;
}
__attribute__((noinline)) void fn_004ef592(X86 *RECOMP_CTX c) {
    {   /* 004ef592 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x4ef595u; recomp_jump(c, 0x4ef5a3u); return; }  /* 004ef595 JE 0x4ef5a3 */
    c->eip = 0x4ef595u; recomp_jump(c, 0x4ef597u); return;
}
__attribute__((noinline)) void fn_004ef597(X86 *RECOMP_CTX c) {
    {   /* 004ef597 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = (c->r[5] + 0xfffffff4u);  /* 004ef599 LEA ESP,dword ptr [EBP + -0xc] */
    {   /* 004ef59c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ef59d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004ef59e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004ef59f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ef5a0 RET 0x4 */
}
__attribute__((noinline)) void fn_004ef5a3(X86 *RECOMP_CTX c) {
    {   /* 004ef5a3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ef5a4 MOV ECX,ESI */
    {   /* 004ef5a6 CALL 0x44be60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef5abu);
        recomp_call(c, 0x44be60u);
    }
    c->eip = 0x4ef5a6u; recomp_jump(c, 0x4ef5abu); return;
}
__attribute__((noinline)) void fn_004ef5ab(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ef5ab MOV ECX,ESI */
    {   /* 004ef5ad CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef5b2u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x4ef5adu; recomp_jump(c, 0x4ef5b2u); return;
}
__attribute__((noinline)) void fn_004ef5b2(X86 *RECOMP_CTX c) {
    {   /* 004ef5b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef5b4u; recomp_jump(c, 0x4ef628u); return; }  /* 004ef5b4 JE 0x4ef628 */
    c->eip = 0x4ef5b4u; recomp_jump(c, 0x4ef5b6u); return;
}
__attribute__((noinline)) void fn_004ef5b6(X86 *RECOMP_CTX c) {
    {   /* 004ef5b6 CMP EAX,0x44494445 */
        uint32_t a_ = c->r[0], b_ = 0x44494445u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef5bbu; recomp_jump(c, 0x4ef5e7u); return; }  /* 004ef5bb JE 0x4ef5e7 */
    c->eip = 0x4ef5bbu; recomp_jump(c, 0x4ef5bdu); return;
}
__attribute__((noinline)) void fn_004ef5bd(X86 *RECOMP_CTX c) {
    {   /* 004ef5bd CMP EAX,0x4d414e46 */
        uint32_t a_ = c->r[0], b_ = 0x4d414e46u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef5c2u; recomp_jump(c, 0x4ef5d8u); return; }  /* 004ef5c2 JE 0x4ef5d8 */
    c->eip = 0x4ef5c2u; recomp_jump(c, 0x4ef5c4u); return;
}
__attribute__((noinline)) void fn_004ef5c4(X86 *RECOMP_CTX c) {
    {   /* 004ef5c4 CMP EAX,0x56544c46 */
        uint32_t a_ = c->r[0], b_ = 0x56544c46u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef5c9u; recomp_jump(c, 0x4ef612u); return; }  /* 004ef5c9 JNE 0x4ef612 */
    c->eip = 0x4ef5c9u; recomp_jump(c, 0x4ef5cbu); return;
}
__attribute__((noinline)) void fn_004ef5cb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + 0x24u);  /* 004ef5cb LEA EAX,dword ptr [EBX + 0x24] */
    {   /* 004ef5ce PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ef5cf MOV ECX,ESI */
    {   /* 004ef5d1 CALL 0x44bcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef5d6u);
        recomp_call(c, 0x44bcf0u);
    }
    c->eip = 0x4ef5d1u; recomp_jump(c, 0x4ef5d6u); return;
}
__attribute__((noinline)) void fn_004ef5d6(X86 *RECOMP_CTX c) {
    c->eip = 0x4ef5d6u; recomp_jump(c, 0x4ef612u); return;  /* 004ef5d6 JMP 0x4ef612 */
}
__attribute__((noinline)) void fn_004ef5d8(X86 *RECOMP_CTX c) {
    {   /* 004ef5d8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x20u);  /* 004ef5da LEA ECX,dword ptr [EBX + 0x20] */
    {   /* 004ef5dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ef5de MOV ECX,ESI */
    {   /* 004ef5e0 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef5e5u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4ef5e0u; recomp_jump(c, 0x4ef5e5u); return;
}
__attribute__((noinline)) void fn_004ef5e5(X86 *RECOMP_CTX c) {
    c->eip = 0x4ef5e5u; recomp_jump(c, 0x4ef612u); return;  /* 004ef5e5 JMP 0x4ef612 */
}
__attribute__((noinline)) void fn_004ef5e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x254u));  /* 004ef5e7 MOV EAX,dword ptr [ESI + 0x254] */
    {   /* 004ef5ed ADD EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    {   /* 004ef5f0 AND EAX,0xfffffffc */
        uint32_t r_ = (c->r[0] & 0xfffffffcu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef5f3 CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef5f8u);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x4ef5f3u; recomp_jump(c, 0x4ef5f8u); return;
}
__attribute__((noinline)) void fn_004ef5f8(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[4];  /* 004ef5f8 MOV EDI,ESP */
    {   /* 004ef5fa PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef5ff PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ef600 MOV ECX,ESI */
    {   /* 004ef602 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef607u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4ef602u; recomp_jump(c, 0x4ef607u); return;
}
__attribute__((noinline)) void fn_004ef607(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 004ef607 MOV EDX,dword ptr [EBX] */
    {   /* 004ef609 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004ef60a MOV ECX,EBX */
    {   /* 004ef60c CALL dword ptr [EDX + 0xd8] */
        uint32_t t_ = rd32((c->r[2] + 0xd8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ef612u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ef60cu; recomp_jump(c, 0x4ef612u); return;
}
__attribute__((noinline)) void fn_004ef612(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ef612 MOV ECX,ESI */
    {   /* 004ef614 CALL 0x44abf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef619u);
        recomp_call(c, 0x44abf0u);
    }
    c->eip = 0x4ef614u; recomp_jump(c, 0x4ef619u); return;
}
__attribute__((noinline)) void fn_004ef619(X86 *RECOMP_CTX c) {
    {   /* 004ef619 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef61bu; recomp_jump(c, 0x4ef628u); return; }  /* 004ef61b JE 0x4ef628 */
    c->eip = 0x4ef61bu; recomp_jump(c, 0x4ef61du); return;
}
__attribute__((noinline)) void fn_004ef61d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ef61d MOV ECX,ESI */
    {   /* 004ef61f CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef624u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x4ef61fu; recomp_jump(c, 0x4ef624u); return;
}
__attribute__((noinline)) void fn_004ef624(X86 *RECOMP_CTX c) {
    {   /* 004ef624 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef626u; recomp_jump(c, 0x4ef5b6u); return; }  /* 004ef626 JNE 0x4ef5b6 */
    c->eip = 0x4ef626u; recomp_jump(c, 0x4ef628u); return;
}
__attribute__((noinline)) void fn_004ef628(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef628 MOV AL,0x1 */
    c->r[4] = (c->r[5] + 0xfffffff4u);  /* 004ef62a LEA ESP,dword ptr [EBP + -0xc] */
    {   /* 004ef62d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ef62e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004ef62f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004ef630 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ef631 RET 0x4 */
}
__attribute__((noinline)) void fn_004ef640(X86 *RECOMP_CTX c) {
    {   /* 004ef640 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 004ef641 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 004ef645 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef646 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef647 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef649 PUSH 0xab03b0 */
        uint32_t v_ = 0xab03b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef64e PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef653 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef655 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004ef656 MOV EDI,ECX */
    {   /* 004ef658 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef65du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4ef658u; recomp_jump(c, 0x4ef65du); return;
}
__attribute__((noinline)) void fn_004ef65d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004ef65d MOV ESI,EAX */
    {   /* 004ef65f ADD ESP,0x14 */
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
    {   /* 004ef662 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef664u; recomp_jump(c, 0x4ef67au); return; }  /* 004ef664 JE 0x4ef67a */
    c->eip = 0x4ef664u; recomp_jump(c, 0x4ef666u); return;
}
__attribute__((noinline)) void fn_004ef666(X86 *RECOMP_CTX c) {
    {   /* 004ef666 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ef667 MOV ECX,EDI */
    {   /* 004ef669 CALL 0x464d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef66eu);
        recomp_call(c, 0x464d10u);
    }
    c->eip = 0x4ef669u; recomp_jump(c, 0x4ef66eu); return;
}
__attribute__((noinline)) void fn_004ef66e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x20u))) & 0xffu);  /* 004ef66e MOV AL,byte ptr [ESI + 0x20] */
    wr8((c->r[7] + 0x20u), (uint8_t)((uint8_t)c->r[0]));  /* 004ef671 MOV byte ptr [EDI + 0x20],AL */
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 004ef674 MOV ECX,dword ptr [ESI + 0x24] */
    wr32((c->r[7] + 0x24u), (uint32_t)(c->r[1]));  /* 004ef677 MOV dword ptr [EDI + 0x24],ECX */
    c->eip = 0x4ef677u; recomp_jump(c, 0x4ef67au); return;
}
__attribute__((noinline)) void fn_004ef67a(X86 *RECOMP_CTX c) {
    {   /* 004ef67a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ef67b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004ef67c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ef67d RET 0x4 */
}
__attribute__((noinline)) void fn_004ef680(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004ef680 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004ef684 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef685 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef686 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef688 PUSH 0xab03b0 */
        uint32_t v_ = 0xab03b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef68d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef692 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef694 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004ef695 MOV EDI,ECX */
    {   /* 004ef697 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef69cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4ef697u; recomp_jump(c, 0x4ef69cu); return;
}
__attribute__((noinline)) void fn_004ef69c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004ef69c MOV ESI,EAX */
    {   /* 004ef69e ADD ESP,0x14 */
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
    {   /* 004ef6a1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef6a3u; recomp_jump(c, 0x4ef6c8u); return; }  /* 004ef6a3 JE 0x4ef6c8 */
    c->eip = 0x4ef6a3u; recomp_jump(c, 0x4ef6a5u); return;
}
__attribute__((noinline)) void fn_004ef6a5(X86 *RECOMP_CTX c) {
    {   /* 004ef6a5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ef6a6 MOV ECX,EDI */
    {   /* 004ef6a8 CALL 0x464dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef6adu);
        recomp_call(c, 0x464dc0u);
    }
    c->eip = 0x4ef6a8u; recomp_jump(c, 0x4ef6adu); return;
}
__attribute__((noinline)) void fn_004ef6ad(X86 *RECOMP_CTX c) {
    {   /* 004ef6ad TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef6afu; recomp_jump(c, 0x4ef6c8u); return; }  /* 004ef6af JNE 0x4ef6c8 */
    c->eip = 0x4ef6afu; recomp_jump(c, 0x4ef6b1u); return;
}
__attribute__((noinline)) void fn_004ef6b1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x20u))) & 0xffu);  /* 004ef6b1 MOV CL,byte ptr [EDI + 0x20] */
    {   /* 004ef6b4 CMP CL,byte ptr [ESI + 0x20] */
        uint32_t a_ = (uint8_t)c->r[1], b_ = rd8((c->r[6] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef6b7u; recomp_jump(c, 0x4ef6c8u); return; }  /* 004ef6b7 JNE 0x4ef6c8 */
    c->eip = 0x4ef6b7u; recomp_jump(c, 0x4ef6b9u); return;
}
__attribute__((noinline)) void fn_004ef6b9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x24u)));  /* 004ef6b9 FLD float ptr [ESI + 0x24] */
    fpush(c, (double)rdf32((c->r[7] + 0x24u)));  /* 004ef6bc FLD float ptr [EDI + 0x24] */
    {   /* 004ef6bf FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004ef6c1 FNSTSW AX */
    {   /* 004ef6c3 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x4ef6c6u; recomp_jump(c, 0x4ef6cfu); return; }  /* 004ef6c6 JNP 0x4ef6cf */
    c->eip = 0x4ef6c6u; recomp_jump(c, 0x4ef6c8u); return;
}
__attribute__((noinline)) void fn_004ef6c8(X86 *RECOMP_CTX c) {
    {   /* 004ef6c8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef6c9 MOV AL,0x1 */
    {   /* 004ef6cb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ef6cc RET 0x4 */
}
__attribute__((noinline)) void fn_004ef6cf(X86 *RECOMP_CTX c) {
    {   /* 004ef6cf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ef6d0 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef6d2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ef6d3 RET 0x4 */
}
__attribute__((noinline)) void fn_004ef6e0(X86 *RECOMP_CTX c) {
    {   /* 004ef6e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004ef6e1 MOV ESI,ECX */
    {   /* 004ef6e3 CALL 0x466120 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef6e8u);
        recomp_call(c, 0x466120u);
    }
    c->eip = 0x4ef6e3u; recomp_jump(c, 0x4ef6e8u); return;
}
__attribute__((noinline)) void fn_004ef6e8(X86 *RECOMP_CTX c) {
    {   /* 004ef6e8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa0573cu));  /* 004ef6ea MOV dword ptr [ESI],0xa0573c */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 004ef6f0 MOV dword ptr [ESI + 0x18],EAX */
    wr16((c->r[6] + 0x1cu), (uint16_t)((uint16_t)c->r[0]));  /* 004ef6f3 MOV word ptr [ESI + 0x1c],AX */
    wr16((c->r[6] + 0x1eu), (uint16_t)((uint16_t)c->r[0]));  /* 004ef6f7 MOV word ptr [ESI + 0x1e],AX */
    wr32((c->r[6] + 0x24u), (uint32_t)(c->r[0]));  /* 004ef6fb MOV dword ptr [ESI + 0x24],EAX */
    wr8((c->r[6] + 0x20u), (uint8_t)(0x73u));  /* 004ef6fe MOV byte ptr [ESI + 0x20],0x73 */
    wr8((c->r[6] + 0x4u), (uint8_t)(0x4u));  /* 004ef702 MOV byte ptr [ESI + 0x4],0x4 */
    c->r[0] = c->r[6];  /* 004ef706 MOV EAX,ESI */
    {   /* 004ef708 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef709 RET */
}
__attribute__((noinline)) void fn_004ef710(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x18u));  /* 004ef710 MOV EAX,dword ptr [ECX + 0x18] */
    {   /* 004ef713 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef715u; recomp_jump(c, 0x4ef71cu); return; }  /* 004ef715 JNE 0x4ef71c */
    c->eip = 0x4ef715u; recomp_jump(c, 0x4ef717u); return;
}
__attribute__((noinline)) void fn_004ef717(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004ef717 MOV EAX,0x9eb416 */
    c->eip = 0x4ef717u; recomp_jump(c, 0x4ef71cu); return;
}
__attribute__((noinline)) void fn_004ef71c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef71c RET */
}
__attribute__((noinline)) void fn_004ef720(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004ef720 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004ef724 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef726 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef727 ADD ECX,0x18 */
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
    {   /* 004ef72a CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef72fu);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x4ef72au; recomp_jump(c, 0x4ef72fu); return;
}
__attribute__((noinline)) void fn_004ef72f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef72f MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ef731 RET 0x4 */
}
__attribute__((noinline)) void fn_004ef740(X86 *RECOMP_CTX c) {
    {   /* 004ef740 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef742 PUSH 0x97be23 */
        uint32_t v_ = 0x97be23u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004ef747 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004ef74d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004ef74e MOV dword ptr FS:[0x0],ESP */
    {   /* 004ef755 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef756 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004ef757 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 004ef759 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa0573cu));  /* 004ef75d MOV dword ptr [ESI],0xa0573c */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x1u));  /* 004ef763 MOV dword ptr [ESP + 0x10],0x1 */
    {   /* 004ef76b CALL 0x465820 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef770u);
        recomp_call(c, 0x465820u);
    }
    c->eip = 0x4ef76bu; recomp_jump(c, 0x4ef770u); return;
}
__attribute__((noinline)) void fn_004ef770(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 004ef770 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 004ef773 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef774 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef779u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4ef774u; recomp_jump(c, 0x4ef779u); return;
}
__attribute__((noinline)) void fn_004ef779(X86 *RECOMP_CTX c) {
    {   /* 004ef779 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef77b ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 004ef77e MOV ECX,ESI */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 004ef780 MOV dword ptr [ESI + 0x18],EAX */
    wr16((c->r[6] + 0x1eu), (uint16_t)((uint16_t)c->r[0]));  /* 004ef783 MOV word ptr [ESI + 0x1e],AX */
    wr16((c->r[6] + 0x1cu), (uint16_t)((uint16_t)c->r[0]));  /* 004ef787 MOV word ptr [ESI + 0x1c],AX */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 004ef78b MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 004ef793 CALL 0x465dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef798u);
        recomp_call(c, 0x465dd0u);
    }
    c->eip = 0x4ef793u; recomp_jump(c, 0x4ef798u); return;
}
__attribute__((noinline)) void fn_004ef798(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 004ef798 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 004ef79c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004ef79d MOV dword ptr FS:[0x0],ECX */
    {   /* 004ef7a4 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef7a7 RET */
}
__attribute__((noinline)) void fn_004ef7b0(X86 *RECOMP_CTX c) {
    {   /* 004ef7b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004ef7b1 MOV ESI,ECX */
    {   /* 004ef7b3 CALL 0x4ef740 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef7b8u);
        recomp_call(c, 0x4ef740u);
    }
    c->eip = 0x4ef7b3u; recomp_jump(c, 0x4ef7b8u); return;
}
__attribute__((noinline)) void fn_004ef7b8(X86 *RECOMP_CTX c) {
    {   /* 004ef7b8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef7bdu; recomp_jump(c, 0x4ef7c8u); return; }  /* 004ef7bd JE 0x4ef7c8 */
    c->eip = 0x4ef7bdu; recomp_jump(c, 0x4ef7bfu); return;
}
__attribute__((noinline)) void fn_004ef7bf(X86 *RECOMP_CTX c) {
    {   /* 004ef7bf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef7c0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef7c5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4ef7c0u; recomp_jump(c, 0x4ef7c5u); return;
}
__attribute__((noinline)) void fn_004ef7c5(X86 *RECOMP_CTX c) {
    {   /* 004ef7c5 ADD ESP,0x4 */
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
    c->eip = 0x4ef7c5u; recomp_jump(c, 0x4ef7c8u); return;
}
__attribute__((noinline)) void fn_004ef7c8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004ef7c8 MOV EAX,ESI */
    {   /* 004ef7ca POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ef7cb RET 0x4 */
}
__attribute__((noinline)) void fn_004ef7d0(X86 *RECOMP_CTX c) {
    {   /* 004ef7d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004ef7d1 MOV ESI,ECX */
    {   /* 004ef7d3 CALL 0x465060 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef7d8u);
        recomp_call(c, 0x465060u);
    }
    c->eip = 0x4ef7d3u; recomp_jump(c, 0x4ef7d8u); return;
}
__attribute__((noinline)) void fn_004ef7d8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ef7d8 MOV ECX,ESI */
    {   /* 004ef7da POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4ef7dbu; recomp_jump(c, 0x4650c0u); return;  /* 004ef7db JMP 0x4650c0 */
}
__attribute__((noinline)) void fn_004ef7e0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa05824u;  /* 004ef7e0 MOV EAX,0xa05824 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef7e5 RET */
}
__attribute__((noinline)) void fn_004ef7f0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 004ef7f0 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 004ef7f4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef7f6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef7f8u; recomp_jump(c, 0x4ef80fu); return; }  /* 004ef7f8 JE 0x4ef80f */
    c->eip = 0x4ef7f8u; recomp_jump(c, 0x4ef7fau); return;
}
__attribute__((noinline)) void fn_004ef7fa(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x4u)));  /* 004ef7fa MOVZX ECX,byte ptr [ECX + 0x4] */
    {   /* 004ef7fe CMP ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x4ef801u; recomp_jump(c, 0x4ef80fu); return; }  /* 004ef801 JL 0x4ef80f */
    c->eip = 0x4ef801u; recomp_jump(c, 0x4ef803u); return;
}
__attribute__((noinline)) void fn_004ef803(X86 *RECOMP_CTX c) {
    {   /* 004ef803 CMP ECX,0x33 */
        uint32_t a_ = c->r[1], b_ = 0x33u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x4ef806u; recomp_jump(c, 0x4ef80du); return; }  /* 004ef806 JLE 0x4ef80d */
    c->eip = 0x4ef806u; recomp_jump(c, 0x4ef808u); return;
}
__attribute__((noinline)) void fn_004ef808(X86 *RECOMP_CTX c) {
    {   /* 004ef808 CMP ECX,0x35 */
        uint32_t a_ = c->r[1], b_ = 0x35u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef80bu; recomp_jump(c, 0x4ef80fu); return; }  /* 004ef80b JNE 0x4ef80f */
    c->eip = 0x4ef80bu; recomp_jump(c, 0x4ef80du); return;
}
__attribute__((noinline)) void fn_004ef80d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef80d MOV AL,0x1 */
    c->eip = 0x4ef80du; recomp_jump(c, 0x4ef80fu); return;
}
__attribute__((noinline)) void fn_004ef80f(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef80f RET */
}
__attribute__((noinline)) void fn_004ef810(X86 *RECOMP_CTX c) {
    {   /* 004ef810 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 004ef811 MOV EBX,ECX */
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 004ef813 MOV EAX,dword ptr [EBX + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x3u);  /* 004ef816 SHR EAX,0x3 */
    {   /* 004ef819 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef81bu; recomp_jump(c, 0x4ef87bu); return; }  /* 004ef81b JNE 0x4ef87b */
    c->eip = 0x4ef81bu; recomp_jump(c, 0x4ef81du); return;
}
__attribute__((noinline)) void fn_004ef81d(X86 *RECOMP_CTX c) {
    {   /* 004ef81d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[3] + 0x2cu);  /* 004ef81e LEA EDI,dword ptr [EBX + 0x2c] */
    {   /* 004ef821 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef823u; recomp_jump(c, 0x4ef871u); return; }  /* 004ef823 JE 0x4ef871 */
    c->eip = 0x4ef823u; recomp_jump(c, 0x4ef825u); return;
}
__attribute__((noinline)) void fn_004ef825(X86 *RECOMP_CTX c) {
    {   /* 004ef825 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4ef825u; recomp_jump(c, 0x4ef826u); return;
}
__attribute__((noinline)) void fn_004ef826(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 004ef826 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 004ef829 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef82bu; recomp_jump(c, 0x4ef832u); return; }  /* 004ef82b JNE 0x4ef832 */
    c->eip = 0x4ef82bu; recomp_jump(c, 0x4ef82du); return;
}
__attribute__((noinline)) void fn_004ef82d(X86 *RECOMP_CTX c) {
    {   /* 004ef82d CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x4ef830u; recomp_jump(c, 0x4ef870u); return; }  /* 004ef830 JE 0x4ef870 */
    c->eip = 0x4ef830u; recomp_jump(c, 0x4ef832u); return;
}
__attribute__((noinline)) void fn_004ef832(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 004ef832 MOV ESI,dword ptr [EDI] */
    {   /* 004ef834 CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x4ef837u; recomp_jump(c, 0x4ef84cu); return; }  /* 004ef837 JE 0x4ef84c */
    c->eip = 0x4ef837u; recomp_jump(c, 0x4ef839u); return;
}
__attribute__((noinline)) void fn_004ef839(X86 *RECOMP_CTX c) {
    {   /* 004ef839 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004ef83b MOV ECX,EBX */
    {   /* 004ef83d CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef842u);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x4ef83du; recomp_jump(c, 0x4ef842u); return;
}
__attribute__((noinline)) void fn_004ef842(X86 *RECOMP_CTX c) {
    {   /* 004ef842 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef843 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef844 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef849u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x4ef844u; recomp_jump(c, 0x4ef849u); return;
}
__attribute__((noinline)) void fn_004ef849(X86 *RECOMP_CTX c) {
    {   /* 004ef849 ADD ESP,0x8 */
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
    c->eip = 0x4ef849u; recomp_jump(c, 0x4ef84cu); return;
}
__attribute__((noinline)) void fn_004ef84c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004ef84c MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004ef84f ADD ESI,0x4 */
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
    {   /* 004ef852 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef854u; recomp_jump(c, 0x4ef869u); return; }  /* 004ef854 JE 0x4ef869 */
    c->eip = 0x4ef854u; recomp_jump(c, 0x4ef856u); return;
}
__attribute__((noinline)) void fn_004ef856(X86 *RECOMP_CTX c) {
    {   /* 004ef856 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004ef858 MOV ECX,EBX */
    {   /* 004ef85a CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef85fu);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x4ef85au; recomp_jump(c, 0x4ef85fu); return;
}
__attribute__((noinline)) void fn_004ef85f(X86 *RECOMP_CTX c) {
    {   /* 004ef85f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef860 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef861 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef866u);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x4ef861u; recomp_jump(c, 0x4ef866u); return;
}
__attribute__((noinline)) void fn_004ef866(X86 *RECOMP_CTX c) {
    {   /* 004ef866 ADD ESP,0x8 */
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
    c->eip = 0x4ef866u; recomp_jump(c, 0x4ef869u); return;
}
__attribute__((noinline)) void fn_004ef869(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 004ef869 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 004ef86c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef86eu; recomp_jump(c, 0x4ef826u); return; }  /* 004ef86e JNE 0x4ef826 */
    c->eip = 0x4ef86eu; recomp_jump(c, 0x4ef870u); return;
}
__attribute__((noinline)) void fn_004ef870(X86 *RECOMP_CTX c) {
    {   /* 004ef870 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4ef870u; recomp_jump(c, 0x4ef871u); return;
}
__attribute__((noinline)) void fn_004ef871(X86 *RECOMP_CTX c) {
    {   /* 004ef871 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004ef873 MOV ECX,EBX */
    {   /* 004ef875 CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef87au);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x4ef875u; recomp_jump(c, 0x4ef87au); return;
}
__attribute__((noinline)) void fn_004ef87a(X86 *RECOMP_CTX c) {
    {   /* 004ef87a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x4ef87au; recomp_jump(c, 0x4ef87bu); return;
}
__attribute__((noinline)) void fn_004ef87b(X86 *RECOMP_CTX c) {
    {   /* 004ef87b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef87c RET */
}
__attribute__((noinline)) void fn_004ef880(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004ef880 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004ef884 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef885 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef887 PUSH 0xab1a5c */
        uint32_t v_ = 0xab1a5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef88c PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef891 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef893 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 004ef894 MOV EBP,ECX */
    {   /* 004ef896 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef89bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4ef896u; recomp_jump(c, 0x4ef89bu); return;
}
__attribute__((noinline)) void fn_004ef89b(X86 *RECOMP_CTX c) {
    {   /* 004ef89b ADD ESP,0x14 */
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
    {   /* 004ef89e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef8a0u; recomp_jump(c, 0x4ef8a8u); return; }  /* 004ef8a0 JNE 0x4ef8a8 */
    c->eip = 0x4ef8a0u; recomp_jump(c, 0x4ef8a2u); return;
}
__attribute__((noinline)) void fn_004ef8a2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef8a2 MOV AL,0x1 */
    {   /* 004ef8a4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ef8a5 RET 0x4 */
}
__attribute__((noinline)) void fn_004ef8a8(X86 *RECOMP_CTX c) {
    {   /* 004ef8a8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef8a9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[5] + 0x2cu);  /* 004ef8aa LEA EBX,dword ptr [EBP + 0x2c] */
    {   /* 004ef8ad PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = c->r[3];  /* 004ef8ae MOV EDX,EBX */
    {   /* 004ef8b0 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef8b2 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[0] + 0x2cu);  /* 004ef8b4 LEA ECX,dword ptr [EAX + 0x2c] */
    if (c->eflags_zf) { c->eip = 0x4ef8b7u; recomp_jump(c, 0x4ef8cdu); return; }  /* 004ef8b7 JE 0x4ef8cd */
    c->eip = 0x4ef8b7u; recomp_jump(c, 0x4ef8b9u); return;
}
__attribute__((noinline)) void fn_004ef8b9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 004ef8b9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x4ef8b9u; recomp_jump(c, 0x4ef8c0u); return;
}
__attribute__((noinline)) void fn_004ef8c0(X86 *RECOMP_CTX c) {
    {   /* 004ef8c0 CMP dword ptr [EDX],0x0 */
        uint32_t ad_ = c->r[2];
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
    if (c->eflags_zf) { c->eip = 0x4ef8c3u; recomp_jump(c, 0x4ef8c6u); return; }  /* 004ef8c3 JE 0x4ef8c6 */
    c->eip = 0x4ef8c3u; recomp_jump(c, 0x4ef8c5u); return;
}
__attribute__((noinline)) void fn_004ef8c5(X86 *RECOMP_CTX c) {
    {   /* 004ef8c5 INC EDI */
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
    c->eip = 0x4ef8c5u; recomp_jump(c, 0x4ef8c6u); return;
}
__attribute__((noinline)) void fn_004ef8c6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[2] + 0x4u));  /* 004ef8c6 MOV EDX,dword ptr [EDX + 0x4] */
    {   /* 004ef8c9 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef8cbu; recomp_jump(c, 0x4ef8c0u); return; }  /* 004ef8cb JNE 0x4ef8c0 */
    c->eip = 0x4ef8cbu; recomp_jump(c, 0x4ef8cdu); return;
}
__attribute__((noinline)) void fn_004ef8cd(X86 *RECOMP_CTX c) {
    {   /* 004ef8cd XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef8cf TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[1];  /* 004ef8d1 MOV EDX,ECX */
    if (c->eflags_zf) { c->eip = 0x4ef8d3u; recomp_jump(c, 0x4ef8e2u); return; }  /* 004ef8d3 JE 0x4ef8e2 */
    c->eip = 0x4ef8d3u; recomp_jump(c, 0x4ef8d5u); return;
}
__attribute__((noinline)) void fn_004ef8d5(X86 *RECOMP_CTX c) {
    {   /* 004ef8d5 CMP dword ptr [EDX],0x0 */
        uint32_t ad_ = c->r[2];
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
    if (c->eflags_zf) { c->eip = 0x4ef8d8u; recomp_jump(c, 0x4ef8dbu); return; }  /* 004ef8d8 JE 0x4ef8db */
    c->eip = 0x4ef8d8u; recomp_jump(c, 0x4ef8dau); return;
}
__attribute__((noinline)) void fn_004ef8da(X86 *RECOMP_CTX c) {
    {   /* 004ef8da INC ESI */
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
    c->eip = 0x4ef8dau; recomp_jump(c, 0x4ef8dbu); return;
}
__attribute__((noinline)) void fn_004ef8db(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[2] + 0x4u));  /* 004ef8db MOV EDX,dword ptr [EDX + 0x4] */
    {   /* 004ef8de TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef8e0u; recomp_jump(c, 0x4ef8d5u); return; }  /* 004ef8e0 JNE 0x4ef8d5 */
    c->eip = 0x4ef8e0u; recomp_jump(c, 0x4ef8e2u); return;
}
__attribute__((noinline)) void fn_004ef8e2(X86 *RECOMP_CTX c) {
    {   /* 004ef8e2 CMP EDI,ESI */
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
    if (c->eflags_zf) { c->eip = 0x4ef8e4u; recomp_jump(c, 0x4ef8efu); return; }  /* 004ef8e4 JE 0x4ef8ef */
    c->eip = 0x4ef8e4u; recomp_jump(c, 0x4ef8e6u); return;
}
__attribute__((noinline)) void fn_004ef8e6(X86 *RECOMP_CTX c) {
    {   /* 004ef8e6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ef8e7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004ef8e8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef8e9 MOV AL,0x1 */
    {   /* 004ef8eb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ef8ec RET 0x4 */
}
__attribute__((noinline)) void fn_004ef8ef(X86 *RECOMP_CTX c) {
    {   /* 004ef8ef TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef8f1u; recomp_jump(c, 0x4ef921u); return; }  /* 004ef8f1 JE 0x4ef921 */
    c->eip = 0x4ef8f1u; recomp_jump(c, 0x4ef8f3u); return;
}
__attribute__((noinline)) void fn_004ef8f3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 004ef8f3 MOV ESI,dword ptr [ECX + 0x4] */
    {   /* 004ef8f6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef8f8u; recomp_jump(c, 0x4ef8ffu); return; }  /* 004ef8f8 JNE 0x4ef8ff */
    c->eip = 0x4ef8f8u; recomp_jump(c, 0x4ef8fau); return;
}
__attribute__((noinline)) void fn_004ef8fa(X86 *RECOMP_CTX c) {
    {   /* 004ef8fa CMP dword ptr [ECX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x4ef8fdu; recomp_jump(c, 0x4ef921u); return; }  /* 004ef8fd JE 0x4ef921 */
    c->eip = 0x4ef8fdu; recomp_jump(c, 0x4ef8ffu); return;
}
__attribute__((noinline)) void fn_004ef8ff(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 004ef8ff MOV EDX,dword ptr [ECX] */
    c->r[1] = c->r[3];  /* 004ef901 MOV ECX,EBX */
    {   /* 004ef903 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef905u; recomp_jump(c, 0x4ef8e6u); return; }  /* 004ef905 JE 0x4ef8e6 */
    c->eip = 0x4ef905u; recomp_jump(c, 0x4ef907u); return;
}
__attribute__((noinline)) void fn_004ef907(X86 *RECOMP_CTX c) {
    {   /* 004ef907 CMP dword ptr [ECX],EDX */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x4ef909u; recomp_jump(c, 0x4ef91bu); return; }  /* 004ef909 JE 0x4ef91b */
    c->eip = 0x4ef909u; recomp_jump(c, 0x4ef90bu); return;
}
__attribute__((noinline)) void fn_004ef90b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 004ef90b MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 004ef90e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef910u; recomp_jump(c, 0x4ef907u); return; }  /* 004ef910 JNE 0x4ef907 */
    c->eip = 0x4ef910u; recomp_jump(c, 0x4ef912u); return;
}
__attribute__((noinline)) void fn_004ef912(X86 *RECOMP_CTX c) {
    {   /* 004ef912 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ef913 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004ef914 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ef915 MOV AL,0x1 */
    {   /* 004ef917 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ef918 RET 0x4 */
}
__attribute__((noinline)) void fn_004ef91b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ef91b MOV ECX,ESI */
    {   /* 004ef91d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef91fu; recomp_jump(c, 0x4ef8f3u); return; }  /* 004ef91f JNE 0x4ef8f3 */
    c->eip = 0x4ef91fu; recomp_jump(c, 0x4ef921u); return;
}
__attribute__((noinline)) void fn_004ef921(X86 *RECOMP_CTX c) {
    {   /* 004ef921 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004ef922 MOV ECX,EBP */
    {   /* 004ef924 CALL 0x464dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef929u);
        recomp_call(c, 0x464dc0u);
    }
    c->eip = 0x4ef924u; recomp_jump(c, 0x4ef929u); return;
}
__attribute__((noinline)) void fn_004ef929(X86 *RECOMP_CTX c) {
    {   /* 004ef929 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ef92a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004ef92b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ef92d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 004ef92e SETNE AL */
    {   /* 004ef931 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004ef932 RET 0x4 */
}
__attribute__((noinline)) void fn_004ef940(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x10u));  /* 004ef940 MOV EAX,dword ptr [ECX + 0x10] */
    {   /* 004ef943 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef945u; recomp_jump(c, 0x4ef94cu); return; }  /* 004ef945 JNE 0x4ef94c */
    c->eip = 0x4ef945u; recomp_jump(c, 0x4ef947u); return;
}
__attribute__((noinline)) void fn_004ef947(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 004ef947 MOV EAX,0x9eb416 */
    c->eip = 0x4ef947u; recomp_jump(c, 0x4ef94cu); return;
}
__attribute__((noinline)) void fn_004ef94c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004ef94c RET 0x8 */
}
__attribute__((noinline)) void fn_004ef950(X86 *RECOMP_CTX c) {
    {   /* 004ef950 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef951 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[1] + 0x2cu);  /* 004ef952 LEA EDI,dword ptr [ECX + 0x2c] */
    c->r[6] = c->r[7];  /* 004ef955 MOV ESI,EDI */
    {   /* 004ef957 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef959u; recomp_jump(c, 0x4ef97eu); return; }  /* 004ef959 JE 0x4ef97e */
    c->eip = 0x4ef959u; recomp_jump(c, 0x4ef95bu); return;
}
__attribute__((noinline)) void fn_004ef95b(X86 *RECOMP_CTX c) {
    c->eip = 0x4ef95bu; recomp_jump(c, 0x4ef960u); return;  /* 004ef95b JMP 0x4ef960 */
}
__attribute__((noinline)) void fn_004ef960(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004ef960 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004ef963 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef965u; recomp_jump(c, 0x4ef96cu); return; }  /* 004ef965 JNE 0x4ef96c */
    c->eip = 0x4ef965u; recomp_jump(c, 0x4ef967u); return;
}
__attribute__((noinline)) void fn_004ef967(X86 *RECOMP_CTX c) {
    {   /* 004ef967 CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x4ef96au; recomp_jump(c, 0x4ef97eu); return; }  /* 004ef96a JE 0x4ef97e */
    c->eip = 0x4ef96au; recomp_jump(c, 0x4ef96cu); return;
}
__attribute__((noinline)) void fn_004ef96c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ef96c MOV EAX,dword ptr [ESI] */
    {   /* 004ef96e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef96f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef974u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4ef96fu; recomp_jump(c, 0x4ef974u); return;
}
__attribute__((noinline)) void fn_004ef974(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004ef974 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 004ef977 ADD ESP,0x4 */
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
    {   /* 004ef97a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef97cu; recomp_jump(c, 0x4ef960u); return; }  /* 004ef97c JNE 0x4ef960 */
    c->eip = 0x4ef97cu; recomp_jump(c, 0x4ef97eu); return;
}
__attribute__((noinline)) void fn_004ef97e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004ef97e MOV ECX,EDI */
    {   /* 004ef980 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ef981 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4ef982u; recomp_jump(c, 0x4e5720u); return;  /* 004ef982 JMP 0x4e5720 */
}
__attribute__((noinline)) void fn_004ef990(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 004ef990 MOV EAX,dword ptr [ECX + 0x30] */
    {   /* 004ef993 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef995u; recomp_jump(c, 0x4ef9a4u); return; }  /* 004ef995 JNE 0x4ef9a4 */
    c->eip = 0x4ef995u; recomp_jump(c, 0x4ef997u); return;
}
__attribute__((noinline)) void fn_004ef997(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x2cu));  /* 004ef997 MOV EAX,dword ptr [ECX + 0x2c] */
    {   /* 004ef99a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ef99cu; recomp_jump(c, 0x4ef9a4u); return; }  /* 004ef99c JNE 0x4ef9a4 */
    c->eip = 0x4ef99cu; recomp_jump(c, 0x4ef99eu); return;
}
__attribute__((noinline)) void fn_004ef99e(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 004ef99e MOV EAX,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef9a3 RET */
}
__attribute__((noinline)) void fn_004ef9a4(X86 *RECOMP_CTX c) {
    {   /* 004ef9a4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ef9a6 RET */
}
__attribute__((noinline)) void fn_004ef9b0(X86 *RECOMP_CTX c) {
    {   /* 004ef9b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004ef9b1 MOV ESI,ECX */
    {   /* 004ef9b3 CALL 0x4ef950 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef9b8u);
        recomp_call(c, 0x4ef950u);
    }
    c->eip = 0x4ef9b3u; recomp_jump(c, 0x4ef9b8u); return;
}
__attribute__((noinline)) void fn_004ef9b8(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ef9b8 MOV ECX,ESI */
    {   /* 004ef9ba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4ef9bbu; recomp_jump(c, 0x465820u); return;  /* 004ef9bb JMP 0x465820 */
}
__attribute__((noinline)) void fn_004ef9c0(X86 *RECOMP_CTX c) {
    {   /* 004ef9c0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004ef9c1 MOV EBP,ESP */
    {   /* 004ef9c3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef9c4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ef9c5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 004ef9c6 MOV EDI,dword ptr [EBP + 0x8] */
    c->r[6] = c->r[1];  /* 004ef9c9 MOV ESI,ECX */
    {   /* 004ef9cb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ef9cc MOV ECX,EDI */
    {   /* 004ef9ce CALL 0x44be60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef9d3u);
        recomp_call(c, 0x44be60u);
    }
    c->eip = 0x4ef9ceu; recomp_jump(c, 0x4ef9d3u); return;
}
__attribute__((noinline)) void fn_004ef9d3(X86 *RECOMP_CTX c) {
    {   /* 004ef9d3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ef9d5 MOV ECX,ESI */
    {   /* 004ef9d7 CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef9dcu);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x4ef9d7u; recomp_jump(c, 0x4ef9dcu); return;
}
__attribute__((noinline)) void fn_004ef9dc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004ef9dc MOV ECX,EDI */
    {   /* 004ef9de CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ef9e3u);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x4ef9deu; recomp_jump(c, 0x4ef9e3u); return;
}
__attribute__((noinline)) void fn_004ef9e3(X86 *RECOMP_CTX c) {
    {   /* 004ef9e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ef9e5u; recomp_jump(c, 0x4efaf3u); return; }  /* 004ef9e5 JE 0x4efaf3 */
    c->eip = 0x4ef9e5u; recomp_jump(c, 0x4ef9ebu); return;
}
__attribute__((noinline)) void fn_004ef9eb(X86 *RECOMP_CTX c) {
    c->eip = 0x4ef9ebu; recomp_jump(c, 0x4ef9f0u); return;  /* 004ef9eb JMP 0x4ef9f0 */
}
__attribute__((noinline)) void fn_004ef9f0(X86 *RECOMP_CTX c) {
    {   /* 004ef9f0 CMP EAX,0x4d414e46 */
        uint32_t a_ = c->r[0], b_ = 0x4d414e46u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4ef9f5u; recomp_jump(c, 0x4efa8bu); return; }  /* 004ef9f5 JG 0x4efa8b */
    c->eip = 0x4ef9f5u; recomp_jump(c, 0x4ef9fbu); return;
}
__attribute__((noinline)) void fn_004ef9fb(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x4ef9fbu; recomp_jump(c, 0x4efa69u); return; }  /* 004ef9fb JE 0x4efa69 */
    c->eip = 0x4ef9fbu; recomp_jump(c, 0x4ef9fdu); return;
}
__attribute__((noinline)) void fn_004ef9fd(X86 *RECOMP_CTX c) {
    {   /* 004ef9fd CMP EAX,0x43534544 */
        uint32_t a_ = c->r[0], b_ = 0x43534544u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efa02u; recomp_jump(c, 0x4efa3fu); return; }  /* 004efa02 JE 0x4efa3f */
    c->eip = 0x4efa02u; recomp_jump(c, 0x4efa04u); return;
}
__attribute__((noinline)) void fn_004efa04(X86 *RECOMP_CTX c) {
    {   /* 004efa04 CMP EAX,0x44494445 */
        uint32_t a_ = c->r[0], b_ = 0x44494445u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4efa09u; recomp_jump(c, 0x4efad9u); return; }  /* 004efa09 JNE 0x4efad9 */
    c->eip = 0x4efa09u; recomp_jump(c, 0x4efa0fu); return;
}
__attribute__((noinline)) void fn_004efa0f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x254u));  /* 004efa0f MOV EAX,dword ptr [EDI + 0x254] */
    {   /* 004efa15 ADD EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    {   /* 004efa18 AND EAX,0xfffffffc */
        uint32_t r_ = (c->r[0] & 0xfffffffcu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004efa1b CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efa20u);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x4efa1bu; recomp_jump(c, 0x4efa20u); return;
}
__attribute__((noinline)) void fn_004efa20(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[4];  /* 004efa20 MOV EBX,ESP */
    {   /* 004efa22 PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efa27 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004efa28 MOV ECX,EDI */
    {   /* 004efa2a CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efa2fu);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4efa2au; recomp_jump(c, 0x4efa2fu); return;
}
__attribute__((noinline)) void fn_004efa2f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004efa2f MOV EAX,dword ptr [ESI] */
    {   /* 004efa31 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004efa32 MOV ECX,ESI */
    {   /* 004efa34 CALL dword ptr [EAX + 0xd8] */
        uint32_t t_ = rd32((c->r[0] + 0xd8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4efa3au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4efa34u; recomp_jump(c, 0x4efa3au); return;
}
__attribute__((noinline)) void fn_004efa3a(X86 *RECOMP_CTX c) {
    c->eip = 0x4efa3au; recomp_jump(c, 0x4efad9u); return;  /* 004efa3a JMP 0x4efad9 */
}
__attribute__((noinline)) void fn_004efa3f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x254u));  /* 004efa3f MOV EAX,dword ptr [EDI + 0x254] */
    {   /* 004efa45 ADD EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    {   /* 004efa48 AND EAX,0xfffffffc */
        uint32_t r_ = (c->r[0] & 0xfffffffcu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004efa4b CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efa50u);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x4efa4bu; recomp_jump(c, 0x4efa50u); return;
}
__attribute__((noinline)) void fn_004efa50(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[4];  /* 004efa50 MOV EBX,ESP */
    {   /* 004efa52 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efa54 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004efa55 MOV ECX,EDI */
    {   /* 004efa57 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efa5cu);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4efa57u; recomp_jump(c, 0x4efa5cu); return;
}
__attribute__((noinline)) void fn_004efa5c(X86 *RECOMP_CTX c) {
    {   /* 004efa5c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efa5e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x34u);  /* 004efa5f LEA ECX,dword ptr [ESI + 0x34] */
    {   /* 004efa62 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efa67u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x4efa62u; recomp_jump(c, 0x4efa67u); return;
}
__attribute__((noinline)) void fn_004efa67(X86 *RECOMP_CTX c) {
    c->eip = 0x4efa67u; recomp_jump(c, 0x4efad9u); return;  /* 004efa67 JMP 0x4efad9 */
}
__attribute__((noinline)) void fn_004efa69(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xcu));  /* 004efa69 MOV EAX,dword ptr [ESI + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 004efa6c MOV EDX,dword ptr [ESI] */
    {   /* 004efa6e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004efa6f MOV ECX,ESI */
    {   /* 004efa71 CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4efa77u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4efa71u; recomp_jump(c, 0x4efa77u); return;
}
__attribute__((noinline)) void fn_004efa77(X86 *RECOMP_CTX c) {
    {   /* 004efa77 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[7] + 0x1cu);  /* 004efa78 LEA EAX,dword ptr [EDI + 0x1c] */
    {   /* 004efa7b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efa7c PUSH 0xa0583c */
        uint32_t v_ = 0xa0583cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efa81 CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efa86u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4efa81u; recomp_jump(c, 0x4efa86u); return;
}
__attribute__((noinline)) void fn_004efa86(X86 *RECOMP_CTX c) {
    {   /* 004efa86 ADD ESP,0x10 */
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
    c->eip = 0x4efa89u; recomp_jump(c, 0x4efad9u); return;  /* 004efa89 JMP 0x4efad9 */
}
__attribute__((noinline)) void fn_004efa8b(X86 *RECOMP_CTX c) {
    {   /* 004efa8b CMP EAX,0x4d414e4c */
        uint32_t a_ = c->r[0], b_ = 0x4d414e4cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efa90u; recomp_jump(c, 0x4efabau); return; }  /* 004efa90 JE 0x4efaba */
    c->eip = 0x4efa90u; recomp_jump(c, 0x4efa92u); return;
}
__attribute__((noinline)) void fn_004efa92(X86 *RECOMP_CTX c) {
    {   /* 004efa92 CMP EAX,0x4e4f4349 */
        uint32_t a_ = c->r[0], b_ = 0x4e4f4349u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4efa97u; recomp_jump(c, 0x4efad9u); return; }  /* 004efa97 JNE 0x4efad9 */
    c->eip = 0x4efa97u; recomp_jump(c, 0x4efa99u); return;
}
__attribute__((noinline)) void fn_004efa99(X86 *RECOMP_CTX c) {
    {   /* 004efa99 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efa9bu; recomp_jump(c, 0x4efaacu); return; }  /* 004efa9b JE 0x4efaac */
    c->eip = 0x4efa9bu; recomp_jump(c, 0x4efa9du); return;
}
__attribute__((noinline)) void fn_004efa9d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x18u);  /* 004efa9d LEA EAX,dword ptr [ESI + 0x18] */
    {   /* 004efaa0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efaa1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efaa2 CALL 0x4696b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efaa7u);
        recomp_call(c, 0x4696b0u);
    }
    c->eip = 0x4efaa2u; recomp_jump(c, 0x4efaa7u); return;
}
__attribute__((noinline)) void fn_004efaa7(X86 *RECOMP_CTX c) {
    {   /* 004efaa7 ADD ESP,0x8 */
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
    c->eip = 0x4efaaau; recomp_jump(c, 0x4efad9u); return;  /* 004efaaa JMP 0x4efad9 */
}
__attribute__((noinline)) void fn_004efaac(X86 *RECOMP_CTX c) {
    {   /* 004efaac XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004efaae PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efaaf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efab0 CALL 0x4696b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efab5u);
        recomp_call(c, 0x4696b0u);
    }
    c->eip = 0x4efab0u; recomp_jump(c, 0x4efab5u); return;
}
__attribute__((noinline)) void fn_004efab5(X86 *RECOMP_CTX c) {
    {   /* 004efab5 ADD ESP,0x8 */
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
    c->eip = 0x4efab8u; recomp_jump(c, 0x4efad9u); return;  /* 004efab8 JMP 0x4efad9 */
}
__attribute__((noinline)) void fn_004efaba(X86 *RECOMP_CTX c) {
    {   /* 004efaba PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efabc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efac1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4efabcu; recomp_jump(c, 0x4efac1u); return;
}
__attribute__((noinline)) void fn_004efac1(X86 *RECOMP_CTX c) {
    {   /* 004efac1 ADD ESP,0x4 */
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
    c->r[3] = c->r[0];  /* 004efac4 MOV EBX,EAX */
    {   /* 004efac6 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efac8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004efac9 MOV ECX,EDI */
    {   /* 004efacb CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efad0u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4efacbu; recomp_jump(c, 0x4efad0u); return;
}
__attribute__((noinline)) void fn_004efad0(X86 *RECOMP_CTX c) {
    {   /* 004efad0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x2cu);  /* 004efad1 LEA ECX,dword ptr [ESI + 0x2c] */
    {   /* 004efad4 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efad9u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x4efad4u; recomp_jump(c, 0x4efad9u); return;
}
__attribute__((noinline)) void fn_004efad9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004efad9 MOV ECX,EDI */
    {   /* 004efadb CALL 0x44abf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efae0u);
        recomp_call(c, 0x44abf0u);
    }
    c->eip = 0x4efadbu; recomp_jump(c, 0x4efae0u); return;
}
__attribute__((noinline)) void fn_004efae0(X86 *RECOMP_CTX c) {
    {   /* 004efae0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efae2u; recomp_jump(c, 0x4efaf3u); return; }  /* 004efae2 JE 0x4efaf3 */
    c->eip = 0x4efae2u; recomp_jump(c, 0x4efae4u); return;
}
__attribute__((noinline)) void fn_004efae4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004efae4 MOV ECX,EDI */
    {   /* 004efae6 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efaebu);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x4efae6u; recomp_jump(c, 0x4efaebu); return;
}
__attribute__((noinline)) void fn_004efaeb(X86 *RECOMP_CTX c) {
    {   /* 004efaeb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4efaedu; recomp_jump(c, 0x4ef9f0u); return; }  /* 004efaed JNE 0x4ef9f0 */
    c->eip = 0x4efaedu; recomp_jump(c, 0x4efaf3u); return;
}
__attribute__((noinline)) void fn_004efaf3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004efaf3 MOV AL,0x1 */
    c->r[4] = (c->r[5] + 0xfffffff4u);  /* 004efaf5 LEA ESP,dword ptr [EBP + -0xc] */
    {   /* 004efaf8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004efaf9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004efafa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004efafb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004efafc RET 0x4 */
}
__attribute__((noinline)) void fn_004efb00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004efb00 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004efb04 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efb05 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efb06 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efb08 PUSH 0xab1a5c */
        uint32_t v_ = 0xab1a5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efb0d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efb12 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efb14 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 004efb15 MOV EBX,ECX */
    {   /* 004efb17 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4efb1cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4efb17u; recomp_jump(c, 0x4efb1cu); return;
}
__attribute__((noinline)) void fn_004efb1c(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004efb1c MOV EBP,EAX */
    {   /* 004efb1e ADD ESP,0x14 */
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
    {   /* 004efb21 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efb23u; recomp_jump(c, 0x4efb68u); return; }  /* 004efb23 JE 0x4efb68 */
    c->eip = 0x4efb23u; recomp_jump(c, 0x4efb25u); return;
}
__attribute__((noinline)) void fn_004efb25(X86 *RECOMP_CTX c) {
    {   /* 004efb25 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efb26 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004efb27 MOV ECX,EBX */
    {   /* 004efb29 CALL 0x4ef950 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efb2eu);
        recomp_call(c, 0x4ef950u);
    }
    c->eip = 0x4efb29u; recomp_jump(c, 0x4efb2eu); return;
}
__attribute__((noinline)) void fn_004efb2e(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[5] + 0x2cu);  /* 004efb2e LEA ESI,dword ptr [EBP + 0x2c] */
    {   /* 004efb31 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[3] + 0x2cu);  /* 004efb33 LEA EDI,dword ptr [EBX + 0x2c] */
    if (c->eflags_zf) { c->eip = 0x4efb36u; recomp_jump(c, 0x4efb5eu); return; }  /* 004efb36 JE 0x4efb5e */
    c->eip = 0x4efb36u; recomp_jump(c, 0x4efb38u); return;
}
__attribute__((noinline)) void fn_004efb38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004efb38 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004efb3b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4efb3du; recomp_jump(c, 0x4efb44u); return; }  /* 004efb3d JNE 0x4efb44 */
    c->eip = 0x4efb3du; recomp_jump(c, 0x4efb3fu); return;
}
__attribute__((noinline)) void fn_004efb3f(X86 *RECOMP_CTX c) {
    {   /* 004efb3f CMP dword ptr [ESI],0x0 */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x4efb42u; recomp_jump(c, 0x4efb5eu); return; }  /* 004efb42 JE 0x4efb5e */
    c->eip = 0x4efb42u; recomp_jump(c, 0x4efb44u); return;
}
__attribute__((noinline)) void fn_004efb44(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 004efb44 MOV ECX,dword ptr [ESI] */
    {   /* 004efb46 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004efb47 MOV ECX,EDI */
    {   /* 004efb49 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efb4eu);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x4efb49u; recomp_jump(c, 0x4efb4eu); return;
}
__attribute__((noinline)) void fn_004efb4e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 004efb4e MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 004efb51 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efb53u; recomp_jump(c, 0x4efb57u); return; }  /* 004efb53 JE 0x4efb57 */
    c->eip = 0x4efb53u; recomp_jump(c, 0x4efb55u); return;
}
__attribute__((noinline)) void fn_004efb55(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004efb55 MOV EDI,EAX */
    c->eip = 0x4efb55u; recomp_jump(c, 0x4efb57u); return;
}
__attribute__((noinline)) void fn_004efb57(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004efb57 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 004efb5a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4efb5cu; recomp_jump(c, 0x4efb38u); return; }  /* 004efb5c JNE 0x4efb38 */
    c->eip = 0x4efb5cu; recomp_jump(c, 0x4efb5eu); return;
}
__attribute__((noinline)) void fn_004efb5e(X86 *RECOMP_CTX c) {
    {   /* 004efb5e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004efb5f MOV ECX,EBX */
    {   /* 004efb61 CALL 0x464d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efb66u);
        recomp_call(c, 0x464d10u);
    }
    c->eip = 0x4efb61u; recomp_jump(c, 0x4efb66u); return;
}
__attribute__((noinline)) void fn_004efb66(X86 *RECOMP_CTX c) {
    {   /* 004efb66 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004efb67 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4efb67u; recomp_jump(c, 0x4efb68u); return;
}
__attribute__((noinline)) void fn_004efb68(X86 *RECOMP_CTX c) {
    {   /* 004efb68 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004efb69 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004efb6a RET 0x4 */
}
__attribute__((noinline)) void fn_004efb70(X86 *RECOMP_CTX c) {
    {   /* 004efb70 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[1] + 0x30u));  /* 004efb71 MOV EAX,dword ptr [ECX + 0x30] */
    {   /* 004efb74 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004efb76 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[1] + 0x2cu);  /* 004efb77 LEA EBX,dword ptr [ECX + 0x2c] */
    wr8((c->r[4] + 0x7u), (uint8_t)(0x0u));  /* 004efb7a MOV byte ptr [ESP + 0x7],0x0 */
    if (!c->eflags_zf) { c->eip = 0x4efb7fu; recomp_jump(c, 0x4efb94u); return; }  /* 004efb7f JNE 0x4efb94 */
    c->eip = 0x4efb7fu; recomp_jump(c, 0x4efb81u); return;
}
__attribute__((noinline)) void fn_004efb81(X86 *RECOMP_CTX c) {
    {   /* 004efb81 CMP dword ptr [EBX],0x0 */
        uint32_t ad_ = c->r[3];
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
    if (!c->eflags_zf) { c->eip = 0x4efb84u; recomp_jump(c, 0x4efb94u); return; }  /* 004efb84 JNE 0x4efb94 */
    c->eip = 0x4efb84u; recomp_jump(c, 0x4efb86u); return;
}
__attribute__((noinline)) void fn_004efb86(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x7u), (uint8_t)(0x1u));  /* 004efb86 MOV byte ptr [ESP + 0x7],0x1 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x7u))) & 0xffu);  /* 004efb8b MOV AL,byte ptr [ESP + 0x7] */
    {   /* 004efb8f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004efb90 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004efb91 RET 0x4 */
}
__attribute__((noinline)) void fn_004efb94(X86 *RECOMP_CTX c) {
    {   /* 004efb94 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 004efb95 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 004efb99 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efb9bu; recomp_jump(c, 0x4efc83u); return; }  /* 004efb9b JE 0x4efc83 */
    c->eip = 0x4efb9bu; recomp_jump(c, 0x4efba1u); return;
}
__attribute__((noinline)) void fn_004efba1(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd8((c->r[6] + 0x4u)));  /* 004efba1 MOVZX EAX,byte ptr [ESI + 0x4] */
    {   /* 004efba5 ADD EAX,-0x30 */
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
    {   /* 004efba8 CMP EAX,0x5 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x4efbabu; recomp_jump(c, 0x4efc83u); return; }  /* 004efbab JA 0x4efc83 */
    c->eip = 0x4efbabu; recomp_jump(c, 0x4efbb1u); return;
}
__attribute__((noinline)) void fn_004efbb1(X86 *RECOMP_CTX c) {
    {   /* 004efbb1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efbb2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efbb3 JMP dword ptr [EAX*0x4 + 0x4efc90] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x4efc90u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_004efbba(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004efbba MOV ECX,ESI */
    {   /* 004efbbc CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efbc1u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x4efbbcu; recomp_jump(c, 0x4efbc1u); return;
}
__attribute__((noinline)) void fn_004efbc1(X86 *RECOMP_CTX c) {
    {   /* 004efbc1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efbc3u; recomp_jump(c, 0x4efbceu); return; }  /* 004efbc3 JE 0x4efbce */
    c->eip = 0x4efbc3u; recomp_jump(c, 0x4efbc5u); return;
}
__attribute__((noinline)) void fn_004efbc5(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0xcu));  /* 004efbc5 MOV EDI,dword ptr [ESI + 0xc] */
    {   /* 004efbc8 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004efbca XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4efbccu; recomp_jump(c, 0x4efc40u); return;  /* 004efbcc JMP 0x4efc40 */
}
__attribute__((noinline)) void fn_004efbce(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004efbce MOV ECX,ESI */
    {   /* 004efbd0 CALL 0x4c1220 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efbd5u);
        recomp_call(c, 0x4c1220u);
    }
    c->eip = 0x4efbd0u; recomp_jump(c, 0x4efbd5u); return;
}
__attribute__((noinline)) void fn_004efbd5(X86 *RECOMP_CTX c) {
    {   /* 004efbd5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efbd7u; recomp_jump(c, 0x4efc81u); return; }  /* 004efbd7 JE 0x4efc81 */
    c->eip = 0x4efbd7u; recomp_jump(c, 0x4efbddu); return;
}
__attribute__((noinline)) void fn_004efbdd(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[0] + 0xcu));  /* 004efbdd MOV EBP,dword ptr [EAX + 0xc] */
    c->r[1] = c->r[6];  /* 004efbe0 MOV ECX,ESI */
    {   /* 004efbe2 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004efbe4 CALL 0x4c09c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efbe9u);
        recomp_call(c, 0x4c09c0u);
    }
    c->eip = 0x4efbe4u; recomp_jump(c, 0x4efbe9u); return;
}
__attribute__((noinline)) void fn_004efbe9(X86 *RECOMP_CTX c) {
    {   /* 004efbe9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004efbea MOV ECX,ESI */
    {   /* 004efbec CALL 0x4c09a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efbf1u);
        recomp_call(c, 0x4c09a0u);
    }
    c->eip = 0x4efbecu; recomp_jump(c, 0x4efbf1u); return;
}
__attribute__((noinline)) void fn_004efbf1(X86 *RECOMP_CTX c) {
    {   /* 004efbf1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efbf2 CALL 0x4e5570 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efbf7u);
        recomp_call(c, 0x4e5570u);
    }
    c->eip = 0x4efbf2u; recomp_jump(c, 0x4efbf7u); return;
}
__attribute__((noinline)) void fn_004efbf7(X86 *RECOMP_CTX c) {
    {   /* 004efbf7 ADD ESP,0x8 */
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
    c->eip = 0x4efbfau; recomp_jump(c, 0x4efc40u); return;  /* 004efbfa JMP 0x4efc40 */
}
__attribute__((noinline)) void fn_004efbfc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004efbfc MOV ECX,ESI */
    {   /* 004efbfe CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efc03u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4efbfeu; recomp_jump(c, 0x4efc03u); return;
}
__attribute__((noinline)) void fn_004efc03(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004efc03 MOV EDI,EAX */
    {   /* 004efc05 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efc07u; recomp_jump(c, 0x4efc1du); return; }  /* 004efc07 JE 0x4efc1d */
    c->eip = 0x4efc07u; recomp_jump(c, 0x4efc09u); return;
}
__attribute__((noinline)) void fn_004efc09(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004efc09 MOV ECX,EDI */
    {   /* 004efc0b CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efc10u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x4efc0bu; recomp_jump(c, 0x4efc10u); return;
}
__attribute__((noinline)) void fn_004efc10(X86 *RECOMP_CTX c) {
    {   /* 004efc10 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efc12u; recomp_jump(c, 0x4efc1du); return; }  /* 004efc12 JE 0x4efc1d */
    c->eip = 0x4efc12u; recomp_jump(c, 0x4efc14u); return;
}
__attribute__((noinline)) void fn_004efc14(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0xcu));  /* 004efc14 MOV EDI,dword ptr [EDI + 0xc] */
    {   /* 004efc17 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004efc19 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4efc1bu; recomp_jump(c, 0x4efc40u); return;  /* 004efc1b JMP 0x4efc40 */
}
__attribute__((noinline)) void fn_004efc1d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004efc1d MOV ECX,ESI */
    {   /* 004efc1f CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efc24u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x4efc1fu; recomp_jump(c, 0x4efc24u); return;
}
__attribute__((noinline)) void fn_004efc24(X86 *RECOMP_CTX c) {
    {   /* 004efc24 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efc26u; recomp_jump(c, 0x4efc81u); return; }  /* 004efc26 JE 0x4efc81 */
    c->eip = 0x4efc26u; recomp_jump(c, 0x4efc28u); return;
}
__attribute__((noinline)) void fn_004efc28(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[0] + 0xcu));  /* 004efc28 MOV EBP,dword ptr [EAX + 0xc] */
    c->r[0] = rd32(c->r[6]);  /* 004efc2b MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004efc2d MOV ECX,ESI */
    {   /* 004efc2f XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004efc31 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x4efc37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4efc31u; recomp_jump(c, 0x4efc37u); return;
}
__attribute__((noinline)) void fn_004efc37(X86 *RECOMP_CTX c) {
    {   /* 004efc37 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efc38 CALL 0x4e5580 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efc3du);
        recomp_call(c, 0x4e5580u);
    }
    c->eip = 0x4efc38u; recomp_jump(c, 0x4efc3du); return;
}
__attribute__((noinline)) void fn_004efc3d(X86 *RECOMP_CTX c) {
    {   /* 004efc3d ADD ESP,0x4 */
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
    c->eip = 0x4efc3du; recomp_jump(c, 0x4efc40u); return;
}
__attribute__((noinline)) void fn_004efc40(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 004efc40 MOV ECX,EBX */
    {   /* 004efc42 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efc44u; recomp_jump(c, 0x4efc81u); return; }  /* 004efc44 JE 0x4efc81 */
    c->eip = 0x4efc44u; recomp_jump(c, 0x4efc46u); return;
}
__attribute__((noinline)) void fn_004efc46(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 004efc46 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 004efc49 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4efc4bu; recomp_jump(c, 0x4efc52u); return; }  /* 004efc4b JNE 0x4efc52 */
    c->eip = 0x4efc4bu; recomp_jump(c, 0x4efc4du); return;
}
__attribute__((noinline)) void fn_004efc4d(X86 *RECOMP_CTX c) {
    {   /* 004efc4d CMP dword ptr [ECX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x4efc50u; recomp_jump(c, 0x4efc81u); return; }  /* 004efc50 JE 0x4efc81 */
    c->eip = 0x4efc50u; recomp_jump(c, 0x4efc52u); return;
}
__attribute__((noinline)) void fn_004efc52(X86 *RECOMP_CTX c) {
    {   /* 004efc52 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32(c->r[1]);  /* 004efc54 MOV ECX,dword ptr [ECX] */
    if (c->eflags_zf) { c->eip = 0x4efc56u; recomp_jump(c, 0x4efc5cu); return; }  /* 004efc56 JE 0x4efc5c */
    c->eip = 0x4efc56u; recomp_jump(c, 0x4efc58u); return;
}
__attribute__((noinline)) void fn_004efc58(X86 *RECOMP_CTX c) {
    {   /* 004efc58 CMP dword ptr [ECX],EDI */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd32(ad_), b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4efc5au; recomp_jump(c, 0x4efc68u); return;  /* 004efc5a JMP 0x4efc68 */
}
__attribute__((noinline)) void fn_004efc5c(X86 *RECOMP_CTX c) {
    {   /* 004efc5c TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efc5eu; recomp_jump(c, 0x4efc6au); return; }  /* 004efc5e JE 0x4efc6a */
    c->eip = 0x4efc5eu; recomp_jump(c, 0x4efc60u); return;
}
__attribute__((noinline)) void fn_004efc60(X86 *RECOMP_CTX c) {
    {   /* 004efc60 CMP dword ptr [ECX + 0x4],EBP */
        uint32_t ad_ = (c->r[1] + 0x4u);
        uint32_t a_ = rd32(ad_), b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4efc63u; recomp_jump(c, 0x4efc6au); return; }  /* 004efc63 JNE 0x4efc6a */
    c->eip = 0x4efc63u; recomp_jump(c, 0x4efc65u); return;
}
__attribute__((noinline)) void fn_004efc65(X86 *RECOMP_CTX c) {
    {   /* 004efc65 CMP dword ptr [ECX + 0x8],EAX */
        uint32_t ad_ = (c->r[1] + 0x8u);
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
    c->eip = 0x4efc65u; recomp_jump(c, 0x4efc68u); return;
}
__attribute__((noinline)) void fn_004efc68(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x4efc68u; recomp_jump(c, 0x4efc7cu); return; }  /* 004efc68 JE 0x4efc7c */
    c->eip = 0x4efc68u; recomp_jump(c, 0x4efc6au); return;
}
__attribute__((noinline)) void fn_004efc6a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[2];  /* 004efc6a MOV ECX,EDX */
    {   /* 004efc6c TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4efc6eu; recomp_jump(c, 0x4efc46u); return; }  /* 004efc6e JNE 0x4efc46 */
    c->eip = 0x4efc6eu; recomp_jump(c, 0x4efc70u); return;
}
__attribute__((noinline)) void fn_004efc70(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 004efc70 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 004efc74 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004efc75 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004efc76 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004efc77 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004efc78 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004efc79 RET 0x4 */
}
__attribute__((noinline)) void fn_004efc7c(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 004efc7c MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x4efc7cu; recomp_jump(c, 0x4efc81u); return;
}
__attribute__((noinline)) void fn_004efc81(X86 *RECOMP_CTX c) {
    {   /* 004efc81 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004efc82 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x4efc82u; recomp_jump(c, 0x4efc83u); return;
}
__attribute__((noinline)) void fn_004efc83(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xbu))) & 0xffu);  /* 004efc83 MOV AL,byte ptr [ESP + 0xb] */
    {   /* 004efc87 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004efc88 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004efc89 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004efc8a RET 0x4 */
}
__attribute__((noinline)) void fn_004efcb0(X86 *RECOMP_CTX c) {
    {   /* 004efcb0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efcb2 PUSH 0x97be4e */
        uint32_t v_ = 0x97be4eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004efcb7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004efcbd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004efcbe MOV dword ptr FS:[0x0],ESP */
    {   /* 004efcc5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efcc6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efcc7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efcc8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004efcc9 MOV ESI,ECX */
    {   /* 004efccb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 004efccc MOV dword ptr [ESP + 0x10],ESI */
    {   /* 004efcd0 CALL 0x466120 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efcd5u);
        recomp_call(c, 0x466120u);
    }
    c->eip = 0x4efcd0u; recomp_jump(c, 0x4efcd5u); return;
}
__attribute__((noinline)) void fn_004efcd5(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x18u);  /* 004efcd5 LEA EDI,dword ptr [ESI + 0x18] */
    {   /* 004efcd8 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[7];  /* 004efcda MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 004efcdc MOV dword ptr [ESP + 0x1c],EBP */
    {   /* 004efce0 CALL 0x469800 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efce5u);
        recomp_call(c, 0x469800u);
    }
    c->eip = 0x4efce0u; recomp_jump(c, 0x4efce5u); return;
}
__attribute__((noinline)) void fn_004efce5(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[6] + 0x24u);  /* 004efce5 LEA EBX,dword ptr [ESI + 0x24] */
    c->r[1] = c->r[3];  /* 004efce8 MOV ECX,EBX */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x1u));  /* 004efcea MOV byte ptr [ESP + 0x1c],0x1 */
    {   /* 004efcef CALL 0x464260 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efcf4u);
        recomp_call(c, 0x464260u);
    }
    c->eip = 0x4efcefu; recomp_jump(c, 0x4efcf4u); return;
}
__attribute__((noinline)) void fn_004efcf4(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa058acu));  /* 004efcf4 MOV dword ptr [ESI],0xa058ac */
    wr32(c->r[7], (uint32_t)(0xa0588cu));  /* 004efcfa MOV dword ptr [EDI],0xa0588c */
    wr32(c->r[3], (uint32_t)(0xa05874u));  /* 004efd00 MOV dword ptr [EBX],0xa05874 */
    wr32((c->r[6] + 0x2cu), (uint32_t)(c->r[5]));  /* 004efd06 MOV dword ptr [ESI + 0x2c],EBP */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[5]));  /* 004efd09 MOV dword ptr [ESI + 0x30],EBP */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[5]));  /* 004efd0c MOV dword ptr [ESI + 0x34],EBP */
    wr16((c->r[6] + 0x38u), (uint16_t)((uint16_t)c->r[5]));  /* 004efd0f MOV word ptr [ESI + 0x38],BP */
    wr16((c->r[6] + 0x3au), (uint16_t)((uint16_t)c->r[5]));  /* 004efd13 MOV word ptr [ESI + 0x3a],BP */
    {   /* 004efd17 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004efd19 MOV ECX,ESI */
    wr8((c->r[4] + 0x20u), (uint8_t)(0x2u));  /* 004efd1b MOV byte ptr [ESP + 0x20],0x2 */
    wr8((c->r[6] + 0x4u), (uint8_t)(0x3fu));  /* 004efd20 MOV byte ptr [ESI + 0x4],0x3f */
    {   /* 004efd24 CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efd29u);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x4efd24u; recomp_jump(c, 0x4efd29u); return;
}
__attribute__((noinline)) void fn_004efd29(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004efd29 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 004efd2d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 004efd2e MOV EAX,ESI */
    {   /* 004efd30 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004efd31 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004efd32 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004efd33 MOV dword ptr FS:[0x0],ECX */
    {   /* 004efd3a ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004efd3d RET */
}
__attribute__((noinline)) void fn_004efd40(X86 *RECOMP_CTX c) {
    {   /* 004efd40 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efd42 PUSH 0x97be9a */
        uint32_t v_ = 0x97be9au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004efd47 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004efd4d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004efd4e MOV dword ptr FS:[0x0],ESP */
    {   /* 004efd55 SUB ESP,0x8 */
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
    {   /* 004efd58 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004efd59 MOV ESI,ECX */
    {   /* 004efd5b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x18u);  /* 004efd5c LEA EDI,dword ptr [ESI + 0x18] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 004efd5f MOV dword ptr [ESP + 0xc],ESI */
    wr32(c->r[6], (uint32_t)(0xa058acu));  /* 004efd63 MOV dword ptr [ESI],0xa058ac */
    wr32(c->r[7], (uint32_t)(0xa0588cu));  /* 004efd69 MOV dword ptr [EDI],0xa0588c */
    wr32((c->r[6] + 0x24u), (uint32_t)(0xa05874u));  /* 004efd6f MOV dword ptr [ESI + 0x24],0xa05874 */
    wr32((c->r[4] + 0x18u), (uint32_t)(0x2u));  /* 004efd76 MOV dword ptr [ESP + 0x18],0x2 */
    {   /* 004efd7e CALL 0x4ef950 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efd83u);
        recomp_call(c, 0x4ef950u);
    }
    c->eip = 0x4efd7eu; recomp_jump(c, 0x4efd83u); return;
}
__attribute__((noinline)) void fn_004efd83(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004efd83 MOV ECX,ESI */
    {   /* 004efd85 CALL 0x465820 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efd8au);
        recomp_call(c, 0x465820u);
    }
    c->eip = 0x4efd85u; recomp_jump(c, 0x4efd8au); return;
}
__attribute__((noinline)) void fn_004efd8a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 004efd8a MOV EAX,dword ptr [ESI + 0x34] */
    {   /* 004efd8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efd8e CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efd93u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4efd8eu; recomp_jump(c, 0x4efd93u); return;
}
__attribute__((noinline)) void fn_004efd93(X86 *RECOMP_CTX c) {
    {   /* 004efd93 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004efd95 ADD ESP,0x4 */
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
    c->r[1] = c->r[7];  /* 004efd98 MOV ECX,EDI */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[0]));  /* 004efd9a MOV dword ptr [ESI + 0x34],EAX */
    wr16((c->r[6] + 0x3au), (uint16_t)((uint16_t)c->r[0]));  /* 004efd9d MOV word ptr [ESI + 0x3a],AX */
    wr16((c->r[6] + 0x38u), (uint16_t)((uint16_t)c->r[0]));  /* 004efda1 MOV word ptr [ESI + 0x38],AX */
    wr8((c->r[4] + 0x18u), (uint8_t)((uint8_t)c->r[0]));  /* 004efda5 MOV byte ptr [ESP + 0x18],AL */
    {   /* 004efda9 CALL 0x469860 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efdaeu);
        recomp_call(c, 0x469860u);
    }
    c->eip = 0x4efda9u; recomp_jump(c, 0x4efdaeu); return;
}
__attribute__((noinline)) void fn_004efdae(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004efdae MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(0xffffffffu));  /* 004efdb0 MOV dword ptr [ESP + 0x18],0xffffffff */
    {   /* 004efdb8 CALL 0x465dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efdbdu);
        recomp_call(c, 0x465dd0u);
    }
    c->eip = 0x4efdb8u; recomp_jump(c, 0x4efdbdu); return;
}
__attribute__((noinline)) void fn_004efdbd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004efdbd MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004efdc1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004efdc2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004efdc3 MOV dword ptr FS:[0x0],ECX */
    {   /* 004efdca ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004efdcd RET */
}
__attribute__((noinline)) void fn_004efdd0(X86 *RECOMP_CTX c) {
    {   /* 004efdd0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004efdd1 MOV ESI,ECX */
    {   /* 004efdd3 CALL 0x4efd40 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efdd8u);
        recomp_call(c, 0x4efd40u);
    }
    c->eip = 0x4efdd3u; recomp_jump(c, 0x4efdd8u); return;
}
__attribute__((noinline)) void fn_004efdd8(X86 *RECOMP_CTX c) {
    {   /* 004efdd8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4efdddu; recomp_jump(c, 0x4efde8u); return; }  /* 004efddd JE 0x4efde8 */
    c->eip = 0x4efdddu; recomp_jump(c, 0x4efddfu); return;
}
__attribute__((noinline)) void fn_004efddf(X86 *RECOMP_CTX c) {
    {   /* 004efddf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efde0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efde5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4efde0u; recomp_jump(c, 0x4efde5u); return;
}
__attribute__((noinline)) void fn_004efde5(X86 *RECOMP_CTX c) {
    {   /* 004efde5 ADD ESP,0x4 */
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
    c->eip = 0x4efde5u; recomp_jump(c, 0x4efde8u); return;
}
__attribute__((noinline)) void fn_004efde8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004efde8 MOV EAX,ESI */
    {   /* 004efdea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004efdeb RET 0x4 */
}
__attribute__((noinline)) void fn_004efdf0(X86 *RECOMP_CTX c) {
    {   /* 004efdf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004efdf1 MOV ESI,dword ptr [ESP + 0x8] */
    c->r[6] = imul2_32_f(c, c->r[6], rd32((c->r[4] + 0xcu)));  /* 004efdf5 IMUL ESI,dword ptr [ESP + 0xc] */
    {   /* 004efdfa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efdfb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efdfd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 004efdfe MOV ECX,0xaae940 */
    {   /* 004efe03 CALL 0x401db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efe08u);
        recomp_call(c, 0x401db0u);
    }
    c->eip = 0x4efe03u; recomp_jump(c, 0x4efe08u); return;
}
__attribute__((noinline)) void fn_004efe08(X86 *RECOMP_CTX c) {
    c->r[2] = c->r[0];  /* 004efe08 MOV EDX,EAX */
    c->r[1] = c->r[6];  /* 004efe0a MOV ECX,ESI */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 004efe0c SHR ECX,0x2 */
    {   /* 004efe0f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[2];  /* 004efe11 MOV EDI,EDX */
    rep_stosd(c);  /* 004efe13 STOSD.REP */
    c->r[1] = c->r[6];  /* 004efe15 MOV ECX,ESI */
    {   /* 004efe17 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 004efe1a STOSB.REP */
    {   /* 004efe1c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[2];  /* 004efe1d MOV EAX,EDX */
    {   /* 004efe1f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004efe20 RET */
}
__attribute__((noinline)) void fn_004efe30(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 004efe30 MOV EAX,ECX */
    {   /* 004efe32 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = c->r[0];  /* 004efe34 MOV EDX,EAX */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 004efe36 MOV dword ptr [EDX],ECX */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 004efe38 MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 004efe3b MOV dword ptr [EDX + 0x8],ECX */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[1]));  /* 004efe3e MOV dword ptr [EDX + 0xc],ECX */
    wr32((c->r[2] + 0x10u), (uint32_t)(c->r[1]));  /* 004efe41 MOV dword ptr [EDX + 0x10],ECX */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 004efe44 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[1]));  /* 004efe46 MOV dword ptr [EAX + 0x10],ECX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004efe49 RET */
}
__attribute__((noinline)) void fn_004efe50(X86 *RECOMP_CTX c) {
    {   /* 004efe50 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xadb8a4u, (uint32_t)(c->r[0]));  /* 004efe52 MOV dword ptr [0xadb8a4],EAX */
    wr32(0xab5900u, (uint32_t)(0xffffffffu));  /* 004efe57 MOV dword ptr [0xab5900],0xffffffff */
    wr32(0xadb8a8u, (uint32_t)(c->r[0]));  /* 004efe61 MOV dword ptr [0xadb8a8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004efe66 RET */
}
__attribute__((noinline)) void fn_004efe70(X86 *RECOMP_CTX c) {
    {   /* 004efe70 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[1] + 0x18u);  /* 004efe72 LEA EDX,dword ptr [ECX + 0x18] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 004efe75 MOV dword ptr [EDX],EAX */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[0]));  /* 004efe77 MOV dword ptr [EDX + 0x4],EAX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 004efe7a MOV dword ptr [EDX + 0x8],EAX */
    wr32((c->r[2] + 0xcu), (uint32_t)(c->r[0]));  /* 004efe7d MOV dword ptr [EDX + 0xc],EAX */
    wr32((c->r[2] + 0x10u), (uint32_t)(c->r[0]));  /* 004efe80 MOV dword ptr [EDX + 0x10],EAX */
    wr32((c->r[1] + 0x30u), (uint32_t)(c->r[0]));  /* 004efe83 MOV dword ptr [ECX + 0x30],EAX */
    wr32((c->r[1] + 0x2cu), (uint32_t)(c->r[0]));  /* 004efe86 MOV dword ptr [ECX + 0x2c],EAX */
    wr8(0xadb894u, (uint8_t)((uint8_t)c->r[0]));  /* 004efe89 MOV byte ptr [0xadb894],AL */
    wr32((c->r[1] + 0x34u), (uint32_t)(c->r[0]));  /* 004efe8e MOV dword ptr [ECX + 0x34],EAX */
    wr32((c->r[1] + 0x38u), (uint32_t)(c->r[0]));  /* 004efe91 MOV dword ptr [ECX + 0x38],EAX */
    wr32((c->r[1] + 0x3cu), (uint32_t)(c->r[0]));  /* 004efe94 MOV dword ptr [ECX + 0x3c],EAX */
    wr8((c->r[1] + 0x4u), (uint8_t)(0xdu));  /* 004efe97 MOV byte ptr [ECX + 0x4],0xd */
    c->eip = 0x4efe9bu; recomp_jump(c, 0x465810u); return;  /* 004efe9b JMP 0x465810 */
}
__attribute__((noinline)) void fn_004efea0(X86 *RECOMP_CTX c) {
    {   /* 004efea0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004efea1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 004efea3 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 004efea6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efea7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 004efea8 MOV ECX,0xaae940 */
    {   /* 004efead CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efeb2u);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x4efeadu; recomp_jump(c, 0x4efeb2u); return;
}
__attribute__((noinline)) void fn_004efeb2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 004efeb2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 004efeb6 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x30u), (uint32_t)(0x0u));  /* 004efeb8 MOV dword ptr [ESI + 0x30],0x0 */
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[7]));  /* 004efebf MOV dword ptr [ESI + 0x20],EDI */
    if (c->eflags_zf) { c->eip = 0x4efec2u; recomp_jump(c, 0x4eff03u); return; }  /* 004efec2 JE 0x4eff03 */
    c->eip = 0x4efec2u; recomp_jump(c, 0x4efec4u); return;
}
__attribute__((noinline)) void fn_004efec4(X86 *RECOMP_CTX c) {
    {   /* 004efec4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efec5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004efec7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 004efec8 MOV ECX,0xaae940 */
    {   /* 004efecd CALL 0x401db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efed2u);
        recomp_call(c, 0x401db0u);
    }
    c->eip = 0x4efecdu; recomp_jump(c, 0x4efed2u); return;
}
__attribute__((noinline)) void fn_004efed2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004efed2 MOV ECX,EDI */
    c->r[3] = c->r[1];  /* 004efed4 MOV EBX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 004efed6 SHR ECX,0x2 */
    c->r[2] = c->r[0];  /* 004efed9 MOV EDX,EAX */
    {   /* 004efedb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[2];  /* 004efedd MOV EDI,EDX */
    rep_stosd(c);  /* 004efedf STOSD.REP */
    c->r[1] = c->r[3];  /* 004efee1 MOV ECX,EBX */
    {   /* 004efee3 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 004efee6 STOSB.REP */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 004efee8 MOV ECX,dword ptr [ESI + 0x20] */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[2]));  /* 004efeeb MOV dword ptr [ESI + 0x30],EDX */
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004efeee MOV ESI,dword ptr [ESP + 0x14] */
    c->r[7] = c->r[2];  /* 004efef2 MOV EDI,EDX */
    c->r[2] = c->r[1];  /* 004efef4 MOV EDX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 004efef6 SHR ECX,0x2 */
    rep_movsd(c);  /* 004efef9 MOVSD.REP */
    c->r[1] = c->r[2];  /* 004efefb MOV ECX,EDX */
    {   /* 004efefd AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 004eff00 MOVSB.REP */
    {   /* 004eff02 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x4eff02u; recomp_jump(c, 0x4eff03u); return;
}
__attribute__((noinline)) void fn_004eff03(X86 *RECOMP_CTX c) {
    {   /* 004eff03 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004eff04 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004eff05 RET 0x8 */
}
__attribute__((noinline)) void fn_004eff10(X86 *RECOMP_CTX c) {
    {   /* 004eff10 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004eff11 MOV ESI,ECX */
    {   /* 004eff13 CALL 0x465060 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eff18u);
        recomp_call(c, 0x465060u);
    }
    c->eip = 0x4eff13u; recomp_jump(c, 0x4eff18u); return;
}
__attribute__((noinline)) void fn_004eff18(X86 *RECOMP_CTX c) {
    {   /* 004eff18 PUSH 0x14 */
        uint32_t v_ = 0x14u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + 0x18u);  /* 004eff1a LEA EAX,dword ptr [ESI + 0x18] */
    {   /* 004eff1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eff1e PUSH 0x52484353 */
        uint32_t v_ = 0x52484353u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eff23 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eff28u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4eff23u; recomp_jump(c, 0x4eff28u); return;
}
__attribute__((noinline)) void fn_004eff28(X86 *RECOMP_CTX c) {
    {   /* 004eff28 ADD ESP,0xc */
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
    c->r[1] = c->r[6];  /* 004eff2b MOV ECX,ESI */
    {   /* 004eff2d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4eff2eu; recomp_jump(c, 0x4650c0u); return;  /* 004eff2e JMP 0x4650c0 */
}
__attribute__((noinline)) void fn_004eff40(X86 *RECOMP_CTX c) {
    {   /* 004eff40 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 004eff41 MOV EBP,ECX */
    c->r[0] = rd32((c->r[5] + 0x2cu));  /* 004eff43 MOV EAX,dword ptr [EBP + 0x2c] */
    {   /* 004eff46 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eff48u; recomp_jump(c, 0x4eff55u); return; }  /* 004eff48 JE 0x4eff55 */
    c->eip = 0x4eff48u; recomp_jump(c, 0x4eff4au); return;
}
__attribute__((noinline)) void fn_004eff4a(X86 *RECOMP_CTX c) {
    {   /* 004eff4a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 004eff4b MOV ECX,0xaae940 */
    {   /* 004eff50 CALL 0x401dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eff55u);
        recomp_call(c, 0x401dd0u);
    }
    c->eip = 0x4eff50u; recomp_jump(c, 0x4eff55u); return;
}
__attribute__((noinline)) void fn_004eff55(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 004eff55 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 004eff59 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4eff5bu; recomp_jump(c, 0x4effb4u); return; }  /* 004eff5b JE 0x4effb4 */
    c->eip = 0x4eff5bu; recomp_jump(c, 0x4eff5du); return;
}
__attribute__((noinline)) void fn_004eff5d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x1u);  /* 004eff5d LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x4eff5du; recomp_jump(c, 0x4eff60u); return;
}
__attribute__((noinline)) void fn_004eff60(X86 *RECOMP_CTX c) {
L_004eff60: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 004eff60 MOV CL,byte ptr [EAX] */
    {   /* 004eff62 INC EAX */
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
    {   /* 004eff63 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x004eff60u); }  /* 004eff65 JNE 0x4eff60 */
    c->eip = 0x4eff65u; recomp_jump(c, 0x4eff67u); return;
}
__attribute__((noinline)) void fn_004eff67(X86 *RECOMP_CTX c) {
    {   /* 004eff67 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eff68 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eff69 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004eff6a SUB EAX,EDX */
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
    c->r[3] = c->r[0];  /* 004eff6c MOV EBX,EAX */
    {   /* 004eff6e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[3] + 0x1u);  /* 004eff70 LEA EDI,dword ptr [EBX + 0x1] */
    {   /* 004eff73 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xaae940u;  /* 004eff74 MOV ECX,0xaae940 */
    {   /* 004eff79 CALL 0x401db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4eff7eu);
        recomp_call(c, 0x401db0u);
    }
    c->eip = 0x4eff79u; recomp_jump(c, 0x4eff7eu); return;
}
__attribute__((noinline)) void fn_004eff7e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004eff7e MOV ECX,EDI */
    c->r[6] = c->r[1];  /* 004eff80 MOV ESI,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 004eff82 SHR ECX,0x2 */
    c->r[2] = c->r[0];  /* 004eff85 MOV EDX,EAX */
    {   /* 004eff87 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[2];  /* 004eff89 MOV EDI,EDX */
    rep_stosd(c);  /* 004eff8b STOSD.REP */
    c->r[1] = c->r[6];  /* 004eff8d MOV ECX,ESI */
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 004eff8f MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 004eff93 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 004eff96 STOSB.REP */
    c->r[1] = c->r[3];  /* 004eff98 MOV ECX,EBX */
    c->r[0] = c->r[1];  /* 004eff9a MOV EAX,ECX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 004eff9c SHR ECX,0x2 */
    wr32((c->r[5] + 0x2cu), (uint32_t)(c->r[2]));  /* 004eff9f MOV dword ptr [EBP + 0x2c],EDX */
    c->r[7] = c->r[2];  /* 004effa2 MOV EDI,EDX */
    rep_movsd(c);  /* 004effa4 MOVSD.REP */
    c->r[1] = c->r[0];  /* 004effa6 MOV ECX,EAX */
    {   /* 004effa8 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_movsb(c);  /* 004effab MOVSB.REP */
    {   /* 004effad POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004effae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004effaf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004effb0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004effb1 RET 0x4 */
}
__attribute__((noinline)) void fn_004effb4(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x2cu), (uint32_t)(0x0u));  /* 004effb4 MOV dword ptr [EBP + 0x2c],0x0 */
    {   /* 004effbb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004effbc RET 0x4 */
}
__attribute__((noinline)) void fn_004effc0(X86 *RECOMP_CTX c) {
    {   /* 004effc0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 004effc1 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 004effc5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4effc7u; recomp_jump(c, 0x4efff7u); return; }  /* 004effc7 JE 0x4efff7 */
    c->eip = 0x4effc7u; recomp_jump(c, 0x4effc9u); return;
}
__attribute__((noinline)) void fn_004effc9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004effc9 MOV ECX,ESI */
    {   /* 004effcb CALL 0x41d430 */
        c->r[4] -= 4; wr32(c->r[4], 0x4effd0u);
        recomp_call(c, 0x41d430u);
    }
    c->eip = 0x4effcbu; recomp_jump(c, 0x4effd0u); return;
}
__attribute__((noinline)) void fn_004effd0(X86 *RECOMP_CTX c) {
    {   /* 004effd0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4effd2u; recomp_jump(c, 0x4efff7u); return; }  /* 004effd2 JE 0x4efff7 */
    c->eip = 0x4effd2u; recomp_jump(c, 0x4effd4u); return;
}
__attribute__((noinline)) void fn_004effd4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004effd4 MOV ECX,ESI */
    {   /* 004effd6 CALL 0x41d430 */
        c->r[4] -= 4; wr32(c->r[4], 0x4effdbu);
        recomp_call(c, 0x41d430u);
    }
    c->eip = 0x4effd6u; recomp_jump(c, 0x4effdbu); return;
}
__attribute__((noinline)) void fn_004effdb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 004effdb MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 004effde TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4effe0u; recomp_jump(c, 0x4efff7u); return; }  /* 004effe0 JNE 0x4efff7 */
    c->eip = 0x4effe0u; recomp_jump(c, 0x4effe2u); return;
}
__attribute__((noinline)) void fn_004effe2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 004effe2 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32(c->r[0]);  /* 004effe6 MOV EDX,dword ptr [EAX] */
    {   /* 004effe8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004effe9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004effea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004effeb CALL 0x50c220 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efff0u);
        recomp_call(c, 0x50c220u);
    }
    c->eip = 0x4effebu; recomp_jump(c, 0x4efff0u); return;
}
__attribute__((noinline)) void fn_004efff0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004efff0 MOV ECX,EAX */
    {   /* 004efff2 CALL 0x50d170 */
        c->r[4] -= 4; wr32(c->r[4], 0x4efff7u);
        recomp_call(c, 0x50d170u);
    }
    c->eip = 0x4efff2u; recomp_jump(c, 0x4efff7u); return;
}
__attribute__((noinline)) void fn_004efff7(X86 *RECOMP_CTX c) {
    {   /* 004efff7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004efff8 RET */
}
bool unit_004ec0e9(X86* c, uint32_t va) {
    switch (va) {
    case 0x4ec0e9: fn_004ec0e9(c); return true;
    case 0x4ec0eb: fn_004ec0eb(c); return true;
    case 0x4ec0f0: fn_004ec0f0(c); return true;
    case 0x4ec10c: fn_004ec10c(c); return true;
    case 0x4ec114: fn_004ec114(c); return true;
    case 0x4ec11e: fn_004ec11e(c); return true;
    case 0x4ec130: fn_004ec130(c); return true;
    case 0x4ec133: fn_004ec133(c); return true;
    case 0x4ec140: fn_004ec140(c); return true;
    case 0x4ec15d: fn_004ec15d(c); return true;
    case 0x4ec167: fn_004ec167(c); return true;
    case 0x4ec16f: fn_004ec16f(c); return true;
    case 0x4ec17c: fn_004ec17c(c); return true;
    case 0x4ec187: fn_004ec187(c); return true;
    case 0x4ec194: fn_004ec194(c); return true;
    case 0x4ec1ba: fn_004ec1ba(c); return true;
    case 0x4ec1cb: fn_004ec1cb(c); return true;
    case 0x4ec1df: fn_004ec1df(c); return true;
    case 0x4ec1e1: fn_004ec1e1(c); return true;
    case 0x4ec1f4: fn_004ec1f4(c); return true;
    case 0x4ec1f6: fn_004ec1f6(c); return true;
    case 0x4ec205: fn_004ec205(c); return true;
    case 0x4ec210: fn_004ec210(c); return true;
    case 0x4ec223: fn_004ec223(c); return true;
    case 0x4ec225: fn_004ec225(c); return true;
    case 0x4ec22f: fn_004ec22f(c); return true;
    case 0x4ec230: fn_004ec230(c); return true;
    case 0x4ec239: fn_004ec239(c); return true;
    case 0x4ec24b: fn_004ec24b(c); return true;
    case 0x4ec24e: fn_004ec24e(c); return true;
    case 0x4ec260: fn_004ec260(c); return true;
    case 0x4ec276: fn_004ec276(c); return true;
    case 0x4ec280: fn_004ec280(c); return true;
    case 0x4ec284: fn_004ec284(c); return true;
    case 0x4ec28b: fn_004ec28b(c); return true;
    case 0x4ec28f: fn_004ec28f(c); return true;
    case 0x4ec297: fn_004ec297(c); return true;
    case 0x4ec2a0: fn_004ec2a0(c); return true;
    case 0x4ec2b2: fn_004ec2b2(c); return true;
    case 0x4ec2b5: fn_004ec2b5(c); return true;
    case 0x4ec2c0: fn_004ec2c0(c); return true;
    case 0x4ec2d6: fn_004ec2d6(c); return true;
    case 0x4ec2e0: fn_004ec2e0(c); return true;
    case 0x4ec2e4: fn_004ec2e4(c); return true;
    case 0x4ec2eb: fn_004ec2eb(c); return true;
    case 0x4ec2f5: fn_004ec2f5(c); return true;
    case 0x4ec2f9: fn_004ec2f9(c); return true;
    case 0x4ec301: fn_004ec301(c); return true;
    case 0x4ec30a: fn_004ec30a(c); return true;
    case 0x4ec31c: fn_004ec31c(c); return true;
    case 0x4ec31f: fn_004ec31f(c); return true;
    case 0x4ec330: fn_004ec330(c); return true;
    case 0x4ec346: fn_004ec346(c); return true;
    case 0x4ec350: fn_004ec350(c); return true;
    case 0x4ec354: fn_004ec354(c); return true;
    case 0x4ec35b: fn_004ec35b(c); return true;
    case 0x4ec365: fn_004ec365(c); return true;
    case 0x4ec369: fn_004ec369(c); return true;
    case 0x4ec371: fn_004ec371(c); return true;
    case 0x4ec37a: fn_004ec37a(c); return true;
    case 0x4ec38c: fn_004ec38c(c); return true;
    case 0x4ec38f: fn_004ec38f(c); return true;
    case 0x4ec3a0: fn_004ec3a0(c); return true;
    case 0x4ec3b6: fn_004ec3b6(c); return true;
    case 0x4ec3c0: fn_004ec3c0(c); return true;
    case 0x4ec3c4: fn_004ec3c4(c); return true;
    case 0x4ec3ce: fn_004ec3ce(c); return true;
    case 0x4ec3d2: fn_004ec3d2(c); return true;
    case 0x4ec3da: fn_004ec3da(c); return true;
    case 0x4ec3e3: fn_004ec3e3(c); return true;
    case 0x4ec3f5: fn_004ec3f5(c); return true;
    case 0x4ec3f8: fn_004ec3f8(c); return true;
    case 0x4ec400: fn_004ec400(c); return true;
    case 0x4ec416: fn_004ec416(c); return true;
    case 0x4ec420: fn_004ec420(c); return true;
    case 0x4ec424: fn_004ec424(c); return true;
    case 0x4ec43b: fn_004ec43b(c); return true;
    case 0x4ec442: fn_004ec442(c); return true;
    case 0x4ec44c: fn_004ec44c(c); return true;
    case 0x4ec451: fn_004ec451(c); return true;
    case 0x4ec45f: fn_004ec45f(c); return true;
    case 0x4ec467: fn_004ec467(c); return true;
    case 0x4ec46d: fn_004ec46d(c); return true;
    case 0x4ec46f: fn_004ec46f(c); return true;
    case 0x4ec478: fn_004ec478(c); return true;
    case 0x4ec48a: fn_004ec48a(c); return true;
    case 0x4ec48d: fn_004ec48d(c); return true;
    case 0x4ec4b0: fn_004ec4b0(c); return true;
    case 0x4ec4c6: fn_004ec4c6(c); return true;
    case 0x4ec4d0: fn_004ec4d0(c); return true;
    case 0x4ec4d4: fn_004ec4d4(c); return true;
    case 0x4ec4db: fn_004ec4db(c); return true;
    case 0x4ec4e5: fn_004ec4e5(c); return true;
    case 0x4ec4e9: fn_004ec4e9(c); return true;
    case 0x4ec4f0: fn_004ec4f0(c); return true;
    case 0x4ec4f6: fn_004ec4f6(c); return true;
    case 0x4ec502: fn_004ec502(c); return true;
    case 0x4ec509: fn_004ec509(c); return true;
    case 0x4ec511: fn_004ec511(c); return true;
    case 0x4ec519: fn_004ec519(c); return true;
    case 0x4ec51f: fn_004ec51f(c); return true;
    case 0x4ec521: fn_004ec521(c); return true;
    case 0x4ec52a: fn_004ec52a(c); return true;
    case 0x4ec53c: fn_004ec53c(c); return true;
    case 0x4ec53f: fn_004ec53f(c); return true;
    case 0x4ec560: fn_004ec560(c); return true;
    case 0x4ec576: fn_004ec576(c); return true;
    case 0x4ec580: fn_004ec580(c); return true;
    case 0x4ec584: fn_004ec584(c); return true;
    case 0x4ec58b: fn_004ec58b(c); return true;
    case 0x4ec595: fn_004ec595(c); return true;
    case 0x4ec599: fn_004ec599(c); return true;
    case 0x4ec5a0: fn_004ec5a0(c); return true;
    case 0x4ec5a6: fn_004ec5a6(c); return true;
    case 0x4ec5b2: fn_004ec5b2(c); return true;
    case 0x4ec5b9: fn_004ec5b9(c); return true;
    case 0x4ec5c1: fn_004ec5c1(c); return true;
    case 0x4ec5c9: fn_004ec5c9(c); return true;
    case 0x4ec5cf: fn_004ec5cf(c); return true;
    case 0x4ec5d1: fn_004ec5d1(c); return true;
    case 0x4ec5da: fn_004ec5da(c); return true;
    case 0x4ec5ec: fn_004ec5ec(c); return true;
    case 0x4ec5ef: fn_004ec5ef(c); return true;
    case 0x4ec610: fn_004ec610(c); return true;
    case 0x4ec62a: fn_004ec62a(c); return true;
    case 0x4ec634: fn_004ec634(c); return true;
    case 0x4ec63c: fn_004ec63c(c); return true;
    case 0x4ec647: fn_004ec647(c); return true;
    case 0x4ec64e: fn_004ec64e(c); return true;
    case 0x4ec656: fn_004ec656(c); return true;
    case 0x4ec65d: fn_004ec65d(c); return true;
    case 0x4ec66a: fn_004ec66a(c); return true;
    case 0x4ec671: fn_004ec671(c); return true;
    case 0x4ec67c: fn_004ec67c(c); return true;
    case 0x4ec687: fn_004ec687(c); return true;
    case 0x4ec692: fn_004ec692(c); return true;
    case 0x4ec69d: fn_004ec69d(c); return true;
    case 0x4ec6a8: fn_004ec6a8(c); return true;
    case 0x4ec6b3: fn_004ec6b3(c); return true;
    case 0x4ec6be: fn_004ec6be(c); return true;
    case 0x4ec6c9: fn_004ec6c9(c); return true;
    case 0x4ec6d4: fn_004ec6d4(c); return true;
    case 0x4ec6df: fn_004ec6df(c); return true;
    case 0x4ec6ea: fn_004ec6ea(c); return true;
    case 0x4ec6f5: fn_004ec6f5(c); return true;
    case 0x4ec700: fn_004ec700(c); return true;
    case 0x4ec70b: fn_004ec70b(c); return true;
    case 0x4ec716: fn_004ec716(c); return true;
    case 0x4ec721: fn_004ec721(c); return true;
    case 0x4ec72c: fn_004ec72c(c); return true;
    case 0x4ec734: fn_004ec734(c); return true;
    case 0x4ec73c: fn_004ec73c(c); return true;
    case 0x4ec744: fn_004ec744(c); return true;
    case 0x4ec74c: fn_004ec74c(c); return true;
    case 0x4ec754: fn_004ec754(c); return true;
    case 0x4ec75c: fn_004ec75c(c); return true;
    case 0x4ec764: fn_004ec764(c); return true;
    case 0x4ec76c: fn_004ec76c(c); return true;
    case 0x4ec774: fn_004ec774(c); return true;
    case 0x4ec77c: fn_004ec77c(c); return true;
    case 0x4ec784: fn_004ec784(c); return true;
    case 0x4ec78c: fn_004ec78c(c); return true;
    case 0x4ec794: fn_004ec794(c); return true;
    case 0x4ec79c: fn_004ec79c(c); return true;
    case 0x4ec7a4: fn_004ec7a4(c); return true;
    case 0x4ec7ac: fn_004ec7ac(c); return true;
    case 0x4ec7b2: fn_004ec7b2(c); return true;
    case 0x4ec7b4: fn_004ec7b4(c); return true;
    case 0x4ec7bd: fn_004ec7bd(c); return true;
    case 0x4ec7cf: fn_004ec7cf(c); return true;
    case 0x4ec7d2: fn_004ec7d2(c); return true;
    case 0x4ec860: fn_004ec860(c); return true;
    case 0x4ec876: fn_004ec876(c); return true;
    case 0x4ec880: fn_004ec880(c); return true;
    case 0x4ec884: fn_004ec884(c); return true;
    case 0x4ec88b: fn_004ec88b(c); return true;
    case 0x4ec88f: fn_004ec88f(c); return true;
    case 0x4ec897: fn_004ec897(c); return true;
    case 0x4ec8a0: fn_004ec8a0(c); return true;
    case 0x4ec8b2: fn_004ec8b2(c); return true;
    case 0x4ec8b5: fn_004ec8b5(c); return true;
    case 0x4ec8c0: fn_004ec8c0(c); return true;
    case 0x4ec8d5: fn_004ec8d5(c); return true;
    case 0x4ec8dd: fn_004ec8dd(c); return true;
    case 0x4ec8e1: fn_004ec8e1(c); return true;
    case 0x4ec8e8: fn_004ec8e8(c); return true;
    case 0x4ec8ec: fn_004ec8ec(c); return true;
    case 0x4ec8f4: fn_004ec8f4(c); return true;
    case 0x4ec8fd: fn_004ec8fd(c); return true;
    case 0x4ec90f: fn_004ec90f(c); return true;
    case 0x4ec912: fn_004ec912(c); return true;
    case 0x4ec920: fn_004ec920(c); return true;
    case 0x4ec938: fn_004ec938(c); return true;
    case 0x4ec941: fn_004ec941(c); return true;
    case 0x4ec946: fn_004ec946(c); return true;
    case 0x4ec948: fn_004ec948(c); return true;
    case 0x4ec951: fn_004ec951(c); return true;
    case 0x4ec95b: fn_004ec95b(c); return true;
    case 0x4ec95f: fn_004ec95f(c); return true;
    case 0x4ec963: fn_004ec963(c); return true;
    case 0x4ec96c: fn_004ec96c(c); return true;
    case 0x4ec971: fn_004ec971(c); return true;
    case 0x4ec978: fn_004ec978(c); return true;
    case 0x4ec97e: fn_004ec97e(c); return true;
    case 0x4ec98b: fn_004ec98b(c); return true;
    case 0x4ec98f: fn_004ec98f(c); return true;
    case 0x4ec997: fn_004ec997(c); return true;
    case 0x4ec9a1: fn_004ec9a1(c); return true;
    case 0x4ec9b3: fn_004ec9b3(c); return true;
    case 0x4ec9b6: fn_004ec9b6(c); return true;
    case 0x4ec9c0: fn_004ec9c0(c); return true;
    case 0x4ec9d6: fn_004ec9d6(c); return true;
    case 0x4ec9e0: fn_004ec9e0(c); return true;
    case 0x4ec9e4: fn_004ec9e4(c); return true;
    case 0x4ec9ee: fn_004ec9ee(c); return true;
    case 0x4ec9f0: fn_004ec9f0(c); return true;
    case 0x4ec9f9: fn_004ec9f9(c); return true;
    case 0x4eca0b: fn_004eca0b(c); return true;
    case 0x4eca0e: fn_004eca0e(c); return true;
    case 0x4eca20: fn_004eca20(c); return true;
    case 0x4eca36: fn_004eca36(c); return true;
    case 0x4eca40: fn_004eca40(c); return true;
    case 0x4eca46: fn_004eca46(c); return true;
    case 0x4eca50: fn_004eca50(c); return true;
    case 0x4eca54: fn_004eca54(c); return true;
    case 0x4eca5e: fn_004eca5e(c); return true;
    case 0x4eca65: fn_004eca65(c); return true;
    case 0x4eca69: fn_004eca69(c); return true;
    case 0x4eca71: fn_004eca71(c); return true;
    case 0x4eca7a: fn_004eca7a(c); return true;
    case 0x4eca8c: fn_004eca8c(c); return true;
    case 0x4eca8f: fn_004eca8f(c); return true;
    case 0x4ecaa0: fn_004ecaa0(c); return true;
    case 0x4ecab6: fn_004ecab6(c); return true;
    case 0x4ecac0: fn_004ecac0(c); return true;
    case 0x4ecac4: fn_004ecac4(c); return true;
    case 0x4ecacb: fn_004ecacb(c); return true;
    case 0x4ecae1: fn_004ecae1(c); return true;
    case 0x4ecaec: fn_004ecaec(c); return true;
    case 0x4ecaf4: fn_004ecaf4(c); return true;
    case 0x4ecafd: fn_004ecafd(c); return true;
    case 0x4ecb0f: fn_004ecb0f(c); return true;
    case 0x4ecb12: fn_004ecb12(c); return true;
    case 0x4ecb20: fn_004ecb20(c); return true;
    case 0x4ecb36: fn_004ecb36(c); return true;
    case 0x4ecb40: fn_004ecb40(c); return true;
    case 0x4ecb44: fn_004ecb44(c); return true;
    case 0x4ecb4b: fn_004ecb4b(c); return true;
    case 0x4ecb4f: fn_004ecb4f(c); return true;
    case 0x4ecb57: fn_004ecb57(c); return true;
    case 0x4ecb60: fn_004ecb60(c); return true;
    case 0x4ecb72: fn_004ecb72(c); return true;
    case 0x4ecb75: fn_004ecb75(c); return true;
    case 0x4ecb80: fn_004ecb80(c); return true;
    case 0x4ecb9a: fn_004ecb9a(c); return true;
    case 0x4ecba4: fn_004ecba4(c); return true;
    case 0x4ecbac: fn_004ecbac(c); return true;
    case 0x4ecbb7: fn_004ecbb7(c); return true;
    case 0x4ecbbe: fn_004ecbbe(c); return true;
    case 0x4ecbc6: fn_004ecbc6(c); return true;
    case 0x4ecbd1: fn_004ecbd1(c); return true;
    case 0x4ecbde: fn_004ecbde(c); return true;
    case 0x4ecbf2: fn_004ecbf2(c); return true;
    case 0x4ecbf9: fn_004ecbf9(c); return true;
    case 0x4ecc04: fn_004ecc04(c); return true;
    case 0x4ecc0f: fn_004ecc0f(c); return true;
    case 0x4ecc1a: fn_004ecc1a(c); return true;
    case 0x4ecc25: fn_004ecc25(c); return true;
    case 0x4ecc30: fn_004ecc30(c); return true;
    case 0x4ecc3b: fn_004ecc3b(c); return true;
    case 0x4ecc46: fn_004ecc46(c); return true;
    case 0x4ecc51: fn_004ecc51(c); return true;
    case 0x4ecc5c: fn_004ecc5c(c); return true;
    case 0x4ecc67: fn_004ecc67(c); return true;
    case 0x4ecc72: fn_004ecc72(c); return true;
    case 0x4ecc7d: fn_004ecc7d(c); return true;
    case 0x4ecc88: fn_004ecc88(c); return true;
    case 0x4ecc93: fn_004ecc93(c); return true;
    case 0x4ecc9e: fn_004ecc9e(c); return true;
    case 0x4ecca9: fn_004ecca9(c); return true;
    case 0x4eccb4: fn_004eccb4(c); return true;
    case 0x4eccbf: fn_004eccbf(c); return true;
    case 0x4eccca: fn_004eccca(c); return true;
    case 0x4eccd5: fn_004eccd5(c); return true;
    case 0x4ecce0: fn_004ecce0(c); return true;
    case 0x4ecceb: fn_004ecceb(c); return true;
    case 0x4eccf6: fn_004eccf6(c); return true;
    case 0x4ecd01: fn_004ecd01(c); return true;
    case 0x4ecd0c: fn_004ecd0c(c); return true;
    case 0x4ecd14: fn_004ecd14(c); return true;
    case 0x4ecd1c: fn_004ecd1c(c); return true;
    case 0x4ecd24: fn_004ecd24(c); return true;
    case 0x4ecd2c: fn_004ecd2c(c); return true;
    case 0x4ecd34: fn_004ecd34(c); return true;
    case 0x4ecd3c: fn_004ecd3c(c); return true;
    case 0x4ecd44: fn_004ecd44(c); return true;
    case 0x4ecd4c: fn_004ecd4c(c); return true;
    case 0x4ecd54: fn_004ecd54(c); return true;
    case 0x4ecd5c: fn_004ecd5c(c); return true;
    case 0x4ecd64: fn_004ecd64(c); return true;
    case 0x4ecd6c: fn_004ecd6c(c); return true;
    case 0x4ecd74: fn_004ecd74(c); return true;
    case 0x4ecd7c: fn_004ecd7c(c); return true;
    case 0x4ecd84: fn_004ecd84(c); return true;
    case 0x4ecd8c: fn_004ecd8c(c); return true;
    case 0x4ecd92: fn_004ecd92(c); return true;
    case 0x4ecd94: fn_004ecd94(c); return true;
    case 0x4ecd9d: fn_004ecd9d(c); return true;
    case 0x4ecdaf: fn_004ecdaf(c); return true;
    case 0x4ecdb2: fn_004ecdb2(c); return true;
    case 0x4ece70: fn_004ece70(c); return true;
    case 0x4ece86: fn_004ece86(c); return true;
    case 0x4ece90: fn_004ece90(c); return true;
    case 0x4ece94: fn_004ece94(c); return true;
    case 0x4ece9b: fn_004ece9b(c); return true;
    case 0x4ece9f: fn_004ece9f(c); return true;
    case 0x4ecea5: fn_004ecea5(c); return true;
    case 0x4eceaa: fn_004eceaa(c); return true;
    case 0x4eceb3: fn_004eceb3(c); return true;
    case 0x4ecec5: fn_004ecec5(c); return true;
    case 0x4ecec8: fn_004ecec8(c); return true;
    case 0x4eced0: fn_004eced0(c); return true;
    case 0x4ecee5: fn_004ecee5(c); return true;
    case 0x4eceec: fn_004eceec(c); return true;
    case 0x4ecefd: fn_004ecefd(c); return true;
    case 0x4ecf0d: fn_004ecf0d(c); return true;
    case 0x4ecf13: fn_004ecf13(c); return true;
    case 0x4ecf18: fn_004ecf18(c); return true;
    case 0x4ecf20: fn_004ecf20(c); return true;
    case 0x4ecf36: fn_004ecf36(c); return true;
    case 0x4ecf40: fn_004ecf40(c); return true;
    case 0x4ecf44: fn_004ecf44(c); return true;
    case 0x4ecf4e: fn_004ecf4e(c); return true;
    case 0x4ecf52: fn_004ecf52(c); return true;
    case 0x4ecf5a: fn_004ecf5a(c); return true;
    case 0x4ecf63: fn_004ecf63(c); return true;
    case 0x4ecf75: fn_004ecf75(c); return true;
    case 0x4ecf78: fn_004ecf78(c); return true;
    case 0x4ecf80: fn_004ecf80(c); return true;
    case 0x4ecf96: fn_004ecf96(c); return true;
    case 0x4ecfa0: fn_004ecfa0(c); return true;
    case 0x4ecfa4: fn_004ecfa4(c); return true;
    case 0x4ecfab: fn_004ecfab(c); return true;
    case 0x4ecfaf: fn_004ecfaf(c); return true;
    case 0x4ecfb7: fn_004ecfb7(c); return true;
    case 0x4ecfbe: fn_004ecfbe(c); return true;
    case 0x4ecfc2: fn_004ecfc2(c); return true;
    case 0x4ecfca: fn_004ecfca(c); return true;
    case 0x4ecfd3: fn_004ecfd3(c); return true;
    case 0x4ecfe5: fn_004ecfe5(c); return true;
    case 0x4ecfe8: fn_004ecfe8(c); return true;
    case 0x4ecff0: fn_004ecff0(c); return true;
    case 0x4ed006: fn_004ed006(c); return true;
    case 0x4ed010: fn_004ed010(c); return true;
    case 0x4ed014: fn_004ed014(c); return true;
    case 0x4ed01b: fn_004ed01b(c); return true;
    case 0x4ed028: fn_004ed028(c); return true;
    case 0x4ed031: fn_004ed031(c); return true;
    case 0x4ed043: fn_004ed043(c); return true;
    case 0x4ed046: fn_004ed046(c); return true;
    case 0x4ed050: fn_004ed050(c); return true;
    case 0x4ed066: fn_004ed066(c); return true;
    case 0x4ed070: fn_004ed070(c); return true;
    case 0x4ed074: fn_004ed074(c); return true;
    case 0x4ed07e: fn_004ed07e(c); return true;
    case 0x4ed082: fn_004ed082(c); return true;
    case 0x4ed089: fn_004ed089(c); return true;
    case 0x4ed08f: fn_004ed08f(c); return true;
    case 0x4ed096: fn_004ed096(c); return true;
    case 0x4ed09e: fn_004ed09e(c); return true;
    case 0x4ed0a4: fn_004ed0a4(c); return true;
    case 0x4ed0a6: fn_004ed0a6(c); return true;
    case 0x4ed0af: fn_004ed0af(c); return true;
    case 0x4ed0c1: fn_004ed0c1(c); return true;
    case 0x4ed0c4: fn_004ed0c4(c); return true;
    case 0x4ed0d0: fn_004ed0d0(c); return true;
    case 0x4ed0e5: fn_004ed0e5(c); return true;
    case 0x4ed0ea: fn_004ed0ea(c); return true;
    case 0x4ed0f4: fn_004ed0f4(c); return true;
    case 0x4ed0fd: fn_004ed0fd(c); return true;
    case 0x4ed10f: fn_004ed10f(c); return true;
    case 0x4ed112: fn_004ed112(c); return true;
    case 0x4ed120: fn_004ed120(c); return true;
    case 0x4ed13a: fn_004ed13a(c); return true;
    case 0x4ed144: fn_004ed144(c); return true;
    case 0x4ed148: fn_004ed148(c); return true;
    case 0x4ed14a: fn_004ed14a(c); return true;
    case 0x4ed155: fn_004ed155(c); return true;
    case 0x4ed15b: fn_004ed15b(c); return true;
    case 0x4ed15d: fn_004ed15d(c); return true;
    case 0x4ed161: fn_004ed161(c); return true;
    case 0x4ed165: fn_004ed165(c); return true;
    case 0x4ed16c: fn_004ed16c(c); return true;
    case 0x4ed172: fn_004ed172(c); return true;
    case 0x4ed179: fn_004ed179(c); return true;
    case 0x4ed17d: fn_004ed17d(c); return true;
    case 0x4ed187: fn_004ed187(c); return true;
    case 0x4ed18b: fn_004ed18b(c); return true;
    case 0x4ed192: fn_004ed192(c); return true;
    case 0x4ed194: fn_004ed194(c); return true;
    case 0x4ed198: fn_004ed198(c); return true;
    case 0x4ed1a1: fn_004ed1a1(c); return true;
    case 0x4ed1ab: fn_004ed1ab(c); return true;
    case 0x4ed1be: fn_004ed1be(c); return true;
    case 0x4ed1c1: fn_004ed1c1(c); return true;
    case 0x4ed1d0: fn_004ed1d0(c); return true;
    case 0x4ed1e7: fn_004ed1e7(c); return true;
    case 0x4ed1fb: fn_004ed1fb(c); return true;
    case 0x4ed20b: fn_004ed20b(c); return true;
    case 0x4ed211: fn_004ed211(c); return true;
    case 0x4ed220: fn_004ed220(c); return true;
    case 0x4ed238: fn_004ed238(c); return true;
    case 0x4ed23c: fn_004ed23c(c); return true;
    case 0x4ed244: fn_004ed244(c); return true;
    case 0x4ed24d: fn_004ed24d(c); return true;
    case 0x4ed25f: fn_004ed25f(c); return true;
    case 0x4ed262: fn_004ed262(c); return true;
    case 0x4ed270: fn_004ed270(c); return true;
    case 0x4ed28c: fn_004ed28c(c); return true;
    case 0x4ed294: fn_004ed294(c); return true;
    case 0x4ed29a: fn_004ed29a(c); return true;
    case 0x4ed2a5: fn_004ed2a5(c); return true;
    case 0x4ed2b5: fn_004ed2b5(c); return true;
    case 0x4ed2bb: fn_004ed2bb(c); return true;
    case 0x4ed2c0: fn_004ed2c0(c); return true;
    case 0x4ed2d8: fn_004ed2d8(c); return true;
    case 0x4ed2dc: fn_004ed2dc(c); return true;
    case 0x4ed2e4: fn_004ed2e4(c); return true;
    case 0x4ed2ea: fn_004ed2ea(c); return true;
    case 0x4ed2f6: fn_004ed2f6(c); return true;
    case 0x4ed306: fn_004ed306(c); return true;
    case 0x4ed30c: fn_004ed30c(c); return true;
    case 0x4ed320: fn_004ed320(c); return true;
    case 0x4ed336: fn_004ed336(c); return true;
    case 0x4ed348: fn_004ed348(c); return true;
    case 0x4ed34c: fn_004ed34c(c); return true;
    case 0x4ed355: fn_004ed355(c); return true;
    case 0x4ed35d: fn_004ed35d(c); return true;
    case 0x4ed370: fn_004ed370(c); return true;
    case 0x4ed37d: fn_004ed37d(c); return true;
    case 0x4ed385: fn_004ed385(c); return true;
    case 0x4ed390: fn_004ed390(c); return true;
    case 0x4ed399: fn_004ed399(c); return true;
    case 0x4ed39b: fn_004ed39b(c); return true;
    case 0x4ed39c: fn_004ed39c(c); return true;
    case 0x4ed3b0: fn_004ed3b0(c); return true;
    case 0x4ed3c6: fn_004ed3c6(c); return true;
    case 0x4ed3d0: fn_004ed3d0(c); return true;
    case 0x4ed3d4: fn_004ed3d4(c); return true;
    case 0x4ed3db: fn_004ed3db(c); return true;
    case 0x4ed3df: fn_004ed3df(c); return true;
    case 0x4ed3e7: fn_004ed3e7(c); return true;
    case 0x4ed3f0: fn_004ed3f0(c); return true;
    case 0x4ed402: fn_004ed402(c); return true;
    case 0x4ed405: fn_004ed405(c); return true;
    case 0x4ed410: fn_004ed410(c); return true;
    case 0x4ed433: fn_004ed433(c); return true;
    case 0x4ed443: fn_004ed443(c); return true;
    case 0x4ed449: fn_004ed449(c); return true;
    case 0x4ed450: fn_004ed450(c); return true;
    case 0x4ed464: fn_004ed464(c); return true;
    case 0x4ed46f: fn_004ed46f(c); return true;
    case 0x4ed477: fn_004ed477(c); return true;
    case 0x4ed480: fn_004ed480(c); return true;
    case 0x4ed491: fn_004ed491(c); return true;
    case 0x4ed49b: fn_004ed49b(c); return true;
    case 0x4ed4a1: fn_004ed4a1(c); return true;
    case 0x4ed4ab: fn_004ed4ab(c); return true;
    case 0x4ed4ae: fn_004ed4ae(c); return true;
    case 0x4ed4c0: fn_004ed4c0(c); return true;
    case 0x4ed4d4: fn_004ed4d4(c); return true;
    case 0x4ed4df: fn_004ed4df(c); return true;
    case 0x4ed4e7: fn_004ed4e7(c); return true;
    case 0x4ed4f0: fn_004ed4f0(c); return true;
    case 0x4ed501: fn_004ed501(c); return true;
    case 0x4ed50b: fn_004ed50b(c); return true;
    case 0x4ed511: fn_004ed511(c); return true;
    case 0x4ed51b: fn_004ed51b(c); return true;
    case 0x4ed51e: fn_004ed51e(c); return true;
    case 0x4ed530: fn_004ed530(c); return true;
    case 0x4ed544: fn_004ed544(c); return true;
    case 0x4ed54f: fn_004ed54f(c); return true;
    case 0x4ed557: fn_004ed557(c); return true;
    case 0x4ed560: fn_004ed560(c); return true;
    case 0x4ed571: fn_004ed571(c); return true;
    case 0x4ed57b: fn_004ed57b(c); return true;
    case 0x4ed581: fn_004ed581(c); return true;
    case 0x4ed58b: fn_004ed58b(c); return true;
    case 0x4ed58e: fn_004ed58e(c); return true;
    case 0x4ed5a0: fn_004ed5a0(c); return true;
    case 0x4ed5b4: fn_004ed5b4(c); return true;
    case 0x4ed5bf: fn_004ed5bf(c); return true;
    case 0x4ed5c7: fn_004ed5c7(c); return true;
    case 0x4ed5d0: fn_004ed5d0(c); return true;
    case 0x4ed5e1: fn_004ed5e1(c); return true;
    case 0x4ed5eb: fn_004ed5eb(c); return true;
    case 0x4ed5f1: fn_004ed5f1(c); return true;
    case 0x4ed5fb: fn_004ed5fb(c); return true;
    case 0x4ed5fe: fn_004ed5fe(c); return true;
    case 0x4ed610: fn_004ed610(c); return true;
    case 0x4ed624: fn_004ed624(c); return true;
    case 0x4ed62f: fn_004ed62f(c); return true;
    case 0x4ed637: fn_004ed637(c); return true;
    case 0x4ed640: fn_004ed640(c); return true;
    case 0x4ed651: fn_004ed651(c); return true;
    case 0x4ed65b: fn_004ed65b(c); return true;
    case 0x4ed661: fn_004ed661(c); return true;
    case 0x4ed66b: fn_004ed66b(c); return true;
    case 0x4ed66e: fn_004ed66e(c); return true;
    case 0x4ed680: fn_004ed680(c); return true;
    case 0x4ed694: fn_004ed694(c); return true;
    case 0x4ed69e: fn_004ed69e(c); return true;
    case 0x4ed6a6: fn_004ed6a6(c); return true;
    case 0x4ed6af: fn_004ed6af(c); return true;
    case 0x4ed6c1: fn_004ed6c1(c); return true;
    case 0x4ed6c4: fn_004ed6c4(c); return true;
    case 0x4ed6d0: fn_004ed6d0(c); return true;
    case 0x4ed6e6: fn_004ed6e6(c); return true;
    case 0x4ed6f0: fn_004ed6f0(c); return true;
    case 0x4ed6f4: fn_004ed6f4(c); return true;
    case 0x4ed6fc: fn_004ed6fc(c); return true;
    case 0x4ed70d: fn_004ed70d(c); return true;
    case 0x4ed714: fn_004ed714(c); return true;
    case 0x4ed718: fn_004ed718(c); return true;
    case 0x4ed720: fn_004ed720(c); return true;
    case 0x4ed729: fn_004ed729(c); return true;
    case 0x4ed73b: fn_004ed73b(c); return true;
    case 0x4ed73e: fn_004ed73e(c); return true;
    case 0x4ed750: fn_004ed750(c); return true;
    case 0x4ed766: fn_004ed766(c); return true;
    case 0x4ed770: fn_004ed770(c); return true;
    case 0x4ed774: fn_004ed774(c); return true;
    case 0x4ed77c: fn_004ed77c(c); return true;
    case 0x4ed787: fn_004ed787(c); return true;
    case 0x4ed78e: fn_004ed78e(c); return true;
    case 0x4ed792: fn_004ed792(c); return true;
    case 0x4ed79a: fn_004ed79a(c); return true;
    case 0x4ed7a3: fn_004ed7a3(c); return true;
    case 0x4ed7b5: fn_004ed7b5(c); return true;
    case 0x4ed7b8: fn_004ed7b8(c); return true;
    case 0x4ed7c0: fn_004ed7c0(c); return true;
    case 0x4ed7c8: fn_004ed7c8(c); return true;
    case 0x4ed7cb: fn_004ed7cb(c); return true;
    case 0x4ed7df: fn_004ed7df(c); return true;
    case 0x4ed7e3: fn_004ed7e3(c); return true;
    case 0x4ed7eb: fn_004ed7eb(c); return true;
    case 0x4ed7f0: fn_004ed7f0(c); return true;
    case 0x4ed808: fn_004ed808(c); return true;
    case 0x4ed80e: fn_004ed80e(c); return true;
    case 0x4ed810: fn_004ed810(c); return true;
    case 0x4ed81e: fn_004ed81e(c); return true;
    case 0x4ed822: fn_004ed822(c); return true;
    case 0x4ed82a: fn_004ed82a(c); return true;
    case 0x4ed833: fn_004ed833(c); return true;
    case 0x4ed845: fn_004ed845(c); return true;
    case 0x4ed848: fn_004ed848(c); return true;
    case 0x4ed850: fn_004ed850(c); return true;
    case 0x4ed862: fn_004ed862(c); return true;
    case 0x4ed866: fn_004ed866(c); return true;
    case 0x4ed86e: fn_004ed86e(c); return true;
    case 0x4ed880: fn_004ed880(c); return true;
    case 0x4ed892: fn_004ed892(c); return true;
    case 0x4ed896: fn_004ed896(c); return true;
    case 0x4ed89e: fn_004ed89e(c); return true;
    case 0x4ed8b0: fn_004ed8b0(c); return true;
    case 0x4ed8c6: fn_004ed8c6(c); return true;
    case 0x4ed8d0: fn_004ed8d0(c); return true;
    case 0x4ed8d4: fn_004ed8d4(c); return true;
    case 0x4ed8de: fn_004ed8de(c); return true;
    case 0x4ed8e2: fn_004ed8e2(c); return true;
    case 0x4ed8f6: fn_004ed8f6(c); return true;
    case 0x4ed8ff: fn_004ed8ff(c); return true;
    case 0x4ed911: fn_004ed911(c); return true;
    case 0x4ed914: fn_004ed914(c); return true;
    case 0x4ed920: fn_004ed920(c); return true;
    case 0x4ed938: fn_004ed938(c); return true;
    case 0x4ed942: fn_004ed942(c); return true;
    case 0x4ed948: fn_004ed948(c); return true;
    case 0x4ed94a: fn_004ed94a(c); return true;
    case 0x4ed94e: fn_004ed94e(c); return true;
    case 0x4ed956: fn_004ed956(c); return true;
    case 0x4ed95f: fn_004ed95f(c); return true;
    case 0x4ed971: fn_004ed971(c); return true;
    case 0x4ed974: fn_004ed974(c); return true;
    case 0x4ed980: fn_004ed980(c); return true;
    case 0x4ed999: fn_004ed999(c); return true;
    case 0x4ed9a6: fn_004ed9a6(c); return true;
    case 0x4ed9aa: fn_004ed9aa(c); return true;
    case 0x4ed9b2: fn_004ed9b2(c); return true;
    case 0x4ed9b6: fn_004ed9b6(c); return true;
    case 0x4ed9c2: fn_004ed9c2(c); return true;
    case 0x4ed9c9: fn_004ed9c9(c); return true;
    case 0x4ed9d2: fn_004ed9d2(c); return true;
    case 0x4ed9d7: fn_004ed9d7(c); return true;
    case 0x4ed9dd: fn_004ed9dd(c); return true;
    case 0x4ed9df: fn_004ed9df(c); return true;
    case 0x4ed9e8: fn_004ed9e8(c); return true;
    case 0x4ed9fa: fn_004ed9fa(c); return true;
    case 0x4ed9fd: fn_004ed9fd(c); return true;
    case 0x4eda10: fn_004eda10(c); return true;
    case 0x4eda26: fn_004eda26(c); return true;
    case 0x4eda30: fn_004eda30(c); return true;
    case 0x4eda34: fn_004eda34(c); return true;
    case 0x4eda3b: fn_004eda3b(c); return true;
    case 0x4eda3f: fn_004eda3f(c); return true;
    case 0x4eda47: fn_004eda47(c); return true;
    case 0x4eda50: fn_004eda50(c); return true;
    case 0x4eda62: fn_004eda62(c); return true;
    case 0x4eda65: fn_004eda65(c); return true;
    case 0x4eda70: fn_004eda70(c); return true;
    case 0x4eda8b: fn_004eda8b(c); return true;
    case 0x4eda9f: fn_004eda9f(c); return true;
    case 0x4edaaf: fn_004edaaf(c); return true;
    case 0x4edab5: fn_004edab5(c); return true;
    case 0x4edac0: fn_004edac0(c); return true;
    case 0x4edadb: fn_004edadb(c); return true;
    case 0x4edaef: fn_004edaef(c); return true;
    case 0x4edaff: fn_004edaff(c); return true;
    case 0x4edb05: fn_004edb05(c); return true;
    case 0x4edb10: fn_004edb10(c); return true;
    case 0x4edb29: fn_004edb29(c); return true;
    case 0x4edb33: fn_004edb33(c); return true;
    case 0x4edb37: fn_004edb37(c); return true;
    case 0x4edb40: fn_004edb40(c); return true;
    case 0x4edb44: fn_004edb44(c); return true;
    case 0x4edb4c: fn_004edb4c(c); return true;
    case 0x4edb55: fn_004edb55(c); return true;
    case 0x4edb67: fn_004edb67(c); return true;
    case 0x4edb71: fn_004edb71(c); return true;
    case 0x4edb7a: fn_004edb7a(c); return true;
    case 0x4edb84: fn_004edb84(c); return true;
    case 0x4edb87: fn_004edb87(c); return true;
    case 0x4edb90: fn_004edb90(c); return true;
    case 0x4edb99: fn_004edb99(c); return true;
    case 0x4edba3: fn_004edba3(c); return true;
    case 0x4edba7: fn_004edba7(c); return true;
    case 0x4edbae: fn_004edbae(c); return true;
    case 0x4edbba: fn_004edbba(c); return true;
    case 0x4edbc0: fn_004edbc0(c); return true;
    case 0x4edbcf: fn_004edbcf(c); return true;
    case 0x4edbd6: fn_004edbd6(c); return true;
    case 0x4edbe2: fn_004edbe2(c); return true;
    case 0x4edbe5: fn_004edbe5(c); return true;
    case 0x4edbf0: fn_004edbf0(c); return true;
    case 0x4edbf9: fn_004edbf9(c); return true;
    case 0x4edc03: fn_004edc03(c); return true;
    case 0x4edc07: fn_004edc07(c); return true;
    case 0x4edc0f: fn_004edc0f(c); return true;
    case 0x4edc28: fn_004edc28(c); return true;
    case 0x4edc35: fn_004edc35(c); return true;
    case 0x4edc40: fn_004edc40(c); return true;
    case 0x4edc47: fn_004edc47(c); return true;
    case 0x4edc49: fn_004edc49(c); return true;
    case 0x4edc50: fn_004edc50(c); return true;
    case 0x4edc5c: fn_004edc5c(c); return true;
    case 0x4edc66: fn_004edc66(c); return true;
    case 0x4edc6a: fn_004edc6a(c); return true;
    case 0x4edc6c: fn_004edc6c(c); return true;
    case 0x4edc7c: fn_004edc7c(c); return true;
    case 0x4edc89: fn_004edc89(c); return true;
    case 0x4edc8d: fn_004edc8d(c); return true;
    case 0x4edc95: fn_004edc95(c); return true;
    case 0x4edc9e: fn_004edc9e(c); return true;
    case 0x4edcaf: fn_004edcaf(c); return true;
    case 0x4edcb6: fn_004edcb6(c); return true;
    case 0x4edcc1: fn_004edcc1(c); return true;
    case 0x4edcc4: fn_004edcc4(c); return true;
    case 0x4edcd0: fn_004edcd0(c); return true;
    case 0x4edcdb: fn_004edcdb(c); return true;
    case 0x4edce3: fn_004edce3(c); return true;
    case 0x4edceb: fn_004edceb(c); return true;
    case 0x4edcf5: fn_004edcf5(c); return true;
    case 0x4edd06: fn_004edd06(c); return true;
    case 0x4edd10: fn_004edd10(c); return true;
    case 0x4edd16: fn_004edd16(c); return true;
    case 0x4edd20: fn_004edd20(c); return true;
    case 0x4edd23: fn_004edd23(c); return true;
    case 0x4edd30: fn_004edd30(c); return true;
    case 0x4edd3d: fn_004edd3d(c); return true;
    case 0x4edd47: fn_004edd47(c); return true;
    case 0x4edd4b: fn_004edd4b(c); return true;
    case 0x4edd4d: fn_004edd4d(c); return true;
    case 0x4edd5d: fn_004edd5d(c); return true;
    case 0x4edd64: fn_004edd64(c); return true;
    case 0x4edd68: fn_004edd68(c); return true;
    case 0x4edd6f: fn_004edd6f(c); return true;
    case 0x4edd76: fn_004edd76(c); return true;
    case 0x4edd81: fn_004edd81(c); return true;
    case 0x4edd85: fn_004edd85(c); return true;
    case 0x4edd8c: fn_004edd8c(c); return true;
    case 0x4edd92: fn_004edd92(c); return true;
    case 0x4edd99: fn_004edd99(c); return true;
    case 0x4edd9d: fn_004edd9d(c); return true;
    case 0x4edda5: fn_004edda5(c); return true;
    case 0x4eddab: fn_004eddab(c); return true;
    case 0x4eddad: fn_004eddad(c); return true;
    case 0x4eddb6: fn_004eddb6(c); return true;
    case 0x4eddc8: fn_004eddc8(c); return true;
    case 0x4eddcb: fn_004eddcb(c); return true;
    case 0x4edde0: fn_004edde0(c); return true;
    case 0x4eddfc: fn_004eddfc(c); return true;
    case 0x4ede02: fn_004ede02(c); return true;
    case 0x4ede13: fn_004ede13(c); return true;
    case 0x4ede23: fn_004ede23(c); return true;
    case 0x4ede29: fn_004ede29(c); return true;
    case 0x4ede30: fn_004ede30(c); return true;
    case 0x4ede3c: fn_004ede3c(c); return true;
    case 0x4ede46: fn_004ede46(c); return true;
    case 0x4ede4a: fn_004ede4a(c); return true;
    case 0x4ede4c: fn_004ede4c(c); return true;
    case 0x4ede5c: fn_004ede5c(c); return true;
    case 0x4ede63: fn_004ede63(c); return true;
    case 0x4ede67: fn_004ede67(c); return true;
    case 0x4ede6f: fn_004ede6f(c); return true;
    case 0x4ede78: fn_004ede78(c); return true;
    case 0x4ede8b: fn_004ede8b(c); return true;
    case 0x4ede90: fn_004ede90(c); return true;
    case 0x4ede9b: fn_004ede9b(c); return true;
    case 0x4edea3: fn_004edea3(c); return true;
    case 0x4edea8: fn_004edea8(c); return true;
    case 0x4edeb3: fn_004edeb3(c); return true;
    case 0x4edeb6: fn_004edeb6(c); return true;
    case 0x4edec0: fn_004edec0(c); return true;
    case 0x4edecc: fn_004edecc(c); return true;
    case 0x4eded6: fn_004eded6(c); return true;
    case 0x4ededa: fn_004ededa(c); return true;
    case 0x4ededc: fn_004ededc(c); return true;
    case 0x4edeec: fn_004edeec(c); return true;
    case 0x4edef3: fn_004edef3(c); return true;
    case 0x4edef7: fn_004edef7(c); return true;
    case 0x4edf01: fn_004edf01(c); return true;
    case 0x4edf05: fn_004edf05(c); return true;
    case 0x4edf0d: fn_004edf0d(c); return true;
    case 0x4edf15: fn_004edf15(c); return true;
    case 0x4edf1e: fn_004edf1e(c); return true;
    case 0x4edf31: fn_004edf31(c); return true;
    case 0x4edf36: fn_004edf36(c); return true;
    case 0x4edf41: fn_004edf41(c); return true;
    case 0x4edf49: fn_004edf49(c); return true;
    case 0x4edf4e: fn_004edf4e(c); return true;
    case 0x4edf59: fn_004edf59(c); return true;
    case 0x4edf5c: fn_004edf5c(c); return true;
    case 0x4edf70: fn_004edf70(c); return true;
    case 0x4edf86: fn_004edf86(c); return true;
    case 0x4edf90: fn_004edf90(c); return true;
    case 0x4edf94: fn_004edf94(c); return true;
    case 0x4edf9b: fn_004edf9b(c); return true;
    case 0x4edfa0: fn_004edfa0(c); return true;
    case 0x4edfa6: fn_004edfa6(c); return true;
    case 0x4edfb1: fn_004edfb1(c); return true;
    case 0x4edfb3: fn_004edfb3(c); return true;
    case 0x4edfc0: fn_004edfc0(c); return true;
    case 0x4edfd6: fn_004edfd6(c); return true;
    case 0x4edfe0: fn_004edfe0(c); return true;
    case 0x4edfe4: fn_004edfe4(c); return true;
    case 0x4edfeb: fn_004edfeb(c); return true;
    case 0x4edff1: fn_004edff1(c); return true;
    case 0x4edffc: fn_004edffc(c); return true;
    case 0x4edffe: fn_004edffe(c); return true;
    case 0x4ee010: fn_004ee010(c); return true;
    case 0x4ee030: fn_004ee030(c); return true;
    case 0x4ee046: fn_004ee046(c); return true;
    case 0x4ee050: fn_004ee050(c); return true;
    case 0x4ee054: fn_004ee054(c); return true;
    case 0x4ee05e: fn_004ee05e(c); return true;
    case 0x4ee063: fn_004ee063(c); return true;
    case 0x4ee06a: fn_004ee06a(c); return true;
    case 0x4ee06e: fn_004ee06e(c); return true;
    case 0x4ee078: fn_004ee078(c); return true;
    case 0x4ee07c: fn_004ee07c(c); return true;
    case 0x4ee086: fn_004ee086(c); return true;
    case 0x4ee08a: fn_004ee08a(c); return true;
    case 0x4ee092: fn_004ee092(c); return true;
    case 0x4ee0a0: fn_004ee0a0(c); return true;
    case 0x4ee0bb: fn_004ee0bb(c); return true;
    case 0x4ee0bf: fn_004ee0bf(c); return true;
    case 0x4ee0cf: fn_004ee0cf(c); return true;
    case 0x4ee0d7: fn_004ee0d7(c); return true;
    case 0x4ee0e0: fn_004ee0e0(c); return true;
    case 0x4ee0f1: fn_004ee0f1(c); return true;
    case 0x4ee0fb: fn_004ee0fb(c); return true;
    case 0x4ee102: fn_004ee102(c); return true;
    case 0x4ee10c: fn_004ee10c(c); return true;
    case 0x4ee10f: fn_004ee10f(c); return true;
    case 0x4ee120: fn_004ee120(c); return true;
    case 0x4ee136: fn_004ee136(c); return true;
    case 0x4ee140: fn_004ee140(c); return true;
    case 0x4ee144: fn_004ee144(c); return true;
    case 0x4ee14e: fn_004ee14e(c); return true;
    case 0x4ee155: fn_004ee155(c); return true;
    case 0x4ee159: fn_004ee159(c); return true;
    case 0x4ee160: fn_004ee160(c); return true;
    case 0x4ee167: fn_004ee167(c); return true;
    case 0x4ee16b: fn_004ee16b(c); return true;
    case 0x4ee172: fn_004ee172(c); return true;
    case 0x4ee179: fn_004ee179(c); return true;
    case 0x4ee183: fn_004ee183(c); return true;
    case 0x4ee189: fn_004ee189(c); return true;
    case 0x4ee194: fn_004ee194(c); return true;
    case 0x4ee196: fn_004ee196(c); return true;
    case 0x4ee1a0: fn_004ee1a0(c); return true;
    case 0x4ee1b6: fn_004ee1b6(c); return true;
    case 0x4ee1c0: fn_004ee1c0(c); return true;
    case 0x4ee1c4: fn_004ee1c4(c); return true;
    case 0x4ee1d4: fn_004ee1d4(c); return true;
    case 0x4ee1df: fn_004ee1df(c); return true;
    case 0x4ee1e1: fn_004ee1e1(c); return true;
    case 0x4ee1f0: fn_004ee1f0(c); return true;
    case 0x4ee206: fn_004ee206(c); return true;
    case 0x4ee215: fn_004ee215(c); return true;
    case 0x4ee220: fn_004ee220(c); return true;
    case 0x4ee23b: fn_004ee23b(c); return true;
    case 0x4ee243: fn_004ee243(c); return true;
    case 0x4ee250: fn_004ee250(c); return true;
    case 0x4ee265: fn_004ee265(c); return true;
    case 0x4ee27b: fn_004ee27b(c); return true;
    case 0x4ee27e: fn_004ee27e(c); return true;
    case 0x4ee290: fn_004ee290(c); return true;
    case 0x4ee2d0: fn_004ee2d0(c); return true;
    case 0x4ee2ec: fn_004ee2ec(c); return true;
    case 0x4ee2f0: fn_004ee2f0(c); return true;
    case 0x4ee2f7: fn_004ee2f7(c); return true;
    case 0x4ee2fd: fn_004ee2fd(c); return true;
    case 0x4ee308: fn_004ee308(c); return true;
    case 0x4ee30a: fn_004ee30a(c); return true;
    case 0x4ee310: fn_004ee310(c); return true;
    case 0x4ee329: fn_004ee329(c); return true;
    case 0x4ee32f: fn_004ee32f(c); return true;
    case 0x4ee337: fn_004ee337(c); return true;
    case 0x4ee340: fn_004ee340(c); return true;
    case 0x4ee35c: fn_004ee35c(c); return true;
    case 0x4ee364: fn_004ee364(c); return true;
    case 0x4ee370: fn_004ee370(c); return true;
    case 0x4ee386: fn_004ee386(c); return true;
    case 0x4ee392: fn_004ee392(c); return true;
    case 0x4ee396: fn_004ee396(c); return true;
    case 0x4ee3a0: fn_004ee3a0(c); return true;
    case 0x4ee3a4: fn_004ee3a4(c); return true;
    case 0x4ee3ab: fn_004ee3ab(c); return true;
    case 0x4ee3b3: fn_004ee3b3(c); return true;
    case 0x4ee3c4: fn_004ee3c4(c); return true;
    case 0x4ee3ce: fn_004ee3ce(c); return true;
    case 0x4ee3da: fn_004ee3da(c); return true;
    case 0x4ee3e0: fn_004ee3e0(c); return true;
    case 0x4ee3f4: fn_004ee3f4(c); return true;
    case 0x4ee3fe: fn_004ee3fe(c); return true;
    case 0x4ee410: fn_004ee410(c); return true;
    case 0x4ee450: fn_004ee450(c); return true;
    case 0x4ee45b: fn_004ee45b(c); return true;
    case 0x4ee481: fn_004ee481(c); return true;
    case 0x4ee484: fn_004ee484(c); return true;
    case 0x4ee487: fn_004ee487(c); return true;
    case 0x4ee48d: fn_004ee48d(c); return true;
    case 0x4ee493: fn_004ee493(c); return true;
    case 0x4ee496: fn_004ee496(c); return true;
    case 0x4ee49e: fn_004ee49e(c); return true;
    case 0x4ee4a7: fn_004ee4a7(c); return true;
    case 0x4ee4ba: fn_004ee4ba(c); return true;
    case 0x4ee4bd: fn_004ee4bd(c); return true;
    case 0x4ee4d0: fn_004ee4d0(c); return true;
    case 0x4ee4f0: fn_004ee4f0(c); return true;
    case 0x4ee510: fn_004ee510(c); return true;
    case 0x4ee52a: fn_004ee52a(c); return true;
    case 0x4ee534: fn_004ee534(c); return true;
    case 0x4ee53c: fn_004ee53c(c); return true;
    case 0x4ee548: fn_004ee548(c); return true;
    case 0x4ee552: fn_004ee552(c); return true;
    case 0x4ee55b: fn_004ee55b(c); return true;
    case 0x4ee562: fn_004ee562(c); return true;
    case 0x4ee56b: fn_004ee56b(c); return true;
    case 0x4ee56d: fn_004ee56d(c); return true;
    case 0x4ee576: fn_004ee576(c); return true;
    case 0x4ee57f: fn_004ee57f(c); return true;
    case 0x4ee586: fn_004ee586(c); return true;
    case 0x4ee58f: fn_004ee58f(c); return true;
    case 0x4ee591: fn_004ee591(c); return true;
    case 0x4ee595: fn_004ee595(c); return true;
    case 0x4ee599: fn_004ee599(c); return true;
    case 0x4ee59e: fn_004ee59e(c); return true;
    case 0x4ee5a0: fn_004ee5a0(c); return true;
    case 0x4ee5a7: fn_004ee5a7(c); return true;
    case 0x4ee5ac: fn_004ee5ac(c); return true;
    case 0x4ee5b5: fn_004ee5b5(c); return true;
    case 0x4ee5be: fn_004ee5be(c); return true;
    case 0x4ee5c6: fn_004ee5c6(c); return true;
    case 0x4ee5d9: fn_004ee5d9(c); return true;
    case 0x4ee5de: fn_004ee5de(c); return true;
    case 0x4ee5ea: fn_004ee5ea(c); return true;
    case 0x4ee5f1: fn_004ee5f1(c); return true;
    case 0x4ee5f5: fn_004ee5f5(c); return true;
    case 0x4ee600: fn_004ee600(c); return true;
    case 0x4ee612: fn_004ee612(c); return true;
    case 0x4ee615: fn_004ee615(c); return true;
    case 0x4ee620: fn_004ee620(c); return true;
    case 0x4ee63a: fn_004ee63a(c); return true;
    case 0x4ee645: fn_004ee645(c); return true;
    case 0x4ee64d: fn_004ee64d(c); return true;
    case 0x4ee659: fn_004ee659(c); return true;
    case 0x4ee664: fn_004ee664(c); return true;
    case 0x4ee66d: fn_004ee66d(c); return true;
    case 0x4ee674: fn_004ee674(c); return true;
    case 0x4ee67d: fn_004ee67d(c); return true;
    case 0x4ee67f: fn_004ee67f(c); return true;
    case 0x4ee688: fn_004ee688(c); return true;
    case 0x4ee691: fn_004ee691(c); return true;
    case 0x4ee698: fn_004ee698(c); return true;
    case 0x4ee6a1: fn_004ee6a1(c); return true;
    case 0x4ee6a3: fn_004ee6a3(c); return true;
    case 0x4ee6ad: fn_004ee6ad(c); return true;
    case 0x4ee6b3: fn_004ee6b3(c); return true;
    case 0x4ee6b5: fn_004ee6b5(c); return true;
    case 0x4ee6b9: fn_004ee6b9(c); return true;
    case 0x4ee6bd: fn_004ee6bd(c); return true;
    case 0x4ee6c1: fn_004ee6c1(c); return true;
    case 0x4ee6d4: fn_004ee6d4(c); return true;
    case 0x4ee6ed: fn_004ee6ed(c); return true;
    case 0x4ee6f2: fn_004ee6f2(c); return true;
    case 0x4ee6f7: fn_004ee6f7(c); return true;
    case 0x4ee707: fn_004ee707(c); return true;
    case 0x4ee712: fn_004ee712(c); return true;
    case 0x4ee728: fn_004ee728(c); return true;
    case 0x4ee72b: fn_004ee72b(c); return true;
    case 0x4ee730: fn_004ee730(c); return true;
    case 0x4ee744: fn_004ee744(c); return true;
    case 0x4ee74d: fn_004ee74d(c); return true;
    case 0x4ee752: fn_004ee752(c); return true;
    case 0x4ee754: fn_004ee754(c); return true;
    case 0x4ee761: fn_004ee761(c); return true;
    case 0x4ee76b: fn_004ee76b(c); return true;
    case 0x4ee773: fn_004ee773(c); return true;
    case 0x4ee77b: fn_004ee77b(c); return true;
    case 0x4ee787: fn_004ee787(c); return true;
    case 0x4ee79c: fn_004ee79c(c); return true;
    case 0x4ee7ad: fn_004ee7ad(c); return true;
    case 0x4ee7b7: fn_004ee7b7(c); return true;
    case 0x4ee7bf: fn_004ee7bf(c); return true;
    case 0x4ee7cc: fn_004ee7cc(c); return true;
    case 0x4ee7dc: fn_004ee7dc(c); return true;
    case 0x4ee7e3: fn_004ee7e3(c); return true;
    case 0x4ee7ef: fn_004ee7ef(c); return true;
    case 0x4ee7fc: fn_004ee7fc(c); return true;
    case 0x4ee804: fn_004ee804(c); return true;
    case 0x4ee80b: fn_004ee80b(c); return true;
    case 0x4ee817: fn_004ee817(c); return true;
    case 0x4ee81b: fn_004ee81b(c); return true;
    case 0x4ee822: fn_004ee822(c); return true;
    case 0x4ee829: fn_004ee829(c); return true;
    case 0x4ee82b: fn_004ee82b(c); return true;
    case 0x4ee830: fn_004ee830(c); return true;
    case 0x4ee837: fn_004ee837(c); return true;
    case 0x4ee83d: fn_004ee83d(c); return true;
    case 0x4ee840: fn_004ee840(c); return true;
    case 0x4ee84c: fn_004ee84c(c); return true;
    case 0x4ee859: fn_004ee859(c); return true;
    case 0x4ee869: fn_004ee869(c); return true;
    case 0x4ee879: fn_004ee879(c); return true;
    case 0x4ee889: fn_004ee889(c); return true;
    case 0x4ee89c: fn_004ee89c(c); return true;
    case 0x4ee8a6: fn_004ee8a6(c); return true;
    case 0x4ee8b1: fn_004ee8b1(c); return true;
    case 0x4ee8b4: fn_004ee8b4(c); return true;
    case 0x4ee8c0: fn_004ee8c0(c); return true;
    case 0x4ee8d9: fn_004ee8d9(c); return true;
    case 0x4ee8df: fn_004ee8df(c); return true;
    case 0x4ee8e1: fn_004ee8e1(c); return true;
    case 0x4ee8ed: fn_004ee8ed(c); return true;
    case 0x4ee8f5: fn_004ee8f5(c); return true;
    case 0x4ee8ff: fn_004ee8ff(c); return true;
    case 0x4ee907: fn_004ee907(c); return true;
    case 0x4ee911: fn_004ee911(c); return true;
    case 0x4ee915: fn_004ee915(c); return true;
    case 0x4ee91e: fn_004ee91e(c); return true;
    case 0x4ee925: fn_004ee925(c); return true;
    case 0x4ee92c: fn_004ee92c(c); return true;
    case 0x4ee935: fn_004ee935(c); return true;
    case 0x4ee939: fn_004ee939(c); return true;
    case 0x4ee93d: fn_004ee93d(c); return true;
    case 0x4ee950: fn_004ee950(c); return true;
    case 0x4ee955: fn_004ee955(c); return true;
    case 0x4ee95d: fn_004ee95d(c); return true;
    case 0x4ee971: fn_004ee971(c); return true;
    case 0x4ee97a: fn_004ee97a(c); return true;
    case 0x4ee98c: fn_004ee98c(c); return true;
    case 0x4ee98f: fn_004ee98f(c); return true;
    case 0x4ee9a0: fn_004ee9a0(c); return true;
    case 0x4ee9b0: fn_004ee9b0(c); return true;
    case 0x4ee9ca: fn_004ee9ca(c); return true;
    case 0x4ee9d4: fn_004ee9d4(c); return true;
    case 0x4ee9d8: fn_004ee9d8(c); return true;
    case 0x4ee9e1: fn_004ee9e1(c); return true;
    case 0x4ee9e8: fn_004ee9e8(c); return true;
    case 0x4ee9ef: fn_004ee9ef(c); return true;
    case 0x4ee9f8: fn_004ee9f8(c); return true;
    case 0x4eea02: fn_004eea02(c); return true;
    case 0x4eea08: fn_004eea08(c); return true;
    case 0x4eea0a: fn_004eea0a(c); return true;
    case 0x4eea0e: fn_004eea0e(c); return true;
    case 0x4eea12: fn_004eea12(c); return true;
    case 0x4eea25: fn_004eea25(c); return true;
    case 0x4eea2f: fn_004eea2f(c); return true;
    case 0x4eea38: fn_004eea38(c); return true;
    case 0x4eea4a: fn_004eea4a(c); return true;
    case 0x4eea4d: fn_004eea4d(c); return true;
    case 0x4eea60: fn_004eea60(c); return true;
    case 0x4eea76: fn_004eea76(c); return true;
    case 0x4eea80: fn_004eea80(c); return true;
    case 0x4eea84: fn_004eea84(c); return true;
    case 0x4eea94: fn_004eea94(c); return true;
    case 0x4eea98: fn_004eea98(c); return true;
    case 0x4eeaa0: fn_004eeaa0(c); return true;
    case 0x4eeaa7: fn_004eeaa7(c); return true;
    case 0x4eeaaf: fn_004eeaaf(c); return true;
    case 0x4eeab8: fn_004eeab8(c); return true;
    case 0x4eeaca: fn_004eeaca(c); return true;
    case 0x4eeacd: fn_004eeacd(c); return true;
    case 0x4eeae0: fn_004eeae0(c); return true;
    case 0x4eeaf6: fn_004eeaf6(c); return true;
    case 0x4eeb00: fn_004eeb00(c); return true;
    case 0x4eeb04: fn_004eeb04(c); return true;
    case 0x4eeb14: fn_004eeb14(c); return true;
    case 0x4eeb18: fn_004eeb18(c); return true;
    case 0x4eeb20: fn_004eeb20(c); return true;
    case 0x4eeb27: fn_004eeb27(c); return true;
    case 0x4eeb2f: fn_004eeb2f(c); return true;
    case 0x4eeb38: fn_004eeb38(c); return true;
    case 0x4eeb4a: fn_004eeb4a(c); return true;
    case 0x4eeb4d: fn_004eeb4d(c); return true;
    case 0x4eeb60: fn_004eeb60(c); return true;
    case 0x4eeb75: fn_004eeb75(c); return true;
    case 0x4eeb82: fn_004eeb82(c); return true;
    case 0x4eeb89: fn_004eeb89(c); return true;
    case 0x4eeb8d: fn_004eeb8d(c); return true;
    case 0x4eeb98: fn_004eeb98(c); return true;
    case 0x4eeba6: fn_004eeba6(c); return true;
    case 0x4eebae: fn_004eebae(c); return true;
    case 0x4eebb4: fn_004eebb4(c); return true;
    case 0x4eebb6: fn_004eebb6(c); return true;
    case 0x4eebbf: fn_004eebbf(c); return true;
    case 0x4eebd1: fn_004eebd1(c); return true;
    case 0x4eebd4: fn_004eebd4(c); return true;
    case 0x4eebe0: fn_004eebe0(c); return true;
    case 0x4eebea: fn_004eebea(c); return true;
    case 0x4eebf8: fn_004eebf8(c); return true;
    case 0x4eebfa: fn_004eebfa(c); return true;
    case 0x4eec06: fn_004eec06(c); return true;
    case 0x4eec0a: fn_004eec0a(c); return true;
    case 0x4eec12: fn_004eec12(c); return true;
    case 0x4eec16: fn_004eec16(c); return true;
    case 0x4eec1e: fn_004eec1e(c); return true;
    case 0x4eec27: fn_004eec27(c); return true;
    case 0x4eec47: fn_004eec47(c); return true;
    case 0x4eec4c: fn_004eec4c(c); return true;
    case 0x4eec53: fn_004eec53(c); return true;
    case 0x4eec5a: fn_004eec5a(c); return true;
    case 0x4eec5f: fn_004eec5f(c); return true;
    case 0x4eec6a: fn_004eec6a(c); return true;
    case 0x4eec72: fn_004eec72(c); return true;
    case 0x4eec77: fn_004eec77(c); return true;
    case 0x4eec7e: fn_004eec7e(c); return true;
    case 0x4eec85: fn_004eec85(c); return true;
    case 0x4eec8a: fn_004eec8a(c); return true;
    case 0x4eec95: fn_004eec95(c); return true;
    case 0x4eec98: fn_004eec98(c); return true;
    case 0x4eeca0: fn_004eeca0(c); return true;
    case 0x4eeca9: fn_004eeca9(c); return true;
    case 0x4eecb5: fn_004eecb5(c); return true;
    case 0x4eecbd: fn_004eecbd(c); return true;
    case 0x4eecc7: fn_004eecc7(c); return true;
    case 0x4eece7: fn_004eece7(c); return true;
    case 0x4eecec: fn_004eecec(c); return true;
    case 0x4eecf3: fn_004eecf3(c); return true;
    case 0x4eecfa: fn_004eecfa(c); return true;
    case 0x4eecff: fn_004eecff(c); return true;
    case 0x4eed0a: fn_004eed0a(c); return true;
    case 0x4eed10: fn_004eed10(c); return true;
    case 0x4eed15: fn_004eed15(c); return true;
    case 0x4eed1c: fn_004eed1c(c); return true;
    case 0x4eed23: fn_004eed23(c); return true;
    case 0x4eed28: fn_004eed28(c); return true;
    case 0x4eed33: fn_004eed33(c); return true;
    case 0x4eed36: fn_004eed36(c); return true;
    case 0x4eed40: fn_004eed40(c); return true;
    case 0x4eed59: fn_004eed59(c); return true;
    case 0x4eed63: fn_004eed63(c); return true;
    case 0x4eed67: fn_004eed67(c); return true;
    case 0x4eed70: fn_004eed70(c); return true;
    case 0x4eed74: fn_004eed74(c); return true;
    case 0x4eed7c: fn_004eed7c(c); return true;
    case 0x4eed89: fn_004eed89(c); return true;
    case 0x4eed91: fn_004eed91(c); return true;
    case 0x4eed9a: fn_004eed9a(c); return true;
    case 0x4eedba: fn_004eedba(c); return true;
    case 0x4eedbf: fn_004eedbf(c); return true;
    case 0x4eedc6: fn_004eedc6(c); return true;
    case 0x4eedcd: fn_004eedcd(c); return true;
    case 0x4eedd2: fn_004eedd2(c); return true;
    case 0x4eeddd: fn_004eeddd(c); return true;
    case 0x4eede6: fn_004eede6(c); return true;
    case 0x4eedeb: fn_004eedeb(c); return true;
    case 0x4eedf2: fn_004eedf2(c); return true;
    case 0x4eedf9: fn_004eedf9(c); return true;
    case 0x4eedfe: fn_004eedfe(c); return true;
    case 0x4eee09: fn_004eee09(c); return true;
    case 0x4eee0c: fn_004eee0c(c); return true;
    case 0x4eee20: fn_004eee20(c); return true;
    case 0x4eee39: fn_004eee39(c); return true;
    case 0x4eee43: fn_004eee43(c); return true;
    case 0x4eee47: fn_004eee47(c); return true;
    case 0x4eee49: fn_004eee49(c); return true;
    case 0x4eee50: fn_004eee50(c); return true;
    case 0x4eee54: fn_004eee54(c); return true;
    case 0x4eee5c: fn_004eee5c(c); return true;
    case 0x4eee65: fn_004eee65(c); return true;
    case 0x4eee85: fn_004eee85(c); return true;
    case 0x4eee8a: fn_004eee8a(c); return true;
    case 0x4eee91: fn_004eee91(c); return true;
    case 0x4eee98: fn_004eee98(c); return true;
    case 0x4eee9d: fn_004eee9d(c); return true;
    case 0x4eeea8: fn_004eeea8(c); return true;
    case 0x4eeeb1: fn_004eeeb1(c); return true;
    case 0x4eeeb6: fn_004eeeb6(c); return true;
    case 0x4eeebd: fn_004eeebd(c); return true;
    case 0x4eeec4: fn_004eeec4(c); return true;
    case 0x4eeec9: fn_004eeec9(c); return true;
    case 0x4eeed4: fn_004eeed4(c); return true;
    case 0x4eeed7: fn_004eeed7(c); return true;
    case 0x4eeee0: fn_004eeee0(c); return true;
    case 0x4eeef9: fn_004eeef9(c); return true;
    case 0x4eef03: fn_004eef03(c); return true;
    case 0x4eef07: fn_004eef07(c); return true;
    case 0x4eef09: fn_004eef09(c); return true;
    case 0x4eef14: fn_004eef14(c); return true;
    case 0x4eef19: fn_004eef19(c); return true;
    case 0x4eef21: fn_004eef21(c); return true;
    case 0x4eef2a: fn_004eef2a(c); return true;
    case 0x4eef4a: fn_004eef4a(c); return true;
    case 0x4eef4f: fn_004eef4f(c); return true;
    case 0x4eef56: fn_004eef56(c); return true;
    case 0x4eef5d: fn_004eef5d(c); return true;
    case 0x4eef62: fn_004eef62(c); return true;
    case 0x4eef6d: fn_004eef6d(c); return true;
    case 0x4eef76: fn_004eef76(c); return true;
    case 0x4eef7b: fn_004eef7b(c); return true;
    case 0x4eef82: fn_004eef82(c); return true;
    case 0x4eef89: fn_004eef89(c); return true;
    case 0x4eef8e: fn_004eef8e(c); return true;
    case 0x4eef99: fn_004eef99(c); return true;
    case 0x4eef9c: fn_004eef9c(c); return true;
    case 0x4eefb0: fn_004eefb0(c); return true;
    case 0x4eefc9: fn_004eefc9(c); return true;
    case 0x4eefd3: fn_004eefd3(c); return true;
    case 0x4eefd7: fn_004eefd7(c); return true;
    case 0x4eefd9: fn_004eefd9(c); return true;
    case 0x4eefe6: fn_004eefe6(c); return true;
    case 0x4eeff9: fn_004eeff9(c); return true;
    case 0x4ef00d: fn_004ef00d(c); return true;
    case 0x4ef014: fn_004ef014(c); return true;
    case 0x4ef01b: fn_004ef01b(c); return true;
    case 0x4ef020: fn_004ef020(c); return true;
    case 0x4ef024: fn_004ef024(c); return true;
    case 0x4ef029: fn_004ef029(c); return true;
    case 0x4ef03d: fn_004ef03d(c); return true;
    case 0x4ef044: fn_004ef044(c); return true;
    case 0x4ef04b: fn_004ef04b(c); return true;
    case 0x4ef050: fn_004ef050(c); return true;
    case 0x4ef064: fn_004ef064(c); return true;
    case 0x4ef067: fn_004ef067(c); return true;
    case 0x4ef070: fn_004ef070(c); return true;
    case 0x4ef089: fn_004ef089(c); return true;
    case 0x4ef093: fn_004ef093(c); return true;
    case 0x4ef097: fn_004ef097(c); return true;
    case 0x4ef0a5: fn_004ef0a5(c); return true;
    case 0x4ef0a9: fn_004ef0a9(c); return true;
    case 0x4ef0b1: fn_004ef0b1(c); return true;
    case 0x4ef0bb: fn_004ef0bb(c); return true;
    case 0x4ef0c2: fn_004ef0c2(c); return true;
    case 0x4ef0cf: fn_004ef0cf(c); return true;
    case 0x4ef0d8: fn_004ef0d8(c); return true;
    case 0x4ef0f8: fn_004ef0f8(c); return true;
    case 0x4ef0fd: fn_004ef0fd(c); return true;
    case 0x4ef104: fn_004ef104(c); return true;
    case 0x4ef10b: fn_004ef10b(c); return true;
    case 0x4ef110: fn_004ef110(c); return true;
    case 0x4ef11b: fn_004ef11b(c); return true;
    case 0x4ef124: fn_004ef124(c); return true;
    case 0x4ef129: fn_004ef129(c); return true;
    case 0x4ef130: fn_004ef130(c); return true;
    case 0x4ef137: fn_004ef137(c); return true;
    case 0x4ef13c: fn_004ef13c(c); return true;
    case 0x4ef147: fn_004ef147(c); return true;
    case 0x4ef14a: fn_004ef14a(c); return true;
    case 0x4ef150: fn_004ef150(c); return true;
    case 0x4ef166: fn_004ef166(c); return true;
    case 0x4ef16d: fn_004ef16d(c); return true;
    case 0x4ef171: fn_004ef171(c); return true;
    case 0x4ef178: fn_004ef178(c); return true;
    case 0x4ef17f: fn_004ef17f(c); return true;
    case 0x4ef183: fn_004ef183(c); return true;
    case 0x4ef18b: fn_004ef18b(c); return true;
    case 0x4ef194: fn_004ef194(c); return true;
    case 0x4ef1b4: fn_004ef1b4(c); return true;
    case 0x4ef1b9: fn_004ef1b9(c); return true;
    case 0x4ef1c0: fn_004ef1c0(c); return true;
    case 0x4ef1c7: fn_004ef1c7(c); return true;
    case 0x4ef1cc: fn_004ef1cc(c); return true;
    case 0x4ef1d7: fn_004ef1d7(c); return true;
    case 0x4ef1df: fn_004ef1df(c); return true;
    case 0x4ef1e4: fn_004ef1e4(c); return true;
    case 0x4ef1eb: fn_004ef1eb(c); return true;
    case 0x4ef1f2: fn_004ef1f2(c); return true;
    case 0x4ef1f7: fn_004ef1f7(c); return true;
    case 0x4ef202: fn_004ef202(c); return true;
    case 0x4ef205: fn_004ef205(c); return true;
    case 0x4ef210: fn_004ef210(c); return true;
    case 0x4ef260: fn_004ef260(c); return true;
    case 0x4ef29a: fn_004ef29a(c); return true;
    case 0x4ef2a4: fn_004ef2a4(c); return true;
    case 0x4ef2ac: fn_004ef2ac(c); return true;
    case 0x4ef2b7: fn_004ef2b7(c); return true;
    case 0x4ef2c3: fn_004ef2c3(c); return true;
    case 0x4ef2cd: fn_004ef2cd(c); return true;
    case 0x4ef2d5: fn_004ef2d5(c); return true;
    case 0x4ef2e2: fn_004ef2e2(c); return true;
    case 0x4ef2f4: fn_004ef2f4(c); return true;
    case 0x4ef2ff: fn_004ef2ff(c); return true;
    case 0x4ef306: fn_004ef306(c); return true;
    case 0x4ef311: fn_004ef311(c); return true;
    case 0x4ef334: fn_004ef334(c); return true;
    case 0x4ef342: fn_004ef342(c); return true;
    case 0x4ef346: fn_004ef346(c); return true;
    case 0x4ef348: fn_004ef348(c); return true;
    case 0x4ef357: fn_004ef357(c); return true;
    case 0x4ef37d: fn_004ef37d(c); return true;
    case 0x4ef39f: fn_004ef39f(c); return true;
    case 0x4ef3af: fn_004ef3af(c); return true;
    case 0x4ef3ce: fn_004ef3ce(c); return true;
    case 0x4ef3df: fn_004ef3df(c); return true;
    case 0x4ef415: fn_004ef415(c); return true;
    case 0x4ef42b: fn_004ef42b(c); return true;
    case 0x4ef43b: fn_004ef43b(c); return true;
    case 0x4ef443: fn_004ef443(c); return true;
    case 0x4ef449: fn_004ef449(c); return true;
    case 0x4ef450: fn_004ef450(c); return true;
    case 0x4ef456: fn_004ef456(c); return true;
    case 0x4ef464: fn_004ef464(c); return true;
    case 0x4ef474: fn_004ef474(c); return true;
    case 0x4ef48a: fn_004ef48a(c); return true;
    case 0x4ef48d: fn_004ef48d(c); return true;
    case 0x4ef496: fn_004ef496(c); return true;
    case 0x4ef4ac: fn_004ef4ac(c); return true;
    case 0x4ef4b1: fn_004ef4b1(c); return true;
    case 0x4ef4b9: fn_004ef4b9(c); return true;
    case 0x4ef4c1: fn_004ef4c1(c); return true;
    case 0x4ef4ce: fn_004ef4ce(c); return true;
    case 0x4ef4de: fn_004ef4de(c); return true;
    case 0x4ef4ed: fn_004ef4ed(c); return true;
    case 0x4ef4f2: fn_004ef4f2(c); return true;
    case 0x4ef4fa: fn_004ef4fa(c); return true;
    case 0x4ef500: fn_004ef500(c); return true;
    case 0x4ef505: fn_004ef505(c); return true;
    case 0x4ef508: fn_004ef508(c); return true;
    case 0x4ef520: fn_004ef520(c); return true;
    case 0x4ef540: fn_004ef540(c); return true;
    case 0x4ef548: fn_004ef548(c); return true;
    case 0x4ef558: fn_004ef558(c); return true;
    case 0x4ef568: fn_004ef568(c); return true;
    case 0x4ef580: fn_004ef580(c); return true;
    case 0x4ef592: fn_004ef592(c); return true;
    case 0x4ef597: fn_004ef597(c); return true;
    case 0x4ef5a3: fn_004ef5a3(c); return true;
    case 0x4ef5ab: fn_004ef5ab(c); return true;
    case 0x4ef5b2: fn_004ef5b2(c); return true;
    case 0x4ef5b6: fn_004ef5b6(c); return true;
    case 0x4ef5bd: fn_004ef5bd(c); return true;
    case 0x4ef5c4: fn_004ef5c4(c); return true;
    case 0x4ef5cb: fn_004ef5cb(c); return true;
    case 0x4ef5d6: fn_004ef5d6(c); return true;
    case 0x4ef5d8: fn_004ef5d8(c); return true;
    case 0x4ef5e5: fn_004ef5e5(c); return true;
    case 0x4ef5e7: fn_004ef5e7(c); return true;
    case 0x4ef5f8: fn_004ef5f8(c); return true;
    case 0x4ef607: fn_004ef607(c); return true;
    case 0x4ef612: fn_004ef612(c); return true;
    case 0x4ef619: fn_004ef619(c); return true;
    case 0x4ef61d: fn_004ef61d(c); return true;
    case 0x4ef624: fn_004ef624(c); return true;
    case 0x4ef628: fn_004ef628(c); return true;
    case 0x4ef640: fn_004ef640(c); return true;
    case 0x4ef65d: fn_004ef65d(c); return true;
    case 0x4ef666: fn_004ef666(c); return true;
    case 0x4ef66e: fn_004ef66e(c); return true;
    case 0x4ef67a: fn_004ef67a(c); return true;
    case 0x4ef680: fn_004ef680(c); return true;
    case 0x4ef69c: fn_004ef69c(c); return true;
    case 0x4ef6a5: fn_004ef6a5(c); return true;
    case 0x4ef6ad: fn_004ef6ad(c); return true;
    case 0x4ef6b1: fn_004ef6b1(c); return true;
    case 0x4ef6b9: fn_004ef6b9(c); return true;
    case 0x4ef6c8: fn_004ef6c8(c); return true;
    case 0x4ef6cf: fn_004ef6cf(c); return true;
    case 0x4ef6e0: fn_004ef6e0(c); return true;
    case 0x4ef6e8: fn_004ef6e8(c); return true;
    case 0x4ef710: fn_004ef710(c); return true;
    case 0x4ef717: fn_004ef717(c); return true;
    case 0x4ef71c: fn_004ef71c(c); return true;
    case 0x4ef720: fn_004ef720(c); return true;
    case 0x4ef72f: fn_004ef72f(c); return true;
    case 0x4ef740: fn_004ef740(c); return true;
    case 0x4ef770: fn_004ef770(c); return true;
    case 0x4ef779: fn_004ef779(c); return true;
    case 0x4ef798: fn_004ef798(c); return true;
    case 0x4ef7b0: fn_004ef7b0(c); return true;
    case 0x4ef7b8: fn_004ef7b8(c); return true;
    case 0x4ef7bf: fn_004ef7bf(c); return true;
    case 0x4ef7c5: fn_004ef7c5(c); return true;
    case 0x4ef7c8: fn_004ef7c8(c); return true;
    case 0x4ef7d0: fn_004ef7d0(c); return true;
    case 0x4ef7d8: fn_004ef7d8(c); return true;
    case 0x4ef7e0: fn_004ef7e0(c); return true;
    case 0x4ef7f0: fn_004ef7f0(c); return true;
    case 0x4ef7fa: fn_004ef7fa(c); return true;
    case 0x4ef803: fn_004ef803(c); return true;
    case 0x4ef808: fn_004ef808(c); return true;
    case 0x4ef80d: fn_004ef80d(c); return true;
    case 0x4ef80f: fn_004ef80f(c); return true;
    case 0x4ef810: fn_004ef810(c); return true;
    case 0x4ef81d: fn_004ef81d(c); return true;
    case 0x4ef825: fn_004ef825(c); return true;
    case 0x4ef826: fn_004ef826(c); return true;
    case 0x4ef82d: fn_004ef82d(c); return true;
    case 0x4ef832: fn_004ef832(c); return true;
    case 0x4ef839: fn_004ef839(c); return true;
    case 0x4ef842: fn_004ef842(c); return true;
    case 0x4ef849: fn_004ef849(c); return true;
    case 0x4ef84c: fn_004ef84c(c); return true;
    case 0x4ef856: fn_004ef856(c); return true;
    case 0x4ef85f: fn_004ef85f(c); return true;
    case 0x4ef866: fn_004ef866(c); return true;
    case 0x4ef869: fn_004ef869(c); return true;
    case 0x4ef870: fn_004ef870(c); return true;
    case 0x4ef871: fn_004ef871(c); return true;
    case 0x4ef87a: fn_004ef87a(c); return true;
    case 0x4ef87b: fn_004ef87b(c); return true;
    case 0x4ef880: fn_004ef880(c); return true;
    case 0x4ef89b: fn_004ef89b(c); return true;
    case 0x4ef8a2: fn_004ef8a2(c); return true;
    case 0x4ef8a8: fn_004ef8a8(c); return true;
    case 0x4ef8b9: fn_004ef8b9(c); return true;
    case 0x4ef8c0: fn_004ef8c0(c); return true;
    case 0x4ef8c5: fn_004ef8c5(c); return true;
    case 0x4ef8c6: fn_004ef8c6(c); return true;
    case 0x4ef8cd: fn_004ef8cd(c); return true;
    case 0x4ef8d5: fn_004ef8d5(c); return true;
    case 0x4ef8da: fn_004ef8da(c); return true;
    case 0x4ef8db: fn_004ef8db(c); return true;
    case 0x4ef8e2: fn_004ef8e2(c); return true;
    case 0x4ef8e6: fn_004ef8e6(c); return true;
    case 0x4ef8ef: fn_004ef8ef(c); return true;
    case 0x4ef8f3: fn_004ef8f3(c); return true;
    case 0x4ef8fa: fn_004ef8fa(c); return true;
    case 0x4ef8ff: fn_004ef8ff(c); return true;
    case 0x4ef907: fn_004ef907(c); return true;
    case 0x4ef90b: fn_004ef90b(c); return true;
    case 0x4ef912: fn_004ef912(c); return true;
    case 0x4ef91b: fn_004ef91b(c); return true;
    case 0x4ef921: fn_004ef921(c); return true;
    case 0x4ef929: fn_004ef929(c); return true;
    case 0x4ef940: fn_004ef940(c); return true;
    case 0x4ef947: fn_004ef947(c); return true;
    case 0x4ef94c: fn_004ef94c(c); return true;
    case 0x4ef950: fn_004ef950(c); return true;
    case 0x4ef95b: fn_004ef95b(c); return true;
    case 0x4ef960: fn_004ef960(c); return true;
    case 0x4ef967: fn_004ef967(c); return true;
    case 0x4ef96c: fn_004ef96c(c); return true;
    case 0x4ef974: fn_004ef974(c); return true;
    case 0x4ef97e: fn_004ef97e(c); return true;
    case 0x4ef990: fn_004ef990(c); return true;
    case 0x4ef997: fn_004ef997(c); return true;
    case 0x4ef99e: fn_004ef99e(c); return true;
    case 0x4ef9a4: fn_004ef9a4(c); return true;
    case 0x4ef9b0: fn_004ef9b0(c); return true;
    case 0x4ef9b8: fn_004ef9b8(c); return true;
    case 0x4ef9c0: fn_004ef9c0(c); return true;
    case 0x4ef9d3: fn_004ef9d3(c); return true;
    case 0x4ef9dc: fn_004ef9dc(c); return true;
    case 0x4ef9e3: fn_004ef9e3(c); return true;
    case 0x4ef9eb: fn_004ef9eb(c); return true;
    case 0x4ef9f0: fn_004ef9f0(c); return true;
    case 0x4ef9fb: fn_004ef9fb(c); return true;
    case 0x4ef9fd: fn_004ef9fd(c); return true;
    case 0x4efa04: fn_004efa04(c); return true;
    case 0x4efa0f: fn_004efa0f(c); return true;
    case 0x4efa20: fn_004efa20(c); return true;
    case 0x4efa2f: fn_004efa2f(c); return true;
    case 0x4efa3a: fn_004efa3a(c); return true;
    case 0x4efa3f: fn_004efa3f(c); return true;
    case 0x4efa50: fn_004efa50(c); return true;
    case 0x4efa5c: fn_004efa5c(c); return true;
    case 0x4efa67: fn_004efa67(c); return true;
    case 0x4efa69: fn_004efa69(c); return true;
    case 0x4efa77: fn_004efa77(c); return true;
    case 0x4efa86: fn_004efa86(c); return true;
    case 0x4efa8b: fn_004efa8b(c); return true;
    case 0x4efa92: fn_004efa92(c); return true;
    case 0x4efa99: fn_004efa99(c); return true;
    case 0x4efa9d: fn_004efa9d(c); return true;
    case 0x4efaa7: fn_004efaa7(c); return true;
    case 0x4efaac: fn_004efaac(c); return true;
    case 0x4efab5: fn_004efab5(c); return true;
    case 0x4efaba: fn_004efaba(c); return true;
    case 0x4efac1: fn_004efac1(c); return true;
    case 0x4efad0: fn_004efad0(c); return true;
    case 0x4efad9: fn_004efad9(c); return true;
    case 0x4efae0: fn_004efae0(c); return true;
    case 0x4efae4: fn_004efae4(c); return true;
    case 0x4efaeb: fn_004efaeb(c); return true;
    case 0x4efaf3: fn_004efaf3(c); return true;
    case 0x4efb00: fn_004efb00(c); return true;
    case 0x4efb1c: fn_004efb1c(c); return true;
    case 0x4efb25: fn_004efb25(c); return true;
    case 0x4efb2e: fn_004efb2e(c); return true;
    case 0x4efb38: fn_004efb38(c); return true;
    case 0x4efb3f: fn_004efb3f(c); return true;
    case 0x4efb44: fn_004efb44(c); return true;
    case 0x4efb4e: fn_004efb4e(c); return true;
    case 0x4efb55: fn_004efb55(c); return true;
    case 0x4efb57: fn_004efb57(c); return true;
    case 0x4efb5e: fn_004efb5e(c); return true;
    case 0x4efb66: fn_004efb66(c); return true;
    case 0x4efb68: fn_004efb68(c); return true;
    case 0x4efb70: fn_004efb70(c); return true;
    case 0x4efb81: fn_004efb81(c); return true;
    case 0x4efb86: fn_004efb86(c); return true;
    case 0x4efb94: fn_004efb94(c); return true;
    case 0x4efba1: fn_004efba1(c); return true;
    case 0x4efbb1: fn_004efbb1(c); return true;
    case 0x4efbba: fn_004efbba(c); return true;
    case 0x4efbc1: fn_004efbc1(c); return true;
    case 0x4efbc5: fn_004efbc5(c); return true;
    case 0x4efbce: fn_004efbce(c); return true;
    case 0x4efbd5: fn_004efbd5(c); return true;
    case 0x4efbdd: fn_004efbdd(c); return true;
    case 0x4efbe9: fn_004efbe9(c); return true;
    case 0x4efbf1: fn_004efbf1(c); return true;
    case 0x4efbf7: fn_004efbf7(c); return true;
    case 0x4efbfc: fn_004efbfc(c); return true;
    case 0x4efc03: fn_004efc03(c); return true;
    case 0x4efc09: fn_004efc09(c); return true;
    case 0x4efc10: fn_004efc10(c); return true;
    case 0x4efc14: fn_004efc14(c); return true;
    case 0x4efc1d: fn_004efc1d(c); return true;
    case 0x4efc24: fn_004efc24(c); return true;
    case 0x4efc28: fn_004efc28(c); return true;
    case 0x4efc37: fn_004efc37(c); return true;
    case 0x4efc3d: fn_004efc3d(c); return true;
    case 0x4efc40: fn_004efc40(c); return true;
    case 0x4efc46: fn_004efc46(c); return true;
    case 0x4efc4d: fn_004efc4d(c); return true;
    case 0x4efc52: fn_004efc52(c); return true;
    case 0x4efc58: fn_004efc58(c); return true;
    case 0x4efc5c: fn_004efc5c(c); return true;
    case 0x4efc60: fn_004efc60(c); return true;
    case 0x4efc65: fn_004efc65(c); return true;
    case 0x4efc68: fn_004efc68(c); return true;
    case 0x4efc6a: fn_004efc6a(c); return true;
    case 0x4efc70: fn_004efc70(c); return true;
    case 0x4efc7c: fn_004efc7c(c); return true;
    case 0x4efc81: fn_004efc81(c); return true;
    case 0x4efc83: fn_004efc83(c); return true;
    case 0x4efcb0: fn_004efcb0(c); return true;
    case 0x4efcd5: fn_004efcd5(c); return true;
    case 0x4efce5: fn_004efce5(c); return true;
    case 0x4efcf4: fn_004efcf4(c); return true;
    case 0x4efd29: fn_004efd29(c); return true;
    case 0x4efd40: fn_004efd40(c); return true;
    case 0x4efd83: fn_004efd83(c); return true;
    case 0x4efd8a: fn_004efd8a(c); return true;
    case 0x4efd93: fn_004efd93(c); return true;
    case 0x4efdae: fn_004efdae(c); return true;
    case 0x4efdbd: fn_004efdbd(c); return true;
    case 0x4efdd0: fn_004efdd0(c); return true;
    case 0x4efdd8: fn_004efdd8(c); return true;
    case 0x4efddf: fn_004efddf(c); return true;
    case 0x4efde5: fn_004efde5(c); return true;
    case 0x4efde8: fn_004efde8(c); return true;
    case 0x4efdf0: fn_004efdf0(c); return true;
    case 0x4efe08: fn_004efe08(c); return true;
    case 0x4efe30: fn_004efe30(c); return true;
    case 0x4efe50: fn_004efe50(c); return true;
    case 0x4efe70: fn_004efe70(c); return true;
    case 0x4efea0: fn_004efea0(c); return true;
    case 0x4efeb2: fn_004efeb2(c); return true;
    case 0x4efec4: fn_004efec4(c); return true;
    case 0x4efed2: fn_004efed2(c); return true;
    case 0x4eff03: fn_004eff03(c); return true;
    case 0x4eff10: fn_004eff10(c); return true;
    case 0x4eff18: fn_004eff18(c); return true;
    case 0x4eff28: fn_004eff28(c); return true;
    case 0x4eff40: fn_004eff40(c); return true;
    case 0x4eff4a: fn_004eff4a(c); return true;
    case 0x4eff55: fn_004eff55(c); return true;
    case 0x4eff5d: fn_004eff5d(c); return true;
    case 0x4eff60: fn_004eff60(c); return true;
    case 0x4eff67: fn_004eff67(c); return true;
    case 0x4eff7e: fn_004eff7e(c); return true;
    case 0x4effb4: fn_004effb4(c); return true;
    case 0x4effc0: fn_004effc0(c); return true;
    case 0x4effc9: fn_004effc9(c); return true;
    case 0x4effd0: fn_004effd0(c); return true;
    case 0x4effd4: fn_004effd4(c); return true;
    case 0x4effdb: fn_004effdb(c); return true;
    case 0x4effe2: fn_004effe2(c); return true;
    case 0x4efff0: fn_004efff0(c); return true;
    case 0x4efff7: fn_004efff7(c); return true;
    default: return false;
    }
}
