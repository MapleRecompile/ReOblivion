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
__attribute__((noinline)) void fn_00760040(X86 *RECOMP_CTX c) {
    {   /* 00760040 TEST byte ptr [0xb49914],0x1 */
        uint32_t r_ = (rd8(0xb49914u) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760047 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760048 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760049 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0076004a MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x76004cu; recomp_jump(c, 0x760074u); return; }  /* 0076004c JNE 0x760074 */
    c->eip = 0x76004cu; recomp_jump(c, 0x76004eu); return;
}
__attribute__((noinline)) void fn_0076004e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb49914u);  /* 0076004e MOV EDX,dword ptr [0xb49914] */
    {   /* 00760054 OR EDX,0x1 */
        uint32_t r_ = (c->r[2] | 0x1u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760057 PUSH 0x9e92b0 */
        uint32_t v_ = 0x9e92b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xb49914u, (uint32_t)(c->r[2]));  /* 0076005c MOV dword ptr [0xb49914],EDX */
    wr32(0xb49910u, (uint32_t)(0x0u));  /* 00760062 MOV dword ptr [0xb49910],0x0 */
    {   /* 0076006c CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x760071u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x76006cu; recomp_jump(c, 0x760071u); return;
}
__attribute__((noinline)) void fn_00760071(X86 *RECOMP_CTX c) {
    {   /* 00760071 ADD ESP,0x4 */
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
    c->eip = 0x760071u; recomp_jump(c, 0x760074u); return;
}
__attribute__((noinline)) void fn_00760074(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00760074 MOVZX ECX,word ptr [ESI + 0xa] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00760078 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0076007c CMP EAX,ECX */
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
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0076007e MOV EBX,dword ptr [ESP + 0x14] */
    if (c->eflags_cf) { c->eip = 0x760082u; recomp_jump(c, 0x76009bu); return; }  /* 00760082 JB 0x76009b */
    c->eip = 0x760082u; recomp_jump(c, 0x760084u); return;
}
__attribute__((noinline)) void fn_00760084(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x1u);  /* 00760084 LEA EDX,dword ptr [EAX + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[2]));  /* 00760087 MOV word ptr [ESI + 0xa],DX */
    c->r[1] = rd32(c->r[3]);  /* 0076008b MOV ECX,dword ptr [EBX] */
    {   /* 0076008d CMP ECX,dword ptr [0xb49910] */
        uint32_t a_ = c->r[1], b_ = rd32(0xb49910u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x760093u; recomp_jump(c, 0x7600bfu); return; }  /* 00760093 JE 0x7600bf */
    c->eip = 0x760093u; recomp_jump(c, 0x760095u); return;
}
__attribute__((noinline)) void fn_00760095(X86 *RECOMP_CTX c) {
    {   /* 00760095 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x760099u; recomp_jump(c, 0x7600bfu); return;  /* 00760099 JMP 0x7600bf */
}
__attribute__((noinline)) void fn_0076009b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0076009b MOV EDX,dword ptr [EBX] */
    c->r[1] = rd32(0xb49910u);  /* 0076009d MOV ECX,dword ptr [0xb49910] */
    {   /* 007600a3 CMP EDX,ECX */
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
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 007600a5 MOV EDX,dword ptr [ESI + 0x4] */
    c->r[7] = rd32((c->r[2] + c->r[0] * 4u));  /* 007600a8 MOV EDI,dword ptr [EDX + EAX*0x4] */
    if (c->eflags_zf) { c->eip = 0x7600abu; recomp_jump(c, 0x7600b7u); return; }  /* 007600ab JE 0x7600b7 */
    c->eip = 0x7600abu; recomp_jump(c, 0x7600adu); return;
}
__attribute__((noinline)) void fn_007600ad(X86 *RECOMP_CTX c) {
    {   /* 007600ad CMP EDI,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x7600afu; recomp_jump(c, 0x7600bfu); return; }  /* 007600af JNE 0x7600bf */
    c->eip = 0x7600afu; recomp_jump(c, 0x7600b1u); return;
}
__attribute__((noinline)) void fn_007600b1(X86 *RECOMP_CTX c) {
    {   /* 007600b1 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x7600b5u; recomp_jump(c, 0x7600bfu); return;  /* 007600b5 JMP 0x7600bf */
}
__attribute__((noinline)) void fn_007600b7(X86 *RECOMP_CTX c) {
    {   /* 007600b7 CMP EDI,ECX */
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
    if (c->eflags_zf) { c->eip = 0x7600b9u; recomp_jump(c, 0x7600bfu); return; }  /* 007600b9 JE 0x7600bf */
    c->eip = 0x7600b9u; recomp_jump(c, 0x7600bbu); return;
}
__attribute__((noinline)) void fn_007600bb(X86 *RECOMP_CTX c) {
    {   /* 007600bb DEC word ptr [ESI + 0xc] */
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
    c->eip = 0x7600bbu; recomp_jump(c, 0x7600bfu); return;
}
__attribute__((noinline)) void fn_007600bf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 007600bf MOV ECX,dword ptr [ESI + 0x4] */
    c->r[6] = rd32((c->r[1] + c->r[0] * 4u));  /* 007600c2 MOV ESI,dword ptr [ECX + EAX*0x4] */
    c->r[7] = (c->r[1] + c->r[0] * 4u);  /* 007600c5 LEA EDI,dword ptr [ECX + EAX*0x4] */
    {   /* 007600c8 CMP ESI,dword ptr [EBX] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[3]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7600cau; recomp_jump(c, 0x7600fcu); return; }  /* 007600ca JE 0x7600fc */
    c->eip = 0x7600cau; recomp_jump(c, 0x7600ccu); return;
}
__attribute__((noinline)) void fn_007600cc(X86 *RECOMP_CTX c) {
    {   /* 007600cc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7600ceu; recomp_jump(c, 0x7600eau); return; }  /* 007600ce JE 0x7600ea */
    c->eip = 0x7600ceu; recomp_jump(c, 0x7600d0u); return;
}
__attribute__((noinline)) void fn_007600d0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 007600d0 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 007600d3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007600d4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7600dau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7600d4u; recomp_jump(c, 0x7600dau); return;
}
__attribute__((noinline)) void fn_007600da(X86 *RECOMP_CTX c) {
    {   /* 007600da TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7600dcu; recomp_jump(c, 0x7600eau); return; }  /* 007600dc JNE 0x7600ea */
    c->eip = 0x7600dcu; recomp_jump(c, 0x7600deu); return;
}
__attribute__((noinline)) void fn_007600de(X86 *RECOMP_CTX c) {
    {   /* 007600de TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7600e0u; recomp_jump(c, 0x7600eau); return; }  /* 007600e0 JE 0x7600ea */
    c->eip = 0x7600e0u; recomp_jump(c, 0x7600e2u); return;
}
__attribute__((noinline)) void fn_007600e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007600e2 MOV EAX,dword ptr [ESI] */
    {   /* 007600e4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007600e6 MOV ECX,ESI */
    {   /* 007600e8 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x7600eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7600e8u; recomp_jump(c, 0x7600eau); return;
}
__attribute__((noinline)) void fn_007600ea(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 007600ea MOV EAX,dword ptr [EBX] */
    {   /* 007600ec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 007600ee MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x7600f0u; recomp_jump(c, 0x7600fcu); return; }  /* 007600f0 JE 0x7600fc */
    c->eip = 0x7600f0u; recomp_jump(c, 0x7600f2u); return;
}
__attribute__((noinline)) void fn_007600f2(X86 *RECOMP_CTX c) {
    {   /* 007600f2 ADD EAX,0x4 */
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
    {   /* 007600f5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007600f6 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x7600fcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7600f6u; recomp_jump(c, 0x7600fcu); return;
}
__attribute__((noinline)) void fn_007600fc(X86 *RECOMP_CTX c) {
    {   /* 007600fc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007600fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007600fe POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007600ff RET 0x8 */
}
__attribute__((noinline)) void fn_00760110(X86 *RECOMP_CTX c) {
    {   /* 00760110 TEST byte ptr [0xb4991c],0x1 */
        uint32_t r_ = (rd8(0xb4991cu) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760117 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760118 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760119 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0076011a MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x76011cu; recomp_jump(c, 0x760144u); return; }  /* 0076011c JNE 0x760144 */
    c->eip = 0x76011cu; recomp_jump(c, 0x76011eu); return;
}
__attribute__((noinline)) void fn_0076011e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xb4991cu);  /* 0076011e MOV EDX,dword ptr [0xb4991c] */
    {   /* 00760124 OR EDX,0x1 */
        uint32_t r_ = (c->r[2] | 0x1u) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760127 PUSH 0x9e9280 */
        uint32_t v_ = 0x9e9280u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xb4991cu, (uint32_t)(c->r[2]));  /* 0076012c MOV dword ptr [0xb4991c],EDX */
    wr32(0xb49918u, (uint32_t)(0x0u));  /* 00760132 MOV dword ptr [0xb49918],0x0 */
    {   /* 0076013c CALL 0x960bde */
        c->r[4] -= 4; wr32(c->r[4], 0x760141u);
        recomp_call(c, 0x960bdeu);
    }
    c->eip = 0x76013cu; recomp_jump(c, 0x760141u); return;
}
__attribute__((noinline)) void fn_00760141(X86 *RECOMP_CTX c) {
    {   /* 00760141 ADD ESP,0x4 */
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
    c->eip = 0x760141u; recomp_jump(c, 0x760144u); return;
}
__attribute__((noinline)) void fn_00760144(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00760144 MOVZX ECX,word ptr [ESI + 0xa] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00760148 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0076014c CMP EAX,ECX */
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
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0076014e MOV EBX,dword ptr [ESP + 0x14] */
    if (c->eflags_cf) { c->eip = 0x760152u; recomp_jump(c, 0x76016bu); return; }  /* 00760152 JB 0x76016b */
    c->eip = 0x760152u; recomp_jump(c, 0x760154u); return;
}
__attribute__((noinline)) void fn_00760154(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + 0x1u);  /* 00760154 LEA EDX,dword ptr [EAX + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[2]));  /* 00760157 MOV word ptr [ESI + 0xa],DX */
    c->r[1] = rd32(c->r[3]);  /* 0076015b MOV ECX,dword ptr [EBX] */
    {   /* 0076015d CMP ECX,dword ptr [0xb49918] */
        uint32_t a_ = c->r[1], b_ = rd32(0xb49918u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x760163u; recomp_jump(c, 0x76018fu); return; }  /* 00760163 JE 0x76018f */
    c->eip = 0x760163u; recomp_jump(c, 0x760165u); return;
}
__attribute__((noinline)) void fn_00760165(X86 *RECOMP_CTX c) {
    {   /* 00760165 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x760169u; recomp_jump(c, 0x76018fu); return;  /* 00760169 JMP 0x76018f */
}
__attribute__((noinline)) void fn_0076016b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0076016b MOV EDX,dword ptr [EBX] */
    c->r[1] = rd32(0xb49918u);  /* 0076016d MOV ECX,dword ptr [0xb49918] */
    {   /* 00760173 CMP EDX,ECX */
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
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 00760175 MOV EDX,dword ptr [ESI + 0x4] */
    c->r[7] = rd32((c->r[2] + c->r[0] * 4u));  /* 00760178 MOV EDI,dword ptr [EDX + EAX*0x4] */
    if (c->eflags_zf) { c->eip = 0x76017bu; recomp_jump(c, 0x760187u); return; }  /* 0076017b JE 0x760187 */
    c->eip = 0x76017bu; recomp_jump(c, 0x76017du); return;
}
__attribute__((noinline)) void fn_0076017d(X86 *RECOMP_CTX c) {
    {   /* 0076017d CMP EDI,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x76017fu; recomp_jump(c, 0x76018fu); return; }  /* 0076017f JNE 0x76018f */
    c->eip = 0x76017fu; recomp_jump(c, 0x760181u); return;
}
__attribute__((noinline)) void fn_00760181(X86 *RECOMP_CTX c) {
    {   /* 00760181 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x760185u; recomp_jump(c, 0x76018fu); return;  /* 00760185 JMP 0x76018f */
}
__attribute__((noinline)) void fn_00760187(X86 *RECOMP_CTX c) {
    {   /* 00760187 CMP EDI,ECX */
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
    if (c->eflags_zf) { c->eip = 0x760189u; recomp_jump(c, 0x76018fu); return; }  /* 00760189 JE 0x76018f */
    c->eip = 0x760189u; recomp_jump(c, 0x76018bu); return;
}
__attribute__((noinline)) void fn_0076018b(X86 *RECOMP_CTX c) {
    {   /* 0076018b DEC word ptr [ESI + 0xc] */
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
    c->eip = 0x76018bu; recomp_jump(c, 0x76018fu); return;
}
__attribute__((noinline)) void fn_0076018f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0076018f MOV ECX,dword ptr [ESI + 0x4] */
    c->r[6] = rd32((c->r[1] + c->r[0] * 4u));  /* 00760192 MOV ESI,dword ptr [ECX + EAX*0x4] */
    c->r[7] = (c->r[1] + c->r[0] * 4u);  /* 00760195 LEA EDI,dword ptr [ECX + EAX*0x4] */
    {   /* 00760198 CMP ESI,dword ptr [EBX] */
        uint32_t a_ = c->r[6], b_ = rd32(c->r[3]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76019au; recomp_jump(c, 0x7601ccu); return; }  /* 0076019a JE 0x7601cc */
    c->eip = 0x76019au; recomp_jump(c, 0x76019cu); return;
}
__attribute__((noinline)) void fn_0076019c(X86 *RECOMP_CTX c) {
    {   /* 0076019c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76019eu; recomp_jump(c, 0x7601bau); return; }  /* 0076019e JE 0x7601ba */
    c->eip = 0x76019eu; recomp_jump(c, 0x7601a0u); return;
}
__attribute__((noinline)) void fn_007601a0(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 007601a0 LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 007601a3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007601a4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7601aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7601a4u; recomp_jump(c, 0x7601aau); return;
}
__attribute__((noinline)) void fn_007601aa(X86 *RECOMP_CTX c) {
    {   /* 007601aa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7601acu; recomp_jump(c, 0x7601bau); return; }  /* 007601ac JNE 0x7601ba */
    c->eip = 0x7601acu; recomp_jump(c, 0x7601aeu); return;
}
__attribute__((noinline)) void fn_007601ae(X86 *RECOMP_CTX c) {
    {   /* 007601ae TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7601b0u; recomp_jump(c, 0x7601bau); return; }  /* 007601b0 JE 0x7601ba */
    c->eip = 0x7601b0u; recomp_jump(c, 0x7601b2u); return;
}
__attribute__((noinline)) void fn_007601b2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007601b2 MOV EAX,dword ptr [ESI] */
    {   /* 007601b4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007601b6 MOV ECX,ESI */
    {   /* 007601b8 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x7601bau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7601b8u; recomp_jump(c, 0x7601bau); return;
}
__attribute__((noinline)) void fn_007601ba(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 007601ba MOV EAX,dword ptr [EBX] */
    {   /* 007601bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[7], (uint32_t)(c->r[0]));  /* 007601be MOV dword ptr [EDI],EAX */
    if (c->eflags_zf) { c->eip = 0x7601c0u; recomp_jump(c, 0x7601ccu); return; }  /* 007601c0 JE 0x7601cc */
    c->eip = 0x7601c0u; recomp_jump(c, 0x7601c2u); return;
}
__attribute__((noinline)) void fn_007601c2(X86 *RECOMP_CTX c) {
    {   /* 007601c2 ADD EAX,0x4 */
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
    {   /* 007601c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007601c6 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x7601ccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7601c6u; recomp_jump(c, 0x7601ccu); return;
}
__attribute__((noinline)) void fn_007601cc(X86 *RECOMP_CTX c) {
    {   /* 007601cc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007601cd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007601ce POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007601cf RET 0x8 */
}
__attribute__((noinline)) void fn_007601e0(X86 *RECOMP_CTX c) {
    {   /* 007601e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007601e1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007601e2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007601e3 MOV ESI,ECX */
    {   /* 007601e5 CALL 0x7641f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7601eau);
        recomp_call(c, 0x7641f0u);
    }
    c->eip = 0x7601e5u; recomp_jump(c, 0x7601eau); return;
}
__attribute__((noinline)) void fn_007601ea(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa40e38u));  /* 007601ea MOV dword ptr [ESI],0xa40e38 */
    {   /* 007601f0 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007601f2 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x50u), (uint32_t)(0xa40e30u));  /* 007601f4 MOV dword ptr [ESI + 0x50],0xa40e30 */
    wr16((c->r[6] + 0x58u), (uint16_t)(0x1u));  /* 007601fb MOV word ptr [ESI + 0x58],0x1 */
    wr16((c->r[6] + 0x5eu), (uint16_t)(0x2u));  /* 00760201 MOV word ptr [ESI + 0x5e],0x2 */
    wr16((c->r[6] + 0x5au), (uint16_t)((uint16_t)c->r[7]));  /* 00760207 MOV word ptr [ESI + 0x5a],DI */
    wr16((c->r[6] + 0x5cu), (uint16_t)((uint16_t)c->r[7]));  /* 0076020b MOV word ptr [ESI + 0x5c],DI */
    {   /* 0076020f CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x760214u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x76020fu; recomp_jump(c, 0x760214u); return;
}
__attribute__((noinline)) void fn_00760214(X86 *RECOMP_CTX c) {
    {   /* 00760214 ADD ESP,0x4 */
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
    {   /* 00760217 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x760219u; recomp_jump(c, 0x760235u); return; }  /* 00760219 JE 0x760235 */
    c->eip = 0x760219u; recomp_jump(c, 0x76021bu); return;
}
__attribute__((noinline)) void fn_0076021b(X86 *RECOMP_CTX c) {
    {   /* 0076021b PUSH 0x71af20 */
        uint32_t v_ = 0x71af20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760220 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[0] + 0x4u);  /* 00760222 LEA EBX,dword ptr [EAX + 0x4] */
    {   /* 00760225 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760227 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[0], (uint32_t)(0x1u));  /* 00760228 MOV dword ptr [EAX],0x1 */
    {   /* 0076022e CALL 0x401080 */
        c->r[4] -= 4; wr32(c->r[4], 0x760233u);
        recomp_call(c, 0x401080u);
    }
    c->eip = 0x76022eu; recomp_jump(c, 0x760233u); return;
}
__attribute__((noinline)) void fn_00760233(X86 *RECOMP_CTX c) {
    c->eip = 0x760233u; recomp_jump(c, 0x760237u); return;  /* 00760233 JMP 0x760237 */
}
__attribute__((noinline)) void fn_00760235(X86 *RECOMP_CTX c) {
    {   /* 00760235 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x760235u; recomp_jump(c, 0x760237u); return;
}
__attribute__((noinline)) void fn_00760237(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[3]));  /* 00760237 MOV dword ptr [ESI + 0x54],EBX */
    wr16((c->r[6] + 0x68u), (uint16_t)((uint16_t)c->r[7]));  /* 0076023a MOV word ptr [ESI + 0x68],DI */
    wr16((c->r[6] + 0x6au), (uint16_t)((uint16_t)c->r[7]));  /* 0076023e MOV word ptr [ESI + 0x6a],DI */
    wr16((c->r[6] + 0x6cu), (uint16_t)((uint16_t)c->r[7]));  /* 00760242 MOV word ptr [ESI + 0x6c],DI */
    wr32((c->r[6] + 0x64u), (uint32_t)(c->r[7]));  /* 00760246 MOV dword ptr [ESI + 0x64],EDI */
    wr32((c->r[6] + 0x60u), (uint32_t)(0xa40e34u));  /* 00760249 MOV dword ptr [ESI + 0x60],0xa40e34 */
    wr16((c->r[6] + 0x6eu), (uint16_t)(0x1u));  /* 00760250 MOV word ptr [ESI + 0x6e],0x1 */
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[7]));  /* 00760256 MOV dword ptr [ESI + 0x70],EDI */
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[7]));  /* 00760259 MOV dword ptr [ESI + 0x74],EDI */
    c->r[1] = rd32(0xacf7e0u);  /* 0076025c MOV ECX,dword ptr [0xacf7e0] */
    c->r[0] = (c->r[6] + 0x78u);  /* 00760262 LEA EAX,dword ptr [ESI + 0x78] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00760265 MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xacf7e4u);  /* 00760267 MOV EDX,dword ptr [0xacf7e4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0076026d MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xacf7e8u);  /* 00760270 MOV ECX,dword ptr [0xacf7e8] */
    {   /* 00760276 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 00760277 MOV dword ptr [EAX + 0x8],ECX */
    c->r[0] = c->r[6];  /* 0076027a MOV EAX,ESI */
    {   /* 0076027c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0076027d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0076027e RET */
}
__attribute__((noinline)) void fn_00760280(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb49968u;  /* 00760280 MOV EAX,0xb49968 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00760285 RET */
}
__attribute__((noinline)) void fn_00760290(X86 *RECOMP_CTX c) {
    {   /* 00760290 SUB ESP,0x18 */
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
    {   /* 00760293 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760294 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760295 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 00760296 MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[7] + 0x208u));  /* 0076029a MOV EAX,dword ptr [EDI + 0x208] */
    c->r[3] = (c->r[3] & 0xffff0000u) | ((rd16((c->r[0] + 0x8u))) & 0xffffu);  /* 007602a0 MOV BX,word ptr [EAX + 0x8] */
    c->r[6] = c->r[1];  /* 007602a4 MOV ESI,ECX */
    {   /* 007602a6 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x7602abu);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x7602a6u; recomp_jump(c, 0x7602abu); return;
}
__attribute__((noinline)) void fn_007602ab(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[3]);  /* 007602ab MOVZX ECX,BX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 007602ae CDQ */
    {   /* 007602af IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x7602afu);
        if (reob_fault) return;
    }
    c->r[0] = rd32((c->r[7] + 0x208u));  /* 007602b1 MOV EAX,dword ptr [EDI + 0x208] */
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 007602b7 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 007602ba TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[0] + 0x20u));  /* 007602bc MOV EBX,dword ptr [EAX + 0x20] */
    if (!c->eflags_zf) { c->eip = 0x7602bfu; recomp_jump(c, 0x7602ccu); return; }  /* 007602bf JNE 0x7602cc */
    c->eip = 0x7602bfu; recomp_jump(c, 0x7602c1u); return;
}
__attribute__((noinline)) void fn_007602c1(X86 *RECOMP_CTX c) {
    {   /* 007602c1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007602c2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007602c3 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007602c5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007602c6 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 007602c9 RET 0xc */
}
__attribute__((noinline)) void fn_007602cc(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[2] + c->r[2] * 2u);  /* 007602cc LEA EAX,dword ptr [EDX + EDX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 007602cf SHL EAX,0x2 */
    c->r[2] = (c->r[0] + c->r[1]);  /* 007602d2 LEA EDX,dword ptr [EAX + ECX*0x1] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 007602d5 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 007602d9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32(c->r[2]);  /* 007602da MOV EBP,dword ptr [EDX] */
    wr32(c->r[1], (uint32_t)(c->r[5]));  /* 007602dc MOV dword ptr [ECX],EBP */
    c->r[5] = rd32((c->r[2] + 0x4u));  /* 007602de MOV EBP,dword ptr [EDX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[5]));  /* 007602e1 MOV dword ptr [ECX + 0x4],EBP */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 007602e4 MOV EDX,dword ptr [EDX + 0x8] */
    {   /* 007602e7 ADD EAX,EBX */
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
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 007602e9 MOV dword ptr [ECX + 0x8],EDX */
    c->r[1] = rd32(c->r[0]);  /* 007602ec MOV ECX,dword ptr [EAX] */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 007602ee MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 007602f1 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007602f4 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 007602f8 MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 007602fb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 007602fd MOV EAX,dword ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00760301 MOV dword ptr [ESP + 0x10],ECX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 00760305 MOV dword ptr [ESP + 0x14],EDX */
    {   /* 00760309 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x76030au; recomp_jump(c, 0x76036fu); return; }  /* 0076030a JNE 0x76036f */
    c->eip = 0x76030au; recomp_jump(c, 0x76030cu); return;
}
__attribute__((noinline)) void fn_0076030c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x208u));  /* 0076030c MOV ECX,dword ptr [EDI + 0x208] */
    c->r[2] = rd32((c->r[1] + 0x20u));  /* 00760312 MOV EDX,dword ptr [ECX + 0x20] */
    {   /* 00760315 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x760317u; recomp_jump(c, 0x76036fu); return; }  /* 00760317 JE 0x76036f */
    c->eip = 0x760317u; recomp_jump(c, 0x760319u); return;
}
__attribute__((noinline)) void fn_00760319(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 00760319 FLD float ptr [EAX + 0x8] */
    c->r[2] = c->r[0];  /* 0076031c MOV EDX,EAX */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0076031e FLD float ptr [EAX + 0x4] */
    fpush(c, (double)rdf32(c->r[0]));  /* 00760321 FLD float ptr [EAX] */
    fpush_st(c, 0);  /* 00760323 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00760325 FMUL ST1 */
    fpush_st(c, 2);  /* 00760327 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 00760329 FMUL ST3 */
    {   /* 0076032b FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 0076032d FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0076032f FMUL ST4 */
    {   /* 00760331 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 00760333 FSQRT */
    {   /* 00760335 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 00760337 FSTP ST0 */
    fdrop(c);  /* 00760339 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0076033b FLD float ptr [ESP + 0xc] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0076033f FMUL ST1 */
    {   /* 00760341 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00760345 MOV ECX,dword ptr [ESP + 0x18] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00760349 FLD float ptr [ESP + 0x10] */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0076034d MOV dword ptr [EDX],ECX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0076034f FMUL ST1 */
    {   /* 00760351 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00760355 MOV ECX,dword ptr [ESP + 0x1c] */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00760359 FLD float ptr [ESP + 0x14] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0076035d MOV dword ptr [EDX + 0x4],ECX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00760360 FMUL ST1 */
    {   /* 00760362 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00760366 MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[1]));  /* 0076036a MOV dword ptr [EDX + 0x8],ECX */
    fdrop(c);  /* 0076036d FSTP ST0 */
    c->eip = 0x76036du; recomp_jump(c, 0x76036fu); return;
}
__attribute__((noinline)) void fn_0076036f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0076036f MOV EDX,dword ptr [ESP + 0x2c] */
    {   /* 00760373 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760374 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760375 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00760376 MOV ECX,ESI */
    {   /* 00760378 CALL 0x75f670 */
        c->r[4] -= 4; wr32(c->r[4], 0x76037du);
        recomp_call(c, 0x75f670u);
    }
    c->eip = 0x760378u; recomp_jump(c, 0x76037du); return;
}
__attribute__((noinline)) void fn_0076037d(X86 *RECOMP_CTX c) {
    {   /* 0076037d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0076037e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0076037f MOV AL,0x1 */
    {   /* 00760381 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760382 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00760385 RET 0xc */
}
__attribute__((noinline)) void fn_00760390(X86 *RECOMP_CTX c) {
    {   /* 00760390 SUB ESP,0x3c */
        uint32_t a_ = c->r[4], b_ = 0x3cu;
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
    {   /* 00760393 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x44u));  /* 00760394 MOV EBX,dword ptr [ESP + 0x44] */
    {   /* 00760398 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0076039a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076039b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076039c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0076039d MOV dword ptr [ESP + 0x18],ECX */
    if (c->eflags_zf) { c->eip = 0x7603a1u; recomp_jump(c, 0x760460u); return; }  /* 007603a1 JE 0x760460 */
    c->eip = 0x7603a1u; recomp_jump(c, 0x7603a7u); return;
}
__attribute__((noinline)) void fn_007603a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 007603a7 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 007603a9 MOV ECX,EBX */
    {   /* 007603ab CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x7603aeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7603abu; recomp_jump(c, 0x7603aeu); return;
}
__attribute__((noinline)) void fn_007603ae(X86 *RECOMP_CTX c) {
    {   /* 007603ae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7603b0u; recomp_jump(c, 0x760447u); return; }  /* 007603b0 JE 0x760447 */
    c->eip = 0x7603b0u; recomp_jump(c, 0x7603b6u); return;
}
__attribute__((noinline)) void fn_007603b6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x208u));  /* 007603b6 MOV ECX,dword ptr [EBX + 0x208] */
    c->r[2] = rd32(c->r[1]);  /* 007603bc MOV EDX,dword ptr [ECX] */
    {   /* 007603be CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x7603c1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7603beu; recomp_jump(c, 0x7603c1u); return;
}
__attribute__((noinline)) void fn_007603c1(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)((uint16_t)c->r[0]);  /* 007603c1 MOVZX EDI,AX */
    {   /* 007603c4 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x7603c9u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x7603c4u; recomp_jump(c, 0x7603c9u); return;
}
__attribute__((noinline)) void fn_007603c9(X86 *RECOMP_CTX c) {
    {   /* 007603c9 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007603cb DIV EDI */
        div32(c, (uint32_t)(c->r[7]), 0x7603cbu);
        if (reob_fault) return;
    }
    {   /* 007603cd XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[2];  /* 007603cf MOV ESI,EDX */
    c->eip = 0x7603cfu; recomp_jump(c, 0x7603d1u); return;
}
__attribute__((noinline)) void fn_007603d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x208u));  /* 007603d1 MOV ECX,dword ptr [EBX + 0x208] */
    c->r[0] = rd32(c->r[1]);  /* 007603d7 MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[4] + 0x14u);  /* 007603d9 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 007603dd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x54u);  /* 007603de LEA EDX,dword ptr [ESP + 0x54] */
    {   /* 007603e2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 007603e3 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007603e7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007603e8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007603e9 CALL dword ptr [EAX + 0x60] */
        uint32_t t_ = rd32((c->r[0] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x7603ecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7603e9u; recomp_jump(c, 0x7603ecu); return;
}
__attribute__((noinline)) void fn_007603ec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007603ec MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x50u));  /* 007603f0 MOV ECX,dword ptr [ESP + 0x50] */
    {   /* 007603f4 CMP AX,CX */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7603f7u; recomp_jump(c, 0x760407u); return; }  /* 007603f7 JE 0x760407 */
    c->eip = 0x7603f7u; recomp_jump(c, 0x7603f9u); return;
}
__attribute__((noinline)) void fn_007603f9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 007603f9 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 007603fd CMP AX,DX */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x760400u; recomp_jump(c, 0x760407u); return; }  /* 00760400 JE 0x760407 */
    c->eip = 0x760400u; recomp_jump(c, 0x760402u); return;
}
__attribute__((noinline)) void fn_00760402(X86 *RECOMP_CTX c) {
    {   /* 00760402 CMP CX,DX */
        uint32_t a_ = (uint16_t)c->r[1], b_ = (uint16_t)c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x760405u; recomp_jump(c, 0x760414u); return; }  /* 00760405 JNE 0x760414 */
    c->eip = 0x760405u; recomp_jump(c, 0x760407u); return;
}
__attribute__((noinline)) void fn_00760407(X86 *RECOMP_CTX c) {
    {   /* 00760407 INC ESI */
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
    {   /* 00760408 CMP ESI,EDI */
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
    if (c->eflags_cf) { c->eip = 0x76040au; recomp_jump(c, 0x76040eu); return; }  /* 0076040a JB 0x76040e */
    c->eip = 0x76040au; recomp_jump(c, 0x76040cu); return;
}
__attribute__((noinline)) void fn_0076040c(X86 *RECOMP_CTX c) {
    {   /* 0076040c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x76040cu; recomp_jump(c, 0x76040eu); return;
}
__attribute__((noinline)) void fn_0076040e(X86 *RECOMP_CTX c) {
    {   /* 0076040e INC EBP */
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
    {   /* 0076040f CMP EBP,0x6 */
        uint32_t a_ = c->r[5], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x760412u; recomp_jump(c, 0x7603d1u); return; }  /* 00760412 JL 0x7603d1 */
    c->eip = 0x760412u; recomp_jump(c, 0x760414u); return;
}
__attribute__((noinline)) void fn_00760414(X86 *RECOMP_CTX c) {
    {   /* 00760414 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x760419u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x760414u; recomp_jump(c, 0x760419u); return;
}
__attribute__((noinline)) void fn_00760419(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 00760419 CDQ */
    c->r[1] = 0x3u;  /* 0076041a MOV ECX,0x3 */
    {   /* 0076041f IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x76041fu);
        if (reob_fault) return;
    }
    {   /* 00760421 DEC EDX */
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
    if (c->eflags_zf) { c->eip = 0x760422u; recomp_jump(c, 0x760435u); return; }  /* 00760422 JE 0x760435 */
    c->eip = 0x760422u; recomp_jump(c, 0x760424u); return;
}
__attribute__((noinline)) void fn_00760424(X86 *RECOMP_CTX c) {
    {   /* 00760424 DEC EDX */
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
    if (!c->eflags_zf) { c->eip = 0x760425u; recomp_jump(c, 0x7604a3u); return; }  /* 00760425 JNE 0x7604a3 */
    c->eip = 0x760425u; recomp_jump(c, 0x76042bu); return;
}
__attribute__((noinline)) void fn_0076042b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0076042b MOV EDX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[2]));  /* 0076042f MOV dword ptr [ESP + 0x50],EDX */
    c->eip = 0x760433u; recomp_jump(c, 0x7604a3u); return;  /* 00760433 JMP 0x7604a3 */
}
__attribute__((noinline)) void fn_00760435(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x50u));  /* 00760435 MOV EAX,dword ptr [ESP + 0x50] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00760439 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0076043d MOV dword ptr [ESP + 0x10],EAX */
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[1]));  /* 00760441 MOV dword ptr [ESP + 0x50],ECX */
    c->eip = 0x760445u; recomp_jump(c, 0x7604a3u); return;  /* 00760445 JMP 0x7604a3 */
}
__attribute__((noinline)) void fn_00760447(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 00760447 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 00760449 MOV ECX,EBX */
    {   /* 0076044b CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x76044eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x76044bu; recomp_jump(c, 0x76044eu); return;
}
__attribute__((noinline)) void fn_0076044e(X86 *RECOMP_CTX c) {
    {   /* 0076044e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x760450u; recomp_jump(c, 0x760460u); return; }  /* 00760450 JE 0x760460 */
    c->eip = 0x760450u; recomp_jump(c, 0x760452u); return;
}
__attribute__((noinline)) void fn_00760452(X86 *RECOMP_CTX c) {
    {   /* 00760452 CMP EAX,0xb48db4 */
        uint32_t a_ = c->r[0], b_ = 0xb48db4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x760457u; recomp_jump(c, 0x76046cu); return; }  /* 00760457 JE 0x76046c */
    c->eip = 0x760457u; recomp_jump(c, 0x760459u); return;
}
__attribute__((noinline)) void fn_00760459(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00760459 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0076045c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x76045eu; recomp_jump(c, 0x760452u); return; }  /* 0076045e JNE 0x760452 */
    c->eip = 0x76045eu; recomp_jump(c, 0x760460u); return;
}
__attribute__((noinline)) void fn_00760460(X86 *RECOMP_CTX c) {
    {   /* 00760460 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00760461 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00760462 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00760463 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760465 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760466 ADD ESP,0x3c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00760469 RET 0xc */
}
__attribute__((noinline)) void fn_0076046c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x208u));  /* 0076046c MOV EAX,dword ptr [EBX + 0x208] */
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[0] + 0x8u))) & 0xffffu);  /* 00760472 MOV SI,word ptr [EAX + 0x8] */
    {   /* 00760476 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x76047bu);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x760476u; recomp_jump(c, 0x76047bu); return;
}
__attribute__((noinline)) void fn_0076047b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 0076047b MOV dword ptr [ESP + 0x50],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x50u)));  /* 0076047f FILD dword ptr [ESP + 0x50] */
    c->r[1] = (uint32_t)((uint16_t)c->r[6]);  /* 00760483 MOVZX ECX,SI */
    {   /* 00760486 DEC ECX */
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
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[1]));  /* 00760487 MOV dword ptr [ESP + 0x50],ECX */
    {   /* 0076048b FIMUL dword ptr [ESP + 0x50] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x50u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0076048f FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00760495 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x76049au);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x760495u; recomp_jump(c, 0x76049au); return;
}
__attribute__((noinline)) void fn_0076049a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0076049a MOV dword ptr [ESP + 0x10],EAX */
    {   /* 0076049e INC EAX */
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
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 0076049f MOV dword ptr [ESP + 0x50],EAX */
    c->eip = 0x76049fu; recomp_jump(c, 0x7604a3u); return;
}
__attribute__((noinline)) void fn_007604a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x208u));  /* 007604a3 MOV EAX,dword ptr [EBX + 0x208] */
    c->r[2] = rd32((c->r[0] + 0x1cu));  /* 007604a9 MOV EDX,dword ptr [EAX + 0x1c] */
    {   /* 007604ac TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = rd32((c->r[0] + 0x20u));  /* 007604ae MOV EBP,dword ptr [EAX + 0x20] */
    if (c->eflags_zf) { c->eip = 0x7604b1u; recomp_jump(c, 0x760460u); return; }  /* 007604b1 JE 0x760460 */
    c->eip = 0x7604b1u; recomp_jump(c, 0x7604b3u); return;
}
__attribute__((noinline)) void fn_007604b3(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[4] + 0x10u)));  /* 007604b3 MOVZX EAX,word ptr [ESP + 0x10] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 007604b8 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 007604bb SHL EAX,0x2 */
    c->r[1] = (c->r[0] + c->r[2]);  /* 007604be LEA ECX,dword ptr [EAX + EDX*0x1] */
    c->r[6] = rd32(c->r[1]);  /* 007604c1 MOV ESI,dword ptr [ECX] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[6]));  /* 007604c3 MOV dword ptr [ESP + 0x1c],ESI */
    c->r[6] = rd32((c->r[1] + 0x4u));  /* 007604c7 MOV ESI,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 007604ca MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[1]));  /* 007604cd MOV dword ptr [ESP + 0x24],ECX */
    c->r[1] = (uint32_t)(rd16((c->r[4] + 0x50u)));  /* 007604d1 MOVZX ECX,word ptr [ESP + 0x50] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[6]));  /* 007604d6 MOV dword ptr [ESP + 0x20],ESI */
    c->r[1] = (c->r[1] + c->r[1] * 2u);  /* 007604da LEA ECX,dword ptr [ECX + ECX*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 007604dd SHL ECX,0x2 */
    {   /* 007604e0 ADD EDX,ECX */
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
    c->r[6] = rd32(c->r[2]);  /* 007604e2 MOV ESI,dword ptr [EDX] */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[6]));  /* 007604e4 MOV dword ptr [ESP + 0x28],ESI */
    c->r[6] = rd32((c->r[2] + 0x4u));  /* 007604e8 MOV ESI,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 007604eb MOV EDX,dword ptr [EDX + 0x8] */
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[7] = rd32((c->r[4] + 0x54u));  /* 007604f6 MOV EDI,dword ptr [ESP + 0x54] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 007604fa MOV dword ptr [ESP + 0x2c],ESI */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 007604fe MOV dword ptr [ESP + 0x30],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 00760502 FLD float ptr [ESP + 0x2c] */
    c->r[2] = c->r[7];  /* 00760506 MOV EDX,EDI */
    {   /* 00760508 FADD float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00760514 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 00760518 FXCH ST0,ST1 */
    {   /* 0076051a FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00760520 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x34u));  /* 00760524 MOV ESI,dword ptr [ESP + 0x34] */
    wr32(c->r[2], (uint32_t)(c->r[6]));  /* 00760528 MOV dword ptr [EDX],ESI */
    {   /* 0076052a FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00760530 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x38u));  /* 00760534 MOV ESI,dword ptr [ESP + 0x38] */
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 00760538 FLD float ptr [ESP + 0x48] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[6]));  /* 0076053c MOV dword ptr [EDX + 0x4],ESI */
    {   /* 0076053f FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00760545 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[4] + 0x3cu));  /* 00760549 MOV ESI,dword ptr [ESP + 0x3c] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[6]));  /* 0076054d MOV dword ptr [EDX + 0x8],ESI */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00760550 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[6] = rd32((c->r[2] + 0x70u));  /* 00760554 MOV ESI,dword ptr [EDX + 0x70] */
    {   /* 00760557 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x58u));  /* 00760559 MOV ESI,dword ptr [ESP + 0x58] */
    if (!c->eflags_zf) { c->eip = 0x76055du; recomp_jump(c, 0x76063au); return; }  /* 0076055d JNE 0x76063a */
    c->eip = 0x76055du; recomp_jump(c, 0x760563u); return;
}
__attribute__((noinline)) void fn_00760563(X86 *RECOMP_CTX c) {
    {   /* 00760563 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x760565u; recomp_jump(c, 0x76063au); return; }  /* 00760565 JE 0x76063a */
    c->eip = 0x760565u; recomp_jump(c, 0x76056bu); return;
}
__attribute__((noinline)) void fn_0076056b(X86 *RECOMP_CTX c) {
    {   /* 0076056b ADD EAX,EBP */
        uint32_t a_ = c->r[0], b_ = c->r[5];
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
    c->r[2] = rd32(c->r[0]);  /* 0076056d MOV EDX,dword ptr [EAX] */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[2]));  /* 0076056f MOV dword ptr [ESP + 0x40],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00760573 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00760576 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00760579 ADD ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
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
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 0076057b MOV dword ptr [ESP + 0x44],EDX */
    c->r[2] = rd32(c->r[1]);  /* 0076057f MOV EDX,dword ptr [ECX] */
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[0]));  /* 00760581 MOV dword ptr [ESP + 0x48],EAX */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 00760585 MOV EAX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00760588 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[2]));  /* 0076058b MOV dword ptr [ESP + 0x34],EDX */
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x40u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 00760597 MOV dword ptr [ESP + 0x38],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 0076059b FLD float ptr [ESP + 0x38] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 0076059f MOV dword ptr [ESP + 0x3c],ECX */
    {   /* 007605a3 FADD float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[2] = (c->r[4] + 0x34u);  /* 007605a7 LEA EDX,dword ptr [ESP + 0x34] */
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 007605ab FLD float ptr [ESP + 0x3c] */
    {   /* 007605af PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007605b0 FADD float ptr [ESP + 0x4c] */
        double v_ = (double)rdf32((c->r[4] + 0x4cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007605b4 FSTP float ptr [ESP + 0x4c] */
        wrf32((c->r[4] + 0x4cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 007605b8 FXCH ST0,ST1 */
    {   /* 007605ba FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007605c0 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007605c4 FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007605ca FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x4cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9eb534u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 007605d8 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007605dc CALL 0x4b5ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7605e1u);
        recomp_call(c, 0x4b5ec0u);
    }
    c->eip = 0x7605dcu; recomp_jump(c, 0x7605e1u); return;
}
__attribute__((noinline)) void fn_007605e1(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x8u)));  /* 007605e1 FLD float ptr [ESI + 0x8] */
    c->r[0] = c->r[6];  /* 007605e4 MOV EAX,ESI */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 007605e6 FLD float ptr [ESI + 0x4] */
    {   /* 007605e9 ADD ESP,0x4 */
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
    fpush(c, (double)rdf32(c->r[6]));  /* 007605ec FLD float ptr [ESI] */
    fpush_st(c, 0);  /* 007605ee FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007605f0 FMUL ST1 */
    fpush_st(c, 2);  /* 007605f2 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 007605f4 FMUL ST3 */
    {   /* 007605f6 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 007605f8 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 007605fa FMUL ST4 */
    {   /* 007605fc FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007605fe FSQRT */
    {   /* 00760600 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 00760602 FSTP ST0 */
    fdrop(c);  /* 00760604 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 00760606 FLD float ptr [ESP + 0x34] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0076060a FMUL ST1 */
    {   /* 0076060c FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 00760610 MOV ECX,dword ptr [ESP + 0x40] */
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 00760614 FLD float ptr [ESP + 0x38] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00760618 MOV dword ptr [EAX],ECX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0076061a FMUL ST1 */
    {   /* 0076061c FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 00760620 MOV EDX,dword ptr [ESP + 0x44] */
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 00760624 FLD float ptr [ESP + 0x3c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00760628 MOV dword ptr [EAX + 0x4],EDX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0076062b FMUL ST1 */
    {   /* 0076062d FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x48u));  /* 00760631 MOV ECX,dword ptr [ESP + 0x48] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 00760635 MOV dword ptr [EAX + 0x8],ECX */
    fdrop(c);  /* 00760638 FSTP ST0 */
    c->eip = 0x760638u; recomp_jump(c, 0x76063au); return;
}
__attribute__((noinline)) void fn_0076063a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0076063a MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0076063e CMP dword ptr [EDX + 0x74],0x4 */
        uint32_t ad_ = (c->r[2] + 0x74u);
        uint32_t a_ = rd32(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x760642u; recomp_jump(c, 0x7606d1u); return; }  /* 00760642 JNE 0x7606d1 */
    c->eip = 0x760642u; recomp_jump(c, 0x760648u); return;
}
__attribute__((noinline)) void fn_00760648(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 00760648 FLD float ptr [ESP + 0x28] */
    {   /* 0076064c FSUB float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00760650 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 00760654 FLD float ptr [ESP + 0x2c] */
    {   /* 00760658 FSUB float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0076065c FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 00760660 FLD float ptr [ESP + 0x30] */
    {   /* 00760664 FSUB float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00760668 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0076066c CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x760671u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x76066cu; recomp_jump(c, 0x760671u); return;
}
__attribute__((noinline)) void fn_00760671(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[0]));  /* 00760671 MOV dword ptr [ESP + 0x54],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x54u)));  /* 00760675 FILD dword ptr [ESP + 0x54] */
    c->r[0] = c->r[7];  /* 00760679 MOV EAX,EDI */
    {   /* 0076067b FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 00760681 FLD float ptr [ESP + 0x40] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00760685 FMUL ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 00760687 FLD float ptr [ESP + 0x44] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 0076068b FMUL ST2 */
    {   /* 0076068d FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 00760691 FLD float ptr [ESP + 0x48] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 00760695 FMUL ST2 */
    {   /* 00760697 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0076069b FADD float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0076069f FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 007606a3 MOV ECX,dword ptr [ESP + 0x40] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 007606a7 MOV dword ptr [EAX],ECX */
    fdrop(c);  /* 007606a9 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007606b3 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 007606b7 MOV EDX,dword ptr [ESP + 0x44] */
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 007606bb FLD float ptr [ESP + 0x3c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 007606bf MOV dword ptr [EAX + 0x4],EDX */
    {   /* 007606c2 FADD float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007606c6 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x48u));  /* 007606ca MOV ECX,dword ptr [ESP + 0x48] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 007606ce MOV dword ptr [EAX + 0x8],ECX */
    c->eip = 0x7606ceu; recomp_jump(c, 0x7606d1u); return;
}
__attribute__((noinline)) void fn_007606d1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007606d1 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 007606d5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007606d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007606d7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007606d8 CALL 0x75f670 */
        c->r[4] -= 4; wr32(c->r[4], 0x7606ddu);
        recomp_call(c, 0x75f670u);
    }
    c->eip = 0x7606d8u; recomp_jump(c, 0x7606ddu); return;
}
__attribute__((noinline)) void fn_007606dd(X86 *RECOMP_CTX c) {
    {   /* 007606dd POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007606de POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007606df POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007606e0 MOV AL,0x1 */
    {   /* 007606e2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007606e3 ADD ESP,0x3c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 007606e6 RET 0xc */
}
__attribute__((noinline)) void fn_007606f0(X86 *RECOMP_CTX c) {
    {   /* 007606f0 SUB ESP,0x18 */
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
    {   /* 007606f3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007606f4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 007606f5 MOV EDI,dword ptr [ESP + 0x28] */
    {   /* 007606f9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 007606fb MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x7606fdu; recomp_jump(c, 0x76082eu); return; }  /* 007606fd JE 0x76082e */
    c->eip = 0x7606fdu; recomp_jump(c, 0x760703u); return;
}
__attribute__((noinline)) void fn_00760703(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00760703 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 00760705 MOV ECX,EDI */
    {   /* 00760707 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x76070au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x760707u; recomp_jump(c, 0x76070au); return;
}
__attribute__((noinline)) void fn_0076070a(X86 *RECOMP_CTX c) {
    {   /* 0076070a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76070cu; recomp_jump(c, 0x76082eu); return; }  /* 0076070c JE 0x76082e */
    c->eip = 0x76070cu; recomp_jump(c, 0x760712u); return;
}
__attribute__((noinline)) void fn_00760712(X86 *RECOMP_CTX c) {
    {   /* 00760712 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x28u));  /* 00760713 MOV EBP,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 00760717 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 0076071a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x76071cu; recomp_jump(c, 0x760729u); return; }  /* 0076071c JNE 0x760729 */
    c->eip = 0x76071cu; recomp_jump(c, 0x76071eu); return;
}
__attribute__((noinline)) void fn_0076071e(X86 *RECOMP_CTX c) {
    {   /* 0076071e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0076071f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00760720 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760722 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760723 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00760726 RET 0x10 */
}
__attribute__((noinline)) void fn_00760729(X86 *RECOMP_CTX c) {
    {   /* 00760729 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 0076072a MOVZX ESI,word ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 0076072e MOV dword ptr [ESP + 0x2c],ESI */
    {   /* 00760732 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x760737u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x760732u; recomp_jump(c, 0x760737u); return;
}
__attribute__((noinline)) void fn_00760737(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 00760737 MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0076073b FILD dword ptr [ESP + 0x30] */
    {   /* 0076073f FIMUL dword ptr [ESP + 0x2c] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00760743 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00760749 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x76074eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x760749u; recomp_jump(c, 0x76074eu); return;
}
__attribute__((noinline)) void fn_0076074e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0xffffffffu);  /* 0076074e LEA ECX,dword ptr [ESI + -0x1] */
    {   /* 00760751 CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x760753u; recomp_jump(c, 0x760757u); return; }  /* 00760753 JL 0x760757 */
    c->eip = 0x760753u; recomp_jump(c, 0x760755u); return;
}
__attribute__((noinline)) void fn_00760755(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 00760755 MOV EAX,ECX */
    c->eip = 0x760755u; recomp_jump(c, 0x760757u); return;
}
__attribute__((noinline)) void fn_00760757(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 00760757 MOV ECX,dword ptr [EBP + 0x8] */
    c->r[0] = imul2_32_f(c, c->r[0], 0x2cu);  /* 0076075a IMUL EAX,EAX,0x2c */
    {   /* 0076075d ADD EAX,dword ptr [ECX + 0xc] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[1] + 0xcu));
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
    c->r[6] = c->r[0];  /* 00760760 MOV ESI,EAX */
    {   /* 00760762 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x760767u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x760762u; recomp_jump(c, 0x760767u); return;
}
__attribute__((noinline)) void fn_00760767(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x1cu)));  /* 00760767 MOVZX EDX,word ptr [ESI + 0x1c] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0076076b MOV dword ptr [ESP + 0x30],EAX */
    {   /* 0076076f DEC EDX */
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
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 00760770 FILD dword ptr [ESP + 0x30] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 00760774 MOV dword ptr [ESP + 0x30],EDX */
    {   /* 00760778 FIMUL dword ptr [ESP + 0x30] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0076077c FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00760782 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x760787u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x760782u; recomp_jump(c, 0x760787u); return;
}
__attribute__((noinline)) void fn_00760787(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x20cu));  /* 00760787 MOV ECX,dword ptr [EDI + 0x20c] */
    {   /* 0076078d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x76078fu; recomp_jump(c, 0x76079du); return; }  /* 0076078f JNE 0x76079d */
    c->eip = 0x76078fu; recomp_jump(c, 0x760791u); return;
}
__attribute__((noinline)) void fn_00760791(X86 *RECOMP_CTX c) {
    {   /* 00760791 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00760792 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00760793 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00760794 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760796 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760797 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0076079a RET 0x10 */
}
__attribute__((noinline)) void fn_0076079d(X86 *RECOMP_CTX c) {
    {   /* 0076079d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076079e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076079f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007607a0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x2cu);  /* 007607a1 LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 007607a5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 007607a6 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 007607aa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 007607ab MOV ECX,EBX */
    {   /* 007607ad CALL 0x75f930 */
        c->r[4] -= 4; wr32(c->r[4], 0x7607b2u);
        recomp_call(c, 0x75f930u);
    }
    c->eip = 0x7607adu; recomp_jump(c, 0x7607b2u); return;
}
__attribute__((noinline)) void fn_007607b2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x34u));  /* 007607b2 MOV ESI,dword ptr [ESP + 0x34] */
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 007607b6 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 007607ba MOV ECX,dword ptr [ESP + 0x14] */
    c->r[5] = rd32((c->r[4] + 0x38u));  /* 007607be MOV EBP,dword ptr [ESP + 0x38] */
    c->r[2] = c->r[6];  /* 007607c2 MOV EDX,ESI */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 007607c4 MOV dword ptr [EDX],EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007607c6 MOV EAX,dword ptr [ESP + 0x18] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 007607ca MOV dword ptr [EDX + 0x4],ECX */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 007607cd MOV dword ptr [EDX + 0x8],EAX */
    c->r[0] = rd32((c->r[3] + 0x70u));  /* 007607d0 MOV EAX,dword ptr [EBX + 0x70] */
    {   /* 007607d3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7607d5u; recomp_jump(c, 0x760818u); return; }  /* 007607d5 JNE 0x760818 */
    c->eip = 0x7607d5u; recomp_jump(c, 0x7607d7u); return;
}
__attribute__((noinline)) void fn_007607d7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x208u));  /* 007607d7 MOV ECX,dword ptr [EDI + 0x208] */
    c->r[0] = rd32((c->r[1] + 0x20u));  /* 007607dd MOV EAX,dword ptr [ECX + 0x20] */
    {   /* 007607e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7607e2u; recomp_jump(c, 0x760818u); return; }  /* 007607e2 JE 0x760818 */
    c->eip = 0x7607e2u; recomp_jump(c, 0x7607e4u); return;
}
__attribute__((noinline)) void fn_007607e4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 007607e4 MOV ECX,EBP */
    {   /* 007607e6 CALL 0x4043b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7607ebu);
        recomp_call(c, 0x4043b0u);
    }
    c->eip = 0x7607e6u; recomp_jump(c, 0x7607ebu); return;
}
__attribute__((noinline)) void fn_007607eb(X86 *RECOMP_CTX c) {
    {   /* 007607eb FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 007607ef MOV EAX,dword ptr [ESP + 0x30] */
    c->r[2] = (c->r[4] + 0x1cu);  /* 007607f3 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 007607f7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007607f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 007607f9 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 007607fd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007607fe CALL 0x476350 */
        c->r[4] -= 4; wr32(c->r[4], 0x760803u);
        recomp_call(c, 0x476350u);
    }
    c->eip = 0x7607feu; recomp_jump(c, 0x760803u); return;
}
__attribute__((noinline)) void fn_00760803(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00760803 MOV ECX,dword ptr [EAX] */
    c->r[2] = c->r[5];  /* 00760805 MOV EDX,EBP */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 00760807 MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00760809 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0076080c MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0076080f MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00760812 ADD ESP,0xc */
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
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 00760815 MOV dword ptr [EDX + 0x8],EAX */
    c->eip = 0x760815u; recomp_jump(c, 0x760818u); return;
}
__attribute__((noinline)) void fn_00760818(X86 *RECOMP_CTX c) {
    {   /* 00760818 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760819 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076081a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0076081b MOV ECX,EBX */
    {   /* 0076081d CALL 0x75f670 */
        c->r[4] -= 4; wr32(c->r[4], 0x760822u);
        recomp_call(c, 0x75f670u);
    }
    c->eip = 0x76081du; recomp_jump(c, 0x760822u); return;
}
__attribute__((noinline)) void fn_00760822(X86 *RECOMP_CTX c) {
    {   /* 00760822 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00760823 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00760824 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00760825 MOV AL,0x1 */
    {   /* 00760827 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760828 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0076082b RET 0x10 */
}
__attribute__((noinline)) void fn_0076082e(X86 *RECOMP_CTX c) {
    {   /* 0076082e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0076082f XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760831 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760832 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00760835 RET 0x10 */
}
__attribute__((noinline)) void fn_00760840(X86 *RECOMP_CTX c) {
    {   /* 00760840 SUB ESP,0x64 */
        uint32_t a_ = c->r[4], b_ = 0x64u;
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
    {   /* 00760843 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x70u));  /* 00760844 MOV EBP,dword ptr [ESP + 0x70] */
    {   /* 00760848 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0076084a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0076084b MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x76084du; recomp_jump(c, 0x760bbbu); return; }  /* 0076084d JE 0x760bbb */
    c->eip = 0x76084du; recomp_jump(c, 0x760853u); return;
}
__attribute__((noinline)) void fn_00760853(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 00760853 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 00760856 MOV ECX,EBP */
    {   /* 00760858 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x76085bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x760858u; recomp_jump(c, 0x76085bu); return;
}
__attribute__((noinline)) void fn_0076085b(X86 *RECOMP_CTX c) {
    {   /* 0076085b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76085du; recomp_jump(c, 0x760bbbu); return; }  /* 0076085d JE 0x760bbb */
    c->eip = 0x76085du; recomp_jump(c, 0x760863u); return;
}
__attribute__((noinline)) void fn_00760863(X86 *RECOMP_CTX c) {
    {   /* 00760863 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x74u));  /* 00760864 MOV EBX,dword ptr [ESP + 0x74] */
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 00760868 MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 0076086b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x76086du; recomp_jump(c, 0x76087au); return; }  /* 0076086d JNE 0x76087a */
    c->eip = 0x76086du; recomp_jump(c, 0x76086fu); return;
}
__attribute__((noinline)) void fn_0076086f(X86 *RECOMP_CTX c) {
    {   /* 0076086f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760870 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00760871 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760873 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00760874 ADD ESP,0x64 */
        uint32_t a_ = c->r[4], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00760877 RET 0x10 */
}
__attribute__((noinline)) void fn_0076087a(X86 *RECOMP_CTX c) {
    {   /* 0076087a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 0076087b MOVZX ESI,word ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[6]));  /* 0076087f MOV dword ptr [ESP + 0x78],ESI */
    {   /* 00760883 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x760888u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x760883u; recomp_jump(c, 0x760888u); return;
}
__attribute__((noinline)) void fn_00760888(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 00760888 MOV dword ptr [ESP + 0x7c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 0076088c FILD dword ptr [ESP + 0x7c] */
    {   /* 00760890 FIMUL dword ptr [ESP + 0x78] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x78u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00760894 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0076089a CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x76089fu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x76089au; recomp_jump(c, 0x76089fu); return;
}
__attribute__((noinline)) void fn_0076089f(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0xffffffffu);  /* 0076089f LEA ECX,dword ptr [ESI + -0x1] */
    {   /* 007608a2 CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7608a4u; recomp_jump(c, 0x7608a8u); return; }  /* 007608a4 JL 0x7608a8 */
    c->eip = 0x7608a4u; recomp_jump(c, 0x7608a6u); return;
}
__attribute__((noinline)) void fn_007608a6(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 007608a6 MOV EAX,ECX */
    c->eip = 0x7608a6u; recomp_jump(c, 0x7608a8u); return;
}
__attribute__((noinline)) void fn_007608a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 007608a8 MOV ECX,dword ptr [EBX + 0x8] */
    c->r[0] = imul2_32_f(c, c->r[0], 0x2cu);  /* 007608ab IMUL EAX,EAX,0x2c */
    {   /* 007608ae ADD EAX,dword ptr [ECX + 0xc] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[1] + 0xcu));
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
    c->r[6] = c->r[0];  /* 007608b1 MOV ESI,EAX */
    {   /* 007608b3 CMP word ptr [ESI + 0x1e],0x0 */
        uint32_t ad_ = (c->r[6] + 0x1eu);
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
    if (!c->eflags_zf) { c->eip = 0x7608b8u; recomp_jump(c, 0x7608ddu); return; }  /* 007608b8 JNE 0x7608dd */
    c->eip = 0x7608b8u; recomp_jump(c, 0x7608bau); return;
}
__attribute__((noinline)) void fn_007608ba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x84u));  /* 007608ba MOV EDX,dword ptr [ESP + 0x84] */
    c->r[0] = rd32((c->r[4] + 0x80u));  /* 007608c1 MOV EAX,dword ptr [ESP + 0x80] */
    {   /* 007608c8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007608c9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007608ca PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007608cb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007608cc MOV ECX,EDI */
    {   /* 007608ce CALL 0x7606f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7608d3u);
        recomp_call(c, 0x7606f0u);
    }
    c->eip = 0x7608ceu; recomp_jump(c, 0x7608d3u); return;
}
__attribute__((noinline)) void fn_007608d3(X86 *RECOMP_CTX c) {
    {   /* 007608d3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007608d4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007608d5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007608d6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007608d7 ADD ESP,0x64 */
        uint32_t a_ = c->r[4], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 007608da RET 0x10 */
}
__attribute__((noinline)) void fn_007608dd(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0x1eu)));  /* 007608dd MOVZX EBX,word ptr [ESI + 0x1e] */
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[3]));  /* 007608e1 MOV dword ptr [ESP + 0x78],EBX */
    {   /* 007608e5 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x7608eau);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x7608e5u; recomp_jump(c, 0x7608eau); return;
}
__attribute__((noinline)) void fn_007608ea(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x7cu), (uint32_t)(c->r[0]));  /* 007608ea MOV dword ptr [ESP + 0x7c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x7cu)));  /* 007608ee FILD dword ptr [ESP + 0x7c] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x78u)));  /* 007608f2 FILD dword ptr [ESP + 0x78] */
    {   /* 007608f6 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 007608f8 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007608fe CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x760903u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x7608feu; recomp_jump(c, 0x760903u); return;
}
__attribute__((noinline)) void fn_00760903(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0xffffffffu);  /* 00760903 LEA ECX,dword ptr [EBX + -0x1] */
    {   /* 00760906 CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x760908u; recomp_jump(c, 0x76090cu); return; }  /* 00760908 JL 0x76090c */
    c->eip = 0x760908u; recomp_jump(c, 0x76090au); return;
}
__attribute__((noinline)) void fn_0076090a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0076090a MOV EAX,ECX */
    c->eip = 0x76090au; recomp_jump(c, 0x76090cu); return;
}
__attribute__((noinline)) void fn_0076090c(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[5] + 0x20cu));  /* 0076090c MOV EBX,dword ptr [EBP + 0x20c] */
    {   /* 00760912 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x760914u; recomp_jump(c, 0x760922u); return; }  /* 00760914 JNE 0x760922 */
    c->eip = 0x760914u; recomp_jump(c, 0x760916u); return;
}
__attribute__((noinline)) void fn_00760916(X86 *RECOMP_CTX c) {
    {   /* 00760916 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00760917 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760918 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00760919 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0076091b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0076091c ADD ESP,0x64 */
        uint32_t a_ = c->r[4], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0076091f RET 0x10 */
}
__attribute__((noinline)) void fn_00760922(X86 *RECOMP_CTX c) {
    {   /* 00760922 CMP word ptr [ESI + 0x22],0x0 */
        uint32_t ad_ = (c->r[6] + 0x22u);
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
    if (c->eflags_zf) { c->eip = 0x760927u; recomp_jump(c, 0x760944u); return; }  /* 00760927 JE 0x760944 */
    c->eip = 0x760927u; recomp_jump(c, 0x760929u); return;
}
__attribute__((noinline)) void fn_00760929(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 00760929 MOV ECX,dword ptr [ESI + 0x14] */
    c->r[2] = (uint32_t)(rd16((c->r[1] + c->r[0] * 2u)));  /* 0076092c MOVZX EDX,word ptr [ECX + EAX*0x2] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 00760930 MOV dword ptr [ESP + 0x10],EDX */
    c->r[2] = (uint32_t)(rd16((c->r[1] + c->r[0] * 2u + 0x2u)));  /* 00760934 MOVZX EDX,word ptr [ECX + EAX*0x2 + 0x2] */
    c->r[0] = (uint32_t)(rd16((c->r[1] + c->r[0] * 2u + 0x4u)));  /* 00760939 MOVZX EAX,word ptr [ECX + EAX*0x2 + 0x4] */
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0076093e MOV ECX,dword ptr [ESP + 0x10] */
    c->eip = 0x760942u; recomp_jump(c, 0x760958u); return;  /* 00760942 JMP 0x760958 */
}
__attribute__((noinline)) void fn_00760944(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 00760944 MOV EDX,dword ptr [ESI + 0x14] */
    c->r[1] = (c->r[0] + c->r[0] * 2u);  /* 00760947 LEA ECX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = (c->r[2] + c->r[1] * 2u);  /* 0076094a LEA EAX,dword ptr [EDX + ECX*0x2] */
    c->r[1] = (uint32_t)(rd16(c->r[0]));  /* 0076094d MOVZX ECX,word ptr [EAX] */
    c->r[2] = (uint32_t)(rd16((c->r[0] + 0x2u)));  /* 00760950 MOVZX EDX,word ptr [EAX + 0x2] */
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0x4u)));  /* 00760954 MOVZX EAX,word ptr [EAX + 0x4] */
    c->eip = 0x760954u; recomp_jump(c, 0x760958u); return;
}
__attribute__((noinline)) void fn_00760958(X86 *RECOMP_CTX c) {
    {   /* 00760958 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760959 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076095a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076095b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x6cu);  /* 0076095c LEA ECX,dword ptr [ESP + 0x6c] */
    wr32((c->r[4] + 0x8cu), (uint32_t)(c->r[2]));  /* 00760960 MOV dword ptr [ESP + 0x8c],EDX */
    {   /* 00760967 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 00760968 LEA EDX,dword ptr [ESP + 0x28] */
    {   /* 0076096c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0076096d MOV ECX,EDI */
    wr32((c->r[4] + 0x90u), (uint32_t)(c->r[0]));  /* 0076096f MOV dword ptr [ESP + 0x90],EAX */
    {   /* 00760976 CALL 0x75f930 */
        c->r[4] -= 4; wr32(c->r[4], 0x76097bu);
        recomp_call(c, 0x75f930u);
    }
    c->eip = 0x760976u; recomp_jump(c, 0x76097bu); return;
}
__attribute__((noinline)) void fn_0076097b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x7cu));  /* 0076097b MOV EAX,dword ptr [ESP + 0x7c] */
    {   /* 0076097f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760980 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760981 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760982 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x60u);  /* 00760983 LEA ECX,dword ptr [ESP + 0x60] */
    {   /* 00760987 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x34u);  /* 00760988 LEA EDX,dword ptr [ESP + 0x34] */
    {   /* 0076098c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0076098d MOV ECX,EDI */
    {   /* 0076098f CALL 0x75f930 */
        c->r[4] -= 4; wr32(c->r[4], 0x760994u);
        recomp_call(c, 0x75f930u);
    }
    c->eip = 0x76098fu; recomp_jump(c, 0x760994u); return;
}
__attribute__((noinline)) void fn_00760994(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x78u));  /* 00760994 MOV EAX,dword ptr [ESP + 0x78] */
    {   /* 00760998 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760999 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076099a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076099b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x78u);  /* 0076099c LEA ECX,dword ptr [ESP + 0x78] */
    {   /* 007609a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x40u);  /* 007609a1 LEA EDX,dword ptr [ESP + 0x40] */
    {   /* 007609a5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007609a6 MOV ECX,EDI */
    {   /* 007609a8 CALL 0x75f930 */
        c->r[4] -= 4; wr32(c->r[4], 0x7609adu);
        recomp_call(c, 0x75f930u);
    }
    c->eip = 0x7609a8u; recomp_jump(c, 0x7609adu); return;
}
__attribute__((noinline)) void fn_007609ad(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007609b5 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 007609ba FLD float ptr [ESP + 0x28] */
    c->r[0] = (c->r[4] + 0x48u);  /* 007609be LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 007609c2 FADD float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007609c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 007609c7 FLD float ptr [ESP + 0x30] */
    c->r[1] = (c->r[4] + 0x40u);  /* 007609cb LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 007609cf FADD float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007609d3 FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 007609d7 FXCH ST0,ST1 */
    {   /* 007609d9 FADD float ptr [ESP + 0x34] */
        double v_ = (double)rdf32((c->r[4] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007609dd FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 007609e1 FLD float ptr [ESP + 0x38] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 007609e5 FADD ST1 */
    {   /* 007609e7 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 007609eb FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x54u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007609f5 FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007609f9 CALL 0x4b5df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7609feu);
        recomp_call(c, 0x4b5df0u);
    }
    c->eip = 0x7609f9u; recomp_jump(c, 0x7609feu); return;
}
__attribute__((noinline)) void fn_007609fe(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x80u));  /* 007609fe MOV ESI,dword ptr [ESP + 0x80] */
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 00760a05 MOV EDX,dword ptr [ESP + 0x44] */
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 00760a09 MOV EAX,dword ptr [ESP + 0x48] */
    c->r[3] = rd32((c->r[4] + 0x84u));  /* 00760a0d MOV EBX,dword ptr [ESP + 0x84] */
    c->r[1] = c->r[6];  /* 00760a14 MOV ECX,ESI */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 00760a16 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[4] + 0x4cu));  /* 00760a18 MOV EDX,dword ptr [ESP + 0x4c] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00760a1c MOV dword ptr [ECX + 0x4],EAX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 00760a1f MOV dword ptr [ECX + 0x8],EDX */
    c->r[0] = rd32((c->r[7] + 0x70u));  /* 00760a22 MOV EAX,dword ptr [EDI + 0x70] */
    {   /* 00760a25 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x760a27u; recomp_jump(c, 0x760ac5u); return; }  /* 00760a27 JNE 0x760ac5 */
    c->eip = 0x760a27u; recomp_jump(c, 0x760a2du); return;
}
__attribute__((noinline)) void fn_00760a2d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 00760a2d FLD float ptr [ESP + 0x50] */
    {   /* 00760a31 PUSH 0x40400000 */
        uint32_t v_ = 0x40400000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760a36 FADD float ptr [ESP + 0x60] */
        double v_ = (double)rdf32((c->r[4] + 0x60u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[0] = (c->r[4] + 0x6cu);  /* 00760a3a LEA EAX,dword ptr [ESP + 0x6c] */
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 00760a3e FLD float ptr [ESP + 0x58] */
    {   /* 00760a42 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760a43 FADD float ptr [ESP + 0x68] */
        double v_ = (double)rdf32((c->r[4] + 0x68u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[1] = (c->r[4] + 0x64u);  /* 00760a47 LEA ECX,dword ptr [ESP + 0x64] */
    { const uint32_t left_ = rd32((c->r[4] + 0x60u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x6cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00760a53 FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 00760a57 FXCH ST0,ST1 */
    {   /* 00760a59 FADD float ptr [ESP + 0x70] */
        double v_ = (double)rdf32((c->r[4] + 0x70u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00760a5d FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x74u)));  /* 00760a61 FLD float ptr [ESP + 0x74] */
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 00760a65 FADD ST1 */
    {   /* 00760a67 FSTP float ptr [ESP + 0x68] */
        wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 00760a6b FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x78u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x60u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00760a75 FSTP float ptr [ESP + 0x6c] */
        wrf32((c->r[4] + 0x6cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00760a79 CALL 0x4b5df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x760a7eu);
        recomp_call(c, 0x4b5df0u);
    }
    c->eip = 0x760a79u; recomp_jump(c, 0x760a7eu); return;
}
__attribute__((noinline)) void fn_00760a7e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x68u);  /* 00760a7e LEA ECX,dword ptr [ESP + 0x68] */
    {   /* 00760a82 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760a83 CALL 0x4b5ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x760a88u);
        recomp_call(c, 0x4b5ec0u);
    }
    c->eip = 0x760a83u; recomp_jump(c, 0x760a88u); return;
}
__attribute__((noinline)) void fn_00760a88(X86 *RECOMP_CTX c) {
    {   /* 00760a88 ADD ESP,0x4 */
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
    c->r[1] = c->r[3];  /* 00760a8b MOV ECX,EBX */
    {   /* 00760a8d CALL 0x4043b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x760a92u);
        recomp_call(c, 0x4043b0u);
    }
    c->eip = 0x760a8du; recomp_jump(c, 0x760a92u); return;
}
__attribute__((noinline)) void fn_00760a92(X86 *RECOMP_CTX c) {
    {   /* 00760a92 FSTP float ptr [ESP + 0x80] */
        wrf32((c->r[4] + 0x80u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x80u));  /* 00760a99 MOV EAX,dword ptr [ESP + 0x80] */
    c->r[2] = (c->r[4] + 0x68u);  /* 00760aa0 LEA EDX,dword ptr [ESP + 0x68] */
    {   /* 00760aa4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760aa5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x64u);  /* 00760aa6 LEA ECX,dword ptr [ESP + 0x64] */
    {   /* 00760aaa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760aab CALL 0x476350 */
        c->r[4] -= 4; wr32(c->r[4], 0x760ab0u);
        recomp_call(c, 0x476350u);
    }
    c->eip = 0x760aabu; recomp_jump(c, 0x760ab0u); return;
}
__attribute__((noinline)) void fn_00760ab0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00760ab0 MOV ECX,dword ptr [EAX] */
    c->r[2] = c->r[3];  /* 00760ab2 MOV EDX,EBX */
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 00760ab4 MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00760ab6 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 00760ab9 MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00760abc MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00760abf ADD ESP,0xc */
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
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 00760ac2 MOV dword ptr [EDX + 0x8],EAX */
    c->eip = 0x760ac2u; recomp_jump(c, 0x760ac5u); return;
}
__attribute__((noinline)) void fn_00760ac5(X86 *RECOMP_CTX c) {
    {   /* 00760ac5 CMP dword ptr [EDI + 0x74],0x3 */
        uint32_t ad_ = (c->r[7] + 0x74u);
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
    if (!c->eflags_zf) { c->eip = 0x760ac9u; recomp_jump(c, 0x760ba5u); return; }  /* 00760ac9 JNE 0x760ba5 */
    c->eip = 0x760ac9u; recomp_jump(c, 0x760acfu); return;
}
__attribute__((noinline)) void fn_00760acf(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 00760acf FLD float ptr [ESP + 0x20] */
    {   /* 00760ad3 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00760ad7 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 00760adb FLD float ptr [ESP + 0x24] */
    {   /* 00760adf FSUB float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00760ae3 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 00760ae7 FLD float ptr [ESP + 0x28] */
    {   /* 00760aeb FSUB float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00760aef FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 00760af3 FLD float ptr [ESP + 0x2c] */
    {   /* 00760af7 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00760afb FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 00760aff FLD float ptr [ESP + 0x30] */
    {   /* 00760b03 FSUB float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00760b07 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 00760b0b FLD float ptr [ESP + 0x34] */
    {   /* 00760b0f FSUB float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00760b13 FSTP float ptr [ESP + 0x28] */
        wrf32((c->r[4] + 0x28u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00760b17 CALL 0x532370 */
        c->r[4] -= 4; wr32(c->r[4], 0x760b1cu);
        recomp_call(c, 0x532370u);
    }
    c->eip = 0x760b17u; recomp_jump(c, 0x760b1cu); return;
}
__attribute__((noinline)) void fn_00760b1c(X86 *RECOMP_CTX c) {
    {   /* 00760b1c FSTP float ptr [ESP + 0x80] */
        wrf32((c->r[4] + 0x80u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x80u));  /* 00760b23 MOV ECX,dword ptr [ESP + 0x80] */
    {   /* 00760b2a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x3cu);  /* 00760b2b LEA ECX,dword ptr [ESP + 0x3c] */
    {   /* 00760b2f CALL 0x686680 */
        c->r[4] -= 4; wr32(c->r[4], 0x760b34u);
        recomp_call(c, 0x686680u);
    }
    c->eip = 0x760b2fu; recomp_jump(c, 0x760b34u); return;
}
__attribute__((noinline)) void fn_00760b34(X86 *RECOMP_CTX c) {
    {   /* 00760b34 CALL 0x532370 */
        c->r[4] -= 4; wr32(c->r[4], 0x760b39u);
        recomp_call(c, 0x532370u);
    }
    c->eip = 0x760b34u; recomp_jump(c, 0x760b39u); return;
}
__attribute__((noinline)) void fn_00760b39(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00760b39 FLD float ptr [0x9eb4e0] */
    {   /* 00760b3f FSUB float ptr [ESP + 0x80] */
        double v_ = (double)rdf32((c->r[4] + 0x80u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00760b46 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 00760b47 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 00760b4b FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 00760b4d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00760b50 CALL 0x686680 */
        c->r[4] -= 4; wr32(c->r[4], 0x760b55u);
        recomp_call(c, 0x686680u);
    }
    c->eip = 0x760b50u; recomp_jump(c, 0x760b55u); return;
}
__attribute__((noinline)) void fn_00760b55(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 00760b55 FLD float ptr [ESP + 0x38] */
    c->r[2] = c->r[6];  /* 00760b59 MOV EDX,ESI */
    {   /* 00760b5b FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x40u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x1cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00760b6f FSTP float ptr [ESP + 0x70] */
        wrf32((c->r[4] + 0x70u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 00760b73 FXCH ST0,ST1 */
    {   /* 00760b75 FADD float ptr [ESP + 0x20] */
        double v_ = (double)rdf32((c->r[4] + 0x20u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00760b79 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 00760b7d MOV EAX,dword ptr [ESP + 0x38] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 00760b81 MOV dword ptr [EDX],EAX */
    {   /* 00760b83 FADD float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00760b87 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x3cu));  /* 00760b8b MOV ECX,dword ptr [ESP + 0x3c] */
    fpush(c, (double)rdf32((c->r[4] + 0x70u)));  /* 00760b8f FLD float ptr [ESP + 0x70] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 00760b93 MOV dword ptr [EDX + 0x4],ECX */
    {   /* 00760b96 FADD float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00760b9a FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 00760b9e MOV EAX,dword ptr [ESP + 0x40] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 00760ba2 MOV dword ptr [EDX + 0x8],EAX */
    c->eip = 0x760ba2u; recomp_jump(c, 0x760ba5u); return;
}
__attribute__((noinline)) void fn_00760ba5(X86 *RECOMP_CTX c) {
    {   /* 00760ba5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760ba6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760ba7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00760ba8 MOV ECX,EDI */
    {   /* 00760baa CALL 0x75f670 */
        c->r[4] -= 4; wr32(c->r[4], 0x760bafu);
        recomp_call(c, 0x75f670u);
    }
    c->eip = 0x760baau; recomp_jump(c, 0x760bafu); return;
}
__attribute__((noinline)) void fn_00760baf(X86 *RECOMP_CTX c) {
    {   /* 00760baf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00760bb0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760bb1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00760bb2 MOV AL,0x1 */
    {   /* 00760bb4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00760bb5 ADD ESP,0x64 */
        uint32_t a_ = c->r[4], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00760bb8 RET 0x10 */
}
__attribute__((noinline)) void fn_00760bbb(X86 *RECOMP_CTX c) {
    {   /* 00760bbb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00760bbc XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760bbe POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00760bbf ADD ESP,0x64 */
        uint32_t a_ = c->r[4], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00760bc2 RET 0x10 */
}
__attribute__((noinline)) void fn_00760bd0(X86 *RECOMP_CTX c) {
    {   /* 00760bd0 SUB ESP,0x4c */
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
    {   /* 00760bd3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x58u));  /* 00760bd4 MOV EBX,dword ptr [ESP + 0x58] */
    {   /* 00760bd8 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760bda PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 00760bdb MOV EBP,ECX */
    if (c->eflags_zf) { c->eip = 0x760bddu; recomp_jump(c, 0x760ea0u); return; }  /* 00760bdd JE 0x760ea0 */
    c->eip = 0x760bddu; recomp_jump(c, 0x760be3u); return;
}
__attribute__((noinline)) void fn_00760be3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 00760be3 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 00760be5 MOV ECX,EBX */
    {   /* 00760be7 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x760beau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x760be7u; recomp_jump(c, 0x760beau); return;
}
__attribute__((noinline)) void fn_00760bea(X86 *RECOMP_CTX c) {
    {   /* 00760bea TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x760becu; recomp_jump(c, 0x760ea0u); return; }  /* 00760bec JE 0x760ea0 */
    c->eip = 0x760becu; recomp_jump(c, 0x760bf2u); return;
}
__attribute__((noinline)) void fn_00760bf2(X86 *RECOMP_CTX c) {
    {   /* 00760bf2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x5cu));  /* 00760bf3 MOV EDI,dword ptr [ESP + 0x5c] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 00760bf7 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 00760bfa TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x760bfcu; recomp_jump(c, 0x760c09u); return; }  /* 00760bfc JNE 0x760c09 */
    c->eip = 0x760bfcu; recomp_jump(c, 0x760bfeu); return;
}
__attribute__((noinline)) void fn_00760bfe(X86 *RECOMP_CTX c) {
    {   /* 00760bfe POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00760bff POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00760c00 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760c02 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760c03 ADD ESP,0x4c */
        uint32_t a_ = c->r[4], b_ = 0x4cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00760c06 RET 0x10 */
}
__attribute__((noinline)) void fn_00760c09(X86 *RECOMP_CTX c) {
    {   /* 00760c09 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (uint32_t)(rd16((c->r[0] + 0x8u)));  /* 00760c0a MOVZX ESI,word ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 00760c0e MOV dword ptr [ESP + 0x10],ESI */
    {   /* 00760c12 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x760c17u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x760c12u; recomp_jump(c, 0x760c17u); return;
}
__attribute__((noinline)) void fn_00760c17(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[0]));  /* 00760c17 MOV dword ptr [ESP + 0x60],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x60u)));  /* 00760c1b FILD dword ptr [ESP + 0x60] */
    {   /* 00760c1f FIMUL dword ptr [ESP + 0x10] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00760c23 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00760c29 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x760c2eu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x760c29u; recomp_jump(c, 0x760c2eu); return;
}
__attribute__((noinline)) void fn_00760c2e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0xffffffffu);  /* 00760c2e LEA ECX,dword ptr [ESI + -0x1] */
    {   /* 00760c31 CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x760c33u; recomp_jump(c, 0x760c37u); return; }  /* 00760c33 JL 0x760c37 */
    c->eip = 0x760c33u; recomp_jump(c, 0x760c35u); return;
}
__attribute__((noinline)) void fn_00760c35(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 00760c35 MOV EAX,ECX */
    c->eip = 0x760c35u; recomp_jump(c, 0x760c37u); return;
}
__attribute__((noinline)) void fn_00760c37(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 00760c37 MOV ECX,dword ptr [EDI + 0x8] */
    c->r[0] = imul2_32_f(c, c->r[0], 0x2cu);  /* 00760c3a IMUL EAX,EAX,0x2c */
    {   /* 00760c3d ADD EAX,dword ptr [ECX + 0xc] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[1] + 0xcu));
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
    c->r[6] = c->r[0];  /* 00760c40 MOV ESI,EAX */
    {   /* 00760c42 CMP word ptr [ESI + 0x1e],0x0 */
        uint32_t ad_ = (c->r[6] + 0x1eu);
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
    if (!c->eflags_zf) { c->eip = 0x760c47u; recomp_jump(c, 0x760c66u); return; }  /* 00760c47 JNE 0x760c66 */
    c->eip = 0x760c47u; recomp_jump(c, 0x760c49u); return;
}
__attribute__((noinline)) void fn_00760c49(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x6cu));  /* 00760c49 MOV EDX,dword ptr [ESP + 0x6c] */
    c->r[0] = rd32((c->r[4] + 0x68u));  /* 00760c4d MOV EAX,dword ptr [ESP + 0x68] */
    {   /* 00760c51 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760c52 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760c53 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760c54 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00760c55 MOV ECX,EBP */
    {   /* 00760c57 CALL 0x7606f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x760c5cu);
        recomp_call(c, 0x7606f0u);
    }
    c->eip = 0x760c57u; recomp_jump(c, 0x760c5cu); return;
}
__attribute__((noinline)) void fn_00760c5c(X86 *RECOMP_CTX c) {
    {   /* 00760c5c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00760c5d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00760c5e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00760c5f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760c60 ADD ESP,0x4c */
        uint32_t a_ = c->r[4], b_ = 0x4cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00760c63 RET 0x10 */
}
__attribute__((noinline)) void fn_00760c66(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0x1eu)));  /* 00760c66 MOVZX EDI,word ptr [ESI + 0x1e] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 00760c6a MOV dword ptr [ESP + 0x10],EDI */
    {   /* 00760c6e CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x760c73u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x760c6eu; recomp_jump(c, 0x760c73u); return;
}
__attribute__((noinline)) void fn_00760c73(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[0]));  /* 00760c73 MOV dword ptr [ESP + 0x60],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x60u)));  /* 00760c77 FILD dword ptr [ESP + 0x60] */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 00760c7b FILD dword ptr [ESP + 0x10] */
    {   /* 00760c7f FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 00760c81 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00760c87 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x760c8cu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x760c87u; recomp_jump(c, 0x760c8cu); return;
}
__attribute__((noinline)) void fn_00760c8c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0xffffffffu);  /* 00760c8c LEA ECX,dword ptr [EDI + -0x1] */
    {   /* 00760c8f CMP EAX,ECX */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x760c91u; recomp_jump(c, 0x760c95u); return; }  /* 00760c91 JL 0x760c95 */
    c->eip = 0x760c91u; recomp_jump(c, 0x760c93u); return;
}
__attribute__((noinline)) void fn_00760c93(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 00760c93 MOV EAX,ECX */
    c->eip = 0x760c93u; recomp_jump(c, 0x760c95u); return;
}
__attribute__((noinline)) void fn_00760c95(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x20cu));  /* 00760c95 MOV ECX,dword ptr [EBX + 0x20c] */
    {   /* 00760c9b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 00760c9d MOV dword ptr [ESP + 0x10],ECX */
    if (!c->eflags_zf) { c->eip = 0x760ca1u; recomp_jump(c, 0x760cafu); return; }  /* 00760ca1 JNE 0x760caf */
    c->eip = 0x760ca1u; recomp_jump(c, 0x760ca3u); return;
}
__attribute__((noinline)) void fn_00760ca3(X86 *RECOMP_CTX c) {
    {   /* 00760ca3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00760ca4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00760ca5 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00760ca6 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760ca8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760ca9 ADD ESP,0x4c */
        uint32_t a_ = c->r[4], b_ = 0x4cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00760cac RET 0x10 */
}
__attribute__((noinline)) void fn_00760caf(X86 *RECOMP_CTX c) {
    {   /* 00760caf CMP word ptr [ESI + 0x22],0x0 */
        uint32_t ad_ = (c->r[6] + 0x22u);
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
    if (c->eflags_zf) { c->eip = 0x760cb4u; recomp_jump(c, 0x760cc9u); return; }  /* 00760cb4 JE 0x760cc9 */
    c->eip = 0x760cb4u; recomp_jump(c, 0x760cb6u); return;
}
__attribute__((noinline)) void fn_00760cb6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 00760cb6 MOV ECX,dword ptr [ESI + 0x14] */
    c->r[3] = (uint32_t)(rd16((c->r[1] + c->r[0] * 2u)));  /* 00760cb9 MOVZX EBX,word ptr [ECX + EAX*0x2] */
    c->r[7] = (uint32_t)(rd16((c->r[1] + c->r[0] * 2u + 0x2u)));  /* 00760cbd MOVZX EDI,word ptr [ECX + EAX*0x2 + 0x2] */
    c->r[1] = (uint32_t)(rd16((c->r[1] + c->r[0] * 2u + 0x4u)));  /* 00760cc2 MOVZX ECX,word ptr [ECX + EAX*0x2 + 0x4] */
    c->eip = 0x760cc7u; recomp_jump(c, 0x760ce0u); return;  /* 00760cc7 JMP 0x760ce0 */
}
__attribute__((noinline)) void fn_00760cc9(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[0] + c->r[0] * 2u);  /* 00760cc9 LEA EDX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 00760ccc MOV EAX,dword ptr [ESI + 0x14] */
    c->r[3] = (uint32_t)(rd16((c->r[0] + c->r[2] * 2u)));  /* 00760ccf MOVZX EBX,word ptr [EAX + EDX*0x2] */
    c->r[7] = (uint32_t)(rd16((c->r[0] + c->r[2] * 2u + 0x2u)));  /* 00760cd3 MOVZX EDI,word ptr [EAX + EDX*0x2 + 0x2] */
    c->r[1] = (uint32_t)(rd16((c->r[0] + c->r[2] * 2u + 0x4u)));  /* 00760cd8 MOVZX ECX,word ptr [EAX + EDX*0x2 + 0x4] */
    c->r[0] = (c->r[0] + c->r[2] * 2u);  /* 00760cdd LEA EAX,dword ptr [EAX + EDX*0x2] */
    c->eip = 0x760cddu; recomp_jump(c, 0x760ce0u); return;
}
__attribute__((noinline)) void fn_00760ce0(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[1]));  /* 00760ce0 MOV dword ptr [ESP + 0x60],ECX */
    {   /* 00760ce4 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x760ce9u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x760ce4u; recomp_jump(c, 0x760ce9u); return;
}
__attribute__((noinline)) void fn_00760ce9(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 00760ce9 CDQ */
    c->r[1] = 0x3u;  /* 00760cea MOV ECX,0x3 */
    {   /* 00760cef IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x760cefu);
        if (reob_fault) return;
    }
    {   /* 00760cf1 DEC EDX */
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
    if (c->eflags_zf) { c->eip = 0x760cf2u; recomp_jump(c, 0x760cf9u); return; }  /* 00760cf2 JE 0x760cf9 */
    c->eip = 0x760cf2u; recomp_jump(c, 0x760cf4u); return;
}
__attribute__((noinline)) void fn_00760cf4(X86 *RECOMP_CTX c) {
    {   /* 00760cf4 DEC EDX */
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
    if (!c->eflags_zf) { c->eip = 0x760cf5u; recomp_jump(c, 0x760cffu); return; }  /* 00760cf5 JNE 0x760cff */
    c->eip = 0x760cf5u; recomp_jump(c, 0x760cf7u); return;
}
__attribute__((noinline)) void fn_00760cf7(X86 *RECOMP_CTX c) {
    c->eip = 0x760cf7u; recomp_jump(c, 0x760cfbu); return;  /* 00760cf7 JMP 0x760cfb */
}
__attribute__((noinline)) void fn_00760cf9(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[7];  /* 00760cf9 MOV EBX,EDI */
    c->eip = 0x760cf9u; recomp_jump(c, 0x760cfbu); return;
}
__attribute__((noinline)) void fn_00760cfb(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x60u));  /* 00760cfb MOV EDI,dword ptr [ESP + 0x60] */
    c->eip = 0x760cfbu; recomp_jump(c, 0x760cffu); return;
}
__attribute__((noinline)) void fn_00760cff(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00760cff MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 00760d03 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x68u));  /* 00760d04 MOV EBX,dword ptr [ESP + 0x68] */
    {   /* 00760d08 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760d09 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760d0a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x60u);  /* 00760d0b LEA EAX,dword ptr [ESP + 0x60] */
    {   /* 00760d0f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 00760d10 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 00760d14 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00760d15 MOV ECX,EBP */
    {   /* 00760d17 CALL 0x75f930 */
        c->r[4] -= 4; wr32(c->r[4], 0x760d1cu);
        recomp_call(c, 0x75f930u);
    }
    c->eip = 0x760d17u; recomp_jump(c, 0x760d1cu); return;
}
__attribute__((noinline)) void fn_00760d1c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 00760d1c MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 00760d20 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760d21 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760d22 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760d23 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x54u);  /* 00760d24 LEA EAX,dword ptr [ESP + 0x54] */
    {   /* 00760d28 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 00760d29 LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 00760d2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00760d2e MOV ECX,EBP */
    {   /* 00760d30 CALL 0x75f930 */
        c->r[4] -= 4; wr32(c->r[4], 0x760d35u);
        recomp_call(c, 0x75f930u);
    }
    c->eip = 0x760d30u; recomp_jump(c, 0x760d35u); return;
}
__attribute__((noinline)) void fn_00760d35(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00760d3d PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x3cu);  /* 00760d42 LEA EDX,dword ptr [ESP + 0x3c] */
    {   /* 00760d46 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760d47 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 00760d4b LEA ECX,dword ptr [ESP + 0x34] */
    { const uint32_t left_ = rd32((c->r[4] + 0x2cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x20u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00760d57 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00760d63 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00760d67 CALL 0x4b5df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x760d6cu);
        recomp_call(c, 0x4b5df0u);
    }
    c->eip = 0x760d67u; recomp_jump(c, 0x760d6cu); return;
}
__attribute__((noinline)) void fn_00760d6c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x68u));  /* 00760d6c MOV ESI,dword ptr [ESP + 0x68] */
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 00760d70 MOV ECX,dword ptr [ESP + 0x38] */
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 00760d74 MOV EDX,dword ptr [ESP + 0x3c] */
    c->r[7] = rd32((c->r[4] + 0x6cu));  /* 00760d78 MOV EDI,dword ptr [ESP + 0x6c] */
    c->r[0] = c->r[6];  /* 00760d7c MOV EAX,ESI */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00760d7e MOV dword ptr [EAX],ECX */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 00760d80 MOV ECX,dword ptr [ESP + 0x40] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 00760d84 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 00760d87 MOV dword ptr [EAX + 0x8],ECX */
    c->r[0] = rd32((c->r[5] + 0x70u));  /* 00760d8a MOV EAX,dword ptr [EBP + 0x70] */
    {   /* 00760d8d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x760d8fu; recomp_jump(c, 0x760e09u); return; }  /* 00760d8f JNE 0x760e09 */
    c->eip = 0x760d8fu; recomp_jump(c, 0x760d91u); return;
}
__attribute__((noinline)) void fn_00760d91(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 00760d91 FLD float ptr [ESP + 0x44] */
    {   /* 00760d95 PUSH 0x40000000 */
        uint32_t v_ = 0x40000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760d9a FADD float ptr [ESP + 0x54] */
        double v_ = (double)rdf32((c->r[4] + 0x54u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[2] = (c->r[4] + 0x54u);  /* 00760d9e LEA EDX,dword ptr [ESP + 0x54] */
    {   /* 00760da2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x40u);  /* 00760da3 LEA ECX,dword ptr [ESP + 0x40] */
    {   /* 00760da7 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x50u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x5cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00760db3 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x54u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x60u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00760dbf FSTP float ptr [ESP + 0x48] */
        wrf32((c->r[4] + 0x48u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00760dc3 CALL 0x4b5df0 */
        c->r[4] -= 4; wr32(c->r[4], 0x760dc8u);
        recomp_call(c, 0x4b5df0u);
    }
    c->eip = 0x760dc3u; recomp_jump(c, 0x760dc8u); return;
}
__attribute__((noinline)) void fn_00760dc8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x50u);  /* 00760dc8 LEA EAX,dword ptr [ESP + 0x50] */
    {   /* 00760dcc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760dcd CALL 0x4b5ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x760dd2u);
        recomp_call(c, 0x4b5ec0u);
    }
    c->eip = 0x760dcdu; recomp_jump(c, 0x760dd2u); return;
}
__attribute__((noinline)) void fn_00760dd2(X86 *RECOMP_CTX c) {
    {   /* 00760dd2 ADD ESP,0x4 */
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
    c->r[1] = c->r[7];  /* 00760dd5 MOV ECX,EDI */
    {   /* 00760dd7 CALL 0x4043b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x760ddcu);
        recomp_call(c, 0x4043b0u);
    }
    c->eip = 0x760dd7u; recomp_jump(c, 0x760ddcu); return;
}
__attribute__((noinline)) void fn_00760ddc(X86 *RECOMP_CTX c) {
    {   /* 00760ddc FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 00760de0 MOV EDX,dword ptr [ESP + 0x64] */
    c->r[1] = (c->r[4] + 0x50u);  /* 00760de4 LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 00760de8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760de9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x4cu);  /* 00760dea LEA EAX,dword ptr [ESP + 0x4c] */
    {   /* 00760dee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760def CALL 0x476350 */
        c->r[4] -= 4; wr32(c->r[4], 0x760df4u);
        recomp_call(c, 0x476350u);
    }
    c->eip = 0x760defu; recomp_jump(c, 0x760df4u); return;
}
__attribute__((noinline)) void fn_00760df4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00760df4 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[7];  /* 00760df6 MOV ECX,EDI */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 00760df8 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00760dfa MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 00760dfd MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00760e00 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 00760e03 ADD ESP,0xc */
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
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 00760e06 MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x760e06u; recomp_jump(c, 0x760e09u); return;
}
__attribute__((noinline)) void fn_00760e09(X86 *RECOMP_CTX c) {
    {   /* 00760e09 CMP dword ptr [EBP + 0x74],0x4 */
        uint32_t ad_ = (c->r[5] + 0x74u);
        uint32_t a_ = rd32(ad_), b_ = 0x4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x760e0du; recomp_jump(c, 0x760e8au); return; }  /* 00760e0d JNE 0x760e8a */
    c->eip = 0x760e0du; recomp_jump(c, 0x760e0fu); return;
}
__attribute__((noinline)) void fn_00760e0f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 00760e0f FLD float ptr [ESP + 0x20] */
    {   /* 00760e13 FSUB float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00760e17 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 00760e1b FLD float ptr [ESP + 0x24] */
    {   /* 00760e1f FSUB float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00760e23 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 00760e27 FLD float ptr [ESP + 0x28] */
    {   /* 00760e2b FSUB float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00760e2f FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00760e33 CALL 0x532370 */
        c->r[4] -= 4; wr32(c->r[4], 0x760e38u);
        recomp_call(c, 0x532370u);
    }
    c->eip = 0x760e33u; recomp_jump(c, 0x760e38u); return;
}
__attribute__((noinline)) void fn_00760e38(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 00760e38 FLD float ptr [ESP + 0x2c] */
    c->r[1] = c->r[6];  /* 00760e3c MOV ECX,ESI */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 00760e3e FMUL ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 00760e40 FLD float ptr [ESP + 0x30] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 00760e44 FMUL ST2 */
    {   /* 00760e46 FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 00760e4a FLD float ptr [ESP + 0x34] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 00760e4e FMUL ST2 */
    {   /* 00760e50 FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00760e54 FADD float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00760e58 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 00760e5c MOV EDX,dword ptr [ESP + 0x2c] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 00760e60 MOV dword ptr [ECX],EDX */
    fdrop(c);  /* 00760e62 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x54u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00760e6c FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 00760e70 MOV EAX,dword ptr [ESP + 0x30] */
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 00760e74 FLD float ptr [ESP + 0x58] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 00760e78 MOV dword ptr [ECX + 0x4],EAX */
    {   /* 00760e7b FADD float ptr [ESP + 0x1c] */
        double v_ = (double)rdf32((c->r[4] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00760e7f FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 00760e83 MOV EDX,dword ptr [ESP + 0x34] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 00760e87 MOV dword ptr [ECX + 0x8],EDX */
    c->eip = 0x760e87u; recomp_jump(c, 0x760e8au); return;
}
__attribute__((noinline)) void fn_00760e8a(X86 *RECOMP_CTX c) {
    {   /* 00760e8a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760e8b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760e8c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00760e8d MOV ECX,EBP */
    {   /* 00760e8f CALL 0x75f670 */
        c->r[4] -= 4; wr32(c->r[4], 0x760e94u);
        recomp_call(c, 0x75f670u);
    }
    c->eip = 0x760e8fu; recomp_jump(c, 0x760e94u); return;
}
__attribute__((noinline)) void fn_00760e94(X86 *RECOMP_CTX c) {
    {   /* 00760e94 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00760e95 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00760e96 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00760e97 MOV AL,0x1 */
    {   /* 00760e99 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760e9a ADD ESP,0x4c */
        uint32_t a_ = c->r[4], b_ = 0x4cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00760e9d RET 0x10 */
}
__attribute__((noinline)) void fn_00760ea0(X86 *RECOMP_CTX c) {
    {   /* 00760ea0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00760ea1 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760ea3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00760ea4 ADD ESP,0x4c */
        uint32_t a_ = c->r[4], b_ = 0x4cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 00760ea7 RET 0x10 */
}
__attribute__((noinline)) void fn_00760eb0(X86 *RECOMP_CTX c) {
    {   /* 00760eb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00760eb1 MOV ESI,ECX */
    c->r[1] = (c->r[6] + 0x8u);  /* 00760eb3 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 00760eb6 CALL 0x6d1500 */
        c->r[4] -= 4; wr32(c->r[4], 0x760ebbu);
        recomp_call(c, 0x6d1500u);
    }
    c->eip = 0x760eb6u; recomp_jump(c, 0x760ebbu); return;
}
__attribute__((noinline)) void fn_00760ebb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00760ebb MOV ECX,ESI */
    {   /* 00760ebd CALL 0x54f970 */
        c->r[4] -= 4; wr32(c->r[4], 0x760ec2u);
        recomp_call(c, 0x54f970u);
    }
    c->eip = 0x760ebdu; recomp_jump(c, 0x760ec2u); return;
}
__attribute__((noinline)) void fn_00760ec2(X86 *RECOMP_CTX c) {
    {   /* 00760ec2 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x760ec7u; recomp_jump(c, 0x760ed2u); return; }  /* 00760ec7 JE 0x760ed2 */
    c->eip = 0x760ec7u; recomp_jump(c, 0x760ec9u); return;
}
__attribute__((noinline)) void fn_00760ec9(X86 *RECOMP_CTX c) {
    {   /* 00760ec9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760eca CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x760ecfu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x760ecau; recomp_jump(c, 0x760ecfu); return;
}
__attribute__((noinline)) void fn_00760ecf(X86 *RECOMP_CTX c) {
    {   /* 00760ecf ADD ESP,0x4 */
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
    c->eip = 0x760ecfu; recomp_jump(c, 0x760ed2u); return;
}
__attribute__((noinline)) void fn_00760ed2(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 00760ed2 MOV EAX,ESI */
    {   /* 00760ed4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00760ed5 RET 0x4 */
}
__attribute__((noinline)) void fn_00760ee0(X86 *RECOMP_CTX c) {
    {   /* 00760ee0 PUSH 0x84 */
        uint32_t v_ = 0x84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760ee5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x760eeau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x760ee5u; recomp_jump(c, 0x760eeau); return;
}
__attribute__((noinline)) void fn_00760eea(X86 *RECOMP_CTX c) {
    {   /* 00760eea ADD ESP,0x4 */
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
    {   /* 00760eed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x760eefu; recomp_jump(c, 0x760ef8u); return; }  /* 00760eef JE 0x760ef8 */
    c->eip = 0x760eefu; recomp_jump(c, 0x760ef1u); return;
}
__attribute__((noinline)) void fn_00760ef1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00760ef1 MOV ECX,EAX */
    c->eip = 0x760ef3u; recomp_jump(c, 0x7601e0u); return;  /* 00760ef3 JMP 0x7601e0 */
}
__attribute__((noinline)) void fn_00760ef8(X86 *RECOMP_CTX c) {
    {   /* 00760ef8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00760efa RET */
}
__attribute__((noinline)) void fn_00760f00(X86 *RECOMP_CTX c) {
    {   /* 00760f00 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760f01 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760f02 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 00760f03 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 00760f07 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00760f08 MOV ESI,ECX */
    {   /* 00760f0a CALL 0x764610 */
        c->r[4] -= 4; wr32(c->r[4], 0x760f0fu);
        recomp_call(c, 0x764610u);
    }
    c->eip = 0x760f0au; recomp_jump(c, 0x760f0fu); return;
}
__attribute__((noinline)) void fn_00760f0f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00760f0f MOV ECX,EDI */
    {   /* 00760f11 CALL 0x70e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x760f16u);
        recomp_call(c, 0x70e4f0u);
    }
    c->eip = 0x760f11u; recomp_jump(c, 0x760f16u); return;
}
__attribute__((noinline)) void fn_00760f16(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00760f16 MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00760f1c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 00760f1e LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 00760f22 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760f23 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 00760f25 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 00760f29 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760f2a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x4u));  /* 00760f2b MOV dword ptr [ESP + 0x24],0x4 */
    {   /* 00760f33 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x760f36u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x760f33u; recomp_jump(c, 0x760f36u); return;
}
__attribute__((noinline)) void fn_00760f36(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00760f36 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00760f3a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 00760f3c LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 00760f40 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760f41 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x28u);  /* 00760f43 LEA EDX,dword ptr [ESP + 0x28] */
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[0]));  /* 00760f47 MOV dword ptr [ESI + 0x70],EAX */
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00760f4a MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00760f50 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760f51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x4u));  /* 00760f52 MOV dword ptr [ESP + 0x38],0x4 */
    {   /* 00760f5a CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x760f5du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x760f5au; recomp_jump(c, 0x760f5du); return;
}
__attribute__((noinline)) void fn_00760f5d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 00760f5d MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 00760f61 ADD ESP,0x28 */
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
    {   /* 00760f64 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x78u);  /* 00760f65 LEA ECX,dword ptr [ESI + 0x78] */
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[0]));  /* 00760f68 MOV dword ptr [ESI + 0x74],EAX */
    {   /* 00760f6b CALL 0x6ffc70 */
        c->r[4] -= 4; wr32(c->r[4], 0x760f70u);
        recomp_call(c, 0x6ffc70u);
    }
    c->eip = 0x760f6bu; recomp_jump(c, 0x760f70u); return;
}
__attribute__((noinline)) void fn_00760f70(X86 *RECOMP_CTX c) {
    {   /* 00760f70 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00760f71 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00760f72 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00760f73 RET 0x4 */
}
__attribute__((noinline)) void fn_00760f80(X86 *RECOMP_CTX c) {
    {   /* 00760f80 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760f81 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760f82 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760f83 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 00760f84 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 00760f88 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00760f89 MOV ESI,ECX */
    {   /* 00760f8b CALL 0x764760 */
        c->r[4] -= 4; wr32(c->r[4], 0x760f90u);
        recomp_call(c, 0x764760u);
    }
    c->eip = 0x760f8bu; recomp_jump(c, 0x760f90u); return;
}
__attribute__((noinline)) void fn_00760f90(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x5au)));  /* 00760f90 MOVZX EAX,word ptr [ESI + 0x5a] */
    {   /* 00760f94 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 00760f96 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00760f9a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760f9b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 00760f9d LEA EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00760fa1 MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 00760fa5 MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 00760fab PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760fac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 00760fad MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 00760fb5 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x760fb8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x760fb5u; recomp_jump(c, 0x760fb8u); return;
}
__attribute__((noinline)) void fn_00760fb8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00760fb8 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 00760fbc ADD ESP,0x14 */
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
    {   /* 00760fbf XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00760fc1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x760fc3u; recomp_jump(c, 0x760fdcu); return; }  /* 00760fc3 JBE 0x760fdc */
    c->eip = 0x760fc3u; recomp_jump(c, 0x760fc5u); return;
}
__attribute__((noinline)) void fn_00760fc5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 00760fc5 MOV ECX,dword ptr [ESI + 0x54] */
    c->r[2] = rd32((c->r[1] + c->r[3] * 4u));  /* 00760fc8 MOV EDX,dword ptr [ECX + EBX*0x4] */
    c->r[0] = rd32(c->r[7]);  /* 00760fcb MOV EAX,dword ptr [EDI] */
    {   /* 00760fcd PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00760fce MOV ECX,EDI */
    {   /* 00760fd0 CALL dword ptr [EAX + 0x2c] */
        uint32_t t_ = rd32((c->r[0] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x760fd3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x760fd0u; recomp_jump(c, 0x760fd3u); return;
}
__attribute__((noinline)) void fn_00760fd3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 00760fd3 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 00760fd7 INC EBX */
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
    {   /* 00760fd8 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x760fdau; recomp_jump(c, 0x760fc5u); return; }  /* 00760fda JB 0x760fc5 */
    c->eip = 0x760fdau; recomp_jump(c, 0x760fdcu); return;
}
__attribute__((noinline)) void fn_00760fdc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 00760fdc MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 00760fe2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 00760fe4 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00760fe8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760fe9 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x70u);  /* 00760feb LEA EDX,dword ptr [ESI + 0x70] */
    {   /* 00760fee PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00760fef PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 00760ff0 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 00760ff8 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x760ffbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x760ff8u; recomp_jump(c, 0x760ffbu); return;
}
__attribute__((noinline)) void fn_00760ffb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 00760ffb MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 00761001 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 00761003 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 00761007 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761008 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x74u);  /* 0076100a LEA EDX,dword ptr [ESI + 0x74] */
    {   /* 0076100d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076100e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 0076100f MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 00761017 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x76101au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761017u; recomp_jump(c, 0x76101au); return;
}
__attribute__((noinline)) void fn_0076101a(X86 *RECOMP_CTX c) {
    {   /* 0076101a ADD ESP,0x28 */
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
    {   /* 0076101d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x78u);  /* 0076101e LEA ECX,dword ptr [ESI + 0x78] */
    {   /* 00761021 CALL 0x6fcfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761026u);
        recomp_call(c, 0x6fcfb0u);
    }
    c->eip = 0x761021u; recomp_jump(c, 0x761026u); return;
}
__attribute__((noinline)) void fn_00761026(X86 *RECOMP_CTX c) {
    {   /* 00761026 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761027 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761028 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00761029 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0076102a RET 0x4 */
}
__attribute__((noinline)) void fn_00761030(X86 *RECOMP_CTX c) {
    {   /* 00761030 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00761031 MOV ESI,ECX */
    c->r[1] = (c->r[6] + 0x60u);  /* 00761033 LEA ECX,dword ptr [ESI + 0x60] */
    {   /* 00761036 CALL 0x75ffc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76103bu);
        recomp_call(c, 0x75ffc0u);
    }
    c->eip = 0x761036u; recomp_jump(c, 0x76103bu); return;
}
__attribute__((noinline)) void fn_0076103b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x50u);  /* 0076103b LEA ECX,dword ptr [ESI + 0x50] */
    {   /* 0076103e CALL 0x75fdd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761043u);
        recomp_call(c, 0x75fdd0u);
    }
    c->eip = 0x76103eu; recomp_jump(c, 0x761043u); return;
}
__attribute__((noinline)) void fn_00761043(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00761043 MOV ECX,ESI */
    {   /* 00761045 CALL 0x7a6c40 */
        c->r[4] -= 4; wr32(c->r[4], 0x76104au);
        recomp_call(c, 0x7a6c40u);
    }
    c->eip = 0x761045u; recomp_jump(c, 0x76104au); return;
}
__attribute__((noinline)) void fn_0076104a(X86 *RECOMP_CTX c) {
    {   /* 0076104a TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76104fu; recomp_jump(c, 0x76105au); return; }  /* 0076104f JE 0x76105a */
    c->eip = 0x76104fu; recomp_jump(c, 0x761051u); return;
}
__attribute__((noinline)) void fn_00761051(X86 *RECOMP_CTX c) {
    {   /* 00761051 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761052 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761057u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x761052u; recomp_jump(c, 0x761057u); return;
}
__attribute__((noinline)) void fn_00761057(X86 *RECOMP_CTX c) {
    {   /* 00761057 ADD ESP,0x4 */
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
    c->eip = 0x761057u; recomp_jump(c, 0x76105au); return;
}
__attribute__((noinline)) void fn_0076105a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0076105a MOV EAX,ESI */
    {   /* 0076105c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0076105d RET 0x4 */
}
__attribute__((noinline)) void fn_00761060(X86 *RECOMP_CTX c) {
    {   /* 00761060 SUB ESP,0x5c */
        uint32_t a_ = c->r[4], b_ = 0x5cu;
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
    {   /* 00761063 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761064 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x68u));  /* 00761065 MOV EDI,dword ptr [ESP + 0x68] */
    {   /* 00761069 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 0076106b MOV ESI,ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0076106d MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_zf) { c->eip = 0x761071u; recomp_jump(c, 0x761454u); return; }  /* 00761071 JE 0x761454 */
    c->eip = 0x761071u; recomp_jump(c, 0x761077u); return;
}
__attribute__((noinline)) void fn_00761077(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00761077 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 00761079 MOV ECX,EDI */
    {   /* 0076107b CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x76107eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x76107bu; recomp_jump(c, 0x76107eu); return;
}
__attribute__((noinline)) void fn_0076107e(X86 *RECOMP_CTX c) {
    {   /* 0076107e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761080u; recomp_jump(c, 0x76143bu); return; }  /* 00761080 JE 0x76143b */
    c->eip = 0x761080u; recomp_jump(c, 0x761086u); return;
}
__attribute__((noinline)) void fn_00761086(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x208u));  /* 00761086 MOV ECX,dword ptr [EDI + 0x208] */
    c->r[2] = rd32(c->r[1]);  /* 0076108c MOV EDX,dword ptr [ECX] */
    {   /* 0076108e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076108f CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x761092u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x76108fu; recomp_jump(c, 0x761092u); return;
}
__attribute__((noinline)) void fn_00761092(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint16_t)c->r[0]);  /* 00761092 MOVZX EBX,AX */
    {   /* 00761095 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x76109au);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x761095u; recomp_jump(c, 0x76109au); return;
}
__attribute__((noinline)) void fn_0076109a(X86 *RECOMP_CTX c) {
    {   /* 0076109a XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0076109c DIV EBX */
        div32(c, (uint32_t)(c->r[3]), 0x76109cu);
        if (reob_fault) return;
    }
    c->r[6] = c->r[2];  /* 0076109e MOV ESI,EDX */
    {   /* 007610a0 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x7610a2u; recomp_jump(c, 0x7610a7u); return; }  /* 007610a2 JNE 0x7610a7 */
    c->eip = 0x7610a2u; recomp_jump(c, 0x7610a4u); return;
}
__attribute__((noinline)) void fn_007610a4(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0xffffffffu);  /* 007610a4 LEA ESI,dword ptr [EBX + -0x1] */
    c->eip = 0x7610a4u; recomp_jump(c, 0x7610a7u); return;
}
__attribute__((noinline)) void fn_007610a7(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(0x0u));  /* 007610a7 MOV dword ptr [ESP + 0x18],0x0 */
    {   /* 007610af PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7610afu; recomp_jump(c, 0x7610b0u); return;
}
__attribute__((noinline)) void fn_007610b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x208u));  /* 007610b0 MOV ECX,dword ptr [EDI + 0x208] */
    c->r[0] = rd32(c->r[1]);  /* 007610b6 MOV EAX,dword ptr [ECX] */
    c->r[2] = (c->r[4] + 0x18u);  /* 007610b8 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007610bc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 007610bd LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007610c1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 007610c2 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007610c6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007610c7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007610c8 CALL dword ptr [EAX + 0x60] */
        uint32_t t_ = rd32((c->r[0] + 0x60u));
        c->r[4] -= 4; wr32(c->r[4], 0x7610cbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7610c8u; recomp_jump(c, 0x7610cbu); return;
}
__attribute__((noinline)) void fn_007610cb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[4] + 0x10u))) & 0xffffu);  /* 007610cb MOV AX,word ptr [ESP + 0x10] */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16((c->r[4] + 0x14u))) & 0xffffu);  /* 007610d0 MOV CX,word ptr [ESP + 0x14] */
    {   /* 007610d5 CMP AX,CX */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = (c->r[5] & 0xffff0000u) | ((rd16((c->r[4] + 0x18u))) & 0xffffu);  /* 007610d8 MOV BP,word ptr [ESP + 0x18] */
    if (c->eflags_zf) { c->eip = 0x7610ddu; recomp_jump(c, 0x7610e9u); return; }  /* 007610dd JE 0x7610e9 */
    c->eip = 0x7610ddu; recomp_jump(c, 0x7610dfu); return;
}
__attribute__((noinline)) void fn_007610df(X86 *RECOMP_CTX c) {
    {   /* 007610df CMP AX,BP */
        uint32_t a_ = (uint16_t)c->r[0], b_ = (uint16_t)c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7610e2u; recomp_jump(c, 0x7610e9u); return; }  /* 007610e2 JE 0x7610e9 */
    c->eip = 0x7610e2u; recomp_jump(c, 0x7610e4u); return;
}
__attribute__((noinline)) void fn_007610e4(X86 *RECOMP_CTX c) {
    {   /* 007610e4 CMP CX,BP */
        uint32_t a_ = (uint16_t)c->r[1], b_ = (uint16_t)c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7610e7u; recomp_jump(c, 0x7610feu); return; }  /* 007610e7 JNE 0x7610fe */
    c->eip = 0x7610e7u; recomp_jump(c, 0x7610e9u); return;
}
__attribute__((noinline)) void fn_007610e9(X86 *RECOMP_CTX c) {
    {   /* 007610e9 INC ESI */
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
    {   /* 007610ea CMP ESI,EBX */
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
    if (c->eflags_cf) { c->eip = 0x7610ecu; recomp_jump(c, 0x7610f0u); return; }  /* 007610ec JB 0x7610f0 */
    c->eip = 0x7610ecu; recomp_jump(c, 0x7610eeu); return;
}
__attribute__((noinline)) void fn_007610ee(X86 *RECOMP_CTX c) {
    {   /* 007610ee XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7610eeu; recomp_jump(c, 0x7610f0u); return;
}
__attribute__((noinline)) void fn_007610f0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 007610f0 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 007610f4 INC EDX */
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
    {   /* 007610f5 CMP EDX,0x6 */
        uint32_t a_ = c->r[2], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[2]));  /* 007610f8 MOV dword ptr [ESP + 0x1c],EDX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x7610fcu; recomp_jump(c, 0x7610b0u); return; }  /* 007610fc JL 0x7610b0 */
    c->eip = 0x7610fcu; recomp_jump(c, 0x7610feu); return;
}
__attribute__((noinline)) void fn_007610fe(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x208u));  /* 007610fe MOV EDX,dword ptr [EDI + 0x208] */
    c->r[6] = rd32((c->r[2] + 0x1cu));  /* 00761104 MOV ESI,dword ptr [EDX + 0x1c] */
    {   /* 00761107 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = rd32((c->r[2] + 0x20u));  /* 00761109 MOV EBX,dword ptr [EDX + 0x20] */
    if (!c->eflags_zf) { c->eip = 0x76110cu; recomp_jump(c, 0x76111au); return; }  /* 0076110c JNE 0x76111a */
    c->eip = 0x76110cu; recomp_jump(c, 0x76110eu); return;
}
__attribute__((noinline)) void fn_0076110e(X86 *RECOMP_CTX c) {
    {   /* 0076110e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0076110f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00761110 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761111 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00761113 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761114 ADD ESP,0x5c */
        uint32_t a_ = c->r[4], b_ = 0x5cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00761117 RET 0xc */
}
__attribute__((noinline)) void fn_0076111a(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 0076111a MOVZX EAX,AX */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0076111d LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 00761120 SHL EAX,0x2 */
    c->r[2] = (c->r[0] + c->r[6]);  /* 00761123 LEA EDX,dword ptr [EAX + ESI*0x1] */
    c->r[7] = rd32(c->r[2]);  /* 00761126 MOV EDI,dword ptr [EDX] */
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[7]));  /* 00761128 MOV dword ptr [ESP + 0x24],EDI */
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 0076112c MOV EDI,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0076112f MOV EDX,dword ptr [EDX + 0x8] */
    c->r[1] = (uint32_t)((uint16_t)c->r[1]);  /* 00761132 MOVZX ECX,CX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 00761135 MOV dword ptr [ESP + 0x2c],EDX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 00761139 MOV dword ptr [ESP + 0x28],EDI */
    c->r[1] = (c->r[1] + c->r[1] * 2u);  /* 0076113d LEA ECX,dword ptr [ECX + ECX*0x2] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 00761140 SHL ECX,0x2 */
    c->r[2] = (c->r[1] + c->r[6]);  /* 00761143 LEA EDX,dword ptr [ECX + ESI*0x1] */
    c->r[7] = rd32(c->r[2]);  /* 00761146 MOV EDI,dword ptr [EDX] */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[7]));  /* 00761148 MOV dword ptr [ESP + 0x3c],EDI */
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 0076114c MOV EDI,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0076114f MOV EDX,dword ptr [EDX + 0x8] */
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wr32((c->r[4] + 0x44u), (uint32_t)(c->r[2]));  /* 0076115a MOV dword ptr [ESP + 0x44],EDX */
    c->r[2] = (uint32_t)((uint16_t)c->r[5]);  /* 0076115e MOVZX EDX,BP */
    wr32((c->r[4] + 0x40u), (uint32_t)(c->r[7]));  /* 00761161 MOV dword ptr [ESP + 0x40],EDI */
    c->r[2] = (c->r[2] + c->r[2] * 2u);  /* 00761165 LEA EDX,dword ptr [EDX + EDX*0x2] */
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 00761168 FLD float ptr [ESP + 0x40] */
    c->r[2] = shl32_f(c, c->r[2], 0x2u);  /* 0076116c SHL EDX,0x2 */
    {   /* 0076116f FADD float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00761173 ADD ESI,EDX */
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
    c->r[7] = rd32(c->r[6]);  /* 00761175 MOV EDI,dword ptr [ESI] */
    { const uint32_t left_ = rd32((c->r[4] + 0x44u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x2cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(c->r[7]));  /* 0076117f MOV dword ptr [ESP + 0x48],EDI */
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 00761183 MOV EDI,dword ptr [ESI + 0x4] */
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 00761186 MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 00761189 FSTP float ptr [ESP + 0x68] */
        wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[6]));  /* 0076118d MOV dword ptr [ESP + 0x50],ESI */
    fxch(c, 1);  /* 00761191 FXCH ST0,ST1 */
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[7]));  /* 00761193 MOV dword ptr [ESP + 0x4c],EDI */
    {   /* 00761197 FADD float ptr [ESP + 0x48] */
        double v_ = (double)rdf32((c->r[4] + 0x48u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[7] = rd32((c->r[4] + 0x74u));  /* 0076119b MOV EDI,dword ptr [ESP + 0x74] */
    c->r[6] = c->r[7];  /* 0076119f MOV ESI,EDI */
    {   /* 007611a1 FSTP float ptr [ESP + 0x54] */
        wrf32((c->r[4] + 0x54u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007611a5 FADD float ptr [ESP + 0x4c] */
        double v_ = (double)rdf32((c->r[4] + 0x4cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x50u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x68u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x54u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ff028u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 007611bb FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x30u));  /* 007611bf MOV EBP,dword ptr [ESP + 0x30] */
    fxch(c, 1);  /* 007611c3 FXCH ST0,ST1 */
    wr32(c->r[6], (uint32_t)(c->r[5]));  /* 007611c5 MOV dword ptr [ESI],EBP */
    {   /* 007611c7 FMUL float ptr [0x9ff028] */
        double v_ = (double)rdf32(0x9ff028u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007611cd FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x34u));  /* 007611d1 MOV EBP,dword ptr [ESP + 0x34] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[5]));  /* 007611d5 MOV dword ptr [ESI + 0x4],EBP */
    {   /* 007611d8 FMUL float ptr [0x9ff028] */
        double v_ = (double)rdf32(0x9ff028u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007611de FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[5] = rd32((c->r[4] + 0x38u));  /* 007611e2 MOV EBP,dword ptr [ESP + 0x38] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[5]));  /* 007611e6 MOV dword ptr [ESI + 0x8],EBP */
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 007611e9 MOV EBP,dword ptr [ESP + 0x20] */
    c->r[6] = rd32((c->r[5] + 0x70u));  /* 007611ed MOV ESI,dword ptr [EBP + 0x70] */
    {   /* 007611f0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = rd32((c->r[4] + 0x78u));  /* 007611f2 MOV ESI,dword ptr [ESP + 0x78] */
    if (!c->eflags_zf) { c->eip = 0x7611f6u; recomp_jump(c, 0x761303u); return; }  /* 007611f6 JNE 0x761303 */
    c->eip = 0x7611f6u; recomp_jump(c, 0x7611fcu); return;
}
__attribute__((noinline)) void fn_007611fc(X86 *RECOMP_CTX c) {
    {   /* 007611fc TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7611feu; recomp_jump(c, 0x761303u); return; }  /* 007611fe JE 0x761303 */
    c->eip = 0x7611feu; recomp_jump(c, 0x761204u); return;
}
__attribute__((noinline)) void fn_00761204(X86 *RECOMP_CTX c) {
    {   /* 00761204 ADD EAX,EBX */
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
    c->r[5] = rd32(c->r[0]);  /* 00761206 MOV EBP,dword ptr [EAX] */
    wr32((c->r[4] + 0x54u), (uint32_t)(c->r[5]));  /* 00761208 MOV dword ptr [ESP + 0x54],EBP */
    c->r[5] = rd32((c->r[0] + 0x4u));  /* 0076120c MOV EBP,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0076120f MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[0]));  /* 00761212 MOV dword ptr [ESP + 0x5c],EAX */
    {   /* 00761216 ADD ECX,EBX */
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
    c->r[0] = rd32(c->r[1]);  /* 00761218 MOV EAX,dword ptr [ECX] */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0076121a MOV dword ptr [ESP + 0x30],EAX */
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x54u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 00761226 MOV EAX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 00761229 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[0]));  /* 0076122c MOV dword ptr [ESP + 0x34],EAX */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 00761230 FLD float ptr [ESP + 0x34] */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[1]));  /* 00761234 MOV dword ptr [ESP + 0x38],ECX */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[5]));  /* 00761238 MOV dword ptr [ESP + 0x58],EBP */
    {   /* 0076123c FADD float ptr [ESP + 0x58] */
        double v_ = (double)rdf32((c->r[4] + 0x58u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 00761240 FLD float ptr [ESP + 0x38] */
    {   /* 00761244 ADD EDX,EBX */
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
    {   /* 00761246 FADD float ptr [ESP + 0x5c] */
        double v_ = (double)rdf32((c->r[4] + 0x5cu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->r[0] = rd32(c->r[2]);  /* 0076124a MOV EAX,dword ptr [EDX] */
    c->r[1] = rd32((c->r[2] + 0x4u));  /* 0076124c MOV ECX,dword ptr [EDX + 0x4] */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0076124f MOV EDX,dword ptr [EDX + 0x8] */
    {   /* 00761252 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[4] + 0x60u), (uint32_t)(c->r[0]));  /* 00761256 MOV dword ptr [ESP + 0x60],EAX */
    fxch(c, 1);  /* 0076125a FXCH ST0,ST1 */
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[1]));  /* 0076125c MOV dword ptr [ESP + 0x64],ECX */
    {   /* 00761260 FADD float ptr [ESP + 0x60] */
        double v_ = (double)rdf32((c->r[4] + 0x60u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[4] + 0x68u), (uint32_t)(c->r[2]));  /* 00761264 MOV dword ptr [ESP + 0x68],EDX */
    c->r[0] = (c->r[4] + 0x30u);  /* 00761268 LEA EAX,dword ptr [ESP + 0x30] */
    {   /* 0076126c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076126d FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00761271 FADD float ptr [ESP + 0x68] */
        double v_ = (double)rdf32((c->r[4] + 0x68u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x6cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x60u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ff028u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00761287 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0076128b FXCH ST0,ST1 */
    {   /* 0076128d FMUL float ptr [0x9ff028] */
        double v_ = (double)rdf32(0x9ff028u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00761293 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00761297 FMUL float ptr [0x9ff028] */
        double v_ = (double)rdf32(0x9ff028u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0076129d FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007612a1 CALL 0x4b5ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7612a6u);
        recomp_call(c, 0x4b5ec0u);
    }
    c->eip = 0x7612a1u; recomp_jump(c, 0x7612a6u); return;
}
__attribute__((noinline)) void fn_007612a6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x8u)));  /* 007612a6 FLD float ptr [ESI + 0x8] */
    c->r[1] = c->r[6];  /* 007612a9 MOV ECX,ESI */
    fpush(c, (double)rdf32((c->r[6] + 0x4u)));  /* 007612ab FLD float ptr [ESI + 0x4] */
    {   /* 007612ae ADD ESP,0x4 */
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
    fpush(c, (double)rdf32(c->r[6]));  /* 007612b1 FLD float ptr [ESI] */
    fpush_st(c, 0);  /* 007612b3 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007612b5 FMUL ST1 */
    fpush_st(c, 2);  /* 007612b7 FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 007612b9 FMUL ST3 */
    {   /* 007612bb FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 007612bd FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 007612bf FMUL ST4 */
    {   /* 007612c1 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 007612c3 FSQRT */
    {   /* 007612c5 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 007612c7 FSTP ST0 */
    fdrop(c);  /* 007612c9 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 007612cb FLD float ptr [ESP + 0x30] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007612cf FMUL ST1 */
    {   /* 007612d1 FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x60u));  /* 007612d5 MOV EDX,dword ptr [ESP + 0x60] */
    fpush(c, (double)rdf32((c->r[4] + 0x34u)));  /* 007612d9 FLD float ptr [ESP + 0x34] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 007612dd MOV dword ptr [ECX],EDX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007612df FMUL ST1 */
    {   /* 007612e1 FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x64u));  /* 007612e5 MOV EAX,dword ptr [ESP + 0x64] */
    fpush(c, (double)rdf32((c->r[4] + 0x38u)));  /* 007612e9 FLD float ptr [ESP + 0x38] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007612ed MOV dword ptr [ECX + 0x4],EAX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007612f0 FMUL ST1 */
    {   /* 007612f2 FSTP float ptr [ESP + 0x68] */
        wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x68u));  /* 007612f6 MOV EDX,dword ptr [ESP + 0x68] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 007612fa MOV dword ptr [ECX + 0x8],EDX */
    fdrop(c);  /* 007612fd FSTP ST0 */
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 007612ff MOV EBP,dword ptr [ESP + 0x20] */
    c->eip = 0x7612ffu; recomp_jump(c, 0x761303u); return;
}
__attribute__((noinline)) void fn_00761303(X86 *RECOMP_CTX c) {
    {   /* 00761303 CMP dword ptr [EBP + 0x74],0x3 */
        uint32_t ad_ = (c->r[5] + 0x74u);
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
    if (!c->eflags_zf) { c->eip = 0x761307u; recomp_jump(c, 0x761421u); return; }  /* 00761307 JNE 0x761421 */
    c->eip = 0x761307u; recomp_jump(c, 0x76130du); return;
}
__attribute__((noinline)) void fn_0076130d(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 0076130d FLD float ptr [ESP + 0x3c] */
    {   /* 00761311 FSUB float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00761315 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 00761319 FLD float ptr [ESP + 0x40] */
    {   /* 0076131d FSUB float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00761321 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 00761325 FLD float ptr [ESP + 0x44] */
    {   /* 00761329 FSUB float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0076132d FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x48u)));  /* 00761331 FLD float ptr [ESP + 0x48] */
    {   /* 00761335 FSUB float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00761339 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x4cu)));  /* 0076133d FLD float ptr [ESP + 0x4c] */
    {   /* 00761341 FSUB float ptr [ESP + 0x28] */
        double v_ = (double)rdf32((c->r[4] + 0x28u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00761345 FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x50u)));  /* 00761349 FLD float ptr [ESP + 0x50] */
    {   /* 0076134d FSUB float ptr [ESP + 0x2c] */
        double v_ = (double)rdf32((c->r[4] + 0x2cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00761351 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00761355 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x76135au);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x761355u; recomp_jump(c, 0x76135au); return;
}
__attribute__((noinline)) void fn_0076135a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x78u), (uint32_t)(c->r[0]));  /* 0076135a MOV dword ptr [ESP + 0x78],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x78u)));  /* 0076135e FILD dword ptr [ESP + 0x78] */
    {   /* 00761362 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00761368 FSTP float ptr [ESP + 0x78] */
        wrf32((c->r[4] + 0x78u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x78u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00761374 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x78u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00761380 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x78u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0076138c FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00761390 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x761395u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x761390u; recomp_jump(c, 0x761395u); return;
}
__attribute__((noinline)) void fn_00761395(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x74u), (uint32_t)(c->r[0]));  /* 00761395 MOV dword ptr [ESP + 0x74],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x74u)));  /* 00761399 FILD dword ptr [ESP + 0x74] */
    c->r[0] = c->r[7];  /* 0076139d MOV EAX,EDI */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0076139f FLD float ptr [0x9eb4e0] */
    {   /* 007613a5 FSUB float ptr [ESP + 0x78] */
        double v_ = (double)rdf32((c->r[4] + 0x78u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007613a9 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 007613ab FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x3cu)));  /* 007613b1 FLD float ptr [ESP + 0x3c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007613b5 FMUL ST1 */
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 007613b7 FLD float ptr [ESP + 0x40] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 007613bb FMUL ST2 */
    {   /* 007613bd FSTP float ptr [ESP + 0x40] */
        wrf32((c->r[4] + 0x40u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x44u)));  /* 007613c1 FLD float ptr [ESP + 0x44] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 007613c5 FMUL ST2 */
    {   /* 007613c7 FSTP float ptr [ESP + 0x44] */
        wrf32((c->r[4] + 0x44u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x30u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x28u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007613db FSTP float ptr [ESP + 0x58] */
        wrf32((c->r[4] + 0x58u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x2cu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007613e7 FSTP float ptr [ESP + 0x5c] */
        wrf32((c->r[4] + 0x5cu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 007613eb FADD ST1 */
    {   /* 007613ed FSTP float ptr [ESP + 0x60] */
        wrf32((c->r[4] + 0x60u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x60u));  /* 007613f1 MOV ECX,dword ptr [ESP + 0x60] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 007613f5 MOV dword ptr [EAX],ECX */
    fdrop(c);  /* 007613f7 FSTP ST0 */
    fdrop(c);  /* 007613f9 FSTP ST0 */
    { const uint32_t left_ = rd32((c->r[4] + 0x58u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x40u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 00761403 FSTP float ptr [ESP + 0x64] */
        wrf32((c->r[4] + 0x64u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x64u));  /* 00761407 MOV EDX,dword ptr [ESP + 0x64] */
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 0076140b FLD float ptr [ESP + 0x5c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0076140f MOV dword ptr [EAX + 0x4],EDX */
    {   /* 00761412 FADD float ptr [ESP + 0x44] */
        double v_ = (double)rdf32((c->r[4] + 0x44u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 00761416 FSTP float ptr [ESP + 0x68] */
        wrf32((c->r[4] + 0x68u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x68u));  /* 0076141a MOV ECX,dword ptr [ESP + 0x68] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0076141e MOV dword ptr [EAX + 0x8],ECX */
    c->eip = 0x76141eu; recomp_jump(c, 0x761421u); return;
}
__attribute__((noinline)) void fn_00761421(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x70u));  /* 00761421 MOV EDX,dword ptr [ESP + 0x70] */
    {   /* 00761425 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761426 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761427 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00761428 MOV ECX,EBP */
    {   /* 0076142a CALL 0x75f670 */
        c->r[4] -= 4; wr32(c->r[4], 0x76142fu);
        recomp_call(c, 0x75f670u);
    }
    c->eip = 0x76142au; recomp_jump(c, 0x76142fu); return;
}
__attribute__((noinline)) void fn_0076142f(X86 *RECOMP_CTX c) {
    {   /* 0076142f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00761430 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00761431 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00761432 MOV AL,0x1 */
    {   /* 00761434 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761435 ADD ESP,0x5c */
        uint32_t a_ = c->r[4], b_ = 0x5cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00761438 RET 0xc */
}
__attribute__((noinline)) void fn_0076143b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0076143b MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0076143d MOV ECX,EDI */
    {   /* 0076143f CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x761442u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x76143fu; recomp_jump(c, 0x761442u); return;
}
__attribute__((noinline)) void fn_00761442(X86 *RECOMP_CTX c) {
    {   /* 00761442 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761444u; recomp_jump(c, 0x761454u); return; }  /* 00761444 JE 0x761454 */
    c->eip = 0x761444u; recomp_jump(c, 0x761446u); return;
}
__attribute__((noinline)) void fn_00761446(X86 *RECOMP_CTX c) {
    {   /* 00761446 CMP EAX,0xb48db4 */
        uint32_t a_ = c->r[0], b_ = 0xb48db4u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76144bu; recomp_jump(c, 0x76145eu); return; }  /* 0076144b JE 0x76145e */
    c->eip = 0x76144bu; recomp_jump(c, 0x76144du); return;
}
__attribute__((noinline)) void fn_0076144d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0076144d MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00761450 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x761452u; recomp_jump(c, 0x761446u); return; }  /* 00761452 JNE 0x761446 */
    c->eip = 0x761452u; recomp_jump(c, 0x761454u); return;
}
__attribute__((noinline)) void fn_00761454(X86 *RECOMP_CTX c) {
    {   /* 00761454 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761455 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00761457 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761458 ADD ESP,0x5c */
        uint32_t a_ = c->r[4], b_ = 0x5cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0076145b RET 0xc */
}
__attribute__((noinline)) void fn_0076145e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x70u));  /* 0076145e MOV ECX,dword ptr [ESP + 0x70] */
    c->r[2] = rd32((c->r[4] + 0x6cu));  /* 00761462 MOV EDX,dword ptr [ESP + 0x6c] */
    {   /* 00761466 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761467 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761468 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761469 MOV ECX,ESI */
    {   /* 0076146b CALL 0x760390 */
        c->r[4] -= 4; wr32(c->r[4], 0x761470u);
        recomp_call(c, 0x760390u);
    }
    c->eip = 0x76146bu; recomp_jump(c, 0x761470u); return;
}
__attribute__((noinline)) void fn_00761470(X86 *RECOMP_CTX c) {
    {   /* 00761470 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761471 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761472 ADD ESP,0x5c */
        uint32_t a_ = c->r[4], b_ = 0x5cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00761475 RET 0xc */
}
__attribute__((noinline)) void fn_00761480(X86 *RECOMP_CTX c) {
    {   /* 00761480 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761481 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761482 PUSH 0x84 */
        uint32_t v_ = 0x84u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00761487 MOV EDI,ECX */
    {   /* 00761489 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76148eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x761489u; recomp_jump(c, 0x76148eu); return;
}
__attribute__((noinline)) void fn_0076148e(X86 *RECOMP_CTX c) {
    {   /* 0076148e ADD ESP,0x4 */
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
    {   /* 00761491 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761493u; recomp_jump(c, 0x7614a0u); return; }  /* 00761493 JE 0x7614a0 */
    c->eip = 0x761493u; recomp_jump(c, 0x761495u); return;
}
__attribute__((noinline)) void fn_00761495(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00761495 MOV ECX,EAX */
    {   /* 00761497 CALL 0x7601e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76149cu);
        recomp_call(c, 0x7601e0u);
    }
    c->eip = 0x761497u; recomp_jump(c, 0x76149cu); return;
}
__attribute__((noinline)) void fn_0076149c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0076149c MOV ESI,EAX */
    c->eip = 0x76149eu; recomp_jump(c, 0x7614a2u); return;  /* 0076149e JMP 0x7614a2 */
}
__attribute__((noinline)) void fn_007614a0(X86 *RECOMP_CTX c) {
    {   /* 007614a0 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7614a0u; recomp_jump(c, 0x7614a2u); return;
}
__attribute__((noinline)) void fn_007614a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007614a2 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 007614a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007614a7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007614a8 MOV ECX,EDI */
    {   /* 007614aa CALL 0x764250 */
        c->r[4] -= 4; wr32(c->r[4], 0x7614afu);
        recomp_call(c, 0x764250u);
    }
    c->eip = 0x7614aau; recomp_jump(c, 0x7614afu); return;
}
__attribute__((noinline)) void fn_007614af(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[7] + 0x5au)));  /* 007614af MOVZX ECX,word ptr [EDI + 0x5a] */
    {   /* 007614b3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x50u);  /* 007614b4 LEA ECX,dword ptr [ESI + 0x50] */
    {   /* 007614b7 CALL 0x75fdf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7614bcu);
        recomp_call(c, 0x75fdf0u);
    }
    c->eip = 0x7614b7u; recomp_jump(c, 0x7614bcu); return;
}
__attribute__((noinline)) void fn_007614bc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x70u));  /* 007614bc MOV EDX,dword ptr [EDI + 0x70] */
    wr32((c->r[6] + 0x70u), (uint32_t)(c->r[2]));  /* 007614bf MOV dword ptr [ESI + 0x70],EDX */
    c->r[0] = rd32((c->r[7] + 0x74u));  /* 007614c2 MOV EAX,dword ptr [EDI + 0x74] */
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[0]));  /* 007614c5 MOV dword ptr [ESI + 0x74],EAX */
    {   /* 007614c8 ADD EDI,0x78 */
        uint32_t a_ = c->r[7], b_ = 0x78u;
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
    c->r[2] = rd32(c->r[7]);  /* 007614cb MOV EDX,dword ptr [EDI] */
    c->r[1] = (c->r[6] + 0x78u);  /* 007614cd LEA ECX,dword ptr [ESI + 0x78] */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 007614d0 MOV dword ptr [ECX],EDX */
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 007614d2 MOV EAX,dword ptr [EDI + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[0]));  /* 007614d5 MOV dword ptr [ECX + 0x4],EAX */
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 007614d8 MOV EDX,dword ptr [EDI + 0x8] */
    {   /* 007614db POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 007614dc MOV EAX,ESI */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 007614de MOV dword ptr [ECX + 0x8],EDX */
    {   /* 007614e1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007614e2 RET 0x4 */
}
__attribute__((noinline)) void fn_007614f0(X86 *RECOMP_CTX c) {
    {   /* 007614f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007614f1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007614f2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 007614f3 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 007614f7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 007614f8 MOV EBX,ECX */
    {   /* 007614fa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 007614fb MOV dword ptr [ESP + 0x10],EBX */
    {   /* 007614ff CALL 0x764890 */
        c->r[4] -= 4; wr32(c->r[4], 0x761504u);
        recomp_call(c, 0x764890u);
    }
    c->eip = 0x7614ffu; recomp_jump(c, 0x761504u); return;
}
__attribute__((noinline)) void fn_00761504(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49968u);  /* 00761504 MOV EAX,dword ptr [0xb49968] */
    {   /* 00761509 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076150a CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x76150fu);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x76150au; recomp_jump(c, 0x76150fu); return;
}
__attribute__((noinline)) void fn_0076150f(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0076150f MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00761513 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00761517 ADD ESP,0x4 */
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
    {   /* 0076151a CMP EDI,ECX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0076151c MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_cf) { c->eip = 0x761520u; recomp_jump(c, 0x761530u); return; }  /* 00761520 JB 0x761530 */
    c->eip = 0x761520u; recomp_jump(c, 0x761522u); return;
}
__attribute__((noinline)) void fn_00761522(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00761522 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00761526 ADD EDX,EDI */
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
    {   /* 00761528 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761529 MOV ECX,ESI */
    {   /* 0076152b CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x761530u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x76152bu; recomp_jump(c, 0x761530u); return;
}
__attribute__((noinline)) void fn_00761530(X86 *RECOMP_CTX c) {
    {   /* 00761530 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x18u);  /* 00761531 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 00761535 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761536 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761537 MOV ECX,ESI */
    {   /* 00761539 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76153eu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x761539u; recomp_jump(c, 0x76153eu); return;
}
__attribute__((noinline)) void fn_0076153e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x5cu)));  /* 0076153e MOVZX EAX,word ptr [EBX + 0x5c] */
    {   /* 00761542 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00761544 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x761546u; recomp_jump(c, 0x7615d7u); return; }  /* 00761546 JBE 0x7615d7 */
    c->eip = 0x761546u; recomp_jump(c, 0x76154cu); return;
}
__attribute__((noinline)) void fn_0076154c(X86 *RECOMP_CTX c) {
    {   /* 0076154c CMP EBP,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x76154eu; recomp_jump(c, 0x7615cau); return; }  /* 0076154e JAE 0x7615ca */
    c->eip = 0x76154eu; recomp_jump(c, 0x761550u); return;
}
__attribute__((noinline)) void fn_00761550(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x54u));  /* 00761550 MOV ECX,dword ptr [EBX + 0x54] */
    c->r[0] = rd32((c->r[1] + c->r[5] * 4u));  /* 00761553 MOV EAX,dword ptr [ECX + EBP*0x4] */
    {   /* 00761556 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761558u; recomp_jump(c, 0x7615cau); return; }  /* 00761558 JE 0x7615ca */
    c->eip = 0x761558u; recomp_jump(c, 0x76155au); return;
}
__attribute__((noinline)) void fn_0076155a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0076155a MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 0076155d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076155e PUSH 0xa40fd0 */
        uint32_t v_ = 0xa40fd0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761563 CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x761568u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x761563u; recomp_jump(c, 0x761568u); return;
}
__attribute__((noinline)) void fn_00761568(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00761568 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0076156c MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00761570 ADD ESP,0x8 */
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
    {   /* 00761573 CMP EDI,EDX */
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
    c->r[3] = c->r[0];  /* 00761575 MOV EBX,EAX */
    if (c->eflags_cf) { c->eip = 0x761577u; recomp_jump(c, 0x761587u); return; }  /* 00761577 JB 0x761587 */
    c->eip = 0x761577u; recomp_jump(c, 0x761579u); return;
}
__attribute__((noinline)) void fn_00761579(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00761579 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0076157d ADD EAX,EDI */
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
    {   /* 0076157f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761580 MOV ECX,ESI */
    {   /* 00761582 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x761587u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x761582u; recomp_jump(c, 0x761587u); return;
}
__attribute__((noinline)) void fn_00761587(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00761587 MOVZX ECX,word ptr [ESI + 0xa] */
    {   /* 0076158b CMP EDI,ECX */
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
    if (c->eflags_cf) { c->eip = 0x76158du; recomp_jump(c, 0x7615a0u); return; }  /* 0076158d JB 0x7615a0 */
    c->eip = 0x76158du; recomp_jump(c, 0x76158fu); return;
}
__attribute__((noinline)) void fn_0076158f(X86 *RECOMP_CTX c) {
    {   /* 0076158f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[7] + 0x1u);  /* 00761591 LEA EDX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[2]));  /* 00761594 MOV word ptr [ESI + 0xa],DX */
    if (c->eflags_zf) { c->eip = 0x761598u; recomp_jump(c, 0x7615c0u); return; }  /* 00761598 JE 0x7615c0 */
    c->eip = 0x761598u; recomp_jump(c, 0x76159au); return;
}
__attribute__((noinline)) void fn_0076159a(X86 *RECOMP_CTX c) {
    {   /* 0076159a INC word ptr [ESI + 0xc] */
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
    c->eip = 0x76159eu; recomp_jump(c, 0x7615c0u); return;  /* 0076159e JMP 0x7615c0 */
}
__attribute__((noinline)) void fn_007615a0(X86 *RECOMP_CTX c) {
    {   /* 007615a0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7615a2u; recomp_jump(c, 0x7615b3u); return; }  /* 007615a2 JE 0x7615b3 */
    c->eip = 0x7615a2u; recomp_jump(c, 0x7615a4u); return;
}
__attribute__((noinline)) void fn_007615a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 007615a4 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 007615a7 CMP dword ptr [EAX + EDI*0x4],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x7615abu; recomp_jump(c, 0x7615c0u); return; }  /* 007615ab JNE 0x7615c0 */
    c->eip = 0x7615abu; recomp_jump(c, 0x7615adu); return;
}
__attribute__((noinline)) void fn_007615ad(X86 *RECOMP_CTX c) {
    {   /* 007615ad INC word ptr [ESI + 0xc] */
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
    c->eip = 0x7615b1u; recomp_jump(c, 0x7615c0u); return;  /* 007615b1 JMP 0x7615c0 */
}
__attribute__((noinline)) void fn_007615b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 007615b3 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 007615b6 CMP dword ptr [ECX + EDI*0x4],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[7] * 4u);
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
    if (c->eflags_zf) { c->eip = 0x7615bau; recomp_jump(c, 0x7615c0u); return; }  /* 007615ba JE 0x7615c0 */
    c->eip = 0x7615bau; recomp_jump(c, 0x7615bcu); return;
}
__attribute__((noinline)) void fn_007615bc(X86 *RECOMP_CTX c) {
    {   /* 007615bc DEC word ptr [ESI + 0xc] */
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
    c->eip = 0x7615bcu; recomp_jump(c, 0x7615c0u); return;
}
__attribute__((noinline)) void fn_007615c0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 007615c0 MOV EDX,dword ptr [ESI + 0x4] */
    wr32((c->r[2] + c->r[7] * 4u), (uint32_t)(c->r[3]));  /* 007615c3 MOV dword ptr [EDX + EDI*0x4],EBX */
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 007615c6 MOV EBX,dword ptr [ESP + 0x10] */
    c->eip = 0x7615c6u; recomp_jump(c, 0x7615cau); return;
}
__attribute__((noinline)) void fn_007615ca(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x5cu)));  /* 007615ca MOVZX EAX,word ptr [EBX + 0x5c] */
    {   /* 007615ce INC EBP */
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
    {   /* 007615cf CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x7615d1u; recomp_jump(c, 0x761550u); return; }  /* 007615d1 JB 0x761550 */
    c->eip = 0x7615d1u; recomp_jump(c, 0x7615d7u); return;
}
__attribute__((noinline)) void fn_007615d7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x74u));  /* 007615d7 MOV EAX,dword ptr [EBX + 0x74] */
    {   /* 007615da CMP EAX,0x4 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x7615ddu; recomp_jump(c, 0x761641u); return; }  /* 007615dd JA 0x761641 */
    c->eip = 0x7615ddu; recomp_jump(c, 0x7615dfu); return;
}
__attribute__((noinline)) void fn_007615df(X86 *RECOMP_CTX c) {
    {   /* 007615df JMP dword ptr [EAX*0x4 + 0x76187c] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x76187cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_007615e6(X86 *RECOMP_CTX c) {
    {   /* 007615e6 PUSH 0xa40fb8 */
        uint32_t v_ = 0xa40fb8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7615ebu; recomp_jump(c, 0x761607u); return;  /* 007615eb JMP 0x761607 */
}
__attribute__((noinline)) void fn_007615ed(X86 *RECOMP_CTX c) {
    {   /* 007615ed PUSH 0xa40f9c */
        uint32_t v_ = 0xa40f9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7615f2u; recomp_jump(c, 0x761607u); return;  /* 007615f2 JMP 0x761607 */
}
__attribute__((noinline)) void fn_007615f4(X86 *RECOMP_CTX c) {
    {   /* 007615f4 PUSH 0xa40f80 */
        uint32_t v_ = 0xa40f80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7615f9u; recomp_jump(c, 0x761607u); return;  /* 007615f9 JMP 0x761607 */
}
__attribute__((noinline)) void fn_007615fb(X86 *RECOMP_CTX c) {
    {   /* 007615fb PUSH 0xa40f64 */
        uint32_t v_ = 0xa40f64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x761600u; recomp_jump(c, 0x761607u); return;  /* 00761600 JMP 0x761607 */
}
__attribute__((noinline)) void fn_00761602(X86 *RECOMP_CTX c) {
    {   /* 00761602 PUSH 0xa40f48 */
        uint32_t v_ = 0xa40f48u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x761602u; recomp_jump(c, 0x761607u); return;
}
__attribute__((noinline)) void fn_00761607(X86 *RECOMP_CTX c) {
    {   /* 00761607 PUSH 0xa40f38 */
        uint32_t v_ = 0xa40f38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076160c CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x761611u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x76160cu; recomp_jump(c, 0x761611u); return;
}
__attribute__((noinline)) void fn_00761611(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00761611 MOVZX EDI,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 00761615 MOV dword ptr [ESP + 0x20],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00761619 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 0076161d ADD ESP,0x8 */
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
    {   /* 00761620 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x761622u; recomp_jump(c, 0x761632u); return; }  /* 00761622 JB 0x761632 */
    c->eip = 0x761622u; recomp_jump(c, 0x761624u); return;
}
__attribute__((noinline)) void fn_00761624(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00761624 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00761628 ADD ECX,EDI */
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
    {   /* 0076162a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0076162b MOV ECX,ESI */
    {   /* 0076162d CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x761632u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x76162du; recomp_jump(c, 0x761632u); return;
}
__attribute__((noinline)) void fn_00761632(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 00761632 LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 00761636 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761637 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761638 MOV ECX,ESI */
    {   /* 0076163a CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76163fu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x76163au; recomp_jump(c, 0x76163fu); return;
}
__attribute__((noinline)) void fn_0076163f(X86 *RECOMP_CTX c) {
    c->eip = 0x76163fu; recomp_jump(c, 0x7616b2u); return;  /* 0076163f JMP 0x7616b2 */
}
__attribute__((noinline)) void fn_00761641(X86 *RECOMP_CTX c) {
    {   /* 00761641 PUSH 0xa3f95c */
        uint32_t v_ = 0xa3f95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761646 PUSH 0xa40f38 */
        uint32_t v_ = 0xa40f38u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076164b CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x761650u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x76164bu; recomp_jump(c, 0x761650u); return;
}
__attribute__((noinline)) void fn_00761650(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00761650 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[3] = c->r[0];  /* 00761654 MOV EBX,EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00761656 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 0076165a ADD ESP,0x8 */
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
    {   /* 0076165d CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x76165fu; recomp_jump(c, 0x76166fu); return; }  /* 0076165f JB 0x76166f */
    c->eip = 0x76165fu; recomp_jump(c, 0x761661u); return;
}
__attribute__((noinline)) void fn_00761661(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00761661 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00761665 ADD ECX,EDI */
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
    {   /* 00761667 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761668 MOV ECX,ESI */
    {   /* 0076166a CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x76166fu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x76166au; recomp_jump(c, 0x76166fu); return;
}
__attribute__((noinline)) void fn_0076166f(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0076166f MOVZX EDX,word ptr [ESI + 0xa] */
    {   /* 00761673 CMP EDI,EDX */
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
    if (c->eflags_cf) { c->eip = 0x761675u; recomp_jump(c, 0x761688u); return; }  /* 00761675 JB 0x761688 */
    c->eip = 0x761675u; recomp_jump(c, 0x761677u); return;
}
__attribute__((noinline)) void fn_00761677(X86 *RECOMP_CTX c) {
    {   /* 00761677 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[7] + 0x1u);  /* 00761679 LEA EAX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[0]));  /* 0076167c MOV word ptr [ESI + 0xa],AX */
    if (c->eflags_zf) { c->eip = 0x761680u; recomp_jump(c, 0x7616a8u); return; }  /* 00761680 JE 0x7616a8 */
    c->eip = 0x761680u; recomp_jump(c, 0x761682u); return;
}
__attribute__((noinline)) void fn_00761682(X86 *RECOMP_CTX c) {
    {   /* 00761682 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x761686u; recomp_jump(c, 0x7616a8u); return;  /* 00761686 JMP 0x7616a8 */
}
__attribute__((noinline)) void fn_00761688(X86 *RECOMP_CTX c) {
    {   /* 00761688 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76168au; recomp_jump(c, 0x76169bu); return; }  /* 0076168a JE 0x76169b */
    c->eip = 0x76168au; recomp_jump(c, 0x76168cu); return;
}
__attribute__((noinline)) void fn_0076168c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0076168c MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0076168f CMP dword ptr [ECX + EDI*0x4],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[7] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x761693u; recomp_jump(c, 0x7616a8u); return; }  /* 00761693 JNE 0x7616a8 */
    c->eip = 0x761693u; recomp_jump(c, 0x761695u); return;
}
__attribute__((noinline)) void fn_00761695(X86 *RECOMP_CTX c) {
    {   /* 00761695 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x761699u; recomp_jump(c, 0x7616a8u); return;  /* 00761699 JMP 0x7616a8 */
}
__attribute__((noinline)) void fn_0076169b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0076169b MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 0076169e CMP dword ptr [EDX + EDI*0x4],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x7616a2u; recomp_jump(c, 0x7616a8u); return; }  /* 007616a2 JE 0x7616a8 */
    c->eip = 0x7616a2u; recomp_jump(c, 0x7616a4u); return;
}
__attribute__((noinline)) void fn_007616a4(X86 *RECOMP_CTX c) {
    {   /* 007616a4 DEC word ptr [ESI + 0xc] */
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
    c->eip = 0x7616a4u; recomp_jump(c, 0x7616a8u); return;
}
__attribute__((noinline)) void fn_007616a8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 007616a8 MOV EAX,dword ptr [ESI + 0x4] */
    wr32((c->r[0] + c->r[7] * 4u), (uint32_t)(c->r[3]));  /* 007616ab MOV dword ptr [EAX + EDI*0x4],EBX */
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 007616ae MOV EBX,dword ptr [ESP + 0x10] */
    c->eip = 0x7616aeu; recomp_jump(c, 0x7616b2u); return;
}
__attribute__((noinline)) void fn_007616b2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x70u));  /* 007616b2 MOV EAX,dword ptr [EBX + 0x70] */
    {   /* 007616b5 SUB EAX,0x0 */
        uint32_t a_ = c->r[0], b_ = 0x0u;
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
    if (c->eflags_zf) { c->eip = 0x7616b8u; recomp_jump(c, 0x7616d5u); return; }  /* 007616b8 JE 0x7616d5 */
    c->eip = 0x7616b8u; recomp_jump(c, 0x7616bau); return;
}
__attribute__((noinline)) void fn_007616ba(X86 *RECOMP_CTX c) {
    {   /* 007616ba DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x7616bbu; recomp_jump(c, 0x7616ceu); return; }  /* 007616bb JE 0x7616ce */
    c->eip = 0x7616bbu; recomp_jump(c, 0x7616bdu); return;
}
__attribute__((noinline)) void fn_007616bd(X86 *RECOMP_CTX c) {
    {   /* 007616bd DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x7616beu; recomp_jump(c, 0x7616c7u); return; }  /* 007616be JE 0x7616c7 */
    c->eip = 0x7616beu; recomp_jump(c, 0x7616c0u); return;
}
__attribute__((noinline)) void fn_007616c0(X86 *RECOMP_CTX c) {
    {   /* 007616c0 PUSH 0xa3f95c */
        uint32_t v_ = 0xa3f95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7616c5u; recomp_jump(c, 0x7616dau); return;  /* 007616c5 JMP 0x7616da */
}
__attribute__((noinline)) void fn_007616c7(X86 *RECOMP_CTX c) {
    {   /* 007616c7 PUSH 0xa40f1c */
        uint32_t v_ = 0xa40f1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7616ccu; recomp_jump(c, 0x7616dau); return;  /* 007616cc JMP 0x7616da */
}
__attribute__((noinline)) void fn_007616ce(X86 *RECOMP_CTX c) {
    {   /* 007616ce PUSH 0xa40f04 */
        uint32_t v_ = 0xa40f04u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7616d3u; recomp_jump(c, 0x7616dau); return;  /* 007616d3 JMP 0x7616da */
}
__attribute__((noinline)) void fn_007616d5(X86 *RECOMP_CTX c) {
    {   /* 007616d5 PUSH 0xa40eec */
        uint32_t v_ = 0xa40eecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x7616d5u; recomp_jump(c, 0x7616dau); return;
}
__attribute__((noinline)) void fn_007616da(X86 *RECOMP_CTX c) {
    {   /* 007616da PUSH 0xa40ed8 */
        uint32_t v_ = 0xa40ed8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007616df CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x7616e4u);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x7616dfu; recomp_jump(c, 0x7616e4u); return;
}
__attribute__((noinline)) void fn_007616e4(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007616e4 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007616e8 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007616ec ADD ESP,0x8 */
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
    {   /* 007616ef CMP EDI,ECX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007616f1 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_cf) { c->eip = 0x7616f5u; recomp_jump(c, 0x761705u); return; }  /* 007616f5 JB 0x761705 */
    c->eip = 0x7616f5u; recomp_jump(c, 0x7616f7u); return;
}
__attribute__((noinline)) void fn_007616f7(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007616f7 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007616fb ADD EDX,EDI */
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
    c->r[1] = c->r[6];  /* 007616fd MOV ECX,ESI */
    {   /* 007616ff PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761700 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x761705u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x761700u; recomp_jump(c, 0x761705u); return;
}
__attribute__((noinline)) void fn_00761705(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 00761705 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 00761709 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0076170a MOV ECX,ESI */
    {   /* 0076170c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076170d CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761712u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x76170du; recomp_jump(c, 0x761712u); return;
}
__attribute__((noinline)) void fn_00761712(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x78u));  /* 00761712 MOV ECX,dword ptr [EBX + 0x78] */
    {   /* 00761715 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761716 PUSH 0xa40ec4 */
        uint32_t v_ = 0xa40ec4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076171b CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761720u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x76171bu; recomp_jump(c, 0x761720u); return;
}
__attribute__((noinline)) void fn_00761720(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00761720 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00761724 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 00761728 ADD ESP,0x8 */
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
    {   /* 0076172b CMP EDI,EDX */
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
    c->r[3] = c->r[0];  /* 0076172d MOV EBX,EAX */
    if (c->eflags_cf) { c->eip = 0x76172fu; recomp_jump(c, 0x76173fu); return; }  /* 0076172f JB 0x76173f */
    c->eip = 0x76172fu; recomp_jump(c, 0x761731u); return;
}
__attribute__((noinline)) void fn_00761731(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00761731 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 00761735 ADD EAX,EDI */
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
    {   /* 00761737 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761738 MOV ECX,ESI */
    {   /* 0076173a CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x76173fu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x76173au; recomp_jump(c, 0x76173fu); return;
}
__attribute__((noinline)) void fn_0076173f(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0076173f MOVZX ECX,word ptr [ESI + 0xa] */
    {   /* 00761743 CMP EDI,ECX */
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
    if (c->eflags_cf) { c->eip = 0x761745u; recomp_jump(c, 0x761758u); return; }  /* 00761745 JB 0x761758 */
    c->eip = 0x761745u; recomp_jump(c, 0x761747u); return;
}
__attribute__((noinline)) void fn_00761747(X86 *RECOMP_CTX c) {
    {   /* 00761747 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[7] + 0x1u);  /* 00761749 LEA EDX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[2]));  /* 0076174c MOV word ptr [ESI + 0xa],DX */
    if (c->eflags_zf) { c->eip = 0x761750u; recomp_jump(c, 0x761778u); return; }  /* 00761750 JE 0x761778 */
    c->eip = 0x761750u; recomp_jump(c, 0x761752u); return;
}
__attribute__((noinline)) void fn_00761752(X86 *RECOMP_CTX c) {
    {   /* 00761752 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x761756u; recomp_jump(c, 0x761778u); return;  /* 00761756 JMP 0x761778 */
}
__attribute__((noinline)) void fn_00761758(X86 *RECOMP_CTX c) {
    {   /* 00761758 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76175au; recomp_jump(c, 0x76176bu); return; }  /* 0076175a JE 0x76176b */
    c->eip = 0x76175au; recomp_jump(c, 0x76175cu); return;
}
__attribute__((noinline)) void fn_0076175c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0076175c MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0076175f CMP dword ptr [EAX + EDI*0x4],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x761763u; recomp_jump(c, 0x761778u); return; }  /* 00761763 JNE 0x761778 */
    c->eip = 0x761763u; recomp_jump(c, 0x761765u); return;
}
__attribute__((noinline)) void fn_00761765(X86 *RECOMP_CTX c) {
    {   /* 00761765 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x761769u; recomp_jump(c, 0x761778u); return;  /* 00761769 JMP 0x761778 */
}
__attribute__((noinline)) void fn_0076176b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0076176b MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0076176e CMP dword ptr [ECX + EDI*0x4],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[7] * 4u);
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
    if (c->eflags_zf) { c->eip = 0x761772u; recomp_jump(c, 0x761778u); return; }  /* 00761772 JE 0x761778 */
    c->eip = 0x761772u; recomp_jump(c, 0x761774u); return;
}
__attribute__((noinline)) void fn_00761774(X86 *RECOMP_CTX c) {
    {   /* 00761774 DEC word ptr [ESI + 0xc] */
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
    c->eip = 0x761774u; recomp_jump(c, 0x761778u); return;
}
__attribute__((noinline)) void fn_00761778(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 00761778 MOV EDX,dword ptr [ESI + 0x4] */
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0076177b MOV EBP,dword ptr [ESP + 0x10] */
    wr32((c->r[2] + c->r[7] * 4u), (uint32_t)(c->r[3]));  /* 0076177f MOV dword ptr [EDX + EDI*0x4],EBX */
    c->r[0] = rd32((c->r[5] + 0x7cu));  /* 00761782 MOV EAX,dword ptr [EBP + 0x7c] */
    {   /* 00761785 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761786 PUSH 0xa40eb0 */
        uint32_t v_ = 0xa40eb0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076178b CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761790u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x76178bu; recomp_jump(c, 0x761790u); return;
}
__attribute__((noinline)) void fn_00761790(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00761790 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00761794 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00761798 ADD ESP,0x8 */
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
    {   /* 0076179b CMP EDI,ECX */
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
    c->r[3] = c->r[0];  /* 0076179d MOV EBX,EAX */
    if (c->eflags_cf) { c->eip = 0x76179fu; recomp_jump(c, 0x7617afu); return; }  /* 0076179f JB 0x7617af */
    c->eip = 0x76179fu; recomp_jump(c, 0x7617a1u); return;
}
__attribute__((noinline)) void fn_007617a1(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007617a1 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007617a5 ADD EDX,EDI */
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
    {   /* 007617a7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007617a8 MOV ECX,ESI */
    {   /* 007617aa CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7617afu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7617aau; recomp_jump(c, 0x7617afu); return;
}
__attribute__((noinline)) void fn_007617af(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007617af MOVZX EAX,word ptr [ESI + 0xa] */
    {   /* 007617b3 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x7617b5u; recomp_jump(c, 0x7617c8u); return; }  /* 007617b5 JB 0x7617c8 */
    c->eip = 0x7617b5u; recomp_jump(c, 0x7617b7u); return;
}
__attribute__((noinline)) void fn_007617b7(X86 *RECOMP_CTX c) {
    {   /* 007617b7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[7] + 0x1u);  /* 007617b9 LEA ECX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[1]));  /* 007617bc MOV word ptr [ESI + 0xa],CX */
    if (c->eflags_zf) { c->eip = 0x7617c0u; recomp_jump(c, 0x7617e8u); return; }  /* 007617c0 JE 0x7617e8 */
    c->eip = 0x7617c0u; recomp_jump(c, 0x7617c2u); return;
}
__attribute__((noinline)) void fn_007617c2(X86 *RECOMP_CTX c) {
    {   /* 007617c2 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x7617c6u; recomp_jump(c, 0x7617e8u); return;  /* 007617c6 JMP 0x7617e8 */
}
__attribute__((noinline)) void fn_007617c8(X86 *RECOMP_CTX c) {
    {   /* 007617c8 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7617cau; recomp_jump(c, 0x7617dbu); return; }  /* 007617ca JE 0x7617db */
    c->eip = 0x7617cau; recomp_jump(c, 0x7617ccu); return;
}
__attribute__((noinline)) void fn_007617cc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 007617cc MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 007617cf CMP dword ptr [EDX + EDI*0x4],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x7617d3u; recomp_jump(c, 0x7617e8u); return; }  /* 007617d3 JNE 0x7617e8 */
    c->eip = 0x7617d3u; recomp_jump(c, 0x7617d5u); return;
}
__attribute__((noinline)) void fn_007617d5(X86 *RECOMP_CTX c) {
    {   /* 007617d5 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x7617d9u; recomp_jump(c, 0x7617e8u); return;  /* 007617d9 JMP 0x7617e8 */
}
__attribute__((noinline)) void fn_007617db(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 007617db MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 007617de CMP dword ptr [EAX + EDI*0x4],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x7617e2u; recomp_jump(c, 0x7617e8u); return; }  /* 007617e2 JE 0x7617e8 */
    c->eip = 0x7617e2u; recomp_jump(c, 0x7617e4u); return;
}
__attribute__((noinline)) void fn_007617e4(X86 *RECOMP_CTX c) {
    {   /* 007617e4 DEC word ptr [ESI + 0xc] */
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
    c->eip = 0x7617e4u; recomp_jump(c, 0x7617e8u); return;
}
__attribute__((noinline)) void fn_007617e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 007617e8 MOV ECX,dword ptr [ESI + 0x4] */
    wr32((c->r[1] + c->r[7] * 4u), (uint32_t)(c->r[3]));  /* 007617eb MOV dword ptr [ECX + EDI*0x4],EBX */
    c->r[2] = rd32((c->r[5] + 0x80u));  /* 007617ee MOV EDX,dword ptr [EBP + 0x80] */
    {   /* 007617f4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007617f5 PUSH 0xa40e9c */
        uint32_t v_ = 0xa40e9cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007617fa CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7617ffu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x7617fau; recomp_jump(c, 0x7617ffu); return;
}
__attribute__((noinline)) void fn_007617ff(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007617ff MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[3] = c->r[0];  /* 00761803 MOV EBX,EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00761805 MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 00761809 ADD ESP,0x8 */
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
    {   /* 0076180c CMP EDI,EAX */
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
    {   /* 0076180e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    if (c->eflags_cf) { c->eip = 0x76180fu; recomp_jump(c, 0x76181fu); return; }  /* 0076180f JB 0x76181f */
    c->eip = 0x76180fu; recomp_jump(c, 0x761811u); return;
}
__attribute__((noinline)) void fn_00761811(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00761811 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00761815 ADD ECX,EDI */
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
    {   /* 00761817 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761818 MOV ECX,ESI */
    {   /* 0076181a CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x76181fu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x76181au; recomp_jump(c, 0x76181fu); return;
}
__attribute__((noinline)) void fn_0076181f(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0076181f MOVZX EDX,word ptr [ESI + 0xa] */
    {   /* 00761823 CMP EDI,EDX */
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
    if (c->eflags_cf) { c->eip = 0x761825u; recomp_jump(c, 0x761843u); return; }  /* 00761825 JB 0x761843 */
    c->eip = 0x761825u; recomp_jump(c, 0x761827u); return;
}
__attribute__((noinline)) void fn_00761827(X86 *RECOMP_CTX c) {
    {   /* 00761827 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[7] + 0x1u);  /* 00761829 LEA EAX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[0]));  /* 0076182c MOV word ptr [ESI + 0xa],AX */
    if (c->eflags_zf) { c->eip = 0x761830u; recomp_jump(c, 0x76186du); return; }  /* 00761830 JE 0x76186d */
    c->eip = 0x761830u; recomp_jump(c, 0x761832u); return;
}
__attribute__((noinline)) void fn_00761832(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00761832 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 00761835 INC word ptr [ESI + 0xc] */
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
    wr32((c->r[0] + c->r[7] * 4u), (uint32_t)(c->r[3]));  /* 00761839 MOV dword ptr [EAX + EDI*0x4],EBX */
    {   /* 0076183c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0076183d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0076183e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0076183f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761840 RET 0x4 */
}
__attribute__((noinline)) void fn_00761843(X86 *RECOMP_CTX c) {
    {   /* 00761843 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761845u; recomp_jump(c, 0x761860u); return; }  /* 00761845 JE 0x761860 */
    c->eip = 0x761845u; recomp_jump(c, 0x761847u); return;
}
__attribute__((noinline)) void fn_00761847(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00761847 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0076184a CMP dword ptr [ECX + EDI*0x4],0x0 */
        uint32_t ad_ = (c->r[1] + c->r[7] * 4u);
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
    if (!c->eflags_zf) { c->eip = 0x76184eu; recomp_jump(c, 0x76186du); return; }  /* 0076184e JNE 0x76186d */
    c->eip = 0x76184eu; recomp_jump(c, 0x761850u); return;
}
__attribute__((noinline)) void fn_00761850(X86 *RECOMP_CTX c) {
    {   /* 00761850 INC word ptr [ESI + 0xc] */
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
    c->r[0] = c->r[1];  /* 00761854 MOV EAX,ECX */
    wr32((c->r[0] + c->r[7] * 4u), (uint32_t)(c->r[3]));  /* 00761856 MOV dword ptr [EAX + EDI*0x4],EBX */
    {   /* 00761859 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0076185a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0076185b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0076185c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0076185d RET 0x4 */
}
__attribute__((noinline)) void fn_00761860(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 00761860 MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 00761863 CMP dword ptr [EDX + EDI*0x4],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x761867u; recomp_jump(c, 0x76186du); return; }  /* 00761867 JE 0x76186d */
    c->eip = 0x761867u; recomp_jump(c, 0x761869u); return;
}
__attribute__((noinline)) void fn_00761869(X86 *RECOMP_CTX c) {
    {   /* 00761869 DEC word ptr [ESI + 0xc] */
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
    c->eip = 0x761869u; recomp_jump(c, 0x76186du); return;
}
__attribute__((noinline)) void fn_0076186d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0076186d MOV EAX,dword ptr [ESI + 0x4] */
    wr32((c->r[0] + c->r[7] * 4u), (uint32_t)(c->r[3]));  /* 00761870 MOV dword ptr [EAX + EDI*0x4],EBX */
    {   /* 00761873 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761874 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761875 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00761876 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761877 RET 0x4 */
}
__attribute__((noinline)) void fn_00761890(X86 *RECOMP_CTX c) {
    {   /* 00761890 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x8u));  /* 00761891 MOV EBP,dword ptr [ESP + 0x8] */
    c->r[2] = rd32(c->r[5]);  /* 00761895 MOV EDX,dword ptr [EBP] */
    {   /* 00761898 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0076189a SETE AL */
    {   /* 0076189d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0076189f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007618a0 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x7618a2u; recomp_jump(c, 0x7618aeu); return; }  /* 007618a2 JE 0x7618ae */
    c->eip = 0x7618a2u; recomp_jump(c, 0x7618a4u); return;
}
__attribute__((noinline)) void fn_007618a4(X86 *RECOMP_CTX c) {
    {   /* 007618a4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = 0xffffffffu;  /* 007618a5 MOV EAX,0xffffffff */
    {   /* 007618aa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007618ab RET 0x4 */
}
__attribute__((noinline)) void fn_007618ae(X86 *RECOMP_CTX c) {
    {   /* 007618ae PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007618af PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[7] + 0xau))) & 0xffffu);  /* 007618b0 MOV SI,word ptr [EDI + 0xa] */
    {   /* 007618b4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007618b6 TEST SI,SI */
        uint32_t r_ = ((uint16_t)c->r[6] & (uint16_t)c->r[6]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x7618b9u; recomp_jump(c, 0x7618d5u); return; }  /* 007618b9 JBE 0x7618d5 */
    c->eip = 0x7618b9u; recomp_jump(c, 0x7618bbu); return;
}
__attribute__((noinline)) void fn_007618bb(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 007618bb MOV EBX,dword ptr [EDI + 0x4] */
    c->r[7] = c->r[7];  /* 007618be MOV EDI,EDI */
    c->eip = 0x7618beu; recomp_jump(c, 0x7618c0u); return;
}
__attribute__((noinline)) void fn_007618c0(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 007618c0 MOVZX ECX,AX */
    {   /* 007618c3 CMP dword ptr [EBX + ECX*0x4],0x0 */
        uint32_t ad_ = (c->r[3] + c->r[1] * 4u);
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 007618c7 SETE CL */
    {   /* 007618ca TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7618ccu; recomp_jump(c, 0x761900u); return; }  /* 007618cc JNE 0x761900 */
    c->eip = 0x7618ccu; recomp_jump(c, 0x7618ceu); return;
}
__attribute__((noinline)) void fn_007618ce(X86 *RECOMP_CTX c) {
    {   /* 007618ce INC EAX */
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
    {   /* 007618cf CMP AX,word ptr [EDI + 0xa] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[7] + 0xau));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x7618d3u; recomp_jump(c, 0x7618c0u); return; }  /* 007618d3 JB 0x7618c0 */
    c->eip = 0x7618d3u; recomp_jump(c, 0x7618d5u); return;
}
__attribute__((noinline)) void fn_007618d5(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[7] + 0x8u)));  /* 007618d5 MOVZX EDX,word ptr [EDI + 0x8] */
    c->r[6] = (uint32_t)((uint16_t)c->r[6]);  /* 007618d9 MOVZX ESI,SI */
    {   /* 007618dc CMP ESI,EDX */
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
    if (c->eflags_cf) { c->eip = 0x7618deu; recomp_jump(c, 0x7618eeu); return; }  /* 007618de JB 0x7618ee */
    c->eip = 0x7618deu; recomp_jump(c, 0x7618e0u); return;
}
__attribute__((noinline)) void fn_007618e0(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0xeu)));  /* 007618e0 MOVZX EAX,word ptr [EDI + 0xe] */
    {   /* 007618e4 ADD EAX,ESI */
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
    {   /* 007618e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007618e7 MOV ECX,EDI */
    {   /* 007618e9 CALL 0x75fdf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7618eeu);
        recomp_call(c, 0x75fdf0u);
    }
    c->eip = 0x7618e9u; recomp_jump(c, 0x7618eeu); return;
}
__attribute__((noinline)) void fn_007618ee(X86 *RECOMP_CTX c) {
    {   /* 007618ee PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007618ef PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007618f0 MOV ECX,EDI */
    {   /* 007618f2 CALL 0x760040 */
        c->r[4] -= 4; wr32(c->r[4], 0x7618f7u);
        recomp_call(c, 0x760040u);
    }
    c->eip = 0x7618f2u; recomp_jump(c, 0x7618f7u); return;
}
__attribute__((noinline)) void fn_007618f7(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007618f7 MOV EAX,ESI */
    {   /* 007618f9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007618fa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007618fb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007618fc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007618fd RET 0x4 */
}
__attribute__((noinline)) void fn_00761900(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)((uint16_t)c->r[0]);  /* 00761900 MOVZX EBP,AX */
    c->r[6] = rd32((c->r[3] + c->r[5] * 4u));  /* 00761903 MOV ESI,dword ptr [EBX + EBP*0x4] */
    {   /* 00761906 CMP ESI,EDX */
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
    if (c->eflags_zf) { c->eip = 0x761908u; recomp_jump(c, 0x76193fu); return; }  /* 00761908 JE 0x76193f */
    c->eip = 0x761908u; recomp_jump(c, 0x76190au); return;
}
__attribute__((noinline)) void fn_0076190a(X86 *RECOMP_CTX c) {
    {   /* 0076190a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76190cu; recomp_jump(c, 0x761928u); return; }  /* 0076190c JE 0x761928 */
    c->eip = 0x76190cu; recomp_jump(c, 0x76190eu); return;
}
__attribute__((noinline)) void fn_0076190e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 0076190e LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 00761911 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761912 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x761918u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761912u; recomp_jump(c, 0x761918u); return;
}
__attribute__((noinline)) void fn_00761918(X86 *RECOMP_CTX c) {
    {   /* 00761918 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x76191au; recomp_jump(c, 0x761928u); return; }  /* 0076191a JNE 0x761928 */
    c->eip = 0x76191au; recomp_jump(c, 0x76191cu); return;
}
__attribute__((noinline)) void fn_0076191c(X86 *RECOMP_CTX c) {
    {   /* 0076191c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76191eu; recomp_jump(c, 0x761928u); return; }  /* 0076191e JE 0x761928 */
    c->eip = 0x76191eu; recomp_jump(c, 0x761920u); return;
}
__attribute__((noinline)) void fn_00761920(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00761920 MOV EAX,dword ptr [ESI] */
    {   /* 00761922 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761924 MOV ECX,ESI */
    {   /* 00761926 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x761928u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761926u; recomp_jump(c, 0x761928u); return;
}
__attribute__((noinline)) void fn_00761928(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00761928 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 0076192c MOV EAX,dword ptr [ECX] */
    {   /* 0076192e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + c->r[5] * 4u), (uint32_t)(c->r[0]));  /* 00761930 MOV dword ptr [EBX + EBP*0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x761933u; recomp_jump(c, 0x76193fu); return; }  /* 00761933 JE 0x76193f */
    c->eip = 0x761933u; recomp_jump(c, 0x761935u); return;
}
__attribute__((noinline)) void fn_00761935(X86 *RECOMP_CTX c) {
    {   /* 00761935 ADD EAX,0x4 */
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
    {   /* 00761938 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761939 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x76193fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761939u; recomp_jump(c, 0x76193fu); return;
}
__attribute__((noinline)) void fn_0076193f(X86 *RECOMP_CTX c) {
    {   /* 0076193f INC word ptr [EDI + 0xc] */
        uint32_t ad_ = (c->r[7] + 0xcu);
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
    {   /* 00761943 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761944 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00761945 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[5];  /* 00761946 MOV EAX,EBP */
    {   /* 00761948 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761949 RET 0x4 */
}
__attribute__((noinline)) void fn_00761950(X86 *RECOMP_CTX c) {
    {   /* 00761950 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x8u));  /* 00761951 MOV EBP,dword ptr [ESP + 0x8] */
    c->r[2] = rd32(c->r[5]);  /* 00761955 MOV EDX,dword ptr [EBP] */
    {   /* 00761958 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0076195a SETE AL */
    {   /* 0076195d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0076195f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00761960 MOV EDI,ECX */
    if (c->eflags_zf) { c->eip = 0x761962u; recomp_jump(c, 0x76196eu); return; }  /* 00761962 JE 0x76196e */
    c->eip = 0x761962u; recomp_jump(c, 0x761964u); return;
}
__attribute__((noinline)) void fn_00761964(X86 *RECOMP_CTX c) {
    {   /* 00761964 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = 0xffffffffu;  /* 00761965 MOV EAX,0xffffffff */
    {   /* 0076196a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0076196b RET 0x4 */
}
__attribute__((noinline)) void fn_0076196e(X86 *RECOMP_CTX c) {
    {   /* 0076196e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076196f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[7] + 0xau))) & 0xffffu);  /* 00761970 MOV SI,word ptr [EDI + 0xa] */
    {   /* 00761974 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00761976 TEST SI,SI */
        uint32_t r_ = ((uint16_t)c->r[6] & (uint16_t)c->r[6]) & 0xffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x761979u; recomp_jump(c, 0x761995u); return; }  /* 00761979 JBE 0x761995 */
    c->eip = 0x761979u; recomp_jump(c, 0x76197bu); return;
}
__attribute__((noinline)) void fn_0076197b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[7] + 0x4u));  /* 0076197b MOV EBX,dword ptr [EDI + 0x4] */
    c->r[7] = c->r[7];  /* 0076197e MOV EDI,EDI */
    c->eip = 0x76197eu; recomp_jump(c, 0x761980u); return;
}
__attribute__((noinline)) void fn_00761980(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[0]);  /* 00761980 MOVZX ECX,AX */
    {   /* 00761983 CMP dword ptr [EBX + ECX*0x4],0x0 */
        uint32_t ad_ = (c->r[3] + c->r[1] * 4u);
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00761987 SETE CL */
    {   /* 0076198a TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x76198cu; recomp_jump(c, 0x7619c0u); return; }  /* 0076198c JNE 0x7619c0 */
    c->eip = 0x76198cu; recomp_jump(c, 0x76198eu); return;
}
__attribute__((noinline)) void fn_0076198e(X86 *RECOMP_CTX c) {
    {   /* 0076198e INC EAX */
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
    {   /* 0076198f CMP AX,word ptr [EDI + 0xa] */
        uint32_t a_ = (uint16_t)c->r[0], b_ = rd16((c->r[7] + 0xau));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x761993u; recomp_jump(c, 0x761980u); return; }  /* 00761993 JB 0x761980 */
    c->eip = 0x761993u; recomp_jump(c, 0x761995u); return;
}
__attribute__((noinline)) void fn_00761995(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[7] + 0x8u)));  /* 00761995 MOVZX EDX,word ptr [EDI + 0x8] */
    c->r[6] = (uint32_t)((uint16_t)c->r[6]);  /* 00761999 MOVZX ESI,SI */
    {   /* 0076199c CMP ESI,EDX */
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
    if (c->eflags_cf) { c->eip = 0x76199eu; recomp_jump(c, 0x7619aeu); return; }  /* 0076199e JB 0x7619ae */
    c->eip = 0x76199eu; recomp_jump(c, 0x7619a0u); return;
}
__attribute__((noinline)) void fn_007619a0(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[7] + 0xeu)));  /* 007619a0 MOVZX EAX,word ptr [EDI + 0xe] */
    {   /* 007619a4 ADD EAX,ESI */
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
    {   /* 007619a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007619a7 MOV ECX,EDI */
    {   /* 007619a9 CALL 0x75fdf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7619aeu);
        recomp_call(c, 0x75fdf0u);
    }
    c->eip = 0x7619a9u; recomp_jump(c, 0x7619aeu); return;
}
__attribute__((noinline)) void fn_007619ae(X86 *RECOMP_CTX c) {
    {   /* 007619ae PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007619af PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007619b0 MOV ECX,EDI */
    {   /* 007619b2 CALL 0x760110 */
        c->r[4] -= 4; wr32(c->r[4], 0x7619b7u);
        recomp_call(c, 0x760110u);
    }
    c->eip = 0x7619b2u; recomp_jump(c, 0x7619b7u); return;
}
__attribute__((noinline)) void fn_007619b7(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007619b7 MOV EAX,ESI */
    {   /* 007619b9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007619ba POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007619bb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007619bc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007619bd RET 0x4 */
}
__attribute__((noinline)) void fn_007619c0(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)((uint16_t)c->r[0]);  /* 007619c0 MOVZX EBP,AX */
    c->r[6] = rd32((c->r[3] + c->r[5] * 4u));  /* 007619c3 MOV ESI,dword ptr [EBX + EBP*0x4] */
    {   /* 007619c6 CMP ESI,EDX */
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
    if (c->eflags_zf) { c->eip = 0x7619c8u; recomp_jump(c, 0x7619ffu); return; }  /* 007619c8 JE 0x7619ff */
    c->eip = 0x7619c8u; recomp_jump(c, 0x7619cau); return;
}
__attribute__((noinline)) void fn_007619ca(X86 *RECOMP_CTX c) {
    {   /* 007619ca TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7619ccu; recomp_jump(c, 0x7619e8u); return; }  /* 007619cc JE 0x7619e8 */
    c->eip = 0x7619ccu; recomp_jump(c, 0x7619ceu); return;
}
__attribute__((noinline)) void fn_007619ce(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 007619ce LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 007619d1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007619d2 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7619d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7619d2u; recomp_jump(c, 0x7619d8u); return;
}
__attribute__((noinline)) void fn_007619d8(X86 *RECOMP_CTX c) {
    {   /* 007619d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7619dau; recomp_jump(c, 0x7619e8u); return; }  /* 007619da JNE 0x7619e8 */
    c->eip = 0x7619dau; recomp_jump(c, 0x7619dcu); return;
}
__attribute__((noinline)) void fn_007619dc(X86 *RECOMP_CTX c) {
    {   /* 007619dc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7619deu; recomp_jump(c, 0x7619e8u); return; }  /* 007619de JE 0x7619e8 */
    c->eip = 0x7619deu; recomp_jump(c, 0x7619e0u); return;
}
__attribute__((noinline)) void fn_007619e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007619e0 MOV EAX,dword ptr [ESI] */
    {   /* 007619e2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007619e4 MOV ECX,ESI */
    {   /* 007619e6 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x7619e8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7619e6u; recomp_jump(c, 0x7619e8u); return;
}
__attribute__((noinline)) void fn_007619e8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 007619e8 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[1]);  /* 007619ec MOV EAX,dword ptr [ECX] */
    {   /* 007619ee TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + c->r[5] * 4u), (uint32_t)(c->r[0]));  /* 007619f0 MOV dword ptr [EBX + EBP*0x4],EAX */
    if (c->eflags_zf) { c->eip = 0x7619f3u; recomp_jump(c, 0x7619ffu); return; }  /* 007619f3 JE 0x7619ff */
    c->eip = 0x7619f3u; recomp_jump(c, 0x7619f5u); return;
}
__attribute__((noinline)) void fn_007619f5(X86 *RECOMP_CTX c) {
    {   /* 007619f5 ADD EAX,0x4 */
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
    {   /* 007619f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007619f9 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x7619ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7619f9u; recomp_jump(c, 0x7619ffu); return;
}
__attribute__((noinline)) void fn_007619ff(X86 *RECOMP_CTX c) {
    {   /* 007619ff INC word ptr [EDI + 0xc] */
        uint32_t ad_ = (c->r[7] + 0xcu);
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
    {   /* 00761a03 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761a04 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00761a05 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[5];  /* 00761a06 MOV EAX,EBP */
    {   /* 00761a08 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761a09 RET 0x4 */
}
__attribute__((noinline)) void fn_00761a10(X86 *RECOMP_CTX c) {
    {   /* 00761a10 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761a11 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00761a12 MOV ESI,ECX */
    {   /* 00761a14 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0x5cu)));  /* 00761a15 MOVZX EDI,word ptr [ESI + 0x5c] */
    {   /* 00761a19 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761a1bu; recomp_jump(c, 0x761b54u); return; }  /* 00761a1b JE 0x761b54 */
    c->eip = 0x761a1bu; recomp_jump(c, 0x761a21u); return;
}
__attribute__((noinline)) void fn_00761a21(X86 *RECOMP_CTX c) {
    {   /* 00761a21 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x761a26u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x761a21u; recomp_jump(c, 0x761a26u); return;
}
__attribute__((noinline)) void fn_00761a26(X86 *RECOMP_CTX c) {
    {   /* 00761a26 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 00761a28 MOV dword ptr [ESP + 0x8],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 00761a2c FILD dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 00761a30 MOV dword ptr [ESP + 0x8],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 00761a34 FILD dword ptr [ESP + 0x8] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x761a38u; recomp_jump(c, 0x761a40u); return; }  /* 00761a38 JGE 0x761a40 */
    c->eip = 0x761a38u; recomp_jump(c, 0x761a3au); return;
}
__attribute__((noinline)) void fn_00761a3a(X86 *RECOMP_CTX c) {
    {   /* 00761a3a FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x761a3au; recomp_jump(c, 0x761a40u); return;
}
__attribute__((noinline)) void fn_00761a40(X86 *RECOMP_CTX c) {
    {   /* 00761a40 FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 00761a42 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00761a48 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x761a4du);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x761a48u; recomp_jump(c, 0x761a4du); return;
}
__attribute__((noinline)) void fn_00761a4d(X86 *RECOMP_CTX c) {
    {   /* 00761a4d CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x761a4fu; recomp_jump(c, 0x761a54u); return; }  /* 00761a4f JNE 0x761a54 */
    c->eip = 0x761a4fu; recomp_jump(c, 0x761a51u); return;
}
__attribute__((noinline)) void fn_00761a51(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[7] + 0xffffffffu);  /* 00761a51 LEA EAX,dword ptr [EDI + -0x1] */
    c->eip = 0x761a51u; recomp_jump(c, 0x761a54u); return;
}
__attribute__((noinline)) void fn_00761a54(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x5cu)));  /* 00761a54 MOVZX ECX,word ptr [ESI + 0x5c] */
    {   /* 00761a58 CMP EAX,ECX */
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
    if (!c->eflags_cf) { c->eip = 0x761a5au; recomp_jump(c, 0x761b54u); return; }  /* 00761a5a JAE 0x761b54 */
    c->eip = 0x761a5au; recomp_jump(c, 0x761a60u); return;
}
__attribute__((noinline)) void fn_00761a60(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x54u));  /* 00761a60 MOV EDX,dword ptr [ESI + 0x54] */
    c->r[7] = rd32((c->r[2] + c->r[0] * 4u));  /* 00761a63 MOV EDI,dword ptr [EDX + EAX*0x4] */
    {   /* 00761a66 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761a68u; recomp_jump(c, 0x761b54u); return; }  /* 00761a68 JE 0x761b54 */
    c->eip = 0x761a68u; recomp_jump(c, 0x761a6eu); return;
}
__attribute__((noinline)) void fn_00761a6e(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x6cu)));  /* 00761a6e MOVZX ECX,word ptr [ESI + 0x6c] */
    {   /* 00761a72 CMP EAX,ECX */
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
    {   /* 00761a74 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761a75 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[7] + 0x20cu));  /* 00761a76 MOV EBP,dword ptr [EDI + 0x20c] */
    if (!c->eflags_cf) { c->eip = 0x761a7cu; recomp_jump(c, 0x761a86u); return; }  /* 00761a7c JAE 0x761a86 */
    c->eip = 0x761a7cu; recomp_jump(c, 0x761a7eu); return;
}
__attribute__((noinline)) void fn_00761a7e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x64u));  /* 00761a7e MOV EDX,dword ptr [ESI + 0x64] */
    c->r[3] = rd32((c->r[2] + c->r[0] * 4u));  /* 00761a81 MOV EBX,dword ptr [EDX + EAX*0x4] */
    c->eip = 0x761a84u; recomp_jump(c, 0x761a88u); return;  /* 00761a84 JMP 0x761a88 */
}
__attribute__((noinline)) void fn_00761a86(X86 *RECOMP_CTX c) {
    {   /* 00761a86 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x761a86u; recomp_jump(c, 0x761a88u); return;
}
__attribute__((noinline)) void fn_00761a88(X86 *RECOMP_CTX c) {
    {   /* 00761a88 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761a8au; recomp_jump(c, 0x761a9fu); return; }  /* 00761a8a JE 0x761a9f */
    c->eip = 0x761a8au; recomp_jump(c, 0x761a8cu); return;
}
__attribute__((noinline)) void fn_00761a8c(X86 *RECOMP_CTX c) {
    {   /* 00761a8c TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761a8eu; recomp_jump(c, 0x761a9fu); return; }  /* 00761a8e JE 0x761a9f */
    c->eip = 0x761a8eu; recomp_jump(c, 0x761a90u); return;
}
__attribute__((noinline)) void fn_00761a90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 00761a90 MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 00761a93 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x761a95u; recomp_jump(c, 0x761a9fu); return; }  /* 00761a95 JNE 0x761a9f */
    c->eip = 0x761a95u; recomp_jump(c, 0x761a97u); return;
}
__attribute__((noinline)) void fn_00761a97(X86 *RECOMP_CTX c) {
    {   /* 00761a97 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 00761a98 MOV ECX,EBX */
    {   /* 00761a9a CALL 0x75f880 */
        c->r[4] -= 4; wr32(c->r[4], 0x761a9fu);
        recomp_call(c, 0x75f880u);
    }
    c->eip = 0x761a9au; recomp_jump(c, 0x761a9fu); return;
}
__attribute__((noinline)) void fn_00761a9f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 00761a9f MOV EAX,dword ptr [ESI + 0x74] */
    {   /* 00761aa2 DEC EAX */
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
    {   /* 00761aa3 CMP EAX,0x3 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x761aa6u; recomp_jump(c, 0x761b21u); return; }  /* 00761aa6 JA 0x761b21 */
    c->eip = 0x761aa6u; recomp_jump(c, 0x761aa8u); return;
}
__attribute__((noinline)) void fn_00761aa8(X86 *RECOMP_CTX c) {
    {   /* 00761aa8 JMP dword ptr [EAX*0x4 + 0x761b5c] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x761b5cu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_00761aaf(X86 *RECOMP_CTX c) {
    {   /* 00761aaf TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761ab1u; recomp_jump(c, 0x761aceu); return; }  /* 00761ab1 JE 0x761ace */
    c->eip = 0x761ab1u; recomp_jump(c, 0x761ab3u); return;
}
__attribute__((noinline)) void fn_00761ab3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00761ab3 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00761ab7 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00761abb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761abc PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761abd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761abe PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761abf MOV ECX,ESI */
    {   /* 00761ac1 CALL 0x760840 */
        c->r[4] -= 4; wr32(c->r[4], 0x761ac6u);
        recomp_call(c, 0x760840u);
    }
    c->eip = 0x761ac1u; recomp_jump(c, 0x761ac6u); return;
}
__attribute__((noinline)) void fn_00761ac6(X86 *RECOMP_CTX c) {
    {   /* 00761ac6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00761ac7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00761ac8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761ac9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761aca POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00761acb RET 0x8 */
}
__attribute__((noinline)) void fn_00761ace(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00761ace MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00761ad2 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00761ad6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761ad7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761ad8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761ad9 MOV ECX,ESI */
    {   /* 00761adb CALL 0x761060 */
        c->r[4] -= 4; wr32(c->r[4], 0x761ae0u);
        recomp_call(c, 0x761060u);
    }
    c->eip = 0x761adbu; recomp_jump(c, 0x761ae0u); return;
}
__attribute__((noinline)) void fn_00761ae0(X86 *RECOMP_CTX c) {
    {   /* 00761ae0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00761ae1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00761ae2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761ae3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761ae4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00761ae5 RET 0x8 */
}
__attribute__((noinline)) void fn_00761ae8(X86 *RECOMP_CTX c) {
    {   /* 00761ae8 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761aeau; recomp_jump(c, 0x761b07u); return; }  /* 00761aea JE 0x761b07 */
    c->eip = 0x761aeau; recomp_jump(c, 0x761aecu); return;
}
__attribute__((noinline)) void fn_00761aec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00761aec MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00761af0 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00761af4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761af5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761af6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761af7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761af8 MOV ECX,ESI */
    {   /* 00761afa CALL 0x760bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761affu);
        recomp_call(c, 0x760bd0u);
    }
    c->eip = 0x761afau; recomp_jump(c, 0x761affu); return;
}
__attribute__((noinline)) void fn_00761aff(X86 *RECOMP_CTX c) {
    {   /* 00761aff POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00761b00 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00761b01 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761b02 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761b03 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00761b04 RET 0x8 */
}
__attribute__((noinline)) void fn_00761b07(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00761b07 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00761b0b MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00761b0f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761b10 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761b11 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761b12 MOV ECX,ESI */
    {   /* 00761b14 CALL 0x760390 */
        c->r[4] -= 4; wr32(c->r[4], 0x761b19u);
        recomp_call(c, 0x760390u);
    }
    c->eip = 0x761b14u; recomp_jump(c, 0x761b19u); return;
}
__attribute__((noinline)) void fn_00761b19(X86 *RECOMP_CTX c) {
    {   /* 00761b19 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00761b1a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00761b1b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761b1c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761b1d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00761b1e RET 0x8 */
}
__attribute__((noinline)) void fn_00761b21(X86 *RECOMP_CTX c) {
    {   /* 00761b21 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761b23u; recomp_jump(c, 0x761b40u); return; }  /* 00761b23 JE 0x761b40 */
    c->eip = 0x761b23u; recomp_jump(c, 0x761b25u); return;
}
__attribute__((noinline)) void fn_00761b25(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00761b25 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00761b29 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00761b2d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761b2e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761b2f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761b30 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761b31 MOV ECX,ESI */
    {   /* 00761b33 CALL 0x7606f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761b38u);
        recomp_call(c, 0x7606f0u);
    }
    c->eip = 0x761b33u; recomp_jump(c, 0x761b38u); return;
}
__attribute__((noinline)) void fn_00761b38(X86 *RECOMP_CTX c) {
    {   /* 00761b38 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00761b39 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00761b3a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761b3b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761b3c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00761b3d RET 0x8 */
}
__attribute__((noinline)) void fn_00761b40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00761b40 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00761b44 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00761b48 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761b49 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761b4a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761b4b MOV ECX,ESI */
    {   /* 00761b4d CALL 0x760290 */
        c->r[4] -= 4; wr32(c->r[4], 0x761b52u);
        recomp_call(c, 0x760290u);
    }
    c->eip = 0x761b4du; recomp_jump(c, 0x761b52u); return;
}
__attribute__((noinline)) void fn_00761b52(X86 *RECOMP_CTX c) {
    {   /* 00761b52 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00761b53 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x761b53u; recomp_jump(c, 0x761b54u); return;
}
__attribute__((noinline)) void fn_00761b54(X86 *RECOMP_CTX c) {
    {   /* 00761b54 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761b55 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761b56 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 00761b57 RET 0x8 */
}
__attribute__((noinline)) void fn_00761b70(X86 *RECOMP_CTX c) {
    {   /* 00761b70 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761b71 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00761b72 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00761b76 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[1];  /* 00761b78 MOV EBP,ECX */
    if (c->eflags_zf) { c->eip = 0x761b7au; recomp_jump(c, 0x761c52u); return; }  /* 00761b7a JE 0x761c52 */
    c->eip = 0x761b7au; recomp_jump(c, 0x761b80u); return;
}
__attribute__((noinline)) void fn_00761b80(X86 *RECOMP_CTX c) {
    {   /* 00761b80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[7] + 0x4u);  /* 00761b81 LEA ESI,dword ptr [EDI + 0x4] */
    {   /* 00761b84 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 00761b85 MOV dword ptr [ESP + 0x14],EDI */
    {   /* 00761b89 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x761b8fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761b89u; recomp_jump(c, 0x761b8fu); return;
}
__attribute__((noinline)) void fn_00761b8f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 00761b8f LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00761b93 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x50u);  /* 00761b94 LEA ECX,dword ptr [EBP + 0x50] */
    {   /* 00761b97 CALL 0x761890 */
        c->r[4] -= 4; wr32(c->r[4], 0x761b9cu);
        recomp_call(c, 0x761890u);
    }
    c->eip = 0x761b97u; recomp_jump(c, 0x761b9cu); return;
}
__attribute__((noinline)) void fn_00761b9c(X86 *RECOMP_CTX c) {
    {   /* 00761b9c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761b9d CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x761ba3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761b9du; recomp_jump(c, 0x761ba3u); return;
}
__attribute__((noinline)) void fn_00761ba3(X86 *RECOMP_CTX c) {
    {   /* 00761ba3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x761ba5u; recomp_jump(c, 0x761bafu); return; }  /* 00761ba5 JNE 0x761baf */
    c->eip = 0x761ba5u; recomp_jump(c, 0x761ba7u); return;
}
__attribute__((noinline)) void fn_00761ba7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00761ba7 MOV EDX,dword ptr [EDI] */
    {   /* 00761ba9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00761bab MOV ECX,EDI */
    {   /* 00761bad CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x761bafu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761badu; recomp_jump(c, 0x761bafu); return;
}
__attribute__((noinline)) void fn_00761baf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x20cu));  /* 00761baf MOV EAX,dword ptr [EDI + 0x20c] */
    {   /* 00761bb5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00761bb7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761bb8 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x761bbau; recomp_jump(c, 0x761bf0u); return; }  /* 00761bba JE 0x761bf0 */
    c->eip = 0x761bbau; recomp_jump(c, 0x761bbcu); return;
}
__attribute__((noinline)) void fn_00761bbc(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[0] + 0xcu));  /* 00761bbc MOV EBX,dword ptr [EAX + 0xc] */
    {   /* 00761bbf CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761bc4u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x761bbfu; recomp_jump(c, 0x761bc4u); return;
}
__attribute__((noinline)) void fn_00761bc4(X86 *RECOMP_CTX c) {
    {   /* 00761bc4 ADD ESP,0x4 */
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
    {   /* 00761bc7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761bc9u; recomp_jump(c, 0x761bf8u); return; }  /* 00761bc9 JE 0x761bf8 */
    c->eip = 0x761bc9u; recomp_jump(c, 0x761bcbu); return;
}
__attribute__((noinline)) void fn_00761bcb(X86 *RECOMP_CTX c) {
    {   /* 00761bcb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761bcdu; recomp_jump(c, 0x761be3u); return; }  /* 00761bcd JE 0x761be3 */
    c->eip = 0x761bcdu; recomp_jump(c, 0x761bcfu); return;
}
__attribute__((noinline)) void fn_00761bcf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00761bcf MOV ECX,EAX */
    {   /* 00761bd1 CALL 0x75fd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x761bd6u);
        recomp_call(c, 0x75fd10u);
    }
    c->eip = 0x761bd1u; recomp_jump(c, 0x761bd6u); return;
}
__attribute__((noinline)) void fn_00761bd6(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00761bd6 MOV ESI,EAX */
    {   /* 00761bd8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 00761bd9 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 00761bdc CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x761be1u);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x761bdcu; recomp_jump(c, 0x761be1u); return;
}
__attribute__((noinline)) void fn_00761be1(X86 *RECOMP_CTX c) {
    c->eip = 0x761be1u; recomp_jump(c, 0x761c09u); return;  /* 00761be1 JMP 0x761c09 */
}
__attribute__((noinline)) void fn_00761be3(X86 *RECOMP_CTX c) {
    {   /* 00761be3 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00761be5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x8u);  /* 00761be6 LEA ECX,dword ptr [ESI + 0x8] */
    {   /* 00761be9 CALL 0x6ff250 */
        c->r[4] -= 4; wr32(c->r[4], 0x761beeu);
        recomp_call(c, 0x6ff250u);
    }
    c->eip = 0x761be9u; recomp_jump(c, 0x761beeu); return;
}
__attribute__((noinline)) void fn_00761bee(X86 *RECOMP_CTX c) {
    c->eip = 0x761beeu; recomp_jump(c, 0x761c09u); return;  /* 00761bee JMP 0x761c09 */
}
__attribute__((noinline)) void fn_00761bf0(X86 *RECOMP_CTX c) {
    {   /* 00761bf0 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761bf5u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x761bf0u; recomp_jump(c, 0x761bf5u); return;
}
__attribute__((noinline)) void fn_00761bf5(X86 *RECOMP_CTX c) {
    {   /* 00761bf5 ADD ESP,0x4 */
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
    c->eip = 0x761bf5u; recomp_jump(c, 0x761bf8u); return;
}
__attribute__((noinline)) void fn_00761bf8(X86 *RECOMP_CTX c) {
    {   /* 00761bf8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761bfau; recomp_jump(c, 0x761c07u); return; }  /* 00761bfa JE 0x761c07 */
    c->eip = 0x761bfau; recomp_jump(c, 0x761bfcu); return;
}
__attribute__((noinline)) void fn_00761bfc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00761bfc MOV ECX,EAX */
    {   /* 00761bfe CALL 0x75fd10 */
        c->r[4] -= 4; wr32(c->r[4], 0x761c03u);
        recomp_call(c, 0x75fd10u);
    }
    c->eip = 0x761bfeu; recomp_jump(c, 0x761c03u); return;
}
__attribute__((noinline)) void fn_00761c03(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00761c03 MOV ESI,EAX */
    c->eip = 0x761c05u; recomp_jump(c, 0x761c09u); return;  /* 00761c05 JMP 0x761c09 */
}
__attribute__((noinline)) void fn_00761c07(X86 *RECOMP_CTX c) {
    {   /* 00761c07 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x761c07u; recomp_jump(c, 0x761c09u); return;
}
__attribute__((noinline)) void fn_00761c09(X86 *RECOMP_CTX c) {
    {   /* 00761c09 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 00761c0b MOV dword ptr [ESP + 0x14],ESI */
    {   /* 00761c0f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x761c10u; recomp_jump(c, 0x761c1cu); return; }  /* 00761c10 JE 0x761c1c */
    c->eip = 0x761c10u; recomp_jump(c, 0x761c12u); return;
}
__attribute__((noinline)) void fn_00761c12(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 00761c12 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 00761c15 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761c16 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x761c1cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761c16u; recomp_jump(c, 0x761c1cu); return;
}
__attribute__((noinline)) void fn_00761c1c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00761c1c LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00761c20 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x60u);  /* 00761c21 LEA ECX,dword ptr [EBP + 0x60] */
    {   /* 00761c24 CALL 0x761950 */
        c->r[4] -= 4; wr32(c->r[4], 0x761c29u);
        recomp_call(c, 0x761950u);
    }
    c->eip = 0x761c24u; recomp_jump(c, 0x761c29u); return;
}
__attribute__((noinline)) void fn_00761c29(X86 *RECOMP_CTX c) {
    {   /* 00761c29 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761c2bu; recomp_jump(c, 0x761c43u); return; }  /* 00761c2b JE 0x761c43 */
    c->eip = 0x761c2bu; recomp_jump(c, 0x761c2du); return;
}
__attribute__((noinline)) void fn_00761c2d(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[6] + 0x4u);  /* 00761c2d LEA EDX,dword ptr [ESI + 0x4] */
    {   /* 00761c30 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761c31 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x761c37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761c31u; recomp_jump(c, 0x761c37u); return;
}
__attribute__((noinline)) void fn_00761c37(X86 *RECOMP_CTX c) {
    {   /* 00761c37 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x761c39u; recomp_jump(c, 0x761c43u); return; }  /* 00761c39 JNE 0x761c43 */
    c->eip = 0x761c39u; recomp_jump(c, 0x761c3bu); return;
}
__attribute__((noinline)) void fn_00761c3b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00761c3b MOV EAX,dword ptr [ESI] */
    {   /* 00761c3d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761c3f MOV ECX,ESI */
    {   /* 00761c41 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x761c43u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761c41u; recomp_jump(c, 0x761c43u); return;
}
__attribute__((noinline)) void fn_00761c43(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x208u));  /* 00761c43 MOV EAX,dword ptr [EDI + 0x208] */
    {   /* 00761c49 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00761c4b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x761c4cu; recomp_jump(c, 0x761c52u); return; }  /* 00761c4c JE 0x761c52 */
    c->eip = 0x761c4cu; recomp_jump(c, 0x761c4eu); return;
}
__attribute__((noinline)) void fn_00761c4e(X86 *RECOMP_CTX c) {
    {   /* 00761c4e OR byte ptr [EAX + 0x30],0x33 */
        uint32_t ad_ = (c->r[0] + 0x30u);
        uint32_t r_ = (rd8(ad_) | 0x33u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x761c4eu; recomp_jump(c, 0x761c52u); return;
}
__attribute__((noinline)) void fn_00761c52(X86 *RECOMP_CTX c) {
    {   /* 00761c52 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761c53 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761c54 RET 0x4 */
}
__attribute__((noinline)) void fn_00761c60(X86 *RECOMP_CTX c) {
    {   /* 00761c60 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761c61 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0xcu));  /* 00761c62 MOV EBP,dword ptr [ESP + 0xc] */
    {   /* 00761c66 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761c67 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761c68 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00761c69 MOV ESI,ECX */
    {   /* 00761c6b CALL 0x7a6d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x761c70u);
        recomp_call(c, 0x7a6d70u);
    }
    c->eip = 0x761c6bu; recomp_jump(c, 0x761c70u); return;
}
__attribute__((noinline)) void fn_00761c70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 00761c70 MOV ECX,dword ptr [EBP] */
    c->r[0] = (c->r[4] + 0x14u);  /* 00761c73 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 00761c77 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761c78 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761c79 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x761c7eu);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x761c79u; recomp_jump(c, 0x761c7eu); return;
}
__attribute__((noinline)) void fn_00761c7e(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x5cu)));  /* 00761c7e MOVZX EAX,word ptr [ESI + 0x5c] */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00761c82 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00761c86 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00761c88 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 00761c8a MOV dword ptr [ESP + 0xc],ECX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x761c8eu; recomp_jump(c, 0x761cccu); return; }  /* 00761c8e JBE 0x761ccc */
    c->eip = 0x761c8eu; recomp_jump(c, 0x761c90u); return;
}
__attribute__((noinline)) void fn_00761c90(X86 *RECOMP_CTX c) {
    {   /* 00761c90 CMP EDI,EAX */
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
    {   /* 00761c92 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x761c93u; recomp_jump(c, 0x761cc2u); return; }  /* 00761c93 JAE 0x761cc2 */
    c->eip = 0x761c93u; recomp_jump(c, 0x761c95u); return;
}
__attribute__((noinline)) void fn_00761c95(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x54u));  /* 00761c95 MOV EDX,dword ptr [ESI + 0x54] */
    c->r[3] = rd32((c->r[2] + c->r[7] * 4u));  /* 00761c98 MOV EBX,dword ptr [EDX + EDI*0x4] */
    {   /* 00761c9b TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761c9du; recomp_jump(c, 0x761cc2u); return; }  /* 00761c9d JE 0x761cc2 */
    c->eip = 0x761c9du; recomp_jump(c, 0x761c9fu); return;
}
__attribute__((noinline)) void fn_00761c9f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 00761c9f MOV ECX,dword ptr [EBP] */
    c->r[0] = (c->r[4] + 0x18u);  /* 00761ca2 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 00761ca6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761ca7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761ca8 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x761cadu);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x761ca8u; recomp_jump(c, 0x761cadu); return;
}
__attribute__((noinline)) void fn_00761cad(X86 *RECOMP_CTX c) {
    {   /* 00761cad TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761cafu; recomp_jump(c, 0x761cb8u); return; }  /* 00761caf JE 0x761cb8 */
    c->eip = 0x761cafu; recomp_jump(c, 0x761cb1u); return;
}
__attribute__((noinline)) void fn_00761cb1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00761cb1 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00761cb5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x761cb6u; recomp_jump(c, 0x761cb9u); return;  /* 00761cb6 JMP 0x761cb9 */
}
__attribute__((noinline)) void fn_00761cb8(X86 *RECOMP_CTX c) {
    {   /* 00761cb8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x761cb8u; recomp_jump(c, 0x761cb9u); return;
}
__attribute__((noinline)) void fn_00761cb9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 00761cb9 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 00761cbd CALL 0x761b70 */
        c->r[4] -= 4; wr32(c->r[4], 0x761cc2u);
        recomp_call(c, 0x761b70u);
    }
    c->eip = 0x761cbdu; recomp_jump(c, 0x761cc2u); return;
}
__attribute__((noinline)) void fn_00761cc2(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x5cu)));  /* 00761cc2 MOVZX EAX,word ptr [ESI + 0x5c] */
    {   /* 00761cc6 INC EDI */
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
    {   /* 00761cc7 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x761cc9u; recomp_jump(c, 0x761c95u); return; }  /* 00761cc9 JB 0x761c95 */
    c->eip = 0x761cc9u; recomp_jump(c, 0x761ccbu); return;
}
__attribute__((noinline)) void fn_00761ccb(X86 *RECOMP_CTX c) {
    {   /* 00761ccb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x761ccbu; recomp_jump(c, 0x761cccu); return;
}
__attribute__((noinline)) void fn_00761ccc(X86 *RECOMP_CTX c) {
    {   /* 00761ccc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761ccd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761cce POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00761ccf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761cd0 RET 0x4 */
}
__attribute__((noinline)) void fn_00761ce0(X86 *RECOMP_CTX c) {
    {   /* 00761ce0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 00761ce1 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 00761ce5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761ce6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761ce7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00761ce8 MOV ESI,ECX */
    {   /* 00761cea CALL 0x763720 */
        c->r[4] -= 4; wr32(c->r[4], 0x761cefu);
        recomp_call(c, 0x763720u);
    }
    c->eip = 0x761ceau; recomp_jump(c, 0x761cefu); return;
}
__attribute__((noinline)) void fn_00761cef(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00761cef MOV ECX,EBX */
    {   /* 00761cf1 CALL 0x70d9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761cf6u);
        recomp_call(c, 0x70d9a0u);
    }
    c->eip = 0x761cf1u; recomp_jump(c, 0x761cf6u); return;
}
__attribute__((noinline)) void fn_00761cf6(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00761cf6 MOV EDI,EAX */
    {   /* 00761cf8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761cfau; recomp_jump(c, 0x761d22u); return; }  /* 00761cfa JE 0x761d22 */
    c->eip = 0x761cfau; recomp_jump(c, 0x761cfcu); return;
}
__attribute__((noinline)) void fn_00761cfc(X86 *RECOMP_CTX c) {
    {   /* 00761cfc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x50u);  /* 00761cfd LEA ECX,dword ptr [ESI + 0x50] */
    {   /* 00761d00 CALL 0x75fdf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761d05u);
        recomp_call(c, 0x75fdf0u);
    }
    c->eip = 0x761d00u; recomp_jump(c, 0x761d05u); return;
}
__attribute__((noinline)) void fn_00761d05(X86 *RECOMP_CTX c) {
    {   /* 00761d05 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x761d07u; recomp_jump(c, 0x761d22u); return; }  /* 00761d07 JBE 0x761d22 */
    c->eip = 0x761d07u; recomp_jump(c, 0x761d09u); return;
}
__attribute__((noinline)) void fn_00761d09(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 00761d09 LEA ESP,dword ptr [ESP] */
    c->eip = 0x761d09u; recomp_jump(c, 0x761d10u); return;
}
__attribute__((noinline)) void fn_00761d10(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 00761d10 MOV ECX,EBX */
    {   /* 00761d12 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x761d17u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x761d12u; recomp_jump(c, 0x761d17u); return;
}
__attribute__((noinline)) void fn_00761d17(X86 *RECOMP_CTX c) {
    {   /* 00761d17 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00761d18 MOV ECX,ESI */
    {   /* 00761d1a CALL 0x761b70 */
        c->r[4] -= 4; wr32(c->r[4], 0x761d1fu);
        recomp_call(c, 0x761b70u);
    }
    c->eip = 0x761d1au; recomp_jump(c, 0x761d1fu); return;
}
__attribute__((noinline)) void fn_00761d1f(X86 *RECOMP_CTX c) {
    {   /* 00761d1f DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x761d20u; recomp_jump(c, 0x761d10u); return; }  /* 00761d20 JNE 0x761d10 */
    c->eip = 0x761d20u; recomp_jump(c, 0x761d22u); return;
}
__attribute__((noinline)) void fn_00761d22(X86 *RECOMP_CTX c) {
    {   /* 00761d22 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761d23 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761d24 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761d25 RET 0x4 */
}
__attribute__((noinline)) void fn_00761d30(X86 *RECOMP_CTX c) {
    {   /* 00761d30 SUB ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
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
    {   /* 00761d33 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761d34 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00761d35 MOV EDI,ECX */
    {   /* 00761d37 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x761d3cu);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x761d37u; recomp_jump(c, 0x761d3cu); return;
}
__attribute__((noinline)) void fn_00761d3c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 00761d3c MOV dword ptr [ESP + 0x8],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 00761d40 FILD dword ptr [ESP + 0x8] */
    {   /* 00761d44 FMUL float ptr [EDI + 0x54] */
        double v_ = (double)rdf32((c->r[7] + 0x54u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00761d47 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00761d4d FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00761d51 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x761d56u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x761d51u; recomp_jump(c, 0x761d56u); return;
}
__attribute__((noinline)) void fn_00761d56(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00761d56 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 00761d5a FILD dword ptr [ESP + 0xc] */
    {   /* 00761d5e FMUL float ptr [0xb482c8] */
        double v_ = (double)rdf32(0xb482c8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00761d64 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00761d6a FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 00761d6e FLD float ptr [ESP + 0xc] */
    {   /* 00761d72 FSINCOS */
        double v_ = ST(c, 0);
        fset(c, 0, fx87_exact(c, sin(v_)));
        fpush(c, fx87_exact(c, cos(v_)));
    }
    {   /* 00761d74 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00761d78 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00761d7c FLD float ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 00761d80 MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 00761d84 FMUL float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00761d88 FSTP float ptr [ESI] */
        wrf32(c->r[6], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x8u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 00761d92 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00761d95 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x761d9au);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x761d95u; recomp_jump(c, 0x761d9au); return;
}
__attribute__((noinline)) void fn_00761d9a(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 00761d9a MOV dword ptr [ESP + 0x2c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x2cu)));  /* 00761d9e FILD dword ptr [ESP + 0x2c] */
    {   /* 00761da2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x1cu);  /* 00761da3 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 00761da7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761da8 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00761dae FSUB float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00761db4 FMUL float ptr [EDI + 0x58] */
        double v_ = (double)rdf32((c->r[7] + 0x58u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[7] = rd32((c->r[4] + 0x30u));  /* 00761db7 MOV EDI,dword ptr [ESP + 0x30] */
    c->r[1] = c->r[7];  /* 00761dbb MOV ECX,EDI */
    {   /* 00761dbd FSTP float ptr [ESI + 0x8] */
        wrf32((c->r[6] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00761dc0 CALL 0x5323b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761dc5u);
        recomp_call(c, 0x5323b0u);
    }
    c->eip = 0x761dc0u; recomp_jump(c, 0x761dc5u); return;
}
__attribute__((noinline)) void fn_00761dc5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00761dc5 MOV ECX,dword ptr [EAX] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 00761dc7 MOV dword ptr [ESI],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00761dc9 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 00761dcc MOV dword ptr [ESI + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 00761dcf MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00761dd2 MOV dword ptr [ESI + 0x8],EAX */
    c->r[6] = rd32((c->r[4] + 0x30u));  /* 00761dd5 MOV ESI,dword ptr [ESP + 0x30] */
    {   /* 00761dd9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 00761dda LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00761dde PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00761ddf MOV ECX,EDI */
    {   /* 00761de1 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761de6u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x761de1u; recomp_jump(c, 0x761de6u); return;
}
__attribute__((noinline)) void fn_00761de6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00761de6 MOV EDX,dword ptr [EAX] */
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 00761de8 MOV dword ptr [ESI],EDX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00761dea MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 00761ded MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 00761df0 MOV EDX,dword ptr [EAX + 0x8] */
    {   /* 00761df3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 00761df4 MOV dword ptr [ESI + 0x8],EDX */
    {   /* 00761df7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00761df8 ADD ESP,0x1c */
        uint32_t a_ = c->r[4], b_ = 0x1cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00761dfb RET 0xc */
}
__attribute__((noinline)) void fn_00761e00(X86 *RECOMP_CTX c) {
    c->eip = 0x761e00u; recomp_jump(c, 0x7dbfa0u); return;  /* 00761e00 JMP 0x7dbfa0 */
}
__attribute__((noinline)) void fn_00761e10(X86 *RECOMP_CTX c) {
    c->eip = 0x761e10u; recomp_jump(c, 0x75f5c0u); return;  /* 00761e10 JMP 0x75f5c0 */
}
__attribute__((noinline)) void fn_00761e20(X86 *RECOMP_CTX c) {
    {   /* 00761e20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761e21 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00761e22 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00761e26 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00761e27 MOV ESI,ECX */
    {   /* 00761e29 CALL 0x7dbea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761e2eu);
        recomp_call(c, 0x7dbea0u);
    }
    c->eip = 0x761e29u; recomp_jump(c, 0x761e2eu); return;
}
__attribute__((noinline)) void fn_00761e2e(X86 *RECOMP_CTX c) {
    {   /* 00761e2e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761e30u; recomp_jump(c, 0x761e57u); return; }  /* 00761e30 JE 0x761e57 */
    c->eip = 0x761e30u; recomp_jump(c, 0x761e32u); return;
}
__attribute__((noinline)) void fn_00761e32(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x54u)));  /* 00761e32 FLD float ptr [EDI + 0x54] */
    fpush(c, (double)rdf32((c->r[6] + 0x54u)));  /* 00761e35 FLD float ptr [ESI + 0x54] */
    {   /* 00761e38 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00761e3a FNSTSW AX */
    {   /* 00761e3c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x761e3fu; recomp_jump(c, 0x761e57u); return; }  /* 00761e3f JP 0x761e57 */
    c->eip = 0x761e3fu; recomp_jump(c, 0x761e41u); return;
}
__attribute__((noinline)) void fn_00761e41(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x58u)));  /* 00761e41 FLD float ptr [EDI + 0x58] */
    fpush(c, (double)rdf32((c->r[6] + 0x58u)));  /* 00761e44 FLD float ptr [ESI + 0x58] */
    {   /* 00761e47 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00761e49 FNSTSW AX */
    {   /* 00761e4b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x761e4eu; recomp_jump(c, 0x761e57u); return; }  /* 00761e4e JP 0x761e57 */
    c->eip = 0x761e4eu; recomp_jump(c, 0x761e50u); return;
}
__attribute__((noinline)) void fn_00761e50(X86 *RECOMP_CTX c) {
    {   /* 00761e50 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00761e51 MOV AL,0x1 */
    {   /* 00761e53 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761e54 RET 0x4 */
}
__attribute__((noinline)) void fn_00761e57(X86 *RECOMP_CTX c) {
    {   /* 00761e57 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761e58 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00761e5a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761e5b RET 0x4 */
}
__attribute__((noinline)) void fn_00761e60(X86 *RECOMP_CTX c) {
    c->eip = 0x761e60u; recomp_jump(c, 0x7a6c40u); return;  /* 00761e60 JMP 0x7a6c40 */
}
__attribute__((noinline)) void fn_00761e70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00761e70 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x50u), (uint32_t)(c->r[0]));  /* 00761e74 MOV dword ptr [ECX + 0x50],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761e77 RET 0x4 */
}
__attribute__((noinline)) void fn_00761e80(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb499ccu;  /* 00761e80 MOV EAX,0xb499cc */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00761e85 RET */
}
__attribute__((noinline)) void fn_00761e90(X86 *RECOMP_CTX c) {
    {   /* 00761e90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761e91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761e92 PUSH 0x5c */
        uint32_t v_ = 0x5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00761e94 MOV EDI,ECX */
    {   /* 00761e96 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761e9bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x761e96u; recomp_jump(c, 0x761e9bu); return;
}
__attribute__((noinline)) void fn_00761e9b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00761e9b MOV ESI,EAX */
    {   /* 00761e9d ADD ESP,0x4 */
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
    {   /* 00761ea0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761ea2u; recomp_jump(c, 0x761ec1u); return; }  /* 00761ea2 JE 0x761ec1 */
    c->eip = 0x761ea2u; recomp_jump(c, 0x761ea4u); return;
}
__attribute__((noinline)) void fn_00761ea4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00761ea4 MOV ECX,ESI */
    {   /* 00761ea6 CALL 0x7dbe00 */
        c->r[4] -= 4; wr32(c->r[4], 0x761eabu);
        recomp_call(c, 0x7dbe00u);
    }
    c->eip = 0x761ea6u; recomp_jump(c, 0x761eabu); return;
}
__attribute__((noinline)) void fn_00761eab(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa40fe0u));  /* 00761eab MOV dword ptr [ESI],0xa40fe0 */
    wr32((c->r[6] + 0x54u), (uint32_t)(0x0u));  /* 00761eb1 MOV dword ptr [ESI + 0x54],0x0 */
    wr32((c->r[6] + 0x58u), (uint32_t)(0x0u));  /* 00761eb8 MOV dword ptr [ESI + 0x58],0x0 */
    c->eip = 0x761ebfu; recomp_jump(c, 0x761ec3u); return;  /* 00761ebf JMP 0x761ec3 */
}
__attribute__((noinline)) void fn_00761ec1(X86 *RECOMP_CTX c) {
    {   /* 00761ec1 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x761ec1u; recomp_jump(c, 0x761ec3u); return;
}
__attribute__((noinline)) void fn_00761ec3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00761ec3 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00761ec7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761ec8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00761ec9 MOV ECX,EDI */
    {   /* 00761ecb CALL 0x7dbe30 */
        c->r[4] -= 4; wr32(c->r[4], 0x761ed0u);
        recomp_call(c, 0x7dbe30u);
    }
    c->eip = 0x761ecbu; recomp_jump(c, 0x761ed0u); return;
}
__attribute__((noinline)) void fn_00761ed0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x54u));  /* 00761ed0 MOV ECX,dword ptr [EDI + 0x54] */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[1]));  /* 00761ed3 MOV dword ptr [ESI + 0x54],ECX */
    c->r[2] = rd32((c->r[7] + 0x58u));  /* 00761ed6 MOV EDX,dword ptr [EDI + 0x58] */
    {   /* 00761ed9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[2]));  /* 00761eda MOV dword ptr [ESI + 0x58],EDX */
    c->r[0] = c->r[6];  /* 00761edd MOV EAX,ESI */
    {   /* 00761edf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761ee0 RET 0x4 */
}
__attribute__((noinline)) void fn_00761ef0(X86 *RECOMP_CTX c) {
    {   /* 00761ef0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761ef1 PUSH 0x5c */
        uint32_t v_ = 0x5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761ef3 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x761ef8u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x761ef3u; recomp_jump(c, 0x761ef8u); return;
}
__attribute__((noinline)) void fn_00761ef8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00761ef8 MOV ESI,EAX */
    {   /* 00761efa ADD ESP,0x4 */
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
    {   /* 00761efd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x761effu; recomp_jump(c, 0x761f20u); return; }  /* 00761eff JE 0x761f20 */
    c->eip = 0x761effu; recomp_jump(c, 0x761f01u); return;
}
__attribute__((noinline)) void fn_00761f01(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00761f01 MOV ECX,ESI */
    {   /* 00761f03 CALL 0x7dbe00 */
        c->r[4] -= 4; wr32(c->r[4], 0x761f08u);
        recomp_call(c, 0x7dbe00u);
    }
    c->eip = 0x761f03u; recomp_jump(c, 0x761f08u); return;
}
__attribute__((noinline)) void fn_00761f08(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa40fe0u));  /* 00761f08 MOV dword ptr [ESI],0xa40fe0 */
    wr32((c->r[6] + 0x54u), (uint32_t)(0x0u));  /* 00761f0e MOV dword ptr [ESI + 0x54],0x0 */
    wr32((c->r[6] + 0x58u), (uint32_t)(0x0u));  /* 00761f15 MOV dword ptr [ESI + 0x58],0x0 */
    c->r[0] = c->r[6];  /* 00761f1c MOV EAX,ESI */
    {   /* 00761f1e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00761f1f RET */
}
__attribute__((noinline)) void fn_00761f20(X86 *RECOMP_CTX c) {
    {   /* 00761f20 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00761f22 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00761f23 RET */
}
__attribute__((noinline)) void fn_00761f30(X86 *RECOMP_CTX c) {
    {   /* 00761f30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761f31 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00761f32 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00761f36 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00761f37 MOV ESI,ECX */
    {   /* 00761f39 CALL 0x7dbe40 */
        c->r[4] -= 4; wr32(c->r[4], 0x761f3eu);
        recomp_call(c, 0x7dbe40u);
    }
    c->eip = 0x761f39u; recomp_jump(c, 0x761f3eu); return;
}
__attribute__((noinline)) void fn_00761f3e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 00761f3e MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00761f44 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 00761f46 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00761f4a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761f4b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x54u);  /* 00761f4d LEA EDX,dword ptr [ESI + 0x54] */
    {   /* 00761f50 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761f51 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 00761f52 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 00761f5a CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x761f5du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761f5au; recomp_jump(c, 0x761f5du); return;
}
__attribute__((noinline)) void fn_00761f5d(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x21cu));  /* 00761f5d MOV EDI,dword ptr [EDI + 0x21c] */
    {   /* 00761f63 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 00761f65 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 00761f69 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761f6a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761f6c ADD ESI,0x58 */
        uint32_t a_ = c->r[6], b_ = 0x58u;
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
    {   /* 00761f6f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761f70 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 00761f71 MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 00761f79 CALL dword ptr [EDI + 0x4] */
        uint32_t t_ = rd32((c->r[7] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x761f7cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761f79u; recomp_jump(c, 0x761f7cu); return;
}
__attribute__((noinline)) void fn_00761f7c(X86 *RECOMP_CTX c) {
    {   /* 00761f7c ADD ESP,0x28 */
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
    {   /* 00761f7f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761f80 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761f81 RET 0x4 */
}
__attribute__((noinline)) void fn_00761f90(X86 *RECOMP_CTX c) {
    {   /* 00761f90 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761f91 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00761f92 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00761f96 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00761f97 MOV ESI,ECX */
    {   /* 00761f99 CALL 0x7dbe80 */
        c->r[4] -= 4; wr32(c->r[4], 0x761f9eu);
        recomp_call(c, 0x7dbe80u);
    }
    c->eip = 0x761f99u; recomp_jump(c, 0x761f9eu); return;
}
__attribute__((noinline)) void fn_00761f9e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 00761f9e MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 00761fa4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 00761fa6 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 00761faa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761fab PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x54u);  /* 00761fad LEA EDX,dword ptr [ESI + 0x54] */
    {   /* 00761fb0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761fb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 00761fb2 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 00761fba CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x761fbdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761fbau; recomp_jump(c, 0x761fbdu); return;
}
__attribute__((noinline)) void fn_00761fbd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x220u));  /* 00761fbd MOV EDI,dword ptr [EDI + 0x220] */
    {   /* 00761fc3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 00761fc5 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 00761fc9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761fca PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761fcc ADD ESI,0x58 */
        uint32_t a_ = c->r[6], b_ = 0x58u;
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
    {   /* 00761fcf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761fd0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 00761fd1 MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 00761fd9 CALL dword ptr [EDI + 0x8] */
        uint32_t t_ = rd32((c->r[7] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x761fdcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x761fd9u; recomp_jump(c, 0x761fdcu); return;
}
__attribute__((noinline)) void fn_00761fdc(X86 *RECOMP_CTX c) {
    {   /* 00761fdc ADD ESP,0x28 */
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
    {   /* 00761fdf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00761fe0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00761fe1 RET 0x4 */
}
__attribute__((noinline)) void fn_00761ff0(X86 *RECOMP_CTX c) {
    {   /* 00761ff0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761ff1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00761ff2 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 00761ff6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00761ff7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 00761ff8 MOV EBX,ECX */
    {   /* 00761ffa CALL 0x7dc000 */
        c->r[4] -= 4; wr32(c->r[4], 0x761fffu);
        recomp_call(c, 0x7dc000u);
    }
    c->eip = 0x761ffau; recomp_jump(c, 0x761fffu); return;
}
__attribute__((noinline)) void fn_00761fff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb499ccu);  /* 00761fff MOV EAX,dword ptr [0xb499cc] */
    {   /* 00762004 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762005 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x76200au);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x762005u; recomp_jump(c, 0x76200au); return;
}
__attribute__((noinline)) void fn_0076200a(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0076200a MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0076200e MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00762012 ADD ESP,0x4 */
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
    {   /* 00762015 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00762017 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x76201bu; recomp_jump(c, 0x76202bu); return; }  /* 0076201b JB 0x76202b */
    c->eip = 0x76201bu; recomp_jump(c, 0x76201du); return;
}
__attribute__((noinline)) void fn_0076201d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0076201d MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00762021 ADD EDX,EDI */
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
    {   /* 00762023 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00762024 MOV ECX,ESI */
    {   /* 00762026 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x76202bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x762026u; recomp_jump(c, 0x76202bu); return;
}
__attribute__((noinline)) void fn_0076202b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0076202b LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0076202f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762030 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00762031 MOV ECX,ESI */
    {   /* 00762033 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762038u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x762033u; recomp_jump(c, 0x762038u); return;
}
__attribute__((noinline)) void fn_00762038(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x54u));  /* 00762038 MOV ECX,dword ptr [EBX + 0x54] */
    {   /* 0076203b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076203c PUSH 0xa40a3c */
        uint32_t v_ = 0xa40a3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762041 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762046u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x762041u; recomp_jump(c, 0x762046u); return;
}
__attribute__((noinline)) void fn_00762046(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00762046 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0076204a MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0076204e ADD ESP,0x8 */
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
    {   /* 00762051 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00762053 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x762057u; recomp_jump(c, 0x762067u); return; }  /* 00762057 JB 0x762067 */
    c->eip = 0x762057u; recomp_jump(c, 0x762059u); return;
}
__attribute__((noinline)) void fn_00762059(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00762059 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0076205d ADD EAX,EDI */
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
    {   /* 0076205f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00762060 MOV ECX,ESI */
    {   /* 00762062 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x762067u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x762062u; recomp_jump(c, 0x762067u); return;
}
__attribute__((noinline)) void fn_00762067(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00762067 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0076206b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076206c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0076206d MOV ECX,ESI */
    {   /* 0076206f CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762074u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x76206fu; recomp_jump(c, 0x762074u); return;
}
__attribute__((noinline)) void fn_00762074(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x58u));  /* 00762074 MOV EDX,dword ptr [EBX + 0x58] */
    {   /* 00762077 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762078 PUSH 0xa3b710 */
        uint32_t v_ = 0xa3b710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076207d CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762082u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x76207du; recomp_jump(c, 0x762082u); return;
}
__attribute__((noinline)) void fn_00762082(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00762082 MOVZX EDI,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00762086 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0076208a MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 0076208e ADD ESP,0x8 */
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
    {   /* 00762091 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x762093u; recomp_jump(c, 0x7620a3u); return; }  /* 00762093 JB 0x7620a3 */
    c->eip = 0x762093u; recomp_jump(c, 0x762095u); return;
}
__attribute__((noinline)) void fn_00762095(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00762095 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00762099 ADD ECX,EDI */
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
    {   /* 0076209b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0076209c MOV ECX,ESI */
    {   /* 0076209e CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7620a3u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x76209eu; recomp_jump(c, 0x7620a3u); return;
}
__attribute__((noinline)) void fn_007620a3(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 007620a3 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 007620a7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007620a8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007620a9 MOV ECX,ESI */
    {   /* 007620ab CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7620b0u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7620abu; recomp_jump(c, 0x7620b0u); return;
}
__attribute__((noinline)) void fn_007620b0(X86 *RECOMP_CTX c) {
    {   /* 007620b0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007620b1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007620b2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007620b3 RET 0x4 */
}
__attribute__((noinline)) void fn_007620c0(X86 *RECOMP_CTX c) {
    {   /* 007620c0 SUB ESP,0x24 */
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
    {   /* 007620c3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007620c4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007620c5 MOV ESI,ECX */
    {   /* 007620c7 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x7620ccu);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x7620c7u; recomp_jump(c, 0x7620ccu); return;
}
__attribute__((noinline)) void fn_007620cc(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007620cc MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 007620d0 FILD dword ptr [ESP + 0xc] */
    {   /* 007620d4 FMUL float ptr [ESI + 0x54] */
        double v_ = (double)rdf32((c->r[6] + 0x54u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007620d7 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007620dd FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007620e1 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x7620e6u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x7620e1u; recomp_jump(c, 0x7620e6u); return;
}
__attribute__((noinline)) void fn_007620e6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 007620e6 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 007620ea FILD dword ptr [ESP + 0xc] */
    {   /* 007620ee FMUL float ptr [0xb482c8] */
        double v_ = (double)rdf32(0xb482c8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007620f4 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007620fa FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007620fe CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x762103u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x7620feu; recomp_jump(c, 0x762103u); return;
}
__attribute__((noinline)) void fn_00762103(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 00762103 MOV dword ptr [ESP + 0xc],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0xcu)));  /* 00762107 FILD dword ptr [ESP + 0xc] */
    {   /* 0076210b FMUL float ptr [0xb482c8] */
        double v_ = (double)rdf32(0xb482c8u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00762111 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00762117 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 0076211b FLD float ptr [ESP + 0x10] */
    {   /* 0076211f FSINCOS */
        double v_ = ST(c, 0);
        fset(c, 0, fx87_exact(c, sin(v_)));
        fpush(c, fx87_exact(c, cos(v_)));
    }
    {   /* 00762121 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00762125 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 00762129 FLD float ptr [ESP + 0x14] */
    {   /* 0076212d FSINCOS */
        double v_ = ST(c, 0);
        fset(c, 0, fx87_exact(c, sin(v_)));
        fpush(c, fx87_exact(c, cos(v_)));
    }
    {   /* 0076212f FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 00762133 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x18u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[6] = rd32((c->r[4] + 0x34u));  /* 0076213f MOV ESI,dword ptr [ESP + 0x34] */
    c->r[7] = rd32((c->r[4] + 0x30u));  /* 00762143 MOV EDI,dword ptr [ESP + 0x30] */
    {   /* 00762147 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762148 FMUL float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 0076214c LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 00762150 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00762151 MOV ECX,EDI */
    {   /* 00762153 FSTP float ptr [ESI] */
        wrf32(c->r[6], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x14u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x24u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0076215d FMUL float ptr [ESP + 0x10] */
        double v_ = (double)rdf32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 00762161 FSTP float ptr [ESI + 0x4] */
        wrf32((c->r[6] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x18u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x10u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0076216c FSTP float ptr [ESI + 0x8] */
        wrf32((c->r[6] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0076216f CALL 0x5323b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762174u);
        recomp_call(c, 0x5323b0u);
    }
    c->eip = 0x76216fu; recomp_jump(c, 0x762174u); return;
}
__attribute__((noinline)) void fn_00762174(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00762174 MOV ECX,dword ptr [EAX] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 00762176 MOV dword ptr [ESI],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00762178 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0076217b MOV dword ptr [ESI + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0076217e MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 00762181 MOV dword ptr [ESI + 0x8],EAX */
    c->r[6] = rd32((c->r[4] + 0x38u));  /* 00762184 MOV ESI,dword ptr [ESP + 0x38] */
    {   /* 00762188 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 00762189 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 0076218d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0076218e MOV ECX,EDI */
    {   /* 00762190 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762195u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x762190u; recomp_jump(c, 0x762195u); return;
}
__attribute__((noinline)) void fn_00762195(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00762195 MOV EDX,dword ptr [EAX] */
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 00762197 MOV dword ptr [ESI],EDX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00762199 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0076219c MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0076219f MOV EDX,dword ptr [EAX + 0x8] */
    {   /* 007621a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 007621a3 MOV dword ptr [ESI + 0x8],EDX */
    {   /* 007621a6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007621a7 ADD ESP,0x24 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 007621aa RET 0xc */
}
__attribute__((noinline)) void fn_007621b0(X86 *RECOMP_CTX c) {
    c->eip = 0x7621b0u; recomp_jump(c, 0x7dbe60u); return;  /* 007621b0 JMP 0x7dbe60 */
}
__attribute__((noinline)) void fn_007621c0(X86 *RECOMP_CTX c) {
    {   /* 007621c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007621c1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007621c2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007621c6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007621c7 MOV ESI,ECX */
    {   /* 007621c9 CALL 0x7dbea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7621ceu);
        recomp_call(c, 0x7dbea0u);
    }
    c->eip = 0x7621c9u; recomp_jump(c, 0x7621ceu); return;
}
__attribute__((noinline)) void fn_007621ce(X86 *RECOMP_CTX c) {
    {   /* 007621ce TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7621d0u; recomp_jump(c, 0x7621e1u); return; }  /* 007621d0 JE 0x7621e1 */
    c->eip = 0x7621d0u; recomp_jump(c, 0x7621d2u); return;
}
__attribute__((noinline)) void fn_007621d2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x54u)));  /* 007621d2 FLD float ptr [EDI + 0x54] */
    fpush(c, (double)rdf32((c->r[6] + 0x54u)));  /* 007621d5 FLD float ptr [ESI + 0x54] */
    {   /* 007621d8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007621da FNSTSW AX */
    {   /* 007621dc TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x7621dfu; recomp_jump(c, 0x7621e8u); return; }  /* 007621df JNP 0x7621e8 */
    c->eip = 0x7621dfu; recomp_jump(c, 0x7621e1u); return;
}
__attribute__((noinline)) void fn_007621e1(X86 *RECOMP_CTX c) {
    {   /* 007621e1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007621e2 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007621e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007621e5 RET 0x4 */
}
__attribute__((noinline)) void fn_007621e8(X86 *RECOMP_CTX c) {
    {   /* 007621e8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007621e9 MOV AL,0x1 */
    {   /* 007621eb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007621ec RET 0x4 */
}
__attribute__((noinline)) void fn_007621f0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb49a30u;  /* 007621f0 MOV EAX,0xb49a30 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007621f5 RET */
}
__attribute__((noinline)) void fn_00762200(X86 *RECOMP_CTX c) {
    {   /* 00762200 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762201 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762202 PUSH 0x58 */
        uint32_t v_ = 0x58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00762204 MOV EDI,ECX */
    {   /* 00762206 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76220bu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x762206u; recomp_jump(c, 0x76220bu); return;
}
__attribute__((noinline)) void fn_0076220b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0076220b MOV ESI,EAX */
    {   /* 0076220d ADD ESP,0x4 */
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
    {   /* 00762210 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x762212u; recomp_jump(c, 0x76222au); return; }  /* 00762212 JE 0x76222a */
    c->eip = 0x762212u; recomp_jump(c, 0x762214u); return;
}
__attribute__((noinline)) void fn_00762214(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00762214 MOV ECX,ESI */
    {   /* 00762216 CALL 0x7dbe00 */
        c->r[4] -= 4; wr32(c->r[4], 0x76221bu);
        recomp_call(c, 0x7dbe00u);
    }
    c->eip = 0x762216u; recomp_jump(c, 0x76221bu); return;
}
__attribute__((noinline)) void fn_0076221b(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa41050u));  /* 0076221b MOV dword ptr [ESI],0xa41050 */
    wr32((c->r[6] + 0x54u), (uint32_t)(0x0u));  /* 00762221 MOV dword ptr [ESI + 0x54],0x0 */
    c->eip = 0x762228u; recomp_jump(c, 0x76222cu); return;  /* 00762228 JMP 0x76222c */
}
__attribute__((noinline)) void fn_0076222a(X86 *RECOMP_CTX c) {
    {   /* 0076222a XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x76222au; recomp_jump(c, 0x76222cu); return;
}
__attribute__((noinline)) void fn_0076222c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0076222c MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00762230 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762231 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00762232 MOV ECX,EDI */
    {   /* 00762234 CALL 0x7dbe30 */
        c->r[4] -= 4; wr32(c->r[4], 0x762239u);
        recomp_call(c, 0x7dbe30u);
    }
    c->eip = 0x762234u; recomp_jump(c, 0x762239u); return;
}
__attribute__((noinline)) void fn_00762239(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x54u));  /* 00762239 MOV ECX,dword ptr [EDI + 0x54] */
    {   /* 0076223c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[1]));  /* 0076223d MOV dword ptr [ESI + 0x54],ECX */
    c->r[0] = c->r[6];  /* 00762240 MOV EAX,ESI */
    {   /* 00762242 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00762243 RET 0x4 */
}
__attribute__((noinline)) void fn_00762250(X86 *RECOMP_CTX c) {
    {   /* 00762250 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762251 PUSH 0x58 */
        uint32_t v_ = 0x58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762253 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762258u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x762253u; recomp_jump(c, 0x762258u); return;
}
__attribute__((noinline)) void fn_00762258(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00762258 MOV ESI,EAX */
    {   /* 0076225a ADD ESP,0x4 */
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
    {   /* 0076225d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76225fu; recomp_jump(c, 0x762279u); return; }  /* 0076225f JE 0x762279 */
    c->eip = 0x76225fu; recomp_jump(c, 0x762261u); return;
}
__attribute__((noinline)) void fn_00762261(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00762261 MOV ECX,ESI */
    {   /* 00762263 CALL 0x7dbe00 */
        c->r[4] -= 4; wr32(c->r[4], 0x762268u);
        recomp_call(c, 0x7dbe00u);
    }
    c->eip = 0x762263u; recomp_jump(c, 0x762268u); return;
}
__attribute__((noinline)) void fn_00762268(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa41050u));  /* 00762268 MOV dword ptr [ESI],0xa41050 */
    wr32((c->r[6] + 0x54u), (uint32_t)(0x0u));  /* 0076226e MOV dword ptr [ESI + 0x54],0x0 */
    c->r[0] = c->r[6];  /* 00762275 MOV EAX,ESI */
    {   /* 00762277 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00762278 RET */
}
__attribute__((noinline)) void fn_00762279(X86 *RECOMP_CTX c) {
    {   /* 00762279 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0076227b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0076227c RET */
}
__attribute__((noinline)) void fn_00762280(X86 *RECOMP_CTX c) {
    {   /* 00762280 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762281 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00762282 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00762286 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00762287 MOV ESI,ECX */
    {   /* 00762289 CALL 0x7dbe40 */
        c->r[4] -= 4; wr32(c->r[4], 0x76228eu);
        recomp_call(c, 0x7dbe40u);
    }
    c->eip = 0x762289u; recomp_jump(c, 0x76228eu); return;
}
__attribute__((noinline)) void fn_0076228e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 0076228e MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00762294 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 00762296 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0076229a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076229b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076229d ADD ESI,0x54 */
        uint32_t a_ = c->r[6], b_ = 0x54u;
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
    {   /* 007622a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007622a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 007622a2 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 007622aa CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7622adu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7622aau; recomp_jump(c, 0x7622adu); return;
}
__attribute__((noinline)) void fn_007622ad(X86 *RECOMP_CTX c) {
    {   /* 007622ad ADD ESP,0x14 */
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
    {   /* 007622b0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007622b1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007622b2 RET 0x4 */
}
__attribute__((noinline)) void fn_007622c0(X86 *RECOMP_CTX c) {
    {   /* 007622c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007622c1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007622c2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007622c6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007622c7 MOV ESI,ECX */
    {   /* 007622c9 CALL 0x7dbe80 */
        c->r[4] -= 4; wr32(c->r[4], 0x7622ceu);
        recomp_call(c, 0x7dbe80u);
    }
    c->eip = 0x7622c9u; recomp_jump(c, 0x7622ceu); return;
}
__attribute__((noinline)) void fn_007622ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 007622ce MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 007622d4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 007622d6 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 007622da PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007622db PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007622dd ADD ESI,0x54 */
        uint32_t a_ = c->r[6], b_ = 0x54u;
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
    {   /* 007622e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007622e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 007622e2 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 007622ea CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7622edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7622eau; recomp_jump(c, 0x7622edu); return;
}
__attribute__((noinline)) void fn_007622ed(X86 *RECOMP_CTX c) {
    {   /* 007622ed ADD ESP,0x14 */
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
    {   /* 007622f0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007622f1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007622f2 RET 0x4 */
}
__attribute__((noinline)) void fn_00762300(X86 *RECOMP_CTX c) {
    {   /* 00762300 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762301 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00762302 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 00762306 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762307 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 00762308 MOV EBX,ECX */
    {   /* 0076230a CALL 0x7dc000 */
        c->r[4] -= 4; wr32(c->r[4], 0x76230fu);
        recomp_call(c, 0x7dc000u);
    }
    c->eip = 0x76230au; recomp_jump(c, 0x76230fu); return;
}
__attribute__((noinline)) void fn_0076230f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49a30u);  /* 0076230f MOV EAX,dword ptr [0xb49a30] */
    {   /* 00762314 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762315 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x76231au);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x762315u; recomp_jump(c, 0x76231au); return;
}
__attribute__((noinline)) void fn_0076231a(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0076231a MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0076231e MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00762322 ADD ESP,0x4 */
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
    {   /* 00762325 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00762327 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x76232bu; recomp_jump(c, 0x76233bu); return; }  /* 0076232b JB 0x76233b */
    c->eip = 0x76232bu; recomp_jump(c, 0x76232du); return;
}
__attribute__((noinline)) void fn_0076232d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0076232d MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00762331 ADD EDX,EDI */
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
    {   /* 00762333 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00762334 MOV ECX,ESI */
    {   /* 00762336 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x76233bu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x762336u; recomp_jump(c, 0x76233bu); return;
}
__attribute__((noinline)) void fn_0076233b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0076233b LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0076233f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762340 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00762341 MOV ECX,ESI */
    {   /* 00762343 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762348u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x762343u; recomp_jump(c, 0x762348u); return;
}
__attribute__((noinline)) void fn_00762348(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x54u));  /* 00762348 MOV ECX,dword ptr [EBX + 0x54] */
    {   /* 0076234b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076234c PUSH 0xa40a3c */
        uint32_t v_ = 0xa40a3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762351 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762356u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x762351u; recomp_jump(c, 0x762356u); return;
}
__attribute__((noinline)) void fn_00762356(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00762356 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0076235a MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 0076235e ADD ESP,0x8 */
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
    {   /* 00762361 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00762363 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x762367u; recomp_jump(c, 0x762377u); return; }  /* 00762367 JB 0x762377 */
    c->eip = 0x762367u; recomp_jump(c, 0x762369u); return;
}
__attribute__((noinline)) void fn_00762369(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00762369 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 0076236d ADD EAX,EDI */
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
    {   /* 0076236f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00762370 MOV ECX,ESI */
    {   /* 00762372 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x762377u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x762372u; recomp_jump(c, 0x762377u); return;
}
__attribute__((noinline)) void fn_00762377(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 00762377 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0076237b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076237c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0076237d MOV ECX,ESI */
    {   /* 0076237f CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762384u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x76237fu; recomp_jump(c, 0x762384u); return;
}
__attribute__((noinline)) void fn_00762384(X86 *RECOMP_CTX c) {
    {   /* 00762384 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00762385 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00762386 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00762387 RET 0x4 */
}
__attribute__((noinline)) void fn_00762390(X86 *RECOMP_CTX c) {
    {   /* 00762390 SUB ESP,0x18 */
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
    {   /* 00762393 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762394 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00762395 MOV ESI,ECX */
    {   /* 00762397 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x76239cu);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x762397u; recomp_jump(c, 0x76239cu); return;
}
__attribute__((noinline)) void fn_0076239c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0076239c MOV dword ptr [ESP + 0x8],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 007623a0 FILD dword ptr [ESP + 0x8] */
    {   /* 007623a4 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007623aa FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007623ae CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x7623b3u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x7623aeu; recomp_jump(c, 0x7623b3u); return;
}
__attribute__((noinline)) void fn_007623b3(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 007623b3 MOV dword ptr [ESP + 0x8],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 007623b7 FILD dword ptr [ESP + 0x8] */
    {   /* 007623bb FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007623c1 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007623c5 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x7623cau);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x7623c5u; recomp_jump(c, 0x7623cau); return;
}
__attribute__((noinline)) void fn_007623ca(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 007623ca MOV dword ptr [ESP + 0x8],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 007623ce FILD dword ptr [ESP + 0x8] */
    c->r[7] = rd32((c->r[4] + 0x24u));  /* 007623d2 MOV EDI,dword ptr [ESP + 0x24] */
    {   /* 007623d6 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007623dc FSUB float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007623e2 FMUL float ptr [ESI + 0x5c] */
        double v_ = (double)rdf32((c->r[6] + 0x5cu));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 007623e5 FLD float ptr [ESP + 0xc] */
    {   /* 007623e9 FSUB float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007623ef FMUL float ptr [ESI + 0x54] */
        double v_ = (double)rdf32((c->r[6] + 0x54u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007623f2 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 007623f6 MOV ECX,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 007623fa FLD float ptr [ESP + 0x10] */
    {   /* 007623fe FSUB float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 00762404 FMUL float ptr [ESI + 0x58] */
        double v_ = (double)rdf32((c->r[6] + 0x58u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[6] = rd32((c->r[4] + 0x28u));  /* 00762407 MOV ESI,dword ptr [ESP + 0x28] */
    c->r[0] = c->r[6];  /* 0076240b MOV EAX,ESI */
    {   /* 0076240d FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00762411 MOV EDX,dword ptr [ESP + 0x18] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 00762415 MOV dword ptr [EAX],ECX */
    {   /* 00762417 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0076241b MOV ECX,dword ptr [ESP + 0x1c] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0076241f MOV dword ptr [EAX + 0x4],EDX */
    {   /* 00762422 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x18u);  /* 00762423 LEA EDX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 00762427 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0076242a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0076242b MOV ECX,EDI */
    {   /* 0076242d CALL 0x5323b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762432u);
        recomp_call(c, 0x5323b0u);
    }
    c->eip = 0x76242du; recomp_jump(c, 0x762432u); return;
}
__attribute__((noinline)) void fn_00762432(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 00762432 MOV ECX,dword ptr [EAX] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 00762434 MOV dword ptr [ESI],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 00762436 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 00762439 MOV dword ptr [ESI + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0076243c MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0076243f MOV dword ptr [ESI + 0x8],EAX */
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 00762442 MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 00762446 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x18u);  /* 00762447 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0076244b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0076244c MOV ECX,EDI */
    {   /* 0076244e CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762453u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x76244eu; recomp_jump(c, 0x762453u); return;
}
__attribute__((noinline)) void fn_00762453(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00762453 MOV EDX,dword ptr [EAX] */
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 00762455 MOV dword ptr [ESI],EDX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 00762457 MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0076245a MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0076245d MOV EDX,dword ptr [EAX + 0x8] */
    {   /* 00762460 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 00762461 MOV dword ptr [ESI + 0x8],EDX */
    {   /* 00762464 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00762465 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00762468 RET 0xc */
}
__attribute__((noinline)) void fn_00762470(X86 *RECOMP_CTX c) {
    {   /* 00762470 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762471 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00762472 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00762476 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00762477 MOV ESI,ECX */
    {   /* 00762479 CALL 0x7dbea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76247eu);
        recomp_call(c, 0x7dbea0u);
    }
    c->eip = 0x762479u; recomp_jump(c, 0x76247eu); return;
}
__attribute__((noinline)) void fn_0076247e(X86 *RECOMP_CTX c) {
    {   /* 0076247e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x762480u; recomp_jump(c, 0x7624b6u); return; }  /* 00762480 JE 0x7624b6 */
    c->eip = 0x762480u; recomp_jump(c, 0x762482u); return;
}
__attribute__((noinline)) void fn_00762482(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x54u)));  /* 00762482 FLD float ptr [EDI + 0x54] */
    fpush(c, (double)rdf32((c->r[6] + 0x54u)));  /* 00762485 FLD float ptr [ESI + 0x54] */
    {   /* 00762488 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0076248a FNSTSW AX */
    {   /* 0076248c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x76248fu; recomp_jump(c, 0x7624b6u); return; }  /* 0076248f JP 0x7624b6 */
    c->eip = 0x76248fu; recomp_jump(c, 0x762491u); return;
}
__attribute__((noinline)) void fn_00762491(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x58u)));  /* 00762491 FLD float ptr [EDI + 0x58] */
    fpush(c, (double)rdf32((c->r[6] + 0x58u)));  /* 00762494 FLD float ptr [ESI + 0x58] */
    {   /* 00762497 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00762499 FNSTSW AX */
    {   /* 0076249b TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x76249eu; recomp_jump(c, 0x7624b6u); return; }  /* 0076249e JP 0x7624b6 */
    c->eip = 0x76249eu; recomp_jump(c, 0x7624a0u); return;
}
__attribute__((noinline)) void fn_007624a0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x5cu)));  /* 007624a0 FLD float ptr [EDI + 0x5c] */
    fpush(c, (double)rdf32((c->r[6] + 0x5cu)));  /* 007624a3 FLD float ptr [ESI + 0x5c] */
    {   /* 007624a6 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007624a8 FNSTSW AX */
    {   /* 007624aa TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7624adu; recomp_jump(c, 0x7624b6u); return; }  /* 007624ad JP 0x7624b6 */
    c->eip = 0x7624adu; recomp_jump(c, 0x7624afu); return;
}
__attribute__((noinline)) void fn_007624af(X86 *RECOMP_CTX c) {
    {   /* 007624af POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007624b0 MOV AL,0x1 */
    {   /* 007624b2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007624b3 RET 0x4 */
}
__attribute__((noinline)) void fn_007624b6(X86 *RECOMP_CTX c) {
    {   /* 007624b6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007624b7 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007624b9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007624ba RET 0x4 */
}
__attribute__((noinline)) void fn_007624c0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb49a94u;  /* 007624c0 MOV EAX,0xb49a94 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007624c5 RET */
}
__attribute__((noinline)) void fn_007624d0(X86 *RECOMP_CTX c) {
    {   /* 007624d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007624d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007624d2 PUSH 0x60 */
        uint32_t v_ = 0x60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007624d4 MOV EDI,ECX */
    {   /* 007624d6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7624dbu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7624d6u; recomp_jump(c, 0x7624dbu); return;
}
__attribute__((noinline)) void fn_007624db(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007624db MOV ESI,EAX */
    {   /* 007624dd ADD ESP,0x4 */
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
    {   /* 007624e0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7624e2u; recomp_jump(c, 0x762508u); return; }  /* 007624e2 JE 0x762508 */
    c->eip = 0x7624e2u; recomp_jump(c, 0x7624e4u); return;
}
__attribute__((noinline)) void fn_007624e4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 007624e4 MOV ECX,ESI */
    {   /* 007624e6 CALL 0x7dbe00 */
        c->r[4] -= 4; wr32(c->r[4], 0x7624ebu);
        recomp_call(c, 0x7dbe00u);
    }
    c->eip = 0x7624e6u; recomp_jump(c, 0x7624ebu); return;
}
__attribute__((noinline)) void fn_007624eb(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa410c0u));  /* 007624eb MOV dword ptr [ESI],0xa410c0 */
    wr32((c->r[6] + 0x54u), (uint32_t)(0x0u));  /* 007624f1 MOV dword ptr [ESI + 0x54],0x0 */
    wr32((c->r[6] + 0x58u), (uint32_t)(0x0u));  /* 007624f8 MOV dword ptr [ESI + 0x58],0x0 */
    wr32((c->r[6] + 0x5cu), (uint32_t)(0x0u));  /* 007624ff MOV dword ptr [ESI + 0x5c],0x0 */
    c->eip = 0x762506u; recomp_jump(c, 0x76250au); return;  /* 00762506 JMP 0x76250a */
}
__attribute__((noinline)) void fn_00762508(X86 *RECOMP_CTX c) {
    {   /* 00762508 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x762508u; recomp_jump(c, 0x76250au); return;
}
__attribute__((noinline)) void fn_0076250a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0076250a MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0076250e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076250f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00762510 MOV ECX,EDI */
    {   /* 00762512 CALL 0x7dbe30 */
        c->r[4] -= 4; wr32(c->r[4], 0x762517u);
        recomp_call(c, 0x7dbe30u);
    }
    c->eip = 0x762512u; recomp_jump(c, 0x762517u); return;
}
__attribute__((noinline)) void fn_00762517(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x54u));  /* 00762517 MOV ECX,dword ptr [EDI + 0x54] */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[1]));  /* 0076251a MOV dword ptr [ESI + 0x54],ECX */
    c->r[2] = rd32((c->r[7] + 0x58u));  /* 0076251d MOV EDX,dword ptr [EDI + 0x58] */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[2]));  /* 00762520 MOV dword ptr [ESI + 0x58],EDX */
    c->r[0] = rd32((c->r[7] + 0x5cu));  /* 00762523 MOV EAX,dword ptr [EDI + 0x5c] */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 00762526 MOV dword ptr [ESI + 0x5c],EAX */
    {   /* 00762529 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0076252a MOV EAX,ESI */
    {   /* 0076252c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0076252d RET 0x4 */
}
__attribute__((noinline)) void fn_00762530(X86 *RECOMP_CTX c) {
    {   /* 00762530 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762531 PUSH 0x60 */
        uint32_t v_ = 0x60u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762533 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762538u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x762533u; recomp_jump(c, 0x762538u); return;
}
__attribute__((noinline)) void fn_00762538(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00762538 MOV ESI,EAX */
    {   /* 0076253a ADD ESP,0x4 */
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
    {   /* 0076253d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x76253fu; recomp_jump(c, 0x762567u); return; }  /* 0076253f JE 0x762567 */
    c->eip = 0x76253fu; recomp_jump(c, 0x762541u); return;
}
__attribute__((noinline)) void fn_00762541(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00762541 MOV ECX,ESI */
    {   /* 00762543 CALL 0x7dbe00 */
        c->r[4] -= 4; wr32(c->r[4], 0x762548u);
        recomp_call(c, 0x7dbe00u);
    }
    c->eip = 0x762543u; recomp_jump(c, 0x762548u); return;
}
__attribute__((noinline)) void fn_00762548(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa410c0u));  /* 00762548 MOV dword ptr [ESI],0xa410c0 */
    wr32((c->r[6] + 0x54u), (uint32_t)(0x0u));  /* 0076254e MOV dword ptr [ESI + 0x54],0x0 */
    wr32((c->r[6] + 0x58u), (uint32_t)(0x0u));  /* 00762555 MOV dword ptr [ESI + 0x58],0x0 */
    wr32((c->r[6] + 0x5cu), (uint32_t)(0x0u));  /* 0076255c MOV dword ptr [ESI + 0x5c],0x0 */
    c->r[0] = c->r[6];  /* 00762563 MOV EAX,ESI */
    {   /* 00762565 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00762566 RET */
}
__attribute__((noinline)) void fn_00762567(X86 *RECOMP_CTX c) {
    {   /* 00762567 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00762569 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0076256a RET */
}
__attribute__((noinline)) void fn_00762570(X86 *RECOMP_CTX c) {
    {   /* 00762570 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762571 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 00762572 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 00762576 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00762577 MOV ESI,ECX */
    {   /* 00762579 CALL 0x7dbe40 */
        c->r[4] -= 4; wr32(c->r[4], 0x76257eu);
        recomp_call(c, 0x7dbe40u);
    }
    c->eip = 0x762579u; recomp_jump(c, 0x76257eu); return;
}
__attribute__((noinline)) void fn_0076257e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 0076257e MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 00762584 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 00762586 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0076258a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076258b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x54u);  /* 0076258d LEA EDX,dword ptr [ESI + 0x54] */
    {   /* 00762590 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762591 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 00762592 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 0076259a CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x76259du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x76259au; recomp_jump(c, 0x76259du); return;
}
__attribute__((noinline)) void fn_0076259d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x21cu));  /* 0076259d MOV EAX,dword ptr [EDI + 0x21c] */
    {   /* 007625a3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 007625a5 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 007625a9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007625aa PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x58u);  /* 007625ac LEA EDX,dword ptr [ESI + 0x58] */
    {   /* 007625af PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007625b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 007625b1 MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 007625b9 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7625bcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7625b9u; recomp_jump(c, 0x7625bcu); return;
}
__attribute__((noinline)) void fn_007625bc(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x21cu));  /* 007625bc MOV EDI,dword ptr [EDI + 0x21c] */
    {   /* 007625c2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x38u);  /* 007625c4 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 007625c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007625c9 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007625cb ADD ESI,0x5c */
        uint32_t a_ = c->r[6], b_ = 0x5cu;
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
    {   /* 007625ce PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007625cf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x4u));  /* 007625d0 MOV dword ptr [ESP + 0x48],0x4 */
    {   /* 007625d8 CALL dword ptr [EDI + 0x4] */
        uint32_t t_ = rd32((c->r[7] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x7625dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7625d8u; recomp_jump(c, 0x7625dbu); return;
}
__attribute__((noinline)) void fn_007625db(X86 *RECOMP_CTX c) {
    {   /* 007625db ADD ESP,0x3c */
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
    {   /* 007625de POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007625df POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007625e0 RET 0x4 */
}
__attribute__((noinline)) void fn_007625f0(X86 *RECOMP_CTX c) {
    {   /* 007625f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007625f1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007625f2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007625f6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007625f7 MOV ESI,ECX */
    {   /* 007625f9 CALL 0x7dbe80 */
        c->r[4] -= 4; wr32(c->r[4], 0x7625feu);
        recomp_call(c, 0x7dbe80u);
    }
    c->eip = 0x7625f9u; recomp_jump(c, 0x7625feu); return;
}
__attribute__((noinline)) void fn_007625fe(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 007625fe MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 00762604 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 00762606 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0076260a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076260b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x54u);  /* 0076260d LEA EDX,dword ptr [ESI + 0x54] */
    {   /* 00762610 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762611 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x4u));  /* 00762612 MOV dword ptr [ESP + 0x20],0x4 */
    {   /* 0076261a CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x76261du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x76261au; recomp_jump(c, 0x76261du); return;
}
__attribute__((noinline)) void fn_0076261d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x220u));  /* 0076261d MOV EAX,dword ptr [EDI + 0x220] */
    {   /* 00762623 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x24u);  /* 00762625 LEA ECX,dword ptr [ESP + 0x24] */
    {   /* 00762629 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076262a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x58u);  /* 0076262c LEA EDX,dword ptr [ESI + 0x58] */
    {   /* 0076262f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762630 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(0x4u));  /* 00762631 MOV dword ptr [ESP + 0x34],0x4 */
    {   /* 00762639 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x76263cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x762639u; recomp_jump(c, 0x76263cu); return;
}
__attribute__((noinline)) void fn_0076263c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x220u));  /* 0076263c MOV EDI,dword ptr [EDI + 0x220] */
    {   /* 00762642 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x38u);  /* 00762644 LEA EAX,dword ptr [ESP + 0x38] */
    {   /* 00762648 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762649 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076264b ADD ESI,0x5c */
        uint32_t a_ = c->r[6], b_ = 0x5cu;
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
    {   /* 0076264e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0076264f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x4u));  /* 00762650 MOV dword ptr [ESP + 0x48],0x4 */
    {   /* 00762658 CALL dword ptr [EDI + 0x8] */
        uint32_t t_ = rd32((c->r[7] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x76265bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x762658u; recomp_jump(c, 0x76265bu); return;
}
__attribute__((noinline)) void fn_0076265b(X86 *RECOMP_CTX c) {
    {   /* 0076265b ADD ESP,0x3c */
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
    {   /* 0076265e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0076265f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00762660 RET 0x4 */
}
__attribute__((noinline)) void fn_00762670(X86 *RECOMP_CTX c) {
    {   /* 00762670 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762671 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 00762672 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 00762676 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762677 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 00762678 MOV EDI,ECX */
    {   /* 0076267a CALL 0x7dc000 */
        c->r[4] -= 4; wr32(c->r[4], 0x76267fu);
        recomp_call(c, 0x7dc000u);
    }
    c->eip = 0x76267au; recomp_jump(c, 0x76267fu); return;
}
__attribute__((noinline)) void fn_0076267f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb49a94u);  /* 0076267f MOV EAX,dword ptr [0xb49a94] */
    {   /* 00762684 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762685 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x76268au);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x762685u; recomp_jump(c, 0x76268au); return;
}
__attribute__((noinline)) void fn_0076268a(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0076268a MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0076268e MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00762692 ADD ESP,0x4 */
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
    {   /* 00762695 CMP EBX,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00762697 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x76269bu; recomp_jump(c, 0x7626abu); return; }  /* 0076269b JB 0x7626ab */
    c->eip = 0x76269bu; recomp_jump(c, 0x76269du); return;
}
__attribute__((noinline)) void fn_0076269d(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 0076269d MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007626a1 ADD EDX,EBX */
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
    {   /* 007626a3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007626a4 MOV ECX,ESI */
    {   /* 007626a6 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7626abu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7626a6u; recomp_jump(c, 0x7626abu); return;
}
__attribute__((noinline)) void fn_007626ab(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 007626ab LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 007626af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007626b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007626b1 MOV ECX,ESI */
    {   /* 007626b3 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7626b8u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7626b3u; recomp_jump(c, 0x7626b8u); return;
}
__attribute__((noinline)) void fn_007626b8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x54u));  /* 007626b8 MOV ECX,dword ptr [EDI + 0x54] */
    {   /* 007626bb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007626bc PUSH 0xa3b718 */
        uint32_t v_ = 0xa3b718u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007626c1 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7626c6u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x7626c1u; recomp_jump(c, 0x7626c6u); return;
}
__attribute__((noinline)) void fn_007626c6(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007626c6 MOVZX EBX,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007626ca MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 007626ce ADD ESP,0x8 */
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
    {   /* 007626d1 CMP EBX,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007626d3 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x7626d7u; recomp_jump(c, 0x7626e7u); return; }  /* 007626d7 JB 0x7626e7 */
    c->eip = 0x7626d7u; recomp_jump(c, 0x7626d9u); return;
}
__attribute__((noinline)) void fn_007626d9(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007626d9 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 007626dd ADD EAX,EBX */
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
    {   /* 007626df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007626e0 MOV ECX,ESI */
    {   /* 007626e2 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7626e7u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7626e2u; recomp_jump(c, 0x7626e7u); return;
}
__attribute__((noinline)) void fn_007626e7(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 007626e7 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 007626eb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007626ec PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007626ed MOV ECX,ESI */
    {   /* 007626ef CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7626f4u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7626efu; recomp_jump(c, 0x7626f4u); return;
}
__attribute__((noinline)) void fn_007626f4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x58u));  /* 007626f4 MOV EDX,dword ptr [EDI + 0x58] */
    {   /* 007626f7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007626f8 PUSH 0xa3b710 */
        uint32_t v_ = 0xa3b710u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007626fd CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762702u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x7626fdu; recomp_jump(c, 0x762702u); return;
}
__attribute__((noinline)) void fn_00762702(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 00762702 MOVZX EBX,word ptr [ESI + 0xa] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 00762706 MOV dword ptr [ESP + 0x18],EAX */
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 0076270a MOVZX EAX,word ptr [ESI + 0x8] */
    {   /* 0076270e ADD ESP,0x8 */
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
    {   /* 00762711 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x762713u; recomp_jump(c, 0x762723u); return; }  /* 00762713 JB 0x762723 */
    c->eip = 0x762713u; recomp_jump(c, 0x762715u); return;
}
__attribute__((noinline)) void fn_00762715(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00762715 MOVZX ECX,word ptr [ESI + 0xe] */
    {   /* 00762719 ADD ECX,EBX */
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
    {   /* 0076271b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0076271c MOV ECX,ESI */
    {   /* 0076271e CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x762723u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x76271eu; recomp_jump(c, 0x762723u); return;
}
__attribute__((noinline)) void fn_00762723(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 00762723 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 00762727 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762728 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00762729 MOV ECX,ESI */
    {   /* 0076272b CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x762730u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x76272bu; recomp_jump(c, 0x762730u); return;
}
__attribute__((noinline)) void fn_00762730(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x5cu));  /* 00762730 MOV EAX,dword ptr [EDI + 0x5c] */
    {   /* 00762733 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762734 PUSH 0xa4112c */
        uint32_t v_ = 0xa4112cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762739 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76273eu);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x762739u; recomp_jump(c, 0x76273eu); return;
}
__attribute__((noinline)) void fn_0076273e(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 0076273e MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 00762742 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 00762746 ADD ESP,0x8 */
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
    {   /* 00762749 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0076274b MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x76274fu; recomp_jump(c, 0x76275fu); return; }  /* 0076274f JB 0x76275f */
    c->eip = 0x76274fu; recomp_jump(c, 0x762751u); return;
}
__attribute__((noinline)) void fn_00762751(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 00762751 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 00762755 ADD EDX,EDI */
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
    {   /* 00762757 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00762758 MOV ECX,ESI */
    {   /* 0076275a CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x76275fu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x76275au; recomp_jump(c, 0x76275fu); return;
}
__attribute__((noinline)) void fn_0076275f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 0076275f LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 00762763 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00762764 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00762765 MOV ECX,ESI */
    {   /* 00762767 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x76276cu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x762767u; recomp_jump(c, 0x76276cu); return;
}
__attribute__((noinline)) void fn_0076276c(X86 *RECOMP_CTX c) {
    {   /* 0076276c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0076276d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0076276e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0076276f RET 0x4 */
}
bool unit_00760040(X86* c, uint32_t va) {
    switch (va) {
    case 0x760040: fn_00760040(c); return true;
    case 0x76004e: fn_0076004e(c); return true;
    case 0x760071: fn_00760071(c); return true;
    case 0x760074: fn_00760074(c); return true;
    case 0x760084: fn_00760084(c); return true;
    case 0x760095: fn_00760095(c); return true;
    case 0x76009b: fn_0076009b(c); return true;
    case 0x7600ad: fn_007600ad(c); return true;
    case 0x7600b1: fn_007600b1(c); return true;
    case 0x7600b7: fn_007600b7(c); return true;
    case 0x7600bb: fn_007600bb(c); return true;
    case 0x7600bf: fn_007600bf(c); return true;
    case 0x7600cc: fn_007600cc(c); return true;
    case 0x7600d0: fn_007600d0(c); return true;
    case 0x7600da: fn_007600da(c); return true;
    case 0x7600de: fn_007600de(c); return true;
    case 0x7600e2: fn_007600e2(c); return true;
    case 0x7600ea: fn_007600ea(c); return true;
    case 0x7600f2: fn_007600f2(c); return true;
    case 0x7600fc: fn_007600fc(c); return true;
    case 0x760110: fn_00760110(c); return true;
    case 0x76011e: fn_0076011e(c); return true;
    case 0x760141: fn_00760141(c); return true;
    case 0x760144: fn_00760144(c); return true;
    case 0x760154: fn_00760154(c); return true;
    case 0x760165: fn_00760165(c); return true;
    case 0x76016b: fn_0076016b(c); return true;
    case 0x76017d: fn_0076017d(c); return true;
    case 0x760181: fn_00760181(c); return true;
    case 0x760187: fn_00760187(c); return true;
    case 0x76018b: fn_0076018b(c); return true;
    case 0x76018f: fn_0076018f(c); return true;
    case 0x76019c: fn_0076019c(c); return true;
    case 0x7601a0: fn_007601a0(c); return true;
    case 0x7601aa: fn_007601aa(c); return true;
    case 0x7601ae: fn_007601ae(c); return true;
    case 0x7601b2: fn_007601b2(c); return true;
    case 0x7601ba: fn_007601ba(c); return true;
    case 0x7601c2: fn_007601c2(c); return true;
    case 0x7601cc: fn_007601cc(c); return true;
    case 0x7601e0: fn_007601e0(c); return true;
    case 0x7601ea: fn_007601ea(c); return true;
    case 0x760214: fn_00760214(c); return true;
    case 0x76021b: fn_0076021b(c); return true;
    case 0x760233: fn_00760233(c); return true;
    case 0x760235: fn_00760235(c); return true;
    case 0x760237: fn_00760237(c); return true;
    case 0x760280: fn_00760280(c); return true;
    case 0x760290: fn_00760290(c); return true;
    case 0x7602ab: fn_007602ab(c); return true;
    case 0x7602c1: fn_007602c1(c); return true;
    case 0x7602cc: fn_007602cc(c); return true;
    case 0x76030c: fn_0076030c(c); return true;
    case 0x760319: fn_00760319(c); return true;
    case 0x76036f: fn_0076036f(c); return true;
    case 0x76037d: fn_0076037d(c); return true;
    case 0x760390: fn_00760390(c); return true;
    case 0x7603a7: fn_007603a7(c); return true;
    case 0x7603ae: fn_007603ae(c); return true;
    case 0x7603b6: fn_007603b6(c); return true;
    case 0x7603c1: fn_007603c1(c); return true;
    case 0x7603c9: fn_007603c9(c); return true;
    case 0x7603d1: fn_007603d1(c); return true;
    case 0x7603ec: fn_007603ec(c); return true;
    case 0x7603f9: fn_007603f9(c); return true;
    case 0x760402: fn_00760402(c); return true;
    case 0x760407: fn_00760407(c); return true;
    case 0x76040c: fn_0076040c(c); return true;
    case 0x76040e: fn_0076040e(c); return true;
    case 0x760414: fn_00760414(c); return true;
    case 0x760419: fn_00760419(c); return true;
    case 0x760424: fn_00760424(c); return true;
    case 0x76042b: fn_0076042b(c); return true;
    case 0x760435: fn_00760435(c); return true;
    case 0x760447: fn_00760447(c); return true;
    case 0x76044e: fn_0076044e(c); return true;
    case 0x760452: fn_00760452(c); return true;
    case 0x760459: fn_00760459(c); return true;
    case 0x760460: fn_00760460(c); return true;
    case 0x76046c: fn_0076046c(c); return true;
    case 0x76047b: fn_0076047b(c); return true;
    case 0x76049a: fn_0076049a(c); return true;
    case 0x7604a3: fn_007604a3(c); return true;
    case 0x7604b3: fn_007604b3(c); return true;
    case 0x760563: fn_00760563(c); return true;
    case 0x76056b: fn_0076056b(c); return true;
    case 0x7605e1: fn_007605e1(c); return true;
    case 0x76063a: fn_0076063a(c); return true;
    case 0x760648: fn_00760648(c); return true;
    case 0x760671: fn_00760671(c); return true;
    case 0x7606d1: fn_007606d1(c); return true;
    case 0x7606dd: fn_007606dd(c); return true;
    case 0x7606f0: fn_007606f0(c); return true;
    case 0x760703: fn_00760703(c); return true;
    case 0x76070a: fn_0076070a(c); return true;
    case 0x760712: fn_00760712(c); return true;
    case 0x76071e: fn_0076071e(c); return true;
    case 0x760729: fn_00760729(c); return true;
    case 0x760737: fn_00760737(c); return true;
    case 0x76074e: fn_0076074e(c); return true;
    case 0x760755: fn_00760755(c); return true;
    case 0x760757: fn_00760757(c); return true;
    case 0x760767: fn_00760767(c); return true;
    case 0x760787: fn_00760787(c); return true;
    case 0x760791: fn_00760791(c); return true;
    case 0x76079d: fn_0076079d(c); return true;
    case 0x7607b2: fn_007607b2(c); return true;
    case 0x7607d7: fn_007607d7(c); return true;
    case 0x7607e4: fn_007607e4(c); return true;
    case 0x7607eb: fn_007607eb(c); return true;
    case 0x760803: fn_00760803(c); return true;
    case 0x760818: fn_00760818(c); return true;
    case 0x760822: fn_00760822(c); return true;
    case 0x76082e: fn_0076082e(c); return true;
    case 0x760840: fn_00760840(c); return true;
    case 0x760853: fn_00760853(c); return true;
    case 0x76085b: fn_0076085b(c); return true;
    case 0x760863: fn_00760863(c); return true;
    case 0x76086f: fn_0076086f(c); return true;
    case 0x76087a: fn_0076087a(c); return true;
    case 0x760888: fn_00760888(c); return true;
    case 0x76089f: fn_0076089f(c); return true;
    case 0x7608a6: fn_007608a6(c); return true;
    case 0x7608a8: fn_007608a8(c); return true;
    case 0x7608ba: fn_007608ba(c); return true;
    case 0x7608d3: fn_007608d3(c); return true;
    case 0x7608dd: fn_007608dd(c); return true;
    case 0x7608ea: fn_007608ea(c); return true;
    case 0x760903: fn_00760903(c); return true;
    case 0x76090a: fn_0076090a(c); return true;
    case 0x76090c: fn_0076090c(c); return true;
    case 0x760916: fn_00760916(c); return true;
    case 0x760922: fn_00760922(c); return true;
    case 0x760929: fn_00760929(c); return true;
    case 0x760944: fn_00760944(c); return true;
    case 0x760958: fn_00760958(c); return true;
    case 0x76097b: fn_0076097b(c); return true;
    case 0x760994: fn_00760994(c); return true;
    case 0x7609ad: fn_007609ad(c); return true;
    case 0x7609fe: fn_007609fe(c); return true;
    case 0x760a2d: fn_00760a2d(c); return true;
    case 0x760a7e: fn_00760a7e(c); return true;
    case 0x760a88: fn_00760a88(c); return true;
    case 0x760a92: fn_00760a92(c); return true;
    case 0x760ab0: fn_00760ab0(c); return true;
    case 0x760ac5: fn_00760ac5(c); return true;
    case 0x760acf: fn_00760acf(c); return true;
    case 0x760b1c: fn_00760b1c(c); return true;
    case 0x760b34: fn_00760b34(c); return true;
    case 0x760b39: fn_00760b39(c); return true;
    case 0x760b55: fn_00760b55(c); return true;
    case 0x760ba5: fn_00760ba5(c); return true;
    case 0x760baf: fn_00760baf(c); return true;
    case 0x760bbb: fn_00760bbb(c); return true;
    case 0x760bd0: fn_00760bd0(c); return true;
    case 0x760be3: fn_00760be3(c); return true;
    case 0x760bea: fn_00760bea(c); return true;
    case 0x760bf2: fn_00760bf2(c); return true;
    case 0x760bfe: fn_00760bfe(c); return true;
    case 0x760c09: fn_00760c09(c); return true;
    case 0x760c17: fn_00760c17(c); return true;
    case 0x760c2e: fn_00760c2e(c); return true;
    case 0x760c35: fn_00760c35(c); return true;
    case 0x760c37: fn_00760c37(c); return true;
    case 0x760c49: fn_00760c49(c); return true;
    case 0x760c5c: fn_00760c5c(c); return true;
    case 0x760c66: fn_00760c66(c); return true;
    case 0x760c73: fn_00760c73(c); return true;
    case 0x760c8c: fn_00760c8c(c); return true;
    case 0x760c93: fn_00760c93(c); return true;
    case 0x760c95: fn_00760c95(c); return true;
    case 0x760ca3: fn_00760ca3(c); return true;
    case 0x760caf: fn_00760caf(c); return true;
    case 0x760cb6: fn_00760cb6(c); return true;
    case 0x760cc9: fn_00760cc9(c); return true;
    case 0x760ce0: fn_00760ce0(c); return true;
    case 0x760ce9: fn_00760ce9(c); return true;
    case 0x760cf4: fn_00760cf4(c); return true;
    case 0x760cf7: fn_00760cf7(c); return true;
    case 0x760cf9: fn_00760cf9(c); return true;
    case 0x760cfb: fn_00760cfb(c); return true;
    case 0x760cff: fn_00760cff(c); return true;
    case 0x760d1c: fn_00760d1c(c); return true;
    case 0x760d35: fn_00760d35(c); return true;
    case 0x760d6c: fn_00760d6c(c); return true;
    case 0x760d91: fn_00760d91(c); return true;
    case 0x760dc8: fn_00760dc8(c); return true;
    case 0x760dd2: fn_00760dd2(c); return true;
    case 0x760ddc: fn_00760ddc(c); return true;
    case 0x760df4: fn_00760df4(c); return true;
    case 0x760e09: fn_00760e09(c); return true;
    case 0x760e0f: fn_00760e0f(c); return true;
    case 0x760e38: fn_00760e38(c); return true;
    case 0x760e8a: fn_00760e8a(c); return true;
    case 0x760e94: fn_00760e94(c); return true;
    case 0x760ea0: fn_00760ea0(c); return true;
    case 0x760eb0: fn_00760eb0(c); return true;
    case 0x760ebb: fn_00760ebb(c); return true;
    case 0x760ec2: fn_00760ec2(c); return true;
    case 0x760ec9: fn_00760ec9(c); return true;
    case 0x760ecf: fn_00760ecf(c); return true;
    case 0x760ed2: fn_00760ed2(c); return true;
    case 0x760ee0: fn_00760ee0(c); return true;
    case 0x760eea: fn_00760eea(c); return true;
    case 0x760ef1: fn_00760ef1(c); return true;
    case 0x760ef8: fn_00760ef8(c); return true;
    case 0x760f00: fn_00760f00(c); return true;
    case 0x760f0f: fn_00760f0f(c); return true;
    case 0x760f16: fn_00760f16(c); return true;
    case 0x760f36: fn_00760f36(c); return true;
    case 0x760f5d: fn_00760f5d(c); return true;
    case 0x760f70: fn_00760f70(c); return true;
    case 0x760f80: fn_00760f80(c); return true;
    case 0x760f90: fn_00760f90(c); return true;
    case 0x760fb8: fn_00760fb8(c); return true;
    case 0x760fc5: fn_00760fc5(c); return true;
    case 0x760fd3: fn_00760fd3(c); return true;
    case 0x760fdc: fn_00760fdc(c); return true;
    case 0x760ffb: fn_00760ffb(c); return true;
    case 0x76101a: fn_0076101a(c); return true;
    case 0x761026: fn_00761026(c); return true;
    case 0x761030: fn_00761030(c); return true;
    case 0x76103b: fn_0076103b(c); return true;
    case 0x761043: fn_00761043(c); return true;
    case 0x76104a: fn_0076104a(c); return true;
    case 0x761051: fn_00761051(c); return true;
    case 0x761057: fn_00761057(c); return true;
    case 0x76105a: fn_0076105a(c); return true;
    case 0x761060: fn_00761060(c); return true;
    case 0x761077: fn_00761077(c); return true;
    case 0x76107e: fn_0076107e(c); return true;
    case 0x761086: fn_00761086(c); return true;
    case 0x761092: fn_00761092(c); return true;
    case 0x76109a: fn_0076109a(c); return true;
    case 0x7610a4: fn_007610a4(c); return true;
    case 0x7610a7: fn_007610a7(c); return true;
    case 0x7610b0: fn_007610b0(c); return true;
    case 0x7610cb: fn_007610cb(c); return true;
    case 0x7610df: fn_007610df(c); return true;
    case 0x7610e4: fn_007610e4(c); return true;
    case 0x7610e9: fn_007610e9(c); return true;
    case 0x7610ee: fn_007610ee(c); return true;
    case 0x7610f0: fn_007610f0(c); return true;
    case 0x7610fe: fn_007610fe(c); return true;
    case 0x76110e: fn_0076110e(c); return true;
    case 0x76111a: fn_0076111a(c); return true;
    case 0x7611fc: fn_007611fc(c); return true;
    case 0x761204: fn_00761204(c); return true;
    case 0x7612a6: fn_007612a6(c); return true;
    case 0x761303: fn_00761303(c); return true;
    case 0x76130d: fn_0076130d(c); return true;
    case 0x76135a: fn_0076135a(c); return true;
    case 0x761395: fn_00761395(c); return true;
    case 0x761421: fn_00761421(c); return true;
    case 0x76142f: fn_0076142f(c); return true;
    case 0x76143b: fn_0076143b(c); return true;
    case 0x761442: fn_00761442(c); return true;
    case 0x761446: fn_00761446(c); return true;
    case 0x76144d: fn_0076144d(c); return true;
    case 0x761454: fn_00761454(c); return true;
    case 0x76145e: fn_0076145e(c); return true;
    case 0x761470: fn_00761470(c); return true;
    case 0x761480: fn_00761480(c); return true;
    case 0x76148e: fn_0076148e(c); return true;
    case 0x761495: fn_00761495(c); return true;
    case 0x76149c: fn_0076149c(c); return true;
    case 0x7614a0: fn_007614a0(c); return true;
    case 0x7614a2: fn_007614a2(c); return true;
    case 0x7614af: fn_007614af(c); return true;
    case 0x7614bc: fn_007614bc(c); return true;
    case 0x7614f0: fn_007614f0(c); return true;
    case 0x761504: fn_00761504(c); return true;
    case 0x76150f: fn_0076150f(c); return true;
    case 0x761522: fn_00761522(c); return true;
    case 0x761530: fn_00761530(c); return true;
    case 0x76153e: fn_0076153e(c); return true;
    case 0x76154c: fn_0076154c(c); return true;
    case 0x761550: fn_00761550(c); return true;
    case 0x76155a: fn_0076155a(c); return true;
    case 0x761568: fn_00761568(c); return true;
    case 0x761579: fn_00761579(c); return true;
    case 0x761587: fn_00761587(c); return true;
    case 0x76158f: fn_0076158f(c); return true;
    case 0x76159a: fn_0076159a(c); return true;
    case 0x7615a0: fn_007615a0(c); return true;
    case 0x7615a4: fn_007615a4(c); return true;
    case 0x7615ad: fn_007615ad(c); return true;
    case 0x7615b3: fn_007615b3(c); return true;
    case 0x7615bc: fn_007615bc(c); return true;
    case 0x7615c0: fn_007615c0(c); return true;
    case 0x7615ca: fn_007615ca(c); return true;
    case 0x7615d7: fn_007615d7(c); return true;
    case 0x7615df: fn_007615df(c); return true;
    case 0x7615e6: fn_007615e6(c); return true;
    case 0x7615ed: fn_007615ed(c); return true;
    case 0x7615f4: fn_007615f4(c); return true;
    case 0x7615fb: fn_007615fb(c); return true;
    case 0x761602: fn_00761602(c); return true;
    case 0x761607: fn_00761607(c); return true;
    case 0x761611: fn_00761611(c); return true;
    case 0x761624: fn_00761624(c); return true;
    case 0x761632: fn_00761632(c); return true;
    case 0x76163f: fn_0076163f(c); return true;
    case 0x761641: fn_00761641(c); return true;
    case 0x761650: fn_00761650(c); return true;
    case 0x761661: fn_00761661(c); return true;
    case 0x76166f: fn_0076166f(c); return true;
    case 0x761677: fn_00761677(c); return true;
    case 0x761682: fn_00761682(c); return true;
    case 0x761688: fn_00761688(c); return true;
    case 0x76168c: fn_0076168c(c); return true;
    case 0x761695: fn_00761695(c); return true;
    case 0x76169b: fn_0076169b(c); return true;
    case 0x7616a4: fn_007616a4(c); return true;
    case 0x7616a8: fn_007616a8(c); return true;
    case 0x7616b2: fn_007616b2(c); return true;
    case 0x7616ba: fn_007616ba(c); return true;
    case 0x7616bd: fn_007616bd(c); return true;
    case 0x7616c0: fn_007616c0(c); return true;
    case 0x7616c7: fn_007616c7(c); return true;
    case 0x7616ce: fn_007616ce(c); return true;
    case 0x7616d5: fn_007616d5(c); return true;
    case 0x7616da: fn_007616da(c); return true;
    case 0x7616e4: fn_007616e4(c); return true;
    case 0x7616f7: fn_007616f7(c); return true;
    case 0x761705: fn_00761705(c); return true;
    case 0x761712: fn_00761712(c); return true;
    case 0x761720: fn_00761720(c); return true;
    case 0x761731: fn_00761731(c); return true;
    case 0x76173f: fn_0076173f(c); return true;
    case 0x761747: fn_00761747(c); return true;
    case 0x761752: fn_00761752(c); return true;
    case 0x761758: fn_00761758(c); return true;
    case 0x76175c: fn_0076175c(c); return true;
    case 0x761765: fn_00761765(c); return true;
    case 0x76176b: fn_0076176b(c); return true;
    case 0x761774: fn_00761774(c); return true;
    case 0x761778: fn_00761778(c); return true;
    case 0x761790: fn_00761790(c); return true;
    case 0x7617a1: fn_007617a1(c); return true;
    case 0x7617af: fn_007617af(c); return true;
    case 0x7617b7: fn_007617b7(c); return true;
    case 0x7617c2: fn_007617c2(c); return true;
    case 0x7617c8: fn_007617c8(c); return true;
    case 0x7617cc: fn_007617cc(c); return true;
    case 0x7617d5: fn_007617d5(c); return true;
    case 0x7617db: fn_007617db(c); return true;
    case 0x7617e4: fn_007617e4(c); return true;
    case 0x7617e8: fn_007617e8(c); return true;
    case 0x7617ff: fn_007617ff(c); return true;
    case 0x761811: fn_00761811(c); return true;
    case 0x76181f: fn_0076181f(c); return true;
    case 0x761827: fn_00761827(c); return true;
    case 0x761832: fn_00761832(c); return true;
    case 0x761843: fn_00761843(c); return true;
    case 0x761847: fn_00761847(c); return true;
    case 0x761850: fn_00761850(c); return true;
    case 0x761860: fn_00761860(c); return true;
    case 0x761869: fn_00761869(c); return true;
    case 0x76186d: fn_0076186d(c); return true;
    case 0x761890: fn_00761890(c); return true;
    case 0x7618a4: fn_007618a4(c); return true;
    case 0x7618ae: fn_007618ae(c); return true;
    case 0x7618bb: fn_007618bb(c); return true;
    case 0x7618c0: fn_007618c0(c); return true;
    case 0x7618ce: fn_007618ce(c); return true;
    case 0x7618d5: fn_007618d5(c); return true;
    case 0x7618e0: fn_007618e0(c); return true;
    case 0x7618ee: fn_007618ee(c); return true;
    case 0x7618f7: fn_007618f7(c); return true;
    case 0x761900: fn_00761900(c); return true;
    case 0x76190a: fn_0076190a(c); return true;
    case 0x76190e: fn_0076190e(c); return true;
    case 0x761918: fn_00761918(c); return true;
    case 0x76191c: fn_0076191c(c); return true;
    case 0x761920: fn_00761920(c); return true;
    case 0x761928: fn_00761928(c); return true;
    case 0x761935: fn_00761935(c); return true;
    case 0x76193f: fn_0076193f(c); return true;
    case 0x761950: fn_00761950(c); return true;
    case 0x761964: fn_00761964(c); return true;
    case 0x76196e: fn_0076196e(c); return true;
    case 0x76197b: fn_0076197b(c); return true;
    case 0x761980: fn_00761980(c); return true;
    case 0x76198e: fn_0076198e(c); return true;
    case 0x761995: fn_00761995(c); return true;
    case 0x7619a0: fn_007619a0(c); return true;
    case 0x7619ae: fn_007619ae(c); return true;
    case 0x7619b7: fn_007619b7(c); return true;
    case 0x7619c0: fn_007619c0(c); return true;
    case 0x7619ca: fn_007619ca(c); return true;
    case 0x7619ce: fn_007619ce(c); return true;
    case 0x7619d8: fn_007619d8(c); return true;
    case 0x7619dc: fn_007619dc(c); return true;
    case 0x7619e0: fn_007619e0(c); return true;
    case 0x7619e8: fn_007619e8(c); return true;
    case 0x7619f5: fn_007619f5(c); return true;
    case 0x7619ff: fn_007619ff(c); return true;
    case 0x761a10: fn_00761a10(c); return true;
    case 0x761a21: fn_00761a21(c); return true;
    case 0x761a26: fn_00761a26(c); return true;
    case 0x761a3a: fn_00761a3a(c); return true;
    case 0x761a40: fn_00761a40(c); return true;
    case 0x761a4d: fn_00761a4d(c); return true;
    case 0x761a51: fn_00761a51(c); return true;
    case 0x761a54: fn_00761a54(c); return true;
    case 0x761a60: fn_00761a60(c); return true;
    case 0x761a6e: fn_00761a6e(c); return true;
    case 0x761a7e: fn_00761a7e(c); return true;
    case 0x761a86: fn_00761a86(c); return true;
    case 0x761a88: fn_00761a88(c); return true;
    case 0x761a8c: fn_00761a8c(c); return true;
    case 0x761a90: fn_00761a90(c); return true;
    case 0x761a97: fn_00761a97(c); return true;
    case 0x761a9f: fn_00761a9f(c); return true;
    case 0x761aa8: fn_00761aa8(c); return true;
    case 0x761aaf: fn_00761aaf(c); return true;
    case 0x761ab3: fn_00761ab3(c); return true;
    case 0x761ac6: fn_00761ac6(c); return true;
    case 0x761ace: fn_00761ace(c); return true;
    case 0x761ae0: fn_00761ae0(c); return true;
    case 0x761ae8: fn_00761ae8(c); return true;
    case 0x761aec: fn_00761aec(c); return true;
    case 0x761aff: fn_00761aff(c); return true;
    case 0x761b07: fn_00761b07(c); return true;
    case 0x761b19: fn_00761b19(c); return true;
    case 0x761b21: fn_00761b21(c); return true;
    case 0x761b25: fn_00761b25(c); return true;
    case 0x761b38: fn_00761b38(c); return true;
    case 0x761b40: fn_00761b40(c); return true;
    case 0x761b52: fn_00761b52(c); return true;
    case 0x761b54: fn_00761b54(c); return true;
    case 0x761b70: fn_00761b70(c); return true;
    case 0x761b80: fn_00761b80(c); return true;
    case 0x761b8f: fn_00761b8f(c); return true;
    case 0x761b9c: fn_00761b9c(c); return true;
    case 0x761ba3: fn_00761ba3(c); return true;
    case 0x761ba7: fn_00761ba7(c); return true;
    case 0x761baf: fn_00761baf(c); return true;
    case 0x761bbc: fn_00761bbc(c); return true;
    case 0x761bc4: fn_00761bc4(c); return true;
    case 0x761bcb: fn_00761bcb(c); return true;
    case 0x761bcf: fn_00761bcf(c); return true;
    case 0x761bd6: fn_00761bd6(c); return true;
    case 0x761be1: fn_00761be1(c); return true;
    case 0x761be3: fn_00761be3(c); return true;
    case 0x761bee: fn_00761bee(c); return true;
    case 0x761bf0: fn_00761bf0(c); return true;
    case 0x761bf5: fn_00761bf5(c); return true;
    case 0x761bf8: fn_00761bf8(c); return true;
    case 0x761bfc: fn_00761bfc(c); return true;
    case 0x761c03: fn_00761c03(c); return true;
    case 0x761c07: fn_00761c07(c); return true;
    case 0x761c09: fn_00761c09(c); return true;
    case 0x761c12: fn_00761c12(c); return true;
    case 0x761c1c: fn_00761c1c(c); return true;
    case 0x761c29: fn_00761c29(c); return true;
    case 0x761c2d: fn_00761c2d(c); return true;
    case 0x761c37: fn_00761c37(c); return true;
    case 0x761c3b: fn_00761c3b(c); return true;
    case 0x761c43: fn_00761c43(c); return true;
    case 0x761c4e: fn_00761c4e(c); return true;
    case 0x761c52: fn_00761c52(c); return true;
    case 0x761c60: fn_00761c60(c); return true;
    case 0x761c70: fn_00761c70(c); return true;
    case 0x761c7e: fn_00761c7e(c); return true;
    case 0x761c90: fn_00761c90(c); return true;
    case 0x761c95: fn_00761c95(c); return true;
    case 0x761c9f: fn_00761c9f(c); return true;
    case 0x761cad: fn_00761cad(c); return true;
    case 0x761cb1: fn_00761cb1(c); return true;
    case 0x761cb8: fn_00761cb8(c); return true;
    case 0x761cb9: fn_00761cb9(c); return true;
    case 0x761cc2: fn_00761cc2(c); return true;
    case 0x761ccb: fn_00761ccb(c); return true;
    case 0x761ccc: fn_00761ccc(c); return true;
    case 0x761ce0: fn_00761ce0(c); return true;
    case 0x761cef: fn_00761cef(c); return true;
    case 0x761cf6: fn_00761cf6(c); return true;
    case 0x761cfc: fn_00761cfc(c); return true;
    case 0x761d05: fn_00761d05(c); return true;
    case 0x761d09: fn_00761d09(c); return true;
    case 0x761d10: fn_00761d10(c); return true;
    case 0x761d17: fn_00761d17(c); return true;
    case 0x761d1f: fn_00761d1f(c); return true;
    case 0x761d22: fn_00761d22(c); return true;
    case 0x761d30: fn_00761d30(c); return true;
    case 0x761d3c: fn_00761d3c(c); return true;
    case 0x761d56: fn_00761d56(c); return true;
    case 0x761d9a: fn_00761d9a(c); return true;
    case 0x761dc5: fn_00761dc5(c); return true;
    case 0x761de6: fn_00761de6(c); return true;
    case 0x761e00: fn_00761e00(c); return true;
    case 0x761e10: fn_00761e10(c); return true;
    case 0x761e20: fn_00761e20(c); return true;
    case 0x761e2e: fn_00761e2e(c); return true;
    case 0x761e32: fn_00761e32(c); return true;
    case 0x761e41: fn_00761e41(c); return true;
    case 0x761e50: fn_00761e50(c); return true;
    case 0x761e57: fn_00761e57(c); return true;
    case 0x761e60: fn_00761e60(c); return true;
    case 0x761e70: fn_00761e70(c); return true;
    case 0x761e80: fn_00761e80(c); return true;
    case 0x761e90: fn_00761e90(c); return true;
    case 0x761e9b: fn_00761e9b(c); return true;
    case 0x761ea4: fn_00761ea4(c); return true;
    case 0x761eab: fn_00761eab(c); return true;
    case 0x761ec1: fn_00761ec1(c); return true;
    case 0x761ec3: fn_00761ec3(c); return true;
    case 0x761ed0: fn_00761ed0(c); return true;
    case 0x761ef0: fn_00761ef0(c); return true;
    case 0x761ef8: fn_00761ef8(c); return true;
    case 0x761f01: fn_00761f01(c); return true;
    case 0x761f08: fn_00761f08(c); return true;
    case 0x761f20: fn_00761f20(c); return true;
    case 0x761f30: fn_00761f30(c); return true;
    case 0x761f3e: fn_00761f3e(c); return true;
    case 0x761f5d: fn_00761f5d(c); return true;
    case 0x761f7c: fn_00761f7c(c); return true;
    case 0x761f90: fn_00761f90(c); return true;
    case 0x761f9e: fn_00761f9e(c); return true;
    case 0x761fbd: fn_00761fbd(c); return true;
    case 0x761fdc: fn_00761fdc(c); return true;
    case 0x761ff0: fn_00761ff0(c); return true;
    case 0x761fff: fn_00761fff(c); return true;
    case 0x76200a: fn_0076200a(c); return true;
    case 0x76201d: fn_0076201d(c); return true;
    case 0x76202b: fn_0076202b(c); return true;
    case 0x762038: fn_00762038(c); return true;
    case 0x762046: fn_00762046(c); return true;
    case 0x762059: fn_00762059(c); return true;
    case 0x762067: fn_00762067(c); return true;
    case 0x762074: fn_00762074(c); return true;
    case 0x762082: fn_00762082(c); return true;
    case 0x762095: fn_00762095(c); return true;
    case 0x7620a3: fn_007620a3(c); return true;
    case 0x7620b0: fn_007620b0(c); return true;
    case 0x7620c0: fn_007620c0(c); return true;
    case 0x7620cc: fn_007620cc(c); return true;
    case 0x7620e6: fn_007620e6(c); return true;
    case 0x762103: fn_00762103(c); return true;
    case 0x762174: fn_00762174(c); return true;
    case 0x762195: fn_00762195(c); return true;
    case 0x7621b0: fn_007621b0(c); return true;
    case 0x7621c0: fn_007621c0(c); return true;
    case 0x7621ce: fn_007621ce(c); return true;
    case 0x7621d2: fn_007621d2(c); return true;
    case 0x7621e1: fn_007621e1(c); return true;
    case 0x7621e8: fn_007621e8(c); return true;
    case 0x7621f0: fn_007621f0(c); return true;
    case 0x762200: fn_00762200(c); return true;
    case 0x76220b: fn_0076220b(c); return true;
    case 0x762214: fn_00762214(c); return true;
    case 0x76221b: fn_0076221b(c); return true;
    case 0x76222a: fn_0076222a(c); return true;
    case 0x76222c: fn_0076222c(c); return true;
    case 0x762239: fn_00762239(c); return true;
    case 0x762250: fn_00762250(c); return true;
    case 0x762258: fn_00762258(c); return true;
    case 0x762261: fn_00762261(c); return true;
    case 0x762268: fn_00762268(c); return true;
    case 0x762279: fn_00762279(c); return true;
    case 0x762280: fn_00762280(c); return true;
    case 0x76228e: fn_0076228e(c); return true;
    case 0x7622ad: fn_007622ad(c); return true;
    case 0x7622c0: fn_007622c0(c); return true;
    case 0x7622ce: fn_007622ce(c); return true;
    case 0x7622ed: fn_007622ed(c); return true;
    case 0x762300: fn_00762300(c); return true;
    case 0x76230f: fn_0076230f(c); return true;
    case 0x76231a: fn_0076231a(c); return true;
    case 0x76232d: fn_0076232d(c); return true;
    case 0x76233b: fn_0076233b(c); return true;
    case 0x762348: fn_00762348(c); return true;
    case 0x762356: fn_00762356(c); return true;
    case 0x762369: fn_00762369(c); return true;
    case 0x762377: fn_00762377(c); return true;
    case 0x762384: fn_00762384(c); return true;
    case 0x762390: fn_00762390(c); return true;
    case 0x76239c: fn_0076239c(c); return true;
    case 0x7623b3: fn_007623b3(c); return true;
    case 0x7623ca: fn_007623ca(c); return true;
    case 0x762432: fn_00762432(c); return true;
    case 0x762453: fn_00762453(c); return true;
    case 0x762470: fn_00762470(c); return true;
    case 0x76247e: fn_0076247e(c); return true;
    case 0x762482: fn_00762482(c); return true;
    case 0x762491: fn_00762491(c); return true;
    case 0x7624a0: fn_007624a0(c); return true;
    case 0x7624af: fn_007624af(c); return true;
    case 0x7624b6: fn_007624b6(c); return true;
    case 0x7624c0: fn_007624c0(c); return true;
    case 0x7624d0: fn_007624d0(c); return true;
    case 0x7624db: fn_007624db(c); return true;
    case 0x7624e4: fn_007624e4(c); return true;
    case 0x7624eb: fn_007624eb(c); return true;
    case 0x762508: fn_00762508(c); return true;
    case 0x76250a: fn_0076250a(c); return true;
    case 0x762517: fn_00762517(c); return true;
    case 0x762530: fn_00762530(c); return true;
    case 0x762538: fn_00762538(c); return true;
    case 0x762541: fn_00762541(c); return true;
    case 0x762548: fn_00762548(c); return true;
    case 0x762567: fn_00762567(c); return true;
    case 0x762570: fn_00762570(c); return true;
    case 0x76257e: fn_0076257e(c); return true;
    case 0x76259d: fn_0076259d(c); return true;
    case 0x7625bc: fn_007625bc(c); return true;
    case 0x7625db: fn_007625db(c); return true;
    case 0x7625f0: fn_007625f0(c); return true;
    case 0x7625fe: fn_007625fe(c); return true;
    case 0x76261d: fn_0076261d(c); return true;
    case 0x76263c: fn_0076263c(c); return true;
    case 0x76265b: fn_0076265b(c); return true;
    case 0x762670: fn_00762670(c); return true;
    case 0x76267f: fn_0076267f(c); return true;
    case 0x76268a: fn_0076268a(c); return true;
    case 0x76269d: fn_0076269d(c); return true;
    case 0x7626ab: fn_007626ab(c); return true;
    case 0x7626b8: fn_007626b8(c); return true;
    case 0x7626c6: fn_007626c6(c); return true;
    case 0x7626d9: fn_007626d9(c); return true;
    case 0x7626e7: fn_007626e7(c); return true;
    case 0x7626f4: fn_007626f4(c); return true;
    case 0x762702: fn_00762702(c); return true;
    case 0x762715: fn_00762715(c); return true;
    case 0x762723: fn_00762723(c); return true;
    case 0x762730: fn_00762730(c); return true;
    case 0x76273e: fn_0076273e(c); return true;
    case 0x762751: fn_00762751(c); return true;
    case 0x76275f: fn_0076275f(c); return true;
    case 0x76276c: fn_0076276c(c); return true;
    default: return false;
    }
}
