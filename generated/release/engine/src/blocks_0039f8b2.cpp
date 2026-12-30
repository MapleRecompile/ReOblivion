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
__attribute__((noinline)) void fn_0079f8b2(X86 *RECOMP_CTX c) {
L_0079f8b2: ;
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(c->r[1])) & 0xffu);  /* 0079f8b2 MOV AL,byte ptr [ECX] */
    {   /* 0079f8b4 INC ECX */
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
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[0]));  /* 0079f8b5 MOV byte ptr [EDX],AL */
    {   /* 0079f8b7 INC EDX */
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
    {   /* 0079f8b8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0079f8b2u); }  /* 0079f8ba JNE 0x79f8b2 */
    c->eip = 0x79f8bau; recomp_jump(c, 0x79f8bcu); return;
}
__attribute__((noinline)) void fn_0079f8bc(X86 *RECOMP_CTX c) {
    {   /* 0079f8bc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0079f8bd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0079f8be RET 0x4 */
}
__attribute__((noinline)) void fn_0079f940(X86 *RECOMP_CTX c) {
    {   /* 0079f940 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079f941 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0079f942 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 0079f946 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0079f947 MOV ESI,ECX */
    {   /* 0079f949 CALL 0x6f1130 */
        c->r[4] -= 4; wr32(c->r[4], 0x79f94eu);
        recomp_call(c, 0x6f1130u);
    }
    c->eip = 0x79f949u; recomp_jump(c, 0x79f94eu); return;
}
__attribute__((noinline)) void fn_0079f94e(X86 *RECOMP_CTX c) {
    {   /* 0079f94e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79f950u; recomp_jump(c, 0x79f974u); return; }  /* 0079f950 JE 0x79f974 */
    c->eip = 0x79f950u; recomp_jump(c, 0x79f952u); return;
}
__attribute__((noinline)) void fn_0079f952(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0079f952 MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 0079f955 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79f957u; recomp_jump(c, 0x79f974u); return; }  /* 0079f957 JE 0x79f974 */
    c->eip = 0x79f957u; recomp_jump(c, 0x79f959u); return;
}
__attribute__((noinline)) void fn_0079f959(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0079f959 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0079f95c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79f95eu; recomp_jump(c, 0x79f974u); return; }  /* 0079f95e JE 0x79f974 */
    c->eip = 0x79f95eu; recomp_jump(c, 0x79f960u); return;
}
__attribute__((noinline)) void fn_0079f960(X86 *RECOMP_CTX c) {
    {   /* 0079f960 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079f961 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079f962 CALL 0x960e7f */
        c->r[4] -= 4; wr32(c->r[4], 0x79f967u);
        recomp_call(c, 0x960e7fu);
    }
    c->eip = 0x79f962u; recomp_jump(c, 0x79f967u); return;
}
__attribute__((noinline)) void fn_0079f967(X86 *RECOMP_CTX c) {
    {   /* 0079f967 ADD ESP,0x8 */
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
    {   /* 0079f96a NEG EAX */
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
    {   /* 0079f96c SBB EAX,EAX */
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
    {   /* 0079f96e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0079f96f INC EAX */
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
    {   /* 0079f970 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0079f971 RET 0x4 */
}
__attribute__((noinline)) void fn_0079f974(X86 *RECOMP_CTX c) {
    {   /* 0079f974 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0079f975 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0079f977 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0079f978 RET 0x4 */
}
__attribute__((noinline)) void fn_0079f980(X86 *RECOMP_CTX c) {
    {   /* 0079f980 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0079f981 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0079f985 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079f986 CALL 0x6f1330 */
        c->r[4] -= 4; wr32(c->r[4], 0x79f98bu);
        recomp_call(c, 0x6f1330u);
    }
    c->eip = 0x79f986u; recomp_jump(c, 0x79f98bu); return;
}
__attribute__((noinline)) void fn_0079f98b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0079f98b MOV ECX,ESI */
    {   /* 0079f98d CALL 0x70e4f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x79f992u);
        recomp_call(c, 0x70e4f0u);
    }
    c->eip = 0x79f98du; recomp_jump(c, 0x79f992u); return;
}
__attribute__((noinline)) void fn_0079f992(X86 *RECOMP_CTX c) {
    {   /* 0079f992 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0079f993 RET 0x4 */
}
__attribute__((noinline)) void fn_0079f9a0(X86 *RECOMP_CTX c) {
    {   /* 0079f9a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0079f9a1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0079f9a5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079f9a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0079f9a7 MOV EDI,ECX */
    {   /* 0079f9a9 CALL 0x6f1330 */
        c->r[4] -= 4; wr32(c->r[4], 0x79f9aeu);
        recomp_call(c, 0x6f1330u);
    }
    c->eip = 0x79f9a9u; recomp_jump(c, 0x79f9aeu); return;
}
__attribute__((noinline)) void fn_0079f9ae(X86 *RECOMP_CTX c) {
    {   /* 0079f9ae ADD EDI,0x8 */
        uint32_t a_ = c->r[7], b_ = 0x8u;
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
    {   /* 0079f9b1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0079f9b2 MOV ECX,ESI */
    {   /* 0079f9b4 CALL 0x70ef60 */
        c->r[4] -= 4; wr32(c->r[4], 0x79f9b9u);
        recomp_call(c, 0x70ef60u);
    }
    c->eip = 0x79f9b4u; recomp_jump(c, 0x79f9b9u); return;
}
__attribute__((noinline)) void fn_0079f9b9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x488u));  /* 0079f9b9 MOV ECX,dword ptr [ESI + 0x488] */
    {   /* 0079f9bf TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32(c->r[7]);  /* 0079f9c1 MOV EDI,dword ptr [EDI] */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 0079f9c3 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x79f9cbu; recomp_jump(c, 0x79f9ecu); return; }  /* 0079f9cb JE 0x79f9ec */
    c->eip = 0x79f9cbu; recomp_jump(c, 0x79f9cdu); return;
}
__attribute__((noinline)) void fn_0079f9cd(X86 *RECOMP_CTX c) {
    {   /* 0079f9cd TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79f9cfu; recomp_jump(c, 0x79f9ecu); return; }  /* 0079f9cf JE 0x79f9ec */
    c->eip = 0x79f9cfu; recomp_jump(c, 0x79f9d1u); return;
}
__attribute__((noinline)) void fn_0079f9d1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0xcu);  /* 0079f9d1 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 0079f9d5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079f9d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079f9d7 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x79f9dcu);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x79f9d7u; recomp_jump(c, 0x79f9dcu); return;
}
__attribute__((noinline)) void fn_0079f9dc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0079f9dc MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0079f9e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79f9e2u; recomp_jump(c, 0x79f9ecu); return; }  /* 0079f9e2 JE 0x79f9ec */
    c->eip = 0x79f9e2u; recomp_jump(c, 0x79f9e4u); return;
}
__attribute__((noinline)) void fn_0079f9e4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0079f9e4 MOV EDX,dword ptr [ESI] */
    {   /* 0079f9e6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0079f9e7 MOV ECX,ESI */
    {   /* 0079f9e9 CALL dword ptr [EDX + 0x24] */
        uint32_t t_ = rd32((c->r[2] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x79f9ecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x79f9e9u; recomp_jump(c, 0x79f9ecu); return;
}
__attribute__((noinline)) void fn_0079f9ec(X86 *RECOMP_CTX c) {
    {   /* 0079f9ec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0079f9ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0079f9ee RET 0x4 */
}
__attribute__((noinline)) void fn_0079fa60(X86 *RECOMP_CTX c) {
    {   /* 0079fa60 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fa61 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fa62 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0079fa63 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0079fa67 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0079fa68 MOV EBX,ECX */
    {   /* 0079fa6a CALL 0x465800 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fa6fu);
        recomp_call(c, 0x465800u);
    }
    c->eip = 0x79fa6au; recomp_jump(c, 0x79fa6fu); return;
}
__attribute__((noinline)) void fn_0079fa6f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0079fa6f MOV ECX,EDI */
    {   /* 0079fa71 CALL 0x70d9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fa76u);
        recomp_call(c, 0x70d9a0u);
    }
    c->eip = 0x79fa71u; recomp_jump(c, 0x79fa76u); return;
}
__attribute__((noinline)) void fn_0079fa76(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0079fa76 MOV ESI,EAX */
    {   /* 0079fa78 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79fa7au; recomp_jump(c, 0x79fab8u); return; }  /* 0079fa7a JE 0x79fab8 */
    c->eip = 0x79fa7au; recomp_jump(c, 0x79fa7cu); return;
}
__attribute__((noinline)) void fn_0079fa7c(X86 *RECOMP_CTX c) {
    {   /* 0079fa7c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[3] + 0x8u);  /* 0079fa7d LEA ECX,dword ptr [EBX + 0x8] */
    {   /* 0079fa80 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fa85u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x79fa80u; recomp_jump(c, 0x79fa85u); return;
}
__attribute__((noinline)) void fn_0079fa85(X86 *RECOMP_CTX c) {
    c->r[6] = shr32_f(c, c->r[6], 0x1u);  /* 0079fa85 SHR ESI,0x1 */
    {   /* 0079fa87 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x79fa89u; recomp_jump(c, 0x79fab8u); return; }  /* 0079fa89 JBE 0x79fab8 */
    c->eip = 0x79fa89u; recomp_jump(c, 0x79fa8bu); return;
}
__attribute__((noinline)) void fn_0079fa8b(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[6];  /* 0079fa8b MOV EBX,ESI */
    c->r[1] = c->r[1];  /* 0079fa8d LEA ECX,dword ptr [ECX] */
    c->eip = 0x79fa8du; recomp_jump(c, 0x79fa90u); return;
}
__attribute__((noinline)) void fn_0079fa90(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0079fa90 MOV ECX,EDI */
    {   /* 0079fa92 CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fa97u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x79fa92u; recomp_jump(c, 0x79fa97u); return;
}
__attribute__((noinline)) void fn_0079fa97(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0079fa97 MOV ECX,EDI */
    c->r[6] = c->r[0];  /* 0079fa99 MOV ESI,EAX */
    {   /* 0079fa9b CALL 0x70d970 */
        c->r[4] -= 4; wr32(c->r[4], 0x79faa0u);
        recomp_call(c, 0x70d970u);
    }
    c->eip = 0x79fa9bu; recomp_jump(c, 0x79faa0u); return;
}
__attribute__((noinline)) void fn_0079faa0(X86 *RECOMP_CTX c) {
    {   /* 0079faa0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79faa2u; recomp_jump(c, 0x79fab5u); return; }  /* 0079faa2 JE 0x79fab5 */
    c->eip = 0x79faa2u; recomp_jump(c, 0x79faa4u); return;
}
__attribute__((noinline)) void fn_0079faa4(X86 *RECOMP_CTX c) {
    {   /* 0079faa4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79faa6u; recomp_jump(c, 0x79fab5u); return; }  /* 0079faa6 JE 0x79fab5 */
    c->eip = 0x79faa6u; recomp_jump(c, 0x79faa8u); return;
}
__attribute__((noinline)) void fn_0079faa8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0079faa8 MOV EDX,dword ptr [ESI] */
    {   /* 0079faaa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079faac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0079faad MOV ECX,ESI */
    {   /* 0079faaf CALL dword ptr [EDX + 0x84] */
        uint32_t t_ = rd32((c->r[2] + 0x84u));
        c->r[4] -= 4; wr32(c->r[4], 0x79fab5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x79faafu; recomp_jump(c, 0x79fab5u); return;
}
__attribute__((noinline)) void fn_0079fab5(X86 *RECOMP_CTX c) {
    {   /* 0079fab5 DEC EBX */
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
    if (!c->eflags_zf) { c->eip = 0x79fab6u; recomp_jump(c, 0x79fa90u); return; }  /* 0079fab6 JNE 0x79fa90 */
    c->eip = 0x79fab6u; recomp_jump(c, 0x79fab8u); return;
}
__attribute__((noinline)) void fn_0079fab8(X86 *RECOMP_CTX c) {
    {   /* 0079fab8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0079fab9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0079faba POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0079fabb RET 0x4 */
}
__attribute__((noinline)) void fn_0079fac0(X86 *RECOMP_CTX c) {
    {   /* 0079fac0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fac1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fac2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fac3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fac4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 0079fac5 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 0079fac9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0079faca MOV EBP,ECX */
    {   /* 0079facc CALL 0x465800 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fad1u);
        recomp_call(c, 0x465800u);
    }
    c->eip = 0x79faccu; recomp_jump(c, 0x79fad1u); return;
}
__attribute__((noinline)) void fn_0079fad1(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(rd16((c->r[5] + 0x14u)));  /* 0079fad1 MOVZX ESI,word ptr [EBP + 0x14] */
    c->r[1] = (c->r[4] + 0x18u);  /* 0079fad5 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0079fad9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[6] + c->r[6]);  /* 0079fada LEA EAX,dword ptr [ESI + ESI*0x1] */
    {   /* 0079fadd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 0079fade MOV dword ptr [ESP + 0x18],ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0079fae2 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0079fae6 CALL 0x773810 */
        c->r[4] -= 4; wr32(c->r[4], 0x79faebu);
        recomp_call(c, 0x773810u);
    }
    c->eip = 0x79fae6u; recomp_jump(c, 0x79faebu); return;
}
__attribute__((noinline)) void fn_0079faeb(X86 *RECOMP_CTX c) {
    {   /* 0079faeb ADD ESP,0x8 */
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
    {   /* 0079faee XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0079faf0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x79faf2u; recomp_jump(c, 0x79fb1du); return; }  /* 0079faf2 JBE 0x79fb1d */
    c->eip = 0x79faf2u; recomp_jump(c, 0x79faf4u); return;
}
__attribute__((noinline)) void fn_0079faf4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0xcu));  /* 0079faf4 MOV EDX,dword ptr [EBP + 0xc] */
    c->r[6] = rd32((c->r[2] + c->r[3] * 4u));  /* 0079faf7 MOV ESI,dword ptr [EDX + EBX*0x4] */
    {   /* 0079fafa TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79fafcu; recomp_jump(c, 0x79fb14u); return; }  /* 0079fafc JE 0x79fb14 */
    c->eip = 0x79fafcu; recomp_jump(c, 0x79fafeu); return;
}
__attribute__((noinline)) void fn_0079fafe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x104u));  /* 0079fafe MOV ECX,dword ptr [ESI + 0x104] */
    c->r[0] = rd32(c->r[7]);  /* 0079fb04 MOV EAX,dword ptr [EDI] */
    {   /* 0079fb06 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0079fb07 MOV ECX,EDI */
    {   /* 0079fb09 CALL dword ptr [EAX + 0x2c] */
        uint32_t t_ = rd32((c->r[0] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x79fb0cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x79fb09u; recomp_jump(c, 0x79fb0cu); return;
}
__attribute__((noinline)) void fn_0079fb0c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0079fb0c MOV EDX,dword ptr [EDI] */
    {   /* 0079fb0e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0079fb0f MOV ECX,EDI */
    {   /* 0079fb11 CALL dword ptr [EDX + 0x2c] */
        uint32_t t_ = rd32((c->r[2] + 0x2cu));
        c->r[4] -= 4; wr32(c->r[4], 0x79fb14u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x79fb11u; recomp_jump(c, 0x79fb14u); return;
}
__attribute__((noinline)) void fn_0079fb14(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0079fb14 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0079fb18 INC EBX */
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
    {   /* 0079fb19 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x79fb1bu; recomp_jump(c, 0x79faf4u); return; }  /* 0079fb1b JB 0x79faf4 */
    c->eip = 0x79fb1bu; recomp_jump(c, 0x79fb1du); return;
}
__attribute__((noinline)) void fn_0079fb1d(X86 *RECOMP_CTX c) {
    {   /* 0079fb1d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0079fb1e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0079fb1f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0079fb20 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0079fb21 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0079fb22 RET 0x4 */
}
__attribute__((noinline)) void fn_0079fb30(X86 *RECOMP_CTX c) {
    {   /* 0079fb30 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fb31 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 0079fb32 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 0079fb36 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0079fb38 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0079fb39 MOV EDI,ECX */
    if (!c->eflags_zf) { c->eip = 0x79fb3bu; recomp_jump(c, 0x79fb41u); return; }  /* 0079fb3b JNE 0x79fb41 */
    c->eip = 0x79fb3bu; recomp_jump(c, 0x79fb3du); return;
}
__attribute__((noinline)) void fn_0079fb3d(X86 *RECOMP_CTX c) {
    {   /* 0079fb3d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x79fb3fu; recomp_jump(c, 0x79fb66u); return;  /* 0079fb3f JMP 0x79fb66 */
}
__attribute__((noinline)) void fn_0079fb41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0079fb41 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0079fb43 MOV ECX,ESI */
    {   /* 0079fb45 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x79fb48u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x79fb45u; recomp_jump(c, 0x79fb48u); return;
}
__attribute__((noinline)) void fn_0079fb48(X86 *RECOMP_CTX c) {
    {   /* 0079fb48 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79fb4au; recomp_jump(c, 0x79fb5eu); return; }  /* 0079fb4a JE 0x79fb5e */
    c->eip = 0x79fb4au; recomp_jump(c, 0x79fb4cu); return;
}
__attribute__((noinline)) void fn_0079fb4c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0079fb4c LEA ESP,dword ptr [ESP] */
    c->eip = 0x79fb4cu; recomp_jump(c, 0x79fb50u); return;
}
__attribute__((noinline)) void fn_0079fb50(X86 *RECOMP_CTX c) {
    {   /* 0079fb50 CMP EAX,0xb48380 */
        uint32_t a_ = c->r[0], b_ = 0xb48380u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79fb55u; recomp_jump(c, 0x79fbbdu); return; }  /* 0079fb55 JE 0x79fbbd */
    c->eip = 0x79fb55u; recomp_jump(c, 0x79fb57u); return;
}
__attribute__((noinline)) void fn_0079fb57(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0079fb57 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0079fb5a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x79fb5cu; recomp_jump(c, 0x79fb50u); return; }  /* 0079fb5c JNE 0x79fb50 */
    c->eip = 0x79fb5cu; recomp_jump(c, 0x79fb5eu); return;
}
__attribute__((noinline)) void fn_0079fb5e(X86 *RECOMP_CTX c) {
    {   /* 0079fb5e XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x79fb5eu; recomp_jump(c, 0x79fb60u); return;
}
__attribute__((noinline)) void fn_0079fb60(X86 *RECOMP_CTX c) {
    {   /* 0079fb60 NEG AL */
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
    {   /* 0079fb62 SBB EAX,EAX */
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
    {   /* 0079fb64 AND EAX,ESI */
        uint32_t r_ = (c->r[0] & c->r[6]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x79fb64u; recomp_jump(c, 0x79fb66u); return;
}
__attribute__((noinline)) void fn_0079fb66(X86 *RECOMP_CTX c) {
    {   /* 0079fb66 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 0079fb68 MOV dword ptr [ESP + 0x8],EAX */
    if (c->eflags_zf) { c->eip = 0x79fb6cu; recomp_jump(c, 0x79fbc1u); return; }  /* 0079fb6c JE 0x79fbc1 */
    c->eip = 0x79fb6cu; recomp_jump(c, 0x79fb6eu); return;
}
__attribute__((noinline)) void fn_0079fb6e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x104u));  /* 0079fb6e MOV EAX,dword ptr [EAX + 0x104] */
    {   /* 0079fb74 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79fb76u; recomp_jump(c, 0x79fbc1u); return; }  /* 0079fb76 JE 0x79fbc1 */
    c->eip = 0x79fb76u; recomp_jump(c, 0x79fb78u); return;
}
__attribute__((noinline)) void fn_0079fb78(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0079fb78 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[1] + 0x488u));  /* 0079fb7c MOV ECX,dword ptr [ECX + 0x488] */
    {   /* 0079fb82 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0079fb84 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0079fb87 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x79fb8fu; recomp_jump(c, 0x79fbc1u); return; }  /* 0079fb8f JE 0x79fbc1 */
    c->eip = 0x79fb8fu; recomp_jump(c, 0x79fb91u); return;
}
__attribute__((noinline)) void fn_0079fb91(X86 *RECOMP_CTX c) {
    {   /* 0079fb91 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79fb93u; recomp_jump(c, 0x79fbc1u); return; }  /* 0079fb93 JE 0x79fbc1 */
    c->eip = 0x79fb93u; recomp_jump(c, 0x79fb95u); return;
}
__attribute__((noinline)) void fn_0079fb95(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x14u);  /* 0079fb95 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0079fb99 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fb9a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fb9b CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fba0u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x79fb9bu; recomp_jump(c, 0x79fba0u); return;
}
__attribute__((noinline)) void fn_0079fba0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0079fba0 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0079fba4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79fba6u; recomp_jump(c, 0x79fbc1u); return; }  /* 0079fba6 JE 0x79fbc1 */
    c->eip = 0x79fba6u; recomp_jump(c, 0x79fba8u); return;
}
__attribute__((noinline)) void fn_0079fba8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x8u);  /* 0079fba8 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 0079fbac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x8u);  /* 0079fbad LEA ECX,dword ptr [EDI + 0x8] */
    {   /* 0079fbb0 CALL 0x42c960 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fbb5u);
        recomp_call(c, 0x42c960u);
    }
    c->eip = 0x79fbb0u; recomp_jump(c, 0x79fbb5u); return;
}
__attribute__((noinline)) void fn_0079fbb5(X86 *RECOMP_CTX c) {
    {   /* 0079fbb5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0079fbb6 MOV AL,0x1 */
    {   /* 0079fbb8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0079fbb9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0079fbba RET 0x8 */
}
__attribute__((noinline)) void fn_0079fbbd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0079fbbd MOV AL,0x1 */
    c->eip = 0x79fbbfu; recomp_jump(c, 0x79fb60u); return;  /* 0079fbbf JMP 0x79fb60 */
}
__attribute__((noinline)) void fn_0079fbc1(X86 *RECOMP_CTX c) {
    {   /* 0079fbc1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0079fbc2 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0079fbc4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0079fbc5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0079fbc6 RET 0x8 */
}
__attribute__((noinline)) void fn_0079fbd0(X86 *RECOMP_CTX c) {
    c->eip = 0x79fbd0u; recomp_jump(c, 0x7dbe40u); return;  /* 0079fbd0 JMP 0x7dbe40 */
}
__attribute__((noinline)) void fn_0079fbe0(X86 *RECOMP_CTX c) {
    c->eip = 0x79fbe0u; recomp_jump(c, 0x7dbe80u); return;  /* 0079fbe0 JMP 0x7dbe80 */
}
__attribute__((noinline)) void fn_0079fbf0(X86 *RECOMP_CTX c) {
    c->eip = 0x79fbf0u; recomp_jump(c, 0x7dbea0u); return;  /* 0079fbf0 JMP 0x7dbea0 */
}
__attribute__((noinline)) void fn_0079fc00(X86 *RECOMP_CTX c) {
    {   /* 0079fc00 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fc01 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0079fc02 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[0] = c->r[7];  /* 0079fc06 MOV EAX,EDI */
    c->r[2] = (c->r[0] + 0x1u);  /* 0079fc08 LEA EDX,dword ptr [EAX + 0x1] */
    c->eip = 0x79fc0bu; recomp_jump(c, 0x79fc10u); return;  /* 0079fc0b JMP 0x79fc10 */
}
__attribute__((noinline)) void fn_0079fc10(X86 *RECOMP_CTX c) {
L_0079fc10: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0079fc10 MOV CL,byte ptr [EAX] */
    {   /* 0079fc12 INC EAX */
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
    {   /* 0079fc13 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0079fc10u); }  /* 0079fc15 JNE 0x79fc10 */
    c->eip = 0x79fc15u; recomp_jump(c, 0x79fc17u); return;
}
__attribute__((noinline)) void fn_0079fc17(X86 *RECOMP_CTX c) {
    {   /* 0079fc17 SUB EAX,EDX */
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
    {   /* 0079fc19 ADD EAX,0x10 */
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
    {   /* 0079fc1c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fc1d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fc22u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x79fc1du; recomp_jump(c, 0x79fc22u); return;
}
__attribute__((noinline)) void fn_0079fc22(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0079fc22 MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0079fc24 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0079fc28 ADD ESP,0x4 */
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
    {   /* 0079fc2b SUB EAX,0x0 */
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
    if (c->eflags_zf) { c->eip = 0x79fc2eu; recomp_jump(c, 0x79fc62u); return; }  /* 0079fc2e JE 0x79fc62 */
    c->eip = 0x79fc2eu; recomp_jump(c, 0x79fc30u); return;
}
__attribute__((noinline)) void fn_0079fc30(X86 *RECOMP_CTX c) {
    {   /* 0079fc30 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x79fc31u; recomp_jump(c, 0x79fc4cu); return; }  /* 0079fc31 JE 0x79fc4c */
    c->eip = 0x79fc31u; recomp_jump(c, 0x79fc33u); return;
}
__attribute__((noinline)) void fn_0079fc33(X86 *RECOMP_CTX c) {
    {   /* 0079fc33 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x79fc34u; recomp_jump(c, 0x79fc71u); return; }  /* 0079fc34 JNE 0x79fc71 */
    c->eip = 0x79fc34u; recomp_jump(c, 0x79fc36u); return;
}
__attribute__((noinline)) void fn_0079fc36(X86 *RECOMP_CTX c) {
    {   /* 0079fc36 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fc37 PUSH 0xa45ff8 */
        uint32_t v_ = 0xa45ff8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fc3c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fc3d CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fc42u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x79fc3du; recomp_jump(c, 0x79fc42u); return;
}
__attribute__((noinline)) void fn_0079fc42(X86 *RECOMP_CTX c) {
    {   /* 0079fc42 ADD ESP,0xc */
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
    {   /* 0079fc45 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0079fc46 MOV EAX,ESI */
    {   /* 0079fc48 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0079fc49 RET 0x8 */
}
__attribute__((noinline)) void fn_0079fc4c(X86 *RECOMP_CTX c) {
    {   /* 0079fc4c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fc4d PUSH 0xa45fe0 */
        uint32_t v_ = 0xa45fe0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fc52 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fc53 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fc58u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x79fc53u; recomp_jump(c, 0x79fc58u); return;
}
__attribute__((noinline)) void fn_0079fc58(X86 *RECOMP_CTX c) {
    {   /* 0079fc58 ADD ESP,0xc */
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
    {   /* 0079fc5b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0079fc5c MOV EAX,ESI */
    {   /* 0079fc5e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0079fc5f RET 0x8 */
}
__attribute__((noinline)) void fn_0079fc62(X86 *RECOMP_CTX c) {
    {   /* 0079fc62 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fc63 PUSH 0xa45fcc */
        uint32_t v_ = 0xa45fccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fc68 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fc69 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fc6eu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x79fc69u; recomp_jump(c, 0x79fc6eu); return;
}
__attribute__((noinline)) void fn_0079fc6e(X86 *RECOMP_CTX c) {
    {   /* 0079fc6e ADD ESP,0xc */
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
    c->eip = 0x79fc6eu; recomp_jump(c, 0x79fc71u); return;
}
__attribute__((noinline)) void fn_0079fc71(X86 *RECOMP_CTX c) {
    {   /* 0079fc71 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0079fc72 MOV EAX,ESI */
    {   /* 0079fc74 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0079fc75 RET 0x8 */
}
__attribute__((noinline)) void fn_0079fc80(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0079fc80 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0079fc84 SUB ESP,0x18 */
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
    {   /* 0079fc87 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0079fc89 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 0079fc8a MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x79fc8cu; recomp_jump(c, 0x79fe03u); return; }  /* 0079fc8c JE 0x79fe03 */
    c->eip = 0x79fc8cu; recomp_jump(c, 0x79fc92u); return;
}
__attribute__((noinline)) void fn_0079fc92(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x54u));  /* 0079fc92 MOV EDX,dword ptr [EBX + 0x54] */
    {   /* 0079fc95 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x104u));  /* 0079fc96 MOV ESI,dword ptr [EAX + 0x104] */
    c->r[1] = 0x1u;  /* 0079fc9c MOV ECX,0x1 */
    {   /* 0079fca1 CMP EDX,ECX */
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
    {   /* 0079fca3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x79fca4u; recomp_jump(c, 0x79fdb6u); return; }  /* 0079fca4 JE 0x79fdb6 */
    c->eip = 0x79fca4u; recomp_jump(c, 0x79fcaau); return;
}
__attribute__((noinline)) void fn_0079fcaa(X86 *RECOMP_CTX c) {
    {   /* 0079fcaa TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79fcacu; recomp_jump(c, 0x79fdb6u); return; }  /* 0079fcac JE 0x79fdb6 */
    c->eip = 0x79fcacu; recomp_jump(c, 0x79fcb2u); return;
}
__attribute__((noinline)) void fn_0079fcb2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x170u)));  /* 0079fcb2 FLD float ptr [EAX + 0x170] */
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 0079fcb8 MOV EDI,dword ptr [ESP + 0x2c] */
    {   /* 0079fcbc FSUB float ptr [ESI + 0x170] */
        double v_ = (double)rdf32((c->r[6] + 0x170u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0079fcc2 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0079fcc6 MOV ECX,dword ptr [ESP + 0xc] */
    fpush(c, (double)rdf32((c->r[0] + 0x174u)));  /* 0079fcca FLD float ptr [EAX + 0x174] */
    {   /* 0079fcd0 FSUB float ptr [ESI + 0x174] */
        double v_ = (double)rdf32((c->r[6] + 0x174u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0079fcd6 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0079fcda MOV EDX,dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32((c->r[0] + 0x178u)));  /* 0079fcde FLD float ptr [EAX + 0x178] */
    c->r[0] = c->r[7];  /* 0079fce4 MOV EAX,EDI */
    {   /* 0079fce6 FSUB float ptr [ESI + 0x178] */
        double v_ = (double)rdf32((c->r[6] + 0x178u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0079fcec MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0079fcee MOV dword ptr [EAX + 0x4],EDX */
    {   /* 0079fcf1 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0079fcf5 MOV ECX,dword ptr [ESP + 0x14] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0079fcf9 MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0079fcfc CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fd01u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x79fcfcu; recomp_jump(c, 0x79fd01u); return;
}
__attribute__((noinline)) void fn_0079fd01(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 0079fd01 MOV dword ptr [ESP + 0x2c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x2cu)));  /* 0079fd05 FILD dword ptr [ESP + 0x2c] */
    c->r[2] = c->r[7];  /* 0079fd09 MOV EDX,EDI */
    {   /* 0079fd0b FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 0);  /* 0079fd11 FLD ST0 */
    {   /* 0079fd13 FMUL float ptr [EDI] */
        double v_ = (double)rdf32(c->r[7]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 0079fd15 FLD ST1 */
    {   /* 0079fd17 FMUL float ptr [EDI + 0x4] */
        double v_ = (double)rdf32((c->r[7] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0079fd1a FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 0079fd1e FXCH ST0,ST1 */
    {   /* 0079fd20 FMUL float ptr [EDI + 0x8] */
        double v_ = (double)rdf32((c->r[7] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0079fd23 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0079fd27 FADD float ptr [ESI + 0x170] */
        double v_ = (double)rdf32((c->r[6] + 0x170u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0079fd2d FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0079fd31 MOV EAX,dword ptr [ESP + 0xc] */
    { const uint32_t left_ = rd32((c->r[4] + 0x1cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x174u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0079fd3f FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0079fd43 MOV ECX,dword ptr [ESP + 0x10] */
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x178u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0079fd51 MOV dword ptr [EDX],EAX */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0079fd53 MOV dword ptr [EDX + 0x4],ECX */
    {   /* 0079fd56 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0079fd5a MOV EAX,dword ptr [ESP + 0x14] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0079fd5e MOV dword ptr [EDX + 0x8],EAX */
    c->r[3] = rd32((c->r[3] + 0x10u));  /* 0079fd61 MOV EBX,dword ptr [EBX + 0x10] */
    {   /* 0079fd64 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79fd66u; recomp_jump(c, 0x79fdadu); return; }  /* 0079fd66 JE 0x79fdad */
    c->eip = 0x79fd66u; recomp_jump(c, 0x79fd68u); return;
}
__attribute__((noinline)) void fn_0079fd68(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x17cu));  /* 0079fd68 MOV ECX,dword ptr [EBX + 0x17c] */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0079fd6e FLD float ptr [0x9eb4e0] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[1]));  /* 0079fd74 MOV dword ptr [ESP + 0x2c],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0079fd78 FLD float ptr [ESP + 0x2c] */
    {   /* 0079fd7c FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0079fd7e FNSTSW AX */
    {   /* 0079fd80 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x79fd83u; recomp_jump(c, 0x79fdadu); return; }  /* 0079fd83 JNP 0x79fdad */
    c->eip = 0x79fd83u; recomp_jump(c, 0x79fd85u); return;
}
__attribute__((noinline)) void fn_0079fd85(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 0079fd85 FLD float ptr [0xa60f94] */
    fpush(c, (double)rdf32((c->r[4] + 0x2cu)));  /* 0079fd8b FLD float ptr [ESP + 0x2c] */
    {   /* 0079fd8f FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0079fd91 FNSTSW AX */
    {   /* 0079fd93 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x79fd96u; recomp_jump(c, 0x79fdadu); return; }  /* 0079fd96 JNP 0x79fdad */
    c->eip = 0x79fd96u; recomp_jump(c, 0x79fd98u); return;
}
__attribute__((noinline)) void fn_0079fd98(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 0079fd98 FLD float ptr [0x9eb4e0] */
    {   /* 0079fd9e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fd9f FDIV float ptr [ESP + 0x30] */
        double v_ = (double)rdf32((c->r[4] + 0x30u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    c->r[1] = c->r[7];  /* 0079fda3 MOV ECX,EDI */
    {   /* 0079fda5 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0079fda8 CALL 0x686680 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fdadu);
        recomp_call(c, 0x686680u);
    }
    c->eip = 0x79fda8u; recomp_jump(c, 0x79fdadu); return;
}
__attribute__((noinline)) void fn_0079fdad(X86 *RECOMP_CTX c) {
    {   /* 0079fdad POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0079fdae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0079fdaf POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0079fdb0 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0079fdb3 RET 0xc */
}
__attribute__((noinline)) void fn_0079fdb6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 0079fdb6 MOV ESI,dword ptr [ESP + 0x2c] */
    c->r[2] = (c->r[0] + 0x170u);  /* 0079fdba LEA EDX,dword ptr [EAX + 0x170] */
    c->r[7] = rd32(c->r[2]);  /* 0079fdc0 MOV EDI,dword ptr [EDX] */
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 0079fdc2 MOV dword ptr [ESI],EDI */
    c->r[7] = rd32((c->r[2] + 0x4u));  /* 0079fdc4 MOV EDI,dword ptr [EDX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0079fdc7 MOV dword ptr [ESI + 0x4],EDI */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0079fdca MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0079fdcd MOV dword ptr [ESI + 0x8],EDX */
    {   /* 0079fdd0 CMP dword ptr [EBX + 0x54],ECX */
        uint32_t ad_ = (c->r[3] + 0x54u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x79fdd3u; recomp_jump(c, 0x79fdadu); return; }  /* 0079fdd3 JNE 0x79fdad */
    c->eip = 0x79fdd3u; recomp_jump(c, 0x79fdd5u); return;
}
__attribute__((noinline)) void fn_0079fdd5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x30u));  /* 0079fdd5 MOV ESI,dword ptr [ESP + 0x30] */
    {   /* 0079fdd9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 0079fdda LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 0079fdde PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + 0x14cu);  /* 0079fddf LEA ECX,dword ptr [EAX + 0x14c] */
    {   /* 0079fde5 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fdeau);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x79fde5u; recomp_jump(c, 0x79fdeau); return;
}
__attribute__((noinline)) void fn_0079fdea(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 0079fdea MOV EDX,dword ptr [EAX] */
    wr32(c->r[6], (uint32_t)(c->r[2]));  /* 0079fdec MOV dword ptr [ESI],EDX */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0079fdee MOV ECX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0079fdf1 MOV dword ptr [ESI + 0x4],ECX */
    c->r[2] = rd32((c->r[0] + 0x8u));  /* 0079fdf4 MOV EDX,dword ptr [EAX + 0x8] */
    {   /* 0079fdf7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0079fdf8 MOV dword ptr [ESI + 0x8],EDX */
    {   /* 0079fdfb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0079fdfc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0079fdfd ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0079fe00 RET 0xc */
}
__attribute__((noinline)) void fn_0079fe03(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb482d0u);  /* 0079fe03 MOV ECX,dword ptr [0xb482d0] */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0079fe09 MOV EAX,dword ptr [ESP + 0x24] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0079fe0d MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb482d4u);  /* 0079fe0f MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0079fe15 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xb482d8u);  /* 0079fe18 MOV ECX,dword ptr [0xb482d8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0079fe1e MOV dword ptr [EAX + 0x8],ECX */
    {   /* 0079fe21 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0079fe22 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0079fe25 RET 0xc */
}
__attribute__((noinline)) void fn_0079fe30(X86 *RECOMP_CTX c) {
    {   /* 0079fe30 SUB ESP,0x1c */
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
    {   /* 0079fe33 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fe34 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 0079fe35 MOV EDI,dword ptr [ESP + 0x28] */
    {   /* 0079fe39 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79fe3bu; recomp_jump(c, 0x79ff7cu); return; }  /* 0079fe3b JE 0x79ff7c */
    c->eip = 0x79fe3bu; recomp_jump(c, 0x79fe41u); return;
}
__attribute__((noinline)) void fn_0079fe41(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0079fe41 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0079fe43 MOV ECX,EDI */
    {   /* 0079fe45 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x79fe48u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x79fe45u; recomp_jump(c, 0x79fe48u); return;
}
__attribute__((noinline)) void fn_0079fe48(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0079fe48 MOV ESI,EAX */
    {   /* 0079fe4a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79fe4cu; recomp_jump(c, 0x79ff7cu); return; }  /* 0079fe4c JE 0x79ff7c */
    c->eip = 0x79fe4cu; recomp_jump(c, 0x79fe52u); return;
}
__attribute__((noinline)) void fn_0079fe52(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x208u));  /* 0079fe52 MOV ECX,dword ptr [ESI + 0x208] */
    c->r[2] = rd32(c->r[1]);  /* 0079fe58 MOV EDX,dword ptr [ECX] */
    {   /* 0079fe5a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fe5b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079fe5c CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x79fe5fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x79fe5cu; recomp_jump(c, 0x79fe5fu); return;
}
__attribute__((noinline)) void fn_0079fe5f(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)((uint16_t)c->r[0]);  /* 0079fe5f MOVZX EBX,AX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0079fe62 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 0079fe66 CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fe6bu);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x79fe66u; recomp_jump(c, 0x79fe6bu); return;
}
__attribute__((noinline)) void fn_0079fe6b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0079fe6b MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0079fe6f FILD dword ptr [ESP + 0x30] */
    {   /* 0079fe73 FIMUL dword ptr [ESP + 0x10] */
        double v_ = (double)(int32_t)rd32((c->r[4] + 0x10u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0079fe77 FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0079fe7d CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x79fe82u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x79fe7du; recomp_jump(c, 0x79fe82u); return;
}
__attribute__((noinline)) void fn_0079fe82(X86 *RECOMP_CTX c) {
    {   /* 0079fe82 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x79fe84u; recomp_jump(c, 0x79fe87u); return; }  /* 0079fe84 JNE 0x79fe87 */
    c->eip = 0x79fe84u; recomp_jump(c, 0x79fe86u); return;
}
__attribute__((noinline)) void fn_0079fe86(X86 *RECOMP_CTX c) {
    {   /* 0079fe86 DEC EAX */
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
    c->eip = 0x79fe86u; recomp_jump(c, 0x79fe87u); return;
}
__attribute__((noinline)) void fn_0079fe87(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x208u));  /* 0079fe87 MOV ECX,dword ptr [ESI + 0x208] */
    c->r[2] = rd32((c->r[1] + 0x1cu));  /* 0079fe8d MOV EDX,dword ptr [ECX + 0x1c] */
    c->r[1] = (c->r[0] + c->r[0] * 2u);  /* 0079fe90 LEA ECX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0079fe93 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 0079fe97 SHL ECX,0x2 */
    {   /* 0079fe9a ADD EDX,ECX */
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
    c->r[5] = rd32(c->r[2]);  /* 0079fe9c MOV EBP,dword ptr [EDX] */
    c->r[3] = c->r[0];  /* 0079fe9e MOV EBX,EAX */
    wr32(c->r[3], (uint32_t)(c->r[5]));  /* 0079fea0 MOV dword ptr [EBX],EBP */
    c->r[5] = rd32((c->r[2] + 0x4u));  /* 0079fea2 MOV EBP,dword ptr [EDX + 0x4] */
    wr32((c->r[3] + 0x4u), (uint32_t)(c->r[5]));  /* 0079fea5 MOV dword ptr [EBX + 0x4],EBP */
    c->r[2] = rd32((c->r[2] + 0x8u));  /* 0079fea8 MOV EDX,dword ptr [EDX + 0x8] */
    wr32((c->r[3] + 0x8u), (uint32_t)(c->r[2]));  /* 0079feab MOV dword ptr [EBX + 0x8],EDX */
    fpush(c, (double)rdf32((c->r[7] + 0x17cu)));  /* 0079feae FLD float ptr [EDI + 0x17c] */
    fpush_st(c, 0);  /* 0079feb4 FLD ST0 */
    {   /* 0079feb6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0079feb7 FMUL float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0079feb9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0079feba FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 0);  /* 0079febc FLD ST0 */
    {   /* 0079febe FMUL float ptr [EAX + 0x4] */
        double v_ = (double)rdf32((c->r[0] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0079fec1 FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0079fec4 FMUL float ptr [EAX + 0x8] */
        double v_ = (double)rdf32((c->r[0] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0079fec7 FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[6] = rd32((c->r[6] + 0x208u));  /* 0079feca MOV ESI,dword ptr [ESI + 0x208] */
    c->r[0] = rd32((c->r[6] + 0x20u));  /* 0079fed0 MOV EAX,dword ptr [ESI + 0x20] */
    {   /* 0079fed3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x79fed5u; recomp_jump(c, 0x79ff98u); return; }  /* 0079fed5 JE 0x79ff98 */
    c->eip = 0x79fed5u; recomp_jump(c, 0x79fedbu); return;
}
__attribute__((noinline)) void fn_0079fedb(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0079fedb MOV ESI,EAX */
    {   /* 0079fedd ADD ECX,ESI */
        uint32_t a_ = c->r[1], b_ = c->r[6];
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
    c->r[0] = rd32(c->r[1]);  /* 0079fedf MOV EAX,dword ptr [ECX] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 0079fee1 MOV dword ptr [ESP + 0xc],EAX */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0079fee5 MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0079fee8 MOV dword ptr [ESP + 0x10],EDX */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 0079feec MOV EAX,dword ptr [ECX + 0x8] */
    c->r[1] = (c->r[4] + 0xcu);  /* 0079feef LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0079fef3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x1cu);  /* 0079fef4 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 0079fef8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x14cu);  /* 0079fef9 LEA ECX,dword ptr [EDI + 0x14c] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0079feff MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 0079ff03 CALL 0x7170c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x79ff08u);
        recomp_call(c, 0x7170c0u);
    }
    c->eip = 0x79ff03u; recomp_jump(c, 0x79ff08u); return;
}
__attribute__((noinline)) void fn_0079ff08(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0079ff08 MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 0079ff0a MOV dword ptr [ESP + 0xc],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0079ff0e MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0079ff11 MOV dword ptr [ESP + 0x10],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0079ff15 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0079ff18 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0079ff1c MOV EAX,dword ptr [ESP + 0x30] */
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 0079ff20 FLD float ptr [EAX + 0x8] */
    {   /* 0079ff23 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0079ff24 FLD float ptr [EAX + 0x4] */
    {   /* 0079ff27 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 0079ff28 FLD float ptr [EAX] */
    fpush_st(c, 0);  /* 0079ff2a FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0079ff2c FMUL ST1 */
    fpush_st(c, 2);  /* 0079ff2e FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0079ff30 FMUL ST3 */
    {   /* 0079ff32 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 0079ff34 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0079ff36 FMUL ST4 */
    {   /* 0079ff38 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, sqrt(ST(c, 0))));  /* 0079ff3a FSQRT */
    {   /* 0079ff3c FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0079ff3e FSTP ST0 */
    fdrop(c);  /* 0079ff40 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 0079ff42 FLD float ptr [ESP + 0x4] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0079ff46 FMUL ST1 */
    {   /* 0079ff48 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 0079ff4c MOV ECX,dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 0079ff50 FLD float ptr [ESP + 0x8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0079ff54 MOV dword ptr [EAX],ECX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0079ff56 FMUL ST1 */
    {   /* 0079ff58 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 0079ff5c MOV EDX,dword ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 0079ff60 FLD float ptr [ESP + 0xc] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 0079ff64 MOV dword ptr [EAX + 0x4],EDX */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0079ff67 FMUL ST1 */
    {   /* 0079ff69 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0079ff6d MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 0079ff71 MOV dword ptr [EAX + 0x8],ECX */
    fdrop(c);  /* 0079ff74 FSTP ST0 */
    {   /* 0079ff76 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0079ff79 RET 0xc */
}
__attribute__((noinline)) void fn_0079ff7c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482d0u);  /* 0079ff7c MOV EAX,dword ptr [0xb482d0] */
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0079ff81 MOV EDX,dword ptr [ESP + 0x2c] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0079ff85 MOV dword ptr [EDX],EAX */
    c->r[1] = rd32(0xb482d4u);  /* 0079ff87 MOV ECX,dword ptr [0xb482d4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0079ff8d MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32(0xb482d8u);  /* 0079ff90 MOV EAX,dword ptr [0xb482d8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0079ff95 MOV dword ptr [EDX + 0x8],EAX */
    c->eip = 0x79ff95u; recomp_jump(c, 0x79ff98u); return;
}
__attribute__((noinline)) void fn_0079ff98(X86 *RECOMP_CTX c) {
    {   /* 0079ff98 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0079ff99 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0079ff9a ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0079ff9d RET 0xc */
}
__attribute__((noinline)) void fn_0079ffa0(X86 *RECOMP_CTX c) {
    {   /* 0079ffa0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079ffa2 PUSH 0x98c7a8 */
        uint32_t v_ = 0x98c7a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0079ffa7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0079ffad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0079ffae MOV dword ptr FS:[0x0],ESP */
    {   /* 0079ffb5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0079ffb6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0079ffb7 MOV ESI,ECX */
    {   /* 0079ffb9 CALL 0x7dbe00 */
        c->r[4] -= 4; wr32(c->r[4], 0x79ffbeu);
        recomp_call(c, 0x7dbe00u);
    }
    c->eip = 0x79ffb9u; recomp_jump(c, 0x79ffbeu); return;
}
__attribute__((noinline)) void fn_0079ffbe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0079ffbe MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa46008u));  /* 0079ffc2 MOV dword ptr [ESI],0xa46008 */
    wr32((c->r[6] + 0x54u), (uint32_t)(0x2u));  /* 0079ffc8 MOV dword ptr [ESI + 0x54],0x2 */
    {   /* 0079ffcf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[6] + 0x60u), (uint16_t)((uint16_t)c->r[0]));  /* 0079ffd1 MOV word ptr [ESI + 0x60],AX */
    wr16((c->r[6] + 0x62u), (uint16_t)((uint16_t)c->r[0]));  /* 0079ffd5 MOV word ptr [ESI + 0x62],AX */
    wr16((c->r[6] + 0x64u), (uint16_t)((uint16_t)c->r[0]));  /* 0079ffd9 MOV word ptr [ESI + 0x64],AX */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 0079ffdd MOV dword ptr [ESI + 0x5c],EAX */
    wr32((c->r[6] + 0x58u), (uint32_t)(0xa3af8cu));  /* 0079ffe0 MOV dword ptr [ESI + 0x58],0xa3af8c */
    wr16((c->r[6] + 0x66u), (uint16_t)(0x1u));  /* 0079ffe7 MOV word ptr [ESI + 0x66],0x1 */
    c->r[0] = c->r[6];  /* 0079ffed MOV EAX,ESI */
    {   /* 0079ffef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0079fff0 MOV dword ptr FS:[0x0],ECX */
    {   /* 0079fff7 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0079fffa RET */
}
bool unit_0079f8b2(X86* c, uint32_t va) {
    switch (va) {
    case 0x79f8b2: fn_0079f8b2(c); return true;
    case 0x79f8bc: fn_0079f8bc(c); return true;
    case 0x79f940: fn_0079f940(c); return true;
    case 0x79f94e: fn_0079f94e(c); return true;
    case 0x79f952: fn_0079f952(c); return true;
    case 0x79f959: fn_0079f959(c); return true;
    case 0x79f960: fn_0079f960(c); return true;
    case 0x79f967: fn_0079f967(c); return true;
    case 0x79f974: fn_0079f974(c); return true;
    case 0x79f980: fn_0079f980(c); return true;
    case 0x79f98b: fn_0079f98b(c); return true;
    case 0x79f992: fn_0079f992(c); return true;
    case 0x79f9a0: fn_0079f9a0(c); return true;
    case 0x79f9ae: fn_0079f9ae(c); return true;
    case 0x79f9b9: fn_0079f9b9(c); return true;
    case 0x79f9cd: fn_0079f9cd(c); return true;
    case 0x79f9d1: fn_0079f9d1(c); return true;
    case 0x79f9dc: fn_0079f9dc(c); return true;
    case 0x79f9e4: fn_0079f9e4(c); return true;
    case 0x79f9ec: fn_0079f9ec(c); return true;
    case 0x79fa60: fn_0079fa60(c); return true;
    case 0x79fa6f: fn_0079fa6f(c); return true;
    case 0x79fa76: fn_0079fa76(c); return true;
    case 0x79fa7c: fn_0079fa7c(c); return true;
    case 0x79fa85: fn_0079fa85(c); return true;
    case 0x79fa8b: fn_0079fa8b(c); return true;
    case 0x79fa90: fn_0079fa90(c); return true;
    case 0x79fa97: fn_0079fa97(c); return true;
    case 0x79faa0: fn_0079faa0(c); return true;
    case 0x79faa4: fn_0079faa4(c); return true;
    case 0x79faa8: fn_0079faa8(c); return true;
    case 0x79fab5: fn_0079fab5(c); return true;
    case 0x79fab8: fn_0079fab8(c); return true;
    case 0x79fac0: fn_0079fac0(c); return true;
    case 0x79fad1: fn_0079fad1(c); return true;
    case 0x79faeb: fn_0079faeb(c); return true;
    case 0x79faf4: fn_0079faf4(c); return true;
    case 0x79fafe: fn_0079fafe(c); return true;
    case 0x79fb0c: fn_0079fb0c(c); return true;
    case 0x79fb14: fn_0079fb14(c); return true;
    case 0x79fb1d: fn_0079fb1d(c); return true;
    case 0x79fb30: fn_0079fb30(c); return true;
    case 0x79fb3d: fn_0079fb3d(c); return true;
    case 0x79fb41: fn_0079fb41(c); return true;
    case 0x79fb48: fn_0079fb48(c); return true;
    case 0x79fb4c: fn_0079fb4c(c); return true;
    case 0x79fb50: fn_0079fb50(c); return true;
    case 0x79fb57: fn_0079fb57(c); return true;
    case 0x79fb5e: fn_0079fb5e(c); return true;
    case 0x79fb60: fn_0079fb60(c); return true;
    case 0x79fb66: fn_0079fb66(c); return true;
    case 0x79fb6e: fn_0079fb6e(c); return true;
    case 0x79fb78: fn_0079fb78(c); return true;
    case 0x79fb91: fn_0079fb91(c); return true;
    case 0x79fb95: fn_0079fb95(c); return true;
    case 0x79fba0: fn_0079fba0(c); return true;
    case 0x79fba8: fn_0079fba8(c); return true;
    case 0x79fbb5: fn_0079fbb5(c); return true;
    case 0x79fbbd: fn_0079fbbd(c); return true;
    case 0x79fbc1: fn_0079fbc1(c); return true;
    case 0x79fbd0: fn_0079fbd0(c); return true;
    case 0x79fbe0: fn_0079fbe0(c); return true;
    case 0x79fbf0: fn_0079fbf0(c); return true;
    case 0x79fc00: fn_0079fc00(c); return true;
    case 0x79fc10: fn_0079fc10(c); return true;
    case 0x79fc17: fn_0079fc17(c); return true;
    case 0x79fc22: fn_0079fc22(c); return true;
    case 0x79fc30: fn_0079fc30(c); return true;
    case 0x79fc33: fn_0079fc33(c); return true;
    case 0x79fc36: fn_0079fc36(c); return true;
    case 0x79fc42: fn_0079fc42(c); return true;
    case 0x79fc4c: fn_0079fc4c(c); return true;
    case 0x79fc58: fn_0079fc58(c); return true;
    case 0x79fc62: fn_0079fc62(c); return true;
    case 0x79fc6e: fn_0079fc6e(c); return true;
    case 0x79fc71: fn_0079fc71(c); return true;
    case 0x79fc80: fn_0079fc80(c); return true;
    case 0x79fc92: fn_0079fc92(c); return true;
    case 0x79fcaa: fn_0079fcaa(c); return true;
    case 0x79fcb2: fn_0079fcb2(c); return true;
    case 0x79fd01: fn_0079fd01(c); return true;
    case 0x79fd68: fn_0079fd68(c); return true;
    case 0x79fd85: fn_0079fd85(c); return true;
    case 0x79fd98: fn_0079fd98(c); return true;
    case 0x79fdad: fn_0079fdad(c); return true;
    case 0x79fdb6: fn_0079fdb6(c); return true;
    case 0x79fdd5: fn_0079fdd5(c); return true;
    case 0x79fdea: fn_0079fdea(c); return true;
    case 0x79fe03: fn_0079fe03(c); return true;
    case 0x79fe30: fn_0079fe30(c); return true;
    case 0x79fe41: fn_0079fe41(c); return true;
    case 0x79fe48: fn_0079fe48(c); return true;
    case 0x79fe52: fn_0079fe52(c); return true;
    case 0x79fe5f: fn_0079fe5f(c); return true;
    case 0x79fe6b: fn_0079fe6b(c); return true;
    case 0x79fe82: fn_0079fe82(c); return true;
    case 0x79fe86: fn_0079fe86(c); return true;
    case 0x79fe87: fn_0079fe87(c); return true;
    case 0x79fedb: fn_0079fedb(c); return true;
    case 0x79ff08: fn_0079ff08(c); return true;
    case 0x79ff7c: fn_0079ff7c(c); return true;
    case 0x79ff98: fn_0079ff98(c); return true;
    case 0x79ffa0: fn_0079ffa0(c); return true;
    case 0x79ffbe: fn_0079ffbe(c); return true;
    default: return false;
    }
}
