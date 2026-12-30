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
__attribute__((noinline)) void fn_0059000b(X86 *RECOMP_CTX c) {
    {   /* 0059000b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059000c CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x590011u);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x59000cu; recomp_jump(c, 0x590011u); return;
}
__attribute__((noinline)) void fn_00590011(X86 *RECOMP_CTX c) {
    {   /* 00590011 ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 00590014 MOV dword ptr [ESI + 0x48],EAX */
    c->eip = 0x590017u; recomp_jump(c, 0x59016du); return;  /* 00590017 JMP 0x59016d */
}
__attribute__((noinline)) void fn_0059001c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + c->r[1] + 0x2u);  /* 0059001c LEA ECX,dword ptr [EAX + ECX*0x1 + 0x2] */
    {   /* 00590020 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590021 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x590026u);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x590021u; recomp_jump(c, 0x590026u); return;
}
__attribute__((noinline)) void fn_00590026(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 00590026 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[3] = c->r[0];  /* 00590029 MOV EBX,EAX */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0059002b MOV EAX,dword ptr [ESI + 0x30] */
    c->r[1] = (c->r[2] + c->r[0] + 0x7u);  /* 0059002e LEA ECX,dword ptr [EDX + EAX*0x1 + 0x7] */
    {   /* 00590032 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590033 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x590038u);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x590033u; recomp_jump(c, 0x590038u); return;
}
__attribute__((noinline)) void fn_00590038(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 00590038 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[7] = c->r[0];  /* 0059003b MOV EDI,EAX */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 0059003d MOV EAX,dword ptr [ESI + 0x30] */
    c->r[1] = (c->r[2] + c->r[0] + 0xcu);  /* 00590040 LEA ECX,dword ptr [EDX + EAX*0x1 + 0xc] */
    {   /* 00590044 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590045 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x59004au);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x590045u; recomp_jump(c, 0x59004au); return;
}
__attribute__((noinline)) void fn_0059004a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 0059004a MOV ECX,dword ptr [ESI + 0x30] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0059004d MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 00590051 FILD dword ptr [ESP + 0x1c] */
    {   /* 00590055 ADD ECX,0x10 */
        uint32_t a_ = c->r[1], b_ = 0x10u;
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
    {   /* 00590058 ADD ESP,0xc */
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
    {   /* 0059005b FMUL float ptr [0x9f9bac] */
        double v_ = (double)rdf32(0x9f9bacu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 00590061 LEA EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[1]));  /* 00590065 MOV dword ptr [ESI + 0x30],ECX */
    {   /* 00590068 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00590069 MOV ECX,ESI */
    {   /* 0059006b FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059006f CALL 0x58f770 */
        c->r[4] -= 4; wr32(c->r[4], 0x590074u);
        recomp_call(c, 0x58f770u);
    }
    c->eip = 0x59006fu; recomp_jump(c, 0x590074u); return;
}
__attribute__((noinline)) void fn_00590074(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00590074 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 00590078 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590079 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059007a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 0059007b LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0059007f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00590080 MOV ECX,ESI */
    {   /* 00590082 CALL 0x58f800 */
        c->r[4] -= 4; wr32(c->r[4], 0x590087u);
        recomp_call(c, 0x58f800u);
    }
    c->eip = 0x590082u; recomp_jump(c, 0x590087u); return;
}
__attribute__((noinline)) void fn_00590087(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 00590087 MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 0059008a MOV EDX,dword ptr [ECX] */
    {   /* 0059008c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059008e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059008f CALL dword ptr [EDX + 0x84] */
        uint32_t t_ = rd32((c->r[2] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x590095u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59008fu; recomp_jump(c, 0x590095u); return;
}
__attribute__((noinline)) void fn_00590095(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x48u));  /* 00590095 MOV EAX,dword ptr [ESI + 0x48] */
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 00590098 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0059009c SUB EAX,EDI */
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
    wr32((c->r[6] + 0x48u), (uint32_t)(c->r[0]));  /* 0059009e MOV dword ptr [ESI + 0x48],EAX */
    c->eip = 0x5900a1u; recomp_jump(c, 0x59016du); return;  /* 005900a1 JMP 0x59016d */
}
__attribute__((noinline)) void fn_005900a6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + c->r[1] + 0x2u))) & 0xffu);  /* 005900a6 MOV AL,byte ptr [EAX + ECX*0x1 + 0x2] */
    {   /* 005900aa CMP AL,0x43 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x43u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5900acu; recomp_jump(c, 0x5900bau); return; }  /* 005900ac JNE 0x5900ba */
    c->eip = 0x5900acu; recomp_jump(c, 0x5900aeu); return;
}
__attribute__((noinline)) void fn_005900ae(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x40u), (uint32_t)(0x2u));  /* 005900ae MOV dword ptr [ESI + 0x40],0x2 */
    c->eip = 0x5900b5u; recomp_jump(c, 0x59016du); return;  /* 005900b5 JMP 0x59016d */
}
__attribute__((noinline)) void fn_005900ba(X86 *RECOMP_CTX c) {
    {   /* 005900ba XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005900bc CMP AL,0x52 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x52u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 005900be SETNE CL */
    {   /* 005900c1 DEC ECX */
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
    {   /* 005900c2 AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005900c5 INC ECX */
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
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[1]));  /* 005900c6 MOV dword ptr [ESI + 0x40],ECX */
    c->eip = 0x5900c9u; recomp_jump(c, 0x59016du); return;  /* 005900c9 JMP 0x59016d */
}
__attribute__((noinline)) void fn_005900ce(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[0] + c->r[1] + 0x2u)));  /* 005900ce MOVSX EDI,byte ptr [EAX + ECX*0x1 + 0x2] */
    {   /* 005900d3 ADD EDI,-0x31 */
        uint32_t a_ = c->r[7], b_ = 0xffffffcfu;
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
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[7]));  /* 005900d6 MOV dword ptr [ESI + 0x3c],EDI */
    {   /* 005900d9 CALL 0x569460 */
        c->r[4] -= 4; wr32(c->r[4], 0x5900deu);
        recomp_call(c, 0x569460u);
    }
    c->eip = 0x5900d9u; recomp_jump(c, 0x5900deu); return;
}
__attribute__((noinline)) void fn_005900de(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + c->r[7] * 4u));  /* 005900de MOV EDX,dword ptr [EAX + EDI*0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 005900e1 MOV dword ptr [ESP + 0x14],EDX */
    c->r[3] = c->r[2];  /* 005900e5 MOV EBX,EDX */
    c->eip = 0x5900e7u; recomp_jump(c, 0x59016du); return;  /* 005900e7 JMP 0x59016d */
}
__attribute__((noinline)) void fn_005900ec(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] + c->r[1] + 0x2u);  /* 005900ec LEA EAX,dword ptr [EAX + ECX*0x1 + 0x2] */
    {   /* 005900f0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005900f1 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x5900f6u);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x5900f1u; recomp_jump(c, 0x5900f6u); return;
}
__attribute__((noinline)) void fn_005900f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005900f6 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 005900f9 MOV EDX,dword ptr [ESI + 0x30] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 005900fc MOV dword ptr [ESP + 0x14],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 00590100 FILD dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[1] + c->r[2] + 0x6u);  /* 00590104 LEA EAX,dword ptr [ECX + EDX*0x1 + 0x6] */
    {   /* 00590108 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590109 FMUL float ptr [0x9f9bac] */
        double v_ = (double)rdf32(0x9f9bacu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0059010f FSTP float ptr [ESI + 0x4c] */
        wrf32((c->r[6] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00590112 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x590117u);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x590112u; recomp_jump(c, 0x590117u); return;
}
__attribute__((noinline)) void fn_00590117(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 00590117 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 0059011a MOV EDX,dword ptr [ESI + 0x30] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0059011d MOV dword ptr [ESP + 0x18],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 00590121 FILD dword ptr [ESP + 0x18] */
    c->r[0] = (c->r[1] + c->r[2] + 0xau);  /* 00590125 LEA EAX,dword ptr [ECX + EDX*0x1 + 0xa] */
    {   /* 00590129 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059012a FMUL float ptr [0x9f9bac] */
        double v_ = (double)rdf32(0x9f9bacu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00590130 FSTP float ptr [ESI + 0x50] */
        wrf32((c->r[6] + 0x50u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00590133 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x590138u);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x590133u; recomp_jump(c, 0x590138u); return;
}
__attribute__((noinline)) void fn_00590138(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 00590138 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 0059013b MOV EDX,dword ptr [ESI + 0x30] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0059013e MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 00590142 FILD dword ptr [ESP + 0x1c] */
    c->r[0] = (c->r[1] + c->r[2] + 0xeu);  /* 00590146 LEA EAX,dword ptr [ECX + EDX*0x1 + 0xe] */
    {   /* 0059014a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059014b FMUL float ptr [0x9f9bac] */
        double v_ = (double)rdf32(0x9f9bacu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00590151 FSTP float ptr [ESI + 0x54] */
        wrf32((c->r[6] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00590154 CALL 0x9619fd */
        c->r[4] -= 4; wr32(c->r[4], 0x590159u);
        recomp_call(c, 0x9619fdu);
    }
    c->eip = 0x590154u; recomp_jump(c, 0x590159u); return;
}
__attribute__((noinline)) void fn_00590159(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00590159 MOV dword ptr [ESP + 0x20],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0059015d FILD dword ptr [ESP + 0x20] */
    {   /* 00590161 ADD ESP,0x10 */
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
    {   /* 00590164 FMUL float ptr [0x9f9bac] */
        double v_ = (double)rdf32(0x9f9bacu);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0059016a FSTP float ptr [ESI + 0x58] */
        wrf32((c->r[6] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x59016au; recomp_jump(c, 0x59016du); return;
}
__attribute__((noinline)) void fn_0059016d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059016d MOV ECX,dword ptr [ESI + 0x38] */
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 00590170 MOV EDX,dword ptr [ESI + 0x30] */
    {   /* 00590173 CMP byte ptr [ECX + EDX*0x1],0x3e */
        uint32_t ad_ = (c->r[1] + c->r[2]);
        uint32_t a_ = rd8(ad_), b_ = 0x3eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x590177u; recomp_jump(c, 0x590196u); return; }  /* 00590177 JE 0x590196 */
    c->eip = 0x590177u; recomp_jump(c, 0x590179u); return;
}
__attribute__((noinline)) void fn_00590179(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 00590179 MOV EAX,dword ptr [ESI + 0x34] */
    c->r[4] = c->r[4];  /* 0059017c LEA ESP,dword ptr [ESP] */
    c->eip = 0x59017cu; recomp_jump(c, 0x590180u); return;
}
__attribute__((noinline)) void fn_00590180(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 00590180 MOV EDX,dword ptr [ESI + 0x30] */
    {   /* 00590183 INC EDX */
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
    c->r[1] = c->r[2];  /* 00590184 MOV ECX,EDX */
    {   /* 00590186 CMP ECX,EAX */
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
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[2]));  /* 00590188 MOV dword ptr [ESI + 0x30],EDX */
    if (!c->eflags_cf) { c->eip = 0x59018bu; recomp_jump(c, 0x5901b7u); return; }  /* 0059018b JAE 0x5901b7 */
    c->eip = 0x59018bu; recomp_jump(c, 0x59018du); return;
}
__attribute__((noinline)) void fn_0059018d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 0059018d MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 00590190 CMP byte ptr [ECX + EDX*0x1],0x3e */
        uint32_t ad_ = (c->r[1] + c->r[2]);
        uint32_t a_ = rd8(ad_), b_ = 0x3eu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x590194u; recomp_jump(c, 0x590180u); return; }  /* 00590194 JNE 0x590180 */
    c->eip = 0x590194u; recomp_jump(c, 0x590196u); return;
}
__attribute__((noinline)) void fn_00590196(X86 *RECOMP_CTX c) {
    {   /* 00590196 INC dword ptr [ESI + 0x30] */
        uint32_t ad_ = (c->r[6] + 0x30u);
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
    c->eip = 0x590199u; recomp_jump(c, 0x5901b7u); return;  /* 00590199 JMP 0x5901b7 */
}
__attribute__((noinline)) void fn_0059019b(X86 *RECOMP_CTX c) {
    {   /* 0059019b CMP DL,0xa */
        uint32_t a_ = (uint8_t)c->r[2], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x59019eu; recomp_jump(c, 0x5901b7u); return; }  /* 0059019e JE 0x5901b7 */
    c->eip = 0x59019eu; recomp_jump(c, 0x5901a0u); return;
}
__attribute__((noinline)) void fn_005901a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 005901a0 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 005901a3 CMP EAX,EDI */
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
    if (!c->eflags_cf) { c->eip = 0x5901a5u; recomp_jump(c, 0x5901b7u); return; }  /* 005901a5 JAE 0x5901b7 */
    c->eip = 0x5901a5u; recomp_jump(c, 0x5901a7u); return;
}
__attribute__((noinline)) void fn_005901a7(X86 *RECOMP_CTX c) {
    {   /* 005901a7 INC EAX */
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
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 005901a8 MOV dword ptr [ESI + 0x30],EAX */
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 005901ab MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005901ae MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005901b1 CMP byte ptr [EAX + ECX*0x1],0xa */
        uint32_t ad_ = (c->r[0] + c->r[1]);
        uint32_t a_ = rd8(ad_), b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5901b5u; recomp_jump(c, 0x5901a0u); return; }  /* 005901b5 JNE 0x5901a0 */
    c->eip = 0x5901b5u; recomp_jump(c, 0x5901b7u); return;
}
__attribute__((noinline)) void fn_005901b7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x38u));  /* 005901b7 MOV EDX,dword ptr [ESI + 0x38] */
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 005901ba MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 005901bd CMP byte ptr [EDX + EAX*0x1],0xa */
        uint32_t ad_ = (c->r[2] + c->r[0]);
        uint32_t a_ = rd8(ad_), b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5901c1u; recomp_jump(c, 0x58fe80u); return; }  /* 005901c1 JNE 0x58fe80 */
    c->eip = 0x5901c1u; recomp_jump(c, 0x5901c7u); return;
}
__attribute__((noinline)) void fn_005901c7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 005901c7 MOV ECX,dword ptr [ESI + 0x38] */
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 005901ca MOV EDX,dword ptr [ESI + 0x30] */
    {   /* 005901cd CMP byte ptr [ECX + EDX*0x1],0xa */
        uint32_t ad_ = (c->r[1] + c->r[2]);
        uint32_t a_ = rd8(ad_), b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5901d1u; recomp_jump(c, 0x5901edu); return; }  /* 005901d1 JE 0x5901ed */
    c->eip = 0x5901d1u; recomp_jump(c, 0x5901d3u); return;
}
__attribute__((noinline)) void fn_005901d3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005901d3 MOV ECX,dword ptr [ESI + 0x34] */
    c->eip = 0x5901d3u; recomp_jump(c, 0x5901d6u); return;
}
__attribute__((noinline)) void fn_005901d6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x30u));  /* 005901d6 MOV EAX,dword ptr [ESI + 0x30] */
    {   /* 005901d9 CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x5901dbu; recomp_jump(c, 0x5901edu); return; }  /* 005901db JAE 0x5901ed */
    c->eip = 0x5901dbu; recomp_jump(c, 0x5901ddu); return;
}
__attribute__((noinline)) void fn_005901dd(X86 *RECOMP_CTX c) {
    {   /* 005901dd INC EAX */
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
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 005901de MOV dword ptr [ESI + 0x30],EAX */
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 005901e1 MOV EAX,dword ptr [ESI + 0x38] */
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 005901e4 MOV EDX,dword ptr [ESI + 0x30] */
    {   /* 005901e7 CMP byte ptr [EAX + EDX*0x1],0xa */
        uint32_t ad_ = (c->r[0] + c->r[2]);
        uint32_t a_ = rd8(ad_), b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5901ebu; recomp_jump(c, 0x5901d6u); return; }  /* 005901eb JNE 0x5901d6 */
    c->eip = 0x5901ebu; recomp_jump(c, 0x5901edu); return;
}
__attribute__((noinline)) void fn_005901ed(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x30u));  /* 005901ed MOV EDX,dword ptr [ESI + 0x30] */
    {   /* 005901f0 INC EDX */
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
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[2]));  /* 005901f1 MOV dword ptr [ESI + 0x30],EDX */
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 005901f4 MOV ECX,dword ptr [ESI + 0x34] */
    c->r[0] = c->r[2];  /* 005901f7 MOV EAX,EDX */
    {   /* 005901f9 CMP EAX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x5901fbu; recomp_jump(c, 0x58fe50u); return; }  /* 005901fb JB 0x58fe50 */
    c->eip = 0x5901fbu; recomp_jump(c, 0x590201u); return;
}
__attribute__((noinline)) void fn_00590201(X86 *RECOMP_CTX c) {
    {   /* 00590201 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x590201u; recomp_jump(c, 0x590203u); return;
}
__attribute__((noinline)) void fn_00590203(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 00590203 MOV EAX,dword ptr [ESI + 0x38] */
    {   /* 00590206 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590207 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x59020cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x590207u; recomp_jump(c, 0x59020cu); return;
}
__attribute__((noinline)) void fn_0059020c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0059020c MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 0059020f ADD ESP,0x4 */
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
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[7]));  /* 00590212 MOV dword ptr [ESI + 0x38],EDI */
    {   /* 00590215 CALL 0x6fd410 */
        c->r[4] -= 4; wr32(c->r[4], 0x59021au);
        recomp_call(c, 0x6fd410u);
    }
    c->eip = 0x590215u; recomp_jump(c, 0x59021au); return;
}
__attribute__((noinline)) void fn_0059021a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 0059021a MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 0059021d CALL 0x6fd780 */
        c->r[4] -= 4; wr32(c->r[4], 0x590222u);
        recomp_call(c, 0x6fd780u);
    }
    c->eip = 0x59021du; recomp_jump(c, 0x590222u); return;
}
__attribute__((noinline)) void fn_00590222(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 00590222 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 00590225 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590227 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590228 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x59022du);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x590228u; recomp_jump(c, 0x59022du); return;
}
__attribute__((noinline)) void fn_0059022d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0059022d MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00590231 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590232 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x590237u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x590232u; recomp_jump(c, 0x590237u); return;
}
__attribute__((noinline)) void fn_00590237(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 00590237 MOV dword ptr [ESP + 0x1c],EDI */
    wr16((c->r[4] + 0x22u), (uint16_t)((uint16_t)c->r[7]));  /* 0059023b MOV word ptr [ESP + 0x22],DI */
    wr16((c->r[4] + 0x20u), (uint16_t)((uint16_t)c->r[7]));  /* 00590240 MOV word ptr [ESP + 0x20],DI */
    c->eip = 0x590240u; recomp_jump(c, 0x590245u); return;
}
__attribute__((noinline)) void fn_00590245(X86 *RECOMP_CTX c) {
    {   /* 00590245 ADD ESP,0x4 */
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
    c->r[1] = (c->r[4] + 0x30u);  /* 00590248 LEA ECX,dword ptr [ESP + 0x30] */
    c->eip = 0x590248u; recomp_jump(c, 0x59024cu); return;
}
__attribute__((noinline)) void fn_0059024c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x19cu), (uint32_t)(0xffffffffu));  /* 0059024c MOV dword ptr [ESP + 0x19c],0xffffffff */
    {   /* 00590257 CALL 0x42ed30 */
        c->r[4] -= 4; wr32(c->r[4], 0x59025cu);
        recomp_call(c, 0x42ed30u);
    }
    c->eip = 0x590257u; recomp_jump(c, 0x59025cu); return;
}
__attribute__((noinline)) void fn_0059025c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x194u));  /* 0059025c MOV ECX,dword ptr [ESP + 0x194] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00590263 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x18cu));  /* 0059026a MOV ECX,dword ptr [ESP + 0x18c] */
    {   /* 00590271 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x590276u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x590271u; recomp_jump(c, 0x590276u); return;
}
__attribute__((noinline)) void fn_00590276(X86 *RECOMP_CTX c) {
    {   /* 00590276 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00590277 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00590278 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 00590279 MOV ESP,EBP */
    {   /* 0059027b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059027c RET */
}
__attribute__((noinline)) void fn_005902c0(X86 *RECOMP_CTX c) {
    {   /* 005902c0 SUB ESP,0x10 */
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
    {   /* 005902c3 PUSH 0x417 */
        uint32_t v_ = 0x417u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005902c8 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5902cdu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5902c8u; recomp_jump(c, 0x5902cdu); return;
}
__attribute__((noinline)) void fn_005902cd(X86 *RECOMP_CTX c) {
    {   /* 005902cd ADD ESP,0x4 */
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
    {   /* 005902d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5902d2u; recomp_jump(c, 0x5902dcu); return; }  /* 005902d2 JE 0x5902dc */
    c->eip = 0x5902d2u; recomp_jump(c, 0x5902d4u); return;
}
__attribute__((noinline)) void fn_005902d4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005902d4 MOV EDX,dword ptr [EAX] */
    {   /* 005902d6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005902d8 MOV ECX,EAX */
    {   /* 005902da CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x5902dcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5902dau; recomp_jump(c, 0x5902dcu); return;
}
__attribute__((noinline)) void fn_005902dc(X86 *RECOMP_CTX c) {
    {   /* 005902dc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005902dd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005902de PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005902df PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005902e1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005902e3 CALL 0x5753f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5902e8u);
        recomp_call(c, 0x5753f0u);
    }
    c->eip = 0x5902e3u; recomp_jump(c, 0x5902e8u); return;
}
__attribute__((noinline)) void fn_005902e8(X86 *RECOMP_CTX c) {
    {   /* 005902e8 ADD ESP,0x8 */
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
    c->r[3] = c->r[0];  /* 005902eb MOV EBX,EAX */
    {   /* 005902ed CALL 0x57be40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5902f2u);
        recomp_call(c, 0x57be40u);
    }
    c->eip = 0x5902edu; recomp_jump(c, 0x5902f2u); return;
}
__attribute__((noinline)) void fn_005902f2(X86 *RECOMP_CTX c) {
    {   /* 005902f2 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[3] + 0x68u));  /* 005902f6 MOV ECX,dword ptr [EBX + 0x68] */
    {   /* 005902f9 PUSH 0xa25e18 */
        uint32_t v_ = 0xa25e18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005902fe CALL 0x5835c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x590303u);
        recomp_call(c, 0x5835c0u);
    }
    c->eip = 0x5902feu; recomp_jump(c, 0x590303u); return;
}
__attribute__((noinline)) void fn_00590303(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00590303 MOV EDI,EAX */
    c->r[1] = c->r[7];  /* 00590305 MOV ECX,EDI */
    {   /* 00590307 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x59030cu);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x590307u; recomp_jump(c, 0x59030cu); return;
}
__attribute__((noinline)) void fn_0059030c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059030c MOV ESI,EAX */
    {   /* 0059030e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x590310u; recomp_jump(c, 0x5904beu); return; }  /* 00590310 JE 0x5904be */
    c->eip = 0x590310u; recomp_jump(c, 0x590316u); return;
}
__attribute__((noinline)) void fn_00590316(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00590316 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00590318 MOV ECX,ESI */
    {   /* 0059031a CALL dword ptr [EAX + 0x34] */
        uint32_t t_ = rd32((c->r[0] + 0x34u));
        c->r[4] -= 4; wr32(c->r[4], 0x59031du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x59031au; recomp_jump(c, 0x59031du); return;
}
__attribute__((noinline)) void fn_0059031d(X86 *RECOMP_CTX c) {
    {   /* 0059031d CMP EAX,0x417 */
        uint32_t a_ = c->r[0], b_ = 0x417u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x590322u; recomp_jump(c, 0x5904afu); return; }  /* 00590322 JNE 0x5904af */
    c->eip = 0x590322u; recomp_jump(c, 0x590328u); return;
}
__attribute__((noinline)) void fn_00590328(X86 *RECOMP_CTX c) {
    {   /* 00590328 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059032a PUSH 0xabef44 */
        uint32_t v_ = 0xabef44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059032f PUSH 0xabe828 */
        uint32_t v_ = 0xabe828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590334 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590336 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590337 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x59033cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x590337u; recomp_jump(c, 0x59033cu); return;
}
__attribute__((noinline)) void fn_0059033c(X86 *RECOMP_CTX c) {
    {   /* 0059033c ADD ESP,0x14 */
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
    {   /* 0059033f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00590340 MOV ECX,ESI */
    {   /* 00590342 CALL 0x577b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x590347u);
        recomp_call(c, 0x577b60u);
    }
    c->eip = 0x590342u; recomp_jump(c, 0x590347u); return;
}
__attribute__((noinline)) void fn_00590347(X86 *RECOMP_CTX c) {
    {   /* 00590347 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590349 PUSH 0xabf460 */
        uint32_t v_ = 0xabf460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059034e PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590353 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590355 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590356 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x59035bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x590356u; recomp_jump(c, 0x59035bu); return;
}
__attribute__((noinline)) void fn_0059035b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0059035b MOV ESI,EAX */
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 0059035d MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 00590360 ADD ESP,0x14 */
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
    {   /* 00590363 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x590365u; recomp_jump(c, 0x59037du); return; }  /* 00590365 JNE 0x59037d */
    c->eip = 0x590365u; recomp_jump(c, 0x590367u); return;
}
__attribute__((noinline)) void fn_00590367(X86 *RECOMP_CTX c) {
    {   /* 00590367 PUSH 0xa27db8 */
        uint32_t v_ = 0xa27db8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059036c CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x590371u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x59036cu; recomp_jump(c, 0x590371u); return;
}
__attribute__((noinline)) void fn_00590371(X86 *RECOMP_CTX c) {
    {   /* 00590371 ADD ESP,0x4 */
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
    {   /* 00590374 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00590375 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00590376 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00590378 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00590379 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0059037c RET */
}
__attribute__((noinline)) void fn_0059037d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae27ccu)) & 0xffu);  /* 0059037d MOV AL,byte ptr [0xae27cc] */
    {   /* 00590382 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x590384u; recomp_jump(c, 0x5903deu); return; }  /* 00590384 JE 0x5903de */
    c->eip = 0x590384u; recomp_jump(c, 0x590386u); return;
}
__attribute__((noinline)) void fn_00590386(X86 *RECOMP_CTX c) {
    {   /* 00590386 PUSH 0xa27da8 */
        uint32_t v_ = 0xa27da8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059038b MOV ECX,EDI */
    {   /* 0059038d CALL 0x57cbd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x590392u);
        recomp_call(c, 0x57cbd0u);
    }
    c->eip = 0x59038du; recomp_jump(c, 0x590392u); return;
}
__attribute__((noinline)) void fn_00590392(X86 *RECOMP_CTX c) {
    {   /* 00590392 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x590394u; recomp_jump(c, 0x5903a4u); return; }  /* 00590394 JE 0x5903a4 */
    c->eip = 0x590394u; recomp_jump(c, 0x590396u); return;
}
__attribute__((noinline)) void fn_00590396(X86 *RECOMP_CTX c) {
    {   /* 00590396 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590398 PUSH 0xfa7 */
        uint32_t v_ = 0xfa7u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0059039d MOV ECX,EAX */
    {   /* 0059039f CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5903a4u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x59039fu; recomp_jump(c, 0x5903a4u); return;
}
__attribute__((noinline)) void fn_005903a4(X86 *RECOMP_CTX c) {
    {   /* 005903a4 PUSH 0x414 */
        uint32_t v_ = 0x414u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005903a9 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x5903aeu);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x5903a9u; recomp_jump(c, 0x5903aeu); return;
}
__attribute__((noinline)) void fn_005903ae(X86 *RECOMP_CTX c) {
    {   /* 005903ae ADD ESP,0x4 */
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
    {   /* 005903b1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5903b3u; recomp_jump(c, 0x5903deu); return; }  /* 005903b3 JE 0x5903de */
    c->eip = 0x5903b3u; recomp_jump(c, 0x5903b5u); return;
}
__attribute__((noinline)) void fn_005903b5(X86 *RECOMP_CTX c) {
    {   /* 005903b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005903b7 PUSH 0xabf47c */
        uint32_t v_ = 0xabf47cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005903bc PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005903c1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005903c3 MOV ECX,EAX */
    {   /* 005903c5 CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x5903cau);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x5903c5u; recomp_jump(c, 0x5903cau); return;
}
__attribute__((noinline)) void fn_005903ca(X86 *RECOMP_CTX c) {
    {   /* 005903ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005903cb CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5903d0u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5903cbu; recomp_jump(c, 0x5903d0u); return;
}
__attribute__((noinline)) void fn_005903d0(X86 *RECOMP_CTX c) {
    {   /* 005903d0 ADD ESP,0x14 */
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
    {   /* 005903d3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5903d5u; recomp_jump(c, 0x5903deu); return; }  /* 005903d5 JE 0x5903de */
    c->eip = 0x5903d5u; recomp_jump(c, 0x5903d7u); return;
}
__attribute__((noinline)) void fn_005903d7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 005903d7 MOV ECX,EAX */
    {   /* 005903d9 CALL 0x5a7670 */
        c->r[4] -= 4; wr32(c->r[4], 0x5903deu);
        recomp_call(c, 0x5a7670u);
    }
    c->eip = 0x5903d9u; recomp_jump(c, 0x5903deu); return;
}
__attribute__((noinline)) void fn_005903de(X86 *RECOMP_CTX c) {
    {   /* 005903de PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005903e3 MOV ECX,EDI */
    {   /* 005903e5 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5903eau);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x5903e5u; recomp_jump(c, 0x5903eau); return;
}
__attribute__((noinline)) void fn_005903ea(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b74u));  /* 005903ea FLD float ptr [0xa25b74] */
    {   /* 005903f0 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005903f2 FNSTSW AX */
    {   /* 005903f4 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x5903f7u; recomp_jump(c, 0x590414u); return; }  /* 005903f7 JNP 0x590414 */
    c->eip = 0x5903f7u; recomp_jump(c, 0x5903f9u); return;
}
__attribute__((noinline)) void fn_005903f9(X86 *RECOMP_CTX c) {
    {   /* 005903f9 PUSH 0xfa5 */
        uint32_t v_ = 0xfa5u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005903fe MOV ECX,EDI */
    {   /* 00590400 CALL 0x57c6b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x590405u);
        recomp_call(c, 0x57c6b0u);
    }
    c->eip = 0x590400u; recomp_jump(c, 0x590405u); return;
}
__attribute__((noinline)) void fn_00590405(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa25b78u));  /* 00590405 FLD float ptr [0xa25b78] */
    {   /* 0059040b FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0059040d FNSTSW AX */
    {   /* 0059040f TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x590412u; recomp_jump(c, 0x590425u); return; }  /* 00590412 JP 0x590425 */
    c->eip = 0x590412u; recomp_jump(c, 0x590414u); return;
}
__attribute__((noinline)) void fn_00590414(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00590414 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00590418 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590419 PUSH 0xfab */
        uint32_t v_ = 0xfabu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0059041e MOV ECX,EDI */
    {   /* 00590420 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x590425u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x590420u; recomp_jump(c, 0x590425u); return;
}
__attribute__((noinline)) void fn_00590425(X86 *RECOMP_CTX c) {
    {   /* 00590425 CMP byte ptr [EBX + 0x8],0x1 */
        uint32_t ad_ = (c->r[3] + 0x8u);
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
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00590429 SETNE DL */
    c->r[0] = (uint32_t)((uint8_t)c->r[2]);  /* 0059042c MOVZX EAX,DL */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0059042f MOV dword ptr [ESP + 0xc],EAX */
    {   /* 00590433 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00590434 MOV ECX,EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 00590436 FILD dword ptr [ESP + 0x10] */
    {   /* 0059043a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0059043d PUSH 0xfae */
        uint32_t v_ = 0xfaeu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00590442 CALL 0x5800a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x590447u);
        recomp_call(c, 0x5800a0u);
    }
    c->eip = 0x590442u; recomp_jump(c, 0x590447u); return;
}
__attribute__((noinline)) void fn_00590447(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00590447 MOV ECX,ESI */
    {   /* 00590449 CALL 0x58fc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x59044eu);
        recomp_call(c, 0x58fc70u);
    }
    c->eip = 0x590449u; recomp_jump(c, 0x59044eu); return;
}
__attribute__((noinline)) void fn_0059044e(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32(0xab3108u));  /* 0059044e FILD dword ptr [0xab3108] */
    {   /* 00590454 FIDIV dword ptr [0xab3104] */
        double v_ = (double)(int32_t)rd32(0xab3104u);
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    fpush(c, (double)rdf32(0x9edbf8u));  /* 0059045a FLD float ptr [0x9edbf8] */
    {   /* 00590460 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00590462 FNSTSW AX */
    {   /* 00590464 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x590467u; recomp_jump(c, 0x5904a6u); return; }  /* 00590467 JNP 0x5904a6 */
    c->eip = 0x590467u; recomp_jump(c, 0x590469u); return;
}
__attribute__((noinline)) void fn_00590469(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 00590469 MOV ECX,dword ptr [ESI + 0x28] */
    c->r[1] = rd32((c->r[1] + 0x24u));  /* 0059046c MOV ECX,dword ptr [ECX + 0x24] */
    c->r[0] = (c->r[1] + 0x13cu);  /* 0059046f LEA EAX,dword ptr [ECX + 0x13c] */
    c->r[6] = c->r[0];  /* 00590475 MOV ESI,EAX */
    c->r[2] = rd32(c->r[6]);  /* 00590477 MOV EDX,dword ptr [ESI] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 00590479 MOV dword ptr [ESP + 0x10],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0059047d FLD float ptr [ESP + 0x10] */
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 00590481 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 00590484 FADD float ptr [0xa27da4] */
        double v_ = (double)rdf32(0xa27da4u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0059048a MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 0059048d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0059048f FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00590493 MOV EDI,dword ptr [ESP + 0x14] */
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 00590497 MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00590499 MOV dword ptr [EAX + 0x4],EDX */
    {   /* 0059049c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[6]));  /* 0059049e MOV dword ptr [EAX + 0x8],ESI */
    {   /* 005904a1 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5904a6u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x5904a1u; recomp_jump(c, 0x5904a6u); return;
}
__attribute__((noinline)) void fn_005904a6(X86 *RECOMP_CTX c) {
    {   /* 005904a6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005904a7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005904a8 MOV AL,0x1 */
    {   /* 005904aa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005904ab ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005904ae RET */
}
__attribute__((noinline)) void fn_005904af(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 005904af MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 005904b2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5904b4u; recomp_jump(c, 0x5904beu); return; }  /* 005904b4 JE 0x5904be */
    c->eip = 0x5904b4u; recomp_jump(c, 0x5904b6u); return;
}
__attribute__((noinline)) void fn_005904b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005904b6 MOV EAX,dword ptr [ESI] */
    {   /* 005904b8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005904ba MOV ECX,ESI */
    {   /* 005904bc CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x5904beu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5904bcu; recomp_jump(c, 0x5904beu); return;
}
__attribute__((noinline)) void fn_005904be(X86 *RECOMP_CTX c) {
    {   /* 005904be POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005904bf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005904c0 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005904c2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005904c3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005904c6 RET */
}
bool unit_0059000b(X86* c, uint32_t va) {
    switch (va) {
    case 0x59000b: fn_0059000b(c); return true;
    case 0x590011: fn_00590011(c); return true;
    case 0x59001c: fn_0059001c(c); return true;
    case 0x590026: fn_00590026(c); return true;
    case 0x590038: fn_00590038(c); return true;
    case 0x59004a: fn_0059004a(c); return true;
    case 0x590074: fn_00590074(c); return true;
    case 0x590087: fn_00590087(c); return true;
    case 0x590095: fn_00590095(c); return true;
    case 0x5900a6: fn_005900a6(c); return true;
    case 0x5900ae: fn_005900ae(c); return true;
    case 0x5900ba: fn_005900ba(c); return true;
    case 0x5900ce: fn_005900ce(c); return true;
    case 0x5900de: fn_005900de(c); return true;
    case 0x5900ec: fn_005900ec(c); return true;
    case 0x5900f6: fn_005900f6(c); return true;
    case 0x590117: fn_00590117(c); return true;
    case 0x590138: fn_00590138(c); return true;
    case 0x590159: fn_00590159(c); return true;
    case 0x59016d: fn_0059016d(c); return true;
    case 0x590179: fn_00590179(c); return true;
    case 0x590180: fn_00590180(c); return true;
    case 0x59018d: fn_0059018d(c); return true;
    case 0x590196: fn_00590196(c); return true;
    case 0x59019b: fn_0059019b(c); return true;
    case 0x5901a0: fn_005901a0(c); return true;
    case 0x5901a7: fn_005901a7(c); return true;
    case 0x5901b7: fn_005901b7(c); return true;
    case 0x5901c7: fn_005901c7(c); return true;
    case 0x5901d3: fn_005901d3(c); return true;
    case 0x5901d6: fn_005901d6(c); return true;
    case 0x5901dd: fn_005901dd(c); return true;
    case 0x5901ed: fn_005901ed(c); return true;
    case 0x590201: fn_00590201(c); return true;
    case 0x590203: fn_00590203(c); return true;
    case 0x59020c: fn_0059020c(c); return true;
    case 0x59021a: fn_0059021a(c); return true;
    case 0x590222: fn_00590222(c); return true;
    case 0x59022d: fn_0059022d(c); return true;
    case 0x590237: fn_00590237(c); return true;
    case 0x590245: fn_00590245(c); return true;
    case 0x59024c: fn_0059024c(c); return true;
    case 0x59025c: fn_0059025c(c); return true;
    case 0x590276: fn_00590276(c); return true;
    case 0x5902c0: fn_005902c0(c); return true;
    case 0x5902cd: fn_005902cd(c); return true;
    case 0x5902d4: fn_005902d4(c); return true;
    case 0x5902dc: fn_005902dc(c); return true;
    case 0x5902e8: fn_005902e8(c); return true;
    case 0x5902f2: fn_005902f2(c); return true;
    case 0x590303: fn_00590303(c); return true;
    case 0x59030c: fn_0059030c(c); return true;
    case 0x590316: fn_00590316(c); return true;
    case 0x59031d: fn_0059031d(c); return true;
    case 0x590328: fn_00590328(c); return true;
    case 0x59033c: fn_0059033c(c); return true;
    case 0x590347: fn_00590347(c); return true;
    case 0x59035b: fn_0059035b(c); return true;
    case 0x590367: fn_00590367(c); return true;
    case 0x590371: fn_00590371(c); return true;
    case 0x59037d: fn_0059037d(c); return true;
    case 0x590386: fn_00590386(c); return true;
    case 0x590392: fn_00590392(c); return true;
    case 0x590396: fn_00590396(c); return true;
    case 0x5903a4: fn_005903a4(c); return true;
    case 0x5903ae: fn_005903ae(c); return true;
    case 0x5903b5: fn_005903b5(c); return true;
    case 0x5903ca: fn_005903ca(c); return true;
    case 0x5903d0: fn_005903d0(c); return true;
    case 0x5903d7: fn_005903d7(c); return true;
    case 0x5903de: fn_005903de(c); return true;
    case 0x5903ea: fn_005903ea(c); return true;
    case 0x5903f9: fn_005903f9(c); return true;
    case 0x590405: fn_00590405(c); return true;
    case 0x590414: fn_00590414(c); return true;
    case 0x590425: fn_00590425(c); return true;
    case 0x590447: fn_00590447(c); return true;
    case 0x59044e: fn_0059044e(c); return true;
    case 0x590469: fn_00590469(c); return true;
    case 0x5904a6: fn_005904a6(c); return true;
    case 0x5904af: fn_005904af(c); return true;
    case 0x5904b6: fn_005904b6(c); return true;
    case 0x5904be: fn_005904be(c); return true;
    default: return false;
    }
}
