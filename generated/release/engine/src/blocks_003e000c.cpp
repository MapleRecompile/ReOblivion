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
__attribute__((noinline)) void fn_007e000c(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + c->r[1] + 0x4u)));  /* 007e000c FLD float ptr [ESI + ECX*0x1 + 0x4] */
    fpush(c, (double)rdf32((c->r[1] + c->r[2] + 0x4u)));  /* 007e0010 FLD float ptr [ECX + EDX*0x1 + 0x4] */
    {   /* 007e0014 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007e0016 FNSTSW AX */
    {   /* 007e0018 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7e001bu; recomp_jump(c, 0x7e0078u); return; }  /* 007e001b JP 0x7e0078 */
    c->eip = 0x7e001bu; recomp_jump(c, 0x7e001du); return;
}
__attribute__((noinline)) void fn_007e001d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + c->r[1] + 0x8u)));  /* 007e001d FLD float ptr [ESI + ECX*0x1 + 0x8] */
    fpush(c, (double)rdf32((c->r[1] + c->r[2] + 0x8u)));  /* 007e0021 FLD float ptr [ECX + EDX*0x1 + 0x8] */
    {   /* 007e0025 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007e0027 FNSTSW AX */
    {   /* 007e0029 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7e002cu; recomp_jump(c, 0x7e0078u); return; }  /* 007e002c JP 0x7e0078 */
    c->eip = 0x7e002cu; recomp_jump(c, 0x7e002eu); return;
}
__attribute__((noinline)) void fn_007e002e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + c->r[1] + 0xcu)));  /* 007e002e FLD float ptr [ESI + ECX*0x1 + 0xc] */
    fpush(c, (double)rdf32((c->r[1] + c->r[2] + 0xcu)));  /* 007e0032 FLD float ptr [ECX + EDX*0x1 + 0xc] */
    {   /* 007e0036 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007e0038 FNSTSW AX */
    {   /* 007e003a TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7e003du; recomp_jump(c, 0x7e0078u); return; }  /* 007e003d JP 0x7e0078 */
    c->eip = 0x7e003du; recomp_jump(c, 0x7e003fu); return;
}
__attribute__((noinline)) void fn_007e003f(X86 *RECOMP_CTX c) {
    {   /* 007e003f INC EDI */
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
    {   /* 007e0040 CMP DI,BX */
        uint32_t a_ = (uint16_t)c->r[7], b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7e0043u; recomp_jump(c, 0x7dfff7u); return; }  /* 007e0043 JB 0x7dfff7 */
    c->eip = 0x7e0043u; recomp_jump(c, 0x7e0045u); return;
}
__attribute__((noinline)) void fn_007e0045(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 007e0045 MOV ESI,dword ptr [ESP + 0x10] */
    c->eip = 0x7e0045u; recomp_jump(c, 0x7e0049u); return;
}
__attribute__((noinline)) void fn_007e0049(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 007e0049 MOV EDX,dword ptr [EBP + 0x8] */
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 007e004c MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 007e004f XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7e004fu; recomp_jump(c, 0x7e0051u); return;
}
__attribute__((noinline)) void fn_007e0051(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[1]);  /* 007e0051 MOVZX EAX,CX */
    c->r[7] = rd32((c->r[6] + c->r[0] * 4u + 0x8u));  /* 007e0054 MOV EDI,dword ptr [ESI + EAX*0x4 + 0x8] */
    c->r[3] = rd32((c->r[2] + c->r[0] * 4u + 0x8u));  /* 007e0058 MOV EBX,dword ptr [EDX + EAX*0x4 + 0x8] */
    {   /* 007e005c CMP EDI,EBX */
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
    c->r[0] = (c->r[0] * 4u + 0x8u);  /* 007e005e LEA EAX,dword ptr [EAX*0x4 + 0x8] */
    if (!c->eflags_zf) { c->eip = 0x7e0065u; recomp_jump(c, 0x7e0078u); return; }  /* 007e0065 JNE 0x7e0078 */
    c->eip = 0x7e0065u; recomp_jump(c, 0x7e0067u); return;
}
__attribute__((noinline)) void fn_007e0067(X86 *RECOMP_CTX c) {
    {   /* 007e0067 INC ECX */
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
    {   /* 007e0068 CMP CX,0xa */
        uint32_t a_ = (uint16_t)c->r[1], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7e006cu; recomp_jump(c, 0x7e0051u); return; }  /* 007e006c JB 0x7e0051 */
    c->eip = 0x7e006cu; recomp_jump(c, 0x7e006eu); return;
}
__attribute__((noinline)) void fn_007e006e(X86 *RECOMP_CTX c) {
    {   /* 007e006e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007e006f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007e0070 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007e0071 MOV AL,0x1 */
    {   /* 007e0073 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007e0074 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007e0075 RET 0x4 */
}
__attribute__((noinline)) void fn_007e0078(X86 *RECOMP_CTX c) {
    {   /* 007e0078 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007e0079 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007e007a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007e007b XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e007d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007e007e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007e007f RET 0x4 */
}
__attribute__((noinline)) void fn_007e06d0(X86 *RECOMP_CTX c) {
    {   /* 007e06d0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e06d2 PUSH 0x98cf38 */
        uint32_t v_ = 0x98cf38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007e06d7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007e06dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007e06de MOV dword ptr FS:[0x0],ESP */
    {   /* 007e06e5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e06e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e06e7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007e06e8 MOV EDI,ECX */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 007e06ea MOV dword ptr [ESP + 0x8],EDI */
    c->r[6] = rd32((c->r[7] + 0x14u));  /* 007e06ee MOV ESI,dword ptr [EDI + 0x14] */
    {   /* 007e06f1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 007e06f3 MOV dword ptr [ESP + 0x14],0x0 */
    wr32((c->r[7] + 0x8u), (uint32_t)(0x0u));  /* 007e06fb MOV dword ptr [EDI + 0x8],0x0 */
    if (c->eflags_zf) { c->eip = 0x7e0702u; recomp_jump(c, 0x7e073cu); return; }  /* 007e0702 JE 0x7e073c */
    c->eip = 0x7e0702u; recomp_jump(c, 0x7e0704u); return;
}
__attribute__((noinline)) void fn_007e0704(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 007e0704 MOV ECX,dword ptr [ESI] */
    {   /* 007e0706 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7e0708u; recomp_jump(c, 0x7e0725u); return; }  /* 007e0708 JE 0x7e0725 */
    c->eip = 0x7e0708u; recomp_jump(c, 0x7e070au); return;
}
__attribute__((noinline)) void fn_007e070a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0xfffffffcu));  /* 007e070a MOV EDX,dword ptr [ECX + -0x4] */
    {   /* 007e070d TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[1] + 0xfffffffcu);  /* 007e070f LEA EAX,dword ptr [ECX + -0x4] */
    if (c->eflags_zf) { c->eip = 0x7e0712u; recomp_jump(c, 0x7e071cu); return; }  /* 007e0712 JE 0x7e071c */
    c->eip = 0x7e0712u; recomp_jump(c, 0x7e0714u); return;
}
__attribute__((noinline)) void fn_007e0714(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 007e0714 MOV EAX,dword ptr [ECX] */
    {   /* 007e0716 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0718 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x7e071au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7e0718u; recomp_jump(c, 0x7e071au); return;
}
__attribute__((noinline)) void fn_007e071a(X86 *RECOMP_CTX c) {
    c->eip = 0x7e071au; recomp_jump(c, 0x7e0725u); return;  /* 007e071a JMP 0x7e0725 */
}
__attribute__((noinline)) void fn_007e071c(X86 *RECOMP_CTX c) {
    {   /* 007e071c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e071d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0722u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7e071du; recomp_jump(c, 0x7e0722u); return;
}
__attribute__((noinline)) void fn_007e0722(X86 *RECOMP_CTX c) {
    {   /* 007e0722 ADD ESP,0x4 */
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
    c->eip = 0x7e0722u; recomp_jump(c, 0x7e0725u); return;
}
__attribute__((noinline)) void fn_007e0725(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 007e0725 MOV ECX,dword ptr [ESI + 0x8] */
    {   /* 007e0728 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7e072au; recomp_jump(c, 0x7e0733u); return; }  /* 007e072a JE 0x7e0733 */
    c->eip = 0x7e072au; recomp_jump(c, 0x7e072cu); return;
}
__attribute__((noinline)) void fn_007e072c(X86 *RECOMP_CTX c) {
    {   /* 007e072c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e072e CALL 0x7df5b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0733u);
        recomp_call(c, 0x7df5b0u);
    }
    c->eip = 0x7e072eu; recomp_jump(c, 0x7e0733u); return;
}
__attribute__((noinline)) void fn_007e0733(X86 *RECOMP_CTX c) {
    {   /* 007e0733 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0734 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0739u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7e0734u; recomp_jump(c, 0x7e0739u); return;
}
__attribute__((noinline)) void fn_007e0739(X86 *RECOMP_CTX c) {
    {   /* 007e0739 ADD ESP,0x4 */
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
    c->eip = 0x7e0739u; recomp_jump(c, 0x7e073cu); return;
}
__attribute__((noinline)) void fn_007e073c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 007e073c MOV ECX,dword ptr [EDI] */
    {   /* 007e073e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e073f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0744u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7e073fu; recomp_jump(c, 0x7e0744u); return;
}
__attribute__((noinline)) void fn_007e0744(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007e0744 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 007e0748 ADD ESP,0x4 */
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
    {   /* 007e074b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007e074c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007e074d MOV dword ptr FS:[0x0],ECX */
    {   /* 007e0754 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007e0757 RET */
}
__attribute__((noinline)) void fn_007e0760(X86 *RECOMP_CTX c) {
    {   /* 007e0760 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007e0761 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 007e0763 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 007e0766 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa4c9ccu));  /* 007e0768 MOV dword ptr [ESI],0xa4c9cc */
    if (c->eflags_zf) { c->eip = 0x7e076eu; recomp_jump(c, 0x7e078fu); return; }  /* 007e076e JE 0x7e078f */
    c->eip = 0x7e076eu; recomp_jump(c, 0x7e0770u); return;
}
__attribute__((noinline)) void fn_007e0770(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 007e0770 MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 007e0773 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0xfffffffcu);  /* 007e0774 LEA EDI,dword ptr [EAX + -0x4] */
    {   /* 007e0777 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e077c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e077d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e077f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0780 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0785u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x7e0780u; recomp_jump(c, 0x7e0785u); return;
}
__attribute__((noinline)) void fn_007e0785(X86 *RECOMP_CTX c) {
    {   /* 007e0785 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0786 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e078bu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7e0786u; recomp_jump(c, 0x7e078bu); return;
}
__attribute__((noinline)) void fn_007e078b(X86 *RECOMP_CTX c) {
    {   /* 007e078b ADD ESP,0x4 */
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
    {   /* 007e078e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x7e078eu; recomp_jump(c, 0x7e078fu); return;
}
__attribute__((noinline)) void fn_007e078f(X86 *RECOMP_CTX c) {
    {   /* 007e078f TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7e0794u; recomp_jump(c, 0x7e079fu); return; }  /* 007e0794 JE 0x7e079f */
    c->eip = 0x7e0794u; recomp_jump(c, 0x7e0796u); return;
}
__attribute__((noinline)) void fn_007e0796(X86 *RECOMP_CTX c) {
    {   /* 007e0796 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0797 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e079cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7e0797u; recomp_jump(c, 0x7e079cu); return;
}
__attribute__((noinline)) void fn_007e079c(X86 *RECOMP_CTX c) {
    {   /* 007e079c ADD ESP,0x4 */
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
    c->eip = 0x7e079cu; recomp_jump(c, 0x7e079fu); return;
}
__attribute__((noinline)) void fn_007e079f(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007e079f MOV EAX,ESI */
    {   /* 007e07a1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007e07a2 RET 0x4 */
}
__attribute__((noinline)) void fn_007e07b0(X86 *RECOMP_CTX c) {
    {   /* 007e07b0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007e07b1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 007e07b3 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 007e07b6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa4c9d0u));  /* 007e07b8 MOV dword ptr [ESI],0xa4c9d0 */
    if (c->eflags_zf) { c->eip = 0x7e07beu; recomp_jump(c, 0x7e07dfu); return; }  /* 007e07be JE 0x7e07df */
    c->eip = 0x7e07beu; recomp_jump(c, 0x7e07c0u); return;
}
__attribute__((noinline)) void fn_007e07c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 007e07c0 MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 007e07c3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0xfffffffcu);  /* 007e07c4 LEA EDI,dword ptr [EAX + -0x4] */
    {   /* 007e07c7 PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e07cc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e07cd PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e07cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e07d0 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x7e07d5u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x7e07d0u; recomp_jump(c, 0x7e07d5u); return;
}
__attribute__((noinline)) void fn_007e07d5(X86 *RECOMP_CTX c) {
    {   /* 007e07d5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e07d6 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e07dbu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7e07d6u; recomp_jump(c, 0x7e07dbu); return;
}
__attribute__((noinline)) void fn_007e07db(X86 *RECOMP_CTX c) {
    {   /* 007e07db ADD ESP,0x4 */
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
    {   /* 007e07de POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x7e07deu; recomp_jump(c, 0x7e07dfu); return;
}
__attribute__((noinline)) void fn_007e07df(X86 *RECOMP_CTX c) {
    {   /* 007e07df TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7e07e4u; recomp_jump(c, 0x7e07efu); return; }  /* 007e07e4 JE 0x7e07ef */
    c->eip = 0x7e07e4u; recomp_jump(c, 0x7e07e6u); return;
}
__attribute__((noinline)) void fn_007e07e6(X86 *RECOMP_CTX c) {
    {   /* 007e07e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e07e7 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e07ecu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7e07e7u; recomp_jump(c, 0x7e07ecu); return;
}
__attribute__((noinline)) void fn_007e07ec(X86 *RECOMP_CTX c) {
    {   /* 007e07ec ADD ESP,0x4 */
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
    c->eip = 0x7e07ecu; recomp_jump(c, 0x7e07efu); return;
}
__attribute__((noinline)) void fn_007e07ef(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007e07ef MOV EAX,ESI */
    {   /* 007e07f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007e07f2 RET 0x4 */
}
__attribute__((noinline)) void fn_007e0800(X86 *RECOMP_CTX c) {
    {   /* 007e0800 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0802 PUSH 0x98ce0b */
        uint32_t v_ = 0x98ce0bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007e0807 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007e080d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007e080e MOV dword ptr FS:[0x0],ESP */
    {   /* 007e0815 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0816 PUSH 0x18 */
        uint32_t v_ = 0x18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0818 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e081du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7e0818u; recomp_jump(c, 0x7e081du); return;
}
__attribute__((noinline)) void fn_007e081d(X86 *RECOMP_CTX c) {
    {   /* 007e081d ADD ESP,0x4 */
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
    {   /* 007e0820 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e0822 CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x7e0824u; recomp_jump(c, 0x7e0850u); return; }  /* 007e0824 JE 0x7e0850 */
    c->eip = 0x7e0824u; recomp_jump(c, 0x7e0826u); return;
}
__attribute__((noinline)) void fn_007e0826(X86 *RECOMP_CTX c) {
    c->r[2] = 0x8u;  /* 007e0826 MOV EDX,0x8 */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 007e082b MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[1]));  /* 007e082d MOV dword ptr [EAX + 0x4],ECX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 007e0830 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[0] + 0xcu), (uint32_t)(c->r[2]));  /* 007e0833 MOV dword ptr [EAX + 0xc],EDX */
    wr32((c->r[0] + 0x10u), (uint32_t)(c->r[2]));  /* 007e0836 MOV dword ptr [EAX + 0x10],EDX */
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[1]));  /* 007e0839 MOV dword ptr [EAX + 0x14],ECX */
    wr32(0xb4d4a4u, (uint32_t)(c->r[0]));  /* 007e083c MOV dword ptr [0xb4d4a4],EAX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 007e0841 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007e0845 MOV dword ptr FS:[0x0],ECX */
    {   /* 007e084c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007e084f RET */
}
__attribute__((noinline)) void fn_007e0850(X86 *RECOMP_CTX c) {
    wr32(0xb4d4a4u, (uint32_t)(c->r[1]));  /* 007e0850 MOV dword ptr [0xb4d4a4],ECX */
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 007e0856 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007e085a MOV dword ptr FS:[0x0],ECX */
    {   /* 007e0861 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007e0864 RET */
}
__attribute__((noinline)) void fn_007e0a80(X86 *RECOMP_CTX c) {
    {   /* 007e0a80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007e0a81 MOV ESI,ECX */
    {   /* 007e0a83 CALL 0x7dfc40 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0a88u);
        recomp_call(c, 0x7dfc40u);
    }
    c->eip = 0x7e0a83u; recomp_jump(c, 0x7e0a88u); return;
}
__attribute__((noinline)) void fn_007e0a88(X86 *RECOMP_CTX c) {
    {   /* 007e0a88 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7e0a8du; recomp_jump(c, 0x7e0a98u); return; }  /* 007e0a8d JE 0x7e0a98 */
    c->eip = 0x7e0a8du; recomp_jump(c, 0x7e0a8fu); return;
}
__attribute__((noinline)) void fn_007e0a8f(X86 *RECOMP_CTX c) {
    {   /* 007e0a8f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0a90 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0a95u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7e0a90u; recomp_jump(c, 0x7e0a95u); return;
}
__attribute__((noinline)) void fn_007e0a95(X86 *RECOMP_CTX c) {
    {   /* 007e0a95 ADD ESP,0x4 */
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
    c->eip = 0x7e0a95u; recomp_jump(c, 0x7e0a98u); return;
}
__attribute__((noinline)) void fn_007e0a98(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007e0a98 MOV EAX,ESI */
    {   /* 007e0a9a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007e0a9b RET 0x4 */
}
__attribute__((noinline)) void fn_007e0aa0(X86 *RECOMP_CTX c) {
    {   /* 007e0aa0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0aa2 PUSH 0x98ce0b */
        uint32_t v_ = 0x98ce0bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007e0aa7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007e0aad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007e0aae MOV dword ptr FS:[0x0],ESP */
    {   /* 007e0ab5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0ab6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0ab7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0ab8 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007e0aba MOV ESI,ECX */
    {   /* 007e0abc CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0ac1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7e0abcu; recomp_jump(c, 0x7e0ac1u); return;
}
__attribute__((noinline)) void fn_007e0ac1(X86 *RECOMP_CTX c) {
    {   /* 007e0ac1 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 007e0ac4 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 007e0ac8 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e0aca CMP EAX,EDI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 007e0acc MOV dword ptr [ESP + 0x14],EDI */
    if (c->eflags_zf) { c->eip = 0x7e0ad0u; recomp_jump(c, 0x7e0aeeu); return; }  /* 007e0ad0 JE 0x7e0aee */
    c->eip = 0x7e0ad0u; recomp_jump(c, 0x7e0ad2u); return;
}
__attribute__((noinline)) void fn_007e0ad2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 007e0ad2 MOV ECX,dword ptr [ESI + 0x18] */
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 007e0ad5 MOV EDX,dword ptr [ESI + 0x14] */
    {   /* 007e0ad8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 007e0ad9 MOV ECX,dword ptr [ESI + 0x10] */
    {   /* 007e0adc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0add XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[6] + 0xcu))) & 0xffffu);  /* 007e0adf MOV DX,word ptr [ESI + 0xc] */
    {   /* 007e0ae3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 007e0ae4 MOV ECX,EAX */
    {   /* 007e0ae6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0ae7 CALL 0x7dfa80 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0aecu);
        recomp_call(c, 0x7dfa80u);
    }
    c->eip = 0x7e0ae7u; recomp_jump(c, 0x7e0aecu); return;
}
__attribute__((noinline)) void fn_007e0aec(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 007e0aec MOV EDI,EAX */
    c->eip = 0x7e0aecu; recomp_jump(c, 0x7e0aeeu); return;
}
__attribute__((noinline)) void fn_007e0aee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007e0aee MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 007e0af2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0af3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e0af4 MOV ECX,ESI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 007e0af6 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 007e0afe CALL 0x7dfcd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0b03u);
        recomp_call(c, 0x7dfcd0u);
    }
    c->eip = 0x7e0afeu; recomp_jump(c, 0x7e0b03u); return;
}
__attribute__((noinline)) void fn_007e0b03(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007e0b03 MOV ECX,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[7];  /* 007e0b07 MOV EAX,EDI */
    {   /* 007e0b09 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007e0b0a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007e0b0b MOV dword ptr FS:[0x0],ECX */
    {   /* 007e0b12 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007e0b15 RET 0x4 */
}
__attribute__((noinline)) void fn_007e0b20(X86 *RECOMP_CTX c) {
    {   /* 007e0b20 SUB ESP,0x8 */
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
    {   /* 007e0b23 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0b24 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 007e0b25 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 007e0b29 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0b2a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0b2b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007e0b2c MOV ESI,ECX */
    {   /* 007e0b2e CALL 0x6f1330 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0b33u);
        recomp_call(c, 0x6f1330u);
    }
    c->eip = 0x7e0b2eu; recomp_jump(c, 0x7e0b33u); return;
}
__attribute__((noinline)) void fn_007e0b33(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x21cu));  /* 007e0b33 MOV EAX,dword ptr [EBP + 0x21c] */
    {   /* 007e0b39 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 007e0b3b LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 007e0b3f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0b40 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0xcu);  /* 007e0b42 LEA EDI,dword ptr [ESI + 0xc] */
    {   /* 007e0b45 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0b46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x2u));  /* 007e0b47 MOV dword ptr [ESP + 0x28],0x2 */
    {   /* 007e0b4f CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7e0b52u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7e0b4fu; recomp_jump(c, 0x7e0b52u); return;
}
__attribute__((noinline)) void fn_007e0b52(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16(c->r[7]));  /* 007e0b52 MOVZX EAX,word ptr [EDI] */
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 007e0b55 LEA EDX,dword ptr [EAX + EAX*0x2] */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 007e0b58 SHL EDX,0x2 */
    {   /* 007e0b5b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0b5c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0b61u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7e0b5cu; recomp_jump(c, 0x7e0b61u); return;
}
__attribute__((noinline)) void fn_007e0b61(X86 *RECOMP_CTX c) {
    {   /* 007e0b61 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e0b63 ADD ESP,0x18 */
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
    {   /* 007e0b66 CMP word ptr [EDI],BX */
        uint32_t ad_ = c->r[7];
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 007e0b69 MOV dword ptr [ESI + 0x10],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7e0b6cu; recomp_jump(c, 0x7e0b88u); return; }  /* 007e0b6c JBE 0x7e0b88 */
    c->eip = 0x7e0b6cu; recomp_jump(c, 0x7e0b6eu); return;
}
__attribute__((noinline)) void fn_007e0b6e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 007e0b6e MOV EDI,EDI */
    c->eip = 0x7e0b6eu; recomp_jump(c, 0x7e0b70u); return;
}
__attribute__((noinline)) void fn_007e0b70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10u));  /* 007e0b70 MOV ECX,dword ptr [ESI + 0x10] */
    c->r[0] = (uint32_t)((uint16_t)c->r[3]);  /* 007e0b73 MOVZX EAX,BX */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 007e0b76 LEA EAX,dword ptr [EAX + EAX*0x2] */
    {   /* 007e0b79 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[1] + c->r[0] * 4u);  /* 007e0b7a LEA ECX,dword ptr [ECX + EAX*0x4] */
    {   /* 007e0b7d CALL 0x6ffc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0b82u);
        recomp_call(c, 0x6ffc70u);
    }
    c->eip = 0x7e0b7du; recomp_jump(c, 0x7e0b82u); return;
}
__attribute__((noinline)) void fn_007e0b82(X86 *RECOMP_CTX c) {
    {   /* 007e0b82 INC EBX */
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
    {   /* 007e0b83 CMP BX,word ptr [EDI] */
        uint32_t a_ = (uint16_t)c->r[3], b_ = rd16(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7e0b86u; recomp_jump(c, 0x7e0b70u); return; }  /* 007e0b86 JB 0x7e0b70 */
    c->eip = 0x7e0b86u; recomp_jump(c, 0x7e0b88u); return;
}
__attribute__((noinline)) void fn_007e0b88(X86 *RECOMP_CTX c) {
    {   /* 007e0b88 CMP dword ptr [EBP + 0xd8],0x4010000 */
        uint32_t ad_ = (c->r[5] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x4010000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0x21cu));  /* 007e0b92 MOV EAX,dword ptr [EBP + 0x21c] */
    {   /* 007e0b98 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x7e0b9au; recomp_jump(c, 0x7e0bc1u); return; }  /* 007e0b9a JAE 0x7e0bc1 */
    c->eip = 0x7e0b9au; recomp_jump(c, 0x7e0b9cu); return;
}
__attribute__((noinline)) void fn_007e0b9c(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 007e0b9c LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007e0ba0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0ba1 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[6] + 0x14u);  /* 007e0ba3 LEA EBX,dword ptr [ESI + 0x14] */
    {   /* 007e0ba6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0ba7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 007e0ba8 MOV dword ptr [ESP + 0x28],0x4 */
    {   /* 007e0bb0 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7e0bb3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7e0bb0u; recomp_jump(c, 0x7e0bb3u); return;
}
__attribute__((noinline)) void fn_007e0bb3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 007e0bb3 MOV EAX,dword ptr [EBX] */
    {   /* 007e0bb5 ADD ESP,0x14 */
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
    {   /* 007e0bb8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x1cu), (uint8_t)((!c->eflags_zf) ? 1u : 0u));  /* 007e0bba SETNE byte ptr [ESP + 0x1c] */
    c->eip = 0x7e0bbfu; recomp_jump(c, 0x7e0bdcu); return;  /* 007e0bbf JMP 0x7e0bdc */
}
__attribute__((noinline)) void fn_007e0bc1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 007e0bc1 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 007e0bc5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0bc6 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 007e0bc8 LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 007e0bcc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0bcd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 007e0bce MOV dword ptr [ESP + 0x28],0x1 */
    {   /* 007e0bd6 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7e0bd9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7e0bd6u; recomp_jump(c, 0x7e0bd9u); return;
}
__attribute__((noinline)) void fn_007e0bd9(X86 *RECOMP_CTX c) {
    {   /* 007e0bd9 ADD ESP,0x14 */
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
    c->eip = 0x7e0bd9u; recomp_jump(c, 0x7e0bdcu); return;
}
__attribute__((noinline)) void fn_007e0bdc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 007e0bdc MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 007e0be0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7e0be2u; recomp_jump(c, 0x7e0c15u); return; }  /* 007e0be2 JE 0x7e0c15 */
    c->eip = 0x7e0be2u; recomp_jump(c, 0x7e0be4u); return;
}
__attribute__((noinline)) void fn_007e0be4(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16(c->r[7]));  /* 007e0be4 MOVZX EAX,word ptr [EDI] */
    c->r[0] = shl32_f(c, c->r[0], 0x3u);  /* 007e0be7 SHL EAX,0x3 */
    {   /* 007e0bea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0beb CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0bf0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7e0bebu; recomp_jump(c, 0x7e0bf0u); return;
}
__attribute__((noinline)) void fn_007e0bf0(X86 *RECOMP_CTX c) {
    {   /* 007e0bf0 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e0bf2 ADD ESP,0x4 */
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
    {   /* 007e0bf5 CMP word ptr [EDI],BX */
        uint32_t ad_ = c->r[7];
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 007e0bf8 MOV dword ptr [ESI + 0x14],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7e0bfbu; recomp_jump(c, 0x7e0c15u); return; }  /* 007e0bfb JBE 0x7e0c15 */
    c->eip = 0x7e0bfbu; recomp_jump(c, 0x7e0bfdu); return;
}
__attribute__((noinline)) void fn_007e0bfd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[1];  /* 007e0bfd LEA ECX,dword ptr [ECX] */
    c->eip = 0x7e0bfdu; recomp_jump(c, 0x7e0c00u); return;
}
__attribute__((noinline)) void fn_007e0c00(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 007e0c00 MOV EDX,dword ptr [ESI + 0x14] */
    c->r[1] = (uint32_t)((uint16_t)c->r[3]);  /* 007e0c03 MOVZX ECX,BX */
    {   /* 007e0c06 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[2] + c->r[1] * 8u);  /* 007e0c07 LEA ECX,dword ptr [EDX + ECX*0x8] */
    {   /* 007e0c0a CALL 0x73d6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0c0fu);
        recomp_call(c, 0x73d6a0u);
    }
    c->eip = 0x7e0c0au; recomp_jump(c, 0x7e0c0fu); return;
}
__attribute__((noinline)) void fn_007e0c0f(X86 *RECOMP_CTX c) {
    {   /* 007e0c0f INC EBX */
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
    {   /* 007e0c10 CMP BX,word ptr [EDI] */
        uint32_t a_ = (uint16_t)c->r[3], b_ = rd16(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7e0c13u; recomp_jump(c, 0x7e0c00u); return; }  /* 007e0c13 JB 0x7e0c00 */
    c->eip = 0x7e0c13u; recomp_jump(c, 0x7e0c15u); return;
}
__attribute__((noinline)) void fn_007e0c15(X86 *RECOMP_CTX c) {
    {   /* 007e0c15 CMP dword ptr [EBP + 0xd8],0x4010000 */
        uint32_t ad_ = (c->r[5] + 0xd8u);
        uint32_t a_ = rd32(ad_), b_ = 0x4010000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[5] + 0x21cu));  /* 007e0c1f MOV EAX,dword ptr [EBP + 0x21c] */
    {   /* 007e0c25 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x7e0c27u; recomp_jump(c, 0x7e0c4eu); return; }  /* 007e0c27 JAE 0x7e0c4e */
    c->eip = 0x7e0c27u; recomp_jump(c, 0x7e0c29u); return;
}
__attribute__((noinline)) void fn_007e0c29(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 007e0c29 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 007e0c2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0c2e PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[6] + 0x18u);  /* 007e0c30 LEA EBX,dword ptr [ESI + 0x18] */
    {   /* 007e0c33 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0c34 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x4u));  /* 007e0c35 MOV dword ptr [ESP + 0x28],0x4 */
    {   /* 007e0c3d CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7e0c40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7e0c3du; recomp_jump(c, 0x7e0c40u); return;
}
__attribute__((noinline)) void fn_007e0c40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 007e0c40 MOV EAX,dword ptr [EBX] */
    {   /* 007e0c42 ADD ESP,0x14 */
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
    {   /* 007e0c45 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x13u), (uint8_t)((!c->eflags_zf) ? 1u : 0u));  /* 007e0c47 SETNE byte ptr [ESP + 0x13] */
    c->eip = 0x7e0c4cu; recomp_jump(c, 0x7e0c69u); return;  /* 007e0c4c JMP 0x7e0c69 */
}
__attribute__((noinline)) void fn_007e0c4e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 007e0c4e LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007e0c52 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0c53 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1fu);  /* 007e0c55 LEA ECX,dword ptr [ESP + 0x1f] */
    {   /* 007e0c59 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0c5a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x1u));  /* 007e0c5b MOV dword ptr [ESP + 0x28],0x1 */
    {   /* 007e0c63 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7e0c66u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7e0c63u; recomp_jump(c, 0x7e0c66u); return;
}
__attribute__((noinline)) void fn_007e0c66(X86 *RECOMP_CTX c) {
    {   /* 007e0c66 ADD ESP,0x14 */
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
    c->eip = 0x7e0c66u; recomp_jump(c, 0x7e0c69u); return;
}
__attribute__((noinline)) void fn_007e0c69(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 007e0c69 MOV AL,byte ptr [ESP + 0x13] */
    {   /* 007e0c6d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7e0c6fu; recomp_jump(c, 0x7e0ccbu); return; }  /* 007e0c6f JE 0x7e0ccb */
    c->eip = 0x7e0c6fu; recomp_jump(c, 0x7e0c71u); return;
}
__attribute__((noinline)) void fn_007e0c71(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16(c->r[7]));  /* 007e0c71 MOVZX EBX,word ptr [EDI] */
    c->r[2] = c->r[3];  /* 007e0c74 MOV EDX,EBX */
    c->r[2] = shl32_f(c, c->r[2], 0x4u);  /* 007e0c76 SHL EDX,0x4 */
    {   /* 007e0c79 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0c7a CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0c7fu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7e0c7au; recomp_jump(c, 0x7e0c7fu); return;
}
__attribute__((noinline)) void fn_007e0c7f(X86 *RECOMP_CTX c) {
    {   /* 007e0c7f ADD ESP,0x4 */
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
    {   /* 007e0c82 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7e0c84u; recomp_jump(c, 0x7e0ca8u); return; }  /* 007e0c84 JE 0x7e0ca8 */
    c->eip = 0x7e0c84u; recomp_jump(c, 0x7e0c86u); return;
}
__attribute__((noinline)) void fn_007e0c86(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[3] + 0xffffffffu);  /* 007e0c86 LEA EDX,dword ptr [EBX + -0x1] */
    {   /* 007e0c89 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7e0c8bu; recomp_jump(c, 0x7e0ca4u); return; }  /* 007e0c8b JL 0x7e0ca4 */
    c->eip = 0x7e0c8bu; recomp_jump(c, 0x7e0c8du); return;
}
__attribute__((noinline)) void fn_007e0c8d(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0x8u);  /* 007e0c8d LEA ECX,dword ptr [EAX + 0x8] */
    {   /* 007e0c90 INC EDX */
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
    c->eip = 0x7e0c90u; recomp_jump(c, 0x7e0c91u); return;
}
__attribute__((noinline)) void fn_007e0c91(X86 *RECOMP_CTX c) {
L_007e0c91: ;
    {   /* 007e0c91 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + 0xfffffff8u), (uint32_t)(c->r[3]));  /* 007e0c93 MOV dword ptr [ECX + -0x8],EBX */
    wr32((c->r[1] + 0xfffffffcu), (uint32_t)(c->r[3]));  /* 007e0c96 MOV dword ptr [ECX + -0x4],EBX */
    wr32(c->r[1], (uint32_t)(c->r[3]));  /* 007e0c99 MOV dword ptr [ECX],EBX */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[3]));  /* 007e0c9b MOV dword ptr [ECX + 0x4],EBX */
    {   /* 007e0c9e ADD ECX,0x10 */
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
    {   /* 007e0ca1 DEC EDX */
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
    if (!c->eflags_zf) { recomp_jump(c, 0x007e0c91u); }  /* 007e0ca2 JNE 0x7e0c91 */
    c->eip = 0x7e0ca2u; recomp_jump(c, 0x7e0ca4u); return;
}
__attribute__((noinline)) void fn_007e0ca4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 007e0ca4 MOV ECX,EAX */
    c->eip = 0x7e0ca6u; recomp_jump(c, 0x7e0caau); return;  /* 007e0ca6 JMP 0x7e0caa */
}
__attribute__((noinline)) void fn_007e0ca8(X86 *RECOMP_CTX c) {
    {   /* 007e0ca8 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7e0ca8u; recomp_jump(c, 0x7e0caau); return;
}
__attribute__((noinline)) void fn_007e0caa(X86 *RECOMP_CTX c) {
    {   /* 007e0caa XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e0cac CMP word ptr [EDI],BX */
        uint32_t ad_ = c->r[7];
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[1]));  /* 007e0caf MOV dword ptr [ESI + 0x18],ECX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7e0cb2u; recomp_jump(c, 0x7e0ccbu); return; }  /* 007e0cb2 JBE 0x7e0ccb */
    c->eip = 0x7e0cb2u; recomp_jump(c, 0x7e0cb4u); return;
}
__attribute__((noinline)) void fn_007e0cb4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 007e0cb4 MOV EDX,dword ptr [ESI + 0x18] */
    c->r[1] = (uint32_t)((uint16_t)c->r[3]);  /* 007e0cb7 MOVZX ECX,BX */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 007e0cba SHL ECX,0x4 */
    {   /* 007e0cbd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0cbe ADD ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    {   /* 007e0cc0 CALL 0x724b70 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0cc5u);
        recomp_call(c, 0x724b70u);
    }
    c->eip = 0x7e0cc0u; recomp_jump(c, 0x7e0cc5u); return;
}
__attribute__((noinline)) void fn_007e0cc5(X86 *RECOMP_CTX c) {
    {   /* 007e0cc5 INC EBX */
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
    {   /* 007e0cc6 CMP BX,word ptr [EDI] */
        uint32_t a_ = (uint16_t)c->r[3], b_ = rd16(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7e0cc9u; recomp_jump(c, 0x7e0cb4u); return; }  /* 007e0cc9 JB 0x7e0cb4 */
    c->eip = 0x7e0cc9u; recomp_jump(c, 0x7e0ccbu); return;
}
__attribute__((noinline)) void fn_007e0ccb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 007e0ccb MOV ECX,EBP */
    {   /* 007e0ccd CALL 0x70e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0cd2u);
        recomp_call(c, 0x70e4f0u);
    }
    c->eip = 0x7e0ccdu; recomp_jump(c, 0x7e0cd2u); return;
}
__attribute__((noinline)) void fn_007e0cd2(X86 *RECOMP_CTX c) {
    {   /* 007e0cd2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007e0cd3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007e0cd4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007e0cd5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007e0cd6 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007e0cd9 RET 0x4 */
}
__attribute__((noinline)) void fn_007e0ce0(X86 *RECOMP_CTX c) {
    {   /* 007e0ce0 SUB ESP,0xc */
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
    {   /* 007e0ce3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0ce4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0ce5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 007e0ce6 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 007e0cea PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0ceb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007e0cec MOV EDI,ECX */
    {   /* 007e0cee CALL 0x465800 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0cf3u);
        recomp_call(c, 0x465800u);
    }
    c->eip = 0x7e0ceeu; recomp_jump(c, 0x7e0cf3u); return;
}
__attribute__((noinline)) void fn_007e0cf3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 007e0cf3 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 007e0cf9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 007e0cfb LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 007e0cff PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0d00 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[7] + 0xcu);  /* 007e0d02 LEA EBX,dword ptr [EDI + 0xc] */
    {   /* 007e0d05 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0d06 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x2u));  /* 007e0d07 MOV dword ptr [ESP + 0x2c],0x2 */
    {   /* 007e0d0f CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7e0d12u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7e0d0fu; recomp_jump(c, 0x7e0d12u); return;
}
__attribute__((noinline)) void fn_007e0d12(X86 *RECOMP_CTX c) {
    {   /* 007e0d12 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e0d14 ADD ESP,0x14 */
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
    {   /* 007e0d17 CMP word ptr [EBX],BP */
        uint32_t ad_ = c->r[3];
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7e0d1au; recomp_jump(c, 0x7e0d38u); return; }  /* 007e0d1a JBE 0x7e0d38 */
    c->eip = 0x7e0d1au; recomp_jump(c, 0x7e0d1cu); return;
}
__attribute__((noinline)) void fn_007e0d1c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 007e0d1c LEA ESP,dword ptr [ESP] */
    c->eip = 0x7e0d1cu; recomp_jump(c, 0x7e0d20u); return;
}
__attribute__((noinline)) void fn_007e0d20(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[5]);  /* 007e0d20 MOVZX EAX,BP */
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 007e0d23 LEA EDX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = rd32((c->r[7] + 0x10u));  /* 007e0d26 MOV EAX,dword ptr [EDI + 0x10] */
    {   /* 007e0d29 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + c->r[2] * 4u);  /* 007e0d2a LEA ECX,dword ptr [EAX + EDX*0x4] */
    {   /* 007e0d2d CALL 0x6fcfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0d32u);
        recomp_call(c, 0x6fcfb0u);
    }
    c->eip = 0x7e0d2du; recomp_jump(c, 0x7e0d32u); return;
}
__attribute__((noinline)) void fn_007e0d32(X86 *RECOMP_CTX c) {
    {   /* 007e0d32 INC EBP */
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
    {   /* 007e0d33 CMP BP,word ptr [EBX] */
        uint32_t a_ = (uint16_t)c->r[5], b_ = rd16(c->r[3]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7e0d36u; recomp_jump(c, 0x7e0d20u); return; }  /* 007e0d36 JB 0x7e0d20 */
    c->eip = 0x7e0d36u; recomp_jump(c, 0x7e0d38u); return;
}
__attribute__((noinline)) void fn_007e0d38(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x14u));  /* 007e0d38 MOV EDX,dword ptr [EDI + 0x14] */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 007e0d3b MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 007e0d41 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e0d43 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 007e0d45 SETNE CL */
    c->r[2] = (c->r[4] + 0x1cu);  /* 007e0d48 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 007e0d4c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x28u), (uint8_t)((uint8_t)c->r[1]));  /* 007e0d4d MOV byte ptr [ESP + 0x28],CL */
    {   /* 007e0d51 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 007e0d53 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 007e0d57 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0d58 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x1u));  /* 007e0d59 MOV dword ptr [ESP + 0x2c],0x1 */
    {   /* 007e0d61 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7e0d64u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7e0d61u; recomp_jump(c, 0x7e0d64u); return;
}
__attribute__((noinline)) void fn_007e0d64(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x34u))) & 0xffu);  /* 007e0d64 MOV AL,byte ptr [ESP + 0x34] */
    {   /* 007e0d68 ADD ESP,0x14 */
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
    {   /* 007e0d6b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7e0d6du; recomp_jump(c, 0x7e0d8bu); return; }  /* 007e0d6d JE 0x7e0d8b */
    c->eip = 0x7e0d6du; recomp_jump(c, 0x7e0d6fu); return;
}
__attribute__((noinline)) void fn_007e0d6f(X86 *RECOMP_CTX c) {
    {   /* 007e0d6f XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e0d71 CMP word ptr [EBX],BP */
        uint32_t ad_ = c->r[3];
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7e0d74u; recomp_jump(c, 0x7e0d8bu); return; }  /* 007e0d74 JBE 0x7e0d8b */
    c->eip = 0x7e0d74u; recomp_jump(c, 0x7e0d76u); return;
}
__attribute__((noinline)) void fn_007e0d76(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x14u));  /* 007e0d76 MOV EAX,dword ptr [EDI + 0x14] */
    c->r[2] = (uint32_t)((uint16_t)c->r[5]);  /* 007e0d79 MOVZX EDX,BP */
    {   /* 007e0d7c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + c->r[2] * 8u);  /* 007e0d7d LEA ECX,dword ptr [EAX + EDX*0x8] */
    {   /* 007e0d80 CALL 0x73d6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0d85u);
        recomp_call(c, 0x73d6f0u);
    }
    c->eip = 0x7e0d80u; recomp_jump(c, 0x7e0d85u); return;
}
__attribute__((noinline)) void fn_007e0d85(X86 *RECOMP_CTX c) {
    {   /* 007e0d85 INC EBP */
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
    {   /* 007e0d86 CMP BP,word ptr [EBX] */
        uint32_t a_ = (uint16_t)c->r[5], b_ = rd16(c->r[3]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7e0d89u; recomp_jump(c, 0x7e0d76u); return; }  /* 007e0d89 JB 0x7e0d76 */
    c->eip = 0x7e0d89u; recomp_jump(c, 0x7e0d8bu); return;
}
__attribute__((noinline)) void fn_007e0d8b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x18u));  /* 007e0d8b MOV EDX,dword ptr [EDI + 0x18] */
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 007e0d8e MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 007e0d94 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e0d96 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 007e0d98 SETNE CL */
    c->r[2] = (c->r[4] + 0x1cu);  /* 007e0d9b LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 007e0d9f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[4] + 0x1bu), (uint8_t)((uint8_t)c->r[1]));  /* 007e0da0 MOV byte ptr [ESP + 0x1b],CL */
    {   /* 007e0da4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1fu);  /* 007e0da6 LEA ECX,dword ptr [ESP + 0x1f] */
    {   /* 007e0daa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0dab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x1u));  /* 007e0dac MOV dword ptr [ESP + 0x2c],0x1 */
    {   /* 007e0db4 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7e0db7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7e0db4u; recomp_jump(c, 0x7e0db7u); return;
}
__attribute__((noinline)) void fn_007e0db7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x27u))) & 0xffu);  /* 007e0db7 MOV AL,byte ptr [ESP + 0x27] */
    {   /* 007e0dbb ADD ESP,0x14 */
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
    {   /* 007e0dbe TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7e0dc0u; recomp_jump(c, 0x7e0de7u); return; }  /* 007e0dc0 JE 0x7e0de7 */
    c->eip = 0x7e0dc0u; recomp_jump(c, 0x7e0dc2u); return;
}
__attribute__((noinline)) void fn_007e0dc2(X86 *RECOMP_CTX c) {
    {   /* 007e0dc2 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e0dc4 CMP word ptr [EBX],BP */
        uint32_t ad_ = c->r[3];
        uint32_t a_ = rd16(ad_), b_ = (uint16_t)c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7e0dc7u; recomp_jump(c, 0x7e0de7u); return; }  /* 007e0dc7 JBE 0x7e0de7 */
    c->eip = 0x7e0dc7u; recomp_jump(c, 0x7e0dc9u); return;
}
__attribute__((noinline)) void fn_007e0dc9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 007e0dc9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x7e0dc9u; recomp_jump(c, 0x7e0dd0u); return;
}
__attribute__((noinline)) void fn_007e0dd0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x18u));  /* 007e0dd0 MOV EDX,dword ptr [EDI + 0x18] */
    c->r[1] = (uint32_t)((uint16_t)c->r[5]);  /* 007e0dd3 MOVZX ECX,BP */
    c->r[1] = shl32_f(c, c->r[1], 0x4u);  /* 007e0dd6 SHL ECX,0x4 */
    {   /* 007e0dd9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0dda ADD ECX,EDX */
        uint32_t a_ = c->r[1], b_ = c->r[2];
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
    {   /* 007e0ddc CALL 0x6ffce0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e0de1u);
        recomp_call(c, 0x6ffce0u);
    }
    c->eip = 0x7e0ddcu; recomp_jump(c, 0x7e0de1u); return;
}
__attribute__((noinline)) void fn_007e0de1(X86 *RECOMP_CTX c) {
    {   /* 007e0de1 INC EBP */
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
    {   /* 007e0de2 CMP BP,word ptr [EBX] */
        uint32_t a_ = (uint16_t)c->r[5], b_ = rd16(c->r[3]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7e0de5u; recomp_jump(c, 0x7e0dd0u); return; }  /* 007e0de5 JB 0x7e0dd0 */
    c->eip = 0x7e0de5u; recomp_jump(c, 0x7e0de7u); return;
}
__attribute__((noinline)) void fn_007e0de7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x220u));  /* 007e0de7 MOV EAX,dword ptr [ESI + 0x220] */
    {   /* 007e0ded PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 007e0def LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 007e0df3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0df4 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 007e0df6 LEA ECX,dword ptr [ESP + 0x20] */
    {   /* 007e0dfa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e0dfb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0xau));  /* 007e0dfc MOV dword ptr [ESP + 0x28],0xa */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x4u));  /* 007e0e04 MOV dword ptr [ESP + 0x2c],0x4 */
    {   /* 007e0e0c CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7e0e0fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7e0e0cu; recomp_jump(c, 0x7e0e0fu); return;
}
__attribute__((noinline)) void fn_007e0e0f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 007e0e0f MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 007e0e13 ADD ESP,0x14 */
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
    {   /* 007e0e16 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7e0e18u; recomp_jump(c, 0x7e0e3du); return; }  /* 007e0e18 JBE 0x7e0e3d */
    c->eip = 0x7e0e18u; recomp_jump(c, 0x7e0e1au); return;
}
__attribute__((noinline)) void fn_007e0e1a(X86 *RECOMP_CTX c) {
    {   /* 007e0e1a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e0e1c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7e0e1eu; recomp_jump(c, 0x7e0e3du); return; }  /* 007e0e1e JBE 0x7e0e3d */
    c->eip = 0x7e0e1eu; recomp_jump(c, 0x7e0e20u); return;
}
__attribute__((noinline)) void fn_007e0e20(X86 *RECOMP_CTX c) {
    {   /* 007e0e20 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7e0e20u; recomp_jump(c, 0x7e0e22u); return;
}
__attribute__((noinline)) void fn_007e0e22(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 007e0e22 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u + 0x8u));  /* 007e0e25 MOV EAX,dword ptr [ECX + EAX*0x4 + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 007e0e29 MOV EDX,dword ptr [ESI] */
    {   /* 007e0e2b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e0e2c MOV ECX,ESI */
    {   /* 007e0e2e CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7e0e31u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7e0e2eu; recomp_jump(c, 0x7e0e31u); return;
}
__attribute__((noinline)) void fn_007e0e31(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 007e0e31 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 007e0e35 INC EBX */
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
    c->r[0] = (uint32_t)((uint16_t)c->r[3]);  /* 007e0e36 MOVZX EAX,BX */
    {   /* 007e0e39 CMP EAX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x7e0e3bu; recomp_jump(c, 0x7e0e22u); return; }  /* 007e0e3b JB 0x7e0e22 */
    c->eip = 0x7e0e3bu; recomp_jump(c, 0x7e0e3du); return;
}
__attribute__((noinline)) void fn_007e0e3d(X86 *RECOMP_CTX c) {
    {   /* 007e0e3d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007e0e3e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007e0e3f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007e0e40 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007e0e41 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007e0e44 RET 0x4 */
}
__attribute__((noinline)) void fn_007e13b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb4d4a4u);  /* 007e13b0 MOV ECX,dword ptr [0xb4d4a4] */
    {   /* 007e13b6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007e13b8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007e13b9 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x7e13bbu; recomp_jump(c, 0x7e13cbu); return; }  /* 007e13bb JE 0x7e13cb */
    c->eip = 0x7e13bbu; recomp_jump(c, 0x7e13bdu); return;
}
__attribute__((noinline)) void fn_007e13bd(X86 *RECOMP_CTX c) {
    {   /* 007e13bd CALL 0x7e06d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e13c2u);
        recomp_call(c, 0x7e06d0u);
    }
    c->eip = 0x7e13bdu; recomp_jump(c, 0x7e13c2u); return;
}
__attribute__((noinline)) void fn_007e13c2(X86 *RECOMP_CTX c) {
    {   /* 007e13c2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e13c3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e13c8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7e13c3u; recomp_jump(c, 0x7e13c8u); return;
}
__attribute__((noinline)) void fn_007e13c8(X86 *RECOMP_CTX c) {
    {   /* 007e13c8 ADD ESP,0x4 */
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
    c->eip = 0x7e13c8u; recomp_jump(c, 0x7e13cbu); return;
}
__attribute__((noinline)) void fn_007e13cb(X86 *RECOMP_CTX c) {
    {   /* 007e13cb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007e13cc RET */
}
__attribute__((noinline)) void fn_007e14f0(X86 *RECOMP_CTX c) {
    {   /* 007e14f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e14f1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e14f2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e14f3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 007e14f4 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 007e14f8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007e14f9 MOV EDI,ECX */
    {   /* 007e14fb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 007e14fc MOV dword ptr [ESP + 0x14],EDI */
    {   /* 007e1500 CALL 0x6f1410 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e1505u);
        recomp_call(c, 0x6f1410u);
    }
    c->eip = 0x7e1500u; recomp_jump(c, 0x7e1505u); return;
}
__attribute__((noinline)) void fn_007e1505(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4d4c0u);  /* 007e1505 MOV EAX,dword ptr [0xb4d4c0] */
    {   /* 007e150a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e150b CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e1510u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x7e150bu; recomp_jump(c, 0x7e1510u); return;
}
__attribute__((noinline)) void fn_007e1510(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007e1510 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007e1514 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007e1518 ADD ESP,0x4 */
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
    {   /* 007e151b CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007e151d MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_cf) { c->eip = 0x7e1521u; recomp_jump(c, 0x7e1531u); return; }  /* 007e1521 JB 0x7e1531 */
    c->eip = 0x7e1521u; recomp_jump(c, 0x7e1523u); return;
}
__attribute__((noinline)) void fn_007e1523(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007e1523 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007e1527 ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 007e1529 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e152a MOV ECX,ESI */
    {   /* 007e152c CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e1531u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7e152cu; recomp_jump(c, 0x7e1531u); return;
}
__attribute__((noinline)) void fn_007e1531(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 007e1531 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 007e1535 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e1536 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e1537 MOV ECX,ESI */
    {   /* 007e1539 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e153eu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7e1539u; recomp_jump(c, 0x7e153eu); return;
}
__attribute__((noinline)) void fn_007e153e(X86 *RECOMP_CTX c) {
    {   /* 007e153e XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[7] + 0xcu))) & 0xffffu);  /* 007e1540 MOV CX,word ptr [EDI + 0xc] */
    {   /* 007e1544 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e1545 PUSH 0xa3fe54 */
        uint32_t v_ = 0xa3fe54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e154a CALL 0x70c1e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e154fu);
        recomp_call(c, 0x70c1e0u);
    }
    c->eip = 0x7e154au; recomp_jump(c, 0x7e154fu); return;
}
__attribute__((noinline)) void fn_007e154f(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007e154f MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007e1553 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 007e1557 ADD ESP,0x8 */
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
    {   /* 007e155a CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007e155c MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_cf) { c->eip = 0x7e1560u; recomp_jump(c, 0x7e1570u); return; }  /* 007e1560 JB 0x7e1570 */
    c->eip = 0x7e1560u; recomp_jump(c, 0x7e1562u); return;
}
__attribute__((noinline)) void fn_007e1562(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007e1562 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 007e1566 ADD EAX,EBX */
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
    {   /* 007e1568 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e1569 MOV ECX,ESI */
    {   /* 007e156b CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e1570u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7e156bu; recomp_jump(c, 0x7e1570u); return;
}
__attribute__((noinline)) void fn_007e1570(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 007e1570 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 007e1574 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e1575 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e1576 MOV ECX,ESI */
    {   /* 007e1578 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e157du);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7e1578u; recomp_jump(c, 0x7e157du); return;
}
__attribute__((noinline)) void fn_007e157d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x10u));  /* 007e157d MOV EDX,dword ptr [EDI + 0x10] */
    {   /* 007e1580 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e1581 PUSH 0xa3fe48 */
        uint32_t v_ = 0xa3fe48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e1586 CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e158bu);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x7e1586u; recomp_jump(c, 0x7e158bu); return;
}
__attribute__((noinline)) void fn_007e158b(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007e158b MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 007e158f MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007e1593 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 007e1597 ADD ESP,0x8 */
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
    {   /* 007e159a CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x7e159cu; recomp_jump(c, 0x7e15acu); return; }  /* 007e159c JB 0x7e15ac */
    c->eip = 0x7e159cu; recomp_jump(c, 0x7e159eu); return;
}
__attribute__((noinline)) void fn_007e159e(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007e159e MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 007e15a2 ADD ECX,EBX */
        uint32_t a_ = c->r[1], b_ = c->r[3];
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
    {   /* 007e15a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e15a5 MOV ECX,ESI */
    {   /* 007e15a7 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e15acu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7e15a7u; recomp_jump(c, 0x7e15acu); return;
}
__attribute__((noinline)) void fn_007e15ac(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 007e15ac LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007e15b0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e15b1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e15b2 MOV ECX,ESI */
    {   /* 007e15b4 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e15b9u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7e15b4u; recomp_jump(c, 0x7e15b9u); return;
}
__attribute__((noinline)) void fn_007e15b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x14u));  /* 007e15b9 MOV EAX,dword ptr [EDI + 0x14] */
    {   /* 007e15bc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e15bd PUSH 0xa3fdec */
        uint32_t v_ = 0xa3fdecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e15c2 CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e15c7u);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x7e15c2u; recomp_jump(c, 0x7e15c7u); return;
}
__attribute__((noinline)) void fn_007e15c7(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007e15c7 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007e15cb MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007e15cf ADD ESP,0x8 */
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
    {   /* 007e15d2 CMP EBX,ECX */
        uint32_t a_ = c->r[3], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007e15d4 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_cf) { c->eip = 0x7e15d8u; recomp_jump(c, 0x7e15e8u); return; }  /* 007e15d8 JB 0x7e15e8 */
    c->eip = 0x7e15d8u; recomp_jump(c, 0x7e15dau); return;
}
__attribute__((noinline)) void fn_007e15da(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007e15da MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007e15de ADD EDX,EBX */
        uint32_t a_ = c->r[2], b_ = c->r[3];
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
    {   /* 007e15e0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e15e1 MOV ECX,ESI */
    {   /* 007e15e3 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e15e8u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7e15e3u; recomp_jump(c, 0x7e15e8u); return;
}
__attribute__((noinline)) void fn_007e15e8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 007e15e8 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 007e15ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e15ed PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e15ee MOV ECX,ESI */
    {   /* 007e15f0 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e15f5u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7e15f0u; recomp_jump(c, 0x7e15f5u); return;
}
__attribute__((noinline)) void fn_007e15f5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x18u));  /* 007e15f5 MOV ECX,dword ptr [EDI + 0x18] */
    {   /* 007e15f8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e15f9 PUSH 0xa3fe0c */
        uint32_t v_ = 0xa3fe0cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e15fe CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e1603u);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x7e15feu; recomp_jump(c, 0x7e1603u); return;
}
__attribute__((noinline)) void fn_007e1603(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007e1603 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007e1607 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 007e160b ADD ESP,0x8 */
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
    {   /* 007e160e CMP EBX,EDX */
        uint32_t a_ = c->r[3], b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007e1610 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_cf) { c->eip = 0x7e1614u; recomp_jump(c, 0x7e1624u); return; }  /* 007e1614 JB 0x7e1624 */
    c->eip = 0x7e1614u; recomp_jump(c, 0x7e1616u); return;
}
__attribute__((noinline)) void fn_007e1616(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007e1616 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 007e161a ADD EAX,EBX */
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
    {   /* 007e161c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e161d MOV ECX,ESI */
    {   /* 007e161f CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e1624u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7e161fu; recomp_jump(c, 0x7e1624u); return;
}
__attribute__((noinline)) void fn_007e1624(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x18u);  /* 007e1624 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 007e1628 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e1629 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e162a MOV ECX,ESI */
    {   /* 007e162c CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e1631u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7e162cu; recomp_jump(c, 0x7e1631u); return;
}
__attribute__((noinline)) void fn_007e1631(X86 *RECOMP_CTX c) {
    c->r[5] = 0x8u;  /* 007e1631 MOV EBP,0x8 */
    c->eip = 0x7e1636u; recomp_jump(c, 0x7e1640u); return;  /* 007e1636 JMP 0x7e1640 */
}
__attribute__((noinline)) void fn_007e1638(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 007e1638 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[4] = c->r[4];  /* 007e163c LEA ESP,dword ptr [ESP] */
    c->eip = 0x7e163cu; recomp_jump(c, 0x7e1640u); return;
}
__attribute__((noinline)) void fn_007e1640(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 007e1640 MOV EDX,dword ptr [EDI + 0x8] */
    c->r[7] = rd32((c->r[2] + c->r[5]));  /* 007e1643 MOV EDI,dword ptr [EDX + EBP*0x1] */
    c->r[0] = rd32(c->r[7]);  /* 007e1646 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 007e1648 MOV ECX,EDI */
    {   /* 007e164a CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7e164du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7e164au; recomp_jump(c, 0x7e164du); return;
}
__attribute__((noinline)) void fn_007e164d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 007e164d MOV EAX,dword ptr [EAX] */
    {   /* 007e164f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e1650 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007e1651 CALL 0x70c2f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e1656u);
        recomp_call(c, 0x70c2f0u);
    }
    c->eip = 0x7e1651u; recomp_jump(c, 0x7e1656u); return;
}
__attribute__((noinline)) void fn_007e1656(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007e1656 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007e165a MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007e165e ADD ESP,0x8 */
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
    {   /* 007e1661 CMP EDI,ECX */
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
    c->r[3] = c->r[0];  /* 007e1663 MOV EBX,EAX */
    if (c->eflags_cf) { c->eip = 0x7e1665u; recomp_jump(c, 0x7e1675u); return; }  /* 007e1665 JB 0x7e1675 */
    c->eip = 0x7e1665u; recomp_jump(c, 0x7e1667u); return;
}
__attribute__((noinline)) void fn_007e1667(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007e1667 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007e166b ADD EDX,EDI */
        uint32_t a_ = c->r[2], b_ = c->r[7];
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
    {   /* 007e166d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007e166e MOV ECX,ESI */
    {   /* 007e1670 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7e1675u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7e1670u; recomp_jump(c, 0x7e1675u); return;
}
__attribute__((noinline)) void fn_007e1675(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007e1675 MOVZX EAX,word ptr [ESI + 0xa] */
    {   /* 007e1679 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x7e167bu; recomp_jump(c, 0x7e168eu); return; }  /* 007e167b JB 0x7e168e */
    c->eip = 0x7e167bu; recomp_jump(c, 0x7e167du); return;
}
__attribute__((noinline)) void fn_007e167d(X86 *RECOMP_CTX c) {
    {   /* 007e167d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[7] + 0x1u);  /* 007e167f LEA ECX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[1]));  /* 007e1682 MOV word ptr [ESI + 0xa],CX */
    if (c->eflags_zf) { c->eip = 0x7e1686u; recomp_jump(c, 0x7e16aeu); return; }  /* 007e1686 JE 0x7e16ae */
    c->eip = 0x7e1686u; recomp_jump(c, 0x7e1688u); return;
}
__attribute__((noinline)) void fn_007e1688(X86 *RECOMP_CTX c) {
    {   /* 007e1688 INC word ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->eip = 0x7e168cu; recomp_jump(c, 0x7e16aeu); return;  /* 007e168c JMP 0x7e16ae */
}
__attribute__((noinline)) void fn_007e168e(X86 *RECOMP_CTX c) {
    {   /* 007e168e TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7e1690u; recomp_jump(c, 0x7e16a1u); return; }  /* 007e1690 JE 0x7e16a1 */
    c->eip = 0x7e1690u; recomp_jump(c, 0x7e1692u); return;
}
__attribute__((noinline)) void fn_007e1692(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 007e1692 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 007e1695 CMP dword ptr [EDX + EDI*0x4],0x0 */
        uint32_t ad_ = (c->r[2] + c->r[7] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x7e1699u; recomp_jump(c, 0x7e16aeu); return; }  /* 007e1699 JNE 0x7e16ae */
    c->eip = 0x7e1699u; recomp_jump(c, 0x7e169bu); return;
}
__attribute__((noinline)) void fn_007e169b(X86 *RECOMP_CTX c) {
    {   /* 007e169b INC word ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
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
    c->eip = 0x7e169fu; recomp_jump(c, 0x7e16aeu); return;  /* 007e169f JMP 0x7e16ae */
}
__attribute__((noinline)) void fn_007e16a1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 007e16a1 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 007e16a4 CMP dword ptr [EAX + EDI*0x4],0x0 */
        uint32_t ad_ = (c->r[0] + c->r[7] * 4u);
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
    if (c->eflags_zf) { c->eip = 0x7e16a8u; recomp_jump(c, 0x7e16aeu); return; }  /* 007e16a8 JE 0x7e16ae */
    c->eip = 0x7e16a8u; recomp_jump(c, 0x7e16aau); return;
}
__attribute__((noinline)) void fn_007e16aa(X86 *RECOMP_CTX c) {
    {   /* 007e16aa DEC word ptr [ESI + 0xc] */
        uint32_t ad_ = (c->r[6] + 0xcu);
        uint32_t a_ = rd16(ad_), b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        wr16(ad_, (uint16_t)(r_));
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7e16aau; recomp_jump(c, 0x7e16aeu); return;
}
__attribute__((noinline)) void fn_007e16ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 007e16ae MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 007e16b1 ADD EBP,0x4 */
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
    {   /* 007e16b4 CMP EBP,0x30 */
        uint32_t a_ = c->r[5], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[1] + c->r[7] * 4u), (uint32_t)(c->r[3]));  /* 007e16b7 MOV dword ptr [ECX + EDI*0x4],EBX */
    if (c->eflags_cf) { c->eip = 0x7e16bau; recomp_jump(c, 0x7e1638u); return; }  /* 007e16ba JB 0x7e1638 */
    c->eip = 0x7e16bau; recomp_jump(c, 0x7e16c0u); return;
}
__attribute__((noinline)) void fn_007e16c0(X86 *RECOMP_CTX c) {
    {   /* 007e16c0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007e16c1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007e16c2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007e16c3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007e16c4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007e16c5 RET 0x4 */
}
bool unit_007e000c(X86* c, uint32_t va) {
    switch (va) {
    case 0x7e000c: fn_007e000c(c); return true;
    case 0x7e001d: fn_007e001d(c); return true;
    case 0x7e002e: fn_007e002e(c); return true;
    case 0x7e003f: fn_007e003f(c); return true;
    case 0x7e0045: fn_007e0045(c); return true;
    case 0x7e0049: fn_007e0049(c); return true;
    case 0x7e0051: fn_007e0051(c); return true;
    case 0x7e0067: fn_007e0067(c); return true;
    case 0x7e006e: fn_007e006e(c); return true;
    case 0x7e0078: fn_007e0078(c); return true;
    case 0x7e06d0: fn_007e06d0(c); return true;
    case 0x7e0704: fn_007e0704(c); return true;
    case 0x7e070a: fn_007e070a(c); return true;
    case 0x7e0714: fn_007e0714(c); return true;
    case 0x7e071a: fn_007e071a(c); return true;
    case 0x7e071c: fn_007e071c(c); return true;
    case 0x7e0722: fn_007e0722(c); return true;
    case 0x7e0725: fn_007e0725(c); return true;
    case 0x7e072c: fn_007e072c(c); return true;
    case 0x7e0733: fn_007e0733(c); return true;
    case 0x7e0739: fn_007e0739(c); return true;
    case 0x7e073c: fn_007e073c(c); return true;
    case 0x7e0744: fn_007e0744(c); return true;
    case 0x7e0760: fn_007e0760(c); return true;
    case 0x7e0770: fn_007e0770(c); return true;
    case 0x7e0785: fn_007e0785(c); return true;
    case 0x7e078b: fn_007e078b(c); return true;
    case 0x7e078f: fn_007e078f(c); return true;
    case 0x7e0796: fn_007e0796(c); return true;
    case 0x7e079c: fn_007e079c(c); return true;
    case 0x7e079f: fn_007e079f(c); return true;
    case 0x7e07b0: fn_007e07b0(c); return true;
    case 0x7e07c0: fn_007e07c0(c); return true;
    case 0x7e07d5: fn_007e07d5(c); return true;
    case 0x7e07db: fn_007e07db(c); return true;
    case 0x7e07df: fn_007e07df(c); return true;
    case 0x7e07e6: fn_007e07e6(c); return true;
    case 0x7e07ec: fn_007e07ec(c); return true;
    case 0x7e07ef: fn_007e07ef(c); return true;
    case 0x7e0800: fn_007e0800(c); return true;
    case 0x7e081d: fn_007e081d(c); return true;
    case 0x7e0826: fn_007e0826(c); return true;
    case 0x7e0850: fn_007e0850(c); return true;
    case 0x7e0a80: fn_007e0a80(c); return true;
    case 0x7e0a88: fn_007e0a88(c); return true;
    case 0x7e0a8f: fn_007e0a8f(c); return true;
    case 0x7e0a95: fn_007e0a95(c); return true;
    case 0x7e0a98: fn_007e0a98(c); return true;
    case 0x7e0aa0: fn_007e0aa0(c); return true;
    case 0x7e0ac1: fn_007e0ac1(c); return true;
    case 0x7e0ad2: fn_007e0ad2(c); return true;
    case 0x7e0aec: fn_007e0aec(c); return true;
    case 0x7e0aee: fn_007e0aee(c); return true;
    case 0x7e0b03: fn_007e0b03(c); return true;
    case 0x7e0b20: fn_007e0b20(c); return true;
    case 0x7e0b33: fn_007e0b33(c); return true;
    case 0x7e0b52: fn_007e0b52(c); return true;
    case 0x7e0b61: fn_007e0b61(c); return true;
    case 0x7e0b6e: fn_007e0b6e(c); return true;
    case 0x7e0b70: fn_007e0b70(c); return true;
    case 0x7e0b82: fn_007e0b82(c); return true;
    case 0x7e0b88: fn_007e0b88(c); return true;
    case 0x7e0b9c: fn_007e0b9c(c); return true;
    case 0x7e0bb3: fn_007e0bb3(c); return true;
    case 0x7e0bc1: fn_007e0bc1(c); return true;
    case 0x7e0bd9: fn_007e0bd9(c); return true;
    case 0x7e0bdc: fn_007e0bdc(c); return true;
    case 0x7e0be4: fn_007e0be4(c); return true;
    case 0x7e0bf0: fn_007e0bf0(c); return true;
    case 0x7e0bfd: fn_007e0bfd(c); return true;
    case 0x7e0c00: fn_007e0c00(c); return true;
    case 0x7e0c0f: fn_007e0c0f(c); return true;
    case 0x7e0c15: fn_007e0c15(c); return true;
    case 0x7e0c29: fn_007e0c29(c); return true;
    case 0x7e0c40: fn_007e0c40(c); return true;
    case 0x7e0c4e: fn_007e0c4e(c); return true;
    case 0x7e0c66: fn_007e0c66(c); return true;
    case 0x7e0c69: fn_007e0c69(c); return true;
    case 0x7e0c71: fn_007e0c71(c); return true;
    case 0x7e0c7f: fn_007e0c7f(c); return true;
    case 0x7e0c86: fn_007e0c86(c); return true;
    case 0x7e0c8d: fn_007e0c8d(c); return true;
    case 0x7e0c91: fn_007e0c91(c); return true;
    case 0x7e0ca4: fn_007e0ca4(c); return true;
    case 0x7e0ca8: fn_007e0ca8(c); return true;
    case 0x7e0caa: fn_007e0caa(c); return true;
    case 0x7e0cb4: fn_007e0cb4(c); return true;
    case 0x7e0cc5: fn_007e0cc5(c); return true;
    case 0x7e0ccb: fn_007e0ccb(c); return true;
    case 0x7e0cd2: fn_007e0cd2(c); return true;
    case 0x7e0ce0: fn_007e0ce0(c); return true;
    case 0x7e0cf3: fn_007e0cf3(c); return true;
    case 0x7e0d12: fn_007e0d12(c); return true;
    case 0x7e0d1c: fn_007e0d1c(c); return true;
    case 0x7e0d20: fn_007e0d20(c); return true;
    case 0x7e0d32: fn_007e0d32(c); return true;
    case 0x7e0d38: fn_007e0d38(c); return true;
    case 0x7e0d64: fn_007e0d64(c); return true;
    case 0x7e0d6f: fn_007e0d6f(c); return true;
    case 0x7e0d76: fn_007e0d76(c); return true;
    case 0x7e0d85: fn_007e0d85(c); return true;
    case 0x7e0d8b: fn_007e0d8b(c); return true;
    case 0x7e0db7: fn_007e0db7(c); return true;
    case 0x7e0dc2: fn_007e0dc2(c); return true;
    case 0x7e0dc9: fn_007e0dc9(c); return true;
    case 0x7e0dd0: fn_007e0dd0(c); return true;
    case 0x7e0de1: fn_007e0de1(c); return true;
    case 0x7e0de7: fn_007e0de7(c); return true;
    case 0x7e0e0f: fn_007e0e0f(c); return true;
    case 0x7e0e1a: fn_007e0e1a(c); return true;
    case 0x7e0e20: fn_007e0e20(c); return true;
    case 0x7e0e22: fn_007e0e22(c); return true;
    case 0x7e0e31: fn_007e0e31(c); return true;
    case 0x7e0e3d: fn_007e0e3d(c); return true;
    case 0x7e13b0: fn_007e13b0(c); return true;
    case 0x7e13bd: fn_007e13bd(c); return true;
    case 0x7e13c2: fn_007e13c2(c); return true;
    case 0x7e13c8: fn_007e13c8(c); return true;
    case 0x7e13cb: fn_007e13cb(c); return true;
    case 0x7e14f0: fn_007e14f0(c); return true;
    case 0x7e1505: fn_007e1505(c); return true;
    case 0x7e1510: fn_007e1510(c); return true;
    case 0x7e1523: fn_007e1523(c); return true;
    case 0x7e1531: fn_007e1531(c); return true;
    case 0x7e153e: fn_007e153e(c); return true;
    case 0x7e154f: fn_007e154f(c); return true;
    case 0x7e1562: fn_007e1562(c); return true;
    case 0x7e1570: fn_007e1570(c); return true;
    case 0x7e157d: fn_007e157d(c); return true;
    case 0x7e158b: fn_007e158b(c); return true;
    case 0x7e159e: fn_007e159e(c); return true;
    case 0x7e15ac: fn_007e15ac(c); return true;
    case 0x7e15b9: fn_007e15b9(c); return true;
    case 0x7e15c7: fn_007e15c7(c); return true;
    case 0x7e15da: fn_007e15da(c); return true;
    case 0x7e15e8: fn_007e15e8(c); return true;
    case 0x7e15f5: fn_007e15f5(c); return true;
    case 0x7e1603: fn_007e1603(c); return true;
    case 0x7e1616: fn_007e1616(c); return true;
    case 0x7e1624: fn_007e1624(c); return true;
    case 0x7e1631: fn_007e1631(c); return true;
    case 0x7e1638: fn_007e1638(c); return true;
    case 0x7e1640: fn_007e1640(c); return true;
    case 0x7e164d: fn_007e164d(c); return true;
    case 0x7e1656: fn_007e1656(c); return true;
    case 0x7e1667: fn_007e1667(c); return true;
    case 0x7e1675: fn_007e1675(c); return true;
    case 0x7e167d: fn_007e167d(c); return true;
    case 0x7e1688: fn_007e1688(c); return true;
    case 0x7e168e: fn_007e168e(c); return true;
    case 0x7e1692: fn_007e1692(c); return true;
    case 0x7e169b: fn_007e169b(c); return true;
    case 0x7e16a1: fn_007e16a1(c); return true;
    case 0x7e16aa: fn_007e16aa(c); return true;
    case 0x7e16ae: fn_007e16ae(c); return true;
    case 0x7e16c0: fn_007e16c0(c); return true;
    default: return false;
    }
}
