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
__attribute__((noinline)) void fn_006dd8b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006dd8b0 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 006dd8b4 MOV ECX,dword ptr [EAX + 0x1c] */
    {   /* 006dd8b7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dd8b9u; recomp_jump(c, 0x6dd8c0u); return; }  /* 006dd8b9 JE 0x6dd8c0 */
    c->eip = 0x6dd8b9u; recomp_jump(c, 0x6dd8bbu); return;
}
__attribute__((noinline)) void fn_006dd8bb(X86 *RECOMP_CTX c) {
    {   /* 006dd8bb XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006dd8bd RET 0x8 */
}
__attribute__((noinline)) void fn_006dd8c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 006dd8c0 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32(c->r[1]);  /* 006dd8c4 MOV EDX,dword ptr [ECX] */
    {   /* 006dd8c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dd8c7 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dd8cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dd8c7u; recomp_jump(c, 0x6dd8cau); return;
}
__attribute__((noinline)) void fn_006dd8ca(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006dd8ca MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006dd8cc RET 0x8 */
}
__attribute__((noinline)) void fn_006dd8d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 006dd8d0 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[1] + 0x1cu));  /* 006dd8d4 MOV EAX,dword ptr [ECX + 0x1c] */
    {   /* 006dd8d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6dd8d9u; recomp_jump(c, 0x6dd8e0u); return; }  /* 006dd8d9 JNE 0x6dd8e0 */
    c->eip = 0x6dd8d9u; recomp_jump(c, 0x6dd8dbu); return;
}
__attribute__((noinline)) void fn_006dd8db(X86 *RECOMP_CTX c) {
    {   /* 006dd8db XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dd8dd RET 0x4 */
}
__attribute__((noinline)) void fn_006dd8e0(X86 *RECOMP_CTX c) {
    {   /* 006dd8e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 006dd8e1 MOV ESI,dword ptr [EAX + 0x4] */
    c->r[0] = rd32(c->r[6]);  /* 006dd8e4 MOV EAX,dword ptr [ESI] */
    {   /* 006dd8e6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006dd8e7 MOV ECX,ESI */
    {   /* 006dd8e9 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x6dd8ecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dd8e9u; recomp_jump(c, 0x6dd8ecu); return;
}
__attribute__((noinline)) void fn_006dd8ec(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 006dd8ec MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 006dd8ef TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6dd8f1u; recomp_jump(c, 0x6dd8f9u); return; }  /* 006dd8f1 JNE 0x6dd8f9 */
    c->eip = 0x6dd8f1u; recomp_jump(c, 0x6dd8f3u); return;
}
__attribute__((noinline)) void fn_006dd8f3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006dd8f3 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006dd8f5 MOV ECX,ESI */
    {   /* 006dd8f7 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6dd8f9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dd8f7u; recomp_jump(c, 0x6dd8f9u); return;
}
__attribute__((noinline)) void fn_006dd8f9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006dd8f9 MOV AL,0x1 */
    {   /* 006dd8fb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dd8fc RET 0x4 */
}
__attribute__((noinline)) void fn_006dd900(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 006dd900 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 006dd904 MOV EAX,dword ptr [ECX + 0x8] */
    {   /* 006dd907 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dd908 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dd909 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + 0xcu));  /* 006dd90a MOV ESI,dword ptr [ECX + 0xc] */
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 006dd90d MOV ECX,dword ptr [ESI + 0x28] */
    c->r[5] = rd32((c->r[1] + 0x4u));  /* 006dd910 MOV EBP,dword ptr [ECX + 0x4] */
    {   /* 006dd913 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dd915 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6dd917u; recomp_jump(c, 0x6dd94bu); return; }  /* 006dd917 JBE 0x6dd94b */
    c->eip = 0x6dd917u; recomp_jump(c, 0x6dd919u); return;
}
__attribute__((noinline)) void fn_006dd919(X86 *RECOMP_CTX c) {
    {   /* 006dd919 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 006dd91a MOV EDI,EAX */
    c->r[4] = c->r[4];  /* 006dd91c LEA ESP,dword ptr [ESP] */
    c->eip = 0x6dd91cu; recomp_jump(c, 0x6dd920u); return;
}
__attribute__((noinline)) void fn_006dd920(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 006dd920 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 006dd923 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dd925u; recomp_jump(c, 0x6dd932u); return; }  /* 006dd925 JE 0x6dd932 */
    c->eip = 0x6dd925u; recomp_jump(c, 0x6dd927u); return;
}
__attribute__((noinline)) void fn_006dd927(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 006dd927 MOV ECX,dword ptr [EAX + 0x4] */
    c->r[2] = rd32(c->r[1]);  /* 006dd92a MOV EDX,dword ptr [ECX] */
    {   /* 006dd92c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dd92d CALL dword ptr [EDX + 0x10] */
        uint32_t t_ = rd32((c->r[2] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dd930u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dd92du; recomp_jump(c, 0x6dd930u); return;
}
__attribute__((noinline)) void fn_006dd930(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006dd930 MOV BL,0x1 */
    c->eip = 0x6dd930u; recomp_jump(c, 0x6dd932u); return;
}
__attribute__((noinline)) void fn_006dd932(X86 *RECOMP_CTX c) {
    {   /* 006dd932 ADD ESI,0x2c */
        uint32_t a_ = c->r[6], b_ = 0x2cu;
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
    {   /* 006dd935 DEC EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6dd936u; recomp_jump(c, 0x6dd920u); return; }  /* 006dd936 JNE 0x6dd920 */
    c->eip = 0x6dd936u; recomp_jump(c, 0x6dd938u); return;
}
__attribute__((noinline)) void fn_006dd938(X86 *RECOMP_CTX c) {
    {   /* 006dd938 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dd93a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x6dd93bu; recomp_jump(c, 0x6dd94bu); return; }  /* 006dd93b JE 0x6dd94b */
    c->eip = 0x6dd93bu; recomp_jump(c, 0x6dd93du); return;
}
__attribute__((noinline)) void fn_006dd93d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 006dd93d MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 006dd940 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6dd942u; recomp_jump(c, 0x6dd94bu); return; }  /* 006dd942 JNE 0x6dd94b */
    c->eip = 0x6dd942u; recomp_jump(c, 0x6dd944u); return;
}
__attribute__((noinline)) void fn_006dd944(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[5]);  /* 006dd944 MOV EAX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 006dd947 MOV ECX,EBP */
    {   /* 006dd949 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6dd94bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dd949u; recomp_jump(c, 0x6dd94bu); return;
}
__attribute__((noinline)) void fn_006dd94b(X86 *RECOMP_CTX c) {
    {   /* 006dd94b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006dd94c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 006dd94d MOV AL,BL */
    {   /* 006dd94f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dd950 RET 0x4 */
}
__attribute__((noinline)) void fn_006dd960(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 006dd960 MOV AL,byte ptr [ESP + 0x4] */
    wr8((c->r[1] + 0x18u), (uint8_t)((uint8_t)c->r[0]));  /* 006dd964 MOV byte ptr [ECX + 0x18],AL */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dd967 RET 0x4 */
}
__attribute__((noinline)) void fn_006dd970(X86 *RECOMP_CTX c) {
    {   /* 006dd970 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dd971 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006dd972 MOV ESI,ECX */
    c->r[3] = rd32((c->r[6] + 0xcu));  /* 006dd974 MOV EBX,dword ptr [ESI + 0xc] */
    {   /* 006dd977 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dd978 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dd97a TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa3840cu));  /* 006dd97c MOV dword ptr [ESI],0xa3840c */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6dd982u; recomp_jump(c, 0x6dd99au); return; }  /* 006dd982 JBE 0x6dd99a */
    c->eip = 0x6dd982u; recomp_jump(c, 0x6dd984u); return;
}
__attribute__((noinline)) void fn_006dd984(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 006dd984 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[1] = rd32((c->r[0] + c->r[7] * 4u));  /* 006dd987 MOV ECX,dword ptr [EAX + EDI*0x4] */
    {   /* 006dd98a TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dd98cu; recomp_jump(c, 0x6dd995u); return; }  /* 006dd98c JE 0x6dd995 */
    c->eip = 0x6dd98cu; recomp_jump(c, 0x6dd98eu); return;
}
__attribute__((noinline)) void fn_006dd98e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 006dd98e MOV EDX,dword ptr [ECX] */
    {   /* 006dd990 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dd992 CALL dword ptr [EDX + 0x24] */
        uint32_t t_ = rd32((c->r[2] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dd995u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dd992u; recomp_jump(c, 0x6dd995u); return;
}
__attribute__((noinline)) void fn_006dd995(X86 *RECOMP_CTX c) {
    {   /* 006dd995 INC EDI */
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
    {   /* 006dd996 CMP EDI,EBX */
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
    if (c->eflags_cf) { c->eip = 0x6dd998u; recomp_jump(c, 0x6dd984u); return; }  /* 006dd998 JB 0x6dd984 */
    c->eip = 0x6dd998u; recomp_jump(c, 0x6dd99au); return;
}
__attribute__((noinline)) void fn_006dd99a(X86 *RECOMP_CTX c) {
    {   /* 006dd99a CALL 0x6e2280 */
        c->r[4] -= 4; wr32(c->r[4], 0x6dd99fu);
        recomp_call(c, 0x6e2280u);
    }
    c->eip = 0x6dd99au; recomp_jump(c, 0x6dd99fu); return;
}
__attribute__((noinline)) void fn_006dd99f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 006dd99f MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 006dd9a2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dd9a4u; recomp_jump(c, 0x6dd9acu); return; }  /* 006dd9a4 JE 0x6dd9ac */
    c->eip = 0x6dd9a4u; recomp_jump(c, 0x6dd9a6u); return;
}
__attribute__((noinline)) void fn_006dd9a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006dd9a6 MOV ECX,dword ptr [EAX] */
    {   /* 006dd9a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dd9a9 CALL dword ptr [ECX + 0x8] */
        uint32_t t_ = rd32((c->r[1] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dd9acu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dd9a9u; recomp_jump(c, 0x6dd9acu); return;
}
__attribute__((noinline)) void fn_006dd9ac(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 006dd9ac MOV EDX,dword ptr [ESI + 0x4] */
    {   /* 006dd9af PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dd9b0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6dd9b5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6dd9b0u; recomp_jump(c, 0x6dd9b5u); return;
}
__attribute__((noinline)) void fn_006dd9b5(X86 *RECOMP_CTX c) {
    {   /* 006dd9b5 ADD ESP,0x4 */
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
    {   /* 006dd9b8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = c->r[6];  /* 006dd9b9 MOV ECX,ESI */
    {   /* 006dd9bb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006dd9bc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6dd9bdu; recomp_jump(c, 0x744d60u); return;  /* 006dd9bd JMP 0x744d60 */
}
__attribute__((noinline)) void fn_006dd9d0(X86 *RECOMP_CTX c) {
    {   /* 006dd9d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dd9d1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dd9d2 PUSH 0x1c */
        uint32_t v_ = 0x1cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dd9d4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6dd9d9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6dd9d4u; recomp_jump(c, 0x6dd9d9u); return;
}
__attribute__((noinline)) void fn_006dd9d9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006dd9d9 MOV ESI,EAX */
    {   /* 006dd9db XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dd9dd ADD ESP,0x4 */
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
    {   /* 006dd9e0 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6dd9e2u; recomp_jump(c, 0x6dda05u); return; }  /* 006dd9e2 JE 0x6dda05 */
    c->eip = 0x6dd9e2u; recomp_jump(c, 0x6dd9e4u); return;
}
__attribute__((noinline)) void fn_006dd9e4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006dd9e4 MOV ECX,ESI */
    {   /* 006dd9e6 CALL 0x744d50 */
        c->r[4] -= 4; wr32(c->r[4], 0x6dd9ebu);
        recomp_call(c, 0x744d50u);
    }
    c->eip = 0x6dd9e6u; recomp_jump(c, 0x6dd9ebu); return;
}
__attribute__((noinline)) void fn_006dd9eb(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa3840cu));  /* 006dd9eb MOV dword ptr [ESI],0xa3840c */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 006dd9f1 MOV dword ptr [ESI + 0x4],EBX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 006dd9f4 MOV dword ptr [ESI + 0x8],EBX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 006dd9f7 MOV dword ptr [ESI + 0xc],EBX */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[3]));  /* 006dd9fa MOV dword ptr [ESI + 0x10],EBX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[3]));  /* 006dd9fd MOV dword ptr [ESI + 0x14],EBX */
    wr8((c->r[6] + 0x18u), (uint8_t)((uint8_t)c->r[3]));  /* 006dda00 MOV byte ptr [ESI + 0x18],BL */
    c->eip = 0x6dda03u; recomp_jump(c, 0x6dda07u); return;  /* 006dda03 JMP 0x6dda07 */
}
__attribute__((noinline)) void fn_006dda05(X86 *RECOMP_CTX c) {
    {   /* 006dda05 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6dda05u; recomp_jump(c, 0x6dda07u); return;
}
__attribute__((noinline)) void fn_006dda07(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006dda07 MOV EAX,dword ptr [ESP + 0xc] */
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 006dda0b MOV dword ptr [ESI + 0x10],EAX */
    c->r[1] = rd32(c->r[0]);  /* 006dda0e MOV ECX,dword ptr [EAX] */
    {   /* 006dda10 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dda11 CALL dword ptr [ECX + 0x4] */
        uint32_t t_ = rd32((c->r[1] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dda14u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dda11u; recomp_jump(c, 0x6dda14u); return;
}
__attribute__((noinline)) void fn_006dda14(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006dda14 MOV EDX,dword ptr [ESP + 0x10] */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[2]));  /* 006dda18 MOV dword ptr [ESI + 0x14],EDX */
    c->r[0] = c->r[6];  /* 006dda1b MOV EAX,ESI */
    {   /* 006dda1d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006dda1e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006dda1f RET */
}
__attribute__((noinline)) void fn_006dda20(X86 *RECOMP_CTX c) {
    {   /* 006dda20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dda21 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006dda22 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006dda26 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 006dda28 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x6dda2au; recomp_jump(c, 0x6dda71u); return; }  /* 006dda2a JE 0x6dda71 */
    c->eip = 0x6dda2au; recomp_jump(c, 0x6dda2cu); return;
}
__attribute__((noinline)) void fn_006dda2c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006dda2c MOV EAX,dword ptr [ESI] */
    {   /* 006dda2e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dda2f CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x6dda32u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dda2fu; recomp_jump(c, 0x6dda32u); return;
}
__attribute__((noinline)) void fn_006dda32(X86 *RECOMP_CTX c) {
    {   /* 006dda32 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dda34u; recomp_jump(c, 0x6dda71u); return; }  /* 006dda34 JE 0x6dda71 */
    c->eip = 0x6dda34u; recomp_jump(c, 0x6dda36u); return;
}
__attribute__((noinline)) void fn_006dda36(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 006dda36 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 006dda39 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dda3b TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6dda3du; recomp_jump(c, 0x6dda4eu); return; }  /* 006dda3d JBE 0x6dda4e */
    c->eip = 0x6dda3du; recomp_jump(c, 0x6dda3fu); return;
}
__attribute__((noinline)) void fn_006dda3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 006dda3f MOV ECX,dword ptr [ESI + 0x4] */
    c->eip = 0x6dda3fu; recomp_jump(c, 0x6dda42u); return;
}
__attribute__((noinline)) void fn_006dda42(X86 *RECOMP_CTX c) {
    {   /* 006dda42 CMP dword ptr [ECX],EDI */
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
    if (c->eflags_zf) { c->eip = 0x6dda44u; recomp_jump(c, 0x6dda51u); return; }  /* 006dda44 JE 0x6dda51 */
    c->eip = 0x6dda44u; recomp_jump(c, 0x6dda46u); return;
}
__attribute__((noinline)) void fn_006dda46(X86 *RECOMP_CTX c) {
    {   /* 006dda46 INC EAX */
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
    {   /* 006dda47 ADD ECX,0x4 */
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
    {   /* 006dda4a CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x6dda4cu; recomp_jump(c, 0x6dda42u); return; }  /* 006dda4c JB 0x6dda42 */
    c->eip = 0x6dda4cu; recomp_jump(c, 0x6dda4eu); return;
}
__attribute__((noinline)) void fn_006dda4e(X86 *RECOMP_CTX c) {
    {   /* 006dda4e OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6dda4eu; recomp_jump(c, 0x6dda51u); return;
}
__attribute__((noinline)) void fn_006dda51(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 006dda51 MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 006dda54 DEC ECX */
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
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 006dda55 MOV dword ptr [ESI + 0xc],ECX */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 006dda58 MOV ESI,dword ptr [ESI + 0x4] */
    c->r[1] = rd32((c->r[6] + c->r[1] * 4u));  /* 006dda5b MOV ECX,dword ptr [ESI + ECX*0x4] */
    wr32((c->r[6] + c->r[0] * 4u), (uint32_t)(c->r[1]));  /* 006dda5e MOV dword ptr [ESI + EAX*0x4],ECX */
    c->r[2] = rd32(c->r[7]);  /* 006dda61 MOV EDX,dword ptr [EDI] */
    {   /* 006dda63 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006dda65 MOV ECX,EDI */
    {   /* 006dda67 CALL dword ptr [EDX + 0x24] */
        uint32_t t_ = rd32((c->r[2] + 0x24u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dda6au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dda67u; recomp_jump(c, 0x6dda6au); return;
}
__attribute__((noinline)) void fn_006dda6a(X86 *RECOMP_CTX c) {
    {   /* 006dda6a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006dda6b MOV AL,0x1 */
    {   /* 006dda6d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dda6e RET 0x4 */
}
__attribute__((noinline)) void fn_006dda71(X86 *RECOMP_CTX c) {
    {   /* 006dda71 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006dda72 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dda74 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dda75 RET 0x4 */
}
__attribute__((noinline)) void fn_006dda80(X86 *RECOMP_CTX c) {
    {   /* 006dda80 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 006dda81 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 006dda85 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dda87u; recomp_jump(c, 0x6ddaddu); return; }  /* 006dda87 JE 0x6ddadd */
    c->eip = 0x6dda87u; recomp_jump(c, 0x6dda89u); return;
}
__attribute__((noinline)) void fn_006dda89(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 006dda89 MOV AL,byte ptr [ESP + 0x14] */
    {   /* 006dda8d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dda8fu; recomp_jump(c, 0x6ddaddu); return; }  /* 006dda8f JE 0x6ddadd */
    c->eip = 0x6dda8fu; recomp_jump(c, 0x6dda91u); return;
}
__attribute__((noinline)) void fn_006dda91(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0xcu));  /* 006dda91 MOV EAX,dword ptr [EBP + 0xc] */
    {   /* 006dda94 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dda96u; recomp_jump(c, 0x6ddaddu); return; }  /* 006dda96 JE 0x6ddadd */
    c->eip = 0x6dda96u; recomp_jump(c, 0x6dda98u); return;
}
__attribute__((noinline)) void fn_006dda98(X86 *RECOMP_CTX c) {
    {   /* 006dda98 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0xcu));  /* 006dda99 MOV ESI,dword ptr [EAX + 0xc] */
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 006dda9c MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 006dda9f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ddaa1u; recomp_jump(c, 0x6ddaaau); return; }  /* 006ddaa1 JE 0x6ddaaa */
    c->eip = 0x6ddaa1u; recomp_jump(c, 0x6ddaa3u); return;
}
__attribute__((noinline)) void fn_006ddaa3(X86 *RECOMP_CTX c) {
    {   /* 006ddaa3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ddaa4 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ddaa6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 006ddaa7 RET 0x18 */
}
__attribute__((noinline)) void fn_006ddaaa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 006ddaaa MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 006ddaad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ddaafu; recomp_jump(c, 0x6ddad6u); return; }  /* 006ddaaf JBE 0x6ddad6 */
    c->eip = 0x6ddaafu; recomp_jump(c, 0x6ddab1u); return;
}
__attribute__((noinline)) void fn_006ddab1(X86 *RECOMP_CTX c) {
    {   /* 006ddab1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddab2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 006ddab3 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[3] = c->r[0];  /* 006ddab7 MOV EBX,EAX */
    c->r[4] = c->r[4];  /* 006ddab9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x6ddab9u; recomp_jump(c, 0x6ddac0u); return;
}
__attribute__((noinline)) void fn_006ddac0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006ddac0 MOV ECX,dword ptr [ESP + 0x18] */
    c->r[0] = rd32(c->r[7]);  /* 006ddac4 MOV EAX,dword ptr [EDI] */
    {   /* 006ddac6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddac7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddac8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006ddac9 MOV ECX,EDI */
    {   /* 006ddacb CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ddaceu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ddacbu; recomp_jump(c, 0x6ddaceu); return;
}
__attribute__((noinline)) void fn_006ddace(X86 *RECOMP_CTX c) {
    {   /* 006ddace ADD ESI,0x2c */
        uint32_t a_ = c->r[6], b_ = 0x2cu;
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
    {   /* 006ddad1 DEC EBX */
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
    if (!c->eflags_zf) { c->eip = 0x6ddad2u; recomp_jump(c, 0x6ddac0u); return; }  /* 006ddad2 JNE 0x6ddac0 */
    c->eip = 0x6ddad2u; recomp_jump(c, 0x6ddad4u); return;
}
__attribute__((noinline)) void fn_006ddad4(X86 *RECOMP_CTX c) {
    {   /* 006ddad4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ddad5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6ddad5u; recomp_jump(c, 0x6ddad6u); return;
}
__attribute__((noinline)) void fn_006ddad6(X86 *RECOMP_CTX c) {
    {   /* 006ddad6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006ddad7 MOV AL,0x1 */
    {   /* 006ddad9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 006ddada RET 0x18 */
}
__attribute__((noinline)) void fn_006ddadd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 006ddadd MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[0] + 0x38u));  /* 006ddae1 MOV ECX,dword ptr [EAX + 0x38] */
    {   /* 006ddae4 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ddae6u; recomp_jump(c, 0x6ddaeeu); return; }  /* 006ddae6 JE 0x6ddaee */
    c->eip = 0x6ddae6u; recomp_jump(c, 0x6ddae8u); return;
}
__attribute__((noinline)) void fn_006ddae8(X86 *RECOMP_CTX c) {
    {   /* 006ddae8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ddaea POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 006ddaeb RET 0x18 */
}
__attribute__((noinline)) void fn_006ddaee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006ddaee MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 006ddaf2 MOV EDX,dword ptr [ECX] */
    {   /* 006ddaf4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddaf6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddaf7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddaf8 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ddafbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ddaf8u; recomp_jump(c, 0x6ddafbu); return;
}
__attribute__((noinline)) void fn_006ddafb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006ddafb MOV AL,0x1 */
    {   /* 006ddafd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 006ddafe RET 0x18 */
}
__attribute__((noinline)) void fn_006ddb10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006ddb10 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 006ddb14 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ddb16u; recomp_jump(c, 0x6ddb1fu); return; }  /* 006ddb16 JE 0x6ddb1f */
    c->eip = 0x6ddb16u; recomp_jump(c, 0x6ddb18u); return;
}
__attribute__((noinline)) void fn_006ddb18(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 006ddb18 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 006ddb1b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ddb1du; recomp_jump(c, 0x6ddb4eu); return; }  /* 006ddb1d JNE 0x6ddb4e */
    c->eip = 0x6ddb1du; recomp_jump(c, 0x6ddb1fu); return;
}
__attribute__((noinline)) void fn_006ddb1f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 006ddb1f MOV ECX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[1] + 0x38u));  /* 006ddb23 MOV EAX,dword ptr [ECX + 0x38] */
    {   /* 006ddb26 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ddb28u; recomp_jump(c, 0x6ddb2fu); return; }  /* 006ddb28 JNE 0x6ddb2f */
    c->eip = 0x6ddb28u; recomp_jump(c, 0x6ddb2au); return;
}
__attribute__((noinline)) void fn_006ddb2a(X86 *RECOMP_CTX c) {
    {   /* 006ddb2a XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006ddb2c RET 0x8 */
}
__attribute__((noinline)) void fn_006ddb2f(X86 *RECOMP_CTX c) {
    {   /* 006ddb2f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x4u));  /* 006ddb30 MOV ESI,dword ptr [EAX + 0x4] */
    c->r[0] = rd32(c->r[6]);  /* 006ddb33 MOV EAX,dword ptr [ESI] */
    {   /* 006ddb35 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ddb36 MOV ECX,ESI */
    {   /* 006ddb38 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ddb3bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ddb38u; recomp_jump(c, 0x6ddb3bu); return;
}
__attribute__((noinline)) void fn_006ddb3b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 006ddb3b MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 006ddb3e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6ddb40u; recomp_jump(c, 0x6ddb48u); return; }  /* 006ddb40 JNE 0x6ddb48 */
    c->eip = 0x6ddb40u; recomp_jump(c, 0x6ddb42u); return;
}
__attribute__((noinline)) void fn_006ddb42(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006ddb42 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006ddb44 MOV ECX,ESI */
    {   /* 006ddb46 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6ddb48u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ddb46u; recomp_jump(c, 0x6ddb48u); return;
}
__attribute__((noinline)) void fn_006ddb48(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006ddb48 MOV AL,0x1 */
    {   /* 006ddb4a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006ddb4b RET 0x8 */
}
__attribute__((noinline)) void fn_006ddb4e(X86 *RECOMP_CTX c) {
    {   /* 006ddb4e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddb4f CALL 0x6dd900 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddb54u);
        recomp_call(c, 0x6dd900u);
    }
    c->eip = 0x6ddb4fu; recomp_jump(c, 0x6ddb54u); return;
}
__attribute__((noinline)) void fn_006ddb54(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006ddb54 RET 0x8 */
}
__attribute__((noinline)) void fn_006ddb60(X86 *RECOMP_CTX c) {
    {   /* 006ddb60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ddb61 MOV ESI,ECX */
    {   /* 006ddb63 CALL 0x6dd970 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddb68u);
        recomp_call(c, 0x6dd970u);
    }
    c->eip = 0x6ddb63u; recomp_jump(c, 0x6ddb68u); return;
}
__attribute__((noinline)) void fn_006ddb68(X86 *RECOMP_CTX c) {
    {   /* 006ddb68 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ddb6du; recomp_jump(c, 0x6ddb78u); return; }  /* 006ddb6d JE 0x6ddb78 */
    c->eip = 0x6ddb6du; recomp_jump(c, 0x6ddb6fu); return;
}
__attribute__((noinline)) void fn_006ddb6f(X86 *RECOMP_CTX c) {
    {   /* 006ddb6f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddb70 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddb75u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6ddb70u; recomp_jump(c, 0x6ddb75u); return;
}
__attribute__((noinline)) void fn_006ddb75(X86 *RECOMP_CTX c) {
    {   /* 006ddb75 ADD ESP,0x4 */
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
    c->eip = 0x6ddb75u; recomp_jump(c, 0x6ddb78u); return;
}
__attribute__((noinline)) void fn_006ddb78(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006ddb78 MOV EAX,ESI */
    {   /* 006ddb7a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ddb7b RET 0x4 */
}
__attribute__((noinline)) void fn_006ddb80(X86 *RECOMP_CTX c) {
    {   /* 006ddb80 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006ddb81 MOV EBX,ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 006ddb83 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 006ddb87 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ddb89 SUB ECX,EAX */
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
    {   /* 006ddb8b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x6ddb8cu; recomp_jump(c, 0x6ddba2u); return; }  /* 006ddb8c JE 0x6ddba2 */
    c->eip = 0x6ddb8cu; recomp_jump(c, 0x6ddb8eu); return;
}
__attribute__((noinline)) void fn_006ddb8e(X86 *RECOMP_CTX c) {
    {   /* 006ddb8e DEC ECX */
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
    if (c->eflags_zf) { c->eip = 0x6ddb8fu; recomp_jump(c, 0x6ddb9bu); return; }  /* 006ddb8f JE 0x6ddb9b */
    c->eip = 0x6ddb8fu; recomp_jump(c, 0x6ddb91u); return;
}
__attribute__((noinline)) void fn_006ddb91(X86 *RECOMP_CTX c) {
    {   /* 006ddb91 DEC ECX */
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
    if (!c->eflags_zf) { c->eip = 0x6ddb92u; recomp_jump(c, 0x6ddc09u); return; }  /* 006ddb92 JNE 0x6ddc09 */
    c->eip = 0x6ddb92u; recomp_jump(c, 0x6ddb94u); return;
}
__attribute__((noinline)) void fn_006ddb94(X86 *RECOMP_CTX c) {
    {   /* 006ddb94 CALL 0x6e3ab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddb99u);
        recomp_call(c, 0x6e3ab0u);
    }
    c->eip = 0x6ddb94u; recomp_jump(c, 0x6ddb99u); return;
}
__attribute__((noinline)) void fn_006ddb99(X86 *RECOMP_CTX c) {
    c->eip = 0x6ddb99u; recomp_jump(c, 0x6ddba7u); return;  /* 006ddb99 JMP 0x6ddba7 */
}
__attribute__((noinline)) void fn_006ddb9b(X86 *RECOMP_CTX c) {
    {   /* 006ddb9b CALL 0x6e2cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddba0u);
        recomp_call(c, 0x6e2cc0u);
    }
    c->eip = 0x6ddb9bu; recomp_jump(c, 0x6ddba0u); return;
}
__attribute__((noinline)) void fn_006ddba0(X86 *RECOMP_CTX c) {
    c->eip = 0x6ddba0u; recomp_jump(c, 0x6ddba7u); return;  /* 006ddba0 JMP 0x6ddba7 */
}
__attribute__((noinline)) void fn_006ddba2(X86 *RECOMP_CTX c) {
    {   /* 006ddba2 CALL 0x6e2bb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddba7u);
        recomp_call(c, 0x6e2bb0u);
    }
    c->eip = 0x6ddba2u; recomp_jump(c, 0x6ddba7u); return;
}
__attribute__((noinline)) void fn_006ddba7(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006ddba7 MOV EDI,EAX */
    {   /* 006ddba9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ddbabu; recomp_jump(c, 0x6ddc07u); return; }  /* 006ddbab JE 0x6ddc07 */
    c->eip = 0x6ddbabu; recomp_jump(c, 0x6ddbadu); return;
}
__attribute__((noinline)) void fn_006ddbad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0xcu));  /* 006ddbad MOV ECX,dword ptr [EBX + 0xc] */
    {   /* 006ddbb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[3] + 0x4u);  /* 006ddbb1 LEA ESI,dword ptr [EBX + 0x4] */
    {   /* 006ddbb4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ddbb6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ddbb8u; recomp_jump(c, 0x6ddbd2u); return; }  /* 006ddbb8 JBE 0x6ddbd2 */
    c->eip = 0x6ddbb8u; recomp_jump(c, 0x6ddbbau); return;
}
__attribute__((noinline)) void fn_006ddbba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006ddbba MOV EDX,dword ptr [ESI] */
    c->r[4] = c->r[4];  /* 006ddbbc LEA ESP,dword ptr [ESP] */
    c->eip = 0x6ddbbcu; recomp_jump(c, 0x6ddbc0u); return;
}
__attribute__((noinline)) void fn_006ddbc0(X86 *RECOMP_CTX c) {
    {   /* 006ddbc0 CMP dword ptr [EDX],EDI */
        uint32_t ad_ = c->r[2];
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
    if (c->eflags_zf) { c->eip = 0x6ddbc2u; recomp_jump(c, 0x6ddbceu); return; }  /* 006ddbc2 JE 0x6ddbce */
    c->eip = 0x6ddbc2u; recomp_jump(c, 0x6ddbc4u); return;
}
__attribute__((noinline)) void fn_006ddbc4(X86 *RECOMP_CTX c) {
    {   /* 006ddbc4 INC EAX */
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
    {   /* 006ddbc5 ADD EDX,0x4 */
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
    {   /* 006ddbc8 CMP EAX,ECX */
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
    if (c->eflags_cf) { c->eip = 0x6ddbcau; recomp_jump(c, 0x6ddbc0u); return; }  /* 006ddbca JB 0x6ddbc0 */
    c->eip = 0x6ddbcau; recomp_jump(c, 0x6ddbccu); return;
}
__attribute__((noinline)) void fn_006ddbcc(X86 *RECOMP_CTX c) {
    c->eip = 0x6ddbccu; recomp_jump(c, 0x6ddbd2u); return;  /* 006ddbcc JMP 0x6ddbd2 */
}
__attribute__((noinline)) void fn_006ddbce(X86 *RECOMP_CTX c) {
    {   /* 006ddbce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x6ddbd0u; recomp_jump(c, 0x6ddc06u); return; }  /* 006ddbd0 JGE 0x6ddc06 */
    c->eip = 0x6ddbd0u; recomp_jump(c, 0x6ddbd2u); return;
}
__attribute__((noinline)) void fn_006ddbd2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 006ddbd2 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 006ddbd5 CMP dword ptr [ESI + 0x8],EAX */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    if (!c->eflags_zf) { c->eip = 0x6ddbd8u; recomp_jump(c, 0x6ddbefu); return; }  /* 006ddbd8 JNE 0x6ddbef */
    c->eip = 0x6ddbd8u; recomp_jump(c, 0x6ddbdau); return;
}
__attribute__((noinline)) void fn_006ddbda(X86 *RECOMP_CTX c) {
    {   /* 006ddbda TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6ddbdcu; recomp_jump(c, 0x6ddbe2u); return; }  /* 006ddbdc JBE 0x6ddbe2 */
    c->eip = 0x6ddbdcu; recomp_jump(c, 0x6ddbdeu); return;
}
__attribute__((noinline)) void fn_006ddbde(X86 *RECOMP_CTX c) {
    {   /* 006ddbde ADD EAX,EAX */
        uint32_t a_ = c->r[0], b_ = c->r[0];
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
    c->eip = 0x6ddbe0u; recomp_jump(c, 0x6ddbe7u); return;  /* 006ddbe0 JMP 0x6ddbe7 */
}
__attribute__((noinline)) void fn_006ddbe2(X86 *RECOMP_CTX c) {
    c->r[0] = 0x1u;  /* 006ddbe2 MOV EAX,0x1 */
    c->eip = 0x6ddbe2u; recomp_jump(c, 0x6ddbe7u); return;
}
__attribute__((noinline)) void fn_006ddbe7(X86 *RECOMP_CTX c) {
    {   /* 006ddbe7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ddbe8 MOV ECX,ESI */
    {   /* 006ddbea CALL 0x6c43a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddbefu);
        recomp_call(c, 0x6c43a0u);
    }
    c->eip = 0x6ddbeau; recomp_jump(c, 0x6ddbefu); return;
}
__attribute__((noinline)) void fn_006ddbef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 006ddbef MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32(c->r[6]);  /* 006ddbf2 MOV ECX,dword ptr [ESI] */
    wr32((c->r[1] + c->r[0] * 4u), (uint32_t)(c->r[7]));  /* 006ddbf4 MOV dword ptr [ECX + EAX*0x4],EDI */
    {   /* 006ddbf7 INC dword ptr [ESI + 0x8] */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    c->r[0] = rd32((c->r[3] + 0x10u));  /* 006ddbfa MOV EAX,dword ptr [EBX + 0x10] */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[0]));  /* 006ddbfd MOV dword ptr [EDI + 0x8],EAX */
    c->r[2] = rd32(c->r[0]);  /* 006ddc00 MOV EDX,dword ptr [EAX] */
    {   /* 006ddc02 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddc03 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ddc06u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ddc03u; recomp_jump(c, 0x6ddc06u); return;
}
__attribute__((noinline)) void fn_006ddc06(X86 *RECOMP_CTX c) {
    {   /* 006ddc06 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6ddc06u; recomp_jump(c, 0x6ddc07u); return;
}
__attribute__((noinline)) void fn_006ddc07(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 006ddc07 MOV EAX,EDI */
    c->eip = 0x6ddc07u; recomp_jump(c, 0x6ddc09u); return;
}
__attribute__((noinline)) void fn_006ddc09(X86 *RECOMP_CTX c) {
    {   /* 006ddc09 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ddc0a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ddc0b RET 0x4 */
}
__attribute__((noinline)) void fn_006ddc10(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 006ddc10 MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 006ddc14 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[1] + 0x18u))) & 0xffu);  /* 006ddc16 MOV AL,byte ptr [ECX + 0x18] */
    {   /* 006ddc19 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddc1b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddc1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006ddc1e MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 006ddc22 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 006ddc23 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 006ddc27 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddc28 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddc29 CALL 0x6dda80 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddc2eu);
        recomp_call(c, 0x6dda80u);
    }
    c->eip = 0x6ddc29u; recomp_jump(c, 0x6ddc2eu); return;
}
__attribute__((noinline)) void fn_006ddc2e(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006ddc2e RET 0xc */
}
__attribute__((noinline)) void fn_006ddc40(X86 *RECOMP_CTX c) {
    {   /* 006ddc40 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 006ddc41 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 006ddc45 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x8acu));  /* 006ddc46 MOV EDI,dword ptr [ESI + 0x8ac] */
    {   /* 006ddc4c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddc4d CALL 0x6c4420 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddc52u);
        recomp_call(c, 0x6c4420u);
    }
    c->eip = 0x6ddc4du; recomp_jump(c, 0x6ddc52u); return;
}
__attribute__((noinline)) void fn_006ddc52(X86 *RECOMP_CTX c) {
    {   /* 006ddc52 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddc53 CALL 0x6d6e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddc58u);
        recomp_call(c, 0x6d6e90u);
    }
    c->eip = 0x6ddc53u; recomp_jump(c, 0x6ddc58u); return;
}
__attribute__((noinline)) void fn_006ddc58(X86 *RECOMP_CTX c) {
    {   /* 006ddc58 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xae71d4u, (uint32_t)(c->r[7]));  /* 006ddc59 MOV dword ptr [0xae71d4],EDI */
    {   /* 006ddc5f CALL 0x6e3c40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddc64u);
        recomp_call(c, 0x6e3c40u);
    }
    c->eip = 0x6ddc5fu; recomp_jump(c, 0x6ddc64u); return;
}
__attribute__((noinline)) void fn_006ddc64(X86 *RECOMP_CTX c) {
    {   /* 006ddc64 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddc65 CALL 0x6e48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddc6au);
        recomp_call(c, 0x6e48e0u);
    }
    c->eip = 0x6ddc65u; recomp_jump(c, 0x6ddc6au); return;
}
__attribute__((noinline)) void fn_006ddc6a(X86 *RECOMP_CTX c) {
    {   /* 006ddc6a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddc6b CALL 0x6d7760 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddc70u);
        recomp_call(c, 0x6d7760u);
    }
    c->eip = 0x6ddc6bu; recomp_jump(c, 0x6ddc70u); return;
}
__attribute__((noinline)) void fn_006ddc70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006ddc70 MOV EAX,dword ptr [EDI] */
    {   /* 006ddc72 ADD ESP,0x14 */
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
    c->r[1] = c->r[7];  /* 006ddc75 MOV ECX,EDI */
    {   /* 006ddc77 CALL dword ptr [EAX + 0x104] */
        uint32_t t_ = rd32((c->r[0] + 0x104u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ddc7du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ddc77u; recomp_jump(c, 0x6ddc7du); return;
}
__attribute__((noinline)) void fn_006ddc7d(X86 *RECOMP_CTX c) {
    {   /* 006ddc7d CALL 0x6e0ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddc82u);
        recomp_call(c, 0x6e0ea0u);
    }
    c->eip = 0x6ddc7du; recomp_jump(c, 0x6ddc82u); return;
}
__attribute__((noinline)) void fn_006ddc82(X86 *RECOMP_CTX c) {
    {   /* 006ddc82 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ddc84u; recomp_jump(c, 0x6ddc8eu); return; }  /* 006ddc84 JE 0x6ddc8e */
    c->eip = 0x6ddc84u; recomp_jump(c, 0x6ddc86u); return;
}
__attribute__((noinline)) void fn_006ddc86(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006ddc86 MOV EDX,dword ptr [EAX] */
    {   /* 006ddc88 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006ddc89 MOV ECX,EAX */
    {   /* 006ddc8b CALL dword ptr [EDX + 0x6c] */
        uint32_t t_ = rd32((c->r[2] + 0x6cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6ddc8eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ddc8bu; recomp_jump(c, 0x6ddc8eu); return;
}
__attribute__((noinline)) void fn_006ddc8e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae7248u);  /* 006ddc8e MOV EAX,dword ptr [0xae7248] */
    {   /* 006ddc93 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ddc95 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ddc96 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    if (!c->eflags_zf) { c->eip = 0x6ddc97u; recomp_jump(c, 0x6ddcc4u); return; }  /* 006ddc97 JNE 0x6ddcc4 */
    c->eip = 0x6ddc97u; recomp_jump(c, 0x6ddc99u); return;
}
__attribute__((noinline)) void fn_006ddc99(X86 *RECOMP_CTX c) {
    {   /* 006ddc99 PUSH 0x20 */
        uint32_t v_ = 0x20u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddc9b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddca0u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ddc9bu; recomp_jump(c, 0x6ddca0u); return;
}
__attribute__((noinline)) void fn_006ddca0(X86 *RECOMP_CTX c) {
    {   /* 006ddca0 ADD ESP,0x4 */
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
    {   /* 006ddca3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ddca5u; recomp_jump(c, 0x6ddcc7u); return; }  /* 006ddca5 JE 0x6ddcc7 */
    c->eip = 0x6ddca5u; recomp_jump(c, 0x6ddca7u); return;
}
__attribute__((noinline)) void fn_006ddca7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 006ddca7 MOV ECX,EAX */
    {   /* 006ddca9 CALL 0x6e4640 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddcaeu);
        recomp_call(c, 0x6e4640u);
    }
    c->eip = 0x6ddca9u; recomp_jump(c, 0x6ddcaeu); return;
}
__attribute__((noinline)) void fn_006ddcae(X86 *RECOMP_CTX c) {
    {   /* 006ddcae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(0xae7248u, (uint32_t)(c->r[0]));  /* 006ddcb0 MOV dword ptr [0xae7248],EAX */
    if (!c->eflags_zf) { c->eip = 0x6ddcb5u; recomp_jump(c, 0x6ddcc4u); return; }  /* 006ddcb5 JNE 0x6ddcc4 */
    c->eip = 0x6ddcb5u; recomp_jump(c, 0x6ddcb7u); return;
}
__attribute__((noinline)) void fn_006ddcb7(X86 *RECOMP_CTX c) {
    {   /* 006ddcb7 PUSH 0xa3842c */
        uint32_t v_ = 0xa3842cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddcbc CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddcc1u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x6ddcbcu; recomp_jump(c, 0x6ddcc1u); return;
}
__attribute__((noinline)) void fn_006ddcc1(X86 *RECOMP_CTX c) {
    {   /* 006ddcc1 ADD ESP,0x4 */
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
    c->eip = 0x6ddcc1u; recomp_jump(c, 0x6ddcc4u); return;
}
__attribute__((noinline)) void fn_006ddcc4(X86 *RECOMP_CTX c) {
    {   /* 006ddcc4 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ddcc6 RET */
}
__attribute__((noinline)) void fn_006ddcc7(X86 *RECOMP_CTX c) {
    {   /* 006ddcc7 PUSH 0xa3842c */
        uint32_t v_ = 0xa3842cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(0xae7248u, (uint32_t)(0x0u));  /* 006ddccc MOV dword ptr [0xae7248],0x0 */
    {   /* 006ddcd6 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddcdbu);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x6ddcd6u; recomp_jump(c, 0x6ddcdbu); return;
}
__attribute__((noinline)) void fn_006ddcdb(X86 *RECOMP_CTX c) {
    {   /* 006ddcdb ADD ESP,0x4 */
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
    {   /* 006ddcde XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ddce0 RET */
}
__attribute__((noinline)) void fn_006ddcf0(X86 *RECOMP_CTX c) {
    {   /* 006ddcf0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddcf1 CALL 0x6e0ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddcf6u);
        recomp_call(c, 0x6e0ea0u);
    }
    c->eip = 0x6ddcf1u; recomp_jump(c, 0x6ddcf6u); return;
}
__attribute__((noinline)) void fn_006ddcf6(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006ddcf6 MOV ESI,EAX */
    {   /* 006ddcf8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ddcfau; recomp_jump(c, 0x6ddd0au); return; }  /* 006ddcfa JE 0x6ddd0a */
    c->eip = 0x6ddcfau; recomp_jump(c, 0x6ddcfcu); return;
}
__attribute__((noinline)) void fn_006ddcfc(X86 *RECOMP_CTX c) {
    {   /* 006ddcfc CALL 0x772f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddd01u);
        recomp_call(c, 0x772f40u);
    }
    c->eip = 0x6ddcfcu; recomp_jump(c, 0x6ddd01u); return;
}
__attribute__((noinline)) void fn_006ddd01(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006ddd01 MOV EAX,dword ptr [ESI] */
    {   /* 006ddd03 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ddd05 MOV ECX,ESI */
    {   /* 006ddd07 CALL dword ptr [EAX + 0x6c] */
        uint32_t t_ = rd32((c->r[0] + 0x6cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6ddd0au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ddd07u; recomp_jump(c, 0x6ddd0au); return;
}
__attribute__((noinline)) void fn_006ddd0a(X86 *RECOMP_CTX c) {
    {   /* 006ddd0a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddd0c CALL 0x6c4420 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddd11u);
        recomp_call(c, 0x6c4420u);
    }
    c->eip = 0x6ddd0cu; recomp_jump(c, 0x6ddd11u); return;
}
__attribute__((noinline)) void fn_006ddd11(X86 *RECOMP_CTX c) {
    {   /* 006ddd11 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddd13 CALL 0x6d6e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddd18u);
        recomp_call(c, 0x6d6e90u);
    }
    c->eip = 0x6ddd13u; recomp_jump(c, 0x6ddd18u); return;
}
__attribute__((noinline)) void fn_006ddd18(X86 *RECOMP_CTX c) {
    wr32(0xae71d4u, (uint32_t)(0x0u));  /* 006ddd18 MOV dword ptr [0xae71d4],0x0 */
    {   /* 006ddd22 CALL 0x6e3af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddd27u);
        recomp_call(c, 0x6e3af0u);
    }
    c->eip = 0x6ddd22u; recomp_jump(c, 0x6ddd27u); return;
}
__attribute__((noinline)) void fn_006ddd27(X86 *RECOMP_CTX c) {
    {   /* 006ddd27 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddd29 CALL 0x6e3c40 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddd2eu);
        recomp_call(c, 0x6e3c40u);
    }
    c->eip = 0x6ddd29u; recomp_jump(c, 0x6ddd2eu); return;
}
__attribute__((noinline)) void fn_006ddd2e(X86 *RECOMP_CTX c) {
    {   /* 006ddd2e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddd30 CALL 0x6e48e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddd35u);
        recomp_call(c, 0x6e48e0u);
    }
    c->eip = 0x6ddd30u; recomp_jump(c, 0x6ddd35u); return;
}
__attribute__((noinline)) void fn_006ddd35(X86 *RECOMP_CTX c) {
    {   /* 006ddd35 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddd37 CALL 0x6d7760 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddd3cu);
        recomp_call(c, 0x6d7760u);
    }
    c->eip = 0x6ddd37u; recomp_jump(c, 0x6ddd3cu); return;
}
__attribute__((noinline)) void fn_006ddd3c(X86 *RECOMP_CTX c) {
    {   /* 006ddd3c ADD ESP,0x14 */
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
    {   /* 006ddd3f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ddd41 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ddd42 RET */
}
__attribute__((noinline)) void fn_006ddd50(X86 *RECOMP_CTX c) {
    {   /* 006ddd50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006ddd51 MOV ESI,ECX */
    {   /* 006ddd53 CALL 0x773070 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddd58u);
        recomp_call(c, 0x773070u);
    }
    c->eip = 0x6ddd53u; recomp_jump(c, 0x6ddd58u); return;
}
__attribute__((noinline)) void fn_006ddd58(X86 *RECOMP_CTX c) {
    {   /* 006ddd58 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[0]));  /* 006ddd5a MOV dword ptr [ESI + 0x10],EAX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 006ddd5d MOV dword ptr [ESI + 0x14],EAX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 006ddd60 MOV dword ptr [ESI + 0x18],EAX */
    wr8((c->r[6] + 0x1cu), (uint8_t)((uint8_t)c->r[0]));  /* 006ddd63 MOV byte ptr [ESI + 0x1c],AL */
    wr8((c->r[6] + 0x1du), (uint8_t)((uint8_t)c->r[0]));  /* 006ddd66 MOV byte ptr [ESI + 0x1d],AL */
    wr32(c->r[6], (uint32_t)(0xa38458u));  /* 006ddd69 MOV dword ptr [ESI],0xa38458 */
    c->r[0] = c->r[6];  /* 006ddd6f MOV EAX,ESI */
    {   /* 006ddd71 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ddd72 RET */
}
__attribute__((noinline)) void fn_006ddd80(X86 *RECOMP_CTX c) {
    c->r[0] = 0xae71f8u;  /* 006ddd80 MOV EAX,0xae71f8 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006ddd85 RET */
}
__attribute__((noinline)) void fn_006ddd90(X86 *RECOMP_CTX c) {
    {   /* 006ddd90 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 006ddd92 RET 0x1c */
}
__attribute__((noinline)) void fn_006ddda0(X86 *RECOMP_CTX c) {
    {   /* 006ddda0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 006ddda2 RET 0x20 */
}
__attribute__((noinline)) void fn_006dddb0(X86 *RECOMP_CTX c) {
    {   /* 006dddb0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 006dddb2 RET 0x10 */
}
__attribute__((noinline)) void fn_006dddc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006dddc0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006dddc4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dddc6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006dddc7 MOV ESI,ECX */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[0]));  /* 006dddc9 MOV dword ptr [ESI + 0x14],EAX */
    if (c->eflags_zf) { c->eip = 0x6dddccu; recomp_jump(c, 0x6dde00u); return; }  /* 006dddcc JE 0x6dde00 */
    c->eip = 0x6dddccu; recomp_jump(c, 0x6dddceu); return;
}
__attribute__((noinline)) void fn_006dddce(X86 *RECOMP_CTX c) {
    {   /* 006dddce PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0x280u));  /* 006dddcf MOV EDI,dword ptr [EAX + 0x280] */
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 006dddd5 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 006dddd8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ddddau; recomp_jump(c, 0x6ddde2u); return; }  /* 006dddda JE 0x6ddde2 */
    c->eip = 0x6ddddau; recomp_jump(c, 0x6ddddcu); return;
}
__attribute__((noinline)) void fn_006ddddc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006ddddc MOV ECX,dword ptr [EAX] */
    {   /* 006dddde PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddddf CALL dword ptr [ECX + 0x8] */
        uint32_t t_ = rd32((c->r[1] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ddde2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ddddfu; recomp_jump(c, 0x6ddde2u); return;
}
__attribute__((noinline)) void fn_006ddde2(X86 *RECOMP_CTX c) {
    {   /* 006ddde2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x10u), (uint32_t)(c->r[7]));  /* 006ddde4 MOV dword ptr [ESI + 0x10],EDI */
    if (c->eflags_zf) { c->eip = 0x6ddde7u; recomp_jump(c, 0x6dddefu); return; }  /* 006ddde7 JE 0x6dddef */
    c->eip = 0x6ddde7u; recomp_jump(c, 0x6ddde9u); return;
}
__attribute__((noinline)) void fn_006ddde9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006ddde9 MOV EDX,dword ptr [EDI] */
    {   /* 006dddeb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dddec CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dddefu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dddecu; recomp_jump(c, 0x6dddefu); return;
}
__attribute__((noinline)) void fn_006dddef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 006dddef MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x8acu));  /* 006dddf2 MOV ECX,dword ptr [EAX + 0x8ac] */
    {   /* 006dddf8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[1]));  /* 006dddf9 MOV dword ptr [ESI + 0x18],ECX */
    {   /* 006dddfc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dddfd RET 0x4 */
}
__attribute__((noinline)) void fn_006dde00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 006dde00 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 006dde03 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x18u), (uint32_t)(0x0u));  /* 006dde05 MOV dword ptr [ESI + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6dde0cu; recomp_jump(c, 0x6dde14u); return; }  /* 006dde0c JE 0x6dde14 */
    c->eip = 0x6dde0cu; recomp_jump(c, 0x6dde0eu); return;
}
__attribute__((noinline)) void fn_006dde0e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006dde0e MOV EDX,dword ptr [EAX] */
    {   /* 006dde10 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dde11 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dde14u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dde11u; recomp_jump(c, 0x6dde14u); return;
}
__attribute__((noinline)) void fn_006dde14(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x10u), (uint32_t)(0x0u));  /* 006dde14 MOV dword ptr [ESI + 0x10],0x0 */
    {   /* 006dde1b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dde1c RET 0x4 */
}
__attribute__((noinline)) void fn_006dde20(X86 *RECOMP_CTX c) {
    {   /* 006dde20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006dde21 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 006dde23 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 006dde26 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa38458u));  /* 006dde28 MOV dword ptr [ESI],0xa38458 */
    wr32((c->r[6] + 0x14u), (uint32_t)(0x0u));  /* 006dde2e MOV dword ptr [ESI + 0x14],0x0 */
    wr32((c->r[6] + 0x18u), (uint32_t)(0x0u));  /* 006dde35 MOV dword ptr [ESI + 0x18],0x0 */
    if (c->eflags_zf) { c->eip = 0x6dde3cu; recomp_jump(c, 0x6dde44u); return; }  /* 006dde3c JE 0x6dde44 */
    c->eip = 0x6dde3cu; recomp_jump(c, 0x6dde3eu); return;
}
__attribute__((noinline)) void fn_006dde3e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 006dde3e MOV ECX,dword ptr [EAX] */
    {   /* 006dde40 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dde41 CALL dword ptr [ECX + 0x8] */
        uint32_t t_ = rd32((c->r[1] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dde44u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dde41u; recomp_jump(c, 0x6dde44u); return;
}
__attribute__((noinline)) void fn_006dde44(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x10u), (uint32_t)(0x0u));  /* 006dde44 MOV dword ptr [ESI + 0x10],0x0 */
    c->r[1] = c->r[6];  /* 006dde4b MOV ECX,ESI */
    {   /* 006dde4d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6dde4eu; recomp_jump(c, 0x7730c0u); return;  /* 006dde4e JMP 0x7730c0 */
}
__attribute__((noinline)) void fn_006dde60(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006dde60 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006dde64 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dde65 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006dde66 MOV ESI,ECX */
    {   /* 006dde68 CALL 0x6dddc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6dde6du);
        recomp_call(c, 0x6dddc0u);
    }
    c->eip = 0x6dde68u; recomp_jump(c, 0x6dde6du); return;
}
__attribute__((noinline)) void fn_006dde6d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006dde6d MOV AL,0x1 */
    wr8((c->r[6] + 0x1cu), (uint8_t)((uint8_t)c->r[0]));  /* 006dde6f MOV byte ptr [ESI + 0x1c],AL */
    {   /* 006dde72 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dde73 RET 0x4 */
}
__attribute__((noinline)) void fn_006dded0(X86 *RECOMP_CTX c) {
    {   /* 006dded0 SUB ESP,0xc */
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
    {   /* 006dded3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dded4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 006dded5 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 006dded9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 006ddedb MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x6ddeddu; recomp_jump(c, 0x6ddee9u); return; }  /* 006ddedd JNE 0x6ddee9 */
    c->eip = 0x6ddeddu; recomp_jump(c, 0x6ddedfu); return;
}
__attribute__((noinline)) void fn_006ddedf(X86 *RECOMP_CTX c) {
    {   /* 006ddedf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006ddee0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ddee2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ddee3 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ddee6 RET 0x4 */
}
__attribute__((noinline)) void fn_006ddee9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006ddee9 MOV EAX,dword ptr [EDI] */
    {   /* 006ddeeb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006ddeec MOV ECX,EDI */
    {   /* 006ddeee CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6ddef1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ddeeeu; recomp_jump(c, 0x6ddef1u); return;
}
__attribute__((noinline)) void fn_006ddef1(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[0]));  /* 006ddef1 MOV dword ptr [ESI + 0x58],EAX */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[0]));  /* 006ddef4 MOV dword ptr [ESI + 0x54],EAX */
    wr32((c->r[6] + 0x5cu), (uint32_t)(0x1u));  /* 006ddef7 MOV dword ptr [ESI + 0x5c],0x1 */
    c->r[1] = (c->r[7] + 0x100u);  /* 006ddefe LEA ECX,dword ptr [EDI + 0x100] */
    c->r[2] = rd32(c->r[1]);  /* 006ddf04 MOV EDX,dword ptr [ECX] */
    c->r[0] = rd32((c->r[1] + 0x4u));  /* 006ddf06 MOV EAX,dword ptr [ECX + 0x4] */
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 006ddf09 MOV ECX,dword ptr [ECX + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006ddf0c MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 006ddf10 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 006ddf13 ADD EAX,0x7fc */
        uint32_t a_ = c->r[0], b_ = 0x7fcu;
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[2]));  /* 006ddf18 MOV dword ptr [ESP + 0xc],EDX */
    {   /* 006ddf1c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 006ddf1d LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 006ddf21 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 006ddf22 MOV dword ptr [ESP + 0x1c],ECX */
    {   /* 006ddf26 CALL 0x6d8770 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddf2bu);
        recomp_call(c, 0x6d8770u);
    }
    c->eip = 0x6ddf26u; recomp_jump(c, 0x6ddf2bu); return;
}
__attribute__((noinline)) void fn_006ddf2b(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 006ddf2b MOV EBP,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x184u))) & 0xffu);  /* 006ddf2d MOV AL,byte ptr [EDI + 0x184] */
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 006ddf33 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 006ddf36 ADD ESP,0x8 */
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
    {   /* 006ddf39 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6ddf3bu; recomp_jump(c, 0x6ddf43u); return; }  /* 006ddf3b JE 0x6ddf43 */
    c->eip = 0x6ddf3bu; recomp_jump(c, 0x6ddf3du); return;
}
__attribute__((noinline)) void fn_006ddf3d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x188u));  /* 006ddf3d MOV ECX,dword ptr [EDI + 0x188] */
    c->eip = 0x6ddf3du; recomp_jump(c, 0x6ddf43u); return;
}
__attribute__((noinline)) void fn_006ddf43(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 006ddf43 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[0] + 0x280u));  /* 006ddf46 MOV EAX,dword ptr [EAX + 0x280] */
    {   /* 006ddf4c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[4] + 0x20u);  /* 006ddf4e LEA EDI,dword ptr [ESP + 0x20] */
    {   /* 006ddf52 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddf53 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddf55 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 006ddf56 MOV ECX,dword ptr [ESI + 0x54] */
    {   /* 006ddf59 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddf5b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddf5d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x38u), (uint32_t)(0x0u));  /* 006ddf5e MOV dword ptr [ESP + 0x38],0x0 */
    c->r[2] = rd32(c->r[0]);  /* 006ddf66 MOV EDX,dword ptr [EAX] */
    {   /* 006ddf68 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddf69 CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6ddf6cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ddf69u; recomp_jump(c, 0x6ddf6cu); return;
}
__attribute__((noinline)) void fn_006ddf6c(X86 *RECOMP_CTX c) {
    {   /* 006ddf6c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x6ddf6eu; recomp_jump(c, 0x6ddf96u); return; }  /* 006ddf6e JGE 0x6ddf96 */
    c->eip = 0x6ddf6eu; recomp_jump(c, 0x6ddf70u); return;
}
__attribute__((noinline)) void fn_006ddf70(X86 *RECOMP_CTX c) {
    {   /* 006ddf70 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddf71 CALL 0x6d84e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddf76u);
        recomp_call(c, 0x6d84e0u);
    }
    c->eip = 0x6ddf71u; recomp_jump(c, 0x6ddf76u); return;
}
__attribute__((noinline)) void fn_006ddf76(X86 *RECOMP_CTX c) {
    {   /* 006ddf76 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddf77 PUSH 0xa38518 */
        uint32_t v_ = 0xa38518u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddf7c CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddf81u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x6ddf7cu; recomp_jump(c, 0x6ddf81u); return;
}
__attribute__((noinline)) void fn_006ddf81(X86 *RECOMP_CTX c) {
    {   /* 006ddf81 ADD ESP,0xc */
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
    {   /* 006ddf84 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006ddf85 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x50u), (uint32_t)(0x0u));  /* 006ddf86 MOV dword ptr [ESI + 0x50],0x0 */
    {   /* 006ddf8d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ddf8f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ddf90 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ddf93 RET 0x4 */
}
__attribute__((noinline)) void fn_006ddf96(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 006ddf96 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[0] = c->r[5];  /* 006ddf9a MOV EAX,EBP */
    {   /* 006ddf9c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006ddf9d POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x50u), (uint32_t)(c->r[2]));  /* 006ddf9e MOV dword ptr [ESI + 0x50],EDX */
    {   /* 006ddfa1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006ddfa2 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006ddfa5 RET 0x4 */
}
__attribute__((noinline)) void fn_006ddfb0(X86 *RECOMP_CTX c) {
    {   /* 006ddfb0 SUB ESP,0x8 */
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
    {   /* 006ddfb3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddfb4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddfb5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddfb6 PUSH 0x64 */
        uint32_t v_ = 0x64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddfb8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddfbdu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6ddfb8u; recomp_jump(c, 0x6ddfbdu); return;
}
__attribute__((noinline)) void fn_006ddfbd(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 006ddfbd MOV EBX,dword ptr [ESP + 0x1c] */
    c->r[6] = c->r[0];  /* 006ddfc1 MOV ESI,EAX */
    {   /* 006ddfc3 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006ddfc5 ADD ESP,0x4 */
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
    {   /* 006ddfc8 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x6ddfcau; recomp_jump(c, 0x6ddfe4u); return; }  /* 006ddfca JE 0x6ddfe4 */
    c->eip = 0x6ddfcau; recomp_jump(c, 0x6ddfccu); return;
}
__attribute__((noinline)) void fn_006ddfcc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006ddfcc MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 006ddfd0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006ddfd1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ddfd2 MOV ECX,ESI */
    {   /* 006ddfd4 CALL 0x6c6030 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddfd9u);
        recomp_call(c, 0x6c6030u);
    }
    c->eip = 0x6ddfd4u; recomp_jump(c, 0x6ddfd9u); return;
}
__attribute__((noinline)) void fn_006ddfd9(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa384f0u));  /* 006ddfd9 MOV dword ptr [ESI],0xa384f0 */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[7]));  /* 006ddfdf MOV dword ptr [ESI + 0x60],EDI */
    c->eip = 0x6ddfe2u; recomp_jump(c, 0x6ddfe6u); return;  /* 006ddfe2 JMP 0x6ddfe6 */
}
__attribute__((noinline)) void fn_006ddfe4(X86 *RECOMP_CTX c) {
    {   /* 006ddfe4 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6ddfe4u; recomp_jump(c, 0x6ddfe6u); return;
}
__attribute__((noinline)) void fn_006ddfe6(X86 *RECOMP_CTX c) {
    {   /* 006ddfe6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ddfe7 MOV ECX,ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[7]));  /* 006ddfe9 MOV dword ptr [ESI + 0x60],EDI */
    {   /* 006ddfec CALL 0x6dded0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6ddff1u);
        recomp_call(c, 0x6dded0u);
    }
    c->eip = 0x6ddfecu; recomp_jump(c, 0x6ddff1u); return;
}
__attribute__((noinline)) void fn_006ddff1(X86 *RECOMP_CTX c) {
    {   /* 006ddff1 CMP EAX,EDI */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006ddff3 MOV dword ptr [ESP + 0x10],EAX */
    if (!c->eflags_zf) { c->eip = 0x6ddff7u; recomp_jump(c, 0x6de00au); return; }  /* 006ddff7 JNE 0x6de00a */
    c->eip = 0x6ddff7u; recomp_jump(c, 0x6ddff9u); return;
}
__attribute__((noinline)) void fn_006ddff9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006ddff9 MOV EDX,dword ptr [ESI] */
    {   /* 006ddffb PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006ddffd MOV ECX,ESI */
    {   /* 006ddfff CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6de001u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6ddfffu; recomp_jump(c, 0x6de001u); return;
}
__attribute__((noinline)) void fn_006de001(X86 *RECOMP_CTX c) {
    {   /* 006de001 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006de002 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006de003 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de005 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006de006 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006de009 RET */
}
__attribute__((noinline)) void fn_006de00a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 006de00a MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 006de00d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de00e XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x10cu), (uint32_t)(c->r[6]));  /* 006de010 MOV dword ptr [EAX + 0x10c],ESI */
    {   /* 006de016 ADD EBX,0x204 */
        uint32_t a_ = c->r[3], b_ = 0x204u;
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
    c->r[4] = c->r[4];  /* 006de01c LEA ESP,dword ptr [ESP] */
    c->eip = 0x6de01cu; recomp_jump(c, 0x6de020u); return;
}
__attribute__((noinline)) void fn_006de020(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006de020 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006de022 MOV ECX,ESI */
    {   /* 006de024 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x6de027u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de024u; recomp_jump(c, 0x6de027u); return;
}
__attribute__((noinline)) void fn_006de027(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 006de027 MOV EAX,dword ptr [EBX] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 006de029 MOV ECX,dword ptr [ESP + 0x20] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006de02d MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32((c->r[1] + 0x280u));  /* 006de031 MOV EAX,dword ptr [ECX + 0x280] */
    c->r[2] = (c->r[4] + 0x10u);  /* 006de037 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 006de03b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de03c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 006de03d MOV EAX,dword ptr [ESI] */
    {   /* 006de03f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de040 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006de041 MOV ECX,ESI */
    {   /* 006de043 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x6de046u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de043u; recomp_jump(c, 0x6de046u); return;
}
__attribute__((noinline)) void fn_006de046(X86 *RECOMP_CTX c) {
    {   /* 006de046 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de047 CALL 0x6d25a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de04cu);
        recomp_call(c, 0x6d25a0u);
    }
    c->eip = 0x6de047u; recomp_jump(c, 0x6de04cu); return;
}
__attribute__((noinline)) void fn_006de04c(X86 *RECOMP_CTX c) {
    {   /* 006de04c ADD ESP,0x14 */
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
    {   /* 006de04f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6de051u; recomp_jump(c, 0x6de0ccu); return; }  /* 006de051 JE 0x6de0cc */
    c->eip = 0x6de051u; recomp_jump(c, 0x6de053u); return;
}
__attribute__((noinline)) void fn_006de053(X86 *RECOMP_CTX c) {
    {   /* 006de053 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6de055u; recomp_jump(c, 0x6de059u); return; }  /* 006de055 JNE 0x6de059 */
    c->eip = 0x6de055u; recomp_jump(c, 0x6de057u); return;
}
__attribute__((noinline)) void fn_006de057(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 006de057 MOV EBP,EAX */
    c->eip = 0x6de057u; recomp_jump(c, 0x6de059u); return;
}
__attribute__((noinline)) void fn_006de059(X86 *RECOMP_CTX c) {
    {   /* 006de059 INC EDI */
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
    {   /* 006de05a ADD EBX,0x4 */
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
    {   /* 006de05d CMP EDI,0x6 */
        uint32_t a_ = c->r[7], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6de060u; recomp_jump(c, 0x6de020u); return; }  /* 006de060 JB 0x6de020 */
    c->eip = 0x6de060u; recomp_jump(c, 0x6de062u); return;
}
__attribute__((noinline)) void fn_006de062(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006de062 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006de064 MOV ECX,ESI */
    {   /* 006de066 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6de069u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de066u; recomp_jump(c, 0x6de069u); return;
}
__attribute__((noinline)) void fn_006de069(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006de069 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006de06b MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 006de06d MOV EDI,EAX */
    {   /* 006de06f CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6de072u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de06fu; recomp_jump(c, 0x6de072u); return;
}
__attribute__((noinline)) void fn_006de072(X86 *RECOMP_CTX c) {
    c->r[7] = imul2_32_f(c, c->r[7], c->r[0]);  /* 006de072 IMUL EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006de075 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[0] = (uint32_t)(rd8((c->r[0] + 0x1u)));  /* 006de079 MOVZX EAX,byte ptr [EAX + 0x1] */
    c->r[1] = rd32(0xae7200u);  /* 006de07d MOV ECX,dword ptr [0xae7200] */
    c->r[0] = shr32_f(c, c->r[0], 0x3u);  /* 006de083 SHR EAX,0x3 */
    c->r[0] = imul2_32_f(c, c->r[0], c->r[7]);  /* 006de086 IMUL EAX,EDI */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 006de089 LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[0] = shl32_f(c, c->r[0], 0x1u);  /* 006de08c SHL EAX,0x1 */
    {   /* 006de08e ADD ECX,EAX */
        uint32_t a_ = c->r[1], b_ = c->r[0];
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
    wr32(0xae7200u, (uint32_t)(c->r[1]));  /* 006de090 MOV dword ptr [0xae7200],ECX */
    c->r[5] = rd32((c->r[6] + 0x60u));  /* 006de096 MOV EBP,dword ptr [ESI + 0x60] */
    c->r[1] = c->r[0];  /* 006de099 MOV ECX,EAX */
    {   /* 006de09b ADD EBP,EAX */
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
    {   /* 006de09d AND ECX,0xfffff000 */
        uint32_t r_ = (c->r[1] & 0xfffff000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de0a3 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de0a5 CMP ECX,EAX */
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
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[5]));  /* 006de0a7 MOV dword ptr [ESI + 0x60],EBP */
    if (c->eflags_zf) { c->eip = 0x6de0aau; recomp_jump(c, 0x6de0b6u); return; }  /* 006de0aa JE 0x6de0b6 */
    c->eip = 0x6de0aau; recomp_jump(c, 0x6de0acu); return;
}
__attribute__((noinline)) void fn_006de0ac(X86 *RECOMP_CTX c) {
    {   /* 006de0ac SUB ECX,EAX */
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
    {   /* 006de0ae ADD ECX,0x1000 */
        uint32_t a_ = c->r[1], b_ = 0x1000u;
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
    c->r[2] = c->r[1];  /* 006de0b4 MOV EDX,ECX */
    c->eip = 0x6de0b4u; recomp_jump(c, 0x6de0b6u); return;
}
__attribute__((noinline)) void fn_006de0b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae7204u);  /* 006de0b6 MOV EAX,dword ptr [0xae7204] */
    {   /* 006de0bb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006de0bc ADD EAX,EDX */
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
    {   /* 006de0be POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(0xae7204u, (uint32_t)(c->r[0]));  /* 006de0bf MOV dword ptr [0xae7204],EAX */
    c->r[0] = c->r[6];  /* 006de0c4 MOV EAX,ESI */
    {   /* 006de0c6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006de0c7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006de0c8 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006de0cb RET */
}
__attribute__((noinline)) void fn_006de0cc(X86 *RECOMP_CTX c) {
    {   /* 006de0cc PUSH 0x9eb416 */
        uint32_t v_ = 0x9eb416u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de0d1 PUSH 0xa38560 */
        uint32_t v_ = 0xa38560u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de0d6 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de0dbu);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x6de0d6u; recomp_jump(c, 0x6de0dbu); return;
}
__attribute__((noinline)) void fn_006de0db(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006de0db MOV EDX,dword ptr [ESI] */
    {   /* 006de0dd ADD ESP,0x8 */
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
    {   /* 006de0e0 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006de0e2 MOV ECX,ESI */
    {   /* 006de0e4 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6de0e6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de0e4u; recomp_jump(c, 0x6de0e6u); return;
}
__attribute__((noinline)) void fn_006de0e6(X86 *RECOMP_CTX c) {
    {   /* 006de0e6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006de0e7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006de0e8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006de0e9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de0eb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006de0ec ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006de0ef RET */
}
__attribute__((noinline)) void fn_006de0f0(X86 *RECOMP_CTX c) {
    {   /* 006de0f0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006de0f1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x60u));  /* 006de0f3 MOV EAX,dword ptr [ESI + 0x60] */
    wr32(c->r[6], (uint32_t)(0xa384f0u));  /* 006de0f6 MOV dword ptr [ESI],0xa384f0 */
    {   /* 006de0fc SUB dword ptr [0xae7200],EAX */
        uint32_t ad_ = 0xae7200u;
        uint32_t a_ = rd32(ad_), b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x60u));  /* 006de102 MOV ECX,dword ptr [ESI + 0x60] */
    c->r[0] = c->r[1];  /* 006de105 MOV EAX,ECX */
    {   /* 006de107 AND EAX,0xfffff000 */
        uint32_t r_ = (c->r[0] & 0xfffff000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de10c XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de10e CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x6de110u; recomp_jump(c, 0x6de11bu); return; }  /* 006de110 JE 0x6de11b */
    c->eip = 0x6de110u; recomp_jump(c, 0x6de112u); return;
}
__attribute__((noinline)) void fn_006de112(X86 *RECOMP_CTX c) {
    {   /* 006de112 SUB EAX,ECX */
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
    {   /* 006de114 ADD EAX,0x1000 */
        uint32_t a_ = c->r[0], b_ = 0x1000u;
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
    c->r[2] = c->r[0];  /* 006de119 MOV EDX,EAX */
    c->eip = 0x6de119u; recomp_jump(c, 0x6de11bu); return;
}
__attribute__((noinline)) void fn_006de11b(X86 *RECOMP_CTX c) {
    {   /* 006de11b SUB dword ptr [0xae7204],EDX */
        uint32_t ad_ = 0xae7204u;
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x8u));  /* 006de121 MOV ECX,dword ptr [ESI + 0x8] */
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 006de124 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[1]);  /* 006de127 MOV EDX,dword ptr [ECX] */
    {   /* 006de129 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de12a CALL dword ptr [EDX + 0x17c] */
        uint32_t t_ = rd32((c->r[2] + 0x17cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6de130u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de12au; recomp_jump(c, 0x6de130u); return;
}
__attribute__((noinline)) void fn_006de130(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006de130 MOV ECX,ESI */
    {   /* 006de132 CALL 0x6c6060 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de137u);
        recomp_call(c, 0x6c6060u);
    }
    c->eip = 0x6de132u; recomp_jump(c, 0x6de137u); return;
}
__attribute__((noinline)) void fn_006de137(X86 *RECOMP_CTX c) {
    {   /* 006de137 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6de13cu; recomp_jump(c, 0x6de147u); return; }  /* 006de13c JE 0x6de147 */
    c->eip = 0x6de13cu; recomp_jump(c, 0x6de13eu); return;
}
__attribute__((noinline)) void fn_006de13e(X86 *RECOMP_CTX c) {
    {   /* 006de13e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de13f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de144u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6de13fu; recomp_jump(c, 0x6de144u); return;
}
__attribute__((noinline)) void fn_006de144(X86 *RECOMP_CTX c) {
    {   /* 006de144 ADD ESP,0x4 */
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
    c->eip = 0x6de144u; recomp_jump(c, 0x6de147u); return;
}
__attribute__((noinline)) void fn_006de147(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006de147 MOV EAX,ESI */
    {   /* 006de149 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006de14a RET 0x4 */
}
__attribute__((noinline)) void fn_006de170(X86 *RECOMP_CTX c) {
    {   /* 006de170 SUB ESP,0xc */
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
    {   /* 006de173 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de174 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 006de175 MOV ESI,dword ptr [ESP + 0x18] */
    {   /* 006de179 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[1];  /* 006de17b MOV EBP,ECX */
    if (!c->eflags_zf) { c->eip = 0x6de17du; recomp_jump(c, 0x6de189u); return; }  /* 006de17d JNE 0x6de189 */
    c->eip = 0x6de17du; recomp_jump(c, 0x6de17fu); return;
}
__attribute__((noinline)) void fn_006de17f(X86 *RECOMP_CTX c) {
    {   /* 006de17f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006de180 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de182 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006de183 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006de186 RET 0x8 */
}
__attribute__((noinline)) void fn_006de189(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006de189 MOV EAX,dword ptr [ESI] */
    {   /* 006de18b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de18c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006de18d MOV ECX,ESI */
    {   /* 006de18f CALL dword ptr [EAX + 0x4c] */
        uint32_t t_ = rd32((c->r[0] + 0x4cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6de192u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de18fu; recomp_jump(c, 0x6de192u); return;
}
__attribute__((noinline)) void fn_006de192(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x54u), (uint32_t)(c->r[0]));  /* 006de192 MOV dword ptr [EBP + 0x54],EAX */
    c->r[2] = rd32(c->r[6]);  /* 006de195 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006de197 MOV ECX,ESI */
    {   /* 006de199 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x6de19cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de199u; recomp_jump(c, 0x6de19cu); return;
}
__attribute__((noinline)) void fn_006de19c(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x58u), (uint32_t)(c->r[0]));  /* 006de19c MOV dword ptr [EBP + 0x58],EAX */
    wr32((c->r[5] + 0x5cu), (uint32_t)(0x1u));  /* 006de19f MOV dword ptr [EBP + 0x5c],0x1 */
    {   /* 006de1a6 ADD ESI,0x100 */
        uint32_t a_ = c->r[6], b_ = 0x100u;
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
    c->r[0] = rd32(c->r[6]);  /* 006de1ac MOV EAX,dword ptr [ESI] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 006de1ae MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 006de1b1 MOV EDX,dword ptr [ESI + 0x8] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 006de1b4 MOV dword ptr [ESP + 0x10],EAX */
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 006de1b8 MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 006de1bb ADD EAX,0x6f4 */
        uint32_t a_ = c->r[0], b_ = 0x6f4u;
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
    {   /* 006de1c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x14u);  /* 006de1c1 LEA EAX,dword ptr [ESP + 0x14] */
    {   /* 006de1c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 006de1c6 MOV dword ptr [ESP + 0x1c],ECX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 006de1ca MOV dword ptr [ESP + 0x20],EDX */
    {   /* 006de1ce CALL 0x6d8770 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de1d3u);
        recomp_call(c, 0x6d8770u);
    }
    c->eip = 0x6de1ceu; recomp_jump(c, 0x6de1d3u); return;
}
__attribute__((noinline)) void fn_006de1d3(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 006de1d3 MOV EBX,EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x2cu))) & 0xffu);  /* 006de1d5 MOV AL,byte ptr [ESP + 0x2c] */
    {   /* 006de1d9 ADD ESP,0x8 */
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
    {   /* 006de1dc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de1de TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = (c->r[5] + 0xcu);  /* 006de1e0 LEA EDI,dword ptr [EBP + 0xc] */
    c->r[1] = 0x11u;  /* 006de1e3 MOV ECX,0x11 */
    c->r[6] = c->r[3];  /* 006de1e8 MOV ESI,EBX */
    rep_movsd(c);  /* 006de1ea MOVSD.REP */
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 006de1ec MOV ECX,dword ptr [EBP + 0x8] */
    c->r[6] = rd32((c->r[1] + 0x280u));  /* 006de1ef MOV ESI,dword ptr [ECX + 0x280] */
    c->r[7] = rd32((c->r[3] + 0xcu));  /* 006de1f5 MOV EDI,dword ptr [EBX + 0xc] */
    c->r[1] = rd32((c->r[5] + 0x58u));  /* 006de1f8 MOV ECX,dword ptr [EBP + 0x58] */
    c->r[0] = (c->r[4] + 0x24u);  /* 006de1fb LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 006de1ff PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x54u));  /* 006de200 MOV EAX,dword ptr [EBP + 0x54] */
    {   /* 006de203 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 006de205 MOV dword ptr [ESP + 0x2c],0x0 */
    c->r[2] = rd32(c->r[6]);  /* 006de20d MOV EDX,dword ptr [ESI] */
    {   /* 006de20f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x6de210u; recomp_jump(c, 0x6de236u); return; }  /* 006de210 JE 0x6de236 */
    c->eip = 0x6de210u; recomp_jump(c, 0x6de212u); return;
}
__attribute__((noinline)) void fn_006de212(X86 *RECOMP_CTX c) {
    {   /* 006de212 PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de217 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de219 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de21a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de21b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de21c CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6de21fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de21cu; recomp_jump(c, 0x6de21fu); return;
}
__attribute__((noinline)) void fn_006de21f(X86 *RECOMP_CTX c) {
    {   /* 006de21f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x6de221u; recomp_jump(c, 0x6de244u); return; }  /* 006de221 JL 0x6de244 */
    c->eip = 0x6de221u; recomp_jump(c, 0x6de223u); return;
}
__attribute__((noinline)) void fn_006de223(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 006de223 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 006de227 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 006de228 MOV EAX,EBX */
    {   /* 006de22a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006de22b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[5] + 0x50u), (uint32_t)(c->r[1]));  /* 006de22c MOV dword ptr [EBP + 0x50],ECX */
    {   /* 006de22f POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006de230 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006de233 RET 0x8 */
}
__attribute__((noinline)) void fn_006de236(X86 *RECOMP_CTX c) {
    {   /* 006de236 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de238 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de23a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de23b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de23c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de23d CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6de240u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de23du; recomp_jump(c, 0x6de240u); return;
}
__attribute__((noinline)) void fn_006de240(X86 *RECOMP_CTX c) {
    {   /* 006de240 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x6de242u; recomp_jump(c, 0x6de26bu); return; }  /* 006de242 JGE 0x6de26b */
    c->eip = 0x6de242u; recomp_jump(c, 0x6de244u); return;
}
__attribute__((noinline)) void fn_006de244(X86 *RECOMP_CTX c) {
    {   /* 006de244 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de245 CALL 0x6d84e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de24au);
        recomp_call(c, 0x6d84e0u);
    }
    c->eip = 0x6de245u; recomp_jump(c, 0x6de24au); return;
}
__attribute__((noinline)) void fn_006de24a(X86 *RECOMP_CTX c) {
    {   /* 006de24a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de24b PUSH 0xa385e8 */
        uint32_t v_ = 0xa385e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de250 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de255u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x6de250u; recomp_jump(c, 0x6de255u); return;
}
__attribute__((noinline)) void fn_006de255(X86 *RECOMP_CTX c) {
    {   /* 006de255 ADD ESP,0xc */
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
    {   /* 006de258 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006de259 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006de25a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[5] + 0x50u), (uint32_t)(0x0u));  /* 006de25b MOV dword ptr [EBP + 0x50],0x0 */
    {   /* 006de262 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de264 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006de265 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006de268 RET 0x8 */
}
__attribute__((noinline)) void fn_006de26b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 006de26b MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 006de26f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 006de271 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 006de275 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[5] + 0x54u));  /* 006de276 MOV EAX,dword ptr [EBP + 0x54] */
    {   /* 006de279 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de27b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de27c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0x50u), (uint32_t)(c->r[1]));  /* 006de27e MOV dword ptr [EBP + 0x50],ECX */
    c->r[1] = rd32((c->r[5] + 0x58u));  /* 006de281 MOV ECX,dword ptr [EBP + 0x58] */
    {   /* 006de284 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de286 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de287 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x40u), (uint32_t)(0x0u));  /* 006de288 MOV dword ptr [ESP + 0x40],0x0 */
    c->r[2] = rd32(c->r[6]);  /* 006de290 MOV EDX,dword ptr [ESI] */
    {   /* 006de292 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de293 CALL dword ptr [EDX + 0x5c] */
        uint32_t t_ = rd32((c->r[2] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6de296u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de293u; recomp_jump(c, 0x6de296u); return;
}
__attribute__((noinline)) void fn_006de296(X86 *RECOMP_CTX c) {
    {   /* 006de296 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x6de298u; recomp_jump(c, 0x6de2c1u); return; }  /* 006de298 JGE 0x6de2c1 */
    c->eip = 0x6de298u; recomp_jump(c, 0x6de29au); return;
}
__attribute__((noinline)) void fn_006de29a(X86 *RECOMP_CTX c) {
    {   /* 006de29a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de29b CALL 0x6d84e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de2a0u);
        recomp_call(c, 0x6d84e0u);
    }
    c->eip = 0x6de29bu; recomp_jump(c, 0x6de2a0u); return;
}
__attribute__((noinline)) void fn_006de2a0(X86 *RECOMP_CTX c) {
    {   /* 006de2a0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de2a1 PUSH 0xa385e8 */
        uint32_t v_ = 0xa385e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de2a6 CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de2abu);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x6de2a6u; recomp_jump(c, 0x6de2abu); return;
}
__attribute__((noinline)) void fn_006de2ab(X86 *RECOMP_CTX c) {
    {   /* 006de2ab ADD ESP,0xc */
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
    {   /* 006de2ae POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006de2af POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006de2b0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[5] + 0x60u), (uint32_t)(0x0u));  /* 006de2b1 MOV dword ptr [EBP + 0x60],0x0 */
    {   /* 006de2b8 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de2ba POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006de2bb ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006de2be RET 0x8 */
}
__attribute__((noinline)) void fn_006de2c1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 006de2c1 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 006de2c5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[3];  /* 006de2c6 MOV EAX,EBX */
    {   /* 006de2c8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006de2c9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[1]));  /* 006de2ca MOV dword ptr [EBP + 0x60],ECX */
    {   /* 006de2cd POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006de2ce ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006de2d1 RET 0x8 */
}
__attribute__((noinline)) void fn_006de2e0(X86 *RECOMP_CTX c) {
    {   /* 006de2e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de2e1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de2e2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de2e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(0xae8000u);  /* 006de2e4 MOV EDI,dword ptr [0xae8000] */
    {   /* 006de2ea PUSH 0x68 */
        uint32_t v_ = 0x68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de2ec CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de2f1u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6de2ecu; recomp_jump(c, 0x6de2f1u); return;
}
__attribute__((noinline)) void fn_006de2f1(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x18u));  /* 006de2f1 MOV EBP,dword ptr [ESP + 0x18] */
    c->r[6] = c->r[0];  /* 006de2f5 MOV ESI,EAX */
    {   /* 006de2f7 ADD ESP,0x4 */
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
    {   /* 006de2fa TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6de2fcu; recomp_jump(c, 0x6de31au); return; }  /* 006de2fc JE 0x6de31a */
    c->eip = 0x6de2fcu; recomp_jump(c, 0x6de2feu); return;
}
__attribute__((noinline)) void fn_006de2fe(X86 *RECOMP_CTX c) {
    {   /* 006de2fe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de2ff PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006de300 MOV ECX,ESI */
    {   /* 006de302 CALL 0x6d86f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de307u);
        recomp_call(c, 0x6d86f0u);
    }
    c->eip = 0x6de302u; recomp_jump(c, 0x6de307u); return;
}
__attribute__((noinline)) void fn_006de307(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa385b0u));  /* 006de307 MOV dword ptr [ESI],0xa385b0 */
    wr32((c->r[6] + 0x60u), (uint32_t)(0x0u));  /* 006de30d MOV dword ptr [ESI + 0x60],0x0 */
    wr8((c->r[6] + 0x64u), (uint8_t)(0x0u));  /* 006de314 MOV byte ptr [ESI + 0x64],0x0 */
    c->eip = 0x6de318u; recomp_jump(c, 0x6de31cu); return;  /* 006de318 JMP 0x6de31c */
}
__attribute__((noinline)) void fn_006de31a(X86 *RECOMP_CTX c) {
    {   /* 006de31a XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6de31au; recomp_jump(c, 0x6de31cu); return;
}
__attribute__((noinline)) void fn_006de31c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x6e9u))) & 0xffu);  /* 006de31c MOV AL,byte ptr [EDI + 0x6e9] */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[0]));  /* 006de322 MOV byte ptr [ESP + 0xc],AL */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 006de326 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 006de32a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de32b PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006de32c MOV ECX,ESI */
    {   /* 006de32e CALL 0x6de170 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de333u);
        recomp_call(c, 0x6de170u);
    }
    c->eip = 0x6de32eu; recomp_jump(c, 0x6de333u); return;
}
__attribute__((noinline)) void fn_006de333(X86 *RECOMP_CTX c) {
    {   /* 006de333 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6de335u; recomp_jump(c, 0x6de34au); return; }  /* 006de335 JNE 0x6de34a */
    c->eip = 0x6de335u; recomp_jump(c, 0x6de337u); return;
}
__attribute__((noinline)) void fn_006de337(X86 *RECOMP_CTX c) {
    {   /* 006de337 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6de339u; recomp_jump(c, 0x6de343u); return; }  /* 006de339 JE 0x6de343 */
    c->eip = 0x6de339u; recomp_jump(c, 0x6de33bu); return;
}
__attribute__((noinline)) void fn_006de33b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006de33b MOV EDX,dword ptr [ESI] */
    {   /* 006de33d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006de33f MOV ECX,ESI */
    {   /* 006de341 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6de343u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de341u; recomp_jump(c, 0x6de343u); return;
}
__attribute__((noinline)) void fn_006de343(X86 *RECOMP_CTX c) {
    {   /* 006de343 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006de344 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006de345 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de347 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006de348 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006de349 RET */
}
__attribute__((noinline)) void fn_006de34a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 006de34a MOV EAX,dword ptr [ESI + 0x4] */
    wr32((c->r[0] + 0x10cu), (uint32_t)(c->r[6]));  /* 006de34d MOV dword ptr [EAX + 0x10c],ESI */
    {   /* 006de353 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 006de354 MOV EAX,ESI */
    {   /* 006de356 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006de357 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006de358 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006de359 RET */
}
__attribute__((noinline)) void fn_006de3a0(X86 *RECOMP_CTX c) {
    {   /* 006de3a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de3a1 PUSH 0xae7e80 */
        uint32_t v_ = 0xae7e80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006de3a6 MOV ESI,ECX */
    {   /* 006de3a8 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6de3aeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de3a8u; recomp_jump(c, 0x6de3aeu); return;
}
__attribute__((noinline)) void fn_006de3ae(X86 *RECOMP_CTX c) {
    {   /* 006de3ae CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x6de3b4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de3aeu; recomp_jump(c, 0x6de3b4u); return;
}
__attribute__((noinline)) void fn_006de3b4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae7efcu);  /* 006de3b4 MOV ECX,dword ptr [0xae7efc] */
    {   /* 006de3ba INC ECX */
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
    wr32(0xae7ef8u, (uint32_t)(c->r[0]));  /* 006de3bb MOV dword ptr [0xae7ef8],EAX */
    c->r[0] = rd32(0xae7d80u);  /* 006de3c0 MOV EAX,dword ptr [0xae7d80] */
    wr32(0xae7efcu, (uint32_t)(c->r[1]));  /* 006de3c5 MOV dword ptr [0xae7efc],ECX */
    {   /* 006de3cb XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de3cd CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x6de3cfu; recomp_jump(c, 0x6de3d7u); return; }  /* 006de3cf JNE 0x6de3d7 */
    c->eip = 0x6de3cfu; recomp_jump(c, 0x6de3d1u); return;
}
__attribute__((noinline)) void fn_006de3d1(X86 *RECOMP_CTX c) {
    wr32(0xae7d80u, (uint32_t)(c->r[6]));  /* 006de3d1 MOV dword ptr [0xae7d80],ESI */
    c->eip = 0x6de3d1u; recomp_jump(c, 0x6de3d7u); return;
}
__attribute__((noinline)) void fn_006de3d7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae7d84u);  /* 006de3d7 MOV EAX,dword ptr [0xae7d84] */
    {   /* 006de3dc CMP EAX,ECX */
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
    if (c->eflags_zf) { c->eip = 0x6de3deu; recomp_jump(c, 0x6de3f3u); return; }  /* 006de3de JE 0x6de3f3 */
    c->eip = 0x6de3deu; recomp_jump(c, 0x6de3e0u); return;
}
__attribute__((noinline)) void fn_006de3e0(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x114u), (uint32_t)(c->r[6]));  /* 006de3e0 MOV dword ptr [EAX + 0x114],ESI */
    c->r[0] = rd32(0xae7d84u);  /* 006de3e6 MOV EAX,dword ptr [0xae7d84] */
    wr32((c->r[6] + 0x110u), (uint32_t)(c->r[0]));  /* 006de3eb MOV dword ptr [ESI + 0x110],EAX */
    c->eip = 0x6de3f1u; recomp_jump(c, 0x6de3f9u); return;  /* 006de3f1 JMP 0x6de3f9 */
}
__attribute__((noinline)) void fn_006de3f3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x110u), (uint32_t)(c->r[1]));  /* 006de3f3 MOV dword ptr [ESI + 0x110],ECX */
    c->eip = 0x6de3f3u; recomp_jump(c, 0x6de3f9u); return;
}
__attribute__((noinline)) void fn_006de3f9(X86 *RECOMP_CTX c) {
    wr32(0xae7d84u, (uint32_t)(c->r[6]));  /* 006de3f9 MOV dword ptr [0xae7d84],ESI */
    wr32((c->r[6] + 0x114u), (uint32_t)(c->r[1]));  /* 006de3ff MOV dword ptr [ESI + 0x114],ECX */
    c->r[0] = rd32(0xae7efcu);  /* 006de405 MOV EAX,dword ptr [0xae7efc] */
    {   /* 006de40a DEC EAX */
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
    {   /* 006de40b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(0xae7efcu, (uint32_t)(c->r[0]));  /* 006de40c MOV dword ptr [0xae7efc],EAX */
    if (!c->eflags_zf) { c->eip = 0x6de411u; recomp_jump(c, 0x6de419u); return; }  /* 006de411 JNE 0x6de419 */
    c->eip = 0x6de411u; recomp_jump(c, 0x6de413u); return;
}
__attribute__((noinline)) void fn_006de413(X86 *RECOMP_CTX c) {
    wr32(0xae7ef8u, (uint32_t)(c->r[1]));  /* 006de413 MOV dword ptr [0xae7ef8],ECX */
    c->eip = 0x6de413u; recomp_jump(c, 0x6de419u); return;
}
__attribute__((noinline)) void fn_006de419(X86 *RECOMP_CTX c) {
    {   /* 006de419 PUSH 0xae7e80 */
        uint32_t v_ = 0xae7e80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de41e CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x6de424u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de41eu; recomp_jump(c, 0x6de424u); return;
}
__attribute__((noinline)) void fn_006de424(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006de424 RET */
}
__attribute__((noinline)) void fn_006de430(X86 *RECOMP_CTX c) {
    {   /* 006de430 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de431 PUSH 0xae7e80 */
        uint32_t v_ = 0xae7e80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006de436 MOV ESI,ECX */
    {   /* 006de438 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6de43eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de438u; recomp_jump(c, 0x6de43eu); return;
}
__attribute__((noinline)) void fn_006de43e(X86 *RECOMP_CTX c) {
    {   /* 006de43e CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x6de444u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de43eu; recomp_jump(c, 0x6de444u); return;
}
__attribute__((noinline)) void fn_006de444(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae7efcu);  /* 006de444 MOV ECX,dword ptr [0xae7efc] */
    wr32(0xae7ef8u, (uint32_t)(c->r[0]));  /* 006de44a MOV dword ptr [0xae7ef8],EAX */
    c->r[0] = rd32(0xae7d80u);  /* 006de44f MOV EAX,dword ptr [0xae7d80] */
    {   /* 006de454 INC ECX */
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
    {   /* 006de455 CMP EAX,ESI */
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
    wr32(0xae7efcu, (uint32_t)(c->r[1]));  /* 006de457 MOV dword ptr [0xae7efc],ECX */
    if (!c->eflags_zf) { c->eip = 0x6de45du; recomp_jump(c, 0x6de46au); return; }  /* 006de45d JNE 0x6de46a */
    c->eip = 0x6de45du; recomp_jump(c, 0x6de45fu); return;
}
__attribute__((noinline)) void fn_006de45f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x114u));  /* 006de45f MOV EAX,dword ptr [ESI + 0x114] */
    wr32(0xae7d80u, (uint32_t)(c->r[0]));  /* 006de465 MOV dword ptr [0xae7d80],EAX */
    c->eip = 0x6de465u; recomp_jump(c, 0x6de46au); return;
}
__attribute__((noinline)) void fn_006de46a(X86 *RECOMP_CTX c) {
    {   /* 006de46a CMP dword ptr [0xae7d84],ESI */
        uint32_t ad_ = 0xae7d84u;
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
    if (!c->eflags_zf) { c->eip = 0x6de470u; recomp_jump(c, 0x6de47eu); return; }  /* 006de470 JNE 0x6de47e */
    c->eip = 0x6de470u; recomp_jump(c, 0x6de472u); return;
}
__attribute__((noinline)) void fn_006de472(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x110u));  /* 006de472 MOV ECX,dword ptr [ESI + 0x110] */
    wr32(0xae7d84u, (uint32_t)(c->r[1]));  /* 006de478 MOV dword ptr [0xae7d84],ECX */
    c->eip = 0x6de478u; recomp_jump(c, 0x6de47eu); return;
}
__attribute__((noinline)) void fn_006de47e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x110u));  /* 006de47e MOV EAX,dword ptr [ESI + 0x110] */
    {   /* 006de484 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6de486u; recomp_jump(c, 0x6de494u); return; }  /* 006de486 JE 0x6de494 */
    c->eip = 0x6de486u; recomp_jump(c, 0x6de488u); return;
}
__attribute__((noinline)) void fn_006de488(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x114u));  /* 006de488 MOV EDX,dword ptr [ESI + 0x114] */
    wr32((c->r[0] + 0x114u), (uint32_t)(c->r[2]));  /* 006de48e MOV dword ptr [EAX + 0x114],EDX */
    c->eip = 0x6de48eu; recomp_jump(c, 0x6de494u); return;
}
__attribute__((noinline)) void fn_006de494(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x114u));  /* 006de494 MOV EAX,dword ptr [ESI + 0x114] */
    {   /* 006de49a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6de49cu; recomp_jump(c, 0x6de4aau); return; }  /* 006de49c JE 0x6de4aa */
    c->eip = 0x6de49cu; recomp_jump(c, 0x6de49eu); return;
}
__attribute__((noinline)) void fn_006de49e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x110u));  /* 006de49e MOV ECX,dword ptr [ESI + 0x110] */
    wr32((c->r[0] + 0x110u), (uint32_t)(c->r[1]));  /* 006de4a4 MOV dword ptr [EAX + 0x110],ECX */
    c->eip = 0x6de4a4u; recomp_jump(c, 0x6de4aau); return;
}
__attribute__((noinline)) void fn_006de4aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae7efcu);  /* 006de4aa MOV EAX,dword ptr [0xae7efc] */
    {   /* 006de4af DEC EAX */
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
    {   /* 006de4b0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(0xae7efcu, (uint32_t)(c->r[0]));  /* 006de4b1 MOV dword ptr [0xae7efc],EAX */
    if (!c->eflags_zf) { c->eip = 0x6de4b6u; recomp_jump(c, 0x6de4c2u); return; }  /* 006de4b6 JNE 0x6de4c2 */
    c->eip = 0x6de4b6u; recomp_jump(c, 0x6de4b8u); return;
}
__attribute__((noinline)) void fn_006de4b8(X86 *RECOMP_CTX c) {
    wr32(0xae7ef8u, (uint32_t)(0x0u));  /* 006de4b8 MOV dword ptr [0xae7ef8],0x0 */
    c->eip = 0x6de4b8u; recomp_jump(c, 0x6de4c2u); return;
}
__attribute__((noinline)) void fn_006de4c2(X86 *RECOMP_CTX c) {
    {   /* 006de4c2 PUSH 0xae7e80 */
        uint32_t v_ = 0xae7e80u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de4c7 CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x6de4cdu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de4c7u; recomp_jump(c, 0x6de4cdu); return;
}
__attribute__((noinline)) void fn_006de4cd(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006de4cd RET */
}
__attribute__((noinline)) void fn_006de4d0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xae7db4u;  /* 006de4d0 MOV EAX,0xae7db4 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006de4d5 RET */
}
__attribute__((noinline)) void fn_006de4e0(X86 *RECOMP_CTX c) {
    {   /* 006de4e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006de4e1 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x10cu));  /* 006de4e3 MOV ECX,dword ptr [ESI + 0x10c] */
    {   /* 006de4e9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(0xa38630u));  /* 006de4eb MOV dword ptr [ESI],0xa38630 */
    if (c->eflags_zf) { c->eip = 0x6de4f1u; recomp_jump(c, 0x6de4f9u); return; }  /* 006de4f1 JE 0x6de4f9 */
    c->eip = 0x6de4f1u; recomp_jump(c, 0x6de4f3u); return;
}
__attribute__((noinline)) void fn_006de4f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 006de4f3 MOV EAX,dword ptr [ECX] */
    {   /* 006de4f5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de4f7 CALL dword ptr [EAX] */
        uint32_t t_ = rd32(c->r[0]);
        c->r[4] -= 4; wr32(c->r[4], 0x6de4f9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de4f7u; recomp_jump(c, 0x6de4f9u); return;
}
__attribute__((noinline)) void fn_006de4f9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006de4f9 MOV ECX,ESI */
    {   /* 006de4fb CALL 0x6de430 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de500u);
        recomp_call(c, 0x6de430u);
    }
    c->eip = 0x6de4fbu; recomp_jump(c, 0x6de500u); return;
}
__attribute__((noinline)) void fn_006de500(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006de500 MOV ECX,ESI */
    {   /* 006de502 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6de503u; recomp_jump(c, 0x6f1e20u); return;  /* 006de503 JMP 0x6f1e20 */
}
__attribute__((noinline)) void fn_006de550(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006de550 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006de554 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de556 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006de557 MOV ESI,ECX */
    if (!c->eflags_zf) { c->eip = 0x6de559u; recomp_jump(c, 0x6de561u); return; }  /* 006de559 JNE 0x6de561 */
    c->eip = 0x6de559u; recomp_jump(c, 0x6de55bu); return;
}
__attribute__((noinline)) void fn_006de55b(X86 *RECOMP_CTX c) {
    {   /* 006de55b XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de55d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006de55e RET 0x4 */
}
__attribute__((noinline)) void fn_006de561(X86 *RECOMP_CTX c) {
    {   /* 006de561 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006de562 MOV ECX,ESI */
    {   /* 006de564 CALL 0x6dde60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de569u);
        recomp_call(c, 0x6dde60u);
    }
    c->eip = 0x6de564u; recomp_jump(c, 0x6de569u); return;
}
__attribute__((noinline)) void fn_006de569(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006de569 MOV AL,0x1 */
    wr8((c->r[6] + 0x1cu), (uint8_t)((uint8_t)c->r[0]));  /* 006de56b MOV byte ptr [ESI + 0x1c],AL */
    {   /* 006de56e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006de56f RET 0x4 */
}
__attribute__((noinline)) void fn_006de580(X86 *RECOMP_CTX c) {
    {   /* 006de580 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 006de581 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 006de585 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de587 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006de588 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 006de58a MOV EAX,dword ptr [ESI + 0x34] */
    if (c->eflags_zf) { c->eip = 0x6de58du; recomp_jump(c, 0x6de5d0u); return; }  /* 006de58d JE 0x6de5d0 */
    c->eip = 0x6de58du; recomp_jump(c, 0x6de58fu); return;
}
__attribute__((noinline)) void fn_006de58f(X86 *RECOMP_CTX c) {
    {   /* 006de58f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de591 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 006de592 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 006de596 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x2cu));  /* 006de597 MOV EDI,dword ptr [ESP + 0x2c] */
    if (!c->eflags_zf) { c->eip = 0x6de59bu; recomp_jump(c, 0x6de5adu); return; }  /* 006de59b JNE 0x6de5ad */
    c->eip = 0x6de59bu; recomp_jump(c, 0x6de59du); return;
}
__attribute__((noinline)) void fn_006de59d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 006de59d MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 006de5a0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de5a2 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de5a4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de5a6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de5a7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de5a8 CALL 0x6ca1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de5adu);
        recomp_call(c, 0x6ca1b0u);
    }
    c->eip = 0x6de5a8u; recomp_jump(c, 0x6de5adu); return;
}
__attribute__((noinline)) void fn_006de5ad(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 006de5ad MOV ECX,dword ptr [ESI + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 006de5b0 MOV EAX,dword ptr [ECX] */
    {   /* 006de5b2 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[5] + 0x24u))) & 0xffffu);  /* 006de5b4 MOV DX,word ptr [EBP + 0x24] */
    {   /* 006de5b8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de5b9 CALL dword ptr [EAX + 0x30] */
        uint32_t t_ = rd32((c->r[0] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x6de5bcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de5b9u; recomp_jump(c, 0x6de5bcu); return;
}
__attribute__((noinline)) void fn_006de5bc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 006de5bc MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 006de5bf PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de5c0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de5c1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de5c2 CALL 0x6ca130 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de5c7u);
        recomp_call(c, 0x6ca130u);
    }
    c->eip = 0x6de5c2u; recomp_jump(c, 0x6de5c7u); return;
}
__attribute__((noinline)) void fn_006de5c7(X86 *RECOMP_CTX c) {
    {   /* 006de5c7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006de5c8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006de5c9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006de5ca XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de5cc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 006de5cd RET 0x20 */
}
__attribute__((noinline)) void fn_006de5d0(X86 *RECOMP_CTX c) {
    {   /* 006de5d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6de5d2u; recomp_jump(c, 0x6de5edu); return; }  /* 006de5d2 JNE 0x6de5ed */
    c->eip = 0x6de5d2u; recomp_jump(c, 0x6de5d4u); return;
}
__attribute__((noinline)) void fn_006de5d4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 006de5d4 MOV ECX,dword ptr [ESI + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 006de5d7 MOV EAX,dword ptr [ECX] */
    {   /* 006de5d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de5db CALL dword ptr [EAX + 0x30] */
        uint32_t t_ = rd32((c->r[0] + 0x30u));
        c->r[4] -= 4; wr32(c->r[4], 0x6de5deu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6de5dbu; recomp_jump(c, 0x6de5deu); return;
}
__attribute__((noinline)) void fn_006de5de(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 006de5de MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 006de5e2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006de5e4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 006de5e5 MOV ECX,dword ptr [ESI + 0x14] */
    {   /* 006de5e8 CALL 0x6ca060 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de5edu);
        recomp_call(c, 0x6ca060u);
    }
    c->eip = 0x6de5e8u; recomp_jump(c, 0x6de5edu); return;
}
__attribute__((noinline)) void fn_006de5ed(X86 *RECOMP_CTX c) {
    {   /* 006de5ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006de5ee XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006de5f0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 006de5f1 RET 0x20 */
}
__attribute__((noinline)) void fn_006de600(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x28u));  /* 006de600 MOV ECX,dword ptr [ECX + 0x28] */
    {   /* 006de603 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6de605u; recomp_jump(c, 0x6de60cu); return; }  /* 006de605 JE 0x6de60c */
    c->eip = 0x6de605u; recomp_jump(c, 0x6de607u); return;
}
__attribute__((noinline)) void fn_006de607(X86 *RECOMP_CTX c) {
    {   /* 006de607 CALL 0x6d7560 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de60cu);
        recomp_call(c, 0x6d7560u);
    }
    c->eip = 0x6de607u; recomp_jump(c, 0x6de60cu); return;
}
__attribute__((noinline)) void fn_006de60c(X86 *RECOMP_CTX c) {
    {   /* 006de60c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 006de60e RET 0x1c */
}
__attribute__((noinline)) void fn_006de620(X86 *RECOMP_CTX c) {
    {   /* 006de620 CALL 0x6c48a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6de625u);
        recomp_call(c, 0x6c48a0u);
    }
    c->eip = 0x6de620u; recomp_jump(c, 0x6de625u); return;
}
__attribute__((noinline)) void fn_006de625(X86 *RECOMP_CTX c) {
    c->eip = 0x6de625u; recomp_jump(c, 0x6d71f0u); return;  /* 006de625 JMP 0x6d71f0 */
}
__attribute__((noinline)) void fn_006deee0(X86 *RECOMP_CTX c) {
    wr32(0xae7210u, (uint32_t)(0x6de640u));  /* 006deee0 MOV dword ptr [0xae7210],0x6de640 */
    wr32(0xae7214u, (uint32_t)(0x6de830u));  /* 006deeea MOV dword ptr [0xae7214],0x6de830 */
    wr32(0xae7218u, (uint32_t)(0x6dea30u));  /* 006deef4 MOV dword ptr [0xae7218],0x6dea30 */
    wr32(0xae721cu, (uint32_t)(0x6debc0u));  /* 006deefe MOV dword ptr [0xae721c],0x6debc0 */
    wr32(0xae7220u, (uint32_t)(0x6ded50u));  /* 006def08 MOV dword ptr [0xae7220],0x6ded50 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006def12 RET */
}
__attribute__((noinline)) void fn_006def20(X86 *RECOMP_CTX c) {
    {   /* 006def20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006def21 MOV ESI,ECX */
    {   /* 006def23 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 006def24 MOV EDI,dword ptr [ESI + 0x44] */
    wr32((c->r[6] + 0x34u), (uint32_t)(0x0u));  /* 006def27 MOV dword ptr [ESI + 0x34],0x0 */
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 006def2e MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 006def31 CMP ECX,dword ptr [EDI] */
        uint32_t a_ = c->r[1], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6def33u; recomp_jump(c, 0x6def4fu); return; }  /* 006def33 JE 0x6def4f */
    c->eip = 0x6def33u; recomp_jump(c, 0x6def35u); return;
}
__attribute__((noinline)) void fn_006def35(X86 *RECOMP_CTX c) {
    {   /* 006def35 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6def37u; recomp_jump(c, 0x6def43u); return; }  /* 006def37 JE 0x6def43 */
    c->eip = 0x6def37u; recomp_jump(c, 0x6def39u); return;
}
__attribute__((noinline)) void fn_006def39(X86 *RECOMP_CTX c) {
    {   /* 006def39 DEC dword ptr [ECX + 0x60] */
        uint32_t ad_ = (c->r[1] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x6def3cu; recomp_jump(c, 0x6def43u); return; }  /* 006def3c JNE 0x6def43 */
    c->eip = 0x6def3cu; recomp_jump(c, 0x6def3eu); return;
}
__attribute__((noinline)) void fn_006def3e(X86 *RECOMP_CTX c) {
    {   /* 006def3e CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x6def43u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x6def3eu; recomp_jump(c, 0x6def43u); return;
}
__attribute__((noinline)) void fn_006def43(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006def43 MOV EAX,dword ptr [EDI] */
    {   /* 006def45 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 006def47 MOV dword ptr [ESI + 0x3c],EAX */
    if (c->eflags_zf) { c->eip = 0x6def4au; recomp_jump(c, 0x6def4fu); return; }  /* 006def4a JE 0x6def4f */
    c->eip = 0x6def4au; recomp_jump(c, 0x6def4cu); return;
}
__attribute__((noinline)) void fn_006def4c(X86 *RECOMP_CTX c) {
    {   /* 006def4c INC dword ptr [EAX + 0x60] */
        uint32_t ad_ = (c->r[0] + 0x60u);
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
    c->eip = 0x6def4cu; recomp_jump(c, 0x6def4fu); return;
}
__attribute__((noinline)) void fn_006def4f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 006def4f MOV EAX,dword ptr [ESI + 0x38] */
    {   /* 006def52 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006def53 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006def54 RET */
}
__attribute__((noinline)) void fn_006def60(X86 *RECOMP_CTX c) {
    {   /* 006def60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006def61 MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 006def63 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 006def66 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6def68u; recomp_jump(c, 0x6def73u); return; }  /* 006def68 JE 0x6def73 */
    c->eip = 0x6def68u; recomp_jump(c, 0x6def6au); return;
}
__attribute__((noinline)) void fn_006def6a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x34u));  /* 006def6a MOV EDX,dword ptr [ESI + 0x34] */
    c->r[0] = rd32(c->r[1]);  /* 006def6d MOV EAX,dword ptr [ECX] */
    {   /* 006def6f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006def70 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x6def73u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6def70u; recomp_jump(c, 0x6def73u); return;
}
__attribute__((noinline)) void fn_006def73(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x34u));  /* 006def73 MOV EDX,dword ptr [ESI + 0x34] */
    c->r[1] = rd32((c->r[6] + 0x38u));  /* 006def76 MOV ECX,dword ptr [ESI + 0x38] */
    {   /* 006def79 INC EDX */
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
    c->r[0] = c->r[2];  /* 006def7a MOV EAX,EDX */
    {   /* 006def7c CMP EAX,ECX */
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
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[2]));  /* 006def7e MOV dword ptr [ESI + 0x34],EDX */
    if (!c->eflags_zf) { c->eip = 0x6def81u; recomp_jump(c, 0x6def87u); return; }  /* 006def81 JNE 0x6def87 */
    c->eip = 0x6def81u; recomp_jump(c, 0x6def83u); return;
}
__attribute__((noinline)) void fn_006def83(X86 *RECOMP_CTX c) {
    {   /* 006def83 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006def85 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006def86 RET */
}
__attribute__((noinline)) void fn_006def87(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 006def87 MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 006def8a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[1] + c->r[0] * 4u);  /* 006def8b LEA EDI,dword ptr [ECX + EAX*0x4] */
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 006def8e MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 006def91 CMP ECX,dword ptr [EDI] */
        uint32_t a_ = c->r[1], b_ = rd32(c->r[7]);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6def93u; recomp_jump(c, 0x6defafu); return; }  /* 006def93 JE 0x6defaf */
    c->eip = 0x6def93u; recomp_jump(c, 0x6def95u); return;
}
__attribute__((noinline)) void fn_006def95(X86 *RECOMP_CTX c) {
    {   /* 006def95 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6def97u; recomp_jump(c, 0x6defa3u); return; }  /* 006def97 JE 0x6defa3 */
    c->eip = 0x6def97u; recomp_jump(c, 0x6def99u); return;
}
__attribute__((noinline)) void fn_006def99(X86 *RECOMP_CTX c) {
    {   /* 006def99 DEC dword ptr [ECX + 0x60] */
        uint32_t ad_ = (c->r[1] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x6def9cu; recomp_jump(c, 0x6defa3u); return; }  /* 006def9c JNE 0x6defa3 */
    c->eip = 0x6def9cu; recomp_jump(c, 0x6def9eu); return;
}
__attribute__((noinline)) void fn_006def9e(X86 *RECOMP_CTX c) {
    {   /* 006def9e CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x6defa3u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x6def9eu; recomp_jump(c, 0x6defa3u); return;
}
__attribute__((noinline)) void fn_006defa3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006defa3 MOV EAX,dword ptr [EDI] */
    {   /* 006defa5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 006defa7 MOV dword ptr [ESI + 0x3c],EAX */
    if (c->eflags_zf) { c->eip = 0x6defaau; recomp_jump(c, 0x6defafu); return; }  /* 006defaa JE 0x6defaf */
    c->eip = 0x6defaau; recomp_jump(c, 0x6defacu); return;
}
__attribute__((noinline)) void fn_006defac(X86 *RECOMP_CTX c) {
    {   /* 006defac INC dword ptr [EAX + 0x60] */
        uint32_t ad_ = (c->r[0] + 0x60u);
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
    c->eip = 0x6defacu; recomp_jump(c, 0x6defafu); return;
}
__attribute__((noinline)) void fn_006defaf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 006defaf MOV EAX,dword ptr [ESI + 0x38] */
    c->r[1] = rd32((c->r[6] + 0x34u));  /* 006defb2 MOV ECX,dword ptr [ESI + 0x34] */
    {   /* 006defb5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006defb6 SUB EAX,ECX */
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
    {   /* 006defb8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006defb9 RET */
}
__attribute__((noinline)) void fn_006defc0(X86 *RECOMP_CTX c) {
    {   /* 006defc0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006defc1 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x1cu))) & 0xffu);  /* 006defc3 MOV AL,byte ptr [ESI + 0x1c] */
    {   /* 006defc6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6defc8u; recomp_jump(c, 0x6defd3u); return; }  /* 006defc8 JNE 0x6defd3 */
    c->eip = 0x6defc8u; recomp_jump(c, 0x6defcau); return;
}
__attribute__((noinline)) void fn_006defca(X86 *RECOMP_CTX c) {
    c->r[0] = 0xffffffffu;  /* 006defca MOV EAX,0xffffffff */
    {   /* 006defcf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 006defd0 RET 0x1c */
}
__attribute__((noinline)) void fn_006defd3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x20u))) & 0xffu);  /* 006defd3 MOV AL,byte ptr [ESI + 0x20] */
    {   /* 006defd6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006defd8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 006defd9 MOV EDI,dword ptr [ESP + 0x18] */
    if (c->eflags_zf) { c->eip = 0x6defddu; recomp_jump(c, 0x6defe8u); return; }  /* 006defdd JE 0x6defe8 */
    c->eip = 0x6defddu; recomp_jump(c, 0x6defdfu); return;
}
__attribute__((noinline)) void fn_006defdf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 006defdf MOV ECX,dword ptr [ESI + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 006defe2 MOV EAX,dword ptr [ECX] */
    {   /* 006defe4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006defe5 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6defe8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6defe5u; recomp_jump(c, 0x6defe8u); return;
}
__attribute__((noinline)) void fn_006defe8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x21u))) & 0xffu);  /* 006defe8 MOV AL,byte ptr [ESI + 0x21] */
    {   /* 006defeb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6defedu; recomp_jump(c, 0x6df00eu); return; }  /* 006defed JE 0x6df00e */
    c->eip = 0x6defedu; recomp_jump(c, 0x6defefu); return;
}
__attribute__((noinline)) void fn_006defef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 006defef MOV ECX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32((c->r[1] + 0x8bcu));  /* 006deff2 MOV ECX,dword ptr [ECX + 0x8bc] */
    {   /* 006deff8 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6deffau; recomp_jump(c, 0x6df00eu); return; }  /* 006deffa JE 0x6df00e */
    c->eip = 0x6deffau; recomp_jump(c, 0x6deffcu); return;
}
__attribute__((noinline)) void fn_006deffc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x24u));  /* 006deffc MOV EDX,dword ptr [EDI + 0x24] */
    c->r[0] = rd32((c->r[7] + 0x20u));  /* 006defff MOV EAX,dword ptr [EDI + 0x20] */
    {   /* 006df002 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006df003 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 006df007 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df008 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df009 CALL 0x6db6a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df00eu);
        recomp_call(c, 0x6db6a0u);
    }
    c->eip = 0x6df009u; recomp_jump(c, 0x6df00eu); return;
}
__attribute__((noinline)) void fn_006df00e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 006df00e MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 006df011 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df013 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x6df014u; recomp_jump(c, 0x6df01bu); return; }  /* 006df014 JE 0x6df01b */
    c->eip = 0x6df014u; recomp_jump(c, 0x6df016u); return;
}
__attribute__((noinline)) void fn_006df016(X86 *RECOMP_CTX c) {
    {   /* 006df016 CALL 0x6d7500 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df01bu);
        recomp_call(c, 0x6d7500u);
    }
    c->eip = 0x6df016u; recomp_jump(c, 0x6df01bu); return;
}
__attribute__((noinline)) void fn_006df01b(X86 *RECOMP_CTX c) {
    {   /* 006df01b XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df01d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 006df01e RET 0x1c */
}
__attribute__((noinline)) void fn_006df030(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 006df030 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[1] + 0x3cu));  /* 006df034 MOV ECX,dword ptr [ECX + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 006df037 MOV EAX,dword ptr [ECX] */
    {   /* 006df039 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df03b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006df03c MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 006df040 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006df041 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 006df045 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006df046 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 006df04a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006df04b MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 006df04f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006df050 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 006df054 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006df055 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 006df059 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df05a CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df05du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df05au; recomp_jump(c, 0x6df05du); return;
}
__attribute__((noinline)) void fn_006df05d(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 32u; recomp_return(c); return;  /* 006df05d RET 0x1c */
}
__attribute__((noinline)) void fn_006df060(X86 *RECOMP_CTX c) {
    {   /* 006df060 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df061 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df062 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df063 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 006df064 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 006df068 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df06a CMP EDI,EBX */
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
    c->r[6] = c->r[1];  /* 006df06c MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x6df06eu; recomp_jump(c, 0x6df087u); return; }  /* 006df06e JE 0x6df087 */
    c->eip = 0x6df06eu; recomp_jump(c, 0x6df070u); return;
}
__attribute__((noinline)) void fn_006df070(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xacee70u);  /* 006df070 MOV EAX,dword ptr [0xacee70] */
    {   /* 006df075 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006df076 MOV ECX,EDI */
    {   /* 006df078 CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df07du);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x6df078u; recomp_jump(c, 0x6df07du); return;
}
__attribute__((noinline)) void fn_006df07d(X86 *RECOMP_CTX c) {
    {   /* 006df07d CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6df07fu; recomp_jump(c, 0x6df087u); return; }  /* 006df07f JE 0x6df087 */
    c->eip = 0x6df07fu; recomp_jump(c, 0x6df081u); return;
}
__attribute__((noinline)) void fn_006df081(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x14u), (uint32_t)(c->r[3]));  /* 006df081 MOV dword ptr [EAX + 0x14],EBX */
    wr32((c->r[0] + 0x18u), (uint32_t)(c->r[3]));  /* 006df084 MOV dword ptr [EAX + 0x18],EBX */
    c->eip = 0x6df084u; recomp_jump(c, 0x6df087u); return;
}
__attribute__((noinline)) void fn_006df087(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 006df087 MOV EAX,dword ptr [ESI + 0x34] */
    c->r[3] = rd32((c->r[4] + 0x30u));  /* 006df08a MOV EBX,dword ptr [ESP + 0x30] */
    c->r[5] = rd32((c->r[4] + 0x2cu));  /* 006df08e MOV EBP,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 006df092 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 006df095 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 006df096 MOV EAX,dword ptr [ESP + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 006df09a MOV EDX,dword ptr [ECX] */
    {   /* 006df09c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df09d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df09e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 006df09f MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 006df0a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 006df0a4 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 006df0a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 006df0a9 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 006df0ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 006df0ae MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 006df0b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df0b3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df0b4 CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df0b7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df0b4u; recomp_jump(c, 0x6df0b7u); return;
}
__attribute__((noinline)) void fn_006df0b7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 006df0b7 MOV ECX,dword ptr [ESI + 0x2c] */
    {   /* 006df0ba TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006df0bc MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_zf) { c->eip = 0x6df0c0u; recomp_jump(c, 0x6df0fcu); return; }  /* 006df0c0 JE 0x6df0fc */
    c->eip = 0x6df0c0u; recomp_jump(c, 0x6df0c2u); return;
}
__attribute__((noinline)) void fn_006df0c2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x3cu));  /* 006df0c2 MOV EDX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32((c->r[2] + 0x44u));  /* 006df0c5 MOV EAX,dword ptr [EDX + 0x44] */
    {   /* 006df0c8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 006df0ca MOV dword ptr [ESP + 0x30],EAX */
    if (c->eflags_zf) { c->eip = 0x6df0ceu; recomp_jump(c, 0x6df0fcu); return; }  /* 006df0ce JE 0x6df0fc */
    c->eip = 0x6df0ceu; recomp_jump(c, 0x6df0d0u); return;
}
__attribute__((noinline)) void fn_006df0d0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x34u));  /* 006df0d0 MOV EDX,dword ptr [ESI + 0x34] */
    {   /* 006df0d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df0d5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 006df0d6 MOV EDX,dword ptr [ESP + 0x30] */
    c->r[0] = rd32(c->r[1]);  /* 006df0da MOV EAX,dword ptr [ECX] */
    {   /* 006df0dc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df0dd PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df0de PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 006df0df MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 006df0e3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 006df0e4 MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 006df0e8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 006df0e9 MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 006df0ed PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 006df0ee MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 006df0f2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x54u));  /* 006df0f3 MOV EDX,dword ptr [ESP + 0x54] */
    {   /* 006df0f7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df0f8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df0f9 CALL dword ptr [EAX + 0x40] */
        uint32_t t_ = rd32((c->r[0] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df0fcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df0f9u; recomp_jump(c, 0x6df0fcu); return;
}
__attribute__((noinline)) void fn_006df0fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 006df0fc MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 006df0ff TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df101u; recomp_jump(c, 0x6df13du); return; }  /* 006df101 JE 0x6df13d */
    c->eip = 0x6df101u; recomp_jump(c, 0x6df103u); return;
}
__attribute__((noinline)) void fn_006df103(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 006df103 MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32((c->r[0] + 0x58u));  /* 006df106 MOV EAX,dword ptr [EAX + 0x58] */
    {   /* 006df109 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 006df10b MOV dword ptr [ESP + 0x30],EAX */
    if (c->eflags_zf) { c->eip = 0x6df10fu; recomp_jump(c, 0x6df13du); return; }  /* 006df10f JE 0x6df13d */
    c->eip = 0x6df10fu; recomp_jump(c, 0x6df111u); return;
}
__attribute__((noinline)) void fn_006df111(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 006df111 MOV EAX,dword ptr [ESI + 0x34] */
    {   /* 006df114 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df116 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 006df117 MOV EAX,dword ptr [ESP + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 006df11b MOV EDX,dword ptr [ECX] */
    {   /* 006df11d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df11e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df11f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 006df120 MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 006df124 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 006df125 MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 006df129 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 006df12a MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 006df12e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 006df12f MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 006df133 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 006df134 MOV EAX,dword ptr [ESP + 0x54] */
    {   /* 006df138 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df139 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df13a CALL dword ptr [EDX + 0x40] */
        uint32_t t_ = rd32((c->r[2] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df13du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df13au; recomp_jump(c, 0x6df13du); return;
}
__attribute__((noinline)) void fn_006df13d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 006df13d MOV EAX,dword ptr [ESI + 0x34] */
    {   /* 006df140 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df142u; recomp_jump(c, 0x6df161u); return; }  /* 006df142 JNE 0x6df161 */
    c->eip = 0x6df142u; recomp_jump(c, 0x6df144u); return;
}
__attribute__((noinline)) void fn_006df144(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 006df144 MOV ECX,dword ptr [ESI + 0x24] */
    {   /* 006df147 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df149u; recomp_jump(c, 0x6df161u); return; }  /* 006df149 JE 0x6df161 */
    c->eip = 0x6df149u; recomp_jump(c, 0x6df14bu); return;
}
__attribute__((noinline)) void fn_006df14b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 006df14b MOV EDX,dword ptr [ESI + 0x18] */
    c->r[0] = rd32(c->r[1]);  /* 006df14e MOV EAX,dword ptr [ECX] */
    c->r[7] = rd32(c->r[2]);  /* 006df150 MOV EDI,dword ptr [EDX] */
    {   /* 006df152 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df154 CALL dword ptr [EAX + 0x74] */
        uint32_t t_ = rd32((c->r[0] + 0x74u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df157u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df154u; recomp_jump(c, 0x6df157u); return;
}
__attribute__((noinline)) void fn_006df157(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 006df157 MOV ECX,dword ptr [ESI + 0x18] */
    {   /* 006df15a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df15b CALL dword ptr [EDI + 0xa8] */
        uint32_t t_ = rd32((c->r[7] + 0xa8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df161u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df15bu; recomp_jump(c, 0x6df161u); return;
}
__attribute__((noinline)) void fn_006df161(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006df161 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 006df165 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006df166 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006df167 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006df168 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 006df169 RET 0x20 */
}
__attribute__((noinline)) void fn_006df170(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 006df170 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 006df174 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df176 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df177 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df178 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006df179 MOV EBX,ECX */
    if (c->eflags_zf) { c->eip = 0x6df17bu; recomp_jump(c, 0x6df1ddu); return; }  /* 006df17b JE 0x6df1dd */
    c->eip = 0x6df17bu; recomp_jump(c, 0x6df17du); return;
}
__attribute__((noinline)) void fn_006df17d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x34u));  /* 006df17d MOV EAX,dword ptr [EBX + 0x34] */
    {   /* 006df180 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006df182 MOV ECX,dword ptr [ESP + 0x14] */
    if (c->eflags_zf) { c->eip = 0x6df186u; recomp_jump(c, 0x6df1a2u); return; }  /* 006df186 JE 0x6df1a2 */
    c->eip = 0x6df186u; recomp_jump(c, 0x6df188u); return;
}
__attribute__((noinline)) void fn_006df188(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[2] + 0x208u));  /* 006df188 MOV EAX,dword ptr [EDX + 0x208] */
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0x2eu)));  /* 006df18e MOVZX EAX,word ptr [EAX + 0x2e] */
    {   /* 006df192 AND EAX,0xf000 */
        uint32_t r_ = (c->r[0] & 0xf000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df197 CMP EAX,0x8000 */
        uint32_t a_ = c->r[0], b_ = 0x8000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df19cu; recomp_jump(c, 0x6df1ddu); return; }  /* 006df19c JNE 0x6df1dd */
    c->eip = 0x6df19cu; recomp_jump(c, 0x6df19eu); return;
}
__attribute__((noinline)) void fn_006df19e(X86 *RECOMP_CTX c) {
    {   /* 006df19e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df1a0u; recomp_jump(c, 0x6df1ddu); return; }  /* 006df1a0 JE 0x6df1dd */
    c->eip = 0x6df1a0u; recomp_jump(c, 0x6df1a2u); return;
}
__attribute__((noinline)) void fn_006df1a2(X86 *RECOMP_CTX c) {
    {   /* 006df1a2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[2] + 0x208u));  /* 006df1a4 MOV EAX,dword ptr [EDX + 0x208] */
    c->r[2] = rd32((c->r[2] + 0x20cu));  /* 006df1aa MOV EDX,dword ptr [EDX + 0x20c] */
    {   /* 006df1b0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x6df1b2u; recomp_jump(c, 0x6df1c9u); return; }  /* 006df1b2 JE 0x6df1c9 */
    c->eip = 0x6df1b2u; recomp_jump(c, 0x6df1b4u); return;
}
__attribute__((noinline)) void fn_006df1b4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x24u));  /* 006df1b4 MOV ESI,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[1] + 0x28u));  /* 006df1b7 MOV EDI,dword ptr [ECX + 0x28] */
    {   /* 006df1ba PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df1bb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x14u));  /* 006df1bc MOV ECX,dword ptr [EBX + 0x14] */
    {   /* 006df1bf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df1c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df1c1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df1c2 CALL 0x6c7ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df1c7u);
        recomp_call(c, 0x6c7ca0u);
    }
    c->eip = 0x6df1c2u; recomp_jump(c, 0x6df1c7u); return;
}
__attribute__((noinline)) void fn_006df1c7(X86 *RECOMP_CTX c) {
    c->eip = 0x6df1c7u; recomp_jump(c, 0x6df1e1u); return;  /* 006df1c7 JMP 0x6df1e1 */
}
__attribute__((noinline)) void fn_006df1c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x24u));  /* 006df1c9 MOV ECX,dword ptr [EBX + 0x24] */
    c->r[7] = rd32((c->r[0] + 0x38u));  /* 006df1cc MOV EDI,dword ptr [EAX + 0x38] */
    {   /* 006df1cf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[3] + 0x14u));  /* 006df1d0 MOV ECX,dword ptr [EBX + 0x14] */
    {   /* 006df1d3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df1d4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df1d5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df1d6 CALL 0x6cc5a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df1dbu);
        recomp_call(c, 0x6cc5a0u);
    }
    c->eip = 0x6df1d6u; recomp_jump(c, 0x6df1dbu); return;
}
__attribute__((noinline)) void fn_006df1db(X86 *RECOMP_CTX c) {
    c->eip = 0x6df1dbu; recomp_jump(c, 0x6df1e1u); return;  /* 006df1db JMP 0x6df1e1 */
}
__attribute__((noinline)) void fn_006df1dd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 006df1dd MOV EDI,dword ptr [ESP + 0x18] */
    c->eip = 0x6df1ddu; recomp_jump(c, 0x6df1e1u); return;
}
__attribute__((noinline)) void fn_006df1e1(X86 *RECOMP_CTX c) {
    {   /* 006df1e1 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df1e3u; recomp_jump(c, 0x6df238u); return; }  /* 006df1e3 JE 0x6df238 */
    c->eip = 0x6df1e3u; recomp_jump(c, 0x6df1e5u); return;
}
__attribute__((noinline)) void fn_006df1e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 006df1e5 MOV EAX,dword ptr [EDI + 0x1c] */
    {   /* 006df1e8 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df1ea TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df1ecu; recomp_jump(c, 0x6df228u); return; }  /* 006df1ec JBE 0x6df228 */
    c->eip = 0x6df1ecu; recomp_jump(c, 0x6df1eeu); return;
}
__attribute__((noinline)) void fn_006df1ee(X86 *RECOMP_CTX c) {
    {   /* 006df1ee CMP ESI,EAX */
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
    {   /* 006df1f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (!c->eflags_cf) { c->eip = 0x6df1f1u; recomp_jump(c, 0x6df1fbu); return; }  /* 006df1f1 JAE 0x6df1fb */
    c->eip = 0x6df1f1u; recomp_jump(c, 0x6df1f3u); return;
}
__attribute__((noinline)) void fn_006df1f3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x20u));  /* 006df1f3 MOV EDX,dword ptr [EDI + 0x20] */
    c->r[2] = rd32((c->r[2] + c->r[6] * 4u));  /* 006df1f6 MOV EDX,dword ptr [EDX + ESI*0x4] */
    c->eip = 0x6df1f9u; recomp_jump(c, 0x6df1fdu); return;  /* 006df1f9 JMP 0x6df1fd */
}
__attribute__((noinline)) void fn_006df1fb(X86 *RECOMP_CTX c) {
    {   /* 006df1fb XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6df1fbu; recomp_jump(c, 0x6df1fdu); return;
}
__attribute__((noinline)) void fn_006df1fd(X86 *RECOMP_CTX c) {
    {   /* 006df1fd CMP ESI,EAX */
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
    if (!c->eflags_cf) { c->eip = 0x6df1ffu; recomp_jump(c, 0x6df209u); return; }  /* 006df1ff JAE 0x6df209 */
    c->eip = 0x6df1ffu; recomp_jump(c, 0x6df201u); return;
}
__attribute__((noinline)) void fn_006df201(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x24u));  /* 006df201 MOV EAX,dword ptr [EDI + 0x24] */
    c->r[1] = rd32((c->r[0] + c->r[6] * 4u));  /* 006df204 MOV ECX,dword ptr [EAX + ESI*0x4] */
    c->eip = 0x6df207u; recomp_jump(c, 0x6df20bu); return;  /* 006df207 JMP 0x6df20b */
}
__attribute__((noinline)) void fn_006df209(X86 *RECOMP_CTX c) {
    {   /* 006df209 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6df209u; recomp_jump(c, 0x6df20bu); return;
}
__attribute__((noinline)) void fn_006df20b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x8u));  /* 006df20b MOV ECX,dword ptr [ECX + 0x8] */
    c->r[0] = rd32((c->r[3] + 0x10u));  /* 006df20e MOV EAX,dword ptr [EBX + 0x10] */
    c->r[5] = rd32(c->r[0]);  /* 006df211 MOV EBP,dword ptr [EAX] */
    {   /* 006df213 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df214 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df216 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df217 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df218 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df219 CALL dword ptr [EBP + 0x190] */
        uint32_t t_ = rd32((c->r[5] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df21fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df219u; recomp_jump(c, 0x6df21fu); return;
}
__attribute__((noinline)) void fn_006df21f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x1cu));  /* 006df21f MOV EAX,dword ptr [EDI + 0x1c] */
    {   /* 006df222 INC ESI */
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
    {   /* 006df223 CMP ESI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6df225u; recomp_jump(c, 0x6df1f3u); return; }  /* 006df225 JB 0x6df1f3 */
    c->eip = 0x6df225u; recomp_jump(c, 0x6df227u); return;
}
__attribute__((noinline)) void fn_006df227(X86 *RECOMP_CTX c) {
    {   /* 006df227 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x6df227u; recomp_jump(c, 0x6df228u); return;
}
__attribute__((noinline)) void fn_006df228(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x30u));  /* 006df228 MOV EAX,dword ptr [EDI + 0x30] */
    c->r[3] = rd32((c->r[3] + 0x10u));  /* 006df22b MOV EBX,dword ptr [EBX + 0x10] */
    c->r[2] = rd32(c->r[3]);  /* 006df22e MOV EDX,dword ptr [EBX] */
    {   /* 006df230 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df231 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df232 CALL dword ptr [EDX + 0x1a0] */
        uint32_t t_ = rd32((c->r[2] + 0x1a0u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df238u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df232u; recomp_jump(c, 0x6df238u); return;
}
__attribute__((noinline)) void fn_006df238(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 006df238 MOV EAX,EDI */
    {   /* 006df23a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006df23b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006df23c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 006df23d RET 0x10 */
}
__attribute__((noinline)) void fn_006df240(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x24u));  /* 006df240 MOV EAX,dword ptr [ECX + 0x24] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df243 RET */
}
__attribute__((noinline)) void fn_006df250(X86 *RECOMP_CTX c) {
    {   /* 006df250 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df251 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006df252 MOV EBX,ECX */
    c->r[6] = rd32((c->r[3] + 0x24u));  /* 006df254 MOV ESI,dword ptr [EBX + 0x24] */
    {   /* 006df257 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 006df258 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 006df25c CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x6df25eu; recomp_jump(c, 0x6df28fu); return; }  /* 006df25e JE 0x6df28f */
    c->eip = 0x6df25eu; recomp_jump(c, 0x6df260u); return;
}
__attribute__((noinline)) void fn_006df260(X86 *RECOMP_CTX c) {
    {   /* 006df260 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df262u; recomp_jump(c, 0x6df27eu); return; }  /* 006df262 JE 0x6df27e */
    c->eip = 0x6df262u; recomp_jump(c, 0x6df264u); return;
}
__attribute__((noinline)) void fn_006df264(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006df264 LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006df267 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df268 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6df26eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df268u; recomp_jump(c, 0x6df26eu); return;
}
__attribute__((noinline)) void fn_006df26e(X86 *RECOMP_CTX c) {
    {   /* 006df26e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df270u; recomp_jump(c, 0x6df27eu); return; }  /* 006df270 JNE 0x6df27e */
    c->eip = 0x6df270u; recomp_jump(c, 0x6df272u); return;
}
__attribute__((noinline)) void fn_006df272(X86 *RECOMP_CTX c) {
    {   /* 006df272 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df274u; recomp_jump(c, 0x6df27eu); return; }  /* 006df274 JE 0x6df27e */
    c->eip = 0x6df274u; recomp_jump(c, 0x6df276u); return;
}
__attribute__((noinline)) void fn_006df276(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006df276 MOV EDX,dword ptr [ESI] */
    {   /* 006df278 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006df27a MOV ECX,ESI */
    {   /* 006df27c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6df27eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df27cu; recomp_jump(c, 0x6df27eu); return;
}
__attribute__((noinline)) void fn_006df27e(X86 *RECOMP_CTX c) {
    {   /* 006df27e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[3] + 0x24u), (uint32_t)(c->r[7]));  /* 006df280 MOV dword ptr [EBX + 0x24],EDI */
    if (c->eflags_zf) { c->eip = 0x6df283u; recomp_jump(c, 0x6df28fu); return; }  /* 006df283 JE 0x6df28f */
    c->eip = 0x6df283u; recomp_jump(c, 0x6df285u); return;
}
__attribute__((noinline)) void fn_006df285(X86 *RECOMP_CTX c) {
    {   /* 006df285 ADD EDI,0x4 */
        uint32_t a_ = c->r[7], b_ = 0x4u;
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
    {   /* 006df288 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df289 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6df28fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df289u; recomp_jump(c, 0x6df28fu); return;
}
__attribute__((noinline)) void fn_006df28f(X86 *RECOMP_CTX c) {
    {   /* 006df28f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006df290 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006df291 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006df292 RET 0x4 */
}
__attribute__((noinline)) void fn_006df2a0(X86 *RECOMP_CTX c) {
    {   /* 006df2a0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df2a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006df2a2 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 006df2a4 MOV EAX,dword ptr [EDI + 0x38] */
    {   /* 006df2a7 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df2a9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df2abu; recomp_jump(c, 0x6df2dbu); return; }  /* 006df2ab JBE 0x6df2db */
    c->eip = 0x6df2abu; recomp_jump(c, 0x6df2adu); return;
}
__attribute__((noinline)) void fn_006df2ad(X86 *RECOMP_CTX c) {
    {   /* 006df2ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[7];  /* 006df2ae MOV EDI,EDI */
    c->eip = 0x6df2aeu; recomp_jump(c, 0x6df2b0u); return;
}
__attribute__((noinline)) void fn_006df2b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x44u));  /* 006df2b0 MOV EAX,dword ptr [EDI + 0x44] */
    c->r[6] = rd32((c->r[0] + c->r[5] * 4u));  /* 006df2b3 MOV ESI,dword ptr [EAX + EBP*0x4] */
    {   /* 006df2b6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df2b8u; recomp_jump(c, 0x6df2d2u); return; }  /* 006df2b8 JE 0x6df2d2 */
    c->eip = 0x6df2b8u; recomp_jump(c, 0x6df2bau); return;
}
__attribute__((noinline)) void fn_006df2ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 006df2ba MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 006df2bd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df2bfu; recomp_jump(c, 0x6df2c6u); return; }  /* 006df2bf JE 0x6df2c6 */
    c->eip = 0x6df2bfu; recomp_jump(c, 0x6df2c1u); return;
}
__attribute__((noinline)) void fn_006df2c1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 006df2c1 MOV EDX,dword ptr [ECX] */
    {   /* 006df2c3 CALL dword ptr [EDX + 0x40] */
        uint32_t t_ = rd32((c->r[2] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df2c6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df2c3u; recomp_jump(c, 0x6df2c6u); return;
}
__attribute__((noinline)) void fn_006df2c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 006df2c6 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 006df2c9 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df2cbu; recomp_jump(c, 0x6df2d2u); return; }  /* 006df2cb JE 0x6df2d2 */
    c->eip = 0x6df2cbu; recomp_jump(c, 0x6df2cdu); return;
}
__attribute__((noinline)) void fn_006df2cd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 006df2cd MOV EAX,dword ptr [ECX] */
    {   /* 006df2cf CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df2d2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df2cfu; recomp_jump(c, 0x6df2d2u); return;
}
__attribute__((noinline)) void fn_006df2d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 006df2d2 MOV EAX,dword ptr [EDI + 0x38] */
    {   /* 006df2d5 INC EBP */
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
    {   /* 006df2d6 CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6df2d8u; recomp_jump(c, 0x6df2b0u); return; }  /* 006df2d8 JB 0x6df2b0 */
    c->eip = 0x6df2d8u; recomp_jump(c, 0x6df2dau); return;
}
__attribute__((noinline)) void fn_006df2da(X86 *RECOMP_CTX c) {
    {   /* 006df2da POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6df2dau; recomp_jump(c, 0x6df2dbu); return;
}
__attribute__((noinline)) void fn_006df2db(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x1cu), (uint8_t)(0x0u));  /* 006df2db MOV byte ptr [EDI + 0x1c],0x0 */
    {   /* 006df2df POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006df2e0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df2e1 RET */
}
__attribute__((noinline)) void fn_006df2f0(X86 *RECOMP_CTX c) {
    {   /* 006df2f0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006df2f1 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x14u));  /* 006df2f3 MOV EAX,dword ptr [EDI + 0x14] */
    {   /* 006df2f6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df2f8u; recomp_jump(c, 0x6df335u); return; }  /* 006df2f8 JE 0x6df335 */
    c->eip = 0x6df2f8u; recomp_jump(c, 0x6df2fau); return;
}
__attribute__((noinline)) void fn_006df2fa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 006df2fa MOV EAX,dword ptr [EDI + 0x38] */
    {   /* 006df2fd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df2fe XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df300 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df302u; recomp_jump(c, 0x6df330u); return; }  /* 006df302 JBE 0x6df330 */
    c->eip = 0x6df302u; recomp_jump(c, 0x6df304u); return;
}
__attribute__((noinline)) void fn_006df304(X86 *RECOMP_CTX c) {
    {   /* 006df304 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6df304u; recomp_jump(c, 0x6df305u); return;
}
__attribute__((noinline)) void fn_006df305(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x44u));  /* 006df305 MOV EAX,dword ptr [EDI + 0x44] */
    c->r[6] = rd32((c->r[0] + c->r[3] * 4u));  /* 006df308 MOV ESI,dword ptr [EAX + EBX*0x4] */
    {   /* 006df30b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df30du; recomp_jump(c, 0x6df327u); return; }  /* 006df30d JE 0x6df327 */
    c->eip = 0x6df30du; recomp_jump(c, 0x6df30fu); return;
}
__attribute__((noinline)) void fn_006df30f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 006df30f MOV ECX,dword ptr [ESI + 0x44] */
    {   /* 006df312 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df314u; recomp_jump(c, 0x6df31bu); return; }  /* 006df314 JE 0x6df31b */
    c->eip = 0x6df314u; recomp_jump(c, 0x6df316u); return;
}
__attribute__((noinline)) void fn_006df316(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 006df316 MOV EDX,dword ptr [ECX] */
    {   /* 006df318 CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df31bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df318u; recomp_jump(c, 0x6df31bu); return;
}
__attribute__((noinline)) void fn_006df31b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 006df31b MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 006df31e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df320u; recomp_jump(c, 0x6df327u); return; }  /* 006df320 JE 0x6df327 */
    c->eip = 0x6df320u; recomp_jump(c, 0x6df322u); return;
}
__attribute__((noinline)) void fn_006df322(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 006df322 MOV EAX,dword ptr [ECX] */
    {   /* 006df324 CALL dword ptr [EAX + 0x5c] */
        uint32_t t_ = rd32((c->r[0] + 0x5cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6df327u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df324u; recomp_jump(c, 0x6df327u); return;
}
__attribute__((noinline)) void fn_006df327(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x38u));  /* 006df327 MOV EAX,dword ptr [EDI + 0x38] */
    {   /* 006df32a INC EBX */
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
    {   /* 006df32b CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6df32du; recomp_jump(c, 0x6df305u); return; }  /* 006df32d JB 0x6df305 */
    c->eip = 0x6df32du; recomp_jump(c, 0x6df32fu); return;
}
__attribute__((noinline)) void fn_006df32f(X86 *RECOMP_CTX c) {
    {   /* 006df32f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6df32fu; recomp_jump(c, 0x6df330u); return;
}
__attribute__((noinline)) void fn_006df330(X86 *RECOMP_CTX c) {
    wr8((c->r[7] + 0x1cu), (uint8_t)(0x1u));  /* 006df330 MOV byte ptr [EDI + 0x1c],0x1 */
    {   /* 006df334 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6df334u; recomp_jump(c, 0x6df335u); return;
}
__attribute__((noinline)) void fn_006df335(X86 *RECOMP_CTX c) {
    {   /* 006df335 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df336 RET */
}
__attribute__((noinline)) void fn_006df340(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x4au)));  /* 006df340 MOVZX EDX,word ptr [ECX + 0x4a] */
    {   /* 006df344 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df345 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df347 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df349 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df34au; recomp_jump(c, 0x6df361u); return; }  /* 006df34a JBE 0x6df361 */
    c->eip = 0x6df34au; recomp_jump(c, 0x6df34cu); return;
}
__attribute__((noinline)) void fn_006df34c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x44u));  /* 006df34c MOV ECX,dword ptr [ECX + 0x44] */
    ;  /* 006df34f NOP */
    c->eip = 0x6df34fu; recomp_jump(c, 0x6df350u); return;
}
__attribute__((noinline)) void fn_006df350(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 006df350 MOV ESI,dword ptr [ECX] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 006df352 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 006df355 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df357u; recomp_jump(c, 0x6df366u); return; }  /* 006df357 JE 0x6df366 */
    c->eip = 0x6df357u; recomp_jump(c, 0x6df359u); return;
}
__attribute__((noinline)) void fn_006df359(X86 *RECOMP_CTX c) {
    {   /* 006df359 INC EAX */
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
    {   /* 006df35a ADD ECX,0x4 */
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
    {   /* 006df35d CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x6df35fu; recomp_jump(c, 0x6df350u); return; }  /* 006df35f JB 0x6df350 */
    c->eip = 0x6df35fu; recomp_jump(c, 0x6df361u); return;
}
__attribute__((noinline)) void fn_006df361(X86 *RECOMP_CTX c) {
    {   /* 006df361 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006df362 MOV AL,0x1 */
    {   /* 006df364 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df365 RET */
}
__attribute__((noinline)) void fn_006df366(X86 *RECOMP_CTX c) {
    {   /* 006df366 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006df367 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df369 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df36a RET */
}
__attribute__((noinline)) void fn_006df370(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x4au)));  /* 006df370 MOVZX EDX,word ptr [ECX + 0x4a] */
    {   /* 006df374 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df375 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df377 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df379 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df37au; recomp_jump(c, 0x6df391u); return; }  /* 006df37a JBE 0x6df391 */
    c->eip = 0x6df37au; recomp_jump(c, 0x6df37cu); return;
}
__attribute__((noinline)) void fn_006df37c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x44u));  /* 006df37c MOV ECX,dword ptr [ECX + 0x44] */
    ;  /* 006df37f NOP */
    c->eip = 0x6df37fu; recomp_jump(c, 0x6df380u); return;
}
__attribute__((noinline)) void fn_006df380(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 006df380 MOV ESI,dword ptr [ECX] */
    c->r[7] = rd32((c->r[6] + 0x58u));  /* 006df382 MOV EDI,dword ptr [ESI + 0x58] */
    {   /* 006df385 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df387u; recomp_jump(c, 0x6df396u); return; }  /* 006df387 JNE 0x6df396 */
    c->eip = 0x6df387u; recomp_jump(c, 0x6df389u); return;
}
__attribute__((noinline)) void fn_006df389(X86 *RECOMP_CTX c) {
    {   /* 006df389 INC EAX */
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
    {   /* 006df38a ADD ECX,0x4 */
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
    {   /* 006df38d CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x6df38fu; recomp_jump(c, 0x6df380u); return; }  /* 006df38f JB 0x6df380 */
    c->eip = 0x6df38fu; recomp_jump(c, 0x6df391u); return;
}
__attribute__((noinline)) void fn_006df391(X86 *RECOMP_CTX c) {
    {   /* 006df391 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006df392 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df394 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df395 RET */
}
__attribute__((noinline)) void fn_006df396(X86 *RECOMP_CTX c) {
    {   /* 006df396 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006df397 MOV AL,0x1 */
    {   /* 006df399 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df39a RET */
}
__attribute__((noinline)) void fn_006df3a0(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x4au)));  /* 006df3a0 MOVZX EDX,word ptr [ECX + 0x4a] */
    {   /* 006df3a4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df3a5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df3a7 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df3a9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df3aau; recomp_jump(c, 0x6df3c1u); return; }  /* 006df3aa JBE 0x6df3c1 */
    c->eip = 0x6df3aau; recomp_jump(c, 0x6df3acu); return;
}
__attribute__((noinline)) void fn_006df3ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x44u));  /* 006df3ac MOV ECX,dword ptr [ECX + 0x44] */
    ;  /* 006df3af NOP */
    c->eip = 0x6df3afu; recomp_jump(c, 0x6df3b0u); return;
}
__attribute__((noinline)) void fn_006df3b0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 006df3b0 MOV ESI,dword ptr [ECX] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 006df3b2 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 006df3b5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df3b7u; recomp_jump(c, 0x6df3c6u); return; }  /* 006df3b7 JE 0x6df3c6 */
    c->eip = 0x6df3b7u; recomp_jump(c, 0x6df3b9u); return;
}
__attribute__((noinline)) void fn_006df3b9(X86 *RECOMP_CTX c) {
    {   /* 006df3b9 INC EAX */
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
    {   /* 006df3ba ADD ECX,0x4 */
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
    {   /* 006df3bd CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x6df3bfu; recomp_jump(c, 0x6df3b0u); return; }  /* 006df3bf JB 0x6df3b0 */
    c->eip = 0x6df3bfu; recomp_jump(c, 0x6df3c1u); return;
}
__attribute__((noinline)) void fn_006df3c1(X86 *RECOMP_CTX c) {
    {   /* 006df3c1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006df3c2 MOV AL,0x1 */
    {   /* 006df3c4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df3c5 RET */
}
__attribute__((noinline)) void fn_006df3c6(X86 *RECOMP_CTX c) {
    {   /* 006df3c6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006df3c7 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df3c9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df3ca RET */
}
__attribute__((noinline)) void fn_006df3d0(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[1] + 0x4au)));  /* 006df3d0 MOVZX EDX,word ptr [ECX + 0x4a] */
    {   /* 006df3d4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df3d5 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df3d7 TEST EDX,EDX */
        uint32_t r_ = (c->r[2] & c->r[2]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df3d9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df3dau; recomp_jump(c, 0x6df3f1u); return; }  /* 006df3da JBE 0x6df3f1 */
    c->eip = 0x6df3dau; recomp_jump(c, 0x6df3dcu); return;
}
__attribute__((noinline)) void fn_006df3dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x44u));  /* 006df3dc MOV ECX,dword ptr [ECX + 0x44] */
    ;  /* 006df3df NOP */
    c->eip = 0x6df3dfu; recomp_jump(c, 0x6df3e0u); return;
}
__attribute__((noinline)) void fn_006df3e0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[1]);  /* 006df3e0 MOV ESI,dword ptr [ECX] */
    c->r[7] = rd32((c->r[6] + 0x44u));  /* 006df3e2 MOV EDI,dword ptr [ESI + 0x44] */
    {   /* 006df3e5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df3e7u; recomp_jump(c, 0x6df3f6u); return; }  /* 006df3e7 JNE 0x6df3f6 */
    c->eip = 0x6df3e7u; recomp_jump(c, 0x6df3e9u); return;
}
__attribute__((noinline)) void fn_006df3e9(X86 *RECOMP_CTX c) {
    {   /* 006df3e9 INC EAX */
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
    {   /* 006df3ea ADD ECX,0x4 */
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
    {   /* 006df3ed CMP EAX,EDX */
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
    if (c->eflags_cf) { c->eip = 0x6df3efu; recomp_jump(c, 0x6df3e0u); return; }  /* 006df3ef JB 0x6df3e0 */
    c->eip = 0x6df3efu; recomp_jump(c, 0x6df3f1u); return;
}
__attribute__((noinline)) void fn_006df3f1(X86 *RECOMP_CTX c) {
    {   /* 006df3f1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006df3f2 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df3f4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df3f5 RET */
}
__attribute__((noinline)) void fn_006df3f6(X86 *RECOMP_CTX c) {
    {   /* 006df3f6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006df3f7 MOV AL,0x1 */
    {   /* 006df3f9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df3fa RET */
}
__attribute__((noinline)) void fn_006df400(X86 *RECOMP_CTX c) {
    {   /* 006df400 SUB ESP,0x14 */
        uint32_t a_ = c->r[4], b_ = 0x14u;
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
    c->r[0] = rd32(0xacee70u);  /* 006df403 MOV EAX,dword ptr [0xacee70] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 006df408 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 006df40c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df40d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df40e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df40f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df410 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df411 CALL 0x6f1b20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df416u);
        recomp_call(c, 0x6f1b20u);
    }
    c->eip = 0x6df411u; recomp_jump(c, 0x6df416u); return;
}
__attribute__((noinline)) void fn_006df416(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 006df416 MOV EBX,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[3] + 0x30u));  /* 006df41a MOV EAX,dword ptr [EBX + 0x30] */
    {   /* 006df41d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df41f XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df421 CMP EAX,ESI */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 006df423 MOV dword ptr [ESP + 0x1c],EBP */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 006df427 MOV dword ptr [ESP + 0x10],ESI */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 006df42b MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x6df42fu; recomp_jump(c, 0x6df46du); return; }  /* 006df42f JE 0x6df46d */
    c->eip = 0x6df42fu; recomp_jump(c, 0x6df431u); return;
}
__attribute__((noinline)) void fn_006df431(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[0] + 0x18u)));  /* 006df431 MOVZX EDI,word ptr [EAX + 0x18] */
    {   /* 006df435 CMP EDI,ESI */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df437u; recomp_jump(c, 0x6df462u); return; }  /* 006df437 JBE 0x6df462 */
    c->eip = 0x6df437u; recomp_jump(c, 0x6df439u); return;
}
__attribute__((noinline)) void fn_006df439(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 006df439 LEA ESP,dword ptr [ESP] */
    c->eip = 0x6df439u; recomp_jump(c, 0x6df440u); return;
}
__attribute__((noinline)) void fn_006df440(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x30u));  /* 006df440 MOV ECX,dword ptr [EBX + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 006df443 MOV EDX,dword ptr [ECX] */
    {   /* 006df445 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df446 CALL dword ptr [EDX + 0x3c] */
        uint32_t t_ = rd32((c->r[2] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6df449u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df446u; recomp_jump(c, 0x6df449u); return;
}
__attribute__((noinline)) void fn_006df449(X86 *RECOMP_CTX c) {
    {   /* 006df449 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df44bu; recomp_jump(c, 0x6df45du); return; }  /* 006df44b JE 0x6df45d */
    c->eip = 0x6df44bu; recomp_jump(c, 0x6df44du); return;
}
__attribute__((noinline)) void fn_006df44d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 006df44d MOV EAX,dword ptr [EAX + 0x14] */
    {   /* 006df450 AND EAX,0xf0000000 */
        uint32_t r_ = (c->r[0] & 0xf0000000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df455 CMP EAX,0x30000000 */
        uint32_t a_ = c->r[0], b_ = 0x30000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df45au; recomp_jump(c, 0x6df45du); return; }  /* 006df45a JNE 0x6df45d */
    c->eip = 0x6df45au; recomp_jump(c, 0x6df45cu); return;
}
__attribute__((noinline)) void fn_006df45c(X86 *RECOMP_CTX c) {
    {   /* 006df45c INC EBP */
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
    c->eip = 0x6df45cu; recomp_jump(c, 0x6df45du); return;
}
__attribute__((noinline)) void fn_006df45d(X86 *RECOMP_CTX c) {
    {   /* 006df45d INC ESI */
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
    {   /* 006df45e CMP ESI,EDI */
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
    if (c->eflags_cf) { c->eip = 0x6df460u; recomp_jump(c, 0x6df440u); return; }  /* 006df460 JB 0x6df440 */
    c->eip = 0x6df460u; recomp_jump(c, 0x6df462u); return;
}
__attribute__((noinline)) void fn_006df462(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[3] + 0x4au)));  /* 006df462 MOVZX ECX,word ptr [EBX + 0x4a] */
    c->r[1] = imul2_32_f(c, c->r[1], c->r[5]);  /* 006df466 IMUL ECX,EBP */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[1]));  /* 006df469 MOV dword ptr [ESP + 0x1c],ECX */
    c->eip = 0x6df469u; recomp_jump(c, 0x6df46du); return;
}
__attribute__((noinline)) void fn_006df46d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x2cu));  /* 006df46d MOV EAX,dword ptr [EBX + 0x2c] */
    {   /* 006df470 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df472u; recomp_jump(c, 0x6df4b2u); return; }  /* 006df472 JE 0x6df4b2 */
    c->eip = 0x6df472u; recomp_jump(c, 0x6df474u); return;
}
__attribute__((noinline)) void fn_006df474(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[0] + 0x18u)));  /* 006df474 MOVZX EDI,word ptr [EAX + 0x18] */
    {   /* 006df478 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df47a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df47cu; recomp_jump(c, 0x6df4a5u); return; }  /* 006df47c JBE 0x6df4a5 */
    c->eip = 0x6df47cu; recomp_jump(c, 0x6df47eu); return;
}
__attribute__((noinline)) void fn_006df47e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 006df47e MOV EDI,EDI */
    c->eip = 0x6df47eu; recomp_jump(c, 0x6df480u); return;
}
__attribute__((noinline)) void fn_006df480(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x2cu));  /* 006df480 MOV ECX,dword ptr [EBX + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 006df483 MOV EDX,dword ptr [ECX] */
    {   /* 006df485 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df486 CALL dword ptr [EDX + 0x3c] */
        uint32_t t_ = rd32((c->r[2] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6df489u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df486u; recomp_jump(c, 0x6df489u); return;
}
__attribute__((noinline)) void fn_006df489(X86 *RECOMP_CTX c) {
    {   /* 006df489 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df48bu; recomp_jump(c, 0x6df4a0u); return; }  /* 006df48b JE 0x6df4a0 */
    c->eip = 0x6df48bu; recomp_jump(c, 0x6df48du); return;
}
__attribute__((noinline)) void fn_006df48d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 006df48d MOV EAX,dword ptr [EAX + 0x14] */
    {   /* 006df490 AND EAX,0xf0000000 */
        uint32_t r_ = (c->r[0] & 0xf0000000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df495 CMP EAX,0x30000000 */
        uint32_t a_ = c->r[0], b_ = 0x30000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df49au; recomp_jump(c, 0x6df4a0u); return; }  /* 006df49a JNE 0x6df4a0 */
    c->eip = 0x6df49au; recomp_jump(c, 0x6df49cu); return;
}
__attribute__((noinline)) void fn_006df49c(X86 *RECOMP_CTX c) {
    {   /* 006df49c INC dword ptr [ESP + 0x10] */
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
    c->eip = 0x6df49cu; recomp_jump(c, 0x6df4a0u); return;
}
__attribute__((noinline)) void fn_006df4a0(X86 *RECOMP_CTX c) {
    {   /* 006df4a0 INC ESI */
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
    {   /* 006df4a1 CMP ESI,EDI */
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
    if (c->eflags_cf) { c->eip = 0x6df4a3u; recomp_jump(c, 0x6df480u); return; }  /* 006df4a3 JB 0x6df480 */
    c->eip = 0x6df4a3u; recomp_jump(c, 0x6df4a5u); return;
}
__attribute__((noinline)) void fn_006df4a5(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[3] + 0x4au)));  /* 006df4a5 MOVZX ECX,word ptr [EBX + 0x4a] */
    c->r[1] = imul2_32_f(c, c->r[1], rd32((c->r[4] + 0x10u)));  /* 006df4a9 IMUL ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 006df4ae MOV dword ptr [ESP + 0x10],ECX */
    c->eip = 0x6df4aeu; recomp_jump(c, 0x6df4b2u); return;
}
__attribute__((noinline)) void fn_006df4b2(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[3] + 0x4au)));  /* 006df4b2 MOVZX EDI,word ptr [EBX + 0x4a] */
    {   /* 006df4b6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df4b8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 006df4ba MOV dword ptr [ESP + 0x20],EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 006df4be MOV dword ptr [ESP + 0x18],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df4c2u; recomp_jump(c, 0x6df55du); return; }  /* 006df4c2 JBE 0x6df55d */
    c->eip = 0x6df4c2u; recomp_jump(c, 0x6df4c8u); return;
}
__attribute__((noinline)) void fn_006df4c8(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x44u));  /* 006df4c8 MOV EDX,dword ptr [EBX + 0x44] */
    c->r[5] = rd32((c->r[2] + c->r[0] * 4u));  /* 006df4cb MOV EBP,dword ptr [EDX + EAX*0x4] */
    {   /* 006df4ce TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df4d0u; recomp_jump(c, 0x6df544u); return; }  /* 006df4d0 JE 0x6df544 */
    c->eip = 0x6df4d0u; recomp_jump(c, 0x6df4d2u); return;
}
__attribute__((noinline)) void fn_006df4d2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x34u));  /* 006df4d2 MOV ESI,dword ptr [EBP + 0x34] */
    {   /* 006df4d5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df4d7u; recomp_jump(c, 0x6df509u); return; }  /* 006df4d7 JE 0x6df509 */
    c->eip = 0x6df4d7u; recomp_jump(c, 0x6df4d9u); return;
}
__attribute__((noinline)) void fn_006df4d9(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0x18u)));  /* 006df4d9 MOVZX EBX,word ptr [ESI + 0x18] */
    {   /* 006df4dd XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df4df TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df4e1u; recomp_jump(c, 0x6df509u); return; }  /* 006df4e1 JBE 0x6df509 */
    c->eip = 0x6df4e1u; recomp_jump(c, 0x6df4e3u); return;
}
__attribute__((noinline)) void fn_006df4e3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006df4e3 MOV EAX,dword ptr [ESI] */
    {   /* 006df4e5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006df4e6 MOV ECX,ESI */
    {   /* 006df4e8 CALL dword ptr [EAX + 0x3c] */
        uint32_t t_ = rd32((c->r[0] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6df4ebu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df4e8u; recomp_jump(c, 0x6df4ebu); return;
}
__attribute__((noinline)) void fn_006df4eb(X86 *RECOMP_CTX c) {
    {   /* 006df4eb TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df4edu; recomp_jump(c, 0x6df504u); return; }  /* 006df4ed JE 0x6df504 */
    c->eip = 0x6df4edu; recomp_jump(c, 0x6df4efu); return;
}
__attribute__((noinline)) void fn_006df4ef(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x14u));  /* 006df4ef MOV ECX,dword ptr [EAX + 0x14] */
    {   /* 006df4f2 AND ECX,0xf0000000 */
        uint32_t r_ = (c->r[1] & 0xf0000000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df4f8 CMP ECX,0x30000000 */
        uint32_t a_ = c->r[1], b_ = 0x30000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df4feu; recomp_jump(c, 0x6df504u); return; }  /* 006df4fe JNE 0x6df504 */
    c->eip = 0x6df4feu; recomp_jump(c, 0x6df500u); return;
}
__attribute__((noinline)) void fn_006df500(X86 *RECOMP_CTX c) {
    {   /* 006df500 INC dword ptr [ESP + 0x10] */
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
    c->eip = 0x6df500u; recomp_jump(c, 0x6df504u); return;
}
__attribute__((noinline)) void fn_006df504(X86 *RECOMP_CTX c) {
    {   /* 006df504 INC EDI */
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
    {   /* 006df505 CMP EDI,EBX */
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
    if (c->eflags_cf) { c->eip = 0x6df507u; recomp_jump(c, 0x6df4e3u); return; }  /* 006df507 JB 0x6df4e3 */
    c->eip = 0x6df507u; recomp_jump(c, 0x6df509u); return;
}
__attribute__((noinline)) void fn_006df509(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x48u));  /* 006df509 MOV ESI,dword ptr [EBP + 0x48] */
    {   /* 006df50c TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df50eu; recomp_jump(c, 0x6df544u); return; }  /* 006df50e JE 0x6df544 */
    c->eip = 0x6df50eu; recomp_jump(c, 0x6df510u); return;
}
__attribute__((noinline)) void fn_006df510(X86 *RECOMP_CTX c) {
    c->r[3] = (uint32_t)(rd16((c->r[6] + 0x18u)));  /* 006df510 MOVZX EBX,word ptr [ESI + 0x18] */
    {   /* 006df514 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df516 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df518u; recomp_jump(c, 0x6df544u); return; }  /* 006df518 JBE 0x6df544 */
    c->eip = 0x6df518u; recomp_jump(c, 0x6df51au); return;
}
__attribute__((noinline)) void fn_006df51a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 006df51a LEA EBX,dword ptr [EBX] */
    c->eip = 0x6df51au; recomp_jump(c, 0x6df520u); return;
}
__attribute__((noinline)) void fn_006df520(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006df520 MOV EDX,dword ptr [ESI] */
    {   /* 006df522 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006df523 MOV ECX,ESI */
    {   /* 006df525 CALL dword ptr [EDX + 0x3c] */
        uint32_t t_ = rd32((c->r[2] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6df528u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df525u; recomp_jump(c, 0x6df528u); return;
}
__attribute__((noinline)) void fn_006df528(X86 *RECOMP_CTX c) {
    {   /* 006df528 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df52au; recomp_jump(c, 0x6df53fu); return; }  /* 006df52a JE 0x6df53f */
    c->eip = 0x6df52au; recomp_jump(c, 0x6df52cu); return;
}
__attribute__((noinline)) void fn_006df52c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x14u));  /* 006df52c MOV EAX,dword ptr [EAX + 0x14] */
    {   /* 006df52f AND EAX,0xf0000000 */
        uint32_t r_ = (c->r[0] & 0xf0000000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df534 CMP EAX,0x30000000 */
        uint32_t a_ = c->r[0], b_ = 0x30000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df539u; recomp_jump(c, 0x6df53fu); return; }  /* 006df539 JNE 0x6df53f */
    c->eip = 0x6df539u; recomp_jump(c, 0x6df53bu); return;
}
__attribute__((noinline)) void fn_006df53b(X86 *RECOMP_CTX c) {
    {   /* 006df53b INC dword ptr [ESP + 0x1c] */
        uint32_t ad_ = (c->r[4] + 0x1cu);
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
    c->eip = 0x6df53bu; recomp_jump(c, 0x6df53fu); return;
}
__attribute__((noinline)) void fn_006df53f(X86 *RECOMP_CTX c) {
    {   /* 006df53f INC EDI */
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
    {   /* 006df540 CMP EDI,EBX */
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
    if (c->eflags_cf) { c->eip = 0x6df542u; recomp_jump(c, 0x6df520u); return; }  /* 006df542 JB 0x6df520 */
    c->eip = 0x6df542u; recomp_jump(c, 0x6df544u); return;
}
__attribute__((noinline)) void fn_006df544(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 006df544 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[7] = rd32((c->r[4] + 0x20u));  /* 006df548 MOV EDI,dword ptr [ESP + 0x20] */
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 006df54c MOV EBX,dword ptr [ESP + 0x28] */
    {   /* 006df550 INC EAX */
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
    {   /* 006df551 CMP EAX,EDI */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 006df553 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_cf) { c->eip = 0x6df557u; recomp_jump(c, 0x6df4c8u); return; }  /* 006df557 JB 0x6df4c8 */
    c->eip = 0x6df557u; recomp_jump(c, 0x6df55du); return;
}
__attribute__((noinline)) void fn_006df55d(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 006df55d MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 006df561 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x6df563u; recomp_jump(c, 0x6df571u); return; }  /* 006df563 JA 0x6df571 */
    c->eip = 0x6df563u; recomp_jump(c, 0x6df565u); return;
}
__attribute__((noinline)) void fn_006df565(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 006df565 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 006df569 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df56bu; recomp_jump(c, 0x6df7d4u); return; }  /* 006df56b JBE 0x6df7d4 */
    c->eip = 0x6df56bu; recomp_jump(c, 0x6df571u); return;
}
__attribute__((noinline)) void fn_006df571(X86 *RECOMP_CTX c) {
    {   /* 006df571 PUSH 0x24 */
        uint32_t v_ = 0x24u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df573 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df578u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x6df573u; recomp_jump(c, 0x6df578u); return;
}
__attribute__((noinline)) void fn_006df578(X86 *RECOMP_CTX c) {
    {   /* 006df578 ADD ESP,0x4 */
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
    {   /* 006df57b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df57du; recomp_jump(c, 0x6df597u); return; }  /* 006df57d JE 0x6df597 */
    c->eip = 0x6df57du; recomp_jump(c, 0x6df57fu); return;
}
__attribute__((noinline)) void fn_006df57f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 006df57f MOV ECX,dword ptr [ESP + 0x10] */
    c->r[2] = rd32(0xacee70u);  /* 006df583 MOV EDX,dword ptr [0xacee70] */
    {   /* 006df589 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df58a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df58b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006df58c MOV ECX,EAX */
    {   /* 006df58e CALL 0x7731f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df593u);
        recomp_call(c, 0x7731f0u);
    }
    c->eip = 0x6df58eu; recomp_jump(c, 0x6df593u); return;
}
__attribute__((noinline)) void fn_006df593(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006df593 MOV ESI,EAX */
    c->eip = 0x6df595u; recomp_jump(c, 0x6df599u); return;  /* 006df595 JMP 0x6df599 */
}
__attribute__((noinline)) void fn_006df597(X86 *RECOMP_CTX c) {
    {   /* 006df597 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6df597u; recomp_jump(c, 0x6df599u); return;
}
__attribute__((noinline)) void fn_006df599(X86 *RECOMP_CTX c) {
    {   /* 006df599 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df59b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 006df59d MOV dword ptr [ESP + 0x18],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df5a1u; recomp_jump(c, 0x6df7cau); return; }  /* 006df5a1 JBE 0x6df7ca */
    c->eip = 0x6df5a1u; recomp_jump(c, 0x6df5a7u); return;
}
__attribute__((noinline)) void fn_006df5a7(X86 *RECOMP_CTX c) {
    c->eip = 0x6df5a7u; recomp_jump(c, 0x6df5b0u); return;  /* 006df5a7 JMP 0x6df5b0 */
}
__attribute__((noinline)) void fn_006df5a9(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x28u));  /* 006df5a9 MOV EBX,dword ptr [ESP + 0x28] */
    c->r[1] = c->r[1];  /* 006df5ad LEA ECX,dword ptr [ECX] */
    c->eip = 0x6df5adu; recomp_jump(c, 0x6df5b0u); return;
}
__attribute__((noinline)) void fn_006df5b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x44u));  /* 006df5b0 MOV ECX,dword ptr [EBX + 0x44] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 006df5b3 MOV EAX,dword ptr [ECX + EAX*0x4] */
    {   /* 006df5b6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 006df5b8 MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x6df5bcu; recomp_jump(c, 0x6df7b5u); return; }  /* 006df5bc JE 0x6df7b5 */
    c->eip = 0x6df5bcu; recomp_jump(c, 0x6df5c2u); return;
}
__attribute__((noinline)) void fn_006df5c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x2cu));  /* 006df5c2 MOV EAX,dword ptr [EBX + 0x2c] */
    {   /* 006df5c5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df5c7u; recomp_jump(c, 0x6df5d1u); return; }  /* 006df5c7 JE 0x6df5d1 */
    c->eip = 0x6df5c7u; recomp_jump(c, 0x6df5c9u); return;
}
__attribute__((noinline)) void fn_006df5c9(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[0] + 0x18u)));  /* 006df5c9 MOVZX EDX,word ptr [EAX + 0x18] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 006df5cd MOV dword ptr [ESP + 0x14],EDX */
    c->eip = 0x6df5cdu; recomp_jump(c, 0x6df5d1u); return;
}
__attribute__((noinline)) void fn_006df5d1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006df5d1 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 006df5d5 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df5d7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df5d9u; recomp_jump(c, 0x6df644u); return; }  /* 006df5d9 JBE 0x6df644 */
    c->eip = 0x6df5d9u; recomp_jump(c, 0x6df5dbu); return;
}
__attribute__((noinline)) void fn_006df5db(X86 *RECOMP_CTX c) {
    c->eip = 0x6df5dbu; recomp_jump(c, 0x6df5e0u); return;  /* 006df5db JMP 0x6df5e0 */
}
__attribute__((noinline)) void fn_006df5e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 006df5e0 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[0] + 0x2cu));  /* 006df5e4 MOV ECX,dword ptr [EAX + 0x2c] */
    c->r[2] = rd32(c->r[1]);  /* 006df5e7 MOV EDX,dword ptr [ECX] */
    {   /* 006df5e9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df5ea CALL dword ptr [EDX + 0x3c] */
        uint32_t t_ = rd32((c->r[2] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6df5edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df5eau; recomp_jump(c, 0x6df5edu); return;
}
__attribute__((noinline)) void fn_006df5ed(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006df5ed MOV EDI,EAX */
    {   /* 006df5ef TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df5f1u; recomp_jump(c, 0x6df63bu); return; }  /* 006df5f1 JE 0x6df63b */
    c->eip = 0x6df5f1u; recomp_jump(c, 0x6df5f3u); return;
}
__attribute__((noinline)) void fn_006df5f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x14u));  /* 006df5f3 MOV EAX,dword ptr [EDI + 0x14] */
    {   /* 006df5f6 AND EAX,0xf0000000 */
        uint32_t r_ = (c->r[0] & 0xf0000000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df5fb CMP EAX,0x30000000 */
        uint32_t a_ = c->r[0], b_ = 0x30000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df600u; recomp_jump(c, 0x6df63bu); return; }  /* 006df600 JNE 0x6df63b */
    c->eip = 0x6df600u; recomp_jump(c, 0x6df602u); return;
}
__attribute__((noinline)) void fn_006df602(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 006df602 MOV EAX,dword ptr [EDI + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 006df605 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 006df609 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df60a CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df60fu);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x6df60au; recomp_jump(c, 0x6df60fu); return;
}
__attribute__((noinline)) void fn_006df60f(X86 *RECOMP_CTX c) {
    {   /* 006df60f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df611u; recomp_jump(c, 0x6df63bu); return; }  /* 006df611 JE 0x6df63b */
    c->eip = 0x6df611u; recomp_jump(c, 0x6df613u); return;
}
__attribute__((noinline)) void fn_006df613(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa42150u);  /* 006df613 MOV ECX,dword ptr [0xa42150] */
    c->r[2] = 0xffu;  /* 006df619 MOV EDX,0xff */
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 006df61e SHL EDX,CL */
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 006df620 MOV ECX,dword ptr [EDI + 0x1c] */
    c->r[7] = rd32((c->r[6] + 0x20u));  /* 006df623 MOV EDI,dword ptr [ESI + 0x20] */
    {   /* 006df626 OR EDX,ECX */
        uint32_t r_ = (c->r[2] | c->r[1]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 006df628 MOV ECX,dword ptr [ESI + 0x18] */
    wr32((c->r[7] + c->r[1] * 8u), (uint32_t)(c->r[2]));  /* 006df62b MOV dword ptr [EDI + ECX*0x8],EDX */
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 006df62e MOV EDX,dword ptr [ESI + 0x18] */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 006df631 MOV ECX,dword ptr [ESI + 0x20] */
    wr32((c->r[1] + c->r[2] * 8u + 0x4u), (uint32_t)(c->r[0]));  /* 006df634 MOV dword ptr [ECX + EDX*0x8 + 0x4],EAX */
    {   /* 006df638 INC dword ptr [ESI + 0x18] */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    c->eip = 0x6df638u; recomp_jump(c, 0x6df63bu); return;
}
__attribute__((noinline)) void fn_006df63b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006df63b MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 006df63f INC EBX */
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
    {   /* 006df640 CMP EBX,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6df642u; recomp_jump(c, 0x6df5e0u); return; }  /* 006df642 JB 0x6df5e0 */
    c->eip = 0x6df642u; recomp_jump(c, 0x6df644u); return;
}
__attribute__((noinline)) void fn_006df644(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 006df644 MOV EDX,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[2] + 0x30u));  /* 006df648 MOV EAX,dword ptr [EDX + 0x30] */
    {   /* 006df64b XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df64d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 006df64f MOV dword ptr [ESP + 0x14],EBP */
    if (c->eflags_zf) { c->eip = 0x6df653u; recomp_jump(c, 0x6df65fu); return; }  /* 006df653 JE 0x6df65f */
    c->eip = 0x6df653u; recomp_jump(c, 0x6df655u); return;
}
__attribute__((noinline)) void fn_006df655(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[0] + 0x18u)));  /* 006df655 MOVZX EAX,word ptr [EAX + 0x18] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006df659 MOV dword ptr [ESP + 0x14],EAX */
    c->r[5] = c->r[0];  /* 006df65d MOV EBP,EAX */
    c->eip = 0x6df65du; recomp_jump(c, 0x6df65fu); return;
}
__attribute__((noinline)) void fn_006df65f(X86 *RECOMP_CTX c) {
    {   /* 006df65f XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df661 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df663u; recomp_jump(c, 0x6df6c5u); return; }  /* 006df663 JBE 0x6df6c5 */
    c->eip = 0x6df663u; recomp_jump(c, 0x6df665u); return;
}
__attribute__((noinline)) void fn_006df665(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 006df665 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[1] + 0x30u));  /* 006df669 MOV ECX,dword ptr [ECX + 0x30] */
    c->r[2] = rd32(c->r[1]);  /* 006df66c MOV EDX,dword ptr [ECX] */
    {   /* 006df66e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df66f CALL dword ptr [EDX + 0x3c] */
        uint32_t t_ = rd32((c->r[2] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6df672u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df66fu; recomp_jump(c, 0x6df672u); return;
}
__attribute__((noinline)) void fn_006df672(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006df672 MOV EDI,EAX */
    {   /* 006df674 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df676u; recomp_jump(c, 0x6df6c0u); return; }  /* 006df676 JE 0x6df6c0 */
    c->eip = 0x6df676u; recomp_jump(c, 0x6df678u); return;
}
__attribute__((noinline)) void fn_006df678(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x14u));  /* 006df678 MOV EAX,dword ptr [EDI + 0x14] */
    {   /* 006df67b AND EAX,0xf0000000 */
        uint32_t r_ = (c->r[0] & 0xf0000000u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df680 CMP EAX,0x30000000 */
        uint32_t a_ = c->r[0], b_ = 0x30000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df685u; recomp_jump(c, 0x6df6c0u); return; }  /* 006df685 JNE 0x6df6c0 */
    c->eip = 0x6df685u; recomp_jump(c, 0x6df687u); return;
}
__attribute__((noinline)) void fn_006df687(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 006df687 MOV EAX,dword ptr [EDI + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 006df68a MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 006df68e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df68f CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df694u);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x6df68fu; recomp_jump(c, 0x6df694u); return;
}
__attribute__((noinline)) void fn_006df694(X86 *RECOMP_CTX c) {
    {   /* 006df694 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df696u; recomp_jump(c, 0x6df6c0u); return; }  /* 006df696 JE 0x6df6c0 */
    c->eip = 0x6df696u; recomp_jump(c, 0x6df698u); return;
}
__attribute__((noinline)) void fn_006df698(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa42150u);  /* 006df698 MOV ECX,dword ptr [0xa42150] */
    c->r[2] = 0xffu;  /* 006df69e MOV EDX,0xff */
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 006df6a3 SHL EDX,CL */
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 006df6a5 MOV ECX,dword ptr [EDI + 0x1c] */
    c->r[7] = rd32((c->r[6] + 0x1cu));  /* 006df6a8 MOV EDI,dword ptr [ESI + 0x1c] */
    {   /* 006df6ab OR EDX,ECX */
        uint32_t r_ = (c->r[2] | c->r[1]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 006df6ad MOV ECX,dword ptr [ESI + 0x14] */
    wr32((c->r[7] + c->r[1] * 8u), (uint32_t)(c->r[2]));  /* 006df6b0 MOV dword ptr [EDI + ECX*0x8],EDX */
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 006df6b3 MOV EDX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 006df6b6 MOV ECX,dword ptr [ESI + 0x1c] */
    wr32((c->r[1] + c->r[2] * 8u + 0x4u), (uint32_t)(c->r[0]));  /* 006df6b9 MOV dword ptr [ECX + EDX*0x8 + 0x4],EAX */
    {   /* 006df6bd INC dword ptr [ESI + 0x14] */
        uint32_t ad_ = (c->r[6] + 0x14u);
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
    c->eip = 0x6df6bdu; recomp_jump(c, 0x6df6c0u); return;
}
__attribute__((noinline)) void fn_006df6c0(X86 *RECOMP_CTX c) {
    {   /* 006df6c0 INC EBX */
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
    {   /* 006df6c1 CMP EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_cf) { c->eip = 0x6df6c3u; recomp_jump(c, 0x6df665u); return; }  /* 006df6c3 JB 0x6df665 */
    c->eip = 0x6df6c3u; recomp_jump(c, 0x6df6c5u); return;
}
__attribute__((noinline)) void fn_006df6c5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 006df6c5 MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[3] = rd32((c->r[2] + 0x34u));  /* 006df6c9 MOV EBX,dword ptr [EDX + 0x34] */
    {   /* 006df6cc TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df6ceu; recomp_jump(c, 0x6df73eu); return; }  /* 006df6ce JE 0x6df73e */
    c->eip = 0x6df6ceu; recomp_jump(c, 0x6df6d0u); return;
}
__attribute__((noinline)) void fn_006df6d0(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x18u)));  /* 006df6d0 MOVZX EAX,word ptr [EBX + 0x18] */
    {   /* 006df6d4 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df6d6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 006df6d8 MOV dword ptr [ESP + 0x14],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df6dcu; recomp_jump(c, 0x6df73eu); return; }  /* 006df6dc JBE 0x6df73e */
    c->eip = 0x6df6dcu; recomp_jump(c, 0x6df6deu); return;
}
__attribute__((noinline)) void fn_006df6de(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 006df6de MOV EDI,EDI */
    c->eip = 0x6df6deu; recomp_jump(c, 0x6df6e0u); return;
}
__attribute__((noinline)) void fn_006df6e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 006df6e0 MOV EAX,dword ptr [EBX] */
    {   /* 006df6e2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006df6e3 MOV ECX,EBX */
    {   /* 006df6e5 CALL dword ptr [EAX + 0x3c] */
        uint32_t t_ = rd32((c->r[0] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6df6e8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df6e5u; recomp_jump(c, 0x6df6e8u); return;
}
__attribute__((noinline)) void fn_006df6e8(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006df6e8 MOV EDI,EAX */
    {   /* 006df6ea TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df6ecu; recomp_jump(c, 0x6df735u); return; }  /* 006df6ec JE 0x6df735 */
    c->eip = 0x6df6ecu; recomp_jump(c, 0x6df6eeu); return;
}
__attribute__((noinline)) void fn_006df6ee(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x14u));  /* 006df6ee MOV ECX,dword ptr [EDI + 0x14] */
    {   /* 006df6f1 AND ECX,0xf0000000 */
        uint32_t r_ = (c->r[1] & 0xf0000000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df6f7 CMP ECX,0x30000000 */
        uint32_t a_ = c->r[1], b_ = 0x30000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df6fdu; recomp_jump(c, 0x6df735u); return; }  /* 006df6fd JNE 0x6df735 */
    c->eip = 0x6df6fdu; recomp_jump(c, 0x6df6ffu); return;
}
__attribute__((noinline)) void fn_006df6ff(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 006df6ff MOV EAX,dword ptr [EDI + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 006df702 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 006df706 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df707 CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df70cu);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x6df707u; recomp_jump(c, 0x6df70cu); return;
}
__attribute__((noinline)) void fn_006df70c(X86 *RECOMP_CTX c) {
    {   /* 006df70c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df70eu; recomp_jump(c, 0x6df735u); return; }  /* 006df70e JE 0x6df735 */
    c->eip = 0x6df70eu; recomp_jump(c, 0x6df710u); return;
}
__attribute__((noinline)) void fn_006df710(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa42150u);  /* 006df710 MOV ECX,dword ptr [0xa42150] */
    {   /* 006df716 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 006df718 SHL EDX,CL */
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 006df71a MOV ECX,dword ptr [EDI + 0x1c] */
    c->r[7] = rd32((c->r[6] + 0x20u));  /* 006df71d MOV EDI,dword ptr [ESI + 0x20] */
    {   /* 006df720 OR EDX,ECX */
        uint32_t r_ = (c->r[2] | c->r[1]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x18u));  /* 006df722 MOV ECX,dword ptr [ESI + 0x18] */
    wr32((c->r[7] + c->r[1] * 8u), (uint32_t)(c->r[2]));  /* 006df725 MOV dword ptr [EDI + ECX*0x8],EDX */
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 006df728 MOV EDX,dword ptr [ESI + 0x18] */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 006df72b MOV ECX,dword ptr [ESI + 0x20] */
    wr32((c->r[1] + c->r[2] * 8u + 0x4u), (uint32_t)(c->r[0]));  /* 006df72e MOV dword ptr [ECX + EDX*0x8 + 0x4],EAX */
    {   /* 006df732 INC dword ptr [ESI + 0x18] */
        uint32_t ad_ = (c->r[6] + 0x18u);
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
    c->eip = 0x6df732u; recomp_jump(c, 0x6df735u); return;
}
__attribute__((noinline)) void fn_006df735(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 006df735 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 006df739 INC EBP */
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
    {   /* 006df73a CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6df73cu; recomp_jump(c, 0x6df6e0u); return; }  /* 006df73c JB 0x6df6e0 */
    c->eip = 0x6df73cu; recomp_jump(c, 0x6df73eu); return;
}
__attribute__((noinline)) void fn_006df73e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 006df73e MOV EDX,dword ptr [ESP + 0x1c] */
    c->r[3] = rd32((c->r[2] + 0x48u));  /* 006df742 MOV EBX,dword ptr [EDX + 0x48] */
    {   /* 006df745 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df747u; recomp_jump(c, 0x6df7b5u); return; }  /* 006df747 JE 0x6df7b5 */
    c->eip = 0x6df747u; recomp_jump(c, 0x6df749u); return;
}
__attribute__((noinline)) void fn_006df749(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x18u)));  /* 006df749 MOVZX EAX,word ptr [EBX + 0x18] */
    {   /* 006df74d XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df74f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 006df751 MOV dword ptr [ESP + 0x1c],EAX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df755u; recomp_jump(c, 0x6df7b5u); return; }  /* 006df755 JBE 0x6df7b5 */
    c->eip = 0x6df755u; recomp_jump(c, 0x6df757u); return;
}
__attribute__((noinline)) void fn_006df757(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[3]);  /* 006df757 MOV EAX,dword ptr [EBX] */
    {   /* 006df759 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006df75a MOV ECX,EBX */
    {   /* 006df75c CALL dword ptr [EAX + 0x3c] */
        uint32_t t_ = rd32((c->r[0] + 0x3cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6df75fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df75cu; recomp_jump(c, 0x6df75fu); return;
}
__attribute__((noinline)) void fn_006df75f(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006df75f MOV EDI,EAX */
    {   /* 006df761 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df763u; recomp_jump(c, 0x6df7acu); return; }  /* 006df763 JE 0x6df7ac */
    c->eip = 0x6df763u; recomp_jump(c, 0x6df765u); return;
}
__attribute__((noinline)) void fn_006df765(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x14u));  /* 006df765 MOV ECX,dword ptr [EDI + 0x14] */
    {   /* 006df768 AND ECX,0xf0000000 */
        uint32_t r_ = (c->r[1] & 0xf0000000u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df76e CMP ECX,0x30000000 */
        uint32_t a_ = c->r[1], b_ = 0x30000000u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df774u; recomp_jump(c, 0x6df7acu); return; }  /* 006df774 JNE 0x6df7ac */
    c->eip = 0x6df774u; recomp_jump(c, 0x6df776u); return;
}
__attribute__((noinline)) void fn_006df776(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 006df776 MOV EAX,dword ptr [EDI + 0xc] */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 006df779 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 006df77d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df77e CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df783u);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x6df77eu; recomp_jump(c, 0x6df783u); return;
}
__attribute__((noinline)) void fn_006df783(X86 *RECOMP_CTX c) {
    {   /* 006df783 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df785u; recomp_jump(c, 0x6df7acu); return; }  /* 006df785 JE 0x6df7ac */
    c->eip = 0x6df785u; recomp_jump(c, 0x6df787u); return;
}
__attribute__((noinline)) void fn_006df787(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa42150u);  /* 006df787 MOV ECX,dword ptr [0xa42150] */
    {   /* 006df78d XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = shl32_f(c, c->r[2], (uint32_t)(uint8_t)c->r[1]);  /* 006df78f SHL EDX,CL */
    c->r[1] = rd32((c->r[7] + 0x1cu));  /* 006df791 MOV ECX,dword ptr [EDI + 0x1c] */
    c->r[7] = rd32((c->r[6] + 0x1cu));  /* 006df794 MOV EDI,dword ptr [ESI + 0x1c] */
    {   /* 006df797 OR EDX,ECX */
        uint32_t r_ = (c->r[2] | c->r[1]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[6] + 0x14u));  /* 006df799 MOV ECX,dword ptr [ESI + 0x14] */
    wr32((c->r[7] + c->r[1] * 8u), (uint32_t)(c->r[2]));  /* 006df79c MOV dword ptr [EDI + ECX*0x8],EDX */
    c->r[2] = rd32((c->r[6] + 0x14u));  /* 006df79f MOV EDX,dword ptr [ESI + 0x14] */
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 006df7a2 MOV ECX,dword ptr [ESI + 0x1c] */
    wr32((c->r[1] + c->r[2] * 8u + 0x4u), (uint32_t)(c->r[0]));  /* 006df7a5 MOV dword ptr [ECX + EDX*0x8 + 0x4],EAX */
    {   /* 006df7a9 INC dword ptr [ESI + 0x14] */
        uint32_t ad_ = (c->r[6] + 0x14u);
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
    c->eip = 0x6df7a9u; recomp_jump(c, 0x6df7acu); return;
}
__attribute__((noinline)) void fn_006df7ac(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 006df7ac MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 006df7b0 INC EBP */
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
    {   /* 006df7b1 CMP EBP,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6df7b3u; recomp_jump(c, 0x6df757u); return; }  /* 006df7b3 JB 0x6df757 */
    c->eip = 0x6df7b3u; recomp_jump(c, 0x6df7b5u); return;
}
__attribute__((noinline)) void fn_006df7b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 006df7b5 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 006df7b9 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 006df7bd INC EAX */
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
    {   /* 006df7be CMP EAX,ECX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 006df7c0 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_cf) { c->eip = 0x6df7c4u; recomp_jump(c, 0x6df5a9u); return; }  /* 006df7c4 JB 0x6df5a9 */
    c->eip = 0x6df7c4u; recomp_jump(c, 0x6df7cau); return;
}
__attribute__((noinline)) void fn_006df7ca(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 006df7ca MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 006df7ce PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df7cf CALL 0x6f1920 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df7d4u);
        recomp_call(c, 0x6f1920u);
    }
    c->eip = 0x6df7cfu; recomp_jump(c, 0x6df7d4u); return;
}
__attribute__((noinline)) void fn_006df7d4(X86 *RECOMP_CTX c) {
    {   /* 006df7d4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006df7d5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006df7d6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006df7d7 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006df7d8 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df7db RET */
}
__attribute__((noinline)) void fn_006df7e0(X86 *RECOMP_CTX c) {
    {   /* 006df7e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 006df7e1 MOV EBX,ECX */
    c->r[0] = rd32((c->r[3] + 0x38u));  /* 006df7e3 MOV EAX,dword ptr [EBX + 0x38] */
    {   /* 006df7e6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df7e7 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df7e9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df7ebu; recomp_jump(c, 0x6df832u); return; }  /* 006df7eb JBE 0x6df832 */
    c->eip = 0x6df7ebu; recomp_jump(c, 0x6df7edu); return;
}
__attribute__((noinline)) void fn_006df7ed(X86 *RECOMP_CTX c) {
    {   /* 006df7ed PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 006df7ee MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 006df7f2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x6df7f2u; recomp_jump(c, 0x6df7f3u); return;
}
__attribute__((noinline)) void fn_006df7f3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x44u));  /* 006df7f3 MOV EAX,dword ptr [EBX + 0x44] */
    c->r[6] = rd32((c->r[0] + c->r[7] * 4u));  /* 006df7f6 MOV ESI,dword ptr [EAX + EDI*0x4] */
    {   /* 006df7f9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df7fbu; recomp_jump(c, 0x6df828u); return; }  /* 006df7fb JE 0x6df828 */
    c->eip = 0x6df7fbu; recomp_jump(c, 0x6df7fdu); return;
}
__attribute__((noinline)) void fn_006df7fd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x60u));  /* 006df7fd MOV EDX,dword ptr [ESI + 0x60] */
    {   /* 006df800 INC EDX */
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
    c->r[1] = c->r[6];  /* 006df801 MOV ECX,ESI */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[2]));  /* 006df803 MOV dword ptr [ESI + 0x60],EDX */
    {   /* 006df806 CALL 0x6c4250 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df80bu);
        recomp_call(c, 0x6c4250u);
    }
    c->eip = 0x6df806u; recomp_jump(c, 0x6df80bu); return;
}
__attribute__((noinline)) void fn_006df80b(X86 *RECOMP_CTX c) {
    {   /* 006df80b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df80du; recomp_jump(c, 0x6df81cu); return; }  /* 006df80d JE 0x6df81c */
    c->eip = 0x6df80du; recomp_jump(c, 0x6df80fu); return;
}
__attribute__((noinline)) void fn_006df80f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006df80f MOV EDX,dword ptr [EAX] */
    {   /* 006df811 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df813 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 006df814 MOV ECX,EAX */
    {   /* 006df816 CALL dword ptr [EDX + 0x98] */
        uint32_t t_ = rd32((c->r[2] + 0x98u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df81cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df816u; recomp_jump(c, 0x6df81cu); return;
}
__attribute__((noinline)) void fn_006df81c(X86 *RECOMP_CTX c) {
    {   /* 006df81c DEC dword ptr [ESI + 0x60] */
        uint32_t ad_ = (c->r[6] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x6df81fu; recomp_jump(c, 0x6df828u); return; }  /* 006df81f JNE 0x6df828 */
    c->eip = 0x6df81fu; recomp_jump(c, 0x6df821u); return;
}
__attribute__((noinline)) void fn_006df821(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 006df821 MOV ECX,ESI */
    {   /* 006df823 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df828u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x6df823u; recomp_jump(c, 0x6df828u); return;
}
__attribute__((noinline)) void fn_006df828(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x38u));  /* 006df828 MOV EAX,dword ptr [EBX + 0x38] */
    {   /* 006df82b INC EDI */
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
    {   /* 006df82c CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6df82eu; recomp_jump(c, 0x6df7f3u); return; }  /* 006df82e JB 0x6df7f3 */
    c->eip = 0x6df82eu; recomp_jump(c, 0x6df830u); return;
}
__attribute__((noinline)) void fn_006df830(X86 *RECOMP_CTX c) {
    {   /* 006df830 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006df831 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x6df831u; recomp_jump(c, 0x6df832u); return;
}
__attribute__((noinline)) void fn_006df832(X86 *RECOMP_CTX c) {
    {   /* 006df832 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006df833 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006df834 RET 0x4 */
}
__attribute__((noinline)) void fn_006df840(X86 *RECOMP_CTX c) {
    {   /* 006df840 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df841 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df842 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006df843 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 006df845 MOV EAX,dword ptr [ESI + 0x38] */
    {   /* 006df848 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df849 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df84b XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df84d CMP EAX,EBP */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df84fu; recomp_jump(c, 0x6df876u); return; }  /* 006df84f JBE 0x6df876 */
    c->eip = 0x6df84fu; recomp_jump(c, 0x6df851u); return;
}
__attribute__((noinline)) void fn_006df851(X86 *RECOMP_CTX c) {
    {   /* 006df851 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 006df852 MOV dword ptr [ESP + 0x10],EBP */
    c->r[3] = (c->r[6] + 0x40u);  /* 006df856 LEA EBX,dword ptr [ESI + 0x40] */
    c->r[4] = c->r[4];  /* 006df859 LEA ESP,dword ptr [ESP] */
    c->eip = 0x6df859u; recomp_jump(c, 0x6df860u); return;
}
__attribute__((noinline)) void fn_006df860(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 006df860 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 006df864 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df865 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 006df866 MOV ECX,EBX */
    {   /* 006df868 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df86du);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x6df868u; recomp_jump(c, 0x6df86du); return;
}
__attribute__((noinline)) void fn_006df86d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x38u));  /* 006df86d MOV EAX,dword ptr [ESI + 0x38] */
    {   /* 006df870 INC EDI */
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
    {   /* 006df871 CMP EDI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6df873u; recomp_jump(c, 0x6df860u); return; }  /* 006df873 JB 0x6df860 */
    c->eip = 0x6df873u; recomp_jump(c, 0x6df875u); return;
}
__attribute__((noinline)) void fn_006df875(X86 *RECOMP_CTX c) {
    {   /* 006df875 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x6df875u; recomp_jump(c, 0x6df876u); return;
}
__attribute__((noinline)) void fn_006df876(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 006df876 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 006df879 CMP ECX,EBP */
        uint32_t a_ = c->r[1], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df87bu; recomp_jump(c, 0x6df88au); return; }  /* 006df87b JE 0x6df88a */
    c->eip = 0x6df87bu; recomp_jump(c, 0x6df87du); return;
}
__attribute__((noinline)) void fn_006df87d(X86 *RECOMP_CTX c) {
    {   /* 006df87d DEC dword ptr [ECX + 0x60] */
        uint32_t ad_ = (c->r[1] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x6df880u; recomp_jump(c, 0x6df887u); return; }  /* 006df880 JNE 0x6df887 */
    c->eip = 0x6df880u; recomp_jump(c, 0x6df882u); return;
}
__attribute__((noinline)) void fn_006df882(X86 *RECOMP_CTX c) {
    {   /* 006df882 CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df887u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x6df882u; recomp_jump(c, 0x6df887u); return;
}
__attribute__((noinline)) void fn_006df887(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[5]));  /* 006df887 MOV dword ptr [ESI + 0x3c],EBP */
    c->eip = 0x6df887u; recomp_jump(c, 0x6df88au); return;
}
__attribute__((noinline)) void fn_006df88a(X86 *RECOMP_CTX c) {
    {   /* 006df88a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[5]));  /* 006df88b MOV dword ptr [ESI + 0x34],EBP */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[5]));  /* 006df88e MOV dword ptr [ESI + 0x38],EBP */
    {   /* 006df891 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006df892 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006df893 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006df894 RET */
}
__attribute__((noinline)) void fn_006df8a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006df8a0 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006df8a4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df8a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df8a6 CALL 0x6df400 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df8abu);
        recomp_call(c, 0x6df400u);
    }
    c->eip = 0x6df8a6u; recomp_jump(c, 0x6df8abu); return;
}
__attribute__((noinline)) void fn_006df8ab(X86 *RECOMP_CTX c) {
    {   /* 006df8ab ADD ESP,0x8 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006df8ae MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006df8b0 RET 0x4 */
}
__attribute__((noinline)) void fn_006df8c0(X86 *RECOMP_CTX c) {
    {   /* 006df8c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df8c1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df8c2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 006df8c3 MOV EBP,ECX */
    {   /* 006df8c5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[5] + 0x8u));  /* 006df8c6 MOV ESI,dword ptr [EBP + 0x8] */
    {   /* 006df8c9 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df8cb CMP ESI,EBX */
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
    {   /* 006df8cd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[5], (uint32_t)(0xa374b8u));  /* 006df8ce MOV dword ptr [EBP],0xa374b8 */
    if (c->eflags_zf) { c->eip = 0x6df8d5u; recomp_jump(c, 0x6df93du); return; }  /* 006df8d5 JE 0x6df93d */
    c->eip = 0x6df8d5u; recomp_jump(c, 0x6df8d7u); return;
}
__attribute__((noinline)) void fn_006df8d7(X86 *RECOMP_CTX c) {
    c->r[7] = 0x9eb416u;  /* 006df8d7 MOV EDI,0x9eb416 */
    c->r[1] = 0x1u;  /* 006df8dc MOV ECX,0x1 */
    {   /* 006df8e1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    repe_cmpsb(c);  /* 006df8e3 CMPSB.REPE */
    if (c->eflags_zf) { c->eip = 0x6df8e5u; recomp_jump(c, 0x6df93du); return; }  /* 006df8e5 JE 0x6df93d */
    c->eip = 0x6df8e5u; recomp_jump(c, 0x6df8e7u); return;
}
__attribute__((noinline)) void fn_006df8e7(X86 *RECOMP_CTX c) {
    {   /* 006df8e7 CALL 0x6e0ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df8ecu);
        recomp_call(c, 0x6e0ea0u);
    }
    c->eip = 0x6df8e7u; recomp_jump(c, 0x6df8ecu); return;
}
__attribute__((noinline)) void fn_006df8ec(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 006df8ec MOV ESI,EAX */
    c->r[7] = rd32(c->r[6]);  /* 006df8ee MOV EDI,dword ptr [ESI] */
    c->r[1] = c->r[5];  /* 006df8f0 MOV ECX,EBP */
    {   /* 006df8f2 CALL 0x7ff050 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df8f7u);
        recomp_call(c, 0x7ff050u);
    }
    c->eip = 0x6df8f2u; recomp_jump(c, 0x6df8f7u); return;
}
__attribute__((noinline)) void fn_006df8f7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 006df8f7 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 006df8fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df8fb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006df8fc MOV ECX,ESI */
    {   /* 006df8fe CALL dword ptr [EDI + 0x8] */
        uint32_t t_ = rd32((c->r[7] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df901u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df8feu; recomp_jump(c, 0x6df901u); return;
}
__attribute__((noinline)) void fn_006df901(X86 *RECOMP_CTX c) {
    {   /* 006df901 CMP EBP,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x6df903u; recomp_jump(c, 0x6df918u); return; }  /* 006df903 JNE 0x6df918 */
    c->eip = 0x6df903u; recomp_jump(c, 0x6df905u); return;
}
__attribute__((noinline)) void fn_006df905(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[6]);  /* 006df905 MOV EDI,dword ptr [ESI] */
    c->r[1] = c->r[5];  /* 006df907 MOV ECX,EBP */
    {   /* 006df909 CALL 0x7ff050 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df90eu);
        recomp_call(c, 0x7ff050u);
    }
    c->eip = 0x6df909u; recomp_jump(c, 0x6df90eu); return;
}
__attribute__((noinline)) void fn_006df90e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 006df90e MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 006df911 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df912 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006df913 MOV ECX,ESI */
    {   /* 006df915 CALL dword ptr [EDI + 0x1c] */
        uint32_t t_ = rd32((c->r[7] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6df918u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df915u; recomp_jump(c, 0x6df918u); return;
}
__attribute__((noinline)) void fn_006df918(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[5] + 0x1du))) & 0xffu);  /* 006df918 MOV AL,byte ptr [EBP + 0x1d] */
    {   /* 006df91b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df91du; recomp_jump(c, 0x6df93du); return; }  /* 006df91d JE 0x6df93d */
    c->eip = 0x6df91du; recomp_jump(c, 0x6df91fu); return;
}
__attribute__((noinline)) void fn_006df91f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 006df91f MOV ECX,dword ptr [EBP + 0x8] */
    c->r[0] = rd32(c->r[6]);  /* 006df922 MOV EAX,dword ptr [ESI] */
    {   /* 006df924 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df926 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006df927 MOV ECX,ESI */
    {   /* 006df929 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6df92cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df929u; recomp_jump(c, 0x6df92cu); return;
}
__attribute__((noinline)) void fn_006df92c(X86 *RECOMP_CTX c) {
    {   /* 006df92c CMP EBP,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x6df92eu; recomp_jump(c, 0x6df93du); return; }  /* 006df92e JNE 0x6df93d */
    c->eip = 0x6df92eu; recomp_jump(c, 0x6df930u); return;
}
__attribute__((noinline)) void fn_006df930(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 006df930 MOV EAX,dword ptr [EBP + 0x8] */
    c->r[2] = rd32(c->r[6]);  /* 006df933 MOV EDX,dword ptr [ESI] */
    {   /* 006df935 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df937 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006df938 MOV ECX,ESI */
    {   /* 006df93a CALL dword ptr [EDX + 0x1c] */
        uint32_t t_ = rd32((c->r[2] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6df93du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df93au; recomp_jump(c, 0x6df93du); return;
}
__attribute__((noinline)) void fn_006df93d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x14u));  /* 006df93d MOV ECX,dword ptr [EBP + 0x14] */
    {   /* 006df940 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6df942u; recomp_jump(c, 0x6df94au); return; }  /* 006df942 JE 0x6df94a */
    c->eip = 0x6df942u; recomp_jump(c, 0x6df944u); return;
}
__attribute__((noinline)) void fn_006df944(X86 *RECOMP_CTX c) {
    {   /* 006df944 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df945 CALL 0x6d0040 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df94au);
        recomp_call(c, 0x6d0040u);
    }
    c->eip = 0x6df945u; recomp_jump(c, 0x6df94au); return;
}
__attribute__((noinline)) void fn_006df94a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x28u));  /* 006df94a MOV ECX,dword ptr [EBP + 0x28] */
    {   /* 006df94d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[5] + 0x1cu), (uint8_t)(0x0u));  /* 006df94e MOV byte ptr [EBP + 0x1c],0x0 */
    {   /* 006df952 CALL 0x6d7c60 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df957u);
        recomp_call(c, 0x6d7c60u);
    }
    c->eip = 0x6df952u; recomp_jump(c, 0x6df957u); return;
}
__attribute__((noinline)) void fn_006df957(X86 *RECOMP_CTX c) {
    {   /* 006df957 ADD ESP,0x4 */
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
    {   /* 006df95a XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006df95c CMP word ptr [EBP + 0x4a],BX */
        uint32_t ad_ = (c->r[5] + 0x4au);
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
    wr32((c->r[5] + 0x34u), (uint32_t)(c->r[3]));  /* 006df960 MOV dword ptr [EBP + 0x34],EBX */
    wr32((c->r[5] + 0x38u), (uint32_t)(c->r[3]));  /* 006df963 MOV dword ptr [EBP + 0x38],EBX */
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x6df966u; recomp_jump(c, 0x6df986u); return; }  /* 006df966 JBE 0x6df986 */
    c->eip = 0x6df966u; recomp_jump(c, 0x6df968u); return;
}
__attribute__((noinline)) void fn_006df968(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 006df968 MOV dword ptr [ESP + 0x10],EBX */
    c->r[7] = (c->r[5] + 0x40u);  /* 006df96c LEA EDI,dword ptr [EBP + 0x40] */
    ;  /* 006df96f NOP */
    c->eip = 0x6df96fu; recomp_jump(c, 0x6df970u); return;
}
__attribute__((noinline)) void fn_006df970(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x10u);  /* 006df970 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 006df974 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df975 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 006df976 MOV ECX,EDI */
    {   /* 006df978 CALL 0x6d1a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df97du);
        recomp_call(c, 0x6d1a00u);
    }
    c->eip = 0x6df978u; recomp_jump(c, 0x6df97du); return;
}
__attribute__((noinline)) void fn_006df97d(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[5] + 0x4au)));  /* 006df97d MOVZX EAX,word ptr [EBP + 0x4a] */
    {   /* 006df981 INC ESI */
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
    {   /* 006df982 CMP ESI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x6df984u; recomp_jump(c, 0x6df970u); return; }  /* 006df984 JB 0x6df970 */
    c->eip = 0x6df984u; recomp_jump(c, 0x6df986u); return;
}
__attribute__((noinline)) void fn_006df986(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[5] + 0x40u);  /* 006df986 LEA ESI,dword ptr [EBP + 0x40] */
    c->r[1] = c->r[6];  /* 006df989 MOV ECX,ESI */
    {   /* 006df98b CALL 0x6d1560 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df990u);
        recomp_call(c, 0x6d1560u);
    }
    c->eip = 0x6df98bu; recomp_jump(c, 0x6df990u); return;
}
__attribute__((noinline)) void fn_006df990(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa374b4u));  /* 006df990 MOV dword ptr [ESI],0xa374b4 */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 006df996 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 006df999 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6df99bu; recomp_jump(c, 0x6df9d2u); return; }  /* 006df99b JE 0x6df9d2 */
    c->eip = 0x6df99bu; recomp_jump(c, 0x6df99du); return;
}
__attribute__((noinline)) void fn_006df99d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xfffffffcu));  /* 006df99d MOV EAX,dword ptr [ESI + -0x4] */
    c->r[7] = (c->r[6] + 0xfffffffcu);  /* 006df9a0 LEA EDI,dword ptr [ESI + -0x4] */
    c->r[6] = (c->r[6] + c->r[0] * 4u);  /* 006df9a3 LEA ESI,dword ptr [ESI + EAX*0x4] */
    {   /* 006df9a6 DEC EAX */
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
    if (c->eflags_sf) { c->eip = 0x6df9a7u; recomp_jump(c, 0x6df9c9u); return; }  /* 006df9a7 JS 0x6df9c9 */
    c->eip = 0x6df9a7u; recomp_jump(c, 0x6df9a9u); return;
}
__attribute__((noinline)) void fn_006df9a9(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[0] + 0x1u);  /* 006df9a9 LEA EBX,dword ptr [EAX + 0x1] */
    c->r[4] = c->r[4];  /* 006df9ac LEA ESP,dword ptr [ESP] */
    c->eip = 0x6df9acu; recomp_jump(c, 0x6df9b0u); return;
}
__attribute__((noinline)) void fn_006df9b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xfffffffcu));  /* 006df9b0 MOV ECX,dword ptr [ESI + -0x4] */
    {   /* 006df9b3 SUB ESI,0x4 */
        uint32_t a_ = c->r[6], b_ = 0x4u;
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
    {   /* 006df9b6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6df9b8u; recomp_jump(c, 0x6df9c4u); return; }  /* 006df9b8 JE 0x6df9c4 */
    c->eip = 0x6df9b8u; recomp_jump(c, 0x6df9bau); return;
}
__attribute__((noinline)) void fn_006df9ba(X86 *RECOMP_CTX c) {
    {   /* 006df9ba DEC dword ptr [ECX + 0x60] */
        uint32_t ad_ = (c->r[1] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x6df9bdu; recomp_jump(c, 0x6df9c4u); return; }  /* 006df9bd JNE 0x6df9c4 */
    c->eip = 0x6df9bdu; recomp_jump(c, 0x6df9bfu); return;
}
__attribute__((noinline)) void fn_006df9bf(X86 *RECOMP_CTX c) {
    {   /* 006df9bf CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df9c4u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x6df9bfu; recomp_jump(c, 0x6df9c4u); return;
}
__attribute__((noinline)) void fn_006df9c4(X86 *RECOMP_CTX c) {
    {   /* 006df9c4 DEC EBX */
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
    if (!c->eflags_zf) { c->eip = 0x6df9c5u; recomp_jump(c, 0x6df9b0u); return; }  /* 006df9c5 JNE 0x6df9b0 */
    c->eip = 0x6df9c5u; recomp_jump(c, 0x6df9c7u); return;
}
__attribute__((noinline)) void fn_006df9c7(X86 *RECOMP_CTX c) {
    {   /* 006df9c7 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6df9c7u; recomp_jump(c, 0x6df9c9u); return;
}
__attribute__((noinline)) void fn_006df9c9(X86 *RECOMP_CTX c) {
    {   /* 006df9c9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df9ca CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df9cfu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6df9cau; recomp_jump(c, 0x6df9cfu); return;
}
__attribute__((noinline)) void fn_006df9cf(X86 *RECOMP_CTX c) {
    {   /* 006df9cf ADD ESP,0x4 */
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
    c->eip = 0x6df9cfu; recomp_jump(c, 0x6df9d2u); return;
}
__attribute__((noinline)) void fn_006df9d2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x3cu));  /* 006df9d2 MOV ECX,dword ptr [EBP + 0x3c] */
    {   /* 006df9d5 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6df9d7u; recomp_jump(c, 0x6df9e3u); return; }  /* 006df9d7 JE 0x6df9e3 */
    c->eip = 0x6df9d7u; recomp_jump(c, 0x6df9d9u); return;
}
__attribute__((noinline)) void fn_006df9d9(X86 *RECOMP_CTX c) {
    {   /* 006df9d9 DEC dword ptr [ECX + 0x60] */
        uint32_t ad_ = (c->r[1] + 0x60u);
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
    if (!c->eflags_zf) { c->eip = 0x6df9dcu; recomp_jump(c, 0x6df9e3u); return; }  /* 006df9dc JNE 0x6df9e3 */
    c->eip = 0x6df9dcu; recomp_jump(c, 0x6df9deu); return;
}
__attribute__((noinline)) void fn_006df9de(X86 *RECOMP_CTX c) {
    {   /* 006df9de CALL 0x6c4d80 */
        c->r[4] -= 4; wr32(c->r[4], 0x6df9e3u);
        recomp_call(c, 0x6c4d80u);
    }
    c->eip = 0x6df9deu; recomp_jump(c, 0x6df9e3u); return;
}
__attribute__((noinline)) void fn_006df9e3(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x30u));  /* 006df9e3 MOV ESI,dword ptr [EBP + 0x30] */
    {   /* 006df9e6 CMP ESI,EBX */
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
    c->r[7] = rd32(0x9eb07cu);  /* 006df9e8 MOV EDI,dword ptr [0x9eb07c] */
    if (c->eflags_zf) { c->eip = 0x6df9eeu; recomp_jump(c, 0x6dfa06u); return; }  /* 006df9ee JE 0x6dfa06 */
    c->eip = 0x6df9eeu; recomp_jump(c, 0x6df9f0u); return;
}
__attribute__((noinline)) void fn_006df9f0(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 006df9f0 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 006df9f3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006df9f4 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x6df9f6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6df9f4u; recomp_jump(c, 0x6df9f6u); return;
}
__attribute__((noinline)) void fn_006df9f6(X86 *RECOMP_CTX c) {
    {   /* 006df9f6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6df9f8u; recomp_jump(c, 0x6dfa06u); return; }  /* 006df9f8 JNE 0x6dfa06 */
    c->eip = 0x6df9f8u; recomp_jump(c, 0x6df9fau); return;
}
__attribute__((noinline)) void fn_006df9fa(X86 *RECOMP_CTX c) {
    {   /* 006df9fa CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6df9fcu; recomp_jump(c, 0x6dfa06u); return; }  /* 006df9fc JE 0x6dfa06 */
    c->eip = 0x6df9fcu; recomp_jump(c, 0x6df9feu); return;
}
__attribute__((noinline)) void fn_006df9fe(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006df9fe MOV EDX,dword ptr [ESI] */
    {   /* 006dfa00 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006dfa02 MOV ECX,ESI */
    {   /* 006dfa04 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfa06u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfa04u; recomp_jump(c, 0x6dfa06u); return;
}
__attribute__((noinline)) void fn_006dfa06(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x2cu));  /* 006dfa06 MOV ESI,dword ptr [EBP + 0x2c] */
    {   /* 006dfa09 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6dfa0bu; recomp_jump(c, 0x6dfa23u); return; }  /* 006dfa0b JE 0x6dfa23 */
    c->eip = 0x6dfa0bu; recomp_jump(c, 0x6dfa0du); return;
}
__attribute__((noinline)) void fn_006dfa0d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006dfa0d LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006dfa10 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfa11 CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x6dfa13u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfa11u; recomp_jump(c, 0x6dfa13u); return;
}
__attribute__((noinline)) void fn_006dfa13(X86 *RECOMP_CTX c) {
    {   /* 006dfa13 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6dfa15u; recomp_jump(c, 0x6dfa23u); return; }  /* 006dfa15 JNE 0x6dfa23 */
    c->eip = 0x6dfa15u; recomp_jump(c, 0x6dfa17u); return;
}
__attribute__((noinline)) void fn_006dfa17(X86 *RECOMP_CTX c) {
    {   /* 006dfa17 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6dfa19u; recomp_jump(c, 0x6dfa23u); return; }  /* 006dfa19 JE 0x6dfa23 */
    c->eip = 0x6dfa19u; recomp_jump(c, 0x6dfa1bu); return;
}
__attribute__((noinline)) void fn_006dfa1b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006dfa1b MOV EDX,dword ptr [ESI] */
    {   /* 006dfa1d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006dfa1f MOV ECX,ESI */
    {   /* 006dfa21 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfa23u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfa21u; recomp_jump(c, 0x6dfa23u); return;
}
__attribute__((noinline)) void fn_006dfa23(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x24u));  /* 006dfa23 MOV ESI,dword ptr [EBP + 0x24] */
    {   /* 006dfa26 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6dfa28u; recomp_jump(c, 0x6dfa40u); return; }  /* 006dfa28 JE 0x6dfa40 */
    c->eip = 0x6dfa28u; recomp_jump(c, 0x6dfa2au); return;
}
__attribute__((noinline)) void fn_006dfa2a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 006dfa2a LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 006dfa2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfa2e CALL EDI */
        uint32_t t_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], 0x6dfa30u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfa2eu; recomp_jump(c, 0x6dfa30u); return;
}
__attribute__((noinline)) void fn_006dfa30(X86 *RECOMP_CTX c) {
    {   /* 006dfa30 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6dfa32u; recomp_jump(c, 0x6dfa40u); return; }  /* 006dfa32 JNE 0x6dfa40 */
    c->eip = 0x6dfa32u; recomp_jump(c, 0x6dfa34u); return;
}
__attribute__((noinline)) void fn_006dfa34(X86 *RECOMP_CTX c) {
    {   /* 006dfa34 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x6dfa36u; recomp_jump(c, 0x6dfa40u); return; }  /* 006dfa36 JE 0x6dfa40 */
    c->eip = 0x6dfa36u; recomp_jump(c, 0x6dfa38u); return;
}
__attribute__((noinline)) void fn_006dfa38(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006dfa38 MOV EDX,dword ptr [ESI] */
    {   /* 006dfa3a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 006dfa3c MOV ECX,ESI */
    {   /* 006dfa3e CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfa40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfa3eu; recomp_jump(c, 0x6dfa40u); return;
}
__attribute__((noinline)) void fn_006dfa40(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 006dfa40 MOV ECX,EBP */
    {   /* 006dfa42 CALL 0x6dde20 */
        c->r[4] -= 4; wr32(c->r[4], 0x6dfa47u);
        recomp_call(c, 0x6dde20u);
    }
    c->eip = 0x6dfa42u; recomp_jump(c, 0x6dfa47u); return;
}
__attribute__((noinline)) void fn_006dfa47(X86 *RECOMP_CTX c) {
    {   /* 006dfa47 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006dfa48 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006dfa49 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006dfa4a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 006dfa4b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006dfa4c RET */
}
__attribute__((noinline)) void fn_006dfa50(X86 *RECOMP_CTX c) {
    {   /* 006dfa50 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006dfa51 MOV ESI,ECX */
    {   /* 006dfa53 PUSH 0xb493c8 */
        uint32_t v_ = 0xb493c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0x9fba10u));  /* 006dfa58 MOV dword ptr [ESI],0x9fba10 */
    wr32((c->r[6] + 0x4u), (uint32_t)(0x0u));  /* 006dfa5e MOV dword ptr [ESI + 0x4],0x0 */
    {   /* 006dfa65 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfa6bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfa65u; recomp_jump(c, 0x6dfa6bu); return;
}
__attribute__((noinline)) void fn_006dfa6b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006dfa6b MOV EAX,dword ptr [ESP + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa386b8u));  /* 006dfa6f MOV dword ptr [ESI],0xa386b8 */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[0]));  /* 006dfa75 MOV dword ptr [ESI + 0xc],EAX */
    c->r[0] = rd32((c->r[0] + 0x280u));  /* 006dfa78 MOV EAX,dword ptr [EAX + 0x280] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 006dfa7e MOV dword ptr [ESI + 0x8],EAX */
    c->r[1] = rd32(c->r[0]);  /* 006dfa81 MOV ECX,dword ptr [EAX] */
    {   /* 006dfa83 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfa84 CALL dword ptr [ECX + 0x4] */
        uint32_t t_ = rd32((c->r[1] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfa87u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfa84u; recomp_jump(c, 0x6dfa87u); return;
}
__attribute__((noinline)) void fn_006dfa87(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006dfa87 MOV EAX,ESI */
    {   /* 006dfa89 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dfa8a RET 0x4 */
}
__attribute__((noinline)) void fn_006dfa90(X86 *RECOMP_CTX c) {
    {   /* 006dfa90 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 28u; recomp_return(c); return;  /* 006dfa92 RET 0x18 */
}
__attribute__((noinline)) void fn_006dfaa0(X86 *RECOMP_CTX c) {
    {   /* 006dfaa0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006dfaa1 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 006dfaa3 MOV EAX,dword ptr [ESI + 0x8] */
    wr32(c->r[6], (uint32_t)(0xa386b8u));  /* 006dfaa6 MOV dword ptr [ESI],0xa386b8 */
    c->r[1] = rd32(c->r[0]);  /* 006dfaac MOV ECX,dword ptr [EAX] */
    {   /* 006dfaae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfaaf CALL dword ptr [ECX + 0x8] */
        uint32_t t_ = rd32((c->r[1] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfab2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfaafu; recomp_jump(c, 0x6dfab2u); return;
}
__attribute__((noinline)) void fn_006dfab2(X86 *RECOMP_CTX c) {
    {   /* 006dfab2 PUSH 0xb493c8 */
        uint32_t v_ = 0xb493c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(0x0u));  /* 006dfab7 MOV dword ptr [ESI + 0x8],0x0 */
    wr32(c->r[6], (uint32_t)(0x9fba10u));  /* 006dfabe MOV dword ptr [ESI],0x9fba10 */
    {   /* 006dfac4 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfacau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfac4u; recomp_jump(c, 0x6dfacau); return;
}
__attribute__((noinline)) void fn_006dfaca(X86 *RECOMP_CTX c) {
    {   /* 006dfaca TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfacfu; recomp_jump(c, 0x6dfadau); return; }  /* 006dfacf JE 0x6dfada */
    c->eip = 0x6dfacfu; recomp_jump(c, 0x6dfad1u); return;
}
__attribute__((noinline)) void fn_006dfad1(X86 *RECOMP_CTX c) {
    {   /* 006dfad1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfad2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6dfad7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x6dfad2u; recomp_jump(c, 0x6dfad7u); return;
}
__attribute__((noinline)) void fn_006dfad7(X86 *RECOMP_CTX c) {
    {   /* 006dfad7 ADD ESP,0x4 */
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
    c->eip = 0x6dfad7u; recomp_jump(c, 0x6dfadau); return;
}
__attribute__((noinline)) void fn_006dfada(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 006dfada MOV EAX,ESI */
    {   /* 006dfadc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dfadd RET 0x4 */
}
__attribute__((noinline)) void fn_006dfae0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006dfae0 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 006dfae4 MOV EDX,dword ptr [ESP + 0x10] */
    {   /* 006dfae8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 006dfae9 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 006dfaed TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dfaef PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 006dfaf0 MOV EBP,ECX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 006dfaf2 MOV ECX,dword ptr [ESP + 0x14] */
    wr8(c->r[0], (uint8_t)(0x0u));  /* 006dfaf6 MOV byte ptr [EAX],0x0 */
    wr8(c->r[1], (uint8_t)(0x0u));  /* 006dfaf9 MOV byte ptr [ECX],0x0 */
    wr8(c->r[2], (uint8_t)(0x0u));  /* 006dfafc MOV byte ptr [EDX],0x0 */
    if (!c->eflags_zf) { c->eip = 0x6dfaffu; recomp_jump(c, 0x6dfb08u); return; }  /* 006dfaff JNE 0x6dfb08 */
    c->eip = 0x6dfaffu; recomp_jump(c, 0x6dfb01u); return;
}
__attribute__((noinline)) void fn_006dfb01(X86 *RECOMP_CTX c) {
    {   /* 006dfb01 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006dfb02 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dfb04 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 006dfb05 RET 0x10 */
}
__attribute__((noinline)) void fn_006dfb08(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae8000u);  /* 006dfb08 MOV EAX,dword ptr [0xae8000] */
    {   /* 006dfb0d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfb0e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0x180u);  /* 006dfb0f LEA EDI,dword ptr [EAX + 0x180] */
    {   /* 006dfb15 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfb16 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfb1cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfb16u; recomp_jump(c, 0x6dfb1cu); return;
}
__attribute__((noinline)) void fn_006dfb1c(X86 *RECOMP_CTX c) {
    {   /* 006dfb1c CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfb22u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfb1cu; recomp_jump(c, 0x6dfb22u); return;
}
__attribute__((noinline)) void fn_006dfb22(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x7cu));  /* 006dfb22 MOV ECX,dword ptr [EDI + 0x7c] */
    {   /* 006dfb25 INC ECX */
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
    wr32((c->r[7] + 0x78u), (uint32_t)(c->r[0]));  /* 006dfb26 MOV dword ptr [EDI + 0x78],EAX */
    wr32((c->r[7] + 0x7cu), (uint32_t)(c->r[1]));  /* 006dfb29 MOV dword ptr [EDI + 0x7c],ECX */
    c->r[6] = rd32((c->r[3] + 0x10cu));  /* 006dfb2c MOV ESI,dword ptr [EBX + 0x10c] */
    {   /* 006dfb32 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6dfb34u; recomp_jump(c, 0x6dfb5eu); return; }  /* 006dfb34 JNE 0x6dfb5e */
    c->eip = 0x6dfb34u; recomp_jump(c, 0x6dfb36u); return;
}
__attribute__((noinline)) void fn_006dfb36(X86 *RECOMP_CTX c) {
    {   /* 006dfb36 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfb37 PUSH 0xae8034 */
        uint32_t v_ = 0xae8034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfb3c CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x6dfb41u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x6dfb3cu; recomp_jump(c, 0x6dfb41u); return;
}
__attribute__((noinline)) void fn_006dfb41(X86 *RECOMP_CTX c) {
    {   /* 006dfb41 ADD ESP,0x8 */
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
    {   /* 006dfb44 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfb46u; recomp_jump(c, 0x6dfbadu); return; }  /* 006dfb46 JE 0x6dfbad */
    c->eip = 0x6dfb46u; recomp_jump(c, 0x6dfb48u); return;
}
__attribute__((noinline)) void fn_006dfb48(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 006dfb48 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 006dfb4b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfb4c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfb4d CALL 0x6c5bf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6dfb52u);
        recomp_call(c, 0x6c5bf0u);
    }
    c->eip = 0x6dfb4du; recomp_jump(c, 0x6dfb52u); return;
}
__attribute__((noinline)) void fn_006dfb52(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006dfb52 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 006dfb56 ADD ESP,0x8 */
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
    c->r[6] = c->r[0];  /* 006dfb59 MOV ESI,EAX */
    wr8(c->r[2], (uint8_t)(0x1u));  /* 006dfb5b MOV byte ptr [EDX],0x1 */
    c->eip = 0x6dfb5bu; recomp_jump(c, 0x6dfb5eu); return;
}
__attribute__((noinline)) void fn_006dfb5e(X86 *RECOMP_CTX c) {
    {   /* 006dfb5e DEC dword ptr [EDI + 0x7c] */
        uint32_t ad_ = (c->r[7] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x6dfb61u; recomp_jump(c, 0x6dfb6au); return; }  /* 006dfb61 JNE 0x6dfb6a */
    c->eip = 0x6dfb61u; recomp_jump(c, 0x6dfb63u); return;
}
__attribute__((noinline)) void fn_006dfb63(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x78u), (uint32_t)(0x0u));  /* 006dfb63 MOV dword ptr [EDI + 0x78],0x0 */
    c->eip = 0x6dfb63u; recomp_jump(c, 0x6dfb6au); return;
}
__attribute__((noinline)) void fn_006dfb6a(X86 *RECOMP_CTX c) {
    {   /* 006dfb6a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfb6b CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfb71u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfb6bu; recomp_jump(c, 0x6dfb71u); return;
}
__attribute__((noinline)) void fn_006dfb71(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006dfb71 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006dfb73 MOV ECX,ESI */
    {   /* 006dfb75 CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfb78u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfb75u; recomp_jump(c, 0x6dfb78u); return;
}
__attribute__((noinline)) void fn_006dfb78(X86 *RECOMP_CTX c) {
    {   /* 006dfb78 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfb7au; recomp_jump(c, 0x6dfbc9u); return; }  /* 006dfb7a JE 0x6dfbc9 */
    c->eip = 0x6dfb7au; recomp_jump(c, 0x6dfb7cu); return;
}
__attribute__((noinline)) void fn_006dfb7c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0xffffffffu);  /* 006dfb7c LEA ECX,dword ptr [EAX + -0x1] */
    {   /* 006dfb7f AND ECX,EAX */
        uint32_t r_ = (c->r[1] & c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dfb81 NEG ECX */
        uint32_t b_ = c->r[1], a_ = 0u;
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
    {   /* 006dfb83 SBB CL,CL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dfb85 INC CL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)((uint8_t)c->r[1]));  /* 006dfb87 MOV byte ptr [ESP + 0x14],CL */
    if (c->eflags_zf) { c->eip = 0x6dfb8bu; recomp_jump(c, 0x6dfbc9u); return; }  /* 006dfb8b JE 0x6dfbc9 */
    c->eip = 0x6dfb8bu; recomp_jump(c, 0x6dfb8du); return;
}
__attribute__((noinline)) void fn_006dfb8d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006dfb8d MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006dfb8f MOV ECX,ESI */
    {   /* 006dfb91 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfb94u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfb91u; recomp_jump(c, 0x6dfb94u); return;
}
__attribute__((noinline)) void fn_006dfb94(X86 *RECOMP_CTX c) {
    {   /* 006dfb94 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfb96u; recomp_jump(c, 0x6dfbc9u); return; }  /* 006dfb96 JE 0x6dfbc9 */
    c->eip = 0x6dfb96u; recomp_jump(c, 0x6dfb98u); return;
}
__attribute__((noinline)) void fn_006dfb98(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[0] + 0xffffffffu);  /* 006dfb98 LEA ECX,dword ptr [EAX + -0x1] */
    {   /* 006dfb9b AND ECX,EAX */
        uint32_t r_ = (c->r[1] & c->r[0]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dfb9d NEG ECX */
        uint32_t b_ = c->r[1], a_ = 0u;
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
    {   /* 006dfb9f SBB CL,CL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dfba1 INC CL */
        uint32_t a_ = (uint8_t)c->r[1], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x14u), (uint8_t)((uint8_t)c->r[1]));  /* 006dfba3 MOV byte ptr [ESP + 0x14],CL */
    if (c->eflags_zf) { c->eip = 0x6dfba7u; recomp_jump(c, 0x6dfbc9u); return; }  /* 006dfba7 JE 0x6dfbc9 */
    c->eip = 0x6dfba7u; recomp_jump(c, 0x6dfba9u); return;
}
__attribute__((noinline)) void fn_006dfba9(X86 *RECOMP_CTX c) {
    {   /* 006dfba9 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x6dfbabu; recomp_jump(c, 0x6dfbcbu); return;  /* 006dfbab JMP 0x6dfbcb */
}
__attribute__((noinline)) void fn_006dfbad(X86 *RECOMP_CTX c) {
    {   /* 006dfbad DEC dword ptr [EDI + 0x7c] */
        uint32_t ad_ = (c->r[7] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x6dfbb0u; recomp_jump(c, 0x6dfbb9u); return; }  /* 006dfbb0 JNE 0x6dfbb9 */
    c->eip = 0x6dfbb0u; recomp_jump(c, 0x6dfbb2u); return;
}
__attribute__((noinline)) void fn_006dfbb2(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x78u), (uint32_t)(0x0u));  /* 006dfbb2 MOV dword ptr [EDI + 0x78],0x0 */
    c->eip = 0x6dfbb2u; recomp_jump(c, 0x6dfbb9u); return;
}
__attribute__((noinline)) void fn_006dfbb9(X86 *RECOMP_CTX c) {
    {   /* 006dfbb9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfbba CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfbc0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfbbau; recomp_jump(c, 0x6dfbc0u); return;
}
__attribute__((noinline)) void fn_006dfbc0(X86 *RECOMP_CTX c) {
    {   /* 006dfbc0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006dfbc1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006dfbc2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006dfbc3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dfbc5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 006dfbc6 RET 0x10 */
}
__attribute__((noinline)) void fn_006dfbc9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006dfbc9 MOV AL,0x1 */
    c->eip = 0x6dfbc9u; recomp_jump(c, 0x6dfbcbu); return;
}
__attribute__((noinline)) void fn_006dfbcb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 006dfbcb MOV EDX,dword ptr [ESP + 0x20] */
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[0]));  /* 006dfbcf MOV byte ptr [EDX],AL */
    c->r[0] = rd32(c->r[6]);  /* 006dfbd1 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006dfbd3 MOV ECX,ESI */
    {   /* 006dfbd5 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfbd8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfbd5u; recomp_jump(c, 0x6dfbd8u); return;
}
__attribute__((noinline)) void fn_006dfbd8(X86 *RECOMP_CTX c) {
    {   /* 006dfbd8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6dfbdau; recomp_jump(c, 0x6dfbe7u); return; }  /* 006dfbda JNE 0x6dfbe7 */
    c->eip = 0x6dfbdau; recomp_jump(c, 0x6dfbdcu); return;
}
__attribute__((noinline)) void fn_006dfbdc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006dfbdc MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006dfbde MOV ECX,ESI */
    {   /* 006dfbe0 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfbe3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfbe0u; recomp_jump(c, 0x6dfbe3u); return;
}
__attribute__((noinline)) void fn_006dfbe3(X86 *RECOMP_CTX c) {
    {   /* 006dfbe3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfbe5u; recomp_jump(c, 0x6dfbf5u); return; }  /* 006dfbe5 JE 0x6dfbf5 */
    c->eip = 0x6dfbe5u; recomp_jump(c, 0x6dfbe7u); return;
}
__attribute__((noinline)) void fn_006dfbe7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006dfbe7 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 006dfbe9 MOV ECX,EAX */
    {   /* 006dfbeb CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfbeeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfbebu; recomp_jump(c, 0x6dfbeeu); return;
}
__attribute__((noinline)) void fn_006dfbee(X86 *RECOMP_CTX c) {
    {   /* 006dfbee POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006dfbef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006dfbf0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006dfbf1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 006dfbf2 RET 0x10 */
}
__attribute__((noinline)) void fn_006dfbf5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006dfbf5 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006dfbf7 MOV ECX,ESI */
    {   /* 006dfbf9 CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfbfcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfbf9u; recomp_jump(c, 0x6dfbfcu); return;
}
__attribute__((noinline)) void fn_006dfbfc(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 006dfbfc MOV EDI,EAX */
    {   /* 006dfbfe TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfc00u; recomp_jump(c, 0x6dfc2eu); return; }  /* 006dfc00 JE 0x6dfc2e */
    c->eip = 0x6dfc00u; recomp_jump(c, 0x6dfc02u); return;
}
__attribute__((noinline)) void fn_006dfc02(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006dfc02 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006dfc04 MOV ECX,ESI */
    {   /* 006dfc06 CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfc09u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfc06u; recomp_jump(c, 0x6dfc09u); return;
}
__attribute__((noinline)) void fn_006dfc09(X86 *RECOMP_CTX c) {
    {   /* 006dfc09 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6dfc0bu; recomp_jump(c, 0x6dfc1du); return; }  /* 006dfc0b JNE 0x6dfc1d */
    c->eip = 0x6dfc0bu; recomp_jump(c, 0x6dfc0du); return;
}
__attribute__((noinline)) void fn_006dfc0d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006dfc0d MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 006dfc0f MOV ECX,EDI */
    {   /* 006dfc11 CALL dword ptr [EAX + 0x28] */
        uint32_t t_ = rd32((c->r[0] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfc14u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfc11u; recomp_jump(c, 0x6dfc14u); return;
}
__attribute__((noinline)) void fn_006dfc14(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 006dfc14 MOV ECX,dword ptr [ESP + 0x18] */
    wr8(c->r[1], (uint8_t)(0x1u));  /* 006dfc18 MOV byte ptr [ECX],0x1 */
    c->eip = 0x6dfc1bu; recomp_jump(c, 0x6dfc2eu); return;  /* 006dfc1b JMP 0x6dfc2e */
}
__attribute__((noinline)) void fn_006dfc1d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x190u))) & 0xffu);  /* 006dfc1d MOV AL,byte ptr [EBX + 0x190] */
    {   /* 006dfc23 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6dfc25u; recomp_jump(c, 0x6dfc2eu); return; }  /* 006dfc25 JNE 0x6dfc2e */
    c->eip = 0x6dfc25u; recomp_jump(c, 0x6dfc27u); return;
}
__attribute__((noinline)) void fn_006dfc27(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006dfc27 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 006dfc29 MOV ECX,EDI */
    {   /* 006dfc2b CALL dword ptr [EDX + 0x28] */
        uint32_t t_ = rd32((c->r[2] + 0x28u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfc2eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfc2bu; recomp_jump(c, 0x6dfc2eu); return;
}
__attribute__((noinline)) void fn_006dfc2e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 006dfc2e MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006dfc30 MOV ECX,ESI */
    {   /* 006dfc32 CALL dword ptr [EAX + 0x10] */
        uint32_t t_ = rd32((c->r[0] + 0x10u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfc35u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfc32u; recomp_jump(c, 0x6dfc35u); return;
}
__attribute__((noinline)) void fn_006dfc35(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 006dfc35 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 006dfc39 CMP EAX,0x1 */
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
    c->r[1] = (c->r[1] & 0xffffff00u) | ((((!c->eflags_cf && !c->eflags_zf)) ? 1u : 0u) & 0xffu);  /* 006dfc3c SETA CL */
    wr8(c->r[2], (uint8_t)((uint8_t)c->r[1]));  /* 006dfc3f MOV byte ptr [EDX],CL */
    c->r[0] = rd32(c->r[6]);  /* 006dfc41 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 006dfc43 MOV ECX,ESI */
    {   /* 006dfc45 CALL dword ptr [EAX + 0x14] */
        uint32_t t_ = rd32((c->r[0] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfc48u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfc45u; recomp_jump(c, 0x6dfc48u); return;
}
__attribute__((noinline)) void fn_006dfc48(X86 *RECOMP_CTX c) {
    {   /* 006dfc48 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006dfc49 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006dfc4a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006dfc4b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 006dfc4c RET 0x10 */
}
__attribute__((noinline)) void fn_006dfc50(X86 *RECOMP_CTX c) {
    {   /* 006dfc50 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 006dfc51 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 006dfc55 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dfc57 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 006dfc58 MOV EBP,ECX */
    if (!c->eflags_zf) { c->eip = 0x6dfc5au; recomp_jump(c, 0x6dfc63u); return; }  /* 006dfc5a JNE 0x6dfc63 */
    c->eip = 0x6dfc5au; recomp_jump(c, 0x6dfc5cu); return;
}
__attribute__((noinline)) void fn_006dfc5c(X86 *RECOMP_CTX c) {
    {   /* 006dfc5c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006dfc5d XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dfc5f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006dfc60 RET 0xc */
}
__attribute__((noinline)) void fn_006dfc63(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae8000u);  /* 006dfc63 MOV EAX,dword ptr [0xae8000] */
    {   /* 006dfc68 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfc69 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[0] + 0x180u);  /* 006dfc6a LEA ESI,dword ptr [EAX + 0x180] */
    {   /* 006dfc70 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfc71 CALL dword ptr [0x9eb06c] */
        uint32_t t_ = rd32(0x9eb06cu);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfc77u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfc71u; recomp_jump(c, 0x6dfc77u); return;
}
__attribute__((noinline)) void fn_006dfc77(X86 *RECOMP_CTX c) {
    {   /* 006dfc77 CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfc7du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfc77u; recomp_jump(c, 0x6dfc7du); return;
}
__attribute__((noinline)) void fn_006dfc7d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x7cu));  /* 006dfc7d MOV ECX,dword ptr [ESI + 0x7c] */
    {   /* 006dfc80 INC ECX */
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
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 006dfc81 MOV dword ptr [ESI + 0x78],EAX */
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[1]));  /* 006dfc84 MOV dword ptr [ESI + 0x7c],ECX */
    c->r[7] = rd32((c->r[3] + 0x10cu));  /* 006dfc87 MOV EDI,dword ptr [EBX + 0x10c] */
    {   /* 006dfc8d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6dfc8fu; recomp_jump(c, 0x6dfcb2u); return; }  /* 006dfc8f JNE 0x6dfcb2 */
    c->eip = 0x6dfc8fu; recomp_jump(c, 0x6dfc91u); return;
}
__attribute__((noinline)) void fn_006dfc91(X86 *RECOMP_CTX c) {
    {   /* 006dfc91 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfc92 PUSH 0xae8034 */
        uint32_t v_ = 0xae8034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfc97 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x6dfc9cu);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x6dfc97u; recomp_jump(c, 0x6dfc9cu); return;
}
__attribute__((noinline)) void fn_006dfc9c(X86 *RECOMP_CTX c) {
    {   /* 006dfc9c ADD ESP,0x8 */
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
    {   /* 006dfc9f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfca1u; recomp_jump(c, 0x6dfceeu); return; }  /* 006dfca1 JE 0x6dfcee */
    c->eip = 0x6dfca1u; recomp_jump(c, 0x6dfca3u); return;
}
__attribute__((noinline)) void fn_006dfca3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xcu));  /* 006dfca3 MOV ECX,dword ptr [EBP + 0xc] */
    {   /* 006dfca6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfca7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfca8 CALL 0x6c5bf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x6dfcadu);
        recomp_call(c, 0x6c5bf0u);
    }
    c->eip = 0x6dfca8u; recomp_jump(c, 0x6dfcadu); return;
}
__attribute__((noinline)) void fn_006dfcad(X86 *RECOMP_CTX c) {
    {   /* 006dfcad ADD ESP,0x8 */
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
    c->r[7] = c->r[0];  /* 006dfcb0 MOV EDI,EAX */
    c->eip = 0x6dfcb0u; recomp_jump(c, 0x6dfcb2u); return;
}
__attribute__((noinline)) void fn_006dfcb2(X86 *RECOMP_CTX c) {
    {   /* 006dfcb2 DEC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x6dfcb5u; recomp_jump(c, 0x6dfcbeu); return; }  /* 006dfcb5 JNE 0x6dfcbe */
    c->eip = 0x6dfcb5u; recomp_jump(c, 0x6dfcb7u); return;
}
__attribute__((noinline)) void fn_006dfcb7(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(0x0u));  /* 006dfcb7 MOV dword ptr [ESI + 0x78],0x0 */
    c->eip = 0x6dfcb7u; recomp_jump(c, 0x6dfcbeu); return;
}
__attribute__((noinline)) void fn_006dfcbe(X86 *RECOMP_CTX c) {
    {   /* 006dfcbe PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfcbf CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfcc5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfcbfu; recomp_jump(c, 0x6dfcc5u); return;
}
__attribute__((noinline)) void fn_006dfcc5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 006dfcc5 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 006dfcc7 MOV ECX,EDI */
    {   /* 006dfcc9 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfcccu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfcc9u; recomp_jump(c, 0x6dfcccu); return;
}
__attribute__((noinline)) void fn_006dfccc(X86 *RECOMP_CTX c) {
    {   /* 006dfccc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6dfcceu; recomp_jump(c, 0x6dfcdbu); return; }  /* 006dfcce JNE 0x6dfcdb */
    c->eip = 0x6dfcceu; recomp_jump(c, 0x6dfcd0u); return;
}
__attribute__((noinline)) void fn_006dfcd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 006dfcd0 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 006dfcd2 MOV ECX,EDI */
    {   /* 006dfcd4 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfcd7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfcd4u; recomp_jump(c, 0x6dfcd7u); return;
}
__attribute__((noinline)) void fn_006dfcd7(X86 *RECOMP_CTX c) {
    {   /* 006dfcd7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfcd9u; recomp_jump(c, 0x6dfd0au); return; }  /* 006dfcd9 JE 0x6dfd0a */
    c->eip = 0x6dfcd9u; recomp_jump(c, 0x6dfcdbu); return;
}
__attribute__((noinline)) void fn_006dfcdb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 006dfcdb MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 006dfcdd MOV ECX,EAX */
    {   /* 006dfcdf CALL dword ptr [EDX + 0x14] */
        uint32_t t_ = rd32((c->r[2] + 0x14u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfce2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfcdfu; recomp_jump(c, 0x6dfce2u); return;
}
__attribute__((noinline)) void fn_006dfce2(X86 *RECOMP_CTX c) {
    {   /* 006dfce2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006dfce3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006dfce4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dfce6 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 006dfce7 SETNE AL */
    {   /* 006dfcea POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006dfceb RET 0xc */
}
__attribute__((noinline)) void fn_006dfcee(X86 *RECOMP_CTX c) {
    {   /* 006dfcee DEC dword ptr [ESI + 0x7c] */
        uint32_t ad_ = (c->r[6] + 0x7cu);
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
    if (!c->eflags_zf) { c->eip = 0x6dfcf1u; recomp_jump(c, 0x6dfcfau); return; }  /* 006dfcf1 JNE 0x6dfcfa */
    c->eip = 0x6dfcf1u; recomp_jump(c, 0x6dfcf3u); return;
}
__attribute__((noinline)) void fn_006dfcf3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x78u), (uint32_t)(0x0u));  /* 006dfcf3 MOV dword ptr [ESI + 0x78],0x0 */
    c->eip = 0x6dfcf3u; recomp_jump(c, 0x6dfcfau); return;
}
__attribute__((noinline)) void fn_006dfcfa(X86 *RECOMP_CTX c) {
    {   /* 006dfcfa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfcfb CALL dword ptr [0x9eb074] */
        uint32_t t_ = rd32(0x9eb074u);
        c->r[4] -= 4; wr32(c->r[4], 0x6dfd01u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfcfbu; recomp_jump(c, 0x6dfd01u); return;
}
__attribute__((noinline)) void fn_006dfd01(X86 *RECOMP_CTX c) {
    {   /* 006dfd01 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006dfd02 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006dfd03 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 006dfd04 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dfd06 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006dfd07 RET 0xc */
}
__attribute__((noinline)) void fn_006dfd0a(X86 *RECOMP_CTX c) {
    {   /* 006dfd0a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006dfd0b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006dfd0c POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 006dfd0d MOV AL,0x1 */
    {   /* 006dfd0f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006dfd10 RET 0xc */
}
__attribute__((noinline)) void fn_006dfd20(X86 *RECOMP_CTX c) {
    {   /* 006dfd20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 006dfd21 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 006dfd25 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 006dfd26 MOV EDI,ECX */
    c->r[1] = rd32((c->r[6] + 0x10cu));  /* 006dfd28 MOV ECX,dword ptr [ESI + 0x10c] */
    {   /* 006dfd2e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfd30u; recomp_jump(c, 0x6dfd3fu); return; }  /* 006dfd30 JE 0x6dfd3f */
    c->eip = 0x6dfd30u; recomp_jump(c, 0x6dfd32u); return;
}
__attribute__((noinline)) void fn_006dfd32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 006dfd32 MOV EAX,dword ptr [ECX] */
    {   /* 006dfd34 CALL dword ptr [EAX + 0xc] */
        uint32_t t_ = rd32((c->r[0] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfd37u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfd34u; recomp_jump(c, 0x6dfd37u); return;
}
__attribute__((noinline)) void fn_006dfd37(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x10u));  /* 006dfd37 MOV EAX,dword ptr [EAX + 0x10] */
    {   /* 006dfd3a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006dfd3b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dfd3c RET 0x4 */
}
__attribute__((noinline)) void fn_006dfd3f(X86 *RECOMP_CTX c) {
    {   /* 006dfd3f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfd40 PUSH 0xae8034 */
        uint32_t v_ = 0xae8034u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfd45 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x6dfd4au);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x6dfd45u; recomp_jump(c, 0x6dfd4au); return;
}
__attribute__((noinline)) void fn_006dfd4a(X86 *RECOMP_CTX c) {
    {   /* 006dfd4a ADD ESP,0x8 */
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
    {   /* 006dfd4d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfd4fu; recomp_jump(c, 0x6dfd6bu); return; }  /* 006dfd4f JE 0x6dfd6b */
    c->eip = 0x6dfd4fu; recomp_jump(c, 0x6dfd51u); return;
}
__attribute__((noinline)) void fn_006dfd51(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0xcu));  /* 006dfd51 MOV ECX,dword ptr [EDI + 0xc] */
    c->r[2] = rd32(c->r[1]);  /* 006dfd54 MOV EDX,dword ptr [ECX] */
    {   /* 006dfd56 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfd57 CALL dword ptr [EDX + 0x104] */
        uint32_t t_ = rd32((c->r[2] + 0x104u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfd5du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfd57u; recomp_jump(c, 0x6dfd5du); return;
}
__attribute__((noinline)) void fn_006dfd5d(X86 *RECOMP_CTX c) {
    {   /* 006dfd5d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfd5fu; recomp_jump(c, 0x6dfd6bu); return; }  /* 006dfd5f JE 0x6dfd6b */
    c->eip = 0x6dfd5fu; recomp_jump(c, 0x6dfd61u); return;
}
__attribute__((noinline)) void fn_006dfd61(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x10cu));  /* 006dfd61 MOV ECX,dword ptr [ESI + 0x10c] */
    {   /* 006dfd67 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x6dfd69u; recomp_jump(c, 0x6dfd32u); return; }  /* 006dfd69 JNE 0x6dfd32 */
    c->eip = 0x6dfd69u; recomp_jump(c, 0x6dfd6bu); return;
}
__attribute__((noinline)) void fn_006dfd6b(X86 *RECOMP_CTX c) {
    {   /* 006dfd6b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = 0x16u;  /* 006dfd6c MOV EAX,0x16 */
    {   /* 006dfd71 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dfd72 RET 0x4 */
}
__attribute__((noinline)) void fn_006dfd80(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x4u)));  /* 006dfd80 MOVZX EDX,word ptr [ESP + 0x4] */
    c->r[2] = rd32((c->r[1] + c->r[2] * 4u + 0xcu));  /* 006dfd85 MOV EDX,dword ptr [ECX + EDX*0x4 + 0xc] */
    c->r[0] = rd32(c->r[1]);  /* 006dfd89 MOV EAX,dword ptr [ECX] */
    {   /* 006dfd8b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfd8d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfd8e PUSH 0x97 */
        uint32_t v_ = 0x97u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfd93 CALL dword ptr [EAX + 0x64] */
        uint32_t t_ = rd32((c->r[0] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfd96u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfd93u; recomp_jump(c, 0x6dfd96u); return;
}
__attribute__((noinline)) void fn_006dfd96(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dfd96 RET 0x4 */
}
__attribute__((noinline)) void fn_006dfda0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[1] + 0x88u)));  /* 006dfda0 FLD float ptr [ECX + 0x88] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006dfda6 RET */
}
__attribute__((noinline)) void fn_006dfdb0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 006dfdb0 FLD float ptr [ESP + 0x4] */
    {   /* 006dfdb4 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 006dfdba FNSTSW AX */
    {   /* 006dfdbc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x6dfdbfu; recomp_jump(c, 0x6dfdc9u); return; }  /* 006dfdbf JP 0x6dfdc9 */
    c->eip = 0x6dfdbfu; recomp_jump(c, 0x6dfdc1u); return;
}
__attribute__((noinline)) void fn_006dfdc1(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3727c5acu));  /* 006dfdc1 MOV dword ptr [ESP + 0x4],0x3727c5ac */
    c->eip = 0x6dfdc1u; recomp_jump(c, 0x6dfdc9u); return;
}
__attribute__((noinline)) void fn_006dfdc9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 006dfdc9 FLD float ptr [0x9eb4e0] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006dfdcf MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006dfdd3 FDIV float ptr [ESP + 0x4] */
        double v_ = (double)rdf32((c->r[4] + 0x4u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    wr32((c->r[1] + 0x88u), (uint32_t)(c->r[0]));  /* 006dfdd7 MOV dword ptr [ECX + 0x88],EAX */
    {   /* 006dfddd FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 006dfde3 FSTP float ptr [ECX + 0x84] */
        wrf32((c->r[1] + 0x84u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dfde9 RET 0x4 */
}
__attribute__((noinline)) void fn_006dfdf0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 006dfdf0 FLD float ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006dfdf4 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006dfdf8 FSUB float ptr [ESP + 0x4] */
        double v_ = (double)rdf32((c->r[4] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 006dfdfc MOV EDX,dword ptr [ESP + 0x8] */
    wr32((c->r[1] + 0x78u), (uint32_t)(c->r[0]));  /* 006dfe00 MOV dword ptr [ECX + 0x78],EAX */
    wr32((c->r[1] + 0x7cu), (uint32_t)(c->r[2]));  /* 006dfe03 MOV dword ptr [ECX + 0x7c],EDX */
    {   /* 006dfe06 FSTP float ptr [ECX + 0x80] */
        wrf32((c->r[1] + 0x80u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006dfe0c RET 0x8 */
}
__attribute__((noinline)) void fn_006dfe10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xf4u));  /* 006dfe10 MOV EAX,dword ptr [ECX + 0xf4] */
    {   /* 006dfe16 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 006dfe18 SETNE AL */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006dfe1b RET */
}
__attribute__((noinline)) void fn_006dfe20(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[4] + 0x4u))) & 0xffu);  /* 006dfe20 MOV DL,byte ptr [ESP + 0x4] */
    {   /* 006dfe24 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 006dfe26 TEST DL,DL */
        uint32_t r_ = ((uint8_t)c->r[2] & (uint8_t)c->r[2]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 006dfe28 SETNE AL */
    wr32((c->r[1] + 0xf4u), (uint32_t)(c->r[0]));  /* 006dfe2b MOV dword ptr [ECX + 0xf4],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dfe31 RET 0x4 */
}
__attribute__((noinline)) void fn_006dfe40(X86 *RECOMP_CTX c) {
    {   /* 006dfe40 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 006dfe41 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 006dfe45 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfe46 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 006dfe47 MOV EDI,dword ptr [ESP + 0x10] */
    c->r[6] = c->r[1];  /* 006dfe4b MOV ESI,ECX */
    {   /* 006dfe4d CMP dword ptr [ESI + EDI*0x8 + 0x120],EBX */
        uint32_t ad_ = (c->r[6] + c->r[7] * 8u + 0x120u);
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
    if (c->eflags_zf) { c->eip = 0x6dfe54u; recomp_jump(c, 0x6dfe67u); return; }  /* 006dfe54 JE 0x6dfe67 */
    c->eip = 0x6dfe54u; recomp_jump(c, 0x6dfe56u); return;
}
__attribute__((noinline)) void fn_006dfe56(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xff8u));  /* 006dfe56 MOV EAX,dword ptr [ESI + 0xff8] */
    c->r[1] = rd32(c->r[0]);  /* 006dfe5c MOV ECX,dword ptr [EAX] */
    {   /* 006dfe5e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfe5f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfe60 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfe61 CALL dword ptr [ECX + 0xe4] */
        uint32_t t_ = rd32((c->r[1] + 0xe4u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfe67u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfe61u; recomp_jump(c, 0x6dfe67u); return;
}
__attribute__((noinline)) void fn_006dfe67(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 006dfe67 MOV AL,byte ptr [ESP + 0x18] */
    {   /* 006dfe6b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfe6du; recomp_jump(c, 0x6dfe7du); return; }  /* 006dfe6d JE 0x6dfe7d */
    c->eip = 0x6dfe6du; recomp_jump(c, 0x6dfe6fu); return;
}
__attribute__((noinline)) void fn_006dfe6f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + c->r[7] * 8u + 0x120u));  /* 006dfe6f MOV EDX,dword ptr [ESI + EDI*0x8 + 0x120] */
    wr32((c->r[6] + c->r[7] * 8u + 0x124u), (uint32_t)(c->r[2]));  /* 006dfe76 MOV dword ptr [ESI + EDI*0x8 + 0x124],EDX */
    c->eip = 0x6dfe76u; recomp_jump(c, 0x6dfe7du); return;
}
__attribute__((noinline)) void fn_006dfe7d(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + c->r[7] * 8u + 0x120u), (uint32_t)(c->r[3]));  /* 006dfe7d MOV dword ptr [ESI + EDI*0x8 + 0x120],EBX */
    {   /* 006dfe84 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006dfe85 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 006dfe86 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 006dfe87 RET 0xc */
}
__attribute__((noinline)) void fn_006dfe90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006dfe90 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 8u + 0x120u));  /* 006dfe94 MOV EAX,dword ptr [ECX + EAX*0x8 + 0x120] */
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dfe9b RET 0x4 */
}
__attribute__((noinline)) void fn_006dfea0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006dfea0 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32(c->r[1]);  /* 006dfea4 MOV EDX,dword ptr [ECX] */
    {   /* 006dfea6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[1] + c->r[0] * 8u + 0x124u));  /* 006dfea7 MOV ESI,dword ptr [ECX + EAX*0x8 + 0x124] */
    {   /* 006dfeae PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfeb0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfeb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dfeb2 CALL dword ptr [EDX + 0x64] */
        uint32_t t_ = rd32((c->r[2] + 0x64u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dfeb5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dfeb2u; recomp_jump(c, 0x6dfeb5u); return;
}
__attribute__((noinline)) void fn_006dfeb5(X86 *RECOMP_CTX c) {
    {   /* 006dfeb5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dfeb6 RET 0x4 */
}
__attribute__((noinline)) void fn_006dfec0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x8u))) & 0xffu);  /* 006dfec0 MOV AL,byte ptr [ESP + 0x8] */
    {   /* 006dfec4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dfec6u; recomp_jump(c, 0x6dfed4u); return; }  /* 006dfec6 JE 0x6dfed4 */
    c->eip = 0x6dfec6u; recomp_jump(c, 0x6dfec8u); return;
}
__attribute__((noinline)) void fn_006dfec8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xfe8u));  /* 006dfec8 MOV EAX,dword ptr [ECX + 0xfe8] */
    wr32((c->r[1] + 0xfecu), (uint32_t)(c->r[0]));  /* 006dfece MOV dword ptr [ECX + 0xfec],EAX */
    c->eip = 0x6dfeceu; recomp_jump(c, 0x6dfed4u); return;
}
__attribute__((noinline)) void fn_006dfed4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006dfed4 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 006dfed8 CMP dword ptr [ECX + 0xfe8],EAX */
        uint32_t ad_ = (c->r[1] + 0xfe8u);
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
    if (c->eflags_zf) { c->eip = 0x6dfedeu; recomp_jump(c, 0x6dfefcu); return; }  /* 006dfede JE 0x6dfefc */
    c->eip = 0x6dfedeu; recomp_jump(c, 0x6dfee0u); return;
}
__attribute__((noinline)) void fn_006dfee0(X86 *RECOMP_CTX c) {
L_006dfee0: ;
    wr32((c->r[1] + 0xfe8u), (uint32_t)(c->r[0]));  /* 006dfee0 MOV dword ptr [ECX + 0xfe8],EAX */
L_006dfee6: ;
    c->r[1] = rd32((c->r[1] + 0xff8u));  /* 006dfee6 MOV ECX,dword ptr [ECX + 0xff8] */
L_006dfeec: ;
    c->r[2] = rd32(c->r[1]);  /* 006dfeec MOV EDX,dword ptr [ECX] */
L_006dfeee: ;
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 006dfeee MOV dword ptr [ESP + 0x8],EAX */
L_006dfef2: ;
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[1]));  /* 006dfef2 MOV dword ptr [ESP + 0x4],ECX */
L_006dfef6: ;
    {   /* 006dfef6 JMP dword ptr [EDX + 0x1ac] */
        uint32_t t_ = rd32((c->r[2] + 0x1acu));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_006dfefc(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006dfefc RET 0x8 */
}
__attribute__((noinline)) void fn_006dff00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xfe8u));  /* 006dff00 MOV EAX,dword ptr [ECX + 0xfe8] */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006dff06 RET */
}
__attribute__((noinline)) void fn_006dff10(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0xfecu));  /* 006dff10 MOV EDX,dword ptr [ECX + 0xfec] */
    c->r[0] = rd32(c->r[1]);  /* 006dff16 MOV EAX,dword ptr [ECX] */
    {   /* 006dff18 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dff1a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dff1b CALL dword ptr [EAX + 0x78] */
        uint32_t t_ = rd32((c->r[0] + 0x78u));
        c->r[4] -= 4; wr32(c->r[4], 0x6dff1eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dff1bu; recomp_jump(c, 0x6dff1eu); return;
}
__attribute__((noinline)) void fn_006dff1e(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 006dff1e RET */
}
__attribute__((noinline)) void fn_006dff20(X86 *RECOMP_CTX c) {
    {   /* 006dff20 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 006dff21 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0xfe8u));  /* 006dff23 MOV EAX,dword ptr [ESI + 0xfe8] */
    {   /* 006dff29 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 006dff2a MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 006dff2e CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x6dff30u; recomp_jump(c, 0x6dff4du); return; }  /* 006dff30 JNE 0x6dff4d */
    c->eip = 0x6dff30u; recomp_jump(c, 0x6dff32u); return;
}
__attribute__((noinline)) void fn_006dff32(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0xff8u));  /* 006dff32 MOV EAX,dword ptr [ESI + 0xff8] */
    {   /* 006dff38 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xfe8u), (uint32_t)(0x0u));  /* 006dff3a MOV dword ptr [ESI + 0xfe8],0x0 */
    c->r[1] = rd32(c->r[0]);  /* 006dff44 MOV ECX,dword ptr [EAX] */
    {   /* 006dff46 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dff47 CALL dword ptr [ECX + 0x1ac] */
        uint32_t t_ = rd32((c->r[1] + 0x1acu));
        c->r[4] -= 4; wr32(c->r[4], 0x6dff4du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dff47u; recomp_jump(c, 0x6dff4du); return;
}
__attribute__((noinline)) void fn_006dff4d(X86 *RECOMP_CTX c) {
    {   /* 006dff4d CMP dword ptr [ESI + 0xfec],EDI */
        uint32_t ad_ = (c->r[6] + 0xfecu);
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
    if (!c->eflags_zf) { c->eip = 0x6dff53u; recomp_jump(c, 0x6dff5fu); return; }  /* 006dff53 JNE 0x6dff5f */
    c->eip = 0x6dff53u; recomp_jump(c, 0x6dff55u); return;
}
__attribute__((noinline)) void fn_006dff55(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0xfecu), (uint32_t)(0x0u));  /* 006dff55 MOV dword ptr [ESI + 0xfec],0x0 */
    c->eip = 0x6dff55u; recomp_jump(c, 0x6dff5fu); return;
}
__attribute__((noinline)) void fn_006dff5f(X86 *RECOMP_CTX c) {
    {   /* 006dff5f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006dff60 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 006dff61 RET 0x4 */
}
__attribute__((noinline)) void fn_006dff70(X86 *RECOMP_CTX c) {
    {   /* 006dff70 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 006dff71 MOV EBX,dword ptr [ESP + 0xc] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[3] * 2u + 0xae7180u))) & 0xffffu);  /* 006dff75 MOV AX,word ptr [EBX*0x2 + 0xae7180] */
    {   /* 006dff7d CMP AX,0x8 */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6dff81u; recomp_jump(c, 0x6dffc3u); return; }  /* 006dff81 JAE 0x6dffc3 */
    c->eip = 0x6dff81u; recomp_jump(c, 0x6dff83u); return;
}
__attribute__((noinline)) void fn_006dff83(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 006dff83 MOV EDX,dword ptr [ESP + 0x8] */
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 006dff87 MOVZX EAX,AX */
    c->r[0] = (c->r[0] + c->r[2] * 8u);  /* 006dff8a LEA EAX,dword ptr [EAX + EDX*0x8] */
    {   /* 006dff8d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = (c->r[1] + c->r[0] * 8u + 0x920u);  /* 006dff8e LEA ESI,dword ptr [ECX + EAX*0x8 + 0x920] */
    c->r[0] = rd32(c->r[6]);  /* 006dff95 MOV EAX,dword ptr [ESI] */
    {   /* 006dff97 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 006dff98 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 006dff9c CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x6dff9eu; recomp_jump(c, 0x6dffb2u); return; }  /* 006dff9e JE 0x6dffb2 */
    c->eip = 0x6dff9eu; recomp_jump(c, 0x6dffa0u); return;
}
__attribute__((noinline)) void fn_006dffa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0xff8u));  /* 006dffa0 MOV EAX,dword ptr [ECX + 0xff8] */
    c->r[1] = rd32(c->r[0]);  /* 006dffa6 MOV ECX,dword ptr [EAX] */
    {   /* 006dffa8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dffa9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dffaa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dffab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 006dffac CALL dword ptr [ECX + 0x10c] */
        uint32_t t_ = rd32((c->r[1] + 0x10cu));
        c->r[4] -= 4; wr32(c->r[4], 0x6dffb2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x6dffacu; recomp_jump(c, 0x6dffb2u); return;
}
__attribute__((noinline)) void fn_006dffb2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 006dffb2 MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 006dffb6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x6dffb8u; recomp_jump(c, 0x6dffbfu); return; }  /* 006dffb8 JE 0x6dffbf */
    c->eip = 0x6dffb8u; recomp_jump(c, 0x6dffbau); return;
}
__attribute__((noinline)) void fn_006dffba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 006dffba MOV EDX,dword ptr [ESI] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 006dffbc MOV dword ptr [ESI + 0x4],EDX */
    c->eip = 0x6dffbcu; recomp_jump(c, 0x6dffbfu); return;
}
__attribute__((noinline)) void fn_006dffbf(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 006dffbf MOV dword ptr [ESI],EDI */
    {   /* 006dffc1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 006dffc2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x6dffc2u; recomp_jump(c, 0x6dffc3u); return;
}
__attribute__((noinline)) void fn_006dffc3(X86 *RECOMP_CTX c) {
    {   /* 006dffc3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 006dffc4 RET 0x10 */
}
__attribute__((noinline)) void fn_006dffd0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 006dffd0 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16((c->r[0] * 2u + 0xae7180u))) & 0xffffu);  /* 006dffd4 MOV AX,word ptr [EAX*0x2 + 0xae7180] */
    {   /* 006dffdc CMP AX,0x8 */
        uint32_t a_ = (uint16_t)c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_cf) { c->eip = 0x6dffe0u; recomp_jump(c, 0x6dfff6u); return; }  /* 006dffe0 JAE 0x6dfff6 */
    c->eip = 0x6dffe0u; recomp_jump(c, 0x6dffe2u); return;
}
__attribute__((noinline)) void fn_006dffe2(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint16_t)c->r[0]);  /* 006dffe2 MOVZX EDX,AX */
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 006dffe5 MOV EAX,dword ptr [ESP + 0x4] */
    c->r[2] = (c->r[2] + c->r[0] * 8u);  /* 006dffe9 LEA EDX,dword ptr [EDX + EAX*0x8] */
    c->r[0] = rd32((c->r[1] + c->r[2] * 8u + 0x920u));  /* 006dffec MOV EAX,dword ptr [ECX + EDX*0x8 + 0x920] */
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006dfff3 RET 0x8 */
}
__attribute__((noinline)) void fn_006dfff6(X86 *RECOMP_CTX c) {
    {   /* 006dfff6 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 006dfff8 RET 0x8 */
}
bool unit_006dd8b0(X86* c, uint32_t va) {
    switch (va) {
    case 0x6dd8b0: fn_006dd8b0(c); return true;
    case 0x6dd8bb: fn_006dd8bb(c); return true;
    case 0x6dd8c0: fn_006dd8c0(c); return true;
    case 0x6dd8ca: fn_006dd8ca(c); return true;
    case 0x6dd8d0: fn_006dd8d0(c); return true;
    case 0x6dd8db: fn_006dd8db(c); return true;
    case 0x6dd8e0: fn_006dd8e0(c); return true;
    case 0x6dd8ec: fn_006dd8ec(c); return true;
    case 0x6dd8f3: fn_006dd8f3(c); return true;
    case 0x6dd8f9: fn_006dd8f9(c); return true;
    case 0x6dd900: fn_006dd900(c); return true;
    case 0x6dd919: fn_006dd919(c); return true;
    case 0x6dd920: fn_006dd920(c); return true;
    case 0x6dd927: fn_006dd927(c); return true;
    case 0x6dd930: fn_006dd930(c); return true;
    case 0x6dd932: fn_006dd932(c); return true;
    case 0x6dd938: fn_006dd938(c); return true;
    case 0x6dd93d: fn_006dd93d(c); return true;
    case 0x6dd944: fn_006dd944(c); return true;
    case 0x6dd94b: fn_006dd94b(c); return true;
    case 0x6dd960: fn_006dd960(c); return true;
    case 0x6dd970: fn_006dd970(c); return true;
    case 0x6dd984: fn_006dd984(c); return true;
    case 0x6dd98e: fn_006dd98e(c); return true;
    case 0x6dd995: fn_006dd995(c); return true;
    case 0x6dd99a: fn_006dd99a(c); return true;
    case 0x6dd99f: fn_006dd99f(c); return true;
    case 0x6dd9a6: fn_006dd9a6(c); return true;
    case 0x6dd9ac: fn_006dd9ac(c); return true;
    case 0x6dd9b5: fn_006dd9b5(c); return true;
    case 0x6dd9d0: fn_006dd9d0(c); return true;
    case 0x6dd9d9: fn_006dd9d9(c); return true;
    case 0x6dd9e4: fn_006dd9e4(c); return true;
    case 0x6dd9eb: fn_006dd9eb(c); return true;
    case 0x6dda05: fn_006dda05(c); return true;
    case 0x6dda07: fn_006dda07(c); return true;
    case 0x6dda14: fn_006dda14(c); return true;
    case 0x6dda20: fn_006dda20(c); return true;
    case 0x6dda2c: fn_006dda2c(c); return true;
    case 0x6dda32: fn_006dda32(c); return true;
    case 0x6dda36: fn_006dda36(c); return true;
    case 0x6dda3f: fn_006dda3f(c); return true;
    case 0x6dda42: fn_006dda42(c); return true;
    case 0x6dda46: fn_006dda46(c); return true;
    case 0x6dda4e: fn_006dda4e(c); return true;
    case 0x6dda51: fn_006dda51(c); return true;
    case 0x6dda6a: fn_006dda6a(c); return true;
    case 0x6dda71: fn_006dda71(c); return true;
    case 0x6dda80: fn_006dda80(c); return true;
    case 0x6dda89: fn_006dda89(c); return true;
    case 0x6dda91: fn_006dda91(c); return true;
    case 0x6dda98: fn_006dda98(c); return true;
    case 0x6ddaa3: fn_006ddaa3(c); return true;
    case 0x6ddaaa: fn_006ddaaa(c); return true;
    case 0x6ddab1: fn_006ddab1(c); return true;
    case 0x6ddac0: fn_006ddac0(c); return true;
    case 0x6ddace: fn_006ddace(c); return true;
    case 0x6ddad4: fn_006ddad4(c); return true;
    case 0x6ddad6: fn_006ddad6(c); return true;
    case 0x6ddadd: fn_006ddadd(c); return true;
    case 0x6ddae8: fn_006ddae8(c); return true;
    case 0x6ddaee: fn_006ddaee(c); return true;
    case 0x6ddafb: fn_006ddafb(c); return true;
    case 0x6ddb10: fn_006ddb10(c); return true;
    case 0x6ddb18: fn_006ddb18(c); return true;
    case 0x6ddb1f: fn_006ddb1f(c); return true;
    case 0x6ddb2a: fn_006ddb2a(c); return true;
    case 0x6ddb2f: fn_006ddb2f(c); return true;
    case 0x6ddb3b: fn_006ddb3b(c); return true;
    case 0x6ddb42: fn_006ddb42(c); return true;
    case 0x6ddb48: fn_006ddb48(c); return true;
    case 0x6ddb4e: fn_006ddb4e(c); return true;
    case 0x6ddb54: fn_006ddb54(c); return true;
    case 0x6ddb60: fn_006ddb60(c); return true;
    case 0x6ddb68: fn_006ddb68(c); return true;
    case 0x6ddb6f: fn_006ddb6f(c); return true;
    case 0x6ddb75: fn_006ddb75(c); return true;
    case 0x6ddb78: fn_006ddb78(c); return true;
    case 0x6ddb80: fn_006ddb80(c); return true;
    case 0x6ddb8e: fn_006ddb8e(c); return true;
    case 0x6ddb91: fn_006ddb91(c); return true;
    case 0x6ddb94: fn_006ddb94(c); return true;
    case 0x6ddb99: fn_006ddb99(c); return true;
    case 0x6ddb9b: fn_006ddb9b(c); return true;
    case 0x6ddba0: fn_006ddba0(c); return true;
    case 0x6ddba2: fn_006ddba2(c); return true;
    case 0x6ddba7: fn_006ddba7(c); return true;
    case 0x6ddbad: fn_006ddbad(c); return true;
    case 0x6ddbba: fn_006ddbba(c); return true;
    case 0x6ddbc0: fn_006ddbc0(c); return true;
    case 0x6ddbc4: fn_006ddbc4(c); return true;
    case 0x6ddbcc: fn_006ddbcc(c); return true;
    case 0x6ddbce: fn_006ddbce(c); return true;
    case 0x6ddbd2: fn_006ddbd2(c); return true;
    case 0x6ddbda: fn_006ddbda(c); return true;
    case 0x6ddbde: fn_006ddbde(c); return true;
    case 0x6ddbe2: fn_006ddbe2(c); return true;
    case 0x6ddbe7: fn_006ddbe7(c); return true;
    case 0x6ddbef: fn_006ddbef(c); return true;
    case 0x6ddc06: fn_006ddc06(c); return true;
    case 0x6ddc07: fn_006ddc07(c); return true;
    case 0x6ddc09: fn_006ddc09(c); return true;
    case 0x6ddc10: fn_006ddc10(c); return true;
    case 0x6ddc2e: fn_006ddc2e(c); return true;
    case 0x6ddc40: fn_006ddc40(c); return true;
    case 0x6ddc52: fn_006ddc52(c); return true;
    case 0x6ddc58: fn_006ddc58(c); return true;
    case 0x6ddc64: fn_006ddc64(c); return true;
    case 0x6ddc6a: fn_006ddc6a(c); return true;
    case 0x6ddc70: fn_006ddc70(c); return true;
    case 0x6ddc7d: fn_006ddc7d(c); return true;
    case 0x6ddc82: fn_006ddc82(c); return true;
    case 0x6ddc86: fn_006ddc86(c); return true;
    case 0x6ddc8e: fn_006ddc8e(c); return true;
    case 0x6ddc99: fn_006ddc99(c); return true;
    case 0x6ddca0: fn_006ddca0(c); return true;
    case 0x6ddca7: fn_006ddca7(c); return true;
    case 0x6ddcae: fn_006ddcae(c); return true;
    case 0x6ddcb7: fn_006ddcb7(c); return true;
    case 0x6ddcc1: fn_006ddcc1(c); return true;
    case 0x6ddcc4: fn_006ddcc4(c); return true;
    case 0x6ddcc7: fn_006ddcc7(c); return true;
    case 0x6ddcdb: fn_006ddcdb(c); return true;
    case 0x6ddcf0: fn_006ddcf0(c); return true;
    case 0x6ddcf6: fn_006ddcf6(c); return true;
    case 0x6ddcfc: fn_006ddcfc(c); return true;
    case 0x6ddd01: fn_006ddd01(c); return true;
    case 0x6ddd0a: fn_006ddd0a(c); return true;
    case 0x6ddd11: fn_006ddd11(c); return true;
    case 0x6ddd18: fn_006ddd18(c); return true;
    case 0x6ddd27: fn_006ddd27(c); return true;
    case 0x6ddd2e: fn_006ddd2e(c); return true;
    case 0x6ddd35: fn_006ddd35(c); return true;
    case 0x6ddd3c: fn_006ddd3c(c); return true;
    case 0x6ddd50: fn_006ddd50(c); return true;
    case 0x6ddd58: fn_006ddd58(c); return true;
    case 0x6ddd80: fn_006ddd80(c); return true;
    case 0x6ddd90: fn_006ddd90(c); return true;
    case 0x6ddda0: fn_006ddda0(c); return true;
    case 0x6dddb0: fn_006dddb0(c); return true;
    case 0x6dddc0: fn_006dddc0(c); return true;
    case 0x6dddce: fn_006dddce(c); return true;
    case 0x6ddddc: fn_006ddddc(c); return true;
    case 0x6ddde2: fn_006ddde2(c); return true;
    case 0x6ddde9: fn_006ddde9(c); return true;
    case 0x6dddef: fn_006dddef(c); return true;
    case 0x6dde00: fn_006dde00(c); return true;
    case 0x6dde0e: fn_006dde0e(c); return true;
    case 0x6dde14: fn_006dde14(c); return true;
    case 0x6dde20: fn_006dde20(c); return true;
    case 0x6dde3e: fn_006dde3e(c); return true;
    case 0x6dde44: fn_006dde44(c); return true;
    case 0x6dde60: fn_006dde60(c); return true;
    case 0x6dde6d: fn_006dde6d(c); return true;
    case 0x6dded0: fn_006dded0(c); return true;
    case 0x6ddedf: fn_006ddedf(c); return true;
    case 0x6ddee9: fn_006ddee9(c); return true;
    case 0x6ddef1: fn_006ddef1(c); return true;
    case 0x6ddf2b: fn_006ddf2b(c); return true;
    case 0x6ddf3d: fn_006ddf3d(c); return true;
    case 0x6ddf43: fn_006ddf43(c); return true;
    case 0x6ddf6c: fn_006ddf6c(c); return true;
    case 0x6ddf70: fn_006ddf70(c); return true;
    case 0x6ddf76: fn_006ddf76(c); return true;
    case 0x6ddf81: fn_006ddf81(c); return true;
    case 0x6ddf96: fn_006ddf96(c); return true;
    case 0x6ddfb0: fn_006ddfb0(c); return true;
    case 0x6ddfbd: fn_006ddfbd(c); return true;
    case 0x6ddfcc: fn_006ddfcc(c); return true;
    case 0x6ddfd9: fn_006ddfd9(c); return true;
    case 0x6ddfe4: fn_006ddfe4(c); return true;
    case 0x6ddfe6: fn_006ddfe6(c); return true;
    case 0x6ddff1: fn_006ddff1(c); return true;
    case 0x6ddff9: fn_006ddff9(c); return true;
    case 0x6de001: fn_006de001(c); return true;
    case 0x6de00a: fn_006de00a(c); return true;
    case 0x6de020: fn_006de020(c); return true;
    case 0x6de027: fn_006de027(c); return true;
    case 0x6de046: fn_006de046(c); return true;
    case 0x6de04c: fn_006de04c(c); return true;
    case 0x6de053: fn_006de053(c); return true;
    case 0x6de057: fn_006de057(c); return true;
    case 0x6de059: fn_006de059(c); return true;
    case 0x6de062: fn_006de062(c); return true;
    case 0x6de069: fn_006de069(c); return true;
    case 0x6de072: fn_006de072(c); return true;
    case 0x6de0ac: fn_006de0ac(c); return true;
    case 0x6de0b6: fn_006de0b6(c); return true;
    case 0x6de0cc: fn_006de0cc(c); return true;
    case 0x6de0db: fn_006de0db(c); return true;
    case 0x6de0e6: fn_006de0e6(c); return true;
    case 0x6de0f0: fn_006de0f0(c); return true;
    case 0x6de112: fn_006de112(c); return true;
    case 0x6de11b: fn_006de11b(c); return true;
    case 0x6de130: fn_006de130(c); return true;
    case 0x6de137: fn_006de137(c); return true;
    case 0x6de13e: fn_006de13e(c); return true;
    case 0x6de144: fn_006de144(c); return true;
    case 0x6de147: fn_006de147(c); return true;
    case 0x6de170: fn_006de170(c); return true;
    case 0x6de17f: fn_006de17f(c); return true;
    case 0x6de189: fn_006de189(c); return true;
    case 0x6de192: fn_006de192(c); return true;
    case 0x6de19c: fn_006de19c(c); return true;
    case 0x6de1d3: fn_006de1d3(c); return true;
    case 0x6de212: fn_006de212(c); return true;
    case 0x6de21f: fn_006de21f(c); return true;
    case 0x6de223: fn_006de223(c); return true;
    case 0x6de236: fn_006de236(c); return true;
    case 0x6de240: fn_006de240(c); return true;
    case 0x6de244: fn_006de244(c); return true;
    case 0x6de24a: fn_006de24a(c); return true;
    case 0x6de255: fn_006de255(c); return true;
    case 0x6de26b: fn_006de26b(c); return true;
    case 0x6de296: fn_006de296(c); return true;
    case 0x6de29a: fn_006de29a(c); return true;
    case 0x6de2a0: fn_006de2a0(c); return true;
    case 0x6de2ab: fn_006de2ab(c); return true;
    case 0x6de2c1: fn_006de2c1(c); return true;
    case 0x6de2e0: fn_006de2e0(c); return true;
    case 0x6de2f1: fn_006de2f1(c); return true;
    case 0x6de2fe: fn_006de2fe(c); return true;
    case 0x6de307: fn_006de307(c); return true;
    case 0x6de31a: fn_006de31a(c); return true;
    case 0x6de31c: fn_006de31c(c); return true;
    case 0x6de333: fn_006de333(c); return true;
    case 0x6de337: fn_006de337(c); return true;
    case 0x6de33b: fn_006de33b(c); return true;
    case 0x6de343: fn_006de343(c); return true;
    case 0x6de34a: fn_006de34a(c); return true;
    case 0x6de3a0: fn_006de3a0(c); return true;
    case 0x6de3ae: fn_006de3ae(c); return true;
    case 0x6de3b4: fn_006de3b4(c); return true;
    case 0x6de3d1: fn_006de3d1(c); return true;
    case 0x6de3d7: fn_006de3d7(c); return true;
    case 0x6de3e0: fn_006de3e0(c); return true;
    case 0x6de3f3: fn_006de3f3(c); return true;
    case 0x6de3f9: fn_006de3f9(c); return true;
    case 0x6de413: fn_006de413(c); return true;
    case 0x6de419: fn_006de419(c); return true;
    case 0x6de424: fn_006de424(c); return true;
    case 0x6de430: fn_006de430(c); return true;
    case 0x6de43e: fn_006de43e(c); return true;
    case 0x6de444: fn_006de444(c); return true;
    case 0x6de45f: fn_006de45f(c); return true;
    case 0x6de46a: fn_006de46a(c); return true;
    case 0x6de472: fn_006de472(c); return true;
    case 0x6de47e: fn_006de47e(c); return true;
    case 0x6de488: fn_006de488(c); return true;
    case 0x6de494: fn_006de494(c); return true;
    case 0x6de49e: fn_006de49e(c); return true;
    case 0x6de4aa: fn_006de4aa(c); return true;
    case 0x6de4b8: fn_006de4b8(c); return true;
    case 0x6de4c2: fn_006de4c2(c); return true;
    case 0x6de4cd: fn_006de4cd(c); return true;
    case 0x6de4d0: fn_006de4d0(c); return true;
    case 0x6de4e0: fn_006de4e0(c); return true;
    case 0x6de4f3: fn_006de4f3(c); return true;
    case 0x6de4f9: fn_006de4f9(c); return true;
    case 0x6de500: fn_006de500(c); return true;
    case 0x6de550: fn_006de550(c); return true;
    case 0x6de55b: fn_006de55b(c); return true;
    case 0x6de561: fn_006de561(c); return true;
    case 0x6de569: fn_006de569(c); return true;
    case 0x6de580: fn_006de580(c); return true;
    case 0x6de58f: fn_006de58f(c); return true;
    case 0x6de59d: fn_006de59d(c); return true;
    case 0x6de5ad: fn_006de5ad(c); return true;
    case 0x6de5bc: fn_006de5bc(c); return true;
    case 0x6de5c7: fn_006de5c7(c); return true;
    case 0x6de5d0: fn_006de5d0(c); return true;
    case 0x6de5d4: fn_006de5d4(c); return true;
    case 0x6de5de: fn_006de5de(c); return true;
    case 0x6de5ed: fn_006de5ed(c); return true;
    case 0x6de600: fn_006de600(c); return true;
    case 0x6de607: fn_006de607(c); return true;
    case 0x6de60c: fn_006de60c(c); return true;
    case 0x6de620: fn_006de620(c); return true;
    case 0x6de625: fn_006de625(c); return true;
    case 0x6deee0: fn_006deee0(c); return true;
    case 0x6def20: fn_006def20(c); return true;
    case 0x6def35: fn_006def35(c); return true;
    case 0x6def39: fn_006def39(c); return true;
    case 0x6def3e: fn_006def3e(c); return true;
    case 0x6def43: fn_006def43(c); return true;
    case 0x6def4c: fn_006def4c(c); return true;
    case 0x6def4f: fn_006def4f(c); return true;
    case 0x6def60: fn_006def60(c); return true;
    case 0x6def6a: fn_006def6a(c); return true;
    case 0x6def73: fn_006def73(c); return true;
    case 0x6def83: fn_006def83(c); return true;
    case 0x6def87: fn_006def87(c); return true;
    case 0x6def95: fn_006def95(c); return true;
    case 0x6def99: fn_006def99(c); return true;
    case 0x6def9e: fn_006def9e(c); return true;
    case 0x6defa3: fn_006defa3(c); return true;
    case 0x6defac: fn_006defac(c); return true;
    case 0x6defaf: fn_006defaf(c); return true;
    case 0x6defc0: fn_006defc0(c); return true;
    case 0x6defca: fn_006defca(c); return true;
    case 0x6defd3: fn_006defd3(c); return true;
    case 0x6defdf: fn_006defdf(c); return true;
    case 0x6defe8: fn_006defe8(c); return true;
    case 0x6defef: fn_006defef(c); return true;
    case 0x6deffc: fn_006deffc(c); return true;
    case 0x6df00e: fn_006df00e(c); return true;
    case 0x6df016: fn_006df016(c); return true;
    case 0x6df01b: fn_006df01b(c); return true;
    case 0x6df030: fn_006df030(c); return true;
    case 0x6df05d: fn_006df05d(c); return true;
    case 0x6df060: fn_006df060(c); return true;
    case 0x6df070: fn_006df070(c); return true;
    case 0x6df07d: fn_006df07d(c); return true;
    case 0x6df081: fn_006df081(c); return true;
    case 0x6df087: fn_006df087(c); return true;
    case 0x6df0b7: fn_006df0b7(c); return true;
    case 0x6df0c2: fn_006df0c2(c); return true;
    case 0x6df0d0: fn_006df0d0(c); return true;
    case 0x6df0fc: fn_006df0fc(c); return true;
    case 0x6df103: fn_006df103(c); return true;
    case 0x6df111: fn_006df111(c); return true;
    case 0x6df13d: fn_006df13d(c); return true;
    case 0x6df144: fn_006df144(c); return true;
    case 0x6df14b: fn_006df14b(c); return true;
    case 0x6df157: fn_006df157(c); return true;
    case 0x6df161: fn_006df161(c); return true;
    case 0x6df170: fn_006df170(c); return true;
    case 0x6df17d: fn_006df17d(c); return true;
    case 0x6df188: fn_006df188(c); return true;
    case 0x6df19e: fn_006df19e(c); return true;
    case 0x6df1a2: fn_006df1a2(c); return true;
    case 0x6df1b4: fn_006df1b4(c); return true;
    case 0x6df1c7: fn_006df1c7(c); return true;
    case 0x6df1c9: fn_006df1c9(c); return true;
    case 0x6df1db: fn_006df1db(c); return true;
    case 0x6df1dd: fn_006df1dd(c); return true;
    case 0x6df1e1: fn_006df1e1(c); return true;
    case 0x6df1e5: fn_006df1e5(c); return true;
    case 0x6df1ee: fn_006df1ee(c); return true;
    case 0x6df1f3: fn_006df1f3(c); return true;
    case 0x6df1fb: fn_006df1fb(c); return true;
    case 0x6df1fd: fn_006df1fd(c); return true;
    case 0x6df201: fn_006df201(c); return true;
    case 0x6df209: fn_006df209(c); return true;
    case 0x6df20b: fn_006df20b(c); return true;
    case 0x6df21f: fn_006df21f(c); return true;
    case 0x6df227: fn_006df227(c); return true;
    case 0x6df228: fn_006df228(c); return true;
    case 0x6df238: fn_006df238(c); return true;
    case 0x6df240: fn_006df240(c); return true;
    case 0x6df250: fn_006df250(c); return true;
    case 0x6df260: fn_006df260(c); return true;
    case 0x6df264: fn_006df264(c); return true;
    case 0x6df26e: fn_006df26e(c); return true;
    case 0x6df272: fn_006df272(c); return true;
    case 0x6df276: fn_006df276(c); return true;
    case 0x6df27e: fn_006df27e(c); return true;
    case 0x6df285: fn_006df285(c); return true;
    case 0x6df28f: fn_006df28f(c); return true;
    case 0x6df2a0: fn_006df2a0(c); return true;
    case 0x6df2ad: fn_006df2ad(c); return true;
    case 0x6df2b0: fn_006df2b0(c); return true;
    case 0x6df2ba: fn_006df2ba(c); return true;
    case 0x6df2c1: fn_006df2c1(c); return true;
    case 0x6df2c6: fn_006df2c6(c); return true;
    case 0x6df2cd: fn_006df2cd(c); return true;
    case 0x6df2d2: fn_006df2d2(c); return true;
    case 0x6df2da: fn_006df2da(c); return true;
    case 0x6df2db: fn_006df2db(c); return true;
    case 0x6df2f0: fn_006df2f0(c); return true;
    case 0x6df2fa: fn_006df2fa(c); return true;
    case 0x6df304: fn_006df304(c); return true;
    case 0x6df305: fn_006df305(c); return true;
    case 0x6df30f: fn_006df30f(c); return true;
    case 0x6df316: fn_006df316(c); return true;
    case 0x6df31b: fn_006df31b(c); return true;
    case 0x6df322: fn_006df322(c); return true;
    case 0x6df327: fn_006df327(c); return true;
    case 0x6df32f: fn_006df32f(c); return true;
    case 0x6df330: fn_006df330(c); return true;
    case 0x6df335: fn_006df335(c); return true;
    case 0x6df340: fn_006df340(c); return true;
    case 0x6df34c: fn_006df34c(c); return true;
    case 0x6df350: fn_006df350(c); return true;
    case 0x6df359: fn_006df359(c); return true;
    case 0x6df361: fn_006df361(c); return true;
    case 0x6df366: fn_006df366(c); return true;
    case 0x6df370: fn_006df370(c); return true;
    case 0x6df37c: fn_006df37c(c); return true;
    case 0x6df380: fn_006df380(c); return true;
    case 0x6df389: fn_006df389(c); return true;
    case 0x6df391: fn_006df391(c); return true;
    case 0x6df396: fn_006df396(c); return true;
    case 0x6df3a0: fn_006df3a0(c); return true;
    case 0x6df3ac: fn_006df3ac(c); return true;
    case 0x6df3b0: fn_006df3b0(c); return true;
    case 0x6df3b9: fn_006df3b9(c); return true;
    case 0x6df3c1: fn_006df3c1(c); return true;
    case 0x6df3c6: fn_006df3c6(c); return true;
    case 0x6df3d0: fn_006df3d0(c); return true;
    case 0x6df3dc: fn_006df3dc(c); return true;
    case 0x6df3e0: fn_006df3e0(c); return true;
    case 0x6df3e9: fn_006df3e9(c); return true;
    case 0x6df3f1: fn_006df3f1(c); return true;
    case 0x6df3f6: fn_006df3f6(c); return true;
    case 0x6df400: fn_006df400(c); return true;
    case 0x6df416: fn_006df416(c); return true;
    case 0x6df431: fn_006df431(c); return true;
    case 0x6df439: fn_006df439(c); return true;
    case 0x6df440: fn_006df440(c); return true;
    case 0x6df449: fn_006df449(c); return true;
    case 0x6df44d: fn_006df44d(c); return true;
    case 0x6df45c: fn_006df45c(c); return true;
    case 0x6df45d: fn_006df45d(c); return true;
    case 0x6df462: fn_006df462(c); return true;
    case 0x6df46d: fn_006df46d(c); return true;
    case 0x6df474: fn_006df474(c); return true;
    case 0x6df47e: fn_006df47e(c); return true;
    case 0x6df480: fn_006df480(c); return true;
    case 0x6df489: fn_006df489(c); return true;
    case 0x6df48d: fn_006df48d(c); return true;
    case 0x6df49c: fn_006df49c(c); return true;
    case 0x6df4a0: fn_006df4a0(c); return true;
    case 0x6df4a5: fn_006df4a5(c); return true;
    case 0x6df4b2: fn_006df4b2(c); return true;
    case 0x6df4c8: fn_006df4c8(c); return true;
    case 0x6df4d2: fn_006df4d2(c); return true;
    case 0x6df4d9: fn_006df4d9(c); return true;
    case 0x6df4e3: fn_006df4e3(c); return true;
    case 0x6df4eb: fn_006df4eb(c); return true;
    case 0x6df4ef: fn_006df4ef(c); return true;
    case 0x6df500: fn_006df500(c); return true;
    case 0x6df504: fn_006df504(c); return true;
    case 0x6df509: fn_006df509(c); return true;
    case 0x6df510: fn_006df510(c); return true;
    case 0x6df51a: fn_006df51a(c); return true;
    case 0x6df520: fn_006df520(c); return true;
    case 0x6df528: fn_006df528(c); return true;
    case 0x6df52c: fn_006df52c(c); return true;
    case 0x6df53b: fn_006df53b(c); return true;
    case 0x6df53f: fn_006df53f(c); return true;
    case 0x6df544: fn_006df544(c); return true;
    case 0x6df55d: fn_006df55d(c); return true;
    case 0x6df565: fn_006df565(c); return true;
    case 0x6df571: fn_006df571(c); return true;
    case 0x6df578: fn_006df578(c); return true;
    case 0x6df57f: fn_006df57f(c); return true;
    case 0x6df593: fn_006df593(c); return true;
    case 0x6df597: fn_006df597(c); return true;
    case 0x6df599: fn_006df599(c); return true;
    case 0x6df5a7: fn_006df5a7(c); return true;
    case 0x6df5a9: fn_006df5a9(c); return true;
    case 0x6df5b0: fn_006df5b0(c); return true;
    case 0x6df5c2: fn_006df5c2(c); return true;
    case 0x6df5c9: fn_006df5c9(c); return true;
    case 0x6df5d1: fn_006df5d1(c); return true;
    case 0x6df5db: fn_006df5db(c); return true;
    case 0x6df5e0: fn_006df5e0(c); return true;
    case 0x6df5ed: fn_006df5ed(c); return true;
    case 0x6df5f3: fn_006df5f3(c); return true;
    case 0x6df602: fn_006df602(c); return true;
    case 0x6df60f: fn_006df60f(c); return true;
    case 0x6df613: fn_006df613(c); return true;
    case 0x6df63b: fn_006df63b(c); return true;
    case 0x6df644: fn_006df644(c); return true;
    case 0x6df655: fn_006df655(c); return true;
    case 0x6df65f: fn_006df65f(c); return true;
    case 0x6df665: fn_006df665(c); return true;
    case 0x6df672: fn_006df672(c); return true;
    case 0x6df678: fn_006df678(c); return true;
    case 0x6df687: fn_006df687(c); return true;
    case 0x6df694: fn_006df694(c); return true;
    case 0x6df698: fn_006df698(c); return true;
    case 0x6df6c0: fn_006df6c0(c); return true;
    case 0x6df6c5: fn_006df6c5(c); return true;
    case 0x6df6d0: fn_006df6d0(c); return true;
    case 0x6df6de: fn_006df6de(c); return true;
    case 0x6df6e0: fn_006df6e0(c); return true;
    case 0x6df6e8: fn_006df6e8(c); return true;
    case 0x6df6ee: fn_006df6ee(c); return true;
    case 0x6df6ff: fn_006df6ff(c); return true;
    case 0x6df70c: fn_006df70c(c); return true;
    case 0x6df710: fn_006df710(c); return true;
    case 0x6df735: fn_006df735(c); return true;
    case 0x6df73e: fn_006df73e(c); return true;
    case 0x6df749: fn_006df749(c); return true;
    case 0x6df757: fn_006df757(c); return true;
    case 0x6df75f: fn_006df75f(c); return true;
    case 0x6df765: fn_006df765(c); return true;
    case 0x6df776: fn_006df776(c); return true;
    case 0x6df783: fn_006df783(c); return true;
    case 0x6df787: fn_006df787(c); return true;
    case 0x6df7ac: fn_006df7ac(c); return true;
    case 0x6df7b5: fn_006df7b5(c); return true;
    case 0x6df7ca: fn_006df7ca(c); return true;
    case 0x6df7d4: fn_006df7d4(c); return true;
    case 0x6df7e0: fn_006df7e0(c); return true;
    case 0x6df7ed: fn_006df7ed(c); return true;
    case 0x6df7f3: fn_006df7f3(c); return true;
    case 0x6df7fd: fn_006df7fd(c); return true;
    case 0x6df80b: fn_006df80b(c); return true;
    case 0x6df80f: fn_006df80f(c); return true;
    case 0x6df81c: fn_006df81c(c); return true;
    case 0x6df821: fn_006df821(c); return true;
    case 0x6df828: fn_006df828(c); return true;
    case 0x6df830: fn_006df830(c); return true;
    case 0x6df832: fn_006df832(c); return true;
    case 0x6df840: fn_006df840(c); return true;
    case 0x6df851: fn_006df851(c); return true;
    case 0x6df860: fn_006df860(c); return true;
    case 0x6df86d: fn_006df86d(c); return true;
    case 0x6df875: fn_006df875(c); return true;
    case 0x6df876: fn_006df876(c); return true;
    case 0x6df87d: fn_006df87d(c); return true;
    case 0x6df882: fn_006df882(c); return true;
    case 0x6df887: fn_006df887(c); return true;
    case 0x6df88a: fn_006df88a(c); return true;
    case 0x6df8a0: fn_006df8a0(c); return true;
    case 0x6df8ab: fn_006df8ab(c); return true;
    case 0x6df8c0: fn_006df8c0(c); return true;
    case 0x6df8d7: fn_006df8d7(c); return true;
    case 0x6df8e7: fn_006df8e7(c); return true;
    case 0x6df8ec: fn_006df8ec(c); return true;
    case 0x6df8f7: fn_006df8f7(c); return true;
    case 0x6df901: fn_006df901(c); return true;
    case 0x6df905: fn_006df905(c); return true;
    case 0x6df90e: fn_006df90e(c); return true;
    case 0x6df918: fn_006df918(c); return true;
    case 0x6df91f: fn_006df91f(c); return true;
    case 0x6df92c: fn_006df92c(c); return true;
    case 0x6df930: fn_006df930(c); return true;
    case 0x6df93d: fn_006df93d(c); return true;
    case 0x6df944: fn_006df944(c); return true;
    case 0x6df94a: fn_006df94a(c); return true;
    case 0x6df957: fn_006df957(c); return true;
    case 0x6df968: fn_006df968(c); return true;
    case 0x6df970: fn_006df970(c); return true;
    case 0x6df97d: fn_006df97d(c); return true;
    case 0x6df986: fn_006df986(c); return true;
    case 0x6df990: fn_006df990(c); return true;
    case 0x6df99d: fn_006df99d(c); return true;
    case 0x6df9a9: fn_006df9a9(c); return true;
    case 0x6df9b0: fn_006df9b0(c); return true;
    case 0x6df9ba: fn_006df9ba(c); return true;
    case 0x6df9bf: fn_006df9bf(c); return true;
    case 0x6df9c4: fn_006df9c4(c); return true;
    case 0x6df9c7: fn_006df9c7(c); return true;
    case 0x6df9c9: fn_006df9c9(c); return true;
    case 0x6df9cf: fn_006df9cf(c); return true;
    case 0x6df9d2: fn_006df9d2(c); return true;
    case 0x6df9d9: fn_006df9d9(c); return true;
    case 0x6df9de: fn_006df9de(c); return true;
    case 0x6df9e3: fn_006df9e3(c); return true;
    case 0x6df9f0: fn_006df9f0(c); return true;
    case 0x6df9f6: fn_006df9f6(c); return true;
    case 0x6df9fa: fn_006df9fa(c); return true;
    case 0x6df9fe: fn_006df9fe(c); return true;
    case 0x6dfa06: fn_006dfa06(c); return true;
    case 0x6dfa0d: fn_006dfa0d(c); return true;
    case 0x6dfa13: fn_006dfa13(c); return true;
    case 0x6dfa17: fn_006dfa17(c); return true;
    case 0x6dfa1b: fn_006dfa1b(c); return true;
    case 0x6dfa23: fn_006dfa23(c); return true;
    case 0x6dfa2a: fn_006dfa2a(c); return true;
    case 0x6dfa30: fn_006dfa30(c); return true;
    case 0x6dfa34: fn_006dfa34(c); return true;
    case 0x6dfa38: fn_006dfa38(c); return true;
    case 0x6dfa40: fn_006dfa40(c); return true;
    case 0x6dfa47: fn_006dfa47(c); return true;
    case 0x6dfa50: fn_006dfa50(c); return true;
    case 0x6dfa6b: fn_006dfa6b(c); return true;
    case 0x6dfa87: fn_006dfa87(c); return true;
    case 0x6dfa90: fn_006dfa90(c); return true;
    case 0x6dfaa0: fn_006dfaa0(c); return true;
    case 0x6dfab2: fn_006dfab2(c); return true;
    case 0x6dfaca: fn_006dfaca(c); return true;
    case 0x6dfad1: fn_006dfad1(c); return true;
    case 0x6dfad7: fn_006dfad7(c); return true;
    case 0x6dfada: fn_006dfada(c); return true;
    case 0x6dfae0: fn_006dfae0(c); return true;
    case 0x6dfb01: fn_006dfb01(c); return true;
    case 0x6dfb08: fn_006dfb08(c); return true;
    case 0x6dfb1c: fn_006dfb1c(c); return true;
    case 0x6dfb22: fn_006dfb22(c); return true;
    case 0x6dfb36: fn_006dfb36(c); return true;
    case 0x6dfb41: fn_006dfb41(c); return true;
    case 0x6dfb48: fn_006dfb48(c); return true;
    case 0x6dfb52: fn_006dfb52(c); return true;
    case 0x6dfb5e: fn_006dfb5e(c); return true;
    case 0x6dfb63: fn_006dfb63(c); return true;
    case 0x6dfb6a: fn_006dfb6a(c); return true;
    case 0x6dfb71: fn_006dfb71(c); return true;
    case 0x6dfb78: fn_006dfb78(c); return true;
    case 0x6dfb7c: fn_006dfb7c(c); return true;
    case 0x6dfb8d: fn_006dfb8d(c); return true;
    case 0x6dfb94: fn_006dfb94(c); return true;
    case 0x6dfb98: fn_006dfb98(c); return true;
    case 0x6dfba9: fn_006dfba9(c); return true;
    case 0x6dfbad: fn_006dfbad(c); return true;
    case 0x6dfbb2: fn_006dfbb2(c); return true;
    case 0x6dfbb9: fn_006dfbb9(c); return true;
    case 0x6dfbc0: fn_006dfbc0(c); return true;
    case 0x6dfbc9: fn_006dfbc9(c); return true;
    case 0x6dfbcb: fn_006dfbcb(c); return true;
    case 0x6dfbd8: fn_006dfbd8(c); return true;
    case 0x6dfbdc: fn_006dfbdc(c); return true;
    case 0x6dfbe3: fn_006dfbe3(c); return true;
    case 0x6dfbe7: fn_006dfbe7(c); return true;
    case 0x6dfbee: fn_006dfbee(c); return true;
    case 0x6dfbf5: fn_006dfbf5(c); return true;
    case 0x6dfbfc: fn_006dfbfc(c); return true;
    case 0x6dfc02: fn_006dfc02(c); return true;
    case 0x6dfc09: fn_006dfc09(c); return true;
    case 0x6dfc0d: fn_006dfc0d(c); return true;
    case 0x6dfc14: fn_006dfc14(c); return true;
    case 0x6dfc1d: fn_006dfc1d(c); return true;
    case 0x6dfc27: fn_006dfc27(c); return true;
    case 0x6dfc2e: fn_006dfc2e(c); return true;
    case 0x6dfc35: fn_006dfc35(c); return true;
    case 0x6dfc48: fn_006dfc48(c); return true;
    case 0x6dfc50: fn_006dfc50(c); return true;
    case 0x6dfc5c: fn_006dfc5c(c); return true;
    case 0x6dfc63: fn_006dfc63(c); return true;
    case 0x6dfc77: fn_006dfc77(c); return true;
    case 0x6dfc7d: fn_006dfc7d(c); return true;
    case 0x6dfc91: fn_006dfc91(c); return true;
    case 0x6dfc9c: fn_006dfc9c(c); return true;
    case 0x6dfca3: fn_006dfca3(c); return true;
    case 0x6dfcad: fn_006dfcad(c); return true;
    case 0x6dfcb2: fn_006dfcb2(c); return true;
    case 0x6dfcb7: fn_006dfcb7(c); return true;
    case 0x6dfcbe: fn_006dfcbe(c); return true;
    case 0x6dfcc5: fn_006dfcc5(c); return true;
    case 0x6dfccc: fn_006dfccc(c); return true;
    case 0x6dfcd0: fn_006dfcd0(c); return true;
    case 0x6dfcd7: fn_006dfcd7(c); return true;
    case 0x6dfcdb: fn_006dfcdb(c); return true;
    case 0x6dfce2: fn_006dfce2(c); return true;
    case 0x6dfcee: fn_006dfcee(c); return true;
    case 0x6dfcf3: fn_006dfcf3(c); return true;
    case 0x6dfcfa: fn_006dfcfa(c); return true;
    case 0x6dfd01: fn_006dfd01(c); return true;
    case 0x6dfd0a: fn_006dfd0a(c); return true;
    case 0x6dfd20: fn_006dfd20(c); return true;
    case 0x6dfd32: fn_006dfd32(c); return true;
    case 0x6dfd37: fn_006dfd37(c); return true;
    case 0x6dfd3f: fn_006dfd3f(c); return true;
    case 0x6dfd4a: fn_006dfd4a(c); return true;
    case 0x6dfd51: fn_006dfd51(c); return true;
    case 0x6dfd5d: fn_006dfd5d(c); return true;
    case 0x6dfd61: fn_006dfd61(c); return true;
    case 0x6dfd6b: fn_006dfd6b(c); return true;
    case 0x6dfd80: fn_006dfd80(c); return true;
    case 0x6dfd96: fn_006dfd96(c); return true;
    case 0x6dfda0: fn_006dfda0(c); return true;
    case 0x6dfdb0: fn_006dfdb0(c); return true;
    case 0x6dfdc1: fn_006dfdc1(c); return true;
    case 0x6dfdc9: fn_006dfdc9(c); return true;
    case 0x6dfdf0: fn_006dfdf0(c); return true;
    case 0x6dfe10: fn_006dfe10(c); return true;
    case 0x6dfe20: fn_006dfe20(c); return true;
    case 0x6dfe40: fn_006dfe40(c); return true;
    case 0x6dfe56: fn_006dfe56(c); return true;
    case 0x6dfe67: fn_006dfe67(c); return true;
    case 0x6dfe6f: fn_006dfe6f(c); return true;
    case 0x6dfe7d: fn_006dfe7d(c); return true;
    case 0x6dfe90: fn_006dfe90(c); return true;
    case 0x6dfea0: fn_006dfea0(c); return true;
    case 0x6dfeb5: fn_006dfeb5(c); return true;
    case 0x6dfec0: fn_006dfec0(c); return true;
    case 0x6dfec8: fn_006dfec8(c); return true;
    case 0x6dfed4: fn_006dfed4(c); return true;
    case 0x6dfee0: fn_006dfee0(c); return true;
    case 0x6dfefc: fn_006dfefc(c); return true;
    case 0x6dff00: fn_006dff00(c); return true;
    case 0x6dff10: fn_006dff10(c); return true;
    case 0x6dff1e: fn_006dff1e(c); return true;
    case 0x6dff20: fn_006dff20(c); return true;
    case 0x6dff32: fn_006dff32(c); return true;
    case 0x6dff4d: fn_006dff4d(c); return true;
    case 0x6dff55: fn_006dff55(c); return true;
    case 0x6dff5f: fn_006dff5f(c); return true;
    case 0x6dff70: fn_006dff70(c); return true;
    case 0x6dff83: fn_006dff83(c); return true;
    case 0x6dffa0: fn_006dffa0(c); return true;
    case 0x6dffb2: fn_006dffb2(c); return true;
    case 0x6dffba: fn_006dffba(c); return true;
    case 0x6dffbf: fn_006dffbf(c); return true;
    case 0x6dffc3: fn_006dffc3(c); return true;
    case 0x6dffd0: fn_006dffd0(c); return true;
    case 0x6dffe2: fn_006dffe2(c); return true;
    case 0x6dfff6: fn_006dfff6(c); return true;
    default: return false;
    }
}
