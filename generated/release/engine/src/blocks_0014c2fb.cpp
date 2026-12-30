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
__attribute__((noinline)) void fn_0054c2fb(X86 *RECOMP_CTX c) {
    {   /* 0054c2fb CMP EDI,ECX */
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
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 0054c2fd MOV dword ptr [ESI + 0x4],ECX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0054c300 MOV dword ptr [ESI + 0x8],ECX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 0054c303 MOV dword ptr [ESI + 0xc],ECX */
    if (c->eflags_zf) { c->eip = 0x54c306u; recomp_jump(c, 0x54c346u); return; }  /* 0054c306 JE 0x54c346 */
    c->eip = 0x54c306u; recomp_jump(c, 0x54c308u); return;
}
__attribute__((noinline)) void fn_0054c308(X86 *RECOMP_CTX c) {
    {   /* 0054c308 CMP EDI,-0x1 */
        uint32_t a_ = c->r[7], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x54c30bu; recomp_jump(c, 0x54c314u); return; }  /* 0054c30b JBE 0x54c314 */
    c->eip = 0x54c30bu; recomp_jump(c, 0x54c30du); return;
}
__attribute__((noinline)) void fn_0054c30d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054c30d MOV ECX,ESI */
    {   /* 0054c30f CALL 0x54c0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c314u);
        recomp_call(c, 0x54c0a0u);
    }
    c->eip = 0x54c30fu; recomp_jump(c, 0x54c314u); return;
}
__attribute__((noinline)) void fn_0054c314(X86 *RECOMP_CTX c) {
    {   /* 0054c314 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c315 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c31au);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x54c315u; recomp_jump(c, 0x54c31au); return;
}
__attribute__((noinline)) void fn_0054c31a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 0054c31a MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 0054c31d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[0] + c->r[7]);  /* 0054c31e LEA ECX,dword ptr [EAX + EDI*0x1] */
    {   /* 0054c321 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 0054c322 MOV dword ptr [ESI + 0x4],EAX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0054c325 MOV dword ptr [ESI + 0x8],EAX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[1]));  /* 0054c328 MOV dword ptr [ESI + 0xc],ECX */
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0054c32b MOV ECX,dword ptr [EBX + 0x8] */
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0054c32e MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0054c331 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c332 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c333 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[5] + 0xfffffffcu), (uint32_t)(0x0u));  /* 0054c334 MOV dword ptr [EBP + -0x4],0x0 */
    {   /* 0054c33b CALL 0x54bb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c340u);
        recomp_call(c, 0x54bb80u);
    }
    c->eip = 0x54c33bu; recomp_jump(c, 0x54c340u); return;
}
__attribute__((noinline)) void fn_0054c340(X86 *RECOMP_CTX c) {
    {   /* 0054c340 ADD ESP,0x18 */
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
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0054c343 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x54c343u; recomp_jump(c, 0x54c346u); return;
}
__attribute__((noinline)) void fn_0054c346(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0xfffffff4u));  /* 0054c346 MOV ECX,dword ptr [EBP + -0xc] */
    {   /* 0054c349 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0054c34a MOV EAX,ESI */
    {   /* 0054c34c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0054c34d MOV dword ptr FS:[0x0],ECX */
    {   /* 0054c354 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[4] = c->r[5];  /* 0054c355 MOV ESP,EBP */
    {   /* 0054c357 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054c358 RET 0x4 */
}
__attribute__((noinline)) void fn_0054c370(X86 *RECOMP_CTX c) {
    {   /* 0054c370 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 0054c371 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 0054c375 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054c376 MOV ESI,ECX */
    {   /* 0054c378 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54c37au; recomp_jump(c, 0x54c4cbu); return; }  /* 0054c37a JE 0x54c4cb */
    c->eip = 0x54c37au; recomp_jump(c, 0x54c380u); return;
}
__attribute__((noinline)) void fn_0054c380(X86 *RECOMP_CTX c) {
    {   /* 0054c380 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[3] + 0x4u));  /* 0054c381 MOV EBP,dword ptr [EBX + 0x4] */
    {   /* 0054c384 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c385 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054c387 CMP EBP,EDI */
        uint32_t a_ = c->r[5], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54c389u; recomp_jump(c, 0x54c3a2u); return; }  /* 0054c389 JE 0x54c3a2 */
    c->eip = 0x54c389u; recomp_jump(c, 0x54c38bu); return;
}
__attribute__((noinline)) void fn_0054c38b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x8u));  /* 0054c38b MOV ECX,dword ptr [EBX + 0x8] */
    {   /* 0054c38e SUB ECX,EBP */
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
    c->r[0] = 0x2aaaaaabu;  /* 0054c390 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[1]));  /* 0054c395 IMUL ECX */
    c->r[1] = c->r[2];  /* 0054c397 MOV ECX,EDX */
    c->r[1] = shr32_f(c, c->r[1], 0x1fu);  /* 0054c399 SHR ECX,0x1f */
    {   /* 0054c39c ADD ECX,EDX */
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
    {   /* 0054c39e CMP ECX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54c3a0u; recomp_jump(c, 0x54c3c4u); return; }  /* 0054c3a0 JNE 0x54c3c4 */
    c->eip = 0x54c3a0u; recomp_jump(c, 0x54c3a2u); return;
}
__attribute__((noinline)) void fn_0054c3a2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0054c3a2 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0054c3a5 CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54c3a7u; recomp_jump(c, 0x54c3b2u); return; }  /* 0054c3a7 JE 0x54c3b2 */
    c->eip = 0x54c3a7u; recomp_jump(c, 0x54c3a9u); return;
}
__attribute__((noinline)) void fn_0054c3a9(X86 *RECOMP_CTX c) {
    {   /* 0054c3a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c3aa CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c3afu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54c3aau; recomp_jump(c, 0x54c3afu); return;
}
__attribute__((noinline)) void fn_0054c3af(X86 *RECOMP_CTX c) {
    {   /* 0054c3af ADD ESP,0x4 */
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
    c->eip = 0x54c3afu; recomp_jump(c, 0x54c3b2u); return;
}
__attribute__((noinline)) void fn_0054c3b2(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0054c3b2 MOV dword ptr [ESI + 0x4],EDI */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 0054c3b5 MOV dword ptr [ESI + 0x8],EDI */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[7]));  /* 0054c3b8 MOV dword ptr [ESI + 0xc],EDI */
    {   /* 0054c3bb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054c3bc POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[6];  /* 0054c3bd MOV EAX,ESI */
    {   /* 0054c3bf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c3c0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054c3c1 RET 0x4 */
}
__attribute__((noinline)) void fn_0054c3c4(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 0054c3c4 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 0054c3c7 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54c3c9u; recomp_jump(c, 0x54c3cfu); return; }  /* 0054c3c9 JNE 0x54c3cf */
    c->eip = 0x54c3c9u; recomp_jump(c, 0x54c3cbu); return;
}
__attribute__((noinline)) void fn_0054c3cb(X86 *RECOMP_CTX c) {
    {   /* 0054c3cb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54c3cdu; recomp_jump(c, 0x54c3e2u); return;  /* 0054c3cd JMP 0x54c3e2 */
}
__attribute__((noinline)) void fn_0054c3cf(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0054c3cf MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0054c3d2 SUB EDX,EDI */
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
    c->r[0] = 0x2aaaaaabu;  /* 0054c3d4 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[2]));  /* 0054c3d9 IMUL EDX */
    c->r[0] = c->r[2];  /* 0054c3db MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0054c3dd SHR EAX,0x1f */
    {   /* 0054c3e0 ADD EAX,EDX */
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
    c->eip = 0x54c3e0u; recomp_jump(c, 0x54c3e2u); return;
}
__attribute__((noinline)) void fn_0054c3e2(X86 *RECOMP_CTX c) {
    {   /* 0054c3e2 CMP ECX,EAX */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x54c3e4u; recomp_jump(c, 0x54c438u); return; }  /* 0054c3e4 JA 0x54c438 */
    c->eip = 0x54c3e4u; recomp_jump(c, 0x54c3e6u); return;
}
__attribute__((noinline)) void fn_0054c3e6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0054c3e6 MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 0054c3e9 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c3ea PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c3eb PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c3ec CALL 0x54bb00 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c3f1u);
        recomp_call(c, 0x54bb00u);
    }
    c->eip = 0x54c3ecu; recomp_jump(c, 0x54c3f1u); return;
}
__attribute__((noinline)) void fn_0054c3f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0054c3f1 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0054c3f4 ADD ESP,0xc */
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
    {   /* 0054c3f7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54c3f9u; recomp_jump(c, 0x54c410u); return; }  /* 0054c3f9 JNE 0x54c410 */
    c->eip = 0x54c3f9u; recomp_jump(c, 0x54c3fbu); return;
}
__attribute__((noinline)) void fn_0054c3fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0054c3fb MOV ECX,dword ptr [ESI + 0x4] */
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0054c3fe LEA EAX,dword ptr [EAX + EAX*0x2] */
    {   /* 0054c401 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[2] = (c->r[1] + c->r[0] * 2u);  /* 0054c402 LEA EDX,dword ptr [ECX + EAX*0x2] */
    {   /* 0054c405 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0054c406 MOV dword ptr [ESI + 0x8],EDX */
    c->r[0] = c->r[6];  /* 0054c409 MOV EAX,ESI */
    {   /* 0054c40b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c40c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054c40d RET 0x4 */
}
__attribute__((noinline)) void fn_0054c410(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x8u));  /* 0054c410 MOV EBX,dword ptr [EBX + 0x8] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0054c413 MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 0054c416 SUB EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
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
    c->r[0] = 0x2aaaaaabu;  /* 0054c418 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[3]));  /* 0054c41d IMUL EBX */
    c->r[0] = c->r[2];  /* 0054c41f MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0054c421 SHR EAX,0x1f */
    {   /* 0054c424 ADD EAX,EDX */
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
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0054c426 LEA EAX,dword ptr [EAX + EAX*0x2] */
    {   /* 0054c429 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[2] = (c->r[1] + c->r[0] * 2u);  /* 0054c42a LEA EDX,dword ptr [ECX + EAX*0x2] */
    {   /* 0054c42d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[2]));  /* 0054c42e MOV dword ptr [ESI + 0x8],EDX */
    c->r[0] = c->r[6];  /* 0054c431 MOV EAX,ESI */
    {   /* 0054c433 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c434 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054c435 RET 0x4 */
}
__attribute__((noinline)) void fn_0054c438(X86 *RECOMP_CTX c) {
    {   /* 0054c438 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54c43au; recomp_jump(c, 0x54c440u); return; }  /* 0054c43a JNE 0x54c440 */
    c->eip = 0x54c43au; recomp_jump(c, 0x54c43cu); return;
}
__attribute__((noinline)) void fn_0054c43c(X86 *RECOMP_CTX c) {
    {   /* 0054c43c XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54c43eu; recomp_jump(c, 0x54c453u); return;  /* 0054c43e JMP 0x54c453 */
}
__attribute__((noinline)) void fn_0054c440(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 0054c440 MOV EDX,dword ptr [ESI + 0xc] */
    {   /* 0054c443 SUB EDX,EDI */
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
    c->r[0] = 0x2aaaaaabu;  /* 0054c445 MOV EAX,0x2aaaaaab */
    imul32(c, (uint32_t)(c->r[2]));  /* 0054c44a IMUL EDX */
    c->r[0] = c->r[2];  /* 0054c44c MOV EAX,EDX */
    c->r[0] = shr32_f(c, c->r[0], 0x1fu);  /* 0054c44e SHR EAX,0x1f */
    {   /* 0054c451 ADD EAX,EDX */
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
    c->eip = 0x54c451u; recomp_jump(c, 0x54c453u); return;
}
__attribute__((noinline)) void fn_0054c453(X86 *RECOMP_CTX c) {
    {   /* 0054c453 CMP ECX,EAX */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x54c455u; recomp_jump(c, 0x54c493u); return; }  /* 0054c455 JA 0x54c493 */
    c->eip = 0x54c455u; recomp_jump(c, 0x54c457u); return;
}
__attribute__((noinline)) void fn_0054c457(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054c457 MOV ECX,ESI */
    {   /* 0054c459 CALL 0x5434b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c45eu);
        recomp_call(c, 0x5434b0u);
    }
    c->eip = 0x54c459u; recomp_jump(c, 0x54c45eu); return;
}
__attribute__((noinline)) void fn_0054c45e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] + c->r[0] * 2u);  /* 0054c45e LEA EAX,dword ptr [EAX + EAX*0x2] */
    c->r[5] = (c->r[5] + c->r[0] * 2u);  /* 0054c461 LEA EBP,dword ptr [EBP + EAX*0x2] */
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0054c465 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0054c468 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c469 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c46a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c46b CALL 0x54bb00 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c470u);
        recomp_call(c, 0x54bb00u);
    }
    c->eip = 0x54c46bu; recomp_jump(c, 0x54c470u); return;
}
__attribute__((noinline)) void fn_0054c470(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0054c470 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054c474 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[3] = rd32((c->r[3] + 0x8u));  /* 0054c477 MOV EBX,dword ptr [EBX + 0x8] */
    {   /* 0054c47a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c47b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c47c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c47d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c47e PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c47f CALL 0x54bb40 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c484u);
        recomp_call(c, 0x54bb40u);
    }
    c->eip = 0x54c47fu; recomp_jump(c, 0x54c484u); return;
}
__attribute__((noinline)) void fn_0054c484(X86 *RECOMP_CTX c) {
    {   /* 0054c484 ADD ESP,0x20 */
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
    {   /* 0054c487 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0054c488 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0054c48b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = c->r[6];  /* 0054c48c MOV EAX,ESI */
    {   /* 0054c48e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c48f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054c490 RET 0x4 */
}
__attribute__((noinline)) void fn_0054c493(X86 *RECOMP_CTX c) {
    {   /* 0054c493 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54c495u; recomp_jump(c, 0x54c4a0u); return; }  /* 0054c495 JE 0x54c4a0 */
    c->eip = 0x54c495u; recomp_jump(c, 0x54c497u); return;
}
__attribute__((noinline)) void fn_0054c497(X86 *RECOMP_CTX c) {
    {   /* 0054c497 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c498 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c49du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54c498u; recomp_jump(c, 0x54c49du); return;
}
__attribute__((noinline)) void fn_0054c49d(X86 *RECOMP_CTX c) {
    {   /* 0054c49d ADD ESP,0x4 */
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
    c->eip = 0x54c49du; recomp_jump(c, 0x54c4a0u); return;
}
__attribute__((noinline)) void fn_0054c4a0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0054c4a0 MOV ECX,EBX */
    {   /* 0054c4a2 CALL 0x5434b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c4a7u);
        recomp_call(c, 0x5434b0u);
    }
    c->eip = 0x54c4a2u; recomp_jump(c, 0x54c4a7u); return;
}
__attribute__((noinline)) void fn_0054c4a7(X86 *RECOMP_CTX c) {
    {   /* 0054c4a7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054c4a8 MOV ECX,ESI */
    {   /* 0054c4aa CALL 0x54c160 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c4afu);
        recomp_call(c, 0x54c160u);
    }
    c->eip = 0x54c4aau; recomp_jump(c, 0x54c4afu); return;
}
__attribute__((noinline)) void fn_0054c4af(X86 *RECOMP_CTX c) {
    {   /* 0054c4af TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54c4b1u; recomp_jump(c, 0x54c4c9u); return; }  /* 0054c4b1 JE 0x54c4c9 */
    c->eip = 0x54c4b1u; recomp_jump(c, 0x54c4b3u); return;
}
__attribute__((noinline)) void fn_0054c4b3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0054c4b3 MOV EDX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 0054c4b6 MOV EAX,dword ptr [EBX + 0x8] */
    c->r[1] = rd32((c->r[3] + 0x4u));  /* 0054c4b9 MOV ECX,dword ptr [EBX + 0x4] */
    {   /* 0054c4bc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c4bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c4be PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054c4bf MOV ECX,ESI */
    {   /* 0054c4c1 CALL 0x54bf90 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c4c6u);
        recomp_call(c, 0x54bf90u);
    }
    c->eip = 0x54c4c1u; recomp_jump(c, 0x54c4c6u); return;
}
__attribute__((noinline)) void fn_0054c4c6(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0054c4c6 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x54c4c6u; recomp_jump(c, 0x54c4c9u); return;
}
__attribute__((noinline)) void fn_0054c4c9(X86 *RECOMP_CTX c) {
    {   /* 0054c4c9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054c4ca POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x54c4cau; recomp_jump(c, 0x54c4cbu); return;
}
__attribute__((noinline)) void fn_0054c4cb(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0054c4cb MOV EAX,ESI */
    {   /* 0054c4cd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0054c4ce POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054c4cf RET 0x4 */
}
__attribute__((noinline)) void fn_0054c4e0(X86 *RECOMP_CTX c) {
    {   /* 0054c4e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c4e1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 0054c4e2 MOV EDI,dword ptr [ESP + 0xc] */
    c->r[6] = c->r[1];  /* 0054c4e6 MOV ESI,ECX */
    {   /* 0054c4e8 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54c4eau; recomp_jump(c, 0x54c607u); return; }  /* 0054c4ea JE 0x54c607 */
    c->eip = 0x54c4eau; recomp_jump(c, 0x54c4f0u); return;
}
__attribute__((noinline)) void fn_0054c4f0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0054c4f0 MOV EDX,dword ptr [EDI + 0x4] */
    {   /* 0054c4f3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c4f4 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054c4f6 CMP EDX,EBX */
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
    {   /* 0054c4f8 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x54c4f9u; recomp_jump(c, 0x54c504u); return; }  /* 0054c4f9 JE 0x54c504 */
    c->eip = 0x54c4f9u; recomp_jump(c, 0x54c4fbu); return;
}
__attribute__((noinline)) void fn_0054c4fb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0054c4fb MOV ECX,dword ptr [EDI + 0x8] */
    c->r[5] = c->r[1];  /* 0054c4fe MOV EBP,ECX */
    {   /* 0054c500 SUB EBP,EDX */
        uint32_t a_ = c->r[5], b_ = c->r[2];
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
    if (!c->eflags_zf) { c->eip = 0x54c502u; recomp_jump(c, 0x54c526u); return; }  /* 0054c502 JNE 0x54c526 */
    c->eip = 0x54c502u; recomp_jump(c, 0x54c504u); return;
}
__attribute__((noinline)) void fn_0054c504(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0054c504 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0054c507 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x54c509u; recomp_jump(c, 0x54c514u); return; }  /* 0054c509 JE 0x54c514 */
    c->eip = 0x54c509u; recomp_jump(c, 0x54c50bu); return;
}
__attribute__((noinline)) void fn_0054c50b(X86 *RECOMP_CTX c) {
    {   /* 0054c50b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c50c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c511u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54c50cu; recomp_jump(c, 0x54c511u); return;
}
__attribute__((noinline)) void fn_0054c511(X86 *RECOMP_CTX c) {
    {   /* 0054c511 ADD ESP,0x4 */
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
    c->eip = 0x54c511u; recomp_jump(c, 0x54c514u); return;
}
__attribute__((noinline)) void fn_0054c514(X86 *RECOMP_CTX c) {
    {   /* 0054c514 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[3]));  /* 0054c515 MOV dword ptr [ESI + 0x4],EBX */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[3]));  /* 0054c518 MOV dword ptr [ESI + 0x8],EBX */
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[3]));  /* 0054c51b MOV dword ptr [ESI + 0xc],EBX */
    {   /* 0054c51e POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0054c51f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0054c520 MOV EAX,ESI */
    {   /* 0054c522 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054c523 RET 0x4 */
}
__attribute__((noinline)) void fn_0054c526(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0054c526 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0054c529 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x54c52bu; recomp_jump(c, 0x54c531u); return; }  /* 0054c52b JNE 0x54c531 */
    c->eip = 0x54c52bu; recomp_jump(c, 0x54c52du); return;
}
__attribute__((noinline)) void fn_0054c52d(X86 *RECOMP_CTX c) {
    {   /* 0054c52d XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54c52fu; recomp_jump(c, 0x54c536u); return;  /* 0054c52f JMP 0x54c536 */
}
__attribute__((noinline)) void fn_0054c531(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x8u));  /* 0054c531 MOV EBX,dword ptr [ESI + 0x8] */
    {   /* 0054c534 SUB EBX,EAX */
        uint32_t a_ = c->r[3], b_ = c->r[0];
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
    c->eip = 0x54c534u; recomp_jump(c, 0x54c536u); return;
}
__attribute__((noinline)) void fn_0054c536(X86 *RECOMP_CTX c) {
    {   /* 0054c536 CMP EBP,EBX */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x54c538u; recomp_jump(c, 0x54c577u); return; }  /* 0054c538 JA 0x54c577 */
    c->eip = 0x54c538u; recomp_jump(c, 0x54c53au); return;
}
__attribute__((noinline)) void fn_0054c53a(X86 *RECOMP_CTX c) {
    {   /* 0054c53a SUB ECX,EDX */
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
    {   /* 0054c53c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c53d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c53e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c53f CALL 0x962120 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c544u);
        recomp_call(c, 0x962120u);
    }
    c->eip = 0x54c53fu; recomp_jump(c, 0x54c544u); return;
}
__attribute__((noinline)) void fn_0054c544(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0054c544 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0054c547 ADD ESP,0xc */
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
    {   /* 0054c54a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54c54cu; recomp_jump(c, 0x54c561u); return; }  /* 0054c54c JNE 0x54c561 */
    c->eip = 0x54c54cu; recomp_jump(c, 0x54c54eu); return;
}
__attribute__((noinline)) void fn_0054c54e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0054c54e MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0054c551 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054c552 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0054c554 ADD EAX,EDI */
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
    {   /* 0054c556 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0054c557 MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0054c55a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0054c55b MOV EAX,ESI */
    {   /* 0054c55d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054c55e RET 0x4 */
}
__attribute__((noinline)) void fn_0054c561(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x8u));  /* 0054c561 MOV EDI,dword ptr [EDI + 0x8] */
    {   /* 0054c564 SUB EDI,EAX */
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
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0054c566 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0054c569 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054c56a ADD EAX,EDI */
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
    {   /* 0054c56c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0054c56d MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0054c570 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0054c571 MOV EAX,ESI */
    {   /* 0054c573 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054c574 RET 0x4 */
}
__attribute__((noinline)) void fn_0054c577(X86 *RECOMP_CTX c) {
    {   /* 0054c577 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54c579u; recomp_jump(c, 0x54c57fu); return; }  /* 0054c579 JNE 0x54c57f */
    c->eip = 0x54c579u; recomp_jump(c, 0x54c57bu); return;
}
__attribute__((noinline)) void fn_0054c57b(X86 *RECOMP_CTX c) {
    {   /* 0054c57b XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54c57du; recomp_jump(c, 0x54c584u); return;  /* 0054c57d JMP 0x54c584 */
}
__attribute__((noinline)) void fn_0054c57f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0xcu));  /* 0054c57f MOV ECX,dword ptr [ESI + 0xc] */
    {   /* 0054c582 SUB ECX,EAX */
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
    c->eip = 0x54c582u; recomp_jump(c, 0x54c584u); return;
}
__attribute__((noinline)) void fn_0054c584(X86 *RECOMP_CTX c) {
    {   /* 0054c584 CMP EBP,ECX */
        uint32_t a_ = c->r[5], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x54c586u; recomp_jump(c, 0x54c5c6u); return; }  /* 0054c586 JA 0x54c5c6 */
    c->eip = 0x54c586u; recomp_jump(c, 0x54c588u); return;
}
__attribute__((noinline)) void fn_0054c588(X86 *RECOMP_CTX c) {
    {   /* 0054c588 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54c58au; recomp_jump(c, 0x54c590u); return; }  /* 0054c58a JNE 0x54c590 */
    c->eip = 0x54c58au; recomp_jump(c, 0x54c58cu); return;
}
__attribute__((noinline)) void fn_0054c58c(X86 *RECOMP_CTX c) {
    {   /* 0054c58c XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54c58eu; recomp_jump(c, 0x54c595u); return;  /* 0054c58e JMP 0x54c595 */
}
__attribute__((noinline)) void fn_0054c590(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x8u));  /* 0054c590 MOV EDX,dword ptr [ESI + 0x8] */
    {   /* 0054c593 SUB EDX,EAX */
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
    c->eip = 0x54c593u; recomp_jump(c, 0x54c595u); return;
}
__attribute__((noinline)) void fn_0054c595(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0054c595 MOV ECX,dword ptr [EDI + 0x4] */
    c->r[3] = (c->r[1] + c->r[2]);  /* 0054c598 LEA EBX,dword ptr [ECX + EDX*0x1] */
    c->r[2] = c->r[3];  /* 0054c59b MOV EDX,EBX */
    {   /* 0054c59d SUB EDX,ECX */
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
    {   /* 0054c59f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c5a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c5a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c5a2 CALL 0x962120 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c5a7u);
        recomp_call(c, 0x962120u);
    }
    c->eip = 0x54c5a2u; recomp_jump(c, 0x54c5a7u); return;
}
__attribute__((noinline)) void fn_0054c5a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0054c5a7 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = rd32((c->r[7] + 0x8u));  /* 0054c5aa MOV ECX,dword ptr [EDI + 0x8] */
    {   /* 0054c5ad ADD ESP,0xc */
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
    {   /* 0054c5b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c5b1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c5b2 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054c5b3 MOV ECX,ESI */
    {   /* 0054c5b5 CALL 0x54bfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c5bau);
        recomp_call(c, 0x54bfb0u);
    }
    c->eip = 0x54c5b5u; recomp_jump(c, 0x54c5bau); return;
}
__attribute__((noinline)) void fn_0054c5ba(X86 *RECOMP_CTX c) {
    {   /* 0054c5ba POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054c5bb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0054c5bc MOV dword ptr [ESI + 0x8],EAX */
    {   /* 0054c5bf POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0054c5c0 MOV EAX,ESI */
    {   /* 0054c5c2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054c5c3 RET 0x4 */
}
__attribute__((noinline)) void fn_0054c5c6(X86 *RECOMP_CTX c) {
    {   /* 0054c5c6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54c5c8u; recomp_jump(c, 0x54c5d3u); return; }  /* 0054c5c8 JE 0x54c5d3 */
    c->eip = 0x54c5c8u; recomp_jump(c, 0x54c5cau); return;
}
__attribute__((noinline)) void fn_0054c5ca(X86 *RECOMP_CTX c) {
    {   /* 0054c5ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c5cb CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c5d0u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x54c5cbu; recomp_jump(c, 0x54c5d0u); return;
}
__attribute__((noinline)) void fn_0054c5d0(X86 *RECOMP_CTX c) {
    {   /* 0054c5d0 ADD ESP,0x4 */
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
    c->eip = 0x54c5d0u; recomp_jump(c, 0x54c5d3u); return;
}
__attribute__((noinline)) void fn_0054c5d3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0054c5d3 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0054c5d6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x54c5d8u; recomp_jump(c, 0x54c5deu); return; }  /* 0054c5d8 JNE 0x54c5de */
    c->eip = 0x54c5d8u; recomp_jump(c, 0x54c5dau); return;
}
__attribute__((noinline)) void fn_0054c5da(X86 *RECOMP_CTX c) {
    {   /* 0054c5da XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x54c5dcu; recomp_jump(c, 0x54c5e3u); return;  /* 0054c5dc JMP 0x54c5e3 */
}
__attribute__((noinline)) void fn_0054c5de(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0054c5de MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0054c5e1 SUB EAX,ECX */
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
    c->eip = 0x54c5e1u; recomp_jump(c, 0x54c5e3u); return;
}
__attribute__((noinline)) void fn_0054c5e3(X86 *RECOMP_CTX c) {
    {   /* 0054c5e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054c5e4 MOV ECX,ESI */
    {   /* 0054c5e6 CALL 0x54c1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c5ebu);
        recomp_call(c, 0x54c1b0u);
    }
    c->eip = 0x54c5e6u; recomp_jump(c, 0x54c5ebu); return;
}
__attribute__((noinline)) void fn_0054c5eb(X86 *RECOMP_CTX c) {
    {   /* 0054c5eb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x54c5edu; recomp_jump(c, 0x54c605u); return; }  /* 0054c5ed JE 0x54c605 */
    c->eip = 0x54c5edu; recomp_jump(c, 0x54c5efu); return;
}
__attribute__((noinline)) void fn_0054c5ef(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 0054c5ef MOV EDX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0054c5f2 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[1] = rd32((c->r[7] + 0x4u));  /* 0054c5f5 MOV ECX,dword ptr [EDI + 0x4] */
    {   /* 0054c5f8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c5f9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c5fa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0054c5fb MOV ECX,ESI */
    {   /* 0054c5fd CALL 0x54bfb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c602u);
        recomp_call(c, 0x54bfb0u);
    }
    c->eip = 0x54c5fdu; recomp_jump(c, 0x54c602u); return;
}
__attribute__((noinline)) void fn_0054c602(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[0]));  /* 0054c602 MOV dword ptr [ESI + 0x8],EAX */
    c->eip = 0x54c602u; recomp_jump(c, 0x54c605u); return;
}
__attribute__((noinline)) void fn_0054c605(X86 *RECOMP_CTX c) {
    {   /* 0054c605 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0054c606 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x54c606u; recomp_jump(c, 0x54c607u); return;
}
__attribute__((noinline)) void fn_0054c607(X86 *RECOMP_CTX c) {
    {   /* 0054c607 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 0054c608 MOV EAX,ESI */
    {   /* 0054c60a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0054c60b RET 0x4 */
}
__attribute__((noinline)) void fn_0054c610(X86 *RECOMP_CTX c) {
    {   /* 0054c610 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0054c611 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0054c615 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0054c616 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0054c61a CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54c61cu; recomp_jump(c, 0x54c62eu); return; }  /* 0054c61c JE 0x54c62e */
    c->eip = 0x54c61cu; recomp_jump(c, 0x54c61eu); return;
}
__attribute__((noinline)) void fn_0054c61e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0054c61e MOV EDI,EDI */
    c->eip = 0x54c61eu; recomp_jump(c, 0x54c620u); return;
}
__attribute__((noinline)) void fn_0054c620(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054c620 MOV ECX,ESI */
    {   /* 0054c622 CALL 0x54bf30 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c627u);
        recomp_call(c, 0x54bf30u);
    }
    c->eip = 0x54c622u; recomp_jump(c, 0x54c627u); return;
}
__attribute__((noinline)) void fn_0054c627(X86 *RECOMP_CTX c) {
    {   /* 0054c627 ADD ESI,0x20 */
        uint32_t a_ = c->r[6], b_ = 0x20u;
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
    {   /* 0054c62a CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54c62cu; recomp_jump(c, 0x54c620u); return; }  /* 0054c62c JNE 0x54c620 */
    c->eip = 0x54c62cu; recomp_jump(c, 0x54c62eu); return;
}
__attribute__((noinline)) void fn_0054c62e(X86 *RECOMP_CTX c) {
    {   /* 0054c62e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054c62f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0054c630 RET 0x8 */
}
__attribute__((noinline)) void fn_0054c640(X86 *RECOMP_CTX c) {
    {   /* 0054c640 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 0054c641 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 0054c645 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 0054c646 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 0054c64a CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x54c64cu; recomp_jump(c, 0x54c65eu); return; }  /* 0054c64c JE 0x54c65e */
    c->eip = 0x54c64cu; recomp_jump(c, 0x54c64eu); return;
}
__attribute__((noinline)) void fn_0054c64e(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[7];  /* 0054c64e MOV EDI,EDI */
    c->eip = 0x54c64eu; recomp_jump(c, 0x54c650u); return;
}
__attribute__((noinline)) void fn_0054c650(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0054c650 MOV ECX,ESI */
    {   /* 0054c652 CALL 0x54bf60 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c657u);
        recomp_call(c, 0x54bf60u);
    }
    c->eip = 0x54c652u; recomp_jump(c, 0x54c657u); return;
}
__attribute__((noinline)) void fn_0054c657(X86 *RECOMP_CTX c) {
    {   /* 0054c657 ADD ESI,0x2c */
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
    {   /* 0054c65a CMP ESI,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x54c65cu; recomp_jump(c, 0x54c650u); return; }  /* 0054c65c JNE 0x54c650 */
    c->eip = 0x54c65cu; recomp_jump(c, 0x54c65eu); return;
}
__attribute__((noinline)) void fn_0054c65e(X86 *RECOMP_CTX c) {
    {   /* 0054c65e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0054c65f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0054c660 RET 0x8 */
}
__attribute__((noinline)) void fn_0054c670(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0054c670 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0054c674 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c675 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0054c676 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0054c677 MOV ESI,ECX */
    c->r[1] = rd32(c->r[0]);  /* 0054c679 MOV ECX,dword ptr [EAX] */
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 0054c67b MOV dword ptr [ESI],ECX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 0054c67d MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 0054c680 MOV dword ptr [ESI + 0x4],EDX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0054c683 MOV ECX,dword ptr [EAX + 0x8] */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[1]));  /* 0054c686 MOV dword ptr [ESI + 0x8],ECX */
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 0054c689 MOV EDX,dword ptr [EAX + 0xc] */
    c->r[3] = c->r[0];  /* 0054c68c MOV EBX,EAX */
    {   /* 0054c68e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0xcu), (uint32_t)(c->r[2]));  /* 0054c68f MOV dword ptr [ESI + 0xc],EDX */
    c->r[7] = (c->r[6] + 0x10u);  /* 0054c692 LEA EDI,dword ptr [ESI + 0x10] */
    {   /* 0054c695 SUB EBX,ESI */
        uint32_t a_ = c->r[3], b_ = c->r[6];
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
    c->r[5] = 0x3u;  /* 0054c697 MOV EBP,0x3 */
    c->r[4] = c->r[4];  /* 0054c69c LEA ESP,dword ptr [ESP] */
    c->eip = 0x54c69cu; recomp_jump(c, 0x54c6a0u); return;
}
__attribute__((noinline)) void fn_0054c6a0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[3] + c->r[7]);  /* 0054c6a0 LEA EAX,dword ptr [EBX + EDI*0x1] */
    {   /* 0054c6a3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0054c6a4 MOV ECX,EDI */
    {   /* 0054c6a6 CALL 0x54c4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x54c6abu);
        recomp_call(c, 0x54c4e0u);
    }
    c->eip = 0x54c6a6u; recomp_jump(c, 0x54c6abu); return;
}
bool unit_0054c2fb(X86* c, uint32_t va) {
    switch (va) {
    case 0x54c2fb: fn_0054c2fb(c); return true;
    case 0x54c308: fn_0054c308(c); return true;
    case 0x54c30d: fn_0054c30d(c); return true;
    case 0x54c314: fn_0054c314(c); return true;
    case 0x54c31a: fn_0054c31a(c); return true;
    case 0x54c340: fn_0054c340(c); return true;
    case 0x54c346: fn_0054c346(c); return true;
    case 0x54c370: fn_0054c370(c); return true;
    case 0x54c380: fn_0054c380(c); return true;
    case 0x54c38b: fn_0054c38b(c); return true;
    case 0x54c3a2: fn_0054c3a2(c); return true;
    case 0x54c3a9: fn_0054c3a9(c); return true;
    case 0x54c3af: fn_0054c3af(c); return true;
    case 0x54c3b2: fn_0054c3b2(c); return true;
    case 0x54c3c4: fn_0054c3c4(c); return true;
    case 0x54c3cb: fn_0054c3cb(c); return true;
    case 0x54c3cf: fn_0054c3cf(c); return true;
    case 0x54c3e2: fn_0054c3e2(c); return true;
    case 0x54c3e6: fn_0054c3e6(c); return true;
    case 0x54c3f1: fn_0054c3f1(c); return true;
    case 0x54c3fb: fn_0054c3fb(c); return true;
    case 0x54c410: fn_0054c410(c); return true;
    case 0x54c438: fn_0054c438(c); return true;
    case 0x54c43c: fn_0054c43c(c); return true;
    case 0x54c440: fn_0054c440(c); return true;
    case 0x54c453: fn_0054c453(c); return true;
    case 0x54c457: fn_0054c457(c); return true;
    case 0x54c45e: fn_0054c45e(c); return true;
    case 0x54c470: fn_0054c470(c); return true;
    case 0x54c484: fn_0054c484(c); return true;
    case 0x54c493: fn_0054c493(c); return true;
    case 0x54c497: fn_0054c497(c); return true;
    case 0x54c49d: fn_0054c49d(c); return true;
    case 0x54c4a0: fn_0054c4a0(c); return true;
    case 0x54c4a7: fn_0054c4a7(c); return true;
    case 0x54c4af: fn_0054c4af(c); return true;
    case 0x54c4b3: fn_0054c4b3(c); return true;
    case 0x54c4c6: fn_0054c4c6(c); return true;
    case 0x54c4c9: fn_0054c4c9(c); return true;
    case 0x54c4cb: fn_0054c4cb(c); return true;
    case 0x54c4e0: fn_0054c4e0(c); return true;
    case 0x54c4f0: fn_0054c4f0(c); return true;
    case 0x54c4fb: fn_0054c4fb(c); return true;
    case 0x54c504: fn_0054c504(c); return true;
    case 0x54c50b: fn_0054c50b(c); return true;
    case 0x54c511: fn_0054c511(c); return true;
    case 0x54c514: fn_0054c514(c); return true;
    case 0x54c526: fn_0054c526(c); return true;
    case 0x54c52d: fn_0054c52d(c); return true;
    case 0x54c531: fn_0054c531(c); return true;
    case 0x54c536: fn_0054c536(c); return true;
    case 0x54c53a: fn_0054c53a(c); return true;
    case 0x54c544: fn_0054c544(c); return true;
    case 0x54c54e: fn_0054c54e(c); return true;
    case 0x54c561: fn_0054c561(c); return true;
    case 0x54c577: fn_0054c577(c); return true;
    case 0x54c57b: fn_0054c57b(c); return true;
    case 0x54c57f: fn_0054c57f(c); return true;
    case 0x54c584: fn_0054c584(c); return true;
    case 0x54c588: fn_0054c588(c); return true;
    case 0x54c58c: fn_0054c58c(c); return true;
    case 0x54c590: fn_0054c590(c); return true;
    case 0x54c595: fn_0054c595(c); return true;
    case 0x54c5a7: fn_0054c5a7(c); return true;
    case 0x54c5ba: fn_0054c5ba(c); return true;
    case 0x54c5c6: fn_0054c5c6(c); return true;
    case 0x54c5ca: fn_0054c5ca(c); return true;
    case 0x54c5d0: fn_0054c5d0(c); return true;
    case 0x54c5d3: fn_0054c5d3(c); return true;
    case 0x54c5da: fn_0054c5da(c); return true;
    case 0x54c5de: fn_0054c5de(c); return true;
    case 0x54c5e3: fn_0054c5e3(c); return true;
    case 0x54c5eb: fn_0054c5eb(c); return true;
    case 0x54c5ef: fn_0054c5ef(c); return true;
    case 0x54c602: fn_0054c602(c); return true;
    case 0x54c605: fn_0054c605(c); return true;
    case 0x54c607: fn_0054c607(c); return true;
    case 0x54c610: fn_0054c610(c); return true;
    case 0x54c61e: fn_0054c61e(c); return true;
    case 0x54c620: fn_0054c620(c); return true;
    case 0x54c627: fn_0054c627(c); return true;
    case 0x54c62e: fn_0054c62e(c); return true;
    case 0x54c640: fn_0054c640(c); return true;
    case 0x54c64e: fn_0054c64e(c); return true;
    case 0x54c650: fn_0054c650(c); return true;
    case 0x54c657: fn_0054c657(c); return true;
    case 0x54c65e: fn_0054c65e(c); return true;
    case 0x54c670: fn_0054c670(c); return true;
    case 0x54c6a0: fn_0054c6a0(c); return true;
    default: return false;
    }
}
