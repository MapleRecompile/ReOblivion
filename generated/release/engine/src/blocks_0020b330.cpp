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
__attribute__((noinline)) void fn_0060b330(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0060b330 MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 0060b333 PUSH 0x602a40 */
        uint32_t v_ = 0x602a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0060b338 MOV EDI,EAX */
    {   /* 0060b33a CALL 0x4e4c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b33fu);
        recomp_call(c, 0x4e4c90u);
    }
    c->eip = 0x60b33au; recomp_jump(c, 0x60b33fu); return;
}
__attribute__((noinline)) void fn_0060b33f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060b33f MOV ECX,ESI */
    {   /* 0060b341 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b346u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60b341u; recomp_jump(c, 0x60b346u); return;
}
__attribute__((noinline)) void fn_0060b346(X86 *RECOMP_CTX c) {
    {   /* 0060b346 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b348u; recomp_jump(c, 0x60b3a8u); return; }  /* 0060b348 JE 0x60b3a8 */
    c->eip = 0x60b348u; recomp_jump(c, 0x60b34au); return;
}
__attribute__((noinline)) void fn_0060b34a(X86 *RECOMP_CTX c) {
    {   /* 0060b34a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[6] + 0x28u));  /* 0060b34b MOV EBX,dword ptr [ESI + 0x28] */
    c->r[1] = c->r[6];  /* 0060b34e MOV ECX,ESI */
    {   /* 0060b350 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b355u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60b350u; recomp_jump(c, 0x60b355u); return;
}
__attribute__((noinline)) void fn_0060b355(X86 *RECOMP_CTX c) {
    {   /* 0060b355 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0060b356 MOV ECX,EBX */
    {   /* 0060b358 CALL 0x55dc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b35du);
        recomp_call(c, 0x55dc60u);
    }
    c->eip = 0x60b358u; recomp_jump(c, 0x60b35du); return;
}
__attribute__((noinline)) void fn_0060b35d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060b35d MOV ECX,ESI */
    {   /* 0060b35f CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b364u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60b35fu; recomp_jump(c, 0x60b364u); return;
}
__attribute__((noinline)) void fn_0060b364(X86 *RECOMP_CTX c) {
    {   /* 0060b364 CMP EAX,EDI */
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
    {   /* 0060b366 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x60b367u; recomp_jump(c, 0x60b3a8u); return; }  /* 0060b367 JE 0x60b3a8 */
    c->eip = 0x60b367u; recomp_jump(c, 0x60b369u); return;
}
__attribute__((noinline)) void fn_0060b369(X86 *RECOMP_CTX c) {
    {   /* 0060b369 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060b36a MOV ECX,ESI */
    {   /* 0060b36c CALL 0x604260 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b371u);
        recomp_call(c, 0x604260u);
    }
    c->eip = 0x60b36cu; recomp_jump(c, 0x60b371u); return;
}
__attribute__((noinline)) void fn_0060b371(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060b371 MOV ECX,EAX */
    {   /* 0060b373 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b375u; recomp_jump(c, 0x60b3a8u); return; }  /* 0060b375 JE 0x60b3a8 */
    c->eip = 0x60b375u; recomp_jump(c, 0x60b377u); return;
}
__attribute__((noinline)) void fn_0060b377(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0060b377 MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[2]));  /* 0060b37a MOV dword ptr [ESP + 0x8],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 0060b37e FILD dword ptr [ESP + 0x8] */
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0060b382 FLD float ptr [0x9f0cd8] */
    {   /* 0060b388 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060b38a FNSTSW AX */
    {   /* 0060b38c TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x60b38fu; recomp_jump(c, 0x60b3a8u); return; }  /* 0060b38f JNP 0x60b3a8 */
    c->eip = 0x60b38fu; recomp_jump(c, 0x60b391u); return;
}
__attribute__((noinline)) void fn_0060b391(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadcb58u);  /* 0060b391 MOV EAX,dword ptr [0xadcb58] */
    {   /* 0060b396 ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0060b398 MOV dword ptr [ECX + 0x4],EDX */
    c->r[1] = rd32((c->r[6] + 0x40u));  /* 0060b39b MOV ECX,dword ptr [ESI + 0x40] */
    {   /* 0060b39e PUSH 0x602a40 */
        uint32_t v_ = 0x602a40u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b3a3 CALL 0x4e4c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b3a8u);
        recomp_call(c, 0x4e4c90u);
    }
    c->eip = 0x60b3a3u; recomp_jump(c, 0x60b3a8u); return;
}
__attribute__((noinline)) void fn_0060b3a8(X86 *RECOMP_CTX c) {
    {   /* 0060b3a8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x60b3a8u; recomp_jump(c, 0x60b3a9u); return;
}
__attribute__((noinline)) void fn_0060b3a9(X86 *RECOMP_CTX c) {
    {   /* 0060b3a9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060b3aa POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060b3ab RET */
}
__attribute__((noinline)) void fn_0060b3b0(X86 *RECOMP_CTX c) {
    {   /* 0060b3b0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b3b1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 0060b3b2 MOV ESI,dword ptr [ESP + 0xc] */
    c->r[5] = c->r[1];  /* 0060b3b6 MOV EBP,ECX */
    c->r[0] = rd32((c->r[5] + 0x40u));  /* 0060b3b8 MOV EAX,dword ptr [EBP + 0x40] */
    {   /* 0060b3bb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b3bc XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060b3be TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b3c0u; recomp_jump(c, 0x60b3dcu); return; }  /* 0060b3c0 JE 0x60b3dc */
    c->eip = 0x60b3c0u; recomp_jump(c, 0x60b3c2u); return;
}
__attribute__((noinline)) void fn_0060b3c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0060b3c2 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0060b3c5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60b3c7u; recomp_jump(c, 0x60b3ceu); return; }  /* 0060b3c7 JNE 0x60b3ce */
    c->eip = 0x60b3c7u; recomp_jump(c, 0x60b3c9u); return;
}
__attribute__((noinline)) void fn_0060b3c9(X86 *RECOMP_CTX c) {
    {   /* 0060b3c9 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x60b3ccu; recomp_jump(c, 0x60b3dcu); return; }  /* 0060b3cc JE 0x60b3dc */
    c->eip = 0x60b3ccu; recomp_jump(c, 0x60b3ceu); return;
}
__attribute__((noinline)) void fn_0060b3ce(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[0]);  /* 0060b3ce MOV EDI,dword ptr [EAX] */
    {   /* 0060b3d0 CMP dword ptr [EDI],ESI */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x60b3d2u; recomp_jump(c, 0x60b3dcu); return; }  /* 0060b3d2 JE 0x60b3dc */
    c->eip = 0x60b3d2u; recomp_jump(c, 0x60b3d4u); return;
}
__attribute__((noinline)) void fn_0060b3d4(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0060b3d4 MOV EAX,ECX */
    {   /* 0060b3d6 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060b3d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60b3dau; recomp_jump(c, 0x60b3c2u); return; }  /* 0060b3da JNE 0x60b3c2 */
    c->eip = 0x60b3dau; recomp_jump(c, 0x60b3dcu); return;
}
__attribute__((noinline)) void fn_0060b3dc(X86 *RECOMP_CTX c) {
    {   /* 0060b3dc PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[6] + 0x58u));  /* 0060b3dd MOV EBX,dword ptr [ESI + 0x58] */
    {   /* 0060b3e0 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b3e2u; recomp_jump(c, 0x60b5c0u); return; }  /* 0060b3e2 JE 0x60b5c0 */
    c->eip = 0x60b3e2u; recomp_jump(c, 0x60b3e8u); return;
}
__attribute__((noinline)) void fn_0060b3e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x3cu));  /* 0060b3e8 MOV EAX,dword ptr [EBP + 0x3c] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0060b3eb MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060b3ee MOV EDX,dword ptr [ECX] */
    {   /* 0060b3f0 CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x60b3f3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60b3f0u; recomp_jump(c, 0x60b3f3u); return;
}
__attribute__((noinline)) void fn_0060b3f3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0060b3f3 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0060b3f5 MOV ECX,EBX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0060b3f7 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 0060b3fb CALL dword ptr [EDX + 0x8] */
        uint32_t t_ = rd32((c->r[2] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x60b3feu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60b3fbu; recomp_jump(c, 0x60b3feu); return;
}
__attribute__((noinline)) void fn_0060b3fe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0060b3fe MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 0060b402 CMP EAX,ECX */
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
    if (!c->eflags_zf) { c->eip = 0x60b404u; recomp_jump(c, 0x60b5b3u); return; }  /* 0060b404 JNE 0x60b5b3 */
    c->eip = 0x60b404u; recomp_jump(c, 0x60b40au); return;
}
__attribute__((noinline)) void fn_0060b40a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060b40a MOV EAX,dword ptr [ESI] */
    {   /* 0060b40c PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060b40e MOV ECX,ESI */
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0060b410 MOV BL,0x1 */
    {   /* 0060b412 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x60b418u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60b412u; recomp_jump(c, 0x60b418u); return;
}
__attribute__((noinline)) void fn_0060b418(X86 *RECOMP_CTX c) {
    {   /* 0060b418 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60b41au; recomp_jump(c, 0x60b41eu); return; }  /* 0060b41a JNE 0x60b41e */
    c->eip = 0x60b41au; recomp_jump(c, 0x60b41cu); return;
}
__attribute__((noinline)) void fn_0060b41c(X86 *RECOMP_CTX c) {
    {   /* 0060b41c XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60b41cu; recomp_jump(c, 0x60b41eu); return;
}
__attribute__((noinline)) void fn_0060b41e(X86 *RECOMP_CTX c) {
    {   /* 0060b41e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0060b420 MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x60b428u; recomp_jump(c, 0x60b5c7u); return; }  /* 0060b428 JE 0x60b5c7 */
    c->eip = 0x60b428u; recomp_jump(c, 0x60b42eu); return;
}
__attribute__((noinline)) void fn_0060b42e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[7] + 0x8u))) & 0xffu);  /* 0060b42e MOV AL,byte ptr [EDI + 0x8] */
    {   /* 0060b431 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60b433u; recomp_jump(c, 0x60b5c7u); return; }  /* 0060b433 JNE 0x60b5c7 */
    c->eip = 0x60b433u; recomp_jump(c, 0x60b439u); return;
}
__attribute__((noinline)) void fn_0060b439(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x70u));  /* 0060b439 MOV EAX,dword ptr [EBP + 0x70] */
    {   /* 0060b43c CMP EAX,0x4 */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x60b43fu; recomp_jump(c, 0x60b49bu); return; }  /* 0060b43f JA 0x60b49b */
    c->eip = 0x60b43fu; recomp_jump(c, 0x60b441u); return;
}
__attribute__((noinline)) void fn_0060b441(X86 *RECOMP_CTX c) {
    {   /* 0060b441 JMP dword ptr [EAX*0x4 + 0x60b5e0] */
        uint32_t t_ = rd32((c->r[0] * 4u + 0x60b5e0u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0060b448(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0060b448 MOV ECX,EBP */
    {   /* 0060b44a CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b44fu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60b44au; recomp_jump(c, 0x60b44fu); return;
}
__attribute__((noinline)) void fn_0060b44f(X86 *RECOMP_CTX c) {
    {   /* 0060b44f CMP ESI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x60b451u; recomp_jump(c, 0x60b45du); return; }  /* 0060b451 JNE 0x60b45d */
    c->eip = 0x60b451u; recomp_jump(c, 0x60b453u); return;
}
__attribute__((noinline)) void fn_0060b453(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0x42c80000u));  /* 0060b453 MOV dword ptr [ESP + 0x14],0x42c80000 */
    c->eip = 0x60b45bu; recomp_jump(c, 0x60b49bu); return;  /* 0060b45b JMP 0x60b49b */
}
__attribute__((noinline)) void fn_0060b45d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x3cu));  /* 0060b45d MOV ECX,dword ptr [EBP + 0x3c] */
    {   /* 0060b460 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b462 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b463 CALL 0x4d2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b468u);
        recomp_call(c, 0x4d2150u);
    }
    c->eip = 0x60b463u; recomp_jump(c, 0x60b468u); return;
}
__attribute__((noinline)) void fn_0060b468(X86 *RECOMP_CTX c) {
    c->eip = 0x60b468u; recomp_jump(c, 0x60b497u); return;  /* 0060b468 JMP 0x60b497 */
}
__attribute__((noinline)) void fn_0060b46a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x3cu));  /* 0060b46a MOV ECX,dword ptr [EBP + 0x3c] */
    {   /* 0060b46d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b46f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b471 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b473 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b474 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b476 CALL 0x5dfa00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b47bu);
        recomp_call(c, 0x5dfa00u);
    }
    c->eip = 0x60b476u; recomp_jump(c, 0x60b47bu); return;
}
__attribute__((noinline)) void fn_0060b47b(X86 *RECOMP_CTX c) {
    {   /* 0060b47b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[5] + 0x3cu));  /* 0060b47d MOV ECX,dword ptr [EBP + 0x3c] */
    {   /* 0060b480 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b482 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x60b483u; recomp_jump(c, 0x60b48cu); return; }  /* 0060b483 JE 0x60b48c */
    c->eip = 0x60b483u; recomp_jump(c, 0x60b485u); return;
}
__attribute__((noinline)) void fn_0060b485(X86 *RECOMP_CTX c) {
    {   /* 0060b485 CALL 0x4d2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b48au);
        recomp_call(c, 0x4d2150u);
    }
    c->eip = 0x60b485u; recomp_jump(c, 0x60b48au); return;
}
__attribute__((noinline)) void fn_0060b48a(X86 *RECOMP_CTX c) {
    c->eip = 0x60b48au; recomp_jump(c, 0x60b497u); return;  /* 0060b48a JMP 0x60b497 */
}
__attribute__((noinline)) void fn_0060b48c(X86 *RECOMP_CTX c) {
    {   /* 0060b48c CALL 0x4d2150 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b491u);
        recomp_call(c, 0x4d2150u);
    }
    c->eip = 0x60b48cu; recomp_jump(c, 0x60b491u); return;
}
__attribute__((noinline)) void fn_0060b491(X86 *RECOMP_CTX c) {
    {   /* 0060b491 FADD float ptr [0x9fb160] */
        double v_ = (double)rdf32(0x9fb160u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x60b491u; recomp_jump(c, 0x60b497u); return;
}
__attribute__((noinline)) void fn_0060b497(X86 *RECOMP_CTX c) {
    {   /* 0060b497 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x60b497u; recomp_jump(c, 0x60b49bu); return;
}
__attribute__((noinline)) void fn_0060b49b(X86 *RECOMP_CTX c) {
    {   /* 0060b49b TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60b49du; recomp_jump(c, 0x60b4bau); return; }  /* 0060b49d JNE 0x60b4ba */
    c->eip = 0x60b49du; recomp_jump(c, 0x60b49fu); return;
}
__attribute__((noinline)) void fn_0060b49f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0060b49f MOV ECX,EBP */
    {   /* 0060b4a1 CALL 0x603820 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b4a6u);
        recomp_call(c, 0x603820u);
    }
    c->eip = 0x60b4a1u; recomp_jump(c, 0x60b4a6u); return;
}
__attribute__((noinline)) void fn_0060b4a6(X86 *RECOMP_CTX c) {
    {   /* 0060b4a6 FCOMP float ptr [ESP + 0x14] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x14u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060b4aa FNSTSW AX */
    {   /* 0060b4ac TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60b4afu; recomp_jump(c, 0x60b4bau); return; }  /* 0060b4af JP 0x60b4ba */
    c->eip = 0x60b4afu; recomp_jump(c, 0x60b4b1u); return;
}
__attribute__((noinline)) void fn_0060b4b1(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x4u), (uint32_t)(0xffffffffu));  /* 0060b4b1 MOV dword ptr [EDI + 0x4],0xffffffff */
    c->eip = 0x60b4b8u; recomp_jump(c, 0x60b537u); return;  /* 0060b4b8 JMP 0x60b537 */
}
__attribute__((noinline)) void fn_0060b4ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0060b4ba MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 0060b4be MOV EDX,dword ptr [EDI + 0xc] */
    {   /* 0060b4c1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[5] + 0x3cu));  /* 0060b4c2 MOV ECX,dword ptr [EBP + 0x3c] */
    {   /* 0060b4c5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b4c6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b4c8 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b4cdu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x60b4c8u; recomp_jump(c, 0x60b4cdu); return;
}
__attribute__((noinline)) void fn_0060b4cd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060b4cd MOV ECX,EAX */
    {   /* 0060b4cf CALL 0x50f3e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b4d4u);
        recomp_call(c, 0x50f3e0u);
    }
    c->eip = 0x60b4cfu; recomp_jump(c, 0x60b4d4u); return;
}
__attribute__((noinline)) void fn_0060b4d4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0060b4d4 MOV dword ptr [ESP + 0x1c],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x1cu)));  /* 0060b4d8 FILD dword ptr [ESP + 0x1c] */
    c->r[0] = rd32(c->r[6]);  /* 0060b4dc MOV EAX,dword ptr [ESI] */
    {   /* 0060b4de PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060b4df MOV ECX,ESI */
    {   /* 0060b4e1 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060b4e4 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b4e6 CALL dword ptr [EAX + 0x284] */
        uint32_t t_ = rd32((c->r[0] + 0x284u));
        c->r[4] -= 4; wr32(c->r[4], 0x60b4ecu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60b4e6u; recomp_jump(c, 0x60b4ecu); return;
}
__attribute__((noinline)) void fn_0060b4ec(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0060b4ec MOV dword ptr [ESP + 0x20],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0060b4f0 FILD dword ptr [ESP + 0x20] */
    {   /* 0060b4f4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060b4f5 MOV ECX,ESI */
    {   /* 0060b4f7 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060b4fa PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b4fc CALL 0x5dec10 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b501u);
        recomp_call(c, 0x5dec10u);
    }
    c->eip = 0x60b4fcu; recomp_jump(c, 0x60b501u); return;
}
__attribute__((noinline)) void fn_0060b501(X86 *RECOMP_CTX c) {
    {   /* 0060b501 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b502 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060b505 CALL 0x53c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b50au);
        recomp_call(c, 0x53c080u);
    }
    c->eip = 0x60b505u; recomp_jump(c, 0x60b50au); return;
}
__attribute__((noinline)) void fn_0060b50a(X86 *RECOMP_CTX c) {
    {   /* 0060b50a ADD ESP,0x14 */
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
    {   /* 0060b50d CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b512u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x60b50du; recomp_jump(c, 0x60b512u); return;
}
__attribute__((noinline)) void fn_0060b512(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0060b512 MOV dword ptr [ESP + 0x14],EAX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0060b516 MOV dword ptr [EDI + 0x4],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0060b519 MOV AL,byte ptr [ESP + 0x18] */
    {   /* 0060b51d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b51fu; recomp_jump(c, 0x60b537u); return; }  /* 0060b51f JE 0x60b537 */
    c->eip = 0x60b51fu; recomp_jump(c, 0x60b521u); return;
}
__attribute__((noinline)) void fn_0060b521(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x14u)));  /* 0060b521 FILD dword ptr [ESP + 0x14] */
    wr8((c->r[7] + 0x8u), (uint8_t)(0x0u));  /* 0060b525 MOV byte ptr [EDI + 0x8],0x0 */
    {   /* 0060b529 FMUL float ptr [0xadd1d0] */
        double v_ = (double)rdf32(0xadd1d0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0060b52f CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b534u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x60b52fu; recomp_jump(c, 0x60b534u); return;
}
__attribute__((noinline)) void fn_0060b534(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0060b534 MOV dword ptr [EDI + 0x4],EAX */
    c->eip = 0x60b534u; recomp_jump(c, 0x60b537u); return;
}
__attribute__((noinline)) void fn_0060b537(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0060b537 MOV ECX,EBP */
    {   /* 0060b539 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b53eu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60b539u; recomp_jump(c, 0x60b53eu); return;
}
__attribute__((noinline)) void fn_0060b53e(X86 *RECOMP_CTX c) {
    {   /* 0060b53e CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x60b540u; recomp_jump(c, 0x60b5c7u); return; }  /* 0060b540 JNE 0x60b5c7 */
    c->eip = 0x60b540u; recomp_jump(c, 0x60b546u); return;
}
__attribute__((noinline)) void fn_0060b546(X86 *RECOMP_CTX c) {
    {   /* 0060b546 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b548 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b54a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0060b54b MOV ECX,0xae4c60 */
    {   /* 0060b550 CALL 0x65ff80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b555u);
        recomp_call(c, 0x65ff80u);
    }
    c->eip = 0x60b550u; recomp_jump(c, 0x60b555u); return;
}
__attribute__((noinline)) void fn_0060b555(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0060b555 MOV ESI,EAX */
    {   /* 0060b557 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b559u; recomp_jump(c, 0x60b5c7u); return; }  /* 0060b559 JE 0x60b5c7 */
    c->eip = 0x60b559u; recomp_jump(c, 0x60b55bu); return;
}
__attribute__((noinline)) void fn_0060b55b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060b55b MOV ECX,ESI */
    {   /* 0060b55d CALL 0x4ae8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b562u);
        recomp_call(c, 0x4ae8e0u);
    }
    c->eip = 0x60b55du; recomp_jump(c, 0x60b562u); return;
}
__attribute__((noinline)) void fn_0060b562(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060b562 MOV ECX,ESI */
    c->r[7] = c->r[0];  /* 0060b564 MOV EDI,EAX */
    {   /* 0060b566 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b56bu);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x60b566u; recomp_jump(c, 0x60b56bu); return;
}
__attribute__((noinline)) void fn_0060b56b(X86 *RECOMP_CTX c) {
    {   /* 0060b56b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b56c CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b571u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60b56cu; recomp_jump(c, 0x60b571u); return;
}
__attribute__((noinline)) void fn_0060b571(X86 *RECOMP_CTX c) {
    {   /* 0060b571 ADD ESP,0x4 */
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
    {   /* 0060b574 CMP EDI,0x2 */
        uint32_t a_ = c->r[7], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x60b577u; recomp_jump(c, 0x60b5c7u); return; }  /* 0060b577 JLE 0x60b5c7 */
    c->eip = 0x60b577u; recomp_jump(c, 0x60b579u); return;
}
__attribute__((noinline)) void fn_0060b579(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[5] + 0x40u));  /* 0060b579 MOV ESI,dword ptr [EBP + 0x40] */
    c->r[1] = c->r[6];  /* 0060b57c MOV ECX,ESI */
    {   /* 0060b57e CALL 0x4ae8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b583u);
        recomp_call(c, 0x4ae8e0u);
    }
    c->eip = 0x60b57eu; recomp_jump(c, 0x60b583u); return;
}
__attribute__((noinline)) void fn_0060b583(X86 *RECOMP_CTX c) {
    {   /* 0060b583 CMP EAX,0x1 */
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
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x60b586u; recomp_jump(c, 0x60b5c7u); return; }  /* 0060b586 JBE 0x60b5c7 */
    c->eip = 0x60b586u; recomp_jump(c, 0x60b588u); return;
}
__attribute__((noinline)) void fn_0060b588(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0060b588 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[1] = rd32(c->r[1]);  /* 0060b58b MOV ECX,dword ptr [ECX] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 0060b58d MOV EDX,dword ptr [ECX + 0x4] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 0060b590 MOV dword ptr [ESP + 0x18],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0060b594 FILD dword ptr [ESP + 0x18] */
    fpush(c, (double)rdf32(0x9f0cd8u));  /* 0060b598 FLD float ptr [0x9f0cd8] */
    {   /* 0060b59e FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060b5a0 FNSTSW AX */
    {   /* 0060b5a2 TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x60b5a5u; recomp_jump(c, 0x60b5c7u); return; }  /* 0060b5a5 JNP 0x60b5c7 */
    c->eip = 0x60b5a5u; recomp_jump(c, 0x60b5a7u); return;
}
__attribute__((noinline)) void fn_0060b5a7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadcb58u);  /* 0060b5a7 MOV EAX,dword ptr [0xadcb58] */
    {   /* 0060b5ac ADD EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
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
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0060b5ae MOV dword ptr [ECX + 0x4],EDX */
    c->eip = 0x60b5b1u; recomp_jump(c, 0x60b5c7u); return;  /* 0060b5b1 JMP 0x60b5c7 */
}
__attribute__((noinline)) void fn_0060b5b3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0060b5b3 MOV EAX,dword ptr [EDI + 0x4] */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0060b5b6 CDQ */
    {   /* 0060b5b7 SUB EAX,EDX */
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
    c->r[0] = sar32_f(c, c->r[0], 0x1u);  /* 0060b5b9 SAR EAX,0x1 */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 0060b5bb MOV dword ptr [EDI + 0x4],EAX */
    c->eip = 0x60b5beu; recomp_jump(c, 0x60b5c7u); return;  /* 0060b5be JMP 0x60b5c7 */
}
__attribute__((noinline)) void fn_0060b5c0(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x4u), (uint32_t)(0x0u));  /* 0060b5c0 MOV dword ptr [EDI + 0x4],0x0 */
    c->eip = 0x60b5c0u; recomp_jump(c, 0x60b5c7u); return;
}
__attribute__((noinline)) void fn_0060b5c7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x1cu))) & 0xffu);  /* 0060b5c7 MOV AL,byte ptr [ESP + 0x1c] */
    {   /* 0060b5cb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060b5cd POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x60b5ceu; recomp_jump(c, 0x60b5d7u); return; }  /* 0060b5ce JE 0x60b5d7 */
    c->eip = 0x60b5ceu; recomp_jump(c, 0x60b5d0u); return;
}
__attribute__((noinline)) void fn_0060b5d0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0060b5d0 MOV ECX,EBP */
    {   /* 0060b5d2 CALL 0x60b300 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b5d7u);
        recomp_call(c, 0x60b300u);
    }
    c->eip = 0x60b5d2u; recomp_jump(c, 0x60b5d7u); return;
}
__attribute__((noinline)) void fn_0060b5d7(X86 *RECOMP_CTX c) {
    {   /* 0060b5d7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060b5d8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060b5d9 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0060b5da RET 0xc */
}
__attribute__((noinline)) void fn_0060b600(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0060b600 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0060b606 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b608 PUSH 0x9845e8 */
        uint32_t v_ = 0x9845e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b60d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0060b60e MOV dword ptr FS:[0x0],ESP */
    {   /* 0060b615 SUB ESP,0x8 */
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
    {   /* 0060b618 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x1cu));  /* 0060b619 MOV EBP,dword ptr [ESP + 0x1c] */
    {   /* 0060b61d TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b61fu; recomp_jump(c, 0x60b86du); return; }  /* 0060b61f JE 0x60b86d */
    c->eip = 0x60b61fu; recomp_jump(c, 0x60b625u); return;
}
__attribute__((noinline)) void fn_0060b625(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae4154u);  /* 0060b625 MOV EAX,dword ptr [0xae4154] */
    {   /* 0060b62a CMP EAX,dword ptr [0xae41c0] */
        uint32_t a_ = c->r[0], b_ = rd32(0xae41c0u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060b630 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 0060b631 MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 0060b635 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x60b636u; recomp_jump(c, 0x60b6a8u); return; }  /* 0060b636 JLE 0x60b6a8 */
    c->eip = 0x60b636u; recomp_jump(c, 0x60b638u); return;
}
__attribute__((noinline)) void fn_0060b638(X86 *RECOMP_CTX c) {
    {   /* 0060b638 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b63au; recomp_jump(c, 0x60b6a8u); return; }  /* 0060b63a JE 0x60b6a8 */
    c->eip = 0x60b63au; recomp_jump(c, 0x60b63cu); return;
}
__attribute__((noinline)) void fn_0060b63c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0060b63c MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0060b640 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b642u; recomp_jump(c, 0x60b64du); return; }  /* 0060b642 JE 0x60b64d */
    c->eip = 0x60b642u; recomp_jump(c, 0x60b644u); return;
}
__attribute__((noinline)) void fn_0060b644(X86 *RECOMP_CTX c) {
    {   /* 0060b644 CALL 0x5d2400 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b649u);
        recomp_call(c, 0x5d2400u);
    }
    c->eip = 0x60b644u; recomp_jump(c, 0x60b649u); return;
}
__attribute__((noinline)) void fn_0060b649(X86 *RECOMP_CTX c) {
    {   /* 0060b649 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60b64bu; recomp_jump(c, 0x60b6a8u); return; }  /* 0060b64b JNE 0x60b6a8 */
    c->eip = 0x60b64bu; recomp_jump(c, 0x60b64du); return;
}
__attribute__((noinline)) void fn_0060b64d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060b64d MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 0060b653 MOV EDX,dword ptr [ECX] */
    {   /* 0060b655 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x60b65bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60b655u; recomp_jump(c, 0x60b65bu); return;
}
__attribute__((noinline)) void fn_0060b65b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0060b65b MOV EDI,EAX */
    c->r[0] = rd32(c->r[6]);  /* 0060b65d MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060b65f MOV ECX,ESI */
    {   /* 0060b661 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x60b667u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60b661u; recomp_jump(c, 0x60b667u); return;
}
__attribute__((noinline)) void fn_0060b667(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 0060b667 FLD float ptr [EAX + 0x8] */
    {   /* 0060b66a FSUB float ptr [EDI + 0x8] */
        double v_ = (double)rdf32((c->r[7] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0060b66d FLD float ptr [EAX + 0x4] */
    {   /* 0060b670 FSUB float ptr [EDI + 0x4] */
        double v_ = (double)rdf32((c->r[7] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 0060b673 FLD float ptr [EAX] */
    {   /* 0060b675 FSUB float ptr [EDI] */
        double v_ = (double)rdf32(c->r[7]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush_st(c, 0);  /* 0060b677 FLD ST0 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 0060b679 FMUL ST1 */
    fpush_st(c, 2);  /* 0060b67b FLD ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 3)));  /* 0060b67d FMUL ST3 */
    {   /* 0060b67f FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    fpush_st(c, 3);  /* 0060b681 FLD ST3 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 4)));  /* 0060b683 FMUL ST4 */
    {   /* 0060b685 FADDP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) + ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060b687 FSTP ST3 */
        fcopy(c, 3, 0);
        fdrop(c);
    }
    fdrop(c);  /* 0060b689 FSTP ST0 */
    fdrop(c);  /* 0060b68b FSTP ST0 */
    { const uint32_t left_ = rd32(0xae417cu);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xae417cu);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fxch(c, 1);  /* 0060b699 FXCH ST0,ST1 */
    {   /* 0060b69b FCOMPP */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060b69d FNSTSW AX */
    {   /* 0060b69f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b6a2u; recomp_jump(c, 0x60b86bu); return; }  /* 0060b6a2 JE 0x60b86b */
    c->eip = 0x60b6a2u; recomp_jump(c, 0x60b6a8u); return;
}
__attribute__((noinline)) void fn_0060b6a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0060b6a8 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0060b6ac PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b6ad PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b6ae PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b6b0 CALL 0x523c90 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b6b5u);
        recomp_call(c, 0x523c90u);
    }
    c->eip = 0x60b6b0u; recomp_jump(c, 0x60b6b5u); return;
}
__attribute__((noinline)) void fn_0060b6b5(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0060b6b5 MOV EBX,EAX */
    {   /* 0060b6b7 ADD ESP,0x8 */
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
    {   /* 0060b6ba TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b6bcu; recomp_jump(c, 0x60b86au); return; }  /* 0060b6bc JE 0x60b86a */
    c->eip = 0x60b6bcu; recomp_jump(c, 0x60b6c2u); return;
}
__attribute__((noinline)) void fn_0060b6c2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[5]);  /* 0060b6c2 MOV ECX,dword ptr [EBP] */
    {   /* 0060b6c5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b6c7u; recomp_jump(c, 0x60b72au); return; }  /* 0060b6c7 JE 0x60b72a */
    c->eip = 0x60b6c7u; recomp_jump(c, 0x60b6c9u); return;
}
__attribute__((noinline)) void fn_0060b6c9(X86 *RECOMP_CTX c) {
    {   /* 0060b6c9 CALL 0x69df60 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b6ceu);
        recomp_call(c, 0x69df60u);
    }
    c->eip = 0x60b6c9u; recomp_jump(c, 0x60b6ceu); return;
}
__attribute__((noinline)) void fn_0060b6ce(X86 *RECOMP_CTX c) {
    {   /* 0060b6ce TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b6d0u; recomp_jump(c, 0x60b6deu); return; }  /* 0060b6d0 JE 0x60b6de */
    c->eip = 0x60b6d0u; recomp_jump(c, 0x60b6d2u); return;
}
__attribute__((noinline)) void fn_0060b6d2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x38u))) & 0xffu);  /* 0060b6d2 MOV AL,byte ptr [ESP + 0x38] */
    {   /* 0060b6d6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b6d8u; recomp_jump(c, 0x60b86au); return; }  /* 0060b6d8 JE 0x60b86a */
    c->eip = 0x60b6d8u; recomp_jump(c, 0x60b6deu); return;
}
__attribute__((noinline)) void fn_0060b6de(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0060b6de MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060b6e1 MOV EDX,dword ptr [ECX] */
    c->r[7] = rd32(c->r[5]);  /* 0060b6e3 MOV EDI,dword ptr [EBP] */
    {   /* 0060b6e6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b6e8 CALL dword ptr [EDX + 0x338] */
        uint32_t t_ = rd32((c->r[2] + 0x338u));
        c->r[4] -= 4; wr32(c->r[4], 0x60b6eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60b6e8u; recomp_jump(c, 0x60b6eeu); return;
}
__attribute__((noinline)) void fn_0060b6ee(X86 *RECOMP_CTX c) {
    {   /* 0060b6ee CMP EDI,EAX */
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
    if (!c->eflags_zf) { c->eip = 0x60b6f0u; recomp_jump(c, 0x60b701u); return; }  /* 0060b6f0 JNE 0x60b701 */
    c->eip = 0x60b6f0u; recomp_jump(c, 0x60b6f2u); return;
}
__attribute__((noinline)) void fn_0060b6f2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0060b6f2 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0060b6f5 MOV EAX,dword ptr [ECX] */
    {   /* 0060b6f7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b6f9 CALL dword ptr [EAX + 0x340] */
        uint32_t t_ = rd32((c->r[0] + 0x340u));
        c->r[4] -= 4; wr32(c->r[4], 0x60b6ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60b6f9u; recomp_jump(c, 0x60b6ffu); return;
}
__attribute__((noinline)) void fn_0060b6ff(X86 *RECOMP_CTX c) {
    c->eip = 0x60b6ffu; recomp_jump(c, 0x60b72au); return;  /* 0060b6ff JMP 0x60b72a */
}
__attribute__((noinline)) void fn_0060b701(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0060b701 MOV ECX,EDI */
    {   /* 0060b703 CALL 0x69e080 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b708u);
        recomp_call(c, 0x69e080u);
    }
    c->eip = 0x60b703u; recomp_jump(c, 0x60b708u); return;
}
__attribute__((noinline)) void fn_0060b708(X86 *RECOMP_CTX c) {
    {   /* 0060b708 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60b70au; recomp_jump(c, 0x60b72au); return; }  /* 0060b70a JNE 0x60b72a */
    c->eip = 0x60b70au; recomp_jump(c, 0x60b70cu); return;
}
__attribute__((noinline)) void fn_0060b70c(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[5]);  /* 0060b70c MOV EDI,dword ptr [EBP] */
    {   /* 0060b70f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b711u; recomp_jump(c, 0x60b723u); return; }  /* 0060b711 JE 0x60b723 */
    c->eip = 0x60b711u; recomp_jump(c, 0x60b713u); return;
}
__attribute__((noinline)) void fn_0060b713(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0060b713 MOV ECX,EDI */
    {   /* 0060b715 CALL 0x69de60 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b71au);
        recomp_call(c, 0x69de60u);
    }
    c->eip = 0x60b715u; recomp_jump(c, 0x60b71au); return;
}
__attribute__((noinline)) void fn_0060b71a(X86 *RECOMP_CTX c) {
    {   /* 0060b71a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b71b CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b720u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60b71bu; recomp_jump(c, 0x60b720u); return;
}
__attribute__((noinline)) void fn_0060b720(X86 *RECOMP_CTX c) {
    {   /* 0060b720 ADD ESP,0x4 */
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
    c->eip = 0x60b720u; recomp_jump(c, 0x60b723u); return;
}
__attribute__((noinline)) void fn_0060b723(X86 *RECOMP_CTX c) {
    wr32(c->r[5], (uint32_t)(0x0u));  /* 0060b723 MOV dword ptr [EBP],0x0 */
    c->eip = 0x60b723u; recomp_jump(c, 0x60b72au); return;
}
__attribute__((noinline)) void fn_0060b72a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060b72a MOV ECX,ESI */
    {   /* 0060b72c CALL 0x5d2350 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b731u);
        recomp_call(c, 0x5d2350u);
    }
    c->eip = 0x60b72cu; recomp_jump(c, 0x60b731u); return;
}
__attribute__((noinline)) void fn_0060b731(X86 *RECOMP_CTX c) {
    {   /* 0060b731 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060b733 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x60b735u; recomp_jump(c, 0x60b801u); return; }  /* 0060b735 JE 0x60b801 */
    c->eip = 0x60b735u; recomp_jump(c, 0x60b73bu); return;
}
__attribute__((noinline)) void fn_0060b73b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060b73b MOV EDX,dword ptr [ESI] */
    {   /* 0060b73d PUSH 0xaafd74 */
        uint32_t v_ = 0xaafd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b742 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b747 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060b749 MOV ECX,ESI */
    {   /* 0060b74b CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x60b751u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60b74bu; recomp_jump(c, 0x60b751u); return;
}
__attribute__((noinline)) void fn_0060b751(X86 *RECOMP_CTX c) {
    {   /* 0060b751 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b752 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x60b757u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x60b752u; recomp_jump(c, 0x60b757u); return;
}
__attribute__((noinline)) void fn_0060b757(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0060b757 MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x48u));  /* 0060b759 MOV EAX,dword ptr [ESP + 0x48] */
    {   /* 0060b75d ADD ESP,0x14 */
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
    {   /* 0060b760 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x60b761u; recomp_jump(c, 0x60b776u); return; }  /* 0060b761 JE 0x60b776 */
    c->eip = 0x60b761u; recomp_jump(c, 0x60b763u); return;
}
__attribute__((noinline)) void fn_0060b763(X86 *RECOMP_CTX c) {
    {   /* 0060b763 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x60b764u; recomp_jump(c, 0x60b76fu); return; }  /* 0060b764 JE 0x60b76f */
    c->eip = 0x60b764u; recomp_jump(c, 0x60b766u); return;
}
__attribute__((noinline)) void fn_0060b766(X86 *RECOMP_CTX c) {
    {   /* 0060b766 SUB EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    if (!c->eflags_zf) { c->eip = 0x60b769u; recomp_jump(c, 0x60b86au); return; }  /* 0060b769 JNE 0x60b86a */
    c->eip = 0x60b769u; recomp_jump(c, 0x60b76fu); return;
}
__attribute__((noinline)) void fn_0060b76f(X86 *RECOMP_CTX c) {
    c->r[0] = 0x7u;  /* 0060b76f MOV EAX,0x7 */
    c->eip = 0x60b774u; recomp_jump(c, 0x60b79eu); return;  /* 0060b774 JMP 0x60b79e */
}
__attribute__((noinline)) void fn_0060b776(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060b776 MOV EAX,dword ptr [ESI] */
    {   /* 0060b778 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060b77a MOV ECX,ESI */
    {   /* 0060b77c CALL dword ptr [EAX + 0x198] */
        uint32_t t_ = rd32((c->r[0] + 0x198u));
        c->r[4] -= 4; wr32(c->r[4], 0x60b782u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60b77cu; recomp_jump(c, 0x60b782u); return;
}
__attribute__((noinline)) void fn_0060b782(X86 *RECOMP_CTX c) {
    {   /* 0060b782 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60b784u; recomp_jump(c, 0x60b799u); return; }  /* 0060b784 JNE 0x60b799 */
    c->eip = 0x60b784u; recomp_jump(c, 0x60b786u); return;
}
__attribute__((noinline)) void fn_0060b786(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060b786 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060b788 MOV ECX,ESI */
    {   /* 0060b78a CALL dword ptr [EDX + 0x1f8] */
        uint32_t t_ = rd32((c->r[2] + 0x1f8u));
        c->r[4] -= 4; wr32(c->r[4], 0x60b790u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60b78au; recomp_jump(c, 0x60b790u); return;
}
__attribute__((noinline)) void fn_0060b790(X86 *RECOMP_CTX c) {
    {   /* 0060b790 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0x7u;  /* 0060b792 MOV EAX,0x7 */
    if (c->eflags_zf) { c->eip = 0x60b797u; recomp_jump(c, 0x60b79eu); return; }  /* 0060b797 JE 0x60b79e */
    c->eip = 0x60b797u; recomp_jump(c, 0x60b799u); return;
}
__attribute__((noinline)) void fn_0060b799(X86 *RECOMP_CTX c) {
    c->r[0] = 0x8u;  /* 0060b799 MOV EAX,0x8 */
    c->eip = 0x60b799u; recomp_jump(c, 0x60b79eu); return;
}
__attribute__((noinline)) void fn_0060b79e(X86 *RECOMP_CTX c) {
    {   /* 0060b79e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060b79f MOV ECX,EDI */
    {   /* 0060b7a1 CALL 0x512250 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b7a6u);
        recomp_call(c, 0x512250u);
    }
    c->eip = 0x60b7a1u; recomp_jump(c, 0x60b7a6u); return;
}
__attribute__((noinline)) void fn_0060b7a6(X86 *RECOMP_CTX c) {
    {   /* 0060b7a6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b7a8u; recomp_jump(c, 0x60b86au); return; }  /* 0060b7a8 JE 0x60b86a */
    c->eip = 0x60b7a8u; recomp_jump(c, 0x60b7aeu); return;
}
__attribute__((noinline)) void fn_0060b7ae(X86 *RECOMP_CTX c) {
    {   /* 0060b7ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0060b7af LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0060b7b3 CALL 0x419800 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b7b8u);
        recomp_call(c, 0x419800u);
    }
    c->eip = 0x60b7b3u; recomp_jump(c, 0x60b7b8u); return;
}
__attribute__((noinline)) void fn_0060b7b8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0060b7b8 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0060b7bc PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b7be PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b7c0 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b7c2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b7c4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b7c6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b7c8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b7ca PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b7cb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060b7cc MOV ECX,ESI */
    wr32((c->r[4] + 0x44u), (uint32_t)(0x0u));  /* 0060b7ce MOV dword ptr [ESP + 0x44],0x0 */
    {   /* 0060b7d6 CALL 0x5eb940 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b7dbu);
        recomp_call(c, 0x5eb940u);
    }
    c->eip = 0x60b7d6u; recomp_jump(c, 0x60b7dbu); return;
}
__attribute__((noinline)) void fn_0060b7db(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0060b7db FSTP ST0 */
    c->r[1] = (c->r[4] + 0x10u);  /* 0060b7dd LEA ECX,dword ptr [ESP + 0x10] */
    wr32((c->r[4] + 0x20u), (uint32_t)(0xffffffffu));  /* 0060b7e1 MOV dword ptr [ESP + 0x20],0xffffffff */
    {   /* 0060b7e9 CALL 0x402cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b7eeu);
        recomp_call(c, 0x402cb0u);
    }
    c->eip = 0x60b7e9u; recomp_jump(c, 0x60b7eeu); return;
}
__attribute__((noinline)) void fn_0060b7ee(X86 *RECOMP_CTX c) {
    {   /* 0060b7ee POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060b7ef POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060b7f0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060b7f1 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 0060b7f2 MOV ECX,dword ptr [ESP + 0x8] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0060b7f6 MOV dword ptr FS:[0x0],ECX */
    {   /* 0060b7fd ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060b800 RET */
}
__attribute__((noinline)) void fn_0060b801(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0060b801 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0060b805 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b806 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b807 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0060b808 MOV ECX,EBX */
    {   /* 0060b80a CALL 0x524710 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b80fu);
        recomp_call(c, 0x524710u);
    }
    c->eip = 0x60b80au; recomp_jump(c, 0x60b80fu); return;
}
__attribute__((noinline)) void fn_0060b80f(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0060b80f MOV EBX,EAX */
    {   /* 0060b811 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b813u; recomp_jump(c, 0x60b86au); return; }  /* 0060b813 JE 0x60b86a */
    c->eip = 0x60b813u; recomp_jump(c, 0x60b815u); return;
}
__attribute__((noinline)) void fn_0060b815(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0060b815 MOV ECX,EBX */
    {   /* 0060b817 CALL 0x69e850 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b81cu);
        recomp_call(c, 0x69e850u);
    }
    c->eip = 0x60b817u; recomp_jump(c, 0x60b81cu); return;
}
__attribute__((noinline)) void fn_0060b81c(X86 *RECOMP_CTX c) {
    {   /* 0060b81c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b81eu; recomp_jump(c, 0x60b85au); return; }  /* 0060b81e JE 0x60b85a */
    c->eip = 0x60b81eu; recomp_jump(c, 0x60b820u); return;
}
__attribute__((noinline)) void fn_0060b820(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0060b820 MOV ECX,EBX */
    {   /* 0060b822 CALL 0x69e1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b827u);
        recomp_call(c, 0x69e1a0u);
    }
    c->eip = 0x60b822u; recomp_jump(c, 0x60b827u); return;
}
__attribute__((noinline)) void fn_0060b827(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0060b827 MOV EDI,EAX */
    {   /* 0060b829 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b82bu; recomp_jump(c, 0x60b85au); return; }  /* 0060b82b JE 0x60b85a */
    c->eip = 0x60b82bu; recomp_jump(c, 0x60b82du); return;
}
__attribute__((noinline)) void fn_0060b82d(X86 *RECOMP_CTX c) {
    {   /* 0060b82d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b82f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b831 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b833 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060b835 MOV ECX,EDI */
    {   /* 0060b837 CALL 0x404f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b83cu);
        recomp_call(c, 0x404f40u);
    }
    c->eip = 0x60b837u; recomp_jump(c, 0x60b83cu); return;
}
__attribute__((noinline)) void fn_0060b83c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0xcu));  /* 0060b83c MOV EDX,dword ptr [EDI + 0xc] */
    c->r[1] = rd32((c->r[7] + 0x10u));  /* 0060b83f MOV ECX,dword ptr [EDI + 0x10] */
    {   /* 0060b842 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 0060b843 MOV EAX,dword ptr [EDI + 0x8] */
    {   /* 0060b846 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b847 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b848 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b849 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060b84a MOV ECX,ESI */
    {   /* 0060b84c CALL 0x5eb940 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b851u);
        recomp_call(c, 0x5eb940u);
    }
    c->eip = 0x60b84cu; recomp_jump(c, 0x60b851u); return;
}
__attribute__((noinline)) void fn_0060b851(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0060b851 FSTP ST0 */
    c->r[1] = c->r[3];  /* 0060b853 MOV ECX,EBX */
    {   /* 0060b855 CALL 0x69e860 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b85au);
        recomp_call(c, 0x69e860u);
    }
    c->eip = 0x60b855u; recomp_jump(c, 0x60b85au); return;
}
__attribute__((noinline)) void fn_0060b85a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0060b85a MOV ECX,EBX */
    {   /* 0060b85c CALL 0x69ee80 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b861u);
        recomp_call(c, 0x69ee80u);
    }
    c->eip = 0x60b85cu; recomp_jump(c, 0x60b861u); return;
}
__attribute__((noinline)) void fn_0060b861(X86 *RECOMP_CTX c) {
    {   /* 0060b861 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b862 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b867u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60b862u; recomp_jump(c, 0x60b867u); return;
}
__attribute__((noinline)) void fn_0060b867(X86 *RECOMP_CTX c) {
    {   /* 0060b867 ADD ESP,0x4 */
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
    c->eip = 0x60b867u; recomp_jump(c, 0x60b86au); return;
}
__attribute__((noinline)) void fn_0060b86a(X86 *RECOMP_CTX c) {
    {   /* 0060b86a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x60b86au; recomp_jump(c, 0x60b86bu); return;
}
__attribute__((noinline)) void fn_0060b86b(X86 *RECOMP_CTX c) {
    {   /* 0060b86b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060b86c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x60b86cu; recomp_jump(c, 0x60b86du); return;
}
__attribute__((noinline)) void fn_0060b86d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0060b86d MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0060b871 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0060b872 MOV dword ptr FS:[0x0],ECX */
    {   /* 0060b879 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060b87c RET */
}
__attribute__((noinline)) void fn_0060b880(X86 *RECOMP_CTX c) {
    {   /* 0060b880 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b881 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060b882 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0060b884 MOV EAX,dword ptr [ESI + 0x3c] */
    {   /* 0060b887 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 0060b889 MOV dword ptr [ESP + 0x4],0x0 */
    if (c->eflags_zf) { c->eip = 0x60b891u; recomp_jump(c, 0x60b8a8u); return; }  /* 0060b891 JE 0x60b8a8 */
    c->eip = 0x60b891u; recomp_jump(c, 0x60b893u); return;
}
__attribute__((noinline)) void fn_0060b893(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0060b893 MOV ECX,dword ptr [EAX + 0x58] */
    {   /* 0060b896 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b898u; recomp_jump(c, 0x60b8a8u); return; }  /* 0060b898 JE 0x60b8a8 */
    c->eip = 0x60b898u; recomp_jump(c, 0x60b89au); return;
}
__attribute__((noinline)) void fn_0060b89a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 0060b89a MOV EAX,dword ptr [ECX] */
    {   /* 0060b89c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b89e CALL dword ptr [EAX + 0x338] */
        uint32_t t_ = rd32((c->r[0] + 0x338u));
        c->r[4] -= 4; wr32(c->r[4], 0x60b8a4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60b89eu; recomp_jump(c, 0x60b8a4u); return;
}
__attribute__((noinline)) void fn_0060b8a4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 0060b8a4 MOV dword ptr [ESP + 0x4],EAX */
    c->eip = 0x60b8a4u; recomp_jump(c, 0x60b8a8u); return;
}
__attribute__((noinline)) void fn_0060b8a8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 0060b8a8 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x10u));  /* 0060b8ac MOV EDX,dword ptr [ESP + 0x10] */
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0060b8b0 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 0060b8b4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060b8b5 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060b8b8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b8b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b8ba PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0060b8bb LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0060b8bf PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b8c0 CALL 0x60b600 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b8c5u);
        recomp_call(c, 0x60b600u);
    }
    c->eip = 0x60b8c0u; recomp_jump(c, 0x60b8c5u); return;
}
__attribute__((noinline)) void fn_0060b8c5(X86 *RECOMP_CTX c) {
    {   /* 0060b8c5 ADD ESP,0x14 */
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
    {   /* 0060b8c8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060b8c9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0060b8ca RET 0xc */
}
__attribute__((noinline)) void fn_0060b8d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 0060b8d0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0060b8d6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b8d8 PUSH 0x98458b */
        uint32_t v_ = 0x98458bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b8dd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0060b8de MOV dword ptr FS:[0x0],ESP */
    {   /* 0060b8e5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0060b8e6 MOV EBX,dword ptr [ESP + 0x14] */
    {   /* 0060b8ea PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060b8eb MOV ESI,ECX */
    c->r[1] = rd32((c->r[6] + 0x18cu));  /* 0060b8ed MOV ECX,dword ptr [ESI + 0x18c] */
    {   /* 0060b8f3 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060b8f5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x60b8f6u; recomp_jump(c, 0x60b93au); return; }  /* 0060b8f6 JE 0x60b93a */
    c->eip = 0x60b8f6u; recomp_jump(c, 0x60b8f8u); return;
}
__attribute__((noinline)) void fn_0060b8f8(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x1cu);  /* 0060b8f8 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 0060b8fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b8fd PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0060b8fe MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 0060b906 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b90bu);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x60b906u; recomp_jump(c, 0x60b90bu); return;
}
__attribute__((noinline)) void fn_0060b90b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 0060b90b MOV EDI,dword ptr [ESP + 0x1c] */
    {   /* 0060b90f TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b911u; recomp_jump(c, 0x60b93au); return; }  /* 0060b911 JE 0x60b93a */
    c->eip = 0x60b911u; recomp_jump(c, 0x60b913u); return;
}
__attribute__((noinline)) void fn_0060b913(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0060b913 MOV ECX,EDI */
    {   /* 0060b915 CALL 0x69df40 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b91au);
        recomp_call(c, 0x69df40u);
    }
    c->eip = 0x60b915u; recomp_jump(c, 0x60b91au); return;
}
__attribute__((noinline)) void fn_0060b91a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 0060b91a MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 0060b91e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060b91f MOV ECX,EDI */
    {   /* 0060b921 CALL 0x69de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b926u);
        recomp_call(c, 0x69de90u);
    }
    c->eip = 0x60b921u; recomp_jump(c, 0x60b926u); return;
}
__attribute__((noinline)) void fn_0060b926(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0060b926 MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0060b92a MOV dword ptr FS:[0x0],ECX */
    {   /* 0060b931 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060b932 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060b933 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060b934 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0060b937 RET 0x8 */
}
__attribute__((noinline)) void fn_0060b93a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0060b93a MOV EDX,dword ptr [ESP + 0x20] */
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060b93e MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060b941 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b943 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b945 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b946 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b947 CALL 0x646440 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b94cu);
        recomp_call(c, 0x646440u);
    }
    c->eip = 0x60b947u; recomp_jump(c, 0x60b94cu); return;
}
__attribute__((noinline)) void fn_0060b94c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0060b94c MOV EDI,EAX */
    {   /* 0060b94e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60b950u; recomp_jump(c, 0x60b99eu); return; }  /* 0060b950 JE 0x60b99e */
    c->eip = 0x60b950u; recomp_jump(c, 0x60b952u); return;
}
__attribute__((noinline)) void fn_0060b952(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18cu));  /* 0060b952 MOV EAX,dword ptr [ESI + 0x18c] */
    {   /* 0060b958 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60b95au; recomp_jump(c, 0x60b991u); return; }  /* 0060b95a JNE 0x60b991 */
    c->eip = 0x60b95au; recomp_jump(c, 0x60b95cu); return;
}
__attribute__((noinline)) void fn_0060b95c(X86 *RECOMP_CTX c) {
    {   /* 0060b95c PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b95e CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b963u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x60b95eu; recomp_jump(c, 0x60b963u); return;
}
__attribute__((noinline)) void fn_0060b963(X86 *RECOMP_CTX c) {
    {   /* 0060b963 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[0]));  /* 0060b966 MOV dword ptr [ESP + 0x20],EAX */
    {   /* 0060b96a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x0u));  /* 0060b96c MOV dword ptr [ESP + 0x14],0x0 */
    if (c->eflags_zf) { c->eip = 0x60b974u; recomp_jump(c, 0x60b981u); return; }  /* 0060b974 JE 0x60b981 */
    c->eip = 0x60b974u; recomp_jump(c, 0x60b976u); return;
}
__attribute__((noinline)) void fn_0060b976(X86 *RECOMP_CTX c) {
    {   /* 0060b976 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060b978 MOV ECX,EAX */
    {   /* 0060b97a CALL 0x6091b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b97fu);
        recomp_call(c, 0x6091b0u);
    }
    c->eip = 0x60b97au; recomp_jump(c, 0x60b97fu); return;
}
__attribute__((noinline)) void fn_0060b97f(X86 *RECOMP_CTX c) {
    c->eip = 0x60b97fu; recomp_jump(c, 0x60b983u); return;  /* 0060b97f JMP 0x60b983 */
}
__attribute__((noinline)) void fn_0060b981(X86 *RECOMP_CTX c) {
    {   /* 0060b981 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60b981u; recomp_jump(c, 0x60b983u); return;
}
__attribute__((noinline)) void fn_0060b983(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x14u), (uint32_t)(0xffffffffu));  /* 0060b983 MOV dword ptr [ESP + 0x14],0xffffffff */
    wr32((c->r[6] + 0x18cu), (uint32_t)(c->r[0]));  /* 0060b98b MOV dword ptr [ESI + 0x18c],EAX */
    c->eip = 0x60b98bu; recomp_jump(c, 0x60b991u); return;
}
__attribute__((noinline)) void fn_0060b991(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x18cu));  /* 0060b991 MOV ECX,dword ptr [ESI + 0x18c] */
    {   /* 0060b997 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b998 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b999 CALL 0x6e3b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x60b99eu);
        recomp_call(c, 0x6e3b90u);
    }
    c->eip = 0x60b999u; recomp_jump(c, 0x60b99eu); return;
}
__attribute__((noinline)) void fn_0060b99e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0060b99e MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 0060b9a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060b9a3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0060b9a4 MOV dword ptr FS:[0x0],ECX */
    {   /* 0060b9ab POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060b9ac ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0060b9af RET 0x8 */
}
__attribute__((noinline)) void fn_0060b9c0(X86 *RECOMP_CTX c) {
    {   /* 0060b9c0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b9c2 PUSH 0x98460b */
        uint32_t v_ = 0x98460bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0060b9c7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0060b9cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0060b9ce MOV dword ptr FS:[0x0],ESP */
    {   /* 0060b9d5 SUB ESP,0xfc */
        uint32_t a_ = c->r[4], b_ = 0xfcu;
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
    c->r[0] = rd32(0xad3404u);  /* 0060b9db MOV EAX,dword ptr [0xad3404] */
    c->r[1] = rd32((c->r[4] + 0x118u));  /* 0060b9e0 MOV ECX,dword ptr [ESP + 0x118] */
    c->r[2] = rd32(c->r[1]);  /* 0060b9e7 MOV EDX,dword ptr [ECX] */
    {   /* 0060b9e9 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b9ea PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b9eb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x118u));  /* 0060b9ec MOV ESI,dword ptr [ESP + 0x118] */
    {   /* 0060b9f3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b9f4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060b9f6 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x110u), (uint32_t)(c->r[0]));  /* 0060b9fb MOV dword ptr [ESP + 0x110],EAX */
    c->r[0] = rd32((c->r[4] + 0x12cu));  /* 0060ba02 MOV EAX,dword ptr [ESP + 0x12c] */
    c->r[3] = rd32(c->r[0]);  /* 0060ba09 MOV EBX,dword ptr [EAX] */
    {   /* 0060ba0b PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ba10 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ba12 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 0060ba13 MOV dword ptr [ESP + 0x24],EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 0060ba17 MOV dword ptr [ESP + 0x2c],EDX */
    {   /* 0060ba1b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x60ba20u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x60ba1bu; recomp_jump(c, 0x60ba20u); return;
}
__attribute__((noinline)) void fn_0060ba20(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xae414cu);  /* 0060ba20 MOV ECX,dword ptr [0xae414c] */
    c->r[7] = c->r[0];  /* 0060ba26 MOV EDI,EAX */
    c->r[0] = rd32(0xae4154u);  /* 0060ba28 MOV EAX,dword ptr [0xae4154] */
    {   /* 0060ba2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ba2e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x5cu);  /* 0060ba2f LEA EDX,dword ptr [ESP + 0x5c] */
    {   /* 0060ba33 PUSH 0xa2d6ac */
        uint32_t v_ = 0xa2d6acu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ba38 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ba39 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ba3eu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x60ba39u; recomp_jump(c, 0x60ba3eu); return;
}
__attribute__((noinline)) void fn_0060ba3e(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x34u)));  /* 0060ba3e FILD dword ptr [ESP + 0x34] */
    {   /* 0060ba42 ADD ESP,0x24 */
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
    {   /* 0060ba45 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ba47 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ba49 SUB ESP,0x8 */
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
    {   /* 0060ba4c FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (c->r[4] + 0x50u);  /* 0060ba50 LEA EAX,dword ptr [ESP + 0x50] */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060ba54 FILD dword ptr [0xad53e8] */
    {   /* 0060ba5a FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060ba5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ba5e CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ba63u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60ba5eu; recomp_jump(c, 0x60ba63u); return;
}
__attribute__((noinline)) void fn_0060ba63(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae5ddcu));  /* 0060ba63 FLD float ptr [0xae5ddc] */
    fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));  /* 0060ba69 FCOM float ptr [0xa60f94] */
    c->r[5] = rd32((c->r[4] + 0x134u));  /* 0060ba6f MOV EBP,dword ptr [ESP + 0x134] */
    {   /* 0060ba76 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    {   /* 0060ba78 ADD ESP,0x14 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060ba7b MOV dword ptr [ESP + 0x10],EBX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060ba7f FNSTSW AX */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 0060ba81 MOV dword ptr [ESP + 0x14],EBX */
    {   /* 0060ba85 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60ba88u; recomp_jump(c, 0x60baeau); return; }  /* 0060ba88 JNE 0x60baea */
    c->eip = 0x60ba88u; recomp_jump(c, 0x60ba8au); return;
}
__attribute__((noinline)) void fn_0060ba8a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xad51cau)) & 0xffu);  /* 0060ba8a MOV AL,byte ptr [0xad51ca] */
    {   /* 0060ba8f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ba91u; recomp_jump(c, 0x60ba9bu); return; }  /* 0060ba91 JE 0x60ba9b */
    c->eip = 0x60ba91u; recomp_jump(c, 0x60ba93u); return;
}
__attribute__((noinline)) void fn_0060ba93(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xade2f8u));  /* 0060ba93 FLD float ptr [0xade2f8] */
    c->eip = 0x60ba99u; recomp_jump(c, 0x60baa1u); return;  /* 0060ba99 JMP 0x60baa1 */
}
__attribute__((noinline)) void fn_0060ba9b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xade5a8u));  /* 0060ba9b FLD float ptr [0xade5a8] */
    c->eip = 0x60ba9bu; recomp_jump(c, 0x60baa1u); return;
}
__attribute__((noinline)) void fn_0060baa1(X86 *RECOMP_CTX c) {
    {   /* 0060baa1 SUB ESP,0x10 */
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
    {   /* 0060baa4 FSTP double ptr [ESP + 0x8] */
        wrf64((c->r[4] + 0x8u), ST(c, 0));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x50u);  /* 0060baa8 LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 0060baac FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0060baaf PUSH 0xa2d680 */
        uint32_t v_ = 0xa2d680u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bab4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bab5 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x60babau);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x60bab5u; recomp_jump(c, 0x60babau); return;
}
__attribute__((noinline)) void fn_0060baba(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x28u)));  /* 0060baba FILD dword ptr [ESP + 0x28] */
    {   /* 0060babe ADD ESP,0x18 */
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
    {   /* 0060bac1 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bac3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bac5 SUB ESP,0x8 */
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
    {   /* 0060bac8 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (c->r[4] + 0x50u);  /* 0060bacc LEA EDX,dword ptr [ESP + 0x50] */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060bad0 FILD dword ptr [0xad53e8] */
    {   /* 0060bad6 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060bad9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bada CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60badfu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60badau; recomp_jump(c, 0x60badfu); return;
}
__attribute__((noinline)) void fn_0060badf(X86 *RECOMP_CTX c) {
    {   /* 0060badf ADD ESP,0x14 */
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
    {   /* 0060bae2 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060bae4 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60bae8u; recomp_jump(c, 0x60baecu); return;  /* 0060bae8 JMP 0x60baec */
}
__attribute__((noinline)) void fn_0060baea(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 0060baea FSTP ST0 */
    c->eip = 0x60baeau; recomp_jump(c, 0x60baecu); return;
}
__attribute__((noinline)) void fn_0060baec(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060baec FILD dword ptr [ESP + 0x10] */
    {   /* 0060baf0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060baf2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060baf4 SUB ESP,0x8 */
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
    {   /* 0060baf7 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0060bafb MOV ECX,ESI */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060bafd FILD dword ptr [0xad53e8] */
    {   /* 0060bb03 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060bb06 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bb0bu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60bb06u; recomp_jump(c, 0x60bb0bu); return;
}
__attribute__((noinline)) void fn_0060bb0b(X86 *RECOMP_CTX c) {
    {   /* 0060bb0b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bb0c CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bb11u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60bb0cu; recomp_jump(c, 0x60bb11u); return;
}
__attribute__((noinline)) void fn_0060bb11(X86 *RECOMP_CTX c) {
    {   /* 0060bb11 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    {   /* 0060bb13 ADD ESP,0x14 */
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
    {   /* 0060bb16 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060bb18 MOV dword ptr [ESP + 0x10],EBX */
    if (!c->eflags_zf) { c->eip = 0x60bb1cu; recomp_jump(c, 0x60bb4au); return; }  /* 0060bb1c JNE 0x60bb4a */
    c->eip = 0x60bb1cu; recomp_jump(c, 0x60bb1eu); return;
}
__attribute__((noinline)) void fn_0060bb1e(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060bb1e FILD dword ptr [ESP + 0x10] */
    {   /* 0060bb22 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bb24 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bb26 SUB ESP,0x8 */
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
    {   /* 0060bb29 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060bb2d FILD dword ptr [0xad53e8] */
    {   /* 0060bb33 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060bb36 PUSH 0xa2d660 */
        uint32_t v_ = 0xa2d660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bb3b CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bb40u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60bb3bu; recomp_jump(c, 0x60bb40u); return;
}
__attribute__((noinline)) void fn_0060bb40(X86 *RECOMP_CTX c) {
    {   /* 0060bb40 ADD ESP,0x14 */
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
    {   /* 0060bb43 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    c->eip = 0x60bb45u; recomp_jump(c, 0x60c6a3u); return;  /* 0060bb45 JMP 0x60c6a3 */
}
__attribute__((noinline)) void fn_0060bb4a(X86 *RECOMP_CTX c) {
    {   /* 0060bb4a CMP EDI,dword ptr [0xad51d4] */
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
    if (!c->eflags_zf) { c->eip = 0x60bb50u; recomp_jump(c, 0x60c30au); return; }  /* 0060bb50 JNE 0x60c30a */
    c->eip = 0x60bb50u; recomp_jump(c, 0x60bb56u); return;
}
__attribute__((noinline)) void fn_0060bb56(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060bb56 FILD dword ptr [ESP + 0x10] */
    {   /* 0060bb5a PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bb5c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bb5e SUB ESP,0x8 */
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
    {   /* 0060bb61 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060bb65 FILD dword ptr [0xad53e8] */
    {   /* 0060bb6b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060bb6e PUSH 0xa2d628 */
        uint32_t v_ = 0xa2d628u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bb73 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bb78u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60bb73u; recomp_jump(c, 0x60bb78u); return;
}
__attribute__((noinline)) void fn_0060bb78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 0060bb78 MOV EAX,dword ptr [0xad51d4] */
    fpush(c, (double)rdf32((c->r[0] + 0x640u)));  /* 0060bb7d FLD float ptr [EAX + 0x640] */
    {   /* 0060bb83 ADD ESP,0x4 */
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
    fpush(c, (double)rdf32(0xae4754u));  /* 0060bb86 FLD float ptr [0xae4754] */
    c->r[1] = (c->r[4] + 0x50u);  /* 0060bb8c LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 0060bb90 FSTP double ptr [ESP + 0x8] */
        wrf64((c->r[4] + 0x8u), ST(c, 0));
        fdrop(c);
    }
    {   /* 0060bb94 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 0060bb96 MOV dword ptr [ESP + 0x20],EBX */
    {   /* 0060bb9a FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0060bb9d PUSH 0xa2d604 */
        uint32_t v_ = 0xa2d604u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bba2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bba3 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bba8u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x60bba3u; recomp_jump(c, 0x60bba8u); return;
}
__attribute__((noinline)) void fn_0060bba8(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x28u)));  /* 0060bba8 FILD dword ptr [ESP + 0x28] */
    {   /* 0060bbac ADD ESP,0x18 */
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
    {   /* 0060bbaf PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bbb1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bbb3 SUB ESP,0x8 */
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
    {   /* 0060bbb6 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (c->r[4] + 0x50u);  /* 0060bbba LEA EDX,dword ptr [ESP + 0x50] */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060bbbe FILD dword ptr [0xad53e8] */
    {   /* 0060bbc4 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060bbc7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bbc8 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bbcdu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60bbc8u; recomp_jump(c, 0x60bbcdu); return;
}
__attribute__((noinline)) void fn_0060bbcd(X86 *RECOMP_CTX c) {
    {   /* 0060bbcd ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    {   /* 0060bbcf ADD ESP,0x14 */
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
    c->r[1] = c->r[7];  /* 0060bbd2 MOV ECX,EDI */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060bbd4 MOV dword ptr [ESP + 0x10],EBX */
    {   /* 0060bbd8 CALL 0x5d2e10 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bbddu);
        recomp_call(c, 0x5d2e10u);
    }
    c->eip = 0x60bbd8u; recomp_jump(c, 0x60bbddu); return;
}
__attribute__((noinline)) void fn_0060bbdd(X86 *RECOMP_CTX c) {
    {   /* 0060bbdd SUB ESP,0x8 */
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
    c->r[1] = c->r[7];  /* 0060bbe0 MOV ECX,EDI */
    {   /* 0060bbe2 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0060bbe5 CALL 0x5d2c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bbeau);
        recomp_call(c, 0x5d2c70u);
    }
    c->eip = 0x60bbe5u; recomp_jump(c, 0x60bbeau); return;
}
__attribute__((noinline)) void fn_0060bbea(X86 *RECOMP_CTX c) {
    {   /* 0060bbea SUB ESP,0x8 */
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
    c->r[1] = c->r[7];  /* 0060bbed MOV ECX,EDI */
    {   /* 0060bbef FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0060bbf2 CALL 0x5d2ad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bbf7u);
        recomp_call(c, 0x5d2ad0u);
    }
    c->eip = 0x60bbf2u; recomp_jump(c, 0x60bbf7u); return;
}
__attribute__((noinline)) void fn_0060bbf7(X86 *RECOMP_CTX c) {
    {   /* 0060bbf7 SUB ESP,0x8 */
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
    c->r[1] = c->r[7];  /* 0060bbfa MOV ECX,EDI */
    {   /* 0060bbfc FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0060bbff CALL 0x5d2910 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bc04u);
        recomp_call(c, 0x5d2910u);
    }
    c->eip = 0x60bbffu; recomp_jump(c, 0x60bc04u); return;
}
__attribute__((noinline)) void fn_0060bc04(X86 *RECOMP_CTX c) {
    {   /* 0060bc04 SUB ESP,0x8 */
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
    c->r[1] = c->r[7];  /* 0060bc07 MOV ECX,EDI */
    {   /* 0060bc09 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0060bc0c CALL 0x5d2770 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bc11u);
        recomp_call(c, 0x5d2770u);
    }
    c->eip = 0x60bc0cu; recomp_jump(c, 0x60bc11u); return;
}
__attribute__((noinline)) void fn_0060bc11(X86 *RECOMP_CTX c) {
    {   /* 0060bc11 SUB ESP,0x8 */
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
    {   /* 0060bc14 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    c->r[0] = (c->r[4] + 0x68u);  /* 0060bc17 LEA EAX,dword ptr [ESP + 0x68] */
    {   /* 0060bc1b PUSH 0xa2d5c0 */
        uint32_t v_ = 0xa2d5c0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bc20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bc21 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bc26u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x60bc21u; recomp_jump(c, 0x60bc26u); return;
}
__attribute__((noinline)) void fn_0060bc26(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x40u)));  /* 0060bc26 FILD dword ptr [ESP + 0x40] */
    {   /* 0060bc2a ADD ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060bc2d PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bc2f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bc31 SUB ESP,0x8 */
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
    {   /* 0060bc34 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x50u);  /* 0060bc38 LEA ECX,dword ptr [ESP + 0x50] */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060bc3c FILD dword ptr [0xad53e8] */
    {   /* 0060bc42 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060bc45 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bc46 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bc4bu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60bc46u; recomp_jump(c, 0x60bc4bu); return;
}
__attribute__((noinline)) void fn_0060bc4b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060bc4b MOV ECX,dword ptr [0xad51d4] */
    {   /* 0060bc51 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    {   /* 0060bc53 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060bc55 ADD ESP,0x14 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060bc58 MOV dword ptr [ESP + 0x10],EBX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 0060bc5c MOV dword ptr [ESP + 0x1c],EDI */
    {   /* 0060bc60 CALL 0x6494a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bc65u);
        recomp_call(c, 0x6494a0u);
    }
    c->eip = 0x60bc60u; recomp_jump(c, 0x60bc65u); return;
}
__attribute__((noinline)) void fn_0060bc65(X86 *RECOMP_CTX c) {
    {   /* 0060bc65 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60bc67u; recomp_jump(c, 0x60bd55u); return; }  /* 0060bc67 JE 0x60bd55 */
    c->eip = 0x60bc67u; recomp_jump(c, 0x60bc6du); return;
}
__attribute__((noinline)) void fn_0060bc6d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060bc6d MOV ECX,dword ptr [0xad51d4] */
    c->r[6] = rd32((c->r[1] + 0x5cu));  /* 0060bc73 MOV ESI,dword ptr [ECX + 0x5c] */
    {   /* 0060bc76 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0060bc77 LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0060bc7b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bc7c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bc7d CALL 0x6494a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bc82u);
        recomp_call(c, 0x6494a0u);
    }
    c->eip = 0x60bc7du; recomp_jump(c, 0x60bc82u); return;
}
__attribute__((noinline)) void fn_0060bc82(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060bc82 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0060bc88 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bc89 ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 0060bc8c CALL dword ptr [ESI + 0x1c] */
        uint32_t t_ = rd32((c->r[6] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60bc8fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60bc8cu; recomp_jump(c, 0x60bc8fu); return;
}
__attribute__((noinline)) void fn_0060bc8f(X86 *RECOMP_CTX c) {
    {   /* 0060bc8f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60bc91u; recomp_jump(c, 0x60bcbfu); return; }  /* 0060bc91 JE 0x60bcbf */
    c->eip = 0x60bc91u; recomp_jump(c, 0x60bc93u); return;
}
__attribute__((noinline)) void fn_0060bc93(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060bc93 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0060bc99 CALL 0x6494a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bc9eu);
        recomp_call(c, 0x6494a0u);
    }
    c->eip = 0x60bc99u; recomp_jump(c, 0x60bc9eu); return;
}
__attribute__((noinline)) void fn_0060bc9e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0060bc9e MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0060bca1 CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x60bca3u; recomp_jump(c, 0x60bcaau); return; }  /* 0060bca3 JNE 0x60bcaa */
    c->eip = 0x60bca3u; recomp_jump(c, 0x60bca5u); return;
}
__attribute__((noinline)) void fn_0060bca5(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0060bca5 MOV EAX,0x9eb416 */
    c->eip = 0x60bca5u; recomp_jump(c, 0x60bcaau); return;
}
__attribute__((noinline)) void fn_0060bcaa(X86 *RECOMP_CTX c) {
    {   /* 0060bcaa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x44u);  /* 0060bcab LEA EAX,dword ptr [ESP + 0x44] */
    {   /* 0060bcaf PUSH 0xa2d59c */
        uint32_t v_ = 0xa2d59cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bcb4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bcb5 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bcbau);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x60bcb5u; recomp_jump(c, 0x60bcbau); return;
}
__attribute__((noinline)) void fn_0060bcba(X86 *RECOMP_CTX c) {
    {   /* 0060bcba ADD ESP,0xc */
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
    c->eip = 0x60bcbdu; recomp_jump(c, 0x60bd2au); return;  /* 0060bcbd JMP 0x60bd2a */
}
__attribute__((noinline)) void fn_0060bcbf(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0060bcbf MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0060bcc3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 0060bcc4 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = (c->r[4] + 0x24u);  /* 0060bcca LEA EDX,dword ptr [ESP + 0x24] */
    {   /* 0060bcce PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bccf CALL 0x6494a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bcd4u);
        recomp_call(c, 0x6494a0u);
    }
    c->eip = 0x60bccfu; recomp_jump(c, 0x60bcd4u); return;
}
__attribute__((noinline)) void fn_0060bcd4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060bcd4 MOV ECX,EAX */
    {   /* 0060bcd6 CALL 0x419dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bcdbu);
        recomp_call(c, 0x419dd0u);
    }
    c->eip = 0x60bcd6u; recomp_jump(c, 0x60bcdbu); return;
}
__attribute__((noinline)) void fn_0060bcdb(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0060bcdb MOV ESI,EAX */
    c->r[1] = rd32(0xad51d4u);  /* 0060bcdd MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[4] + 0x114u), (uint32_t)(c->r[7]));  /* 0060bce3 MOV dword ptr [ESP + 0x114],EDI */
    {   /* 0060bcea CALL 0x6494a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bcefu);
        recomp_call(c, 0x6494a0u);
    }
    c->eip = 0x60bceau; recomp_jump(c, 0x60bcefu); return;
}
__attribute__((noinline)) void fn_0060bcef(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0060bcef MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0060bcf2 CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x60bcf4u; recomp_jump(c, 0x60bcfbu); return; }  /* 0060bcf4 JNE 0x60bcfb */
    c->eip = 0x60bcf4u; recomp_jump(c, 0x60bcf6u); return;
}
__attribute__((noinline)) void fn_0060bcf6(X86 *RECOMP_CTX c) {
    c->r[0] = 0x9eb416u;  /* 0060bcf6 MOV EAX,0x9eb416 */
    c->eip = 0x60bcf6u; recomp_jump(c, 0x60bcfbu); return;
}
__attribute__((noinline)) void fn_0060bcfb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 0060bcfb MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[6]);  /* 0060bcfe MOV EDX,dword ptr [ESI] */
    {   /* 0060bd00 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bd01 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bd02 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x4cu);  /* 0060bd03 LEA EAX,dword ptr [ESP + 0x4c] */
    {   /* 0060bd07 PUSH 0xa2d578 */
        uint32_t v_ = 0xa2d578u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bd0c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bd0d CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bd12u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x60bd0du; recomp_jump(c, 0x60bd12u); return;
}
__attribute__((noinline)) void fn_0060bd12(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0060bd12 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 0060bd16 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x12cu), (uint32_t)(0xffffffffu));  /* 0060bd17 MOV dword ptr [ESP + 0x12c],0xffffffff */
    {   /* 0060bd22 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bd27u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60bd22u; recomp_jump(c, 0x60bd27u); return;
}
__attribute__((noinline)) void fn_0060bd27(X86 *RECOMP_CTX c) {
    {   /* 0060bd27 ADD ESP,0x18 */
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
    c->eip = 0x60bd27u; recomp_jump(c, 0x60bd2au); return;
}
__attribute__((noinline)) void fn_0060bd2a(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060bd2a FILD dword ptr [ESP + 0x10] */
    {   /* 0060bd2e PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bd30 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bd32 SUB ESP,0x8 */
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
    {   /* 0060bd35 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (c->r[4] + 0x50u);  /* 0060bd39 LEA EDX,dword ptr [ESP + 0x50] */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060bd3d FILD dword ptr [0xad53e8] */
    {   /* 0060bd43 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060bd46 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bd47 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bd4cu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60bd47u; recomp_jump(c, 0x60bd4cu); return;
}
__attribute__((noinline)) void fn_0060bd4c(X86 *RECOMP_CTX c) {
    {   /* 0060bd4c ADD ESP,0x14 */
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
    {   /* 0060bd4f ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060bd51 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60bd51u; recomp_jump(c, 0x60bd55u); return;
}
__attribute__((noinline)) void fn_0060bd55(X86 *RECOMP_CTX c) {
    {   /* 0060bd55 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0060bd56 MOV ECX,0xae4c60 */
    {   /* 0060bd5b CALL 0x65e140 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bd60u);
        recomp_call(c, 0x65e140u);
    }
    c->eip = 0x60bd5bu; recomp_jump(c, 0x60bd60u); return;
}
__attribute__((noinline)) void fn_0060bd60(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060bd60 MOV ECX,EAX */
    {   /* 0060bd62 CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bd67u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x60bd62u; recomp_jump(c, 0x60bd67u); return;
}
__attribute__((noinline)) void fn_0060bd67(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0060bd67 MOV ESI,EAX */
    {   /* 0060bd69 CMP ESI,EDI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0060bd6b MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x60bd6fu; recomp_jump(c, 0x60bebeu); return; }  /* 0060bd6f JE 0x60bebe */
    c->eip = 0x60bd6fu; recomp_jump(c, 0x60bd75u); return;
}
__attribute__((noinline)) void fn_0060bd75(X86 *RECOMP_CTX c) {
    {   /* 0060bd75 CMP dword ptr [ESI + 0x4],EDI */
        uint32_t ad_ = (c->r[6] + 0x4u);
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
    if (!c->eflags_zf) { c->eip = 0x60bd78u; recomp_jump(c, 0x60bd7eu); return; }  /* 0060bd78 JNE 0x60bd7e */
    c->eip = 0x60bd78u; recomp_jump(c, 0x60bd7au); return;
}
__attribute__((noinline)) void fn_0060bd7a(X86 *RECOMP_CTX c) {
    {   /* 0060bd7a CMP dword ptr [ESI],EDI */
        uint32_t ad_ = c->r[6];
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
    if (c->eflags_zf) { c->eip = 0x60bd7cu; recomp_jump(c, 0x60bdb0u); return; }  /* 0060bd7c JE 0x60bdb0 */
    c->eip = 0x60bd7cu; recomp_jump(c, 0x60bd7eu); return;
}
__attribute__((noinline)) void fn_0060bd7e(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060bd7e FILD dword ptr [ESP + 0x10] */
    {   /* 0060bd82 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bd84 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bd86 SUB ESP,0x8 */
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
    {   /* 0060bd89 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060bd8d FILD dword ptr [0xad53e8] */
    {   /* 0060bd93 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060bd96 PUSH 0xa2d54c */
        uint32_t v_ = 0xa2d54cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bd9b CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bda0u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60bd9bu; recomp_jump(c, 0x60bda0u); return;
}
__attribute__((noinline)) void fn_0060bda0(X86 *RECOMP_CTX c) {
    {   /* 0060bda0 ADD ESP,0x14 */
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
    {   /* 0060bda3 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060bda5 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60bda9u; recomp_jump(c, 0x60bdb0u); return;  /* 0060bda9 JMP 0x60bdb0 */
}
__attribute__((noinline)) void fn_0060bdab(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0060bdab MOV ESI,dword ptr [ESP + 0x14] */
    ;  /* 0060bdaf NOP */
    c->eip = 0x60bdafu; recomp_jump(c, 0x60bdb0u); return;
}
__attribute__((noinline)) void fn_0060bdb0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0060bdb0 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0060bdb3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60bdb5u; recomp_jump(c, 0x60bdc0u); return; }  /* 0060bdb5 JNE 0x60bdc0 */
    c->eip = 0x60bdb5u; recomp_jump(c, 0x60bdb7u); return;
}
__attribute__((noinline)) void fn_0060bdb7(X86 *RECOMP_CTX c) {
    {   /* 0060bdb7 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x60bdbau; recomp_jump(c, 0x60bebeu); return; }  /* 0060bdba JE 0x60bebe */
    c->eip = 0x60bdbau; recomp_jump(c, 0x60bdc0u); return;
}
__attribute__((noinline)) void fn_0060bdc0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0060bdc0 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[7]);  /* 0060bdc4 MOV EAX,dword ptr [EDI] */
    {   /* 0060bdc6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bdc8 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bdcd PUSH 0xab1ba0 */
        uint32_t v_ = 0xab1ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bdd2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bdd4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bdd5 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x60bddau);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x60bdd5u; recomp_jump(c, 0x60bddau); return;
}
__attribute__((noinline)) void fn_0060bdda(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0060bdda MOV ESI,EAX */
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 0060bddc MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 0060bddf ADD ESP,0x14 */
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
    {   /* 0060bde2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0060bde4 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_zf) { c->eip = 0x60bde8u; recomp_jump(c, 0x60beb2u); return; }  /* 0060bde8 JE 0x60beb2 */
    c->eip = 0x60bde8u; recomp_jump(c, 0x60bdeeu); return;
}
__attribute__((noinline)) void fn_0060bdee(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060bdee MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060bdf0 MOV ECX,ESI */
    {   /* 0060bdf2 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60bdf8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60bdf2u; recomp_jump(c, 0x60bdf8u); return;
}
__attribute__((noinline)) void fn_0060bdf8(X86 *RECOMP_CTX c) {
    {   /* 0060bdf8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60bdfau; recomp_jump(c, 0x60be3cu); return; }  /* 0060bdfa JE 0x60be3c */
    c->eip = 0x60bdfau; recomp_jump(c, 0x60bdfcu); return;
}
__attribute__((noinline)) void fn_0060bdfc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060bdfc MOV ECX,dword ptr [0xad51d4] */
    {   /* 0060be02 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060be03 MOV ECX,EAX */
    {   /* 0060be05 CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x60be0au);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x60be05u; recomp_jump(c, 0x60be0au); return;
}
__attribute__((noinline)) void fn_0060be0a(X86 *RECOMP_CTX c) {
    {   /* 0060be0a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60be0cu; recomp_jump(c, 0x60be3cu); return; }  /* 0060be0c JE 0x60be3c */
    c->eip = 0x60be0cu; recomp_jump(c, 0x60be0eu); return;
}
__attribute__((noinline)) void fn_0060be0e(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060be0e FILD dword ptr [ESP + 0x10] */
    {   /* 0060be12 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060be14 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060be16 SUB ESP,0x8 */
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
    {   /* 0060be19 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0060be1d MOV ECX,ESI */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060be1f FILD dword ptr [0xad53e8] */
    {   /* 0060be25 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060be28 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60be2du);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60be28u; recomp_jump(c, 0x60be2du); return;
}
__attribute__((noinline)) void fn_0060be2d(X86 *RECOMP_CTX c) {
    {   /* 0060be2d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060be2e CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60be33u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60be2eu; recomp_jump(c, 0x60be33u); return;
}
__attribute__((noinline)) void fn_0060be33(X86 *RECOMP_CTX c) {
    {   /* 0060be33 ADD ESP,0x14 */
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
    {   /* 0060be36 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060be38 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60be38u; recomp_jump(c, 0x60be3cu); return;
}
__attribute__((noinline)) void fn_0060be3c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 0060be3c LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 0060be3f CALL 0x41f5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60be44u);
        recomp_call(c, 0x41f5f0u);
    }
    c->eip = 0x60be3fu; recomp_jump(c, 0x60be44u); return;
}
__attribute__((noinline)) void fn_0060be44(X86 *RECOMP_CTX c) {
    {   /* 0060be44 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60be46u; recomp_jump(c, 0x60beb2u); return; }  /* 0060be46 JE 0x60beb2 */
    c->eip = 0x60be46u; recomp_jump(c, 0x60be48u); return;
}
__attribute__((noinline)) void fn_0060be48(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0xcu));  /* 0060be48 MOV EDI,dword ptr [EAX + 0xc] */
    {   /* 0060be4b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60be4du; recomp_jump(c, 0x60beb2u); return; }  /* 0060be4d JE 0x60beb2 */
    c->eip = 0x60be4du; recomp_jump(c, 0x60be4fu); return;
}
__attribute__((noinline)) void fn_0060be4f(X86 *RECOMP_CTX c) {
    ;  /* 0060be4f NOP */
    c->eip = 0x60be4fu; recomp_jump(c, 0x60be50u); return;
}
__attribute__((noinline)) void fn_0060be50(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0060be50 MOV ESI,dword ptr [EDI] */
    {   /* 0060be52 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60be54u; recomp_jump(c, 0x60beb2u); return; }  /* 0060be54 JE 0x60beb2 */
    c->eip = 0x60be54u; recomp_jump(c, 0x60be56u); return;
}
__attribute__((noinline)) void fn_0060be56(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0060be56 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0060be59 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60be5bu; recomp_jump(c, 0x60beabu); return; }  /* 0060be5b JE 0x60beab */
    c->eip = 0x60be5bu; recomp_jump(c, 0x60be5du); return;
}
__attribute__((noinline)) void fn_0060be5d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060be5d MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060be5f MOV ECX,ESI */
    {   /* 0060be61 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60be67u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60be61u; recomp_jump(c, 0x60be67u); return;
}
__attribute__((noinline)) void fn_0060be67(X86 *RECOMP_CTX c) {
    {   /* 0060be67 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60be69u; recomp_jump(c, 0x60beabu); return; }  /* 0060be69 JE 0x60beab */
    c->eip = 0x60be69u; recomp_jump(c, 0x60be6bu); return;
}
__attribute__((noinline)) void fn_0060be6b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060be6b MOV ECX,dword ptr [0xad51d4] */
    {   /* 0060be71 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060be72 MOV ECX,EAX */
    {   /* 0060be74 CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x60be79u);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x60be74u; recomp_jump(c, 0x60be79u); return;
}
__attribute__((noinline)) void fn_0060be79(X86 *RECOMP_CTX c) {
    {   /* 0060be79 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60be7bu; recomp_jump(c, 0x60beabu); return; }  /* 0060be7b JE 0x60beab */
    c->eip = 0x60be7bu; recomp_jump(c, 0x60be7du); return;
}
__attribute__((noinline)) void fn_0060be7d(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060be7d FILD dword ptr [ESP + 0x10] */
    {   /* 0060be81 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060be83 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060be85 SUB ESP,0x8 */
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
    {   /* 0060be88 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0060be8c MOV ECX,ESI */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060be8e FILD dword ptr [0xad53e8] */
    {   /* 0060be94 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060be97 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60be9cu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60be97u; recomp_jump(c, 0x60be9cu); return;
}
__attribute__((noinline)) void fn_0060be9c(X86 *RECOMP_CTX c) {
    {   /* 0060be9c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060be9d CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bea2u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60be9du; recomp_jump(c, 0x60bea2u); return;
}
__attribute__((noinline)) void fn_0060bea2(X86 *RECOMP_CTX c) {
    {   /* 0060bea2 ADD ESP,0x14 */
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
    {   /* 0060bea5 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060bea7 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60bea7u; recomp_jump(c, 0x60beabu); return;
}
__attribute__((noinline)) void fn_0060beab(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0060beab MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0060beae TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60beb0u; recomp_jump(c, 0x60be50u); return; }  /* 0060beb0 JNE 0x60be50 */
    c->eip = 0x60beb0u; recomp_jump(c, 0x60beb2u); return;
}
__attribute__((noinline)) void fn_0060beb2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0060beb2 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0060beb6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60beb8u; recomp_jump(c, 0x60bdabu); return; }  /* 0060beb8 JNE 0x60bdab */
    c->eip = 0x60beb8u; recomp_jump(c, 0x60bebeu); return;
}
__attribute__((noinline)) void fn_0060bebe(X86 *RECOMP_CTX c) {
    {   /* 0060bebe PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0060bec0 MOV ECX,0xae4c60 */
    {   /* 0060bec5 CALL 0x65e140 */
        c->r[4] -= 4; wr32(c->r[4], 0x60becau);
        recomp_call(c, 0x65e140u);
    }
    c->eip = 0x60bec5u; recomp_jump(c, 0x60becau); return;
}
__attribute__((noinline)) void fn_0060beca(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060beca MOV ECX,EAX */
    {   /* 0060becc CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bed1u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x60beccu; recomp_jump(c, 0x60bed1u); return;
}
__attribute__((noinline)) void fn_0060bed1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0060bed1 MOV ESI,EAX */
    {   /* 0060bed3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0060bed5 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x60bed9u; recomp_jump(c, 0x60c02eu); return; }  /* 0060bed9 JE 0x60c02e */
    c->eip = 0x60bed9u; recomp_jump(c, 0x60bedfu); return;
}
__attribute__((noinline)) void fn_0060bedf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0060bedf MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0060bee2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60bee4u; recomp_jump(c, 0x60beebu); return; }  /* 0060bee4 JNE 0x60beeb */
    c->eip = 0x60bee4u; recomp_jump(c, 0x60bee6u); return;
}
__attribute__((noinline)) void fn_0060bee6(X86 *RECOMP_CTX c) {
    {   /* 0060bee6 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x60bee9u; recomp_jump(c, 0x60bf20u); return; }  /* 0060bee9 JE 0x60bf20 */
    c->eip = 0x60bee9u; recomp_jump(c, 0x60beebu); return;
}
__attribute__((noinline)) void fn_0060beeb(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060beeb FILD dword ptr [ESP + 0x10] */
    {   /* 0060beef PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bef1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bef3 SUB ESP,0x8 */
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
    {   /* 0060bef6 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060befa FILD dword ptr [0xad53e8] */
    {   /* 0060bf00 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060bf03 PUSH 0xa2d51c */
        uint32_t v_ = 0xa2d51cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bf08 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bf0du);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60bf08u; recomp_jump(c, 0x60bf0du); return;
}
__attribute__((noinline)) void fn_0060bf0d(X86 *RECOMP_CTX c) {
    {   /* 0060bf0d ADD ESP,0x14 */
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
    {   /* 0060bf10 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060bf12 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60bf16u; recomp_jump(c, 0x60bf20u); return;  /* 0060bf16 JMP 0x60bf20 */
}
__attribute__((noinline)) void fn_0060bf18(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0060bf18 MOV ESI,dword ptr [ESP + 0x14] */
    c->r[4] = c->r[4];  /* 0060bf1c LEA ESP,dword ptr [ESP] */
    c->eip = 0x60bf1cu; recomp_jump(c, 0x60bf20u); return;
}
__attribute__((noinline)) void fn_0060bf20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0060bf20 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0060bf23 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60bf25u; recomp_jump(c, 0x60bf30u); return; }  /* 0060bf25 JNE 0x60bf30 */
    c->eip = 0x60bf25u; recomp_jump(c, 0x60bf27u); return;
}
__attribute__((noinline)) void fn_0060bf27(X86 *RECOMP_CTX c) {
    {   /* 0060bf27 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x60bf2au; recomp_jump(c, 0x60c02eu); return; }  /* 0060bf2a JE 0x60c02e */
    c->eip = 0x60bf2au; recomp_jump(c, 0x60bf30u); return;
}
__attribute__((noinline)) void fn_0060bf30(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0060bf30 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[7]);  /* 0060bf34 MOV EAX,dword ptr [EDI] */
    {   /* 0060bf36 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bf38 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bf3d PUSH 0xab1ba0 */
        uint32_t v_ = 0xab1ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bf42 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bf44 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bf45 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x60bf4au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x60bf45u; recomp_jump(c, 0x60bf4au); return;
}
__attribute__((noinline)) void fn_0060bf4a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0060bf4a MOV EDX,dword ptr [EDI + 0x4] */
    c->r[6] = c->r[0];  /* 0060bf4d MOV ESI,EAX */
    {   /* 0060bf4f ADD ESP,0x14 */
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
    {   /* 0060bf52 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0060bf54 MOV dword ptr [ESP + 0x14],EDX */
    if (c->eflags_zf) { c->eip = 0x60bf58u; recomp_jump(c, 0x60c022u); return; }  /* 0060bf58 JE 0x60c022 */
    c->eip = 0x60bf58u; recomp_jump(c, 0x60bf5eu); return;
}
__attribute__((noinline)) void fn_0060bf5e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060bf5e MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060bf60 MOV ECX,ESI */
    {   /* 0060bf62 CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60bf68u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60bf62u; recomp_jump(c, 0x60bf68u); return;
}
__attribute__((noinline)) void fn_0060bf68(X86 *RECOMP_CTX c) {
    {   /* 0060bf68 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60bf6au; recomp_jump(c, 0x60bfacu); return; }  /* 0060bf6a JE 0x60bfac */
    c->eip = 0x60bf6au; recomp_jump(c, 0x60bf6cu); return;
}
__attribute__((noinline)) void fn_0060bf6c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060bf6c MOV ECX,dword ptr [0xad51d4] */
    {   /* 0060bf72 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060bf73 MOV ECX,EAX */
    {   /* 0060bf75 CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bf7au);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x60bf75u; recomp_jump(c, 0x60bf7au); return;
}
__attribute__((noinline)) void fn_0060bf7a(X86 *RECOMP_CTX c) {
    {   /* 0060bf7a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60bf7cu; recomp_jump(c, 0x60bfacu); return; }  /* 0060bf7c JE 0x60bfac */
    c->eip = 0x60bf7cu; recomp_jump(c, 0x60bf7eu); return;
}
__attribute__((noinline)) void fn_0060bf7e(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060bf7e FILD dword ptr [ESP + 0x10] */
    {   /* 0060bf82 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bf84 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bf86 SUB ESP,0x8 */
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
    {   /* 0060bf89 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0060bf8d MOV ECX,ESI */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060bf8f FILD dword ptr [0xad53e8] */
    {   /* 0060bf95 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060bf98 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bf9du);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60bf98u; recomp_jump(c, 0x60bf9du); return;
}
__attribute__((noinline)) void fn_0060bf9d(X86 *RECOMP_CTX c) {
    {   /* 0060bf9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bf9e CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bfa3u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60bf9eu; recomp_jump(c, 0x60bfa3u); return;
}
__attribute__((noinline)) void fn_0060bfa3(X86 *RECOMP_CTX c) {
    {   /* 0060bfa3 ADD ESP,0x14 */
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
    {   /* 0060bfa6 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060bfa8 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60bfa8u; recomp_jump(c, 0x60bfacu); return;
}
__attribute__((noinline)) void fn_0060bfac(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 0060bfac LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 0060bfaf CALL 0x41f5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bfb4u);
        recomp_call(c, 0x41f5f0u);
    }
    c->eip = 0x60bfafu; recomp_jump(c, 0x60bfb4u); return;
}
__attribute__((noinline)) void fn_0060bfb4(X86 *RECOMP_CTX c) {
    {   /* 0060bfb4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60bfb6u; recomp_jump(c, 0x60c022u); return; }  /* 0060bfb6 JE 0x60c022 */
    c->eip = 0x60bfb6u; recomp_jump(c, 0x60bfb8u); return;
}
__attribute__((noinline)) void fn_0060bfb8(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0xcu));  /* 0060bfb8 MOV EDI,dword ptr [EAX + 0xc] */
    {   /* 0060bfbb TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60bfbdu; recomp_jump(c, 0x60c022u); return; }  /* 0060bfbd JE 0x60c022 */
    c->eip = 0x60bfbdu; recomp_jump(c, 0x60bfbfu); return;
}
__attribute__((noinline)) void fn_0060bfbf(X86 *RECOMP_CTX c) {
    ;  /* 0060bfbf NOP */
    c->eip = 0x60bfbfu; recomp_jump(c, 0x60bfc0u); return;
}
__attribute__((noinline)) void fn_0060bfc0(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0060bfc0 MOV ESI,dword ptr [EDI] */
    {   /* 0060bfc2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60bfc4u; recomp_jump(c, 0x60c022u); return; }  /* 0060bfc4 JE 0x60c022 */
    c->eip = 0x60bfc4u; recomp_jump(c, 0x60bfc6u); return;
}
__attribute__((noinline)) void fn_0060bfc6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0060bfc6 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0060bfc9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60bfcbu; recomp_jump(c, 0x60c01bu); return; }  /* 0060bfcb JE 0x60c01b */
    c->eip = 0x60bfcbu; recomp_jump(c, 0x60bfcdu); return;
}
__attribute__((noinline)) void fn_0060bfcd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060bfcd MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060bfcf MOV ECX,ESI */
    {   /* 0060bfd1 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60bfd7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60bfd1u; recomp_jump(c, 0x60bfd7u); return;
}
__attribute__((noinline)) void fn_0060bfd7(X86 *RECOMP_CTX c) {
    {   /* 0060bfd7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60bfd9u; recomp_jump(c, 0x60c01bu); return; }  /* 0060bfd9 JE 0x60c01b */
    c->eip = 0x60bfd9u; recomp_jump(c, 0x60bfdbu); return;
}
__attribute__((noinline)) void fn_0060bfdb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060bfdb MOV ECX,dword ptr [0xad51d4] */
    {   /* 0060bfe1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060bfe2 MOV ECX,EAX */
    {   /* 0060bfe4 CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x60bfe9u);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x60bfe4u; recomp_jump(c, 0x60bfe9u); return;
}
__attribute__((noinline)) void fn_0060bfe9(X86 *RECOMP_CTX c) {
    {   /* 0060bfe9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60bfebu; recomp_jump(c, 0x60c01bu); return; }  /* 0060bfeb JE 0x60c01b */
    c->eip = 0x60bfebu; recomp_jump(c, 0x60bfedu); return;
}
__attribute__((noinline)) void fn_0060bfed(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060bfed FILD dword ptr [ESP + 0x10] */
    {   /* 0060bff1 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bff3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060bff5 SUB ESP,0x8 */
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
    {   /* 0060bff8 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0060bffc MOV ECX,ESI */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060bffe FILD dword ptr [0xad53e8] */
    {   /* 0060c004 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c007 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c00cu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60c007u; recomp_jump(c, 0x60c00cu); return;
}
__attribute__((noinline)) void fn_0060c00c(X86 *RECOMP_CTX c) {
    {   /* 0060c00c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c00d CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c012u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c00du; recomp_jump(c, 0x60c012u); return;
}
__attribute__((noinline)) void fn_0060c012(X86 *RECOMP_CTX c) {
    {   /* 0060c012 ADD ESP,0x14 */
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
    {   /* 0060c015 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060c017 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60c017u; recomp_jump(c, 0x60c01bu); return;
}
__attribute__((noinline)) void fn_0060c01b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0060c01b MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0060c01e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c020u; recomp_jump(c, 0x60bfc0u); return; }  /* 0060c020 JNE 0x60bfc0 */
    c->eip = 0x60c020u; recomp_jump(c, 0x60c022u); return;
}
__attribute__((noinline)) void fn_0060c022(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0060c022 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0060c026 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c028u; recomp_jump(c, 0x60bf18u); return; }  /* 0060c028 JNE 0x60bf18 */
    c->eip = 0x60c028u; recomp_jump(c, 0x60c02eu); return;
}
__attribute__((noinline)) void fn_0060c02e(X86 *RECOMP_CTX c) {
    {   /* 0060c02e PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0060c030 MOV ECX,0xae4c60 */
    {   /* 0060c035 CALL 0x65e140 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c03au);
        recomp_call(c, 0x65e140u);
    }
    c->eip = 0x60c035u; recomp_jump(c, 0x60c03au); return;
}
__attribute__((noinline)) void fn_0060c03a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060c03a MOV ECX,EAX */
    {   /* 0060c03c CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c041u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x60c03cu; recomp_jump(c, 0x60c041u); return;
}
__attribute__((noinline)) void fn_0060c041(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0060c041 MOV ESI,EAX */
    {   /* 0060c043 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0060c045 MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x60c049u; recomp_jump(c, 0x60c19eu); return; }  /* 0060c049 JE 0x60c19e */
    c->eip = 0x60c049u; recomp_jump(c, 0x60c04fu); return;
}
__attribute__((noinline)) void fn_0060c04f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0060c04f MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0060c052 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c054u; recomp_jump(c, 0x60c05bu); return; }  /* 0060c054 JNE 0x60c05b */
    c->eip = 0x60c054u; recomp_jump(c, 0x60c056u); return;
}
__attribute__((noinline)) void fn_0060c056(X86 *RECOMP_CTX c) {
    {   /* 0060c056 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x60c059u; recomp_jump(c, 0x60c090u); return; }  /* 0060c059 JE 0x60c090 */
    c->eip = 0x60c059u; recomp_jump(c, 0x60c05bu); return;
}
__attribute__((noinline)) void fn_0060c05b(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060c05b FILD dword ptr [ESP + 0x10] */
    {   /* 0060c05f PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c061 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c063 SUB ESP,0x8 */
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
    {   /* 0060c066 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060c06a FILD dword ptr [0xad53e8] */
    {   /* 0060c070 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c073 PUSH 0xa2d4ec */
        uint32_t v_ = 0xa2d4ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c078 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c07du);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c078u; recomp_jump(c, 0x60c07du); return;
}
__attribute__((noinline)) void fn_0060c07d(X86 *RECOMP_CTX c) {
    {   /* 0060c07d ADD ESP,0x14 */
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
    {   /* 0060c080 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060c082 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60c086u; recomp_jump(c, 0x60c090u); return;  /* 0060c086 JMP 0x60c090 */
}
__attribute__((noinline)) void fn_0060c088(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0060c088 MOV ESI,dword ptr [ESP + 0x14] */
    c->r[4] = c->r[4];  /* 0060c08c LEA ESP,dword ptr [ESP] */
    c->eip = 0x60c08cu; recomp_jump(c, 0x60c090u); return;
}
__attribute__((noinline)) void fn_0060c090(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0060c090 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0060c093 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c095u; recomp_jump(c, 0x60c0a0u); return; }  /* 0060c095 JNE 0x60c0a0 */
    c->eip = 0x60c095u; recomp_jump(c, 0x60c097u); return;
}
__attribute__((noinline)) void fn_0060c097(X86 *RECOMP_CTX c) {
    {   /* 0060c097 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x60c09au; recomp_jump(c, 0x60c19eu); return; }  /* 0060c09a JE 0x60c19e */
    c->eip = 0x60c09au; recomp_jump(c, 0x60c0a0u); return;
}
__attribute__((noinline)) void fn_0060c0a0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0060c0a0 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[7]);  /* 0060c0a4 MOV EAX,dword ptr [EDI] */
    {   /* 0060c0a6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c0a8 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c0ad PUSH 0xab1ba0 */
        uint32_t v_ = 0xab1ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c0b2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c0b4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c0b5 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x60c0bau);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x60c0b5u; recomp_jump(c, 0x60c0bau); return;
}
__attribute__((noinline)) void fn_0060c0ba(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0060c0ba MOV EDX,dword ptr [EDI + 0x4] */
    c->r[6] = c->r[0];  /* 0060c0bd MOV ESI,EAX */
    {   /* 0060c0bf ADD ESP,0x14 */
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
    {   /* 0060c0c2 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0060c0c4 MOV dword ptr [ESP + 0x14],EDX */
    if (c->eflags_zf) { c->eip = 0x60c0c8u; recomp_jump(c, 0x60c192u); return; }  /* 0060c0c8 JE 0x60c192 */
    c->eip = 0x60c0c8u; recomp_jump(c, 0x60c0ceu); return;
}
__attribute__((noinline)) void fn_0060c0ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060c0ce MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c0d0 MOV ECX,ESI */
    {   /* 0060c0d2 CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c0d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c0d2u; recomp_jump(c, 0x60c0d8u); return;
}
__attribute__((noinline)) void fn_0060c0d8(X86 *RECOMP_CTX c) {
    {   /* 0060c0d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c0dau; recomp_jump(c, 0x60c11cu); return; }  /* 0060c0da JE 0x60c11c */
    c->eip = 0x60c0dau; recomp_jump(c, 0x60c0dcu); return;
}
__attribute__((noinline)) void fn_0060c0dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060c0dc MOV ECX,dword ptr [0xad51d4] */
    {   /* 0060c0e2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060c0e3 MOV ECX,EAX */
    {   /* 0060c0e5 CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c0eau);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x60c0e5u; recomp_jump(c, 0x60c0eau); return;
}
__attribute__((noinline)) void fn_0060c0ea(X86 *RECOMP_CTX c) {
    {   /* 0060c0ea TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c0ecu; recomp_jump(c, 0x60c11cu); return; }  /* 0060c0ec JE 0x60c11c */
    c->eip = 0x60c0ecu; recomp_jump(c, 0x60c0eeu); return;
}
__attribute__((noinline)) void fn_0060c0ee(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060c0ee FILD dword ptr [ESP + 0x10] */
    {   /* 0060c0f2 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c0f4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c0f6 SUB ESP,0x8 */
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
    {   /* 0060c0f9 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0060c0fd MOV ECX,ESI */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060c0ff FILD dword ptr [0xad53e8] */
    {   /* 0060c105 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c108 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c10du);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60c108u; recomp_jump(c, 0x60c10du); return;
}
__attribute__((noinline)) void fn_0060c10d(X86 *RECOMP_CTX c) {
    {   /* 0060c10d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c10e CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c113u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c10eu; recomp_jump(c, 0x60c113u); return;
}
__attribute__((noinline)) void fn_0060c113(X86 *RECOMP_CTX c) {
    {   /* 0060c113 ADD ESP,0x14 */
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
    {   /* 0060c116 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060c118 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60c118u; recomp_jump(c, 0x60c11cu); return;
}
__attribute__((noinline)) void fn_0060c11c(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 0060c11c LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 0060c11f CALL 0x41f5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c124u);
        recomp_call(c, 0x41f5f0u);
    }
    c->eip = 0x60c11fu; recomp_jump(c, 0x60c124u); return;
}
__attribute__((noinline)) void fn_0060c124(X86 *RECOMP_CTX c) {
    {   /* 0060c124 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c126u; recomp_jump(c, 0x60c192u); return; }  /* 0060c126 JE 0x60c192 */
    c->eip = 0x60c126u; recomp_jump(c, 0x60c128u); return;
}
__attribute__((noinline)) void fn_0060c128(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0xcu));  /* 0060c128 MOV EDI,dword ptr [EAX + 0xc] */
    {   /* 0060c12b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c12du; recomp_jump(c, 0x60c192u); return; }  /* 0060c12d JE 0x60c192 */
    c->eip = 0x60c12du; recomp_jump(c, 0x60c12fu); return;
}
__attribute__((noinline)) void fn_0060c12f(X86 *RECOMP_CTX c) {
    ;  /* 0060c12f NOP */
    c->eip = 0x60c12fu; recomp_jump(c, 0x60c130u); return;
}
__attribute__((noinline)) void fn_0060c130(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0060c130 MOV ESI,dword ptr [EDI] */
    {   /* 0060c132 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c134u; recomp_jump(c, 0x60c192u); return; }  /* 0060c134 JE 0x60c192 */
    c->eip = 0x60c134u; recomp_jump(c, 0x60c136u); return;
}
__attribute__((noinline)) void fn_0060c136(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0060c136 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0060c139 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c13bu; recomp_jump(c, 0x60c18bu); return; }  /* 0060c13b JE 0x60c18b */
    c->eip = 0x60c13bu; recomp_jump(c, 0x60c13du); return;
}
__attribute__((noinline)) void fn_0060c13d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060c13d MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c13f MOV ECX,ESI */
    {   /* 0060c141 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c147u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c141u; recomp_jump(c, 0x60c147u); return;
}
__attribute__((noinline)) void fn_0060c147(X86 *RECOMP_CTX c) {
    {   /* 0060c147 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c149u; recomp_jump(c, 0x60c18bu); return; }  /* 0060c149 JE 0x60c18b */
    c->eip = 0x60c149u; recomp_jump(c, 0x60c14bu); return;
}
__attribute__((noinline)) void fn_0060c14b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060c14b MOV ECX,dword ptr [0xad51d4] */
    {   /* 0060c151 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060c152 MOV ECX,EAX */
    {   /* 0060c154 CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c159u);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x60c154u; recomp_jump(c, 0x60c159u); return;
}
__attribute__((noinline)) void fn_0060c159(X86 *RECOMP_CTX c) {
    {   /* 0060c159 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c15bu; recomp_jump(c, 0x60c18bu); return; }  /* 0060c15b JE 0x60c18b */
    c->eip = 0x60c15bu; recomp_jump(c, 0x60c15du); return;
}
__attribute__((noinline)) void fn_0060c15d(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060c15d FILD dword ptr [ESP + 0x10] */
    {   /* 0060c161 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c163 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c165 SUB ESP,0x8 */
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
    {   /* 0060c168 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0060c16c MOV ECX,ESI */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060c16e FILD dword ptr [0xad53e8] */
    {   /* 0060c174 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c177 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c17cu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60c177u; recomp_jump(c, 0x60c17cu); return;
}
__attribute__((noinline)) void fn_0060c17c(X86 *RECOMP_CTX c) {
    {   /* 0060c17c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c17d CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c182u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c17du; recomp_jump(c, 0x60c182u); return;
}
__attribute__((noinline)) void fn_0060c182(X86 *RECOMP_CTX c) {
    {   /* 0060c182 ADD ESP,0x14 */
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
    {   /* 0060c185 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060c187 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60c187u; recomp_jump(c, 0x60c18bu); return;
}
__attribute__((noinline)) void fn_0060c18b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0060c18b MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0060c18e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c190u; recomp_jump(c, 0x60c130u); return; }  /* 0060c190 JNE 0x60c130 */
    c->eip = 0x60c190u; recomp_jump(c, 0x60c192u); return;
}
__attribute__((noinline)) void fn_0060c192(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0060c192 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0060c196 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c198u; recomp_jump(c, 0x60c088u); return; }  /* 0060c198 JNE 0x60c088 */
    c->eip = 0x60c198u; recomp_jump(c, 0x60c19eu); return;
}
__attribute__((noinline)) void fn_0060c19e(X86 *RECOMP_CTX c) {
    {   /* 0060c19e PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 0060c1a0 MOV ECX,0xae4c60 */
    {   /* 0060c1a5 CALL 0x65e140 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c1aau);
        recomp_call(c, 0x65e140u);
    }
    c->eip = 0x60c1a5u; recomp_jump(c, 0x60c1aau); return;
}
__attribute__((noinline)) void fn_0060c1aa(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060c1aa MOV ECX,EAX */
    {   /* 0060c1ac CALL 0x4cd130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c1b1u);
        recomp_call(c, 0x4cd130u);
    }
    c->eip = 0x60c1acu; recomp_jump(c, 0x60c1b1u); return;
}
__attribute__((noinline)) void fn_0060c1b1(X86 *RECOMP_CTX c) {
    {   /* 0060c1b1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0060c1b3 MOV dword ptr [ESP + 0x14],EAX */
    if (c->eflags_zf) { c->eip = 0x60c1b7u; recomp_jump(c, 0x60c6a3u); return; }  /* 0060c1b7 JE 0x60c6a3 */
    c->eip = 0x60c1b7u; recomp_jump(c, 0x60c1bdu); return;
}
__attribute__((noinline)) void fn_0060c1bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0060c1bd MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0060c1c0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c1c2u; recomp_jump(c, 0x60c1c9u); return; }  /* 0060c1c2 JNE 0x60c1c9 */
    c->eip = 0x60c1c2u; recomp_jump(c, 0x60c1c4u); return;
}
__attribute__((noinline)) void fn_0060c1c4(X86 *RECOMP_CTX c) {
    {   /* 0060c1c4 CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x60c1c7u; recomp_jump(c, 0x60c1f4u); return; }  /* 0060c1c7 JE 0x60c1f4 */
    c->eip = 0x60c1c7u; recomp_jump(c, 0x60c1c9u); return;
}
__attribute__((noinline)) void fn_0060c1c9(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060c1c9 FILD dword ptr [ESP + 0x10] */
    {   /* 0060c1cd PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c1cf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c1d1 SUB ESP,0x8 */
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
    {   /* 0060c1d4 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060c1d8 FILD dword ptr [0xad53e8] */
    {   /* 0060c1de FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c1e1 PUSH 0xa2d4c4 */
        uint32_t v_ = 0xa2d4c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c1e6 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c1ebu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c1e6u; recomp_jump(c, 0x60c1ebu); return;
}
__attribute__((noinline)) void fn_0060c1eb(X86 *RECOMP_CTX c) {
    {   /* 0060c1eb ADD ESP,0x14 */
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
    {   /* 0060c1ee ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060c1f0 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60c1f0u; recomp_jump(c, 0x60c1f4u); return;
}
__attribute__((noinline)) void fn_0060c1f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0060c1f4 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 0060c1f8 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 0060c1fb TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c1fdu; recomp_jump(c, 0x60c208u); return; }  /* 0060c1fd JNE 0x60c208 */
    c->eip = 0x60c1fdu; recomp_jump(c, 0x60c1ffu); return;
}
__attribute__((noinline)) void fn_0060c1ff(X86 *RECOMP_CTX c) {
    {   /* 0060c1ff CMP dword ptr [EAX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x60c202u; recomp_jump(c, 0x60c6a3u); return; }  /* 0060c202 JE 0x60c6a3 */
    c->eip = 0x60c202u; recomp_jump(c, 0x60c208u); return;
}
__attribute__((noinline)) void fn_0060c208(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 0060c208 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[0] = rd32(c->r[7]);  /* 0060c20c MOV EAX,dword ptr [EDI] */
    {   /* 0060c20e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c210 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c215 PUSH 0xab1ba0 */
        uint32_t v_ = 0xab1ba0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c21a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c21c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c21d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x60c222u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x60c21du; recomp_jump(c, 0x60c222u); return;
}
__attribute__((noinline)) void fn_0060c222(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 0060c222 MOV EDX,dword ptr [EDI + 0x4] */
    c->r[6] = c->r[0];  /* 0060c225 MOV ESI,EAX */
    {   /* 0060c227 ADD ESP,0x14 */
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
    {   /* 0060c22a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 0060c22c MOV dword ptr [ESP + 0x14],EDX */
    if (c->eflags_zf) { c->eip = 0x60c230u; recomp_jump(c, 0x60c2f9u); return; }  /* 0060c230 JE 0x60c2f9 */
    c->eip = 0x60c230u; recomp_jump(c, 0x60c236u); return;
}
__attribute__((noinline)) void fn_0060c236(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060c236 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c238 MOV ECX,ESI */
    {   /* 0060c23a CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c240u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c23au; recomp_jump(c, 0x60c240u); return;
}
__attribute__((noinline)) void fn_0060c240(X86 *RECOMP_CTX c) {
    {   /* 0060c240 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c242u; recomp_jump(c, 0x60c284u); return; }  /* 0060c242 JE 0x60c284 */
    c->eip = 0x60c242u; recomp_jump(c, 0x60c244u); return;
}
__attribute__((noinline)) void fn_0060c244(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060c244 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0060c24a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060c24b MOV ECX,EAX */
    {   /* 0060c24d CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c252u);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x60c24du; recomp_jump(c, 0x60c252u); return;
}
__attribute__((noinline)) void fn_0060c252(X86 *RECOMP_CTX c) {
    {   /* 0060c252 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c254u; recomp_jump(c, 0x60c284u); return; }  /* 0060c254 JE 0x60c284 */
    c->eip = 0x60c254u; recomp_jump(c, 0x60c256u); return;
}
__attribute__((noinline)) void fn_0060c256(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060c256 FILD dword ptr [ESP + 0x10] */
    {   /* 0060c25a PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c25c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c25e SUB ESP,0x8 */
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
    {   /* 0060c261 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0060c265 MOV ECX,ESI */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060c267 FILD dword ptr [0xad53e8] */
    {   /* 0060c26d FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c270 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c275u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60c270u; recomp_jump(c, 0x60c275u); return;
}
__attribute__((noinline)) void fn_0060c275(X86 *RECOMP_CTX c) {
    {   /* 0060c275 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c276 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c27bu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c276u; recomp_jump(c, 0x60c27bu); return;
}
__attribute__((noinline)) void fn_0060c27b(X86 *RECOMP_CTX c) {
    {   /* 0060c27b ADD ESP,0x14 */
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
    {   /* 0060c27e ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060c280 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60c280u; recomp_jump(c, 0x60c284u); return;
}
__attribute__((noinline)) void fn_0060c284(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 0060c284 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 0060c287 CALL 0x41f5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c28cu);
        recomp_call(c, 0x41f5f0u);
    }
    c->eip = 0x60c287u; recomp_jump(c, 0x60c28cu); return;
}
__attribute__((noinline)) void fn_0060c28c(X86 *RECOMP_CTX c) {
    {   /* 0060c28c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c28eu; recomp_jump(c, 0x60c2f9u); return; }  /* 0060c28e JE 0x60c2f9 */
    c->eip = 0x60c28eu; recomp_jump(c, 0x60c290u); return;
}
__attribute__((noinline)) void fn_0060c290(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[0] + 0xcu));  /* 0060c290 MOV EDI,dword ptr [EAX + 0xc] */
    {   /* 0060c293 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c295u; recomp_jump(c, 0x60c2f9u); return; }  /* 0060c295 JE 0x60c2f9 */
    c->eip = 0x60c295u; recomp_jump(c, 0x60c297u); return;
}
__attribute__((noinline)) void fn_0060c297(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[7]);  /* 0060c297 MOV ESI,dword ptr [EDI] */
    {   /* 0060c299 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c29bu; recomp_jump(c, 0x60c2f9u); return; }  /* 0060c29b JE 0x60c2f9 */
    c->eip = 0x60c29bu; recomp_jump(c, 0x60c29du); return;
}
__attribute__((noinline)) void fn_0060c29d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 0060c29d MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 0060c2a0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c2a2u; recomp_jump(c, 0x60c2f2u); return; }  /* 0060c2a2 JE 0x60c2f2 */
    c->eip = 0x60c2a2u; recomp_jump(c, 0x60c2a4u); return;
}
__attribute__((noinline)) void fn_0060c2a4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060c2a4 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c2a6 MOV ECX,ESI */
    {   /* 0060c2a8 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c2aeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c2a8u; recomp_jump(c, 0x60c2aeu); return;
}
__attribute__((noinline)) void fn_0060c2ae(X86 *RECOMP_CTX c) {
    {   /* 0060c2ae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c2b0u; recomp_jump(c, 0x60c2f2u); return; }  /* 0060c2b0 JE 0x60c2f2 */
    c->eip = 0x60c2b0u; recomp_jump(c, 0x60c2b2u); return;
}
__attribute__((noinline)) void fn_0060c2b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 0060c2b2 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0060c2b8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0060c2b9 MOV ECX,EAX */
    {   /* 0060c2bb CALL 0x604290 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c2c0u);
        recomp_call(c, 0x604290u);
    }
    c->eip = 0x60c2bbu; recomp_jump(c, 0x60c2c0u); return;
}
__attribute__((noinline)) void fn_0060c2c0(X86 *RECOMP_CTX c) {
    {   /* 0060c2c0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c2c2u; recomp_jump(c, 0x60c2f2u); return; }  /* 0060c2c2 JE 0x60c2f2 */
    c->eip = 0x60c2c2u; recomp_jump(c, 0x60c2c4u); return;
}
__attribute__((noinline)) void fn_0060c2c4(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060c2c4 FILD dword ptr [ESP + 0x10] */
    {   /* 0060c2c8 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c2ca PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c2cc SUB ESP,0x8 */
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
    {   /* 0060c2cf FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0060c2d3 MOV ECX,ESI */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060c2d5 FILD dword ptr [0xad53e8] */
    {   /* 0060c2db FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c2de CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c2e3u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60c2deu; recomp_jump(c, 0x60c2e3u); return;
}
__attribute__((noinline)) void fn_0060c2e3(X86 *RECOMP_CTX c) {
    {   /* 0060c2e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c2e4 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c2e9u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c2e4u; recomp_jump(c, 0x60c2e9u); return;
}
__attribute__((noinline)) void fn_0060c2e9(X86 *RECOMP_CTX c) {
    {   /* 0060c2e9 ADD ESP,0x14 */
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
    {   /* 0060c2ec ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 0060c2ee MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x60c2eeu; recomp_jump(c, 0x60c2f2u); return;
}
__attribute__((noinline)) void fn_0060c2f2(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0060c2f2 MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0060c2f5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c2f7u; recomp_jump(c, 0x60c297u); return; }  /* 0060c2f7 JNE 0x60c297 */
    c->eip = 0x60c2f7u; recomp_jump(c, 0x60c2f9u); return;
}
__attribute__((noinline)) void fn_0060c2f9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 0060c2f9 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 0060c2fd TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c2ffu; recomp_jump(c, 0x60c1f4u); return; }  /* 0060c2ff JNE 0x60c1f4 */
    c->eip = 0x60c2ffu; recomp_jump(c, 0x60c305u); return;
}
__attribute__((noinline)) void fn_0060c305(X86 *RECOMP_CTX c) {
    c->eip = 0x60c305u; recomp_jump(c, 0x60c6a3u); return;  /* 0060c305 JMP 0x60c6a3 */
}
__attribute__((noinline)) void fn_0060c30a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0060c30a MOV EDX,dword ptr [EDI] */
    {   /* 0060c30c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060c30e MOV ECX,EDI */
    {   /* 0060c310 CALL dword ptr [EDX + 0x334] */
        uint32_t t_ = rd32((c->r[2] + 0x334u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c316u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c310u; recomp_jump(c, 0x60c316u); return;
}
__attribute__((noinline)) void fn_0060c316(X86 *RECOMP_CTX c) {
    {   /* 0060c316 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c318u; recomp_jump(c, 0x60c346u); return; }  /* 0060c318 JNE 0x60c346 */
    c->eip = 0x60c318u; recomp_jump(c, 0x60c31au); return;
}
__attribute__((noinline)) void fn_0060c31a(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060c31a FILD dword ptr [ESP + 0x10] */
    {   /* 0060c31e PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c320 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c322 SUB ESP,0x8 */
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
    {   /* 0060c325 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060c329 FILD dword ptr [0xad53e8] */
    {   /* 0060c32f FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c332 PUSH 0xa2d4a4 */
        uint32_t v_ = 0xa2d4a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c337 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c33cu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c337u; recomp_jump(c, 0x60c33cu); return;
}
__attribute__((noinline)) void fn_0060c33c(X86 *RECOMP_CTX c) {
    {   /* 0060c33c ADD ESP,0x14 */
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
    {   /* 0060c33f ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    c->eip = 0x60c341u; recomp_jump(c, 0x60c6a3u); return;  /* 0060c341 JMP 0x60c6a3 */
}
__attribute__((noinline)) void fn_0060c346(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0060c346 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060c348 MOV ECX,EDI */
    {   /* 0060c34a CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c350u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c34au; recomp_jump(c, 0x60c350u); return;
}
__attribute__((noinline)) void fn_0060c350(X86 *RECOMP_CTX c) {
    {   /* 0060c350 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c352u; recomp_jump(c, 0x60c380u); return; }  /* 0060c352 JNE 0x60c380 */
    c->eip = 0x60c352u; recomp_jump(c, 0x60c354u); return;
}
__attribute__((noinline)) void fn_0060c354(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060c354 FILD dword ptr [ESP + 0x10] */
    {   /* 0060c358 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c35a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c35c SUB ESP,0x8 */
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
    {   /* 0060c35f FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060c363 FILD dword ptr [0xad53e8] */
    {   /* 0060c369 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c36c PUSH 0xa2d464 */
        uint32_t v_ = 0xa2d464u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c371 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c376u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c371u; recomp_jump(c, 0x60c376u); return;
}
__attribute__((noinline)) void fn_0060c376(X86 *RECOMP_CTX c) {
    {   /* 0060c376 ADD ESP,0x14 */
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
    {   /* 0060c379 ADD EBX,EBP */
        uint32_t a_ = c->r[3], b_ = c->r[5];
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
    c->eip = 0x60c37bu; recomp_jump(c, 0x60c6a3u); return;  /* 0060c37b JMP 0x60c6a3 */
}
__attribute__((noinline)) void fn_0060c380(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0060c380 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060c382 MOV ECX,EDI */
    {   /* 0060c384 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c38au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c384u; recomp_jump(c, 0x60c38au); return;
}
__attribute__((noinline)) void fn_0060c38a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0060c38a MOV EBX,EAX */
    c->r[0] = (c->r[4] + 0x18u);  /* 0060c38c LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 0060c390 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x14u);  /* 0060c391 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 0060c395 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c396 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c397 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0060c399 MOV ECX,EBX */
    {   /* 0060c39b CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c3a0u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60c39bu; recomp_jump(c, 0x60c3a0u); return;
}
__attribute__((noinline)) void fn_0060c3a0(X86 *RECOMP_CTX c) {
    {   /* 0060c3a0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c3a1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c3a2 CALL 0x606750 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c3a7u);
        recomp_call(c, 0x606750u);
    }
    c->eip = 0x60c3a2u; recomp_jump(c, 0x60c3a7u); return;
}
__attribute__((noinline)) void fn_0060c3a7(X86 *RECOMP_CTX c) {
    {   /* 0060c3a7 ADD ESP,0x18 */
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
    c->r[1] = c->r[3];  /* 0060c3aa MOV ECX,EBX */
    {   /* 0060c3ac CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c3b1u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60c3acu; recomp_jump(c, 0x60c3b1u); return;
}
__attribute__((noinline)) void fn_0060c3b1(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x18u)));  /* 0060c3b1 FILD dword ptr [ESP + 0x18] */
    {   /* 0060c3b5 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c3b7 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c3b9 SUB ESP,0x8 */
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
    {   /* 0060c3bc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060c3be FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { c->eip = 0x60c3c2u; recomp_jump(c, 0x60c3f4u); return; }  /* 0060c3c2 JNE 0x60c3f4 */
    c->eip = 0x60c3c2u; recomp_jump(c, 0x60c3c4u); return;
}
__attribute__((noinline)) void fn_0060c3c4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad53e8u);  /* 0060c3c4 MOV EAX,dword ptr [0xad53e8] */
    c->r[2] = 0x500u;  /* 0060c3c9 MOV EDX,0x500 */
    {   /* 0060c3ce SUB EDX,EAX */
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[2]));  /* 0060c3d0 MOV dword ptr [ESP + 0x30],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0060c3d4 FILD dword ptr [ESP + 0x30] */
    {   /* 0060c3d8 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c3db PUSH 0xa2d448 */
        uint32_t v_ = 0xa2d448u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c3e0 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c3e5u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c3e0u; recomp_jump(c, 0x60c3e5u); return;
}
__attribute__((noinline)) void fn_0060c3e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0060c3e5 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0060c3e9 ADD ESP,0x14 */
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
    {   /* 0060c3ec ADD EAX,EBP */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0060c3ee MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x60c3f2u; recomp_jump(c, 0x60c44bu); return;  /* 0060c3f2 JMP 0x60c44b */
}
__attribute__((noinline)) void fn_0060c3f4(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xad53e8u);  /* 0060c3f4 MOV ESI,dword ptr [0xad53e8] */
    c->r[0] = 0x500u;  /* 0060c3fa MOV EAX,0x500 */
    {   /* 0060c3ff SUB EAX,ESI */
        uint32_t a_ = c->r[0], b_ = c->r[6];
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
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 0060c401 MOV dword ptr [ESP + 0x30],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x30u)));  /* 0060c405 FILD dword ptr [ESP + 0x30] */
    c->r[1] = c->r[3];  /* 0060c409 MOV ECX,EBX */
    {   /* 0060c40b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c40e CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c413u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60c40eu; recomp_jump(c, 0x60c413u); return;
}
__attribute__((noinline)) void fn_0060c413(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060c413 MOV ECX,EAX */
    {   /* 0060c415 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c41au);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60c415u; recomp_jump(c, 0x60c41au); return;
}
__attribute__((noinline)) void fn_0060c41a(X86 *RECOMP_CTX c) {
    {   /* 0060c41a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c41b CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c420u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c41bu; recomp_jump(c, 0x60c420u); return;
}
__attribute__((noinline)) void fn_0060c420(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x2cu));  /* 0060c420 MOV ESI,dword ptr [ESP + 0x2c] */
    {   /* 0060c424 ADD ESP,0x14 */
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
    c->r[1] = (c->r[4] + 0x18u);  /* 0060c427 LEA ECX,dword ptr [ESP + 0x18] */
    {   /* 0060c42b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x14u);  /* 0060c42c LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 0060c430 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c431 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c432 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c434 ADD ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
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
    {   /* 0060c436 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0060c437 MOV ECX,EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[6]));  /* 0060c439 MOV dword ptr [ESP + 0x2c],ESI */
    {   /* 0060c43d CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c442u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60c43du; recomp_jump(c, 0x60c442u); return;
}
__attribute__((noinline)) void fn_0060c442(X86 *RECOMP_CTX c) {
    {   /* 0060c442 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c443 CALL 0x606750 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c448u);
        recomp_call(c, 0x606750u);
    }
    c->eip = 0x60c443u; recomp_jump(c, 0x60c448u); return;
}
__attribute__((noinline)) void fn_0060c448(X86 *RECOMP_CTX c) {
    {   /* 0060c448 ADD ESP,0x18 */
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
    c->eip = 0x60c448u; recomp_jump(c, 0x60c44bu); return;
}
__attribute__((noinline)) void fn_0060c44b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x40u));  /* 0060c44b MOV ECX,dword ptr [EBX + 0x40] */
    {   /* 0060c44e CALL 0x4ae8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c453u);
        recomp_call(c, 0x4ae8e0u);
    }
    c->eip = 0x60c44eu; recomp_jump(c, 0x60c453u); return;
}
__attribute__((noinline)) void fn_0060c453(X86 *RECOMP_CTX c) {
    {   /* 0060c453 CMP EAX,0x1 */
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
    if (c->eflags_cf) { c->eip = 0x60c456u; recomp_jump(c, 0x60c4fcu); return; }  /* 0060c456 JB 0x60c4fc */
    c->eip = 0x60c456u; recomp_jump(c, 0x60c45cu); return;
}
__attribute__((noinline)) void fn_0060c45c(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060c45c FILD dword ptr [ESP + 0x10] */
    {   /* 0060c460 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c462 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c464 SUB ESP,0x8 */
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
    {   /* 0060c467 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060c46b FILD dword ptr [0xad53e8] */
    {   /* 0060c471 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c474 PUSH 0xa2d438 */
        uint32_t v_ = 0xa2d438u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c479 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c47eu);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c479u; recomp_jump(c, 0x60c47eu); return;
}
__attribute__((noinline)) void fn_0060c47e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0060c47e MOV ECX,dword ptr [ESP + 0x24] */
    c->r[6] = rd32((c->r[3] + 0x40u));  /* 0060c482 MOV ESI,dword ptr [EBX + 0x40] */
    {   /* 0060c485 ADD ECX,EBP */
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
    {   /* 0060c487 ADD ESP,0x14 */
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
    {   /* 0060c48a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 0060c48c MOV dword ptr [ESP + 0x10],ECX */
    if (c->eflags_zf) { c->eip = 0x60c490u; recomp_jump(c, 0x60c4fcu); return; }  /* 0060c490 JE 0x60c4fc */
    c->eip = 0x60c490u; recomp_jump(c, 0x60c492u); return;
}
__attribute__((noinline)) void fn_0060c492(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0060c492 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0060c495 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c497u; recomp_jump(c, 0x60c49eu); return; }  /* 0060c497 JNE 0x60c49e */
    c->eip = 0x60c497u; recomp_jump(c, 0x60c499u); return;
}
__attribute__((noinline)) void fn_0060c499(X86 *RECOMP_CTX c) {
    {   /* 0060c499 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x60c49cu; recomp_jump(c, 0x60c4fcu); return; }  /* 0060c49c JE 0x60c4fc */
    c->eip = 0x60c49cu; recomp_jump(c, 0x60c49eu); return;
}
__attribute__((noinline)) void fn_0060c49e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060c49e MOV EAX,dword ptr [ESI] */
    {   /* 0060c4a0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c4a2u; recomp_jump(c, 0x60c4f5u); return; }  /* 0060c4a2 JE 0x60c4f5 */
    c->eip = 0x60c4a2u; recomp_jump(c, 0x60c4a4u); return;
}
__attribute__((noinline)) void fn_0060c4a4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0060c4a4 MOV ECX,dword ptr [EAX] */
    {   /* 0060c4a6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c4a8u; recomp_jump(c, 0x60c4f5u); return; }  /* 0060c4a8 JE 0x60c4f5 */
    c->eip = 0x60c4a8u; recomp_jump(c, 0x60c4aau); return;
}
__attribute__((noinline)) void fn_0060c4aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0060c4aa MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 0060c4ad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c4ae CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c4b3u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60c4aeu; recomp_jump(c, 0x60c4b3u); return;
}
__attribute__((noinline)) void fn_0060c4b3(X86 *RECOMP_CTX c) {
    {   /* 0060c4b3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x48u);  /* 0060c4b4 LEA EAX,dword ptr [ESP + 0x48] */
    {   /* 0060c4b8 PUSH 0xa2d430 */
        uint32_t v_ = 0xa2d430u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c4bd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c4be CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c4c3u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x60c4beu; recomp_jump(c, 0x60c4c3u); return;
}
__attribute__((noinline)) void fn_0060c4c3(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0060c4c3 FILD dword ptr [ESP + 0x20] */
    {   /* 0060c4c7 ADD ESP,0x10 */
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
    {   /* 0060c4ca PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c4cc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c4ce SUB ESP,0x8 */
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
    {   /* 0060c4d1 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x50u);  /* 0060c4d5 LEA ECX,dword ptr [ESP + 0x50] */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060c4d9 FILD dword ptr [0xad53e8] */
    {   /* 0060c4df FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c4e2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c4e3 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c4e8u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c4e3u; recomp_jump(c, 0x60c4e8u); return;
}
__attribute__((noinline)) void fn_0060c4e8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0060c4e8 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0060c4ec ADD ESP,0x14 */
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
    {   /* 0060c4ef ADD EAX,EBP */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0060c4f1 MOV dword ptr [ESP + 0x10],EAX */
    c->eip = 0x60c4f1u; recomp_jump(c, 0x60c4f5u); return;
}
__attribute__((noinline)) void fn_0060c4f5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 0060c4f5 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 0060c4f8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c4fau; recomp_jump(c, 0x60c492u); return; }  /* 0060c4fa JNE 0x60c492 */
    c->eip = 0x60c4fau; recomp_jump(c, 0x60c4fcu); return;
}
__attribute__((noinline)) void fn_0060c4fc(X86 *RECOMP_CTX c) {
    {   /* 0060c4fc ADD EBX,0x15c */
        uint32_t a_ = c->r[3], b_ = 0x15cu;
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0060c502 MOV dword ptr [ESP + 0x1c],EBX */
    if (c->eflags_zf) { c->eip = 0x60c506u; recomp_jump(c, 0x60c610u); return; }  /* 0060c506 JE 0x60c610 */
    c->eip = 0x60c506u; recomp_jump(c, 0x60c50cu); return;
}
__attribute__((noinline)) void fn_0060c50c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xad53e8u);  /* 0060c50c MOV ESI,dword ptr [0xad53e8] */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060c512 FILD dword ptr [0xad53e8] */
    c->r[2] = 0x500u;  /* 0060c518 MOV EDX,0x500 */
    {   /* 0060c51d SUB EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 0060c51f MOV dword ptr [ESP + 0x20],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0060c523 FILD dword ptr [ESP + 0x20] */
    {   /* 0060c527 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c529 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0060c52b FSUB ST1 */
    {   /* 0060c52d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c52e FMUL float ptr [0x9eb534] */
        double v_ = (double)rdf32(0x9eb534u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 0060c534 FADD ST1 */
    {   /* 0060c536 FSTP float ptr [ESP + 0x2c] */
        wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x2cu));  /* 0060c53a MOV EBX,dword ptr [ESP + 0x2c] */
    fdrop(c);  /* 0060c53e FSTP ST0 */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x20u)));  /* 0060c540 FILD dword ptr [ESP + 0x20] */
    {   /* 0060c544 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c547 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c548 PUSH 0xa2d428 */
        uint32_t v_ = 0xa2d428u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c54d CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c552u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c54du; recomp_jump(c, 0x60c552u); return;
}
__attribute__((noinline)) void fn_0060c552(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0060c552 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0060c556 ADD ESP,0x14 */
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
    {   /* 0060c559 ADD EAX,EBP */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0060c55b MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0060c55f MOV EAX,dword ptr [ESP + 0x1c] */
    c->eip = 0x60c55fu; recomp_jump(c, 0x60c563u); return;
}
__attribute__((noinline)) void fn_0060c563(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[0]);  /* 0060c563 MOV ESI,dword ptr [EAX] */
    {   /* 0060c565 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 0060c567 MOV EAX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 0060c56a MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x60c56eu; recomp_jump(c, 0x60c608u); return; }  /* 0060c56e JE 0x60c608 */
    c->eip = 0x60c56eu; recomp_jump(c, 0x60c574u); return;
}
__attribute__((noinline)) void fn_0060c574(X86 *RECOMP_CTX c) {
    {   /* 0060c574 CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x60c576u; recomp_jump(c, 0x60c608u); return; }  /* 0060c576 JE 0x60c608 */
    c->eip = 0x60c576u; recomp_jump(c, 0x60c57cu); return;
}
__attribute__((noinline)) void fn_0060c57c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060c57c MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c57e MOV ECX,ESI */
    {   /* 0060c580 CALL dword ptr [EAX + 0x330] */
        uint32_t t_ = rd32((c->r[0] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c586u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c580u; recomp_jump(c, 0x60c586u); return;
}
__attribute__((noinline)) void fn_0060c586(X86 *RECOMP_CTX c) {
    {   /* 0060c586 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c588u; recomp_jump(c, 0x60c5a6u); return; }  /* 0060c588 JE 0x60c5a6 */
    c->eip = 0x60c588u; recomp_jump(c, 0x60c58au); return;
}
__attribute__((noinline)) void fn_0060c58a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060c58a MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c58c MOV ECX,ESI */
    {   /* 0060c58e CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c594u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c58eu; recomp_jump(c, 0x60c594u); return;
}
__attribute__((noinline)) void fn_0060c594(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[0] + 0xccu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ecd28u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    {   /* 0060c5a0 FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x60c5a4u; recomp_jump(c, 0x60c5aeu); return;  /* 0060c5a4 JMP 0x60c5ae */
}
__attribute__((noinline)) void fn_0060c5a6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 0060c5a6 MOV dword ptr [ESP + 0x20],0x0 */
    c->eip = 0x60c5a6u; recomp_jump(c, 0x60c5aeu); return;
}
__attribute__((noinline)) void fn_0060c5ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060c5ae MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c5b0 MOV ECX,ESI */
    {   /* 0060c5b2 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c5b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c5b2u; recomp_jump(c, 0x60c5b8u); return;
}
__attribute__((noinline)) void fn_0060c5b8(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 0060c5b8 FLD float ptr [ESP + 0x20] */
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 0060c5bc MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 0060c5bf SUB ESP,0x8 */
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
    {   /* 0060c5c2 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0060c5c5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060c5c6 MOV ECX,ESI */
    {   /* 0060c5c8 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c5cdu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x60c5c8u; recomp_jump(c, 0x60c5cdu); return;
}
__attribute__((noinline)) void fn_0060c5cd(X86 *RECOMP_CTX c) {
    {   /* 0060c5cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x50u);  /* 0060c5ce LEA ECX,dword ptr [ESP + 0x50] */
    {   /* 0060c5d2 PUSH 0xa2d410 */
        uint32_t v_ = 0xa2d410u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c5d7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c5d8 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c5ddu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x60c5d8u; recomp_jump(c, 0x60c5ddu); return;
}
__attribute__((noinline)) void fn_0060c5dd(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x2cu)));  /* 0060c5dd FILD dword ptr [ESP + 0x2c] */
    {   /* 0060c5e1 ADD ESP,0x18 */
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
    {   /* 0060c5e4 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c5e6 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c5e8 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c5e9 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (c->r[4] + 0x4cu);  /* 0060c5ec LEA EDX,dword ptr [ESP + 0x4c] */
    {   /* 0060c5f0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c5f1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c5f2 CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c5f7u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c5f2u; recomp_jump(c, 0x60c5f7u); return;
}
__attribute__((noinline)) void fn_0060c5f7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0060c5f7 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0060c5fb ADD ESP,0x14 */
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
    {   /* 0060c5fe ADD EAX,EBP */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0060c600 MOV dword ptr [ESP + 0x14],EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0060c604 MOV EAX,dword ptr [ESP + 0x1c] */
    c->eip = 0x60c604u; recomp_jump(c, 0x60c608u); return;
}
__attribute__((noinline)) void fn_0060c608(X86 *RECOMP_CTX c) {
    {   /* 0060c608 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c60au; recomp_jump(c, 0x60c563u); return; }  /* 0060c60a JNE 0x60c563 */
    c->eip = 0x60c60au; recomp_jump(c, 0x60c610u); return;
}
__attribute__((noinline)) void fn_0060c610(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 0060c610 MOV EAX,dword ptr [EDI] */
    c->r[1] = (c->r[4] + 0x28u);  /* 0060c612 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 0060c616 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060c617 MOV ECX,EDI */
    {   /* 0060c619 CALL dword ptr [EAX + 0x15c] */
        uint32_t t_ = rd32((c->r[0] + 0x15cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60c61fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c619u; recomp_jump(c, 0x60c61fu); return;
}
__attribute__((noinline)) void fn_0060c61f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0060c61f MOV EDX,dword ptr [EDI] */
    c->r[0] = (c->r[4] + 0x34u);  /* 0060c621 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 0060c625 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060c626 MOV ECX,EDI */
    {   /* 0060c628 CALL dword ptr [EDX + 0x158] */
        uint32_t t_ = rd32((c->r[2] + 0x158u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c62eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c628u; recomp_jump(c, 0x60c62eu); return;
}
__attribute__((noinline)) void fn_0060c62e(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 0060c62e FLD float ptr [ESP + 0x30] */
    {   /* 0060c632 SUB ESP,0x30 */
        uint32_t a_ = c->r[4], b_ = 0x30u;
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
    {   /* 0060c635 FSTP double ptr [ESP + 0x28] */
        wrf64((c->r[4] + 0x28u), ST(c, 0));
        fdrop(c);
    }
    c->r[1] = (c->r[4] + 0x70u);  /* 0060c639 LEA ECX,dword ptr [ESP + 0x70] */
    fpush(c, (double)rdf32((c->r[4] + 0x5cu)));  /* 0060c63d FLD float ptr [ESP + 0x5c] */
    {   /* 0060c641 FSTP double ptr [ESP + 0x20] */
        wrf64((c->r[4] + 0x20u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x58u)));  /* 0060c645 FLD float ptr [ESP + 0x58] */
    {   /* 0060c649 FSTP double ptr [ESP + 0x18] */
        wrf64((c->r[4] + 0x18u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x6cu)));  /* 0060c64d FLD float ptr [ESP + 0x6c] */
    {   /* 0060c651 FSTP double ptr [ESP + 0x10] */
        wrf64((c->r[4] + 0x10u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x68u)));  /* 0060c655 FLD float ptr [ESP + 0x68] */
    {   /* 0060c659 FSTP double ptr [ESP + 0x8] */
        wrf64((c->r[4] + 0x8u), ST(c, 0));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x64u)));  /* 0060c65d FLD float ptr [ESP + 0x64] */
    {   /* 0060c661 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0060c664 PUSH 0xa2d3e0 */
        uint32_t v_ = 0xa2d3e0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c669 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c66a CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c66fu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x60c66au; recomp_jump(c, 0x60c66fu); return;
}
__attribute__((noinline)) void fn_0060c66f(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x48u)));  /* 0060c66f FILD dword ptr [ESP + 0x48] */
    {   /* 0060c673 ADD ESP,0x38 */
        uint32_t a_ = c->r[4], b_ = 0x38u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060c676 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c678 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c67a SUB ESP,0x8 */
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
    {   /* 0060c67d FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = (c->r[4] + 0x50u);  /* 0060c681 LEA EDX,dword ptr [ESP + 0x50] */
    fpush_int(c, (int32_t)rd32(0xad53e8u));  /* 0060c685 FILD dword ptr [0xad53e8] */
    {   /* 0060c68b FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060c68e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c68f CALL 0x56ee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c694u);
        recomp_call(c, 0x56ee20u);
    }
    c->eip = 0x60c68fu; recomp_jump(c, 0x60c694u); return;
}
__attribute__((noinline)) void fn_0060c694(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0060c694 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0060c698 ADD ESP,0x14 */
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
    {   /* 0060c69b ADD EAX,EBP */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 0060c69d MOV dword ptr [ESP + 0x10],EAX */
    c->r[3] = c->r[0];  /* 0060c6a1 MOV EBX,EAX */
    c->eip = 0x60c6a1u; recomp_jump(c, 0x60c6a3u); return;
}
__attribute__((noinline)) void fn_0060c6a3(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x124u));  /* 0060c6a3 MOV EAX,dword ptr [ESP + 0x124] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0060c6aa MOV ECX,dword ptr [ESP + 0x18] */
    c->r[2] = rd32((c->r[4] + 0x128u));  /* 0060c6ae MOV EDX,dword ptr [ESP + 0x128] */
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0060c6b5 MOV dword ptr [EAX],EBX */
    {   /* 0060c6b7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[2], (uint32_t)(c->r[1]));  /* 0060c6b8 MOV dword ptr [EDX],ECX */
    c->r[1] = rd32((c->r[4] + 0x108u));  /* 0060c6ba MOV ECX,dword ptr [ESP + 0x108] */
    {   /* 0060c6c1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060c6c2 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0060c6c3 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0xfcu));  /* 0060c6ca MOV ECX,dword ptr [ESP + 0xfc] */
    {   /* 0060c6d1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060c6d2 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x60c6d7u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x60c6d2u; recomp_jump(c, 0x60c6d7u); return;
}
__attribute__((noinline)) void fn_0060c6d7(X86 *RECOMP_CTX c) {
    {   /* 0060c6d7 ADD ESP,0x108 */
        uint32_t a_ = c->r[4], b_ = 0x108u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060c6dd RET */
}
__attribute__((noinline)) void fn_0060c6e0(X86 *RECOMP_CTX c) {
    {   /* 0060c6e0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c6e1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c6e2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c6e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 0060c6e4 MOV EDI,ECX */
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060c6e6 MOV ECX,dword ptr [EDI + 0x3c] */
    {   /* 0060c6e9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c6eb CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c6f0u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x60c6ebu; recomp_jump(c, 0x60c6f0u); return;
}
__attribute__((noinline)) void fn_0060c6f0(X86 *RECOMP_CTX c) {
    {   /* 0060c6f0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c6f2u; recomp_jump(c, 0x60c771u); return; }  /* 0060c6f2 JE 0x60c771 */
    c->eip = 0x60c6f2u; recomp_jump(c, 0x60c6f4u); return;
}
__attribute__((noinline)) void fn_0060c6f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060c6f4 MOV ECX,dword ptr [EDI + 0x3c] */
    {   /* 0060c6f7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c6f9 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c6feu);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x60c6f9u; recomp_jump(c, 0x60c6feu); return;
}
__attribute__((noinline)) void fn_0060c6fe(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0060c6fe MOV EBX,EAX */
    {   /* 0060c700 ADD EBX,0x58 */
        uint32_t a_ = c->r[3], b_ = 0x58u;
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
    if (c->eflags_zf) { c->eip = 0x60c703u; recomp_jump(c, 0x60c771u); return; }  /* 0060c703 JE 0x60c771 */
    c->eip = 0x60c703u; recomp_jump(c, 0x60c705u); return;
}
__attribute__((noinline)) void fn_0060c705(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0060c705 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0060c708 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c70au; recomp_jump(c, 0x60c711u); return; }  /* 0060c70a JNE 0x60c711 */
    c->eip = 0x60c70au; recomp_jump(c, 0x60c70cu); return;
}
__attribute__((noinline)) void fn_0060c70c(X86 *RECOMP_CTX c) {
    {   /* 0060c70c CMP dword ptr [EBX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x60c70fu; recomp_jump(c, 0x60c771u); return; }  /* 0060c70f JE 0x60c771 */
    c->eip = 0x60c70fu; recomp_jump(c, 0x60c711u); return;
}
__attribute__((noinline)) void fn_0060c711(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 0060c711 MOV ESI,dword ptr [EBX] */
    {   /* 0060c713 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c715u; recomp_jump(c, 0x60c76au); return; }  /* 0060c715 JE 0x60c76a */
    c->eip = 0x60c715u; recomp_jump(c, 0x60c717u); return;
}
__attribute__((noinline)) void fn_0060c717(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0060c717 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 0060c71a ADD ESI,0x18 */
        uint32_t a_ = c->r[6], b_ = 0x18u;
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
    c->r[1] = c->r[6];  /* 0060c71d MOV ECX,ESI */
    {   /* 0060c71f CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c722u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c71fu; recomp_jump(c, 0x60c722u); return;
}
__attribute__((noinline)) void fn_0060c722(X86 *RECOMP_CTX c) {
    {   /* 0060c722 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x60c725u; recomp_jump(c, 0x60c754u); return; }  /* 0060c725 JE 0x60c754 */
    c->eip = 0x60c725u; recomp_jump(c, 0x60c727u); return;
}
__attribute__((noinline)) void fn_0060c727(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060c727 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c729 MOV ECX,ESI */
    {   /* 0060c72b CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c72eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c72bu; recomp_jump(c, 0x60c72eu); return;
}
__attribute__((noinline)) void fn_0060c72e(X86 *RECOMP_CTX c) {
    {   /* 0060c72e CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x60c731u; recomp_jump(c, 0x60c754u); return; }  /* 0060c731 JE 0x60c754 */
    c->eip = 0x60c731u; recomp_jump(c, 0x60c733u); return;
}
__attribute__((noinline)) void fn_0060c733(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060c733 MOV ECX,dword ptr [EDI + 0x3c] */
    c->r[0] = rd32((c->r[1] + 0x5cu));  /* 0060c736 MOV EAX,dword ptr [ECX + 0x5c] */
    {   /* 0060c739 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c73b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c73d ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 0060c740 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c742 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c743 CALL dword ptr [EAX + 0x1c] */
        uint32_t t_ = rd32((c->r[0] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60c746u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c743u; recomp_jump(c, 0x60c746u); return;
}
__attribute__((noinline)) void fn_0060c746(X86 *RECOMP_CTX c) {
    {   /* 0060c746 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c748u; recomp_jump(c, 0x60c754u); return; }  /* 0060c748 JE 0x60c754 */
    c->eip = 0x60c748u; recomp_jump(c, 0x60c74au); return;
}
__attribute__((noinline)) void fn_0060c74a(X86 *RECOMP_CTX c) {
    {   /* 0060c74a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c74c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060c74d MOV ECX,EDI */
    {   /* 0060c74f CALL 0x607a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c754u);
        recomp_call(c, 0x607a00u);
    }
    c->eip = 0x60c74fu; recomp_jump(c, 0x60c754u); return;
}
__attribute__((noinline)) void fn_0060c754(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060c754 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c756 MOV ECX,ESI */
    {   /* 0060c758 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c75bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c758u; recomp_jump(c, 0x60c75bu); return;
}
__attribute__((noinline)) void fn_0060c75b(X86 *RECOMP_CTX c) {
    {   /* 0060c75b CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x60c75eu; recomp_jump(c, 0x60c76au); return; }  /* 0060c75e JNE 0x60c76a */
    c->eip = 0x60c75eu; recomp_jump(c, 0x60c760u); return;
}
__attribute__((noinline)) void fn_0060c760(X86 *RECOMP_CTX c) {
    {   /* 0060c760 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c762 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060c763 MOV ECX,EDI */
    {   /* 0060c765 CALL 0x607a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c76au);
        recomp_call(c, 0x607a00u);
    }
    c->eip = 0x60c765u; recomp_jump(c, 0x60c76au); return;
}
__attribute__((noinline)) void fn_0060c76a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0060c76a MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0060c76d TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c76fu; recomp_jump(c, 0x60c705u); return; }  /* 0060c76f JNE 0x60c705 */
    c->eip = 0x60c76fu; recomp_jump(c, 0x60c771u); return;
}
__attribute__((noinline)) void fn_0060c771(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060c771 MOV ECX,dword ptr [EDI + 0x3c] */
    {   /* 0060c774 CALL 0x4ce540 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c779u);
        recomp_call(c, 0x4ce540u);
    }
    c->eip = 0x60c774u; recomp_jump(c, 0x60c779u); return;
}
__attribute__((noinline)) void fn_0060c779(X86 *RECOMP_CTX c) {
    {   /* 0060c779 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c77bu; recomp_jump(c, 0x60c853u); return; }  /* 0060c77b JE 0x60c853 */
    c->eip = 0x60c77bu; recomp_jump(c, 0x60c781u); return;
}
__attribute__((noinline)) void fn_0060c781(X86 *RECOMP_CTX c) {
    {   /* 0060c781 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c783 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c788u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x60c783u; recomp_jump(c, 0x60c788u); return;
}
__attribute__((noinline)) void fn_0060c788(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0060c788 CDQ */
    c->r[1] = 0x64u;  /* 0060c789 MOV ECX,0x64 */
    {   /* 0060c78e IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x60c78eu);
        if (reob_fault) return;
    }
    c->r[6] = rd32(0xadd640u);  /* 0060c790 MOV ESI,dword ptr [0xadd640] */
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060c796 MOV ECX,dword ptr [EDI + 0x3c] */
    {   /* 0060c799 ADD ESP,0x4 */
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
    {   /* 0060c79c CMP EDX,ESI */
        uint32_t a_ = c->r[2], b_ = c->r[6];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | (((c->eflags_sf != c->eflags_of) ? 1u : 0u) & 0xffu);  /* 0060c79e SETL BL */
    {   /* 0060c7a1 CALL 0x5d23a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c7a6u);
        recomp_call(c, 0x5d23a0u);
    }
    c->eip = 0x60c7a1u; recomp_jump(c, 0x60c7a6u); return;
}
__attribute__((noinline)) void fn_0060c7a6(X86 *RECOMP_CTX c) {
    {   /* 0060c7a6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c7a8u; recomp_jump(c, 0x60c853u); return; }  /* 0060c7a8 JE 0x60c853 */
    c->eip = 0x60c7a8u; recomp_jump(c, 0x60c7aeu); return;
}
__attribute__((noinline)) void fn_0060c7ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060c7ae MOV ECX,dword ptr [EDI + 0x3c] */
    {   /* 0060c7b1 CALL 0x5d23a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c7b6u);
        recomp_call(c, 0x5d23a0u);
    }
    c->eip = 0x60c7b1u; recomp_jump(c, 0x60c7b6u); return;
}
__attribute__((noinline)) void fn_0060c7b6(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0060c7b6 MOV EBP,EAX */
    {   /* 0060c7b8 ADD EBP,0x30 */
        uint32_t a_ = c->r[5], b_ = 0x30u;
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
    if (c->eflags_zf) { c->eip = 0x60c7bbu; recomp_jump(c, 0x60c853u); return; }  /* 0060c7bb JE 0x60c853 */
    c->eip = 0x60c7bbu; recomp_jump(c, 0x60c7c1u); return;
}
__attribute__((noinline)) void fn_0060c7c1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x4u));  /* 0060c7c1 MOV EAX,dword ptr [EBP + 0x4] */
    {   /* 0060c7c4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c7c6u; recomp_jump(c, 0x60c7d2u); return; }  /* 0060c7c6 JNE 0x60c7d2 */
    c->eip = 0x60c7c6u; recomp_jump(c, 0x60c7c8u); return;
}
__attribute__((noinline)) void fn_0060c7c8(X86 *RECOMP_CTX c) {
    {   /* 0060c7c8 CMP dword ptr [EBP],0x0 */
        uint32_t ad_ = c->r[5];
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
    if (c->eflags_zf) { c->eip = 0x60c7ccu; recomp_jump(c, 0x60c853u); return; }  /* 0060c7cc JE 0x60c853 */
    c->eip = 0x60c7ccu; recomp_jump(c, 0x60c7d2u); return;
}
__attribute__((noinline)) void fn_0060c7d2(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[5]);  /* 0060c7d2 MOV ESI,dword ptr [EBP] */
    {   /* 0060c7d5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c7d7u; recomp_jump(c, 0x60c848u); return; }  /* 0060c7d7 JE 0x60c848 */
    c->eip = 0x60c7d7u; recomp_jump(c, 0x60c7d9u); return;
}
__attribute__((noinline)) void fn_0060c7d9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x18u));  /* 0060c7d9 MOV EDX,dword ptr [ESI + 0x18] */
    {   /* 0060c7dc ADD ESI,0x18 */
        uint32_t a_ = c->r[6], b_ = 0x18u;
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
    c->r[1] = c->r[6];  /* 0060c7df MOV ECX,ESI */
    {   /* 0060c7e1 CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c7e4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c7e1u; recomp_jump(c, 0x60c7e4u); return;
}
__attribute__((noinline)) void fn_0060c7e4(X86 *RECOMP_CTX c) {
    {   /* 0060c7e4 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x60c7e7u; recomp_jump(c, 0x60c832u); return; }  /* 0060c7e7 JE 0x60c832 */
    c->eip = 0x60c7e7u; recomp_jump(c, 0x60c7e9u); return;
}
__attribute__((noinline)) void fn_0060c7e9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060c7e9 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c7eb MOV ECX,ESI */
    {   /* 0060c7ed CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c7f0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c7edu; recomp_jump(c, 0x60c7f0u); return;
}
__attribute__((noinline)) void fn_0060c7f0(X86 *RECOMP_CTX c) {
    {   /* 0060c7f0 CMP EAX,0x1 */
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
    if (c->eflags_zf) { c->eip = 0x60c7f3u; recomp_jump(c, 0x60c832u); return; }  /* 0060c7f3 JE 0x60c832 */
    c->eip = 0x60c7f3u; recomp_jump(c, 0x60c7f5u); return;
}
__attribute__((noinline)) void fn_0060c7f5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060c7f5 MOV ECX,dword ptr [EDI + 0x3c] */
    c->r[2] = rd32((c->r[1] + 0x5cu));  /* 0060c7f8 MOV EDX,dword ptr [ECX + 0x5c] */
    {   /* 0060c7fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c7fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c7ff ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 0060c802 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c804 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c805 CALL dword ptr [EDX + 0x1c] */
        uint32_t t_ = rd32((c->r[2] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60c808u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c805u; recomp_jump(c, 0x60c808u); return;
}
__attribute__((noinline)) void fn_0060c808(X86 *RECOMP_CTX c) {
    {   /* 0060c808 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c80au; recomp_jump(c, 0x60c832u); return; }  /* 0060c80a JE 0x60c832 */
    c->eip = 0x60c80au; recomp_jump(c, 0x60c80cu); return;
}
__attribute__((noinline)) void fn_0060c80c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060c80c MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c80e MOV ECX,ESI */
    {   /* 0060c810 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c813u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c810u; recomp_jump(c, 0x60c813u); return;
}
__attribute__((noinline)) void fn_0060c813(X86 *RECOMP_CTX c) {
    {   /* 0060c813 CMP EAX,0x2 */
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
    if (c->eflags_zf) { c->eip = 0x60c816u; recomp_jump(c, 0x60c824u); return; }  /* 0060c816 JE 0x60c824 */
    c->eip = 0x60c816u; recomp_jump(c, 0x60c818u); return;
}
__attribute__((noinline)) void fn_0060c818(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0060c818 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c81a MOV ECX,ESI */
    {   /* 0060c81c CALL dword ptr [EDX + 0x18] */
        uint32_t t_ = rd32((c->r[2] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c81fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c81cu; recomp_jump(c, 0x60c81fu); return;
}
__attribute__((noinline)) void fn_0060c81f(X86 *RECOMP_CTX c) {
    {   /* 0060c81f CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x60c822u; recomp_jump(c, 0x60c828u); return; }  /* 0060c822 JNE 0x60c828 */
    c->eip = 0x60c822u; recomp_jump(c, 0x60c824u); return;
}
__attribute__((noinline)) void fn_0060c824(X86 *RECOMP_CTX c) {
    {   /* 0060c824 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c826u; recomp_jump(c, 0x60c832u); return; }  /* 0060c826 JE 0x60c832 */
    c->eip = 0x60c826u; recomp_jump(c, 0x60c828u); return;
}
__attribute__((noinline)) void fn_0060c828(X86 *RECOMP_CTX c) {
    {   /* 0060c828 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c82a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060c82b MOV ECX,EDI */
    {   /* 0060c82d CALL 0x607a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c832u);
        recomp_call(c, 0x607a00u);
    }
    c->eip = 0x60c82du; recomp_jump(c, 0x60c832u); return;
}
__attribute__((noinline)) void fn_0060c832(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0060c832 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0060c834 MOV ECX,ESI */
    {   /* 0060c836 CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c839u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c836u; recomp_jump(c, 0x60c839u); return;
}
__attribute__((noinline)) void fn_0060c839(X86 *RECOMP_CTX c) {
    {   /* 0060c839 CMP EAX,0x1 */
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
    if (!c->eflags_zf) { c->eip = 0x60c83cu; recomp_jump(c, 0x60c848u); return; }  /* 0060c83c JNE 0x60c848 */
    c->eip = 0x60c83cu; recomp_jump(c, 0x60c83eu); return;
}
__attribute__((noinline)) void fn_0060c83e(X86 *RECOMP_CTX c) {
    {   /* 0060c83e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c840 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060c841 MOV ECX,EDI */
    {   /* 0060c843 CALL 0x607a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c848u);
        recomp_call(c, 0x607a00u);
    }
    c->eip = 0x60c843u; recomp_jump(c, 0x60c848u); return;
}
__attribute__((noinline)) void fn_0060c848(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[5] + 0x4u));  /* 0060c848 MOV EBP,dword ptr [EBP + 0x4] */
    {   /* 0060c84b TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c84du; recomp_jump(c, 0x60c7c1u); return; }  /* 0060c84d JNE 0x60c7c1 */
    c->eip = 0x60c84du; recomp_jump(c, 0x60c853u); return;
}
__attribute__((noinline)) void fn_0060c853(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x3cu));  /* 0060c853 MOV EAX,dword ptr [EDI + 0x3c] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0060c856 MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060c859 MOV EDX,dword ptr [ECX] */
    {   /* 0060c85b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c85d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c85e CALL dword ptr [EDX + 0x450] */
        uint32_t t_ = rd32((c->r[2] + 0x450u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c864u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c85eu; recomp_jump(c, 0x60c864u); return;
}
__attribute__((noinline)) void fn_0060c864(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0060c864 MOV EBX,EAX */
    {   /* 0060c866 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c868u; recomp_jump(c, 0x60c8bau); return; }  /* 0060c868 JE 0x60c8ba */
    c->eip = 0x60c868u; recomp_jump(c, 0x60c86au); return;
}
__attribute__((noinline)) void fn_0060c86a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 0060c86a LEA EBX,dword ptr [EBX] */
    c->eip = 0x60c86au; recomp_jump(c, 0x60c870u); return;
}
__attribute__((noinline)) void fn_0060c870(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x4u));  /* 0060c870 MOV EAX,dword ptr [EBX + 0x4] */
    {   /* 0060c873 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c875u; recomp_jump(c, 0x60c87cu); return; }  /* 0060c875 JNE 0x60c87c */
    c->eip = 0x60c875u; recomp_jump(c, 0x60c877u); return;
}
__attribute__((noinline)) void fn_0060c877(X86 *RECOMP_CTX c) {
    {   /* 0060c877 CMP dword ptr [EBX],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x60c87au; recomp_jump(c, 0x60c8bau); return; }  /* 0060c87a JE 0x60c8ba */
    c->eip = 0x60c87au; recomp_jump(c, 0x60c87cu); return;
}
__attribute__((noinline)) void fn_0060c87c(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[3]);  /* 0060c87c MOV ESI,dword ptr [EBX] */
    {   /* 0060c87e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c880u; recomp_jump(c, 0x60c8b3u); return; }  /* 0060c880 JE 0x60c8b3 */
    c->eip = 0x60c880u; recomp_jump(c, 0x60c882u); return;
}
__attribute__((noinline)) void fn_0060c882(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x18u));  /* 0060c882 MOV EAX,dword ptr [ESI + 0x18] */
    {   /* 0060c885 ADD ESI,0x18 */
        uint32_t a_ = c->r[6], b_ = 0x18u;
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
    c->r[1] = c->r[6];  /* 0060c888 MOV ECX,ESI */
    {   /* 0060c88a CALL dword ptr [EAX + 0x18] */
        uint32_t t_ = rd32((c->r[0] + 0x18u));
        c->r[4] -= 4; wr32(c->r[4], 0x60c88du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c88au; recomp_jump(c, 0x60c88du); return;
}
__attribute__((noinline)) void fn_0060c88d(X86 *RECOMP_CTX c) {
    {   /* 0060c88d CMP EAX,0x1 */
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
    {   /* 0060c890 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x60c892u; recomp_jump(c, 0x60c8abu); return; }  /* 0060c892 JE 0x60c8ab */
    c->eip = 0x60c892u; recomp_jump(c, 0x60c894u); return;
}
__attribute__((noinline)) void fn_0060c894(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060c894 MOV ECX,dword ptr [EDI + 0x3c] */
    c->r[2] = rd32((c->r[1] + 0x5cu));  /* 0060c897 MOV EDX,dword ptr [ECX + 0x5c] */
    {   /* 0060c89a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c89c ADD ECX,0x5c */
        uint32_t a_ = c->r[1], b_ = 0x5cu;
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
    {   /* 0060c89f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c8a1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c8a2 CALL dword ptr [EDX + 0x1c] */
        uint32_t t_ = rd32((c->r[2] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60c8a5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60c8a2u; recomp_jump(c, 0x60c8a5u); return;
}
__attribute__((noinline)) void fn_0060c8a5(X86 *RECOMP_CTX c) {
    {   /* 0060c8a5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c8a7u; recomp_jump(c, 0x60c8b3u); return; }  /* 0060c8a7 JE 0x60c8b3 */
    c->eip = 0x60c8a7u; recomp_jump(c, 0x60c8a9u); return;
}
__attribute__((noinline)) void fn_0060c8a9(X86 *RECOMP_CTX c) {
    {   /* 0060c8a9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x60c8a9u; recomp_jump(c, 0x60c8abu); return;
}
__attribute__((noinline)) void fn_0060c8ab(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0060c8ab MOV ECX,EDI */
    {   /* 0060c8ad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c8ae CALL 0x607a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c8b3u);
        recomp_call(c, 0x607a00u);
    }
    c->eip = 0x60c8aeu; recomp_jump(c, 0x60c8b3u); return;
}
__attribute__((noinline)) void fn_0060c8b3(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0060c8b3 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0060c8b6 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c8b8u; recomp_jump(c, 0x60c870u); return; }  /* 0060c8b8 JNE 0x60c870 */
    c->eip = 0x60c8b8u; recomp_jump(c, 0x60c8bau); return;
}
__attribute__((noinline)) void fn_0060c8ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060c8ba MOV ECX,dword ptr [EDI + 0x3c] */
    {   /* 0060c8bd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c8bf CALL 0x4ced20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c8c4u);
        recomp_call(c, 0x4ced20u);
    }
    c->eip = 0x60c8bfu; recomp_jump(c, 0x60c8c4u); return;
}
__attribute__((noinline)) void fn_0060c8c4(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0060c8c4 MOV EBP,EAX */
    {   /* 0060c8c6 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060c8c8 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x60c8cau; recomp_jump(c, 0x60c93au); return; }  /* 0060c8ca JLE 0x60c93a */
    c->eip = 0x60c8cau; recomp_jump(c, 0x60c8ccu); return;
}
__attribute__((noinline)) void fn_0060c8cc(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 0060c8cc LEA ESP,dword ptr [ESP] */
    c->eip = 0x60c8ccu; recomp_jump(c, 0x60c8d0u); return;
}
__attribute__((noinline)) void fn_0060c8d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x3cu));  /* 0060c8d0 MOV ECX,dword ptr [EDI + 0x3c] */
    {   /* 0060c8d3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c8d5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c8d6 CALL 0x4cecc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c8dbu);
        recomp_call(c, 0x4cecc0u);
    }
    c->eip = 0x60c8d6u; recomp_jump(c, 0x60c8dbu); return;
}
__attribute__((noinline)) void fn_0060c8db(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0060c8db MOV ESI,EAX */
    {   /* 0060c8dd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c8dfu; recomp_jump(c, 0x60c935u); return; }  /* 0060c8df JE 0x60c935 */
    c->eip = 0x60c8dfu; recomp_jump(c, 0x60c8e1u); return;
}
__attribute__((noinline)) void fn_0060c8e1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0060c8e1 MOV EAX,dword ptr [ESI + 0x8] */
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x4u)));  /* 0060c8e4 MOVZX ECX,byte ptr [EAX + 0x4] */
    {   /* 0060c8e8 ADD ECX,-0x14 */
        uint32_t a_ = c->r[1], b_ = 0xffffffecu;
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
    {   /* 0060c8eb CMP ECX,0x14 */
        uint32_t a_ = c->r[1], b_ = 0x14u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x60c8eeu; recomp_jump(c, 0x60c925u); return; }  /* 0060c8ee JA 0x60c925 */
    c->eip = 0x60c8eeu; recomp_jump(c, 0x60c8f0u); return;
}
__attribute__((noinline)) void fn_0060c8f0(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[1] + 0x60ca64u)));  /* 0060c8f0 MOVZX ECX,byte ptr [ECX + 0x60ca64] */
    {   /* 0060c8f7 JMP dword ptr [ECX*0x4 + 0x60ca54] */
        uint32_t t_ = rd32((c->r[1] * 4u + 0x60ca54u));
        recomp_jump(c,t_); return;
    }
}
__attribute__((noinline)) void fn_0060c8fe(X86 *RECOMP_CTX c) {
    {   /* 0060c8fe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c900 PUSH 0xaaf868 */
        uint32_t v_ = 0xaaf868u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c905 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c90a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c90c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c90d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x60c912u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x60c90du; recomp_jump(c, 0x60c912u); return;
}
__attribute__((noinline)) void fn_0060c912(X86 *RECOMP_CTX c) {
    {   /* 0060c912 ADD ESP,0x14 */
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
    {   /* 0060c915 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c917u; recomp_jump(c, 0x60c925u); return; }  /* 0060c917 JE 0x60c925 */
    c->eip = 0x60c917u; recomp_jump(c, 0x60c919u); return;
}
__attribute__((noinline)) void fn_0060c919(X86 *RECOMP_CTX c) {
    {   /* 0060c919 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c91a ADD EAX,0x24 */
        uint32_t a_ = c->r[0], b_ = 0x24u;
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
    {   /* 0060c91d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060c91e MOV ECX,EDI */
    {   /* 0060c920 CALL 0x607a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c925u);
        recomp_call(c, 0x607a00u);
    }
    c->eip = 0x60c920u; recomp_jump(c, 0x60c925u); return;
}
__attribute__((noinline)) void fn_0060c925(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060c925 MOV ECX,ESI */
    {   /* 0060c927 CALL 0x47d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c92cu);
        recomp_call(c, 0x47d4c0u);
    }
    c->eip = 0x60c927u; recomp_jump(c, 0x60c92cu); return;
}
__attribute__((noinline)) void fn_0060c92c(X86 *RECOMP_CTX c) {
    {   /* 0060c92c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c92d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c932u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60c92du; recomp_jump(c, 0x60c932u); return;
}
__attribute__((noinline)) void fn_0060c932(X86 *RECOMP_CTX c) {
    {   /* 0060c932 ADD ESP,0x4 */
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
    c->eip = 0x60c932u; recomp_jump(c, 0x60c935u); return;
}
__attribute__((noinline)) void fn_0060c935(X86 *RECOMP_CTX c) {
    {   /* 0060c935 INC EBX */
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
    {   /* 0060c936 CMP EBX,EBP */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x60c938u; recomp_jump(c, 0x60c8d0u); return; }  /* 0060c938 JL 0x60c8d0 */
    c->eip = 0x60c938u; recomp_jump(c, 0x60c93au); return;
}
__attribute__((noinline)) void fn_0060c93a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xa0u));  /* 0060c93a MOV EAX,dword ptr [EDI + 0xa0] */
    {   /* 0060c940 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c942u; recomp_jump(c, 0x60c94du); return; }  /* 0060c942 JE 0x60c94d */
    c->eip = 0x60c942u; recomp_jump(c, 0x60c944u); return;
}
__attribute__((noinline)) void fn_0060c944(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0060c944 MOV ECX,dword ptr [EAX] */
    {   /* 0060c946 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c948 CALL 0x419270 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c94du);
        recomp_call(c, 0x419270u);
    }
    c->eip = 0x60c948u; recomp_jump(c, 0x60c94du); return;
}
__attribute__((noinline)) void fn_0060c94d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x9cu));  /* 0060c94d MOV EAX,dword ptr [EDI + 0x9c] */
    {   /* 0060c953 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c955u; recomp_jump(c, 0x60c960u); return; }  /* 0060c955 JE 0x60c960 */
    c->eip = 0x60c955u; recomp_jump(c, 0x60c957u); return;
}
__attribute__((noinline)) void fn_0060c957(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0060c957 MOV ECX,dword ptr [EAX] */
    {   /* 0060c959 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c95b CALL 0x419270 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c960u);
        recomp_call(c, 0x419270u);
    }
    c->eip = 0x60c95bu; recomp_jump(c, 0x60c960u); return;
}
__attribute__((noinline)) void fn_0060c960(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x90u));  /* 0060c960 MOV EAX,dword ptr [EDI + 0x90] */
    {   /* 0060c966 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c968u; recomp_jump(c, 0x60c973u); return; }  /* 0060c968 JE 0x60c973 */
    c->eip = 0x60c968u; recomp_jump(c, 0x60c96au); return;
}
__attribute__((noinline)) void fn_0060c96a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0060c96a MOV ECX,dword ptr [EAX] */
    {   /* 0060c96c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c96e CALL 0x419270 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c973u);
        recomp_call(c, 0x419270u);
    }
    c->eip = 0x60c96eu; recomp_jump(c, 0x60c973u); return;
}
__attribute__((noinline)) void fn_0060c973(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x94u));  /* 0060c973 MOV EAX,dword ptr [EDI + 0x94] */
    {   /* 0060c979 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c97bu; recomp_jump(c, 0x60c986u); return; }  /* 0060c97b JE 0x60c986 */
    c->eip = 0x60c97bu; recomp_jump(c, 0x60c97du); return;
}
__attribute__((noinline)) void fn_0060c97d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0060c97d MOV ECX,dword ptr [EAX] */
    {   /* 0060c97f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c981 CALL 0x419270 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c986u);
        recomp_call(c, 0x419270u);
    }
    c->eip = 0x60c981u; recomp_jump(c, 0x60c986u); return;
}
__attribute__((noinline)) void fn_0060c986(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x98u));  /* 0060c986 MOV EAX,dword ptr [EDI + 0x98] */
    {   /* 0060c98c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c98eu; recomp_jump(c, 0x60ca4eu); return; }  /* 0060c98e JE 0x60ca4e */
    c->eip = 0x60c98eu; recomp_jump(c, 0x60c994u); return;
}
__attribute__((noinline)) void fn_0060c994(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 0060c994 MOV ECX,dword ptr [EAX] */
    {   /* 0060c996 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c998 CALL 0x419270 */
        c->r[4] -= 4; wr32(c->r[4], 0x60c99du);
        recomp_call(c, 0x419270u);
    }
    c->eip = 0x60c998u; recomp_jump(c, 0x60c99du); return;
}
__attribute__((noinline)) void fn_0060c99d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x98u));  /* 0060c99d MOV EDX,dword ptr [EDI + 0x98] */
    c->r[6] = rd32(c->r[2]);  /* 0060c9a3 MOV ESI,dword ptr [EDX] */
    {   /* 0060c9a5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c9a7u; recomp_jump(c, 0x60ca4eu); return; }  /* 0060c9a7 JE 0x60ca4e */
    c->eip = 0x60c9a7u; recomp_jump(c, 0x60c9adu); return;
}
__attribute__((noinline)) void fn_0060c9ad(X86 *RECOMP_CTX c) {
    {   /* 0060c9ad ADD ESI,0xc */
        uint32_t a_ = c->r[6], b_ = 0xcu;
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
    if (c->eflags_zf) { c->eip = 0x60c9b0u; recomp_jump(c, 0x60ca4eu); return; }  /* 0060c9b0 JE 0x60ca4e */
    c->eip = 0x60c9b0u; recomp_jump(c, 0x60c9b6u); return;
}
__attribute__((noinline)) void fn_0060c9b6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 0060c9b6 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 0060c9b9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c9bbu; recomp_jump(c, 0x60c9c8u); return; }  /* 0060c9bb JNE 0x60c9c8 */
    c->eip = 0x60c9bbu; recomp_jump(c, 0x60c9bdu); return;
}
__attribute__((noinline)) void fn_0060c9bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0060c9bd MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0060c9c0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c9c2u; recomp_jump(c, 0x60ca4eu); return; }  /* 0060c9c2 JE 0x60ca4e */
    c->eip = 0x60c9c2u; recomp_jump(c, 0x60c9c8u); return;
}
__attribute__((noinline)) void fn_0060c9c8(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xa8u));  /* 0060c9c8 MOV EAX,dword ptr [EDI + 0xa8] */
    {   /* 0060c9ce TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60c9d0u; recomp_jump(c, 0x60ca4eu); return; }  /* 0060c9d0 JNE 0x60ca4e */
    c->eip = 0x60c9d0u; recomp_jump(c, 0x60c9d2u); return;
}
__attribute__((noinline)) void fn_0060c9d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 0060c9d2 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 0060c9d5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c9d7u; recomp_jump(c, 0x60ca3eu); return; }  /* 0060c9d7 JE 0x60ca3e */
    c->eip = 0x60c9d7u; recomp_jump(c, 0x60c9d9u); return;
}
__attribute__((noinline)) void fn_0060c9d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x1cu));  /* 0060c9d9 MOV ECX,dword ptr [EAX + 0x1c] */
    c->r[0] = rd32((c->r[1] + 0x58u));  /* 0060c9dc MOV EAX,dword ptr [ECX + 0x58] */
    {   /* 0060c9df TEST EAX,0x10000 */
        uint32_t r_ = (c->r[0] & 0x10000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c9e4u; recomp_jump(c, 0x60ca3eu); return; }  /* 0060c9e4 JE 0x60ca3e */
    c->eip = 0x60c9e4u; recomp_jump(c, 0x60c9e6u); return;
}
__attribute__((noinline)) void fn_0060c9e6(X86 *RECOMP_CTX c) {
    {   /* 0060c9e6 TEST EAX,0x70000 */
        uint32_t r_ = (c->r[0] & 0x70000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60c9ebu; recomp_jump(c, 0x60ca2du); return; }  /* 0060c9eb JE 0x60ca2d */
    c->eip = 0x60c9ebu; recomp_jump(c, 0x60c9edu); return;
}
__attribute__((noinline)) void fn_0060c9ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x60u));  /* 0060c9ed MOV ECX,dword ptr [ECX + 0x60] */
    c->eip = 0x60c9f0u; recomp_jump(c, 0x60ca2fu); return;  /* 0060c9f0 JMP 0x60ca2f */
}
__attribute__((noinline)) void fn_0060c9f2(X86 *RECOMP_CTX c) {
    {   /* 0060c9f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c9f4 PUSH 0xab4090 */
        uint32_t v_ = 0xab4090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c9f9 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060c9fe PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ca00 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ca01 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x60ca06u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x60ca01u; recomp_jump(c, 0x60ca06u); return;
}
__attribute__((noinline)) void fn_0060ca06(X86 *RECOMP_CTX c) {
    {   /* 0060ca06 ADD ESP,0x14 */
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
    {   /* 0060ca09 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ca0bu; recomp_jump(c, 0x60c925u); return; }  /* 0060ca0b JE 0x60c925 */
    c->eip = 0x60ca0bu; recomp_jump(c, 0x60ca11u); return;
}
__attribute__((noinline)) void fn_0060ca11(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x64u));  /* 0060ca11 MOV EAX,dword ptr [EAX + 0x64] */
    {   /* 0060ca14 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ca16u; recomp_jump(c, 0x60c925u); return; }  /* 0060ca16 JE 0x60c925 */
    c->eip = 0x60ca16u; recomp_jump(c, 0x60ca1cu); return;
}
__attribute__((noinline)) void fn_0060ca1c(X86 *RECOMP_CTX c) {
    {   /* 0060ca1c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ca1d ADD EAX,0x18 */
        uint32_t a_ = c->r[0], b_ = 0x18u;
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
    {   /* 0060ca20 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060ca21 MOV ECX,EDI */
    {   /* 0060ca23 CALL 0x607a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ca28u);
        recomp_call(c, 0x607a00u);
    }
    c->eip = 0x60ca23u; recomp_jump(c, 0x60ca28u); return;
}
__attribute__((noinline)) void fn_0060ca28(X86 *RECOMP_CTX c) {
    c->eip = 0x60ca28u; recomp_jump(c, 0x60c935u); return;  /* 0060ca28 JMP 0x60c935 */
}
__attribute__((noinline)) void fn_0060ca2d(X86 *RECOMP_CTX c) {
    {   /* 0060ca2d XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60ca2du; recomp_jump(c, 0x60ca2fu); return;
}
__attribute__((noinline)) void fn_0060ca2f(X86 *RECOMP_CTX c) {
    {   /* 0060ca2f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ca30 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ca35u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x60ca30u; recomp_jump(c, 0x60ca35u); return;
}
__attribute__((noinline)) void fn_0060ca35(X86 *RECOMP_CTX c) {
    {   /* 0060ca35 ADD ESP,0x4 */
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
    wr32((c->r[7] + 0xa8u), (uint32_t)(c->r[0]));  /* 0060ca38 MOV dword ptr [EDI + 0xa8],EAX */
    c->eip = 0x60ca38u; recomp_jump(c, 0x60ca3eu); return;
}
__attribute__((noinline)) void fn_0060ca3e(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x8u));  /* 0060ca3e MOV ESI,dword ptr [ESI + 0x8] */
    {   /* 0060ca41 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ca43u; recomp_jump(c, 0x60ca4eu); return; }  /* 0060ca43 JE 0x60ca4e */
    c->eip = 0x60ca43u; recomp_jump(c, 0x60ca45u); return;
}
__attribute__((noinline)) void fn_0060ca45(X86 *RECOMP_CTX c) {
    {   /* 0060ca45 ADD ESI,-0x4 */
        uint32_t a_ = c->r[6], b_ = 0xfffffffcu;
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
    if (!c->eflags_zf) { c->eip = 0x60ca48u; recomp_jump(c, 0x60c9b6u); return; }  /* 0060ca48 JNE 0x60c9b6 */
    c->eip = 0x60ca48u; recomp_jump(c, 0x60ca4eu); return;
}
__attribute__((noinline)) void fn_0060ca4e(X86 *RECOMP_CTX c) {
    {   /* 0060ca4e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060ca4f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060ca50 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0060ca51 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060ca52 RET */
}
__attribute__((noinline)) void fn_0060ca80(X86 *RECOMP_CTX c) {
    {   /* 0060ca80 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ca82 PUSH 0x98463e */
        uint32_t v_ = 0x98463eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 0060ca87 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0060ca8d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0060ca8e MOV dword ptr FS:[0x0],ESP */
    {   /* 0060ca95 SUB ESP,0x8 */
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
    {   /* 0060ca98 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ca99 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ca9a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060ca9b MOV ESI,ECX */
    {   /* 0060ca9d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 0060ca9e MOV dword ptr [ESP + 0x14],ESI */
    {   /* 0060caa2 CALL 0x55cb10 */
        c->r[4] -= 4; wr32(c->r[4], 0x60caa7u);
        recomp_call(c, 0x55cb10u);
    }
    c->eip = 0x60caa2u; recomp_jump(c, 0x60caa7u); return;
}
__attribute__((noinline)) void fn_0060caa7(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa2d2acu));  /* 0060caa7 MOV dword ptr [ESI],0xa2d2ac */
    {   /* 0060caad XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[3]));  /* 0060caaf MOV dword ptr [ESI + 0xd4],EBX */
    wr32((c->r[6] + 0xd8u), (uint32_t)(c->r[3]));  /* 0060cab5 MOV dword ptr [ESI + 0xd8],EBX */
    c->r[7] = 0xbf800000u;  /* 0060cabb MOV EDI,0xbf800000 */
    wr32((c->r[6] + 0xdcu), (uint32_t)(c->r[7]));  /* 0060cac0 MOV dword ptr [ESI + 0xdc],EDI */
    wr32((c->r[6] + 0xe0u), (uint32_t)(c->r[3]));  /* 0060cac6 MOV dword ptr [ESI + 0xe0],EBX */
    wr32((c->r[6] + 0xe4u), (uint32_t)(c->r[3]));  /* 0060cacc MOV dword ptr [ESI + 0xe4],EBX */
    wr32((c->r[6] + 0xe8u), (uint32_t)(c->r[7]));  /* 0060cad2 MOV dword ptr [ESI + 0xe8],EDI */
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[3]));  /* 0060cad8 MOV dword ptr [ESI + 0xec],EBX */
    wr32((c->r[6] + 0xf0u), (uint32_t)(c->r[3]));  /* 0060cade MOV dword ptr [ESI + 0xf0],EBX */
    wr32((c->r[6] + 0xf4u), (uint32_t)(c->r[7]));  /* 0060cae4 MOV dword ptr [ESI + 0xf4],EDI */
    wr32((c->r[6] + 0xf8u), (uint32_t)(c->r[3]));  /* 0060caea MOV dword ptr [ESI + 0xf8],EBX */
    wr32((c->r[6] + 0xfcu), (uint32_t)(c->r[3]));  /* 0060caf0 MOV dword ptr [ESI + 0xfc],EBX */
    wr32((c->r[6] + 0x100u), (uint32_t)(c->r[7]));  /* 0060caf6 MOV dword ptr [ESI + 0x100],EDI */
    wr32((c->r[6] + 0x104u), (uint32_t)(c->r[3]));  /* 0060cafc MOV dword ptr [ESI + 0x104],EBX */
    wr32((c->r[6] + 0x108u), (uint32_t)(c->r[3]));  /* 0060cb02 MOV dword ptr [ESI + 0x108],EBX */
    wr32((c->r[6] + 0x10cu), (uint32_t)(c->r[7]));  /* 0060cb08 MOV dword ptr [ESI + 0x10c],EDI */
    wr32((c->r[6] + 0x134u), (uint32_t)(c->r[3]));  /* 0060cb0e MOV dword ptr [ESI + 0x134],EBX */
    wr32((c->r[6] + 0x138u), (uint32_t)(c->r[3]));  /* 0060cb14 MOV dword ptr [ESI + 0x138],EBX */
    wr32((c->r[6] + 0x13cu), (uint32_t)(c->r[7]));  /* 0060cb1a MOV dword ptr [ESI + 0x13c],EDI */
    wr32((c->r[6] + 0x140u), (uint32_t)(c->r[3]));  /* 0060cb20 MOV dword ptr [ESI + 0x140],EBX */
    wr32((c->r[6] + 0x144u), (uint32_t)(c->r[3]));  /* 0060cb26 MOV dword ptr [ESI + 0x144],EBX */
    wr32((c->r[6] + 0x148u), (uint32_t)(c->r[7]));  /* 0060cb2c MOV dword ptr [ESI + 0x148],EDI */
    wr32((c->r[6] + 0x14cu), (uint32_t)(c->r[3]));  /* 0060cb32 MOV dword ptr [ESI + 0x14c],EBX */
    wr32((c->r[6] + 0x150u), (uint32_t)(c->r[3]));  /* 0060cb38 MOV dword ptr [ESI + 0x150],EBX */
    wr32((c->r[6] + 0x154u), (uint32_t)(c->r[7]));  /* 0060cb3e MOV dword ptr [ESI + 0x154],EDI */
    wr32((c->r[6] + 0x15cu), (uint32_t)(c->r[3]));  /* 0060cb44 MOV dword ptr [ESI + 0x15c],EBX */
    wr32((c->r[6] + 0x160u), (uint32_t)(c->r[3]));  /* 0060cb4a MOV dword ptr [ESI + 0x160],EBX */
    wr32((c->r[6] + 0x164u), (uint32_t)(c->r[3]));  /* 0060cb50 MOV dword ptr [ESI + 0x164],EBX */
    wr32((c->r[6] + 0x168u), (uint32_t)(c->r[3]));  /* 0060cb56 MOV dword ptr [ESI + 0x168],EBX */
    wr32((c->r[6] + 0x16cu), (uint32_t)(c->r[7]));  /* 0060cb5c MOV dword ptr [ESI + 0x16c],EDI */
    wr32((c->r[6] + 0x1b0u), (uint32_t)(c->r[3]));  /* 0060cb62 MOV dword ptr [ESI + 0x1b0],EBX */
    wr32((c->r[6] + 0x1b4u), (uint32_t)(c->r[3]));  /* 0060cb68 MOV dword ptr [ESI + 0x1b4],EBX */
    wr32((c->r[6] + 0x1b8u), (uint32_t)(c->r[7]));  /* 0060cb6e MOV dword ptr [ESI + 0x1b8],EDI */
    {   /* 0060cb74 INC dword ptr [0xae4154] */
        uint32_t ad_ = 0xae4154u;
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
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 0060cb7a MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 0060cb7e PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 0060cb80 MOV dword ptr [ESP + 0x24],EBX */
    wr32((c->r[6] + 0x18cu), (uint32_t)(c->r[3]));  /* 0060cb84 MOV dword ptr [ESI + 0x18c],EBX */
    wr32((c->r[6] + 0x3cu), (uint32_t)(c->r[0]));  /* 0060cb8a MOV dword ptr [ESI + 0x3c],EAX */
    {   /* 0060cb8d CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cb92u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x60cb8du; recomp_jump(c, 0x60cb92u); return;
}
__attribute__((noinline)) void fn_0060cb92(X86 *RECOMP_CTX c) {
    {   /* 0060cb92 ADD ESP,0x4 */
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
    {   /* 0060cb95 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x60cb97u; recomp_jump(c, 0x60cba0u); return; }  /* 0060cb97 JE 0x60cba0 */
    c->eip = 0x60cb97u; recomp_jump(c, 0x60cb99u); return;
}
__attribute__((noinline)) void fn_0060cb99(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[3]));  /* 0060cb99 MOV dword ptr [EAX],EBX */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[3]));  /* 0060cb9b MOV dword ptr [EAX + 0x4],EBX */
    c->eip = 0x60cb9eu; recomp_jump(c, 0x60cba2u); return;  /* 0060cb9e JMP 0x60cba2 */
}
__attribute__((noinline)) void fn_0060cba0(X86 *RECOMP_CTX c) {
    {   /* 0060cba0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60cba0u; recomp_jump(c, 0x60cba2u); return;
}
__attribute__((noinline)) void fn_0060cba2(X86 *RECOMP_CTX c) {
    {   /* 0060cba2 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060cba4 MOV ECX,ESI */
    wr32((c->r[6] + 0x40u), (uint32_t)(c->r[0]));  /* 0060cba6 MOV dword ptr [ESI + 0x40],EAX */
    {   /* 0060cba9 CALL 0x55c090 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cbaeu);
        recomp_call(c, 0x55c090u);
    }
    c->eip = 0x60cba9u; recomp_jump(c, 0x60cbaeu); return;
}
__attribute__((noinline)) void fn_0060cbae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x1cu));  /* 0060cbae MOV EAX,dword ptr [ESI + 0x1c] */
    {   /* 0060cbb1 OR EAX,0x6 */
        uint32_t r_ = (c->r[0] | 0x6u) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060cbb4 PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[0]));  /* 0060cbb6 MOV dword ptr [ESI + 0x1c],EAX */
    {   /* 0060cbb9 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cbbeu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x60cbb9u; recomp_jump(c, 0x60cbbeu); return;
}
__attribute__((noinline)) void fn_0060cbbe(X86 *RECOMP_CTX c) {
    {   /* 0060cbbe ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0060cbc1 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 0060cbc5 CMP EAX,EBX */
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
    wr8((c->r[4] + 0x20u), (uint8_t)(0x1u));  /* 0060cbc7 MOV byte ptr [ESP + 0x20],0x1 */
    if (c->eflags_zf) { c->eip = 0x60cbccu; recomp_jump(c, 0x60cbd9u); return; }  /* 0060cbcc JE 0x60cbd9 */
    c->eip = 0x60cbccu; recomp_jump(c, 0x60cbceu); return;
}
__attribute__((noinline)) void fn_0060cbce(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060cbce MOV ECX,EAX */
    {   /* 0060cbd0 CALL 0x55d440 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cbd5u);
        recomp_call(c, 0x55d440u);
    }
    c->eip = 0x60cbd0u; recomp_jump(c, 0x60cbd5u); return;
}
__attribute__((noinline)) void fn_0060cbd5(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0060cbd5 MOV EBP,EAX */
    c->eip = 0x60cbd7u; recomp_jump(c, 0x60cbdbu); return;  /* 0060cbd7 JMP 0x60cbdb */
}
__attribute__((noinline)) void fn_0060cbd9(X86 *RECOMP_CTX c) {
    {   /* 0060cbd9 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60cbd9u; recomp_jump(c, 0x60cbdbu); return;
}
__attribute__((noinline)) void fn_0060cbdb(X86 *RECOMP_CTX c) {
    {   /* 0060cbdb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0060cbdc MOV ECX,EBP */
    wr8((c->r[4] + 0x24u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cbde MOV byte ptr [ESP + 0x24],BL */
    {   /* 0060cbe2 CALL 0x55d4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cbe7u);
        recomp_call(c, 0x55d4e0u);
    }
    c->eip = 0x60cbe2u; recomp_jump(c, 0x60cbe7u); return;
}
__attribute__((noinline)) void fn_0060cbe7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 0060cbe7 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 0060cbeb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0060cbec MOV ECX,EBP */
    {   /* 0060cbee CALL 0x55d580 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cbf3u);
        recomp_call(c, 0x55d580u);
    }
    c->eip = 0x60cbeeu; recomp_jump(c, 0x60cbf3u); return;
}
__attribute__((noinline)) void fn_0060cbf3(X86 *RECOMP_CTX c) {
    {   /* 0060cbf3 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060cbf4 MOV ECX,ESI */
    {   /* 0060cbf6 CALL 0x559de0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cbfbu);
        recomp_call(c, 0x559de0u);
    }
    c->eip = 0x60cbf6u; recomp_jump(c, 0x60cbfbu); return;
}
__attribute__((noinline)) void fn_0060cbfb(X86 *RECOMP_CTX c) {
    {   /* 0060cbfb CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x60cbfdu; recomp_jump(c, 0x60cc0fu); return; }  /* 0060cbfd JE 0x60cc0f */
    c->eip = 0x60cbfdu; recomp_jump(c, 0x60cbffu); return;
}
__attribute__((noinline)) void fn_0060cbff(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0060cbff MOV ECX,EBP */
    {   /* 0060cc01 CALL 0x55d4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cc06u);
        recomp_call(c, 0x55d4c0u);
    }
    c->eip = 0x60cc01u; recomp_jump(c, 0x60cc06u); return;
}
__attribute__((noinline)) void fn_0060cc06(X86 *RECOMP_CTX c) {
    {   /* 0060cc06 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060cc07 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cc0cu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60cc07u; recomp_jump(c, 0x60cc0cu); return;
}
__attribute__((noinline)) void fn_0060cc0c(X86 *RECOMP_CTX c) {
    {   /* 0060cc0c ADD ESP,0x4 */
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
    c->eip = 0x60cc0cu; recomp_jump(c, 0x60cc0fu); return;
}
__attribute__((noinline)) void fn_0060cc0f(X86 *RECOMP_CTX c) {
    {   /* 0060cc0f PUSH 0xc */
        uint32_t v_ = 0xcu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060cc11 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cc16u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x60cc11u; recomp_jump(c, 0x60cc16u); return;
}
__attribute__((noinline)) void fn_0060cc16(X86 *RECOMP_CTX c) {
    {   /* 0060cc16 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 0060cc19 MOV dword ptr [ESP + 0x28],EAX */
    {   /* 0060cc1d CMP EAX,EBX */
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
    wr8((c->r[4] + 0x20u), (uint8_t)(0x2u));  /* 0060cc1f MOV byte ptr [ESP + 0x20],0x2 */
    if (c->eflags_zf) { c->eip = 0x60cc24u; recomp_jump(c, 0x60cc31u); return; }  /* 0060cc24 JE 0x60cc31 */
    c->eip = 0x60cc24u; recomp_jump(c, 0x60cc26u); return;
}
__attribute__((noinline)) void fn_0060cc26(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060cc26 MOV ECX,EAX */
    {   /* 0060cc28 CALL 0x55dbe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cc2du);
        recomp_call(c, 0x55dbe0u);
    }
    c->eip = 0x60cc28u; recomp_jump(c, 0x60cc2du); return;
}
__attribute__((noinline)) void fn_0060cc2d(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0060cc2d MOV EBP,EAX */
    c->eip = 0x60cc2fu; recomp_jump(c, 0x60cc33u); return;  /* 0060cc2f JMP 0x60cc33 */
}
__attribute__((noinline)) void fn_0060cc31(X86 *RECOMP_CTX c) {
    {   /* 0060cc31 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60cc31u; recomp_jump(c, 0x60cc33u); return;
}
__attribute__((noinline)) void fn_0060cc33(X86 *RECOMP_CTX c) {
    {   /* 0060cc33 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060cc34 MOV ECX,ESI */
    wr8((c->r[4] + 0x24u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cc36 MOV byte ptr [ESP + 0x24],BL */
    {   /* 0060cc3a CALL 0x559e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cc3fu);
        recomp_call(c, 0x559e90u);
    }
    c->eip = 0x60cc3au; recomp_jump(c, 0x60cc3fu); return;
}
__attribute__((noinline)) void fn_0060cc3f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 0060cc3f MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 0060cc42 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060cc43 CALL 0x55dc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cc48u);
        recomp_call(c, 0x55dc30u);
    }
    c->eip = 0x60cc43u; recomp_jump(c, 0x60cc48u); return;
}
__attribute__((noinline)) void fn_0060cc48(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x2cu));  /* 0060cc48 MOV EDX,dword ptr [ESP + 0x2c] */
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 0060cc4c MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 0060cc4f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060cc50 CALL 0x55dc60 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cc55u);
        recomp_call(c, 0x55dc60u);
    }
    c->eip = 0x60cc50u; recomp_jump(c, 0x60cc55u); return;
}
__attribute__((noinline)) void fn_0060cc55(X86 *RECOMP_CTX c) {
    {   /* 0060cc55 CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x60cc57u; recomp_jump(c, 0x60cc69u); return; }  /* 0060cc57 JE 0x60cc69 */
    c->eip = 0x60cc57u; recomp_jump(c, 0x60cc59u); return;
}
__attribute__((noinline)) void fn_0060cc59(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0060cc59 MOV ECX,EBP */
    {   /* 0060cc5b CALL 0x463110 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cc60u);
        recomp_call(c, 0x463110u);
    }
    c->eip = 0x60cc5bu; recomp_jump(c, 0x60cc60u); return;
}
__attribute__((noinline)) void fn_0060cc60(X86 *RECOMP_CTX c) {
    {   /* 0060cc60 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060cc61 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cc66u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60cc61u; recomp_jump(c, 0x60cc66u); return;
}
__attribute__((noinline)) void fn_0060cc66(X86 *RECOMP_CTX c) {
    {   /* 0060cc66 ADD ESP,0x4 */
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
    c->eip = 0x60cc66u; recomp_jump(c, 0x60cc69u); return;
}
__attribute__((noinline)) void fn_0060cc69(X86 *RECOMP_CTX c) {
    {   /* 0060cc69 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr8((c->r[6] + 0x48u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cc6e MOV byte ptr [ESI + 0x48],BL */
    wr8((c->r[6] + 0x49u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cc71 MOV byte ptr [ESI + 0x49],BL */
    wr8((c->r[6] + 0x4au), (uint8_t)((uint8_t)c->r[3]));  /* 0060cc74 MOV byte ptr [ESI + 0x4a],BL */
    wr32((c->r[6] + 0x44u), (uint32_t)(c->r[3]));  /* 0060cc77 MOV dword ptr [ESI + 0x44],EBX */
    wr32((c->r[6] + 0xccu), (uint32_t)(c->r[7]));  /* 0060cc7a MOV dword ptr [ESI + 0xcc],EDI */
    wr8((c->r[6] + 0x4bu), (uint8_t)((uint8_t)c->r[3]));  /* 0060cc80 MOV byte ptr [ESI + 0x4b],BL */
    wr8((c->r[6] + 0x4cu), (uint8_t)((uint8_t)c->r[3]));  /* 0060cc83 MOV byte ptr [ESI + 0x4c],BL */
    wr8((c->r[6] + 0x4du), (uint8_t)((uint8_t)c->r[3]));  /* 0060cc86 MOV byte ptr [ESI + 0x4d],BL */
    wr8((c->r[6] + 0x4eu), (uint8_t)((uint8_t)c->r[3]));  /* 0060cc89 MOV byte ptr [ESI + 0x4e],BL */
    wr8((c->r[6] + 0x4fu), (uint8_t)((uint8_t)c->r[3]));  /* 0060cc8c MOV byte ptr [ESI + 0x4f],BL */
    wr32((c->r[6] + 0x50u), (uint32_t)(0xffu));  /* 0060cc8f MOV dword ptr [ESI + 0x50],0xff */
    wr32((c->r[6] + 0x54u), (uint32_t)(c->r[7]));  /* 0060cc96 MOV dword ptr [ESI + 0x54],EDI */
    wr8((c->r[6] + 0x58u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cc99 MOV byte ptr [ESI + 0x58],BL */
    wr8((c->r[6] + 0x59u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cc9c MOV byte ptr [ESI + 0x59],BL */
    wr8((c->r[6] + 0xc4u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cc9f MOV byte ptr [ESI + 0xc4],BL */
    {   /* 0060cca5 CALL 0x53bd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ccaau);
        recomp_call(c, 0x53bd30u);
    }
    c->eip = 0x60cca5u; recomp_jump(c, 0x60ccaau); return;
}
__attribute__((noinline)) void fn_0060ccaa(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x2cu), fto_float(c, ST(c, 0)));  /* 0060ccaa FST float ptr [ESP + 0x2c] */
    {   /* 0060ccae ADD ESP,0x4 */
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
    {   /* 0060ccb1 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ccb6u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x60ccb1u; recomp_jump(c, 0x60ccb6u); return;
}
__attribute__((noinline)) void fn_0060ccb6(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 0060ccb6 MOV EBP,EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 0060ccb8 MOV dword ptr [ESP + 0x10],EBP */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x10u)));  /* 0060ccbc FILD dword ptr [ESP + 0x10] */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 0060ccc0 FLD float ptr [ESP + 0x28] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 0060ccc4 FSUB ST1 */
    {   /* 0060ccc6 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060cccc FNSTSW AX */
    {   /* 0060ccce TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60ccd1u; recomp_jump(c, 0x60ccd9u); return; }  /* 0060ccd1 JE 0x60ccd9 */
    c->eip = 0x60ccd1u; recomp_jump(c, 0x60ccd3u); return;
}
__attribute__((noinline)) void fn_0060ccd3(X86 *RECOMP_CTX c) {
    {   /* 0060ccd3 FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->eip = 0x60ccd3u; recomp_jump(c, 0x60ccd9u); return;
}
__attribute__((noinline)) void fn_0060ccd9(X86 *RECOMP_CTX c) {
    {   /* 0060ccd9 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ccdeu);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x60ccd9u; recomp_jump(c, 0x60ccdeu); return;
}
__attribute__((noinline)) void fn_0060ccde(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x24u));  /* 0060ccde MOV ECX,dword ptr [ESI + 0x24] */
    {   /* 0060cce1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060cce2 CALL 0x55d550 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cce7u);
        recomp_call(c, 0x55d550u);
    }
    c->eip = 0x60cce2u; recomp_jump(c, 0x60cce7u); return;
}
__attribute__((noinline)) void fn_0060cce7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x28u));  /* 0060cce7 MOV ECX,dword ptr [ESI + 0x28] */
    {   /* 0060ccea PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060cceb CALL 0x668b30 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ccf0u);
        recomp_call(c, 0x668b30u);
    }
    c->eip = 0x60ccebu; recomp_jump(c, 0x60ccf0u); return;
}
__attribute__((noinline)) void fn_0060ccf0(X86 *RECOMP_CTX c) {
    c->r[0] = 0x3u;  /* 0060ccf0 MOV EAX,0x3 */
    c->r[1] = c->r[6];  /* 0060ccf5 MOV ECX,ESI */
    wr32((c->r[6] + 0xc8u), (uint32_t)(c->r[3]));  /* 0060ccf7 MOV dword ptr [ESI + 0xc8],EBX */
    wr32((c->r[6] + 0x6cu), (uint32_t)(c->r[3]));  /* 0060ccfd MOV dword ptr [ESI + 0x6c],EBX */
    wr32((c->r[6] + 0x70u), (uint32_t)(0xdu));  /* 0060cd00 MOV dword ptr [ESI + 0x70],0xd */
    wr32((c->r[6] + 0x74u), (uint32_t)(c->r[0]));  /* 0060cd07 MOV dword ptr [ESI + 0x74],EAX */
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0060cd0a MOV dword ptr [ESI + 0x78],EAX */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[3]));  /* 0060cd0d MOV dword ptr [ESI + 0x5c],EBX */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 0060cd10 MOV dword ptr [ESI + 0x60],EBX */
    wr32((c->r[6] + 0x64u), (uint32_t)(c->r[3]));  /* 0060cd13 MOV dword ptr [ESI + 0x64],EBX */
    wr32((c->r[6] + 0x68u), (uint32_t)(c->r[3]));  /* 0060cd16 MOV dword ptr [ESI + 0x68],EBX */
    wr32((c->r[6] + 0x7cu), (uint32_t)(c->r[3]));  /* 0060cd19 MOV dword ptr [ESI + 0x7c],EBX */
    wr32((c->r[6] + 0x80u), (uint32_t)(c->r[3]));  /* 0060cd1c MOV dword ptr [ESI + 0x80],EBX */
    wr32((c->r[6] + 0x84u), (uint32_t)(c->r[3]));  /* 0060cd22 MOV dword ptr [ESI + 0x84],EBX */
    wr32((c->r[6] + 0x88u), (uint32_t)(c->r[3]));  /* 0060cd28 MOV dword ptr [ESI + 0x88],EBX */
    wr32((c->r[6] + 0x8cu), (uint32_t)(c->r[3]));  /* 0060cd2e MOV dword ptr [ESI + 0x8c],EBX */
    wr32((c->r[6] + 0x90u), (uint32_t)(c->r[3]));  /* 0060cd34 MOV dword ptr [ESI + 0x90],EBX */
    wr32((c->r[6] + 0x98u), (uint32_t)(c->r[3]));  /* 0060cd3a MOV dword ptr [ESI + 0x98],EBX */
    wr32((c->r[6] + 0x94u), (uint32_t)(c->r[3]));  /* 0060cd40 MOV dword ptr [ESI + 0x94],EBX */
    wr32((c->r[6] + 0x9cu), (uint32_t)(c->r[3]));  /* 0060cd46 MOV dword ptr [ESI + 0x9c],EBX */
    wr32((c->r[6] + 0xa0u), (uint32_t)(c->r[3]));  /* 0060cd4c MOV dword ptr [ESI + 0xa0],EBX */
    wr32((c->r[6] + 0xa8u), (uint32_t)(c->r[3]));  /* 0060cd52 MOV dword ptr [ESI + 0xa8],EBX */
    wr32((c->r[6] + 0xa4u), (uint32_t)(c->r[3]));  /* 0060cd58 MOV dword ptr [ESI + 0xa4],EBX */
    wr32((c->r[6] + 0x180u), (uint32_t)(c->r[0]));  /* 0060cd5e MOV dword ptr [ESI + 0x180],EAX */
    {   /* 0060cd64 CALL 0x60c6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cd69u);
        recomp_call(c, 0x60c6e0u);
    }
    c->eip = 0x60cd64u; recomp_jump(c, 0x60cd69u); return;
}
__attribute__((noinline)) void fn_0060cd69(X86 *RECOMP_CTX c) {
    {   /* 0060cd69 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0xb0u), (uint32_t)(c->r[0]));  /* 0060cd6b MOV dword ptr [ESI + 0xb0],EAX */
    wr32((c->r[6] + 0xb4u), (uint32_t)(c->r[0]));  /* 0060cd71 MOV dword ptr [ESI + 0xb4],EAX */
    wr32((c->r[6] + 0xb8u), (uint32_t)(c->r[0]));  /* 0060cd77 MOV dword ptr [ESI + 0xb8],EAX */
    wr32((c->r[6] + 0xbcu), (uint32_t)(c->r[0]));  /* 0060cd7d MOV dword ptr [ESI + 0xbc],EAX */
    wr32((c->r[6] + 0xc0u), (uint32_t)(c->r[0]));  /* 0060cd83 MOV dword ptr [ESI + 0xc0],EAX */
    wr32((c->r[6] + 0xd0u), (uint32_t)(0x100u));  /* 0060cd89 MOV dword ptr [ESI + 0xd0],0x100 */
    wr32((c->r[6] + 0xd4u), (uint32_t)(c->r[3]));  /* 0060cd93 MOV dword ptr [ESI + 0xd4],EBX */
    wr32((c->r[6] + 0xd8u), (uint32_t)(c->r[3]));  /* 0060cd99 MOV dword ptr [ESI + 0xd8],EBX */
    wr32((c->r[6] + 0xdcu), (uint32_t)(c->r[7]));  /* 0060cd9f MOV dword ptr [ESI + 0xdc],EDI */
    wr32((c->r[6] + 0xecu), (uint32_t)(c->r[3]));  /* 0060cda5 MOV dword ptr [ESI + 0xec],EBX */
    wr32((c->r[6] + 0xf0u), (uint32_t)(c->r[3]));  /* 0060cdab MOV dword ptr [ESI + 0xf0],EBX */
    wr32((c->r[6] + 0xf4u), (uint32_t)(c->r[7]));  /* 0060cdb1 MOV dword ptr [ESI + 0xf4],EDI */
    wr32((c->r[6] + 0xf8u), (uint32_t)(c->r[3]));  /* 0060cdb7 MOV dword ptr [ESI + 0xf8],EBX */
    wr32((c->r[6] + 0xfcu), (uint32_t)(c->r[3]));  /* 0060cdbd MOV dword ptr [ESI + 0xfc],EBX */
    wr32((c->r[6] + 0x100u), (uint32_t)(c->r[7]));  /* 0060cdc3 MOV dword ptr [ESI + 0x100],EDI */
    wr32((c->r[6] + 0xe0u), (uint32_t)(c->r[3]));  /* 0060cdc9 MOV dword ptr [ESI + 0xe0],EBX */
    wr32((c->r[6] + 0xe4u), (uint32_t)(c->r[3]));  /* 0060cdcf MOV dword ptr [ESI + 0xe4],EBX */
    wr32((c->r[6] + 0xe8u), (uint32_t)(c->r[7]));  /* 0060cdd5 MOV dword ptr [ESI + 0xe8],EDI */
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0060cddb MOV ECX,dword ptr [ESI + 0x44] */
    wr32((c->r[6] + 0x104u), (uint32_t)(c->r[1]));  /* 0060cdde MOV dword ptr [ESI + 0x104],ECX */
    wr32((c->r[6] + 0x108u), (uint32_t)(0x3f800000u));  /* 0060cde4 MOV dword ptr [ESI + 0x108],0x3f800000 */
    wr32((c->r[6] + 0x10cu), (uint32_t)(c->r[7]));  /* 0060cdee MOV dword ptr [ESI + 0x10c],EDI */
    wr32((c->r[6] + 0x1b0u), (uint32_t)(c->r[3]));  /* 0060cdf4 MOV dword ptr [ESI + 0x1b0],EBX */
    wr32((c->r[6] + 0x1b4u), (uint32_t)(c->r[3]));  /* 0060cdfa MOV dword ptr [ESI + 0x1b4],EBX */
    wr32((c->r[6] + 0x1b8u), (uint32_t)(c->r[7]));  /* 0060ce00 MOV dword ptr [ESI + 0x1b8],EDI */
    wr8((c->r[6] + 0x115u), (uint8_t)(0x1u));  /* 0060ce06 MOV byte ptr [ESI + 0x115],0x1 */
    wr32((c->r[6] + 0x118u), (uint32_t)(c->r[3]));  /* 0060ce0d MOV dword ptr [ESI + 0x118],EBX */
    wr32((c->r[6] + 0x11cu), (uint32_t)(c->r[3]));  /* 0060ce13 MOV dword ptr [ESI + 0x11c],EBX */
    wr8((c->r[6] + 0x116u), (uint8_t)((uint8_t)c->r[3]));  /* 0060ce19 MOV byte ptr [ESI + 0x116],BL */
    wr8((c->r[6] + 0x130u), (uint8_t)((uint8_t)c->r[3]));  /* 0060ce1f MOV byte ptr [ESI + 0x130],BL */
    wr8((c->r[6] + 0x131u), (uint8_t)((uint8_t)c->r[3]));  /* 0060ce25 MOV byte ptr [ESI + 0x131],BL */
    wr32((c->r[6] + 0xacu), (uint32_t)(c->r[3]));  /* 0060ce2b MOV dword ptr [ESI + 0xac],EBX */
    wr32((c->r[6] + 0x12cu), (uint32_t)(c->r[3]));  /* 0060ce31 MOV dword ptr [ESI + 0x12c],EBX */
    wr8((c->r[6] + 0x114u), (uint8_t)((uint8_t)c->r[3]));  /* 0060ce37 MOV byte ptr [ESI + 0x114],BL */
    c->r[0] = rd32(0xb482d0u);  /* 0060ce3d MOV EAX,dword ptr [0xb482d0] */
    c->r[2] = (c->r[6] + 0x120u);  /* 0060ce42 LEA EDX,dword ptr [ESI + 0x120] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 0060ce48 MOV dword ptr [EDX],EAX */
    c->r[1] = rd32(0xb482d4u);  /* 0060ce4a MOV ECX,dword ptr [0xb482d4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 0060ce50 MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32(0xb482d8u);  /* 0060ce53 MOV EAX,dword ptr [0xb482d8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 0060ce58 MOV dword ptr [EDX + 0x8],EAX */
    wr8((c->r[6] + 0x158u), (uint8_t)((uint8_t)c->r[3]));  /* 0060ce5b MOV byte ptr [ESI + 0x158],BL */
    wr8((c->r[6] + 0x159u), (uint8_t)((uint8_t)c->r[3]));  /* 0060ce61 MOV byte ptr [ESI + 0x159],BL */
    wr8((c->r[6] + 0x15au), (uint8_t)((uint8_t)c->r[3]));  /* 0060ce67 MOV byte ptr [ESI + 0x15a],BL */
    {   /* 0060ce6d CMP dword ptr [ESI + 0x160],EBX */
        uint32_t ad_ = (c->r[6] + 0x160u);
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
    if (c->eflags_zf) { c->eip = 0x60ce73u; recomp_jump(c, 0x60ce93u); return; }  /* 0060ce73 JE 0x60ce93 */
    c->eip = 0x60ce73u; recomp_jump(c, 0x60ce75u); return;
}
__attribute__((noinline)) void fn_0060ce75(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x160u));  /* 0060ce75 MOV EAX,dword ptr [ESI + 0x160] */
    c->r[5] = rd32((c->r[0] + 0x4u));  /* 0060ce7b MOV EBP,dword ptr [EAX + 0x4] */
    {   /* 0060ce7e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060ce7f CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60ce84u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60ce7fu; recomp_jump(c, 0x60ce84u); return;
}
__attribute__((noinline)) void fn_0060ce84(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[5];  /* 0060ce84 MOV EAX,EBP */
    {   /* 0060ce86 ADD ESP,0x4 */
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
    {   /* 0060ce89 CMP EAX,EBX */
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
    wr32((c->r[6] + 0x160u), (uint32_t)(c->r[5]));  /* 0060ce8b MOV dword ptr [ESI + 0x160],EBP */
    if (!c->eflags_zf) { c->eip = 0x60ce91u; recomp_jump(c, 0x60ce75u); return; }  /* 0060ce91 JNE 0x60ce75 */
    c->eip = 0x60ce91u; recomp_jump(c, 0x60ce93u); return;
}
__attribute__((noinline)) void fn_0060ce93(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 0060ce93 MOV ECX,dword ptr [ESP + 0x34] */
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0060ce97 MOV EDX,dword ptr [ESP + 0x30] */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 0060ce9b MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0060ce9f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[6] + 0x15cu), (uint32_t)(c->r[3]));  /* 0060cea0 MOV dword ptr [ESI + 0x15c],EBX */
    {   /* 0060cea6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060cea7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060cea8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060cea9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060ceaa MOV ECX,ESI */
    wr32((c->r[6] + 0x178u), (uint32_t)(c->r[3]));  /* 0060ceac MOV dword ptr [ESI + 0x178],EBX */
    wr32((c->r[6] + 0x170u), (uint32_t)(c->r[3]));  /* 0060ceb2 MOV dword ptr [ESI + 0x170],EBX */
    wr8((c->r[6] + 0x174u), (uint8_t)((uint8_t)c->r[3]));  /* 0060ceb8 MOV byte ptr [ESI + 0x174],BL */
    wr8((c->r[6] + 0x17du), (uint8_t)((uint8_t)c->r[3]));  /* 0060cebe MOV byte ptr [ESI + 0x17d],BL */
    wr8((c->r[6] + 0x17eu), (uint8_t)((uint8_t)c->r[3]));  /* 0060cec4 MOV byte ptr [ESI + 0x17e],BL */
    wr8((c->r[6] + 0x17fu), (uint8_t)((uint8_t)c->r[3]));  /* 0060ceca MOV byte ptr [ESI + 0x17f],BL */
    wr8((c->r[6] + 0x17cu), (uint8_t)((uint8_t)c->r[3]));  /* 0060ced0 MOV byte ptr [ESI + 0x17c],BL */
    wr32((c->r[6] + 0x184u), (uint32_t)(c->r[7]));  /* 0060ced6 MOV dword ptr [ESI + 0x184],EDI */
    wr32((c->r[6] + 0x188u), (uint32_t)(c->r[7]));  /* 0060cedc MOV dword ptr [ESI + 0x188],EDI */
    wr8((c->r[6] + 0x15bu), (uint8_t)((uint8_t)c->r[3]));  /* 0060cee2 MOV byte ptr [ESI + 0x15b],BL */
    wr32((c->r[6] + 0x1a8u), (uint32_t)(c->r[3]));  /* 0060cee8 MOV dword ptr [ESI + 0x1a8],EBX */
    {   /* 0060ceee CALL 0x606500 */
        c->r[4] -= 4; wr32(c->r[4], 0x60cef3u);
        recomp_call(c, 0x606500u);
    }
    c->eip = 0x60ceeeu; recomp_jump(c, 0x60cef3u); return;
}
__attribute__((noinline)) void fn_0060cef3(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x18u), (uint32_t)(0xcu));  /* 0060cef3 MOV dword ptr [ESI + 0x18],0xc */
    {   /* 0060cefa XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = 0x9u;  /* 0060cefc MOV ECX,0x9 */
    c->eip = 0x60cefcu; recomp_jump(c, 0x60cf01u); return;
}
__attribute__((noinline)) void fn_0060cf01(X86 *RECOMP_CTX c) {
    {   /* 0060cf01 CMP dword ptr [EAX*0x4 + 0xac02e0],ECX */
        uint32_t ad_ = (c->r[0] * 4u + 0xac02e0u);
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
    if (c->eflags_zf) { c->eip = 0x60cf08u; recomp_jump(c, 0x60cf10u); return; }  /* 0060cf08 JE 0x60cf10 */
    c->eip = 0x60cf08u; recomp_jump(c, 0x60cf0au); return;
}
__attribute__((noinline)) void fn_0060cf0a(X86 *RECOMP_CTX c) {
    {   /* 0060cf0a INC EAX */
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
    {   /* 0060cf0b CMP EAX,0x2 */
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
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x60cf0eu; recomp_jump(c, 0x60cf01u); return; }  /* 0060cf0e JL 0x60cf01 */
    c->eip = 0x60cf0eu; recomp_jump(c, 0x60cf10u); return;
}
__attribute__((noinline)) void fn_0060cf10(X86 *RECOMP_CTX c) {
    {   /* 0060cf10 CMP EAX,0x2 */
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
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060cf13 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 0060cf16 MOV ECX,dword ptr [ECX + 0x58] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x60cf19u; recomp_jump(c, 0x60cf24u); return; }  /* 0060cf19 JGE 0x60cf24 */
    c->eip = 0x60cf19u; recomp_jump(c, 0x60cf1bu); return;
}
__attribute__((noinline)) void fn_0060cf1b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[1]);  /* 0060cf1b MOV EDX,dword ptr [ECX] */
    {   /* 0060cf1d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060cf1e CALL dword ptr [EDX + 0x178] */
        uint32_t t_ = rd32((c->r[2] + 0x178u));
        c->r[4] -= 4; wr32(c->r[4], 0x60cf24u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60cf1eu; recomp_jump(c, 0x60cf24u); return;
}
__attribute__((noinline)) void fn_0060cf24(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0x192u), (uint16_t)((uint16_t)c->r[3]));  /* 0060cf24 MOV word ptr [ESI + 0x192],BX */
    wr8((c->r[6] + 0x194u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cf2b MOV byte ptr [ESI + 0x194],BL */
    wr8((c->r[6] + 0x195u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cf31 MOV byte ptr [ESI + 0x195],BL */
    wr8((c->r[6] + 0x196u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cf37 MOV byte ptr [ESI + 0x196],BL */
    wr8((c->r[6] + 0x197u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cf3d MOV byte ptr [ESI + 0x197],BL */
    wr32((c->r[6] + 0x198u), (uint32_t)(c->r[3]));  /* 0060cf43 MOV dword ptr [ESI + 0x198],EBX */
    wr32((c->r[6] + 0x19cu), (uint32_t)(c->r[3]));  /* 0060cf49 MOV dword ptr [ESI + 0x19c],EBX */
    wr32((c->r[6] + 0x1a0u), (uint32_t)(c->r[3]));  /* 0060cf4f MOV dword ptr [ESI + 0x1a0],EBX */
    wr8((c->r[6] + 0x190u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cf55 MOV byte ptr [ESI + 0x190],BL */
    wr8((c->r[6] + 0x1a4u), (uint8_t)((uint8_t)c->r[3]));  /* 0060cf5b MOV byte ptr [ESI + 0x1a4],BL */
    wr8((c->r[6] + 0x191u), (uint8_t)(0x1u));  /* 0060cf61 MOV byte ptr [ESI + 0x191],0x1 */
    c->r[1] = rd32(0xae4150u);  /* 0060cf68 MOV ECX,dword ptr [0xae4150] */
    c->r[0] = c->r[1];  /* 0060cf6e MOV EAX,ECX */
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0060cf70 CDQ */
    c->r[5] = 0xau;  /* 0060cf71 MOV EBP,0xa */
    {   /* 0060cf76 IDIV EBP */
        idiv32(c, (uint32_t)(c->r[5]), 0x60cf76u);
        if (reob_fault) return;
    }
    {   /* 0060cf78 INC ECX */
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
    wr32(0xae4150u, (uint32_t)(c->r[1]));  /* 0060cf79 MOV dword ptr [0xae4150],ECX */
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0060cf7f MOV EAX,dword ptr [ESI + 0x44] */
    wr32((c->r[6] + 0x164u), (uint32_t)(c->r[0]));  /* 0060cf82 MOV dword ptr [ESI + 0x164],EAX */
    wr32((c->r[6] + 0x16cu), (uint32_t)(c->r[7]));  /* 0060cf88 MOV dword ptr [ESI + 0x16c],EDI */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[2]));  /* 0060cf8e MOV dword ptr [ESP + 0x2c],EDX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x2cu)));  /* 0060cf92 FILD dword ptr [ESP + 0x2c] */
    {   /* 0060cf96 FMUL float ptr [0x9eb6c0] */
        double v_ = (double)rdf32(0x9eb6c0u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    wrf32((c->r[6] + 0x168u), fto_float(c, ST(c, 0)));  /* 0060cf9c FST float ptr [ESI + 0x168] */
    c->r[1] = rd32((c->r[6] + 0x44u));  /* 0060cfa2 MOV ECX,dword ptr [ESI + 0x44] */
    wr32((c->r[6] + 0x140u), (uint32_t)(c->r[1]));  /* 0060cfa5 MOV dword ptr [ESI + 0x140],ECX */
    wrf32((c->r[6] + 0x144u), fto_float(c, ST(c, 0)));  /* 0060cfab FST float ptr [ESI + 0x144] */
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 0060cfb1 MOV ECX,dword ptr [ESP + 0x18] */
    wr32((c->r[6] + 0x148u), (uint32_t)(c->r[7]));  /* 0060cfb5 MOV dword ptr [ESI + 0x148],EDI */
    c->r[2] = rd32((c->r[6] + 0x44u));  /* 0060cfbb MOV EDX,dword ptr [ESI + 0x44] */
    wrf32((c->r[6] + 0x138u), fto_float(c, ST(c, 0)));  /* 0060cfbe FST float ptr [ESI + 0x138] */
    wr32((c->r[6] + 0x13cu), (uint32_t)(c->r[7]));  /* 0060cfc4 MOV dword ptr [ESI + 0x13c],EDI */
    wr32((c->r[6] + 0x134u), (uint32_t)(c->r[2]));  /* 0060cfca MOV dword ptr [ESI + 0x134],EDX */
    c->r[0] = rd32((c->r[6] + 0x44u));  /* 0060cfd0 MOV EAX,dword ptr [ESI + 0x44] */
    {   /* 0060cfd3 FSTP float ptr [ESI + 0x150] */
        wrf32((c->r[6] + 0x150u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    wr32((c->r[6] + 0x154u), (uint32_t)(c->r[7]));  /* 0060cfd9 MOV dword ptr [ESI + 0x154],EDI */
    wr32((c->r[6] + 0x14cu), (uint32_t)(c->r[0]));  /* 0060cfdf MOV dword ptr [ESI + 0x14c],EAX */
    {   /* 0060cfe5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[6] + 0x1adu), (uint8_t)((uint8_t)c->r[3]));  /* 0060cfe6 MOV byte ptr [ESI + 0x1ad],BL */
    wr8((c->r[6] + 0x1aeu), (uint8_t)((uint8_t)c->r[3]));  /* 0060cfec MOV byte ptr [ESI + 0x1ae],BL */
    wr8((c->r[6] + 0x1bcu), (uint8_t)((uint8_t)c->r[3]));  /* 0060cff2 MOV byte ptr [ESI + 0x1bc],BL */
    wr8((c->r[6] + 0x1acu), (uint8_t)(0xffu));  /* 0060cff8 MOV byte ptr [ESI + 0x1ac],0xff */
    wr8((c->r[6] + 0x1bdu), (uint8_t)(0x1u));  /* 0060cfff MOV byte ptr [ESI + 0x1bd],0x1 */
    c->r[0] = c->r[6];  /* 0060d006 MOV EAX,ESI */
    {   /* 0060d008 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060d009 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0060d00a POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 0060d00b MOV dword ptr FS:[0x0],ECX */
    {   /* 0060d012 ADD ESP,0x14 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 20u; recomp_return(c); return;  /* 0060d015 RET 0x10 */
}
__attribute__((noinline)) void fn_0060d020(X86 *RECOMP_CTX c) {
    {   /* 0060d020 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060d021 MOV ESI,ECX */
    {   /* 0060d023 CALL 0x609290 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d028u);
        recomp_call(c, 0x609290u);
    }
    c->eip = 0x60d023u; recomp_jump(c, 0x60d028u); return;
}
__attribute__((noinline)) void fn_0060d028(X86 *RECOMP_CTX c) {
    {   /* 0060d028 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d02du; recomp_jump(c, 0x60d038u); return; }  /* 0060d02d JE 0x60d038 */
    c->eip = 0x60d02du; recomp_jump(c, 0x60d02fu); return;
}
__attribute__((noinline)) void fn_0060d02f(X86 *RECOMP_CTX c) {
    {   /* 0060d02f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d030 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d035u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x60d030u; recomp_jump(c, 0x60d035u); return;
}
__attribute__((noinline)) void fn_0060d035(X86 *RECOMP_CTX c) {
    {   /* 0060d035 ADD ESP,0x4 */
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
    c->eip = 0x60d035u; recomp_jump(c, 0x60d038u); return;
}
__attribute__((noinline)) void fn_0060d038(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 0060d038 MOV EAX,ESI */
    {   /* 0060d03a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 0060d03b RET 0x4 */
}
__attribute__((noinline)) void fn_0060d040(X86 *RECOMP_CTX c) {
    {   /* 0060d040 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0060d041 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0060d045 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d046 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060d047 MOV ESI,ECX */
    wr8(c->r[0], (uint8_t)(0x0u));  /* 0060d049 MOV byte ptr [EAX],0x0 */
    c->r[7] = 0xffu;  /* 0060d04c MOV EDI,0xff */
    {   /* 0060d051 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d056u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60d051u; recomp_jump(c, 0x60d056u); return;
}
__attribute__((noinline)) void fn_0060d056(X86 *RECOMP_CTX c) {
    {   /* 0060d056 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d058u; recomp_jump(c, 0x60d062u); return; }  /* 0060d058 JNE 0x60d062 */
    c->eip = 0x60d058u; recomp_jump(c, 0x60d05au); return;
}
__attribute__((noinline)) void fn_0060d05a(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[7];  /* 0060d05a MOV EAX,EDI */
    {   /* 0060d05c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060d05d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060d05e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 0060d05f RET 0x20 */
}
__attribute__((noinline)) void fn_0060d062(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d062 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060d065 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d066 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d067 CALL 0x4ce540 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d06cu);
        recomp_call(c, 0x4ce540u);
    }
    c->eip = 0x60d067u; recomp_jump(c, 0x60d06cu); return;
}
__attribute__((noinline)) void fn_0060d06c(X86 *RECOMP_CTX c) {
    {   /* 0060d06c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d06eu; recomp_jump(c, 0x60d085u); return; }  /* 0060d06e JE 0x60d085 */
    c->eip = 0x60d06eu; recomp_jump(c, 0x60d070u); return;
}
__attribute__((noinline)) void fn_0060d070(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d070 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060d073 CALL 0x5d2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d078u);
        recomp_call(c, 0x5d2450u);
    }
    c->eip = 0x60d073u; recomp_jump(c, 0x60d078u); return;
}
__attribute__((noinline)) void fn_0060d078(X86 *RECOMP_CTX c) {
    {   /* 0060d078 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d07au; recomp_jump(c, 0x60d085u); return; }  /* 0060d07a JE 0x60d085 */
    c->eip = 0x60d07au; recomp_jump(c, 0x60d07cu); return;
}
__attribute__((noinline)) void fn_0060d07c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 0060d07c MOV ECX,dword ptr [ESP + 0x30] */
    wr8(c->r[1], (uint8_t)(0x0u));  /* 0060d080 MOV byte ptr [ECX],0x0 */
    c->eip = 0x60d083u; recomp_jump(c, 0x60d0d9u); return;  /* 0060d083 JMP 0x60d0d9 */
}
__attribute__((noinline)) void fn_0060d085(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x3cu));  /* 0060d085 MOV EBX,dword ptr [ESI + 0x3c] */
    c->r[1] = c->r[6];  /* 0060d088 MOV ECX,ESI */
    {   /* 0060d08a CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d08fu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60d08au; recomp_jump(c, 0x60d08fu); return;
}
__attribute__((noinline)) void fn_0060d08f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x3cu));  /* 0060d08f MOV EDX,dword ptr [ESI + 0x3c] */
    c->r[5] = c->r[0];  /* 0060d092 MOV EBP,EAX */
    c->r[0] = rd32(c->r[3]);  /* 0060d094 MOV EAX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0060d096 MOV ECX,EBX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[2]));  /* 0060d098 MOV dword ptr [ESP + 0x10],EDX */
    {   /* 0060d09c CALL dword ptr [EAX + 0x25c] */
        uint32_t t_ = rd32((c->r[0] + 0x25cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60d0a2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d09cu; recomp_jump(c, 0x60d0a2u); return;
}
__attribute__((noinline)) void fn_0060d0a2(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[5]);  /* 0060d0a2 MOV EDX,dword ptr [EBP] */
    c->r[1] = c->r[5];  /* 0060d0a5 MOV ECX,EBP */
    {   /* 0060d0a7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d0a8 CALL dword ptr [EDX + 0x19c] */
        uint32_t t_ = rd32((c->r[2] + 0x19cu));
        c->r[4] -= 4; wr32(c->r[4], 0x60d0aeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d0a8u; recomp_jump(c, 0x60d0aeu); return;
}
__attribute__((noinline)) void fn_0060d0ae(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x14u));  /* 0060d0ae MOV EBX,dword ptr [ESP + 0x14] */
    c->r[1] = c->r[3];  /* 0060d0b2 MOV ECX,EBX */
    {   /* 0060d0b4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0060d0b5 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0060d0b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d0ba CALL 0x5e8b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d0bfu);
        recomp_call(c, 0x5e8b60u);
    }
    c->eip = 0x60d0bau; recomp_jump(c, 0x60d0bfu); return;
}
__attribute__((noinline)) void fn_0060d0bf(X86 *RECOMP_CTX c) {
    {   /* 0060d0bf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0060d0c0 MOV ECX,EBX */
    {   /* 0060d0c2 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060d0c5 CALL 0x5d4fe0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d0cau);
        recomp_call(c, 0x5d4fe0u);
    }
    c->eip = 0x60d0c5u; recomp_jump(c, 0x60d0cau); return;
}
__attribute__((noinline)) void fn_0060d0ca(X86 *RECOMP_CTX c) {
    {   /* 0060d0ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d0cb CALL 0x53b550 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d0d0u);
        recomp_call(c, 0x53b550u);
    }
    c->eip = 0x60d0cbu; recomp_jump(c, 0x60d0d0u); return;
}
__attribute__((noinline)) void fn_0060d0d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x44u));  /* 0060d0d0 MOV ECX,dword ptr [ESP + 0x44] */
    {   /* 0060d0d4 ADD ESP,0x14 */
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
    wr8(c->r[1], (uint8_t)((uint8_t)c->r[0]));  /* 0060d0d7 MOV byte ptr [ECX],AL */
    c->eip = 0x60d0d7u; recomp_jump(c, 0x60d0d9u); return;
}
__attribute__((noinline)) void fn_0060d0d9(X86 *RECOMP_CTX c) {
    {   /* 0060d0d9 CMP dword ptr [ESI + 0x6c],0x4 */
        uint32_t ad_ = (c->r[6] + 0x6cu);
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
    if (!c->eflags_zf) { c->eip = 0x60d0ddu; recomp_jump(c, 0x60d112u); return; }  /* 0060d0dd JNE 0x60d112 */
    c->eip = 0x60d0ddu; recomp_jump(c, 0x60d0dfu); return;
}
__attribute__((noinline)) void fn_0060d0df(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadd538u));  /* 0060d0df FLD float ptr [0xadd538] */
    {   /* 0060d0e5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d0e7 FADD float ptr [ESP + 0x24] */
        double v_ = (double)rdf32((c->r[4] + 0x24u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0060d0eb FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060d0ef CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d0f4u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x60d0efu; recomp_jump(c, 0x60d0f4u); return;
}
__attribute__((noinline)) void fn_0060d0f4(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((int32_t)c->r[0] >> 31);  /* 0060d0f4 CDQ */
    c->r[1] = 0x64u;  /* 0060d0f5 MOV ECX,0x64 */
    {   /* 0060d0fa IDIV ECX */
        idiv32(c, (uint32_t)(c->r[1]), 0x60d0fau);
        if (reob_fault) return;
    }
    {   /* 0060d0fc ADD ESP,0x4 */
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
    {   /* 0060d0ff CMP EDX,0x2 */
        uint32_t a_ = c->r[2], b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x60d102u; recomp_jump(c, 0x60d112u); return; }  /* 0060d102 JGE 0x60d112 */
    c->eip = 0x60d102u; recomp_jump(c, 0x60d104u); return;
}
__attribute__((noinline)) void fn_0060d104(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9ec940u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0060d10e FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x60d10eu; recomp_jump(c, 0x60d112u); return;
}
__attribute__((noinline)) void fn_0060d112(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x20u));  /* 0060d112 MOV EBP,dword ptr [ESP + 0x20] */
    c->r[3] = rd32((c->r[4] + 0x1cu));  /* 0060d116 MOV EBX,dword ptr [ESP + 0x1c] */
    {   /* 0060d11a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d11c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d11d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060d11e MOV ECX,ESI */
    {   /* 0060d120 CALL 0x6025b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d125u);
        recomp_call(c, 0x6025b0u);
    }
    c->eip = 0x60d120u; recomp_jump(c, 0x60d125u); return;
}
__attribute__((noinline)) void fn_0060d125(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[4] + 0x18u))) & 0xffu);  /* 0060d125 MOV CL,byte ptr [ESP + 0x18] */
    {   /* 0060d129 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[0]));  /* 0060d12b MOV byte ptr [ESP + 0x20],AL */
    if (!c->eflags_zf) { c->eip = 0x60d12fu; recomp_jump(c, 0x60d184u); return; }  /* 0060d12f JNE 0x60d184 */
    c->eip = 0x60d12fu; recomp_jump(c, 0x60d131u); return;
}
__attribute__((noinline)) void fn_0060d131(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 0060d131 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 0060d135 CMP byte ptr [EDX],0x0 */
        uint32_t ad_ = c->r[2];
        uint32_t a_ = rd8(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d138u; recomp_jump(c, 0x60d176u); return; }  /* 0060d138 JNE 0x60d176 */
    c->eip = 0x60d138u; recomp_jump(c, 0x60d13au); return;
}
__attribute__((noinline)) void fn_0060d13a(X86 *RECOMP_CTX c) {
    {   /* 0060d13a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d13cu; recomp_jump(c, 0x60d1fbu); return; }  /* 0060d13c JE 0x60d1fb */
    c->eip = 0x60d13cu; recomp_jump(c, 0x60d142u); return;
}
__attribute__((noinline)) void fn_0060d142(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad0b08u);  /* 0060d142 MOV EAX,dword ptr [0xad0b08] */
    c->r[6] = rd32((c->r[6] + 0x3cu));  /* 0060d147 MOV ESI,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[6]);  /* 0060d14a MOV EDX,dword ptr [ESI] */
    {   /* 0060d14c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d14e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d14f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060d151 MOV ECX,ESI */
    {   /* 0060d153 CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d159u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d153u; recomp_jump(c, 0x60d159u); return;
}
__attribute__((noinline)) void fn_0060d159(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060d159 MOV ECX,EAX */
    {   /* 0060d15b CALL 0x46b520 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d160u);
        recomp_call(c, 0x46b520u);
    }
    c->eip = 0x60d15bu; recomp_jump(c, 0x60d160u); return;
}
__attribute__((noinline)) void fn_0060d160(X86 *RECOMP_CTX c) {
    {   /* 0060d160 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060d162 CMP AL,0x6c */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x6cu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0060d164 SETNE CL */
    {   /* 0060d167 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0060d168 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060d169 ADD ECX,0x14 */
        uint32_t a_ = c->r[1], b_ = 0x14u;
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
    c->r[7] = c->r[1];  /* 0060d16c MOV EDI,ECX */
    c->r[0] = c->r[7];  /* 0060d16e MOV EAX,EDI */
    {   /* 0060d170 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060d171 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060d172 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 0060d173 RET 0x20 */
}
__attribute__((noinline)) void fn_0060d176(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 0060d176 MOV EDX,dword ptr [ESP + 0x28] */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0060d17a MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 0060d17e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d180 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d181 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x60d182u; recomp_jump(c, 0x60d1f0u); return;  /* 0060d182 JMP 0x60d1f0 */
}
__attribute__((noinline)) void fn_0060d184(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d184 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060d187 MOV EDX,dword ptr [ECX] */
    {   /* 0060d189 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d18b CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d191u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d18bu; recomp_jump(c, 0x60d191u); return;
}
__attribute__((noinline)) void fn_0060d191(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060d191 MOV ECX,EAX */
    {   /* 0060d193 CALL 0x469ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d198u);
        recomp_call(c, 0x469ee0u);
    }
    c->eip = 0x60d193u; recomp_jump(c, 0x60d198u); return;
}
__attribute__((noinline)) void fn_0060d198(X86 *RECOMP_CTX c) {
    {   /* 0060d198 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x60d19bu; recomp_jump(c, 0x60d1fbu); return; }  /* 0060d19b JNE 0x60d1fb */
    c->eip = 0x60d19bu; recomp_jump(c, 0x60d19du); return;
}
__attribute__((noinline)) void fn_0060d19d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x30u));  /* 0060d19d MOV EAX,dword ptr [ESP + 0x30] */
    {   /* 0060d1a1 CMP byte ptr [EAX],0x0 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 0x0u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d1a4u; recomp_jump(c, 0x60d1e4u); return; }  /* 0060d1a4 JNE 0x60d1e4 */
    c->eip = 0x60d1a4u; recomp_jump(c, 0x60d1a6u); return;
}
__attribute__((noinline)) void fn_0060d1a6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x20u))) & 0xffu);  /* 0060d1a6 MOV AL,byte ptr [ESP + 0x20] */
    {   /* 0060d1aa TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d1acu; recomp_jump(c, 0x60d1fbu); return; }  /* 0060d1ac JE 0x60d1fb */
    c->eip = 0x60d1acu; recomp_jump(c, 0x60d1aeu); return;
}
__attribute__((noinline)) void fn_0060d1ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d1ae MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060d1b1 MOV EDX,dword ptr [ECX] */
    {   /* 0060d1b3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d1b5 PUSH 0xa2d6ec */
        uint32_t v_ = 0xa2d6ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d1ba PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d1bc CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d1c2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d1bcu; recomp_jump(c, 0x60d1c2u); return;
}
__attribute__((noinline)) void fn_0060d1c2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060d1c2 MOV ECX,EAX */
    {   /* 0060d1c4 CALL 0x46b470 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d1c9u);
        recomp_call(c, 0x46b470u);
    }
    c->eip = 0x60d1c4u; recomp_jump(c, 0x60d1c9u); return;
}
__attribute__((noinline)) void fn_0060d1c9(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0060d1c9 MOV EDI,EAX */
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 0060d1cb MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 0060d1cf INC EDI */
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
    {   /* 0060d1d0 NEG EDI */
        uint32_t b_ = c->r[7], a_ = 0u;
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
    {   /* 0060d1d2 SBB EDI,EDI */
        uint32_t a_ = c->r[7], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_ - c->eflags_cf;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060d1d4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0060d1d5 ADD EDI,0x15 */
        uint32_t a_ = c->r[7], b_ = 0x15u;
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
    {   /* 0060d1d8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr8(c->r[0], (uint8_t)(0x1u));  /* 0060d1d9 MOV byte ptr [EAX],0x1 */
    c->r[0] = c->r[7];  /* 0060d1dc MOV EAX,EDI */
    {   /* 0060d1de POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060d1df POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060d1e0 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 0060d1e1 RET 0x20 */
}
__attribute__((noinline)) void fn_0060d1e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0060d1e4 MOV ECX,dword ptr [ESP + 0x28] */
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 0060d1e8 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0060d1ec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d1ee PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d1ef PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x60d1efu; recomp_jump(c, 0x60d1f0u); return;
}
__attribute__((noinline)) void fn_0060d1f0(X86 *RECOMP_CTX c) {
    {   /* 0060d1f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060d1f1 MOV ECX,ESI */
    {   /* 0060d1f3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d1f4 CALL 0x60aae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d1f9u);
        recomp_call(c, 0x60aae0u);
    }
    c->eip = 0x60d1f4u; recomp_jump(c, 0x60d1f9u); return;
}
__attribute__((noinline)) void fn_0060d1f9(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0060d1f9 MOV EDI,EAX */
    c->eip = 0x60d1f9u; recomp_jump(c, 0x60d1fbu); return;
}
__attribute__((noinline)) void fn_0060d1fb(X86 *RECOMP_CTX c) {
    {   /* 0060d1fb POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0060d1fc POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[0] = c->r[7];  /* 0060d1fd MOV EAX,EDI */
    {   /* 0060d1ff POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060d200 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060d201 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 36u; recomp_return(c); return;  /* 0060d202 RET 0x20 */
}
__attribute__((noinline)) void fn_0060d210(X86 *RECOMP_CTX c) {
    {   /* 0060d210 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060d211 MOV ESI,ECX */
    {   /* 0060d213 CMP dword ptr [ESI + 0x74],0x1 */
        uint32_t ad_ = (c->r[6] + 0x74u);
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
    if (!c->eflags_zf) { c->eip = 0x60d217u; recomp_jump(c, 0x60d2dau); return; }  /* 0060d217 JNE 0x60d2da */
    c->eip = 0x60d217u; recomp_jump(c, 0x60d21du); return;
}
__attribute__((noinline)) void fn_0060d21d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d21d MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060d220 CALL 0x5d9f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d225u);
        recomp_call(c, 0x5d9f70u);
    }
    c->eip = 0x60d220u; recomp_jump(c, 0x60d225u); return;
}
__attribute__((noinline)) void fn_0060d225(X86 *RECOMP_CTX c) {
    {   /* 0060d225 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d227u; recomp_jump(c, 0x60d236u); return; }  /* 0060d227 JNE 0x60d236 */
    c->eip = 0x60d227u; recomp_jump(c, 0x60d229u); return;
}
__attribute__((noinline)) void fn_0060d229(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x74u));  /* 0060d229 MOV EAX,dword ptr [ESI + 0x74] */
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[0]));  /* 0060d22c MOV dword ptr [ESI + 0x78],EAX */
    wr32((c->r[6] + 0x74u), (uint32_t)(0x3u));  /* 0060d22f MOV dword ptr [ESI + 0x74],0x3 */
    c->eip = 0x60d22fu; recomp_jump(c, 0x60d236u); return;
}
__attribute__((noinline)) void fn_0060d236(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d236 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[1] + 0x58u));  /* 0060d239 MOV ECX,dword ptr [ECX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060d23c MOV EDX,dword ptr [ECX] */
    {   /* 0060d23e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d23f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d241 CALL dword ptr [EDX + 0xf4] */
        uint32_t t_ = rd32((c->r[2] + 0xf4u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d247u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d241u; recomp_jump(c, 0x60d247u); return;
}
__attribute__((noinline)) void fn_0060d247(X86 *RECOMP_CTX c) {
    {   /* 0060d247 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d249u; recomp_jump(c, 0x60d25bu); return; }  /* 0060d249 JNE 0x60d25b */
    c->eip = 0x60d249u; recomp_jump(c, 0x60d24bu); return;
}
__attribute__((noinline)) void fn_0060d24b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x3cu));  /* 0060d24b MOV EAX,dword ptr [ESI + 0x3c] */
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 0060d24e MOV ECX,dword ptr [EAX + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0060d251 MOV EDX,dword ptr [ECX] */
    {   /* 0060d253 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d255 CALL dword ptr [EDX + 0xe8] */
        uint32_t t_ = rd32((c->r[2] + 0xe8u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d25bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d255u; recomp_jump(c, 0x60d25bu); return;
}
__attribute__((noinline)) void fn_0060d25b(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0060d25b MOV EDI,EAX */
    {   /* 0060d25d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d25fu; recomp_jump(c, 0x60d2d9u); return; }  /* 0060d25f JE 0x60d2d9 */
    c->eip = 0x60d25fu; recomp_jump(c, 0x60d261u); return;
}
__attribute__((noinline)) void fn_0060d261(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d261 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0060d264 MOV EAX,dword ptr [ECX] */
    {   /* 0060d266 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d267 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060d269 CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d26fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d269u; recomp_jump(c, 0x60d26fu); return;
}
__attribute__((noinline)) void fn_0060d26f(X86 *RECOMP_CTX c) {
    {   /* 0060d26f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d271u; recomp_jump(c, 0x60d2a7u); return; }  /* 0060d271 JE 0x60d2a7 */
    c->eip = 0x60d271u; recomp_jump(c, 0x60d273u); return;
}
__attribute__((noinline)) void fn_0060d273(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d273 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060d276 MOV EDX,dword ptr [ECX] */
    {   /* 0060d278 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d27a CALL dword ptr [EDX + 0x164] */
        uint32_t t_ = rd32((c->r[2] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d280u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d27au; recomp_jump(c, 0x60d280u); return;
}
__attribute__((noinline)) void fn_0060d280(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060d280 MOV ECX,EAX */
    {   /* 0060d282 CALL 0x469e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d287u);
        recomp_call(c, 0x469e70u);
    }
    c->eip = 0x60d282u; recomp_jump(c, 0x60d287u); return;
}
__attribute__((noinline)) void fn_0060d287(X86 *RECOMP_CTX c) {
    {   /* 0060d287 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d289u; recomp_jump(c, 0x60d2a7u); return; }  /* 0060d289 JE 0x60d2a7 */
    c->eip = 0x60d289u; recomp_jump(c, 0x60d28bu); return;
}
__attribute__((noinline)) void fn_0060d28b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d28b MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[0] = rd32(c->r[1]);  /* 0060d28e MOV EAX,dword ptr [ECX] */
    {   /* 0060d290 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d292 CALL dword ptr [EAX + 0x164] */
        uint32_t t_ = rd32((c->r[0] + 0x164u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d298u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d292u; recomp_jump(c, 0x60d298u); return;
}
__attribute__((noinline)) void fn_0060d298(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060d298 MOV ECX,EAX */
    {   /* 0060d29a CALL 0x469e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d29fu);
        recomp_call(c, 0x469e70u);
    }
    c->eip = 0x60d29au; recomp_jump(c, 0x60d29fu); return;
}
__attribute__((noinline)) void fn_0060d29f(X86 *RECOMP_CTX c) {
    {   /* 0060d29f CMP dword ptr [EAX + 0x44],0x1 */
        uint32_t ad_ = (c->r[0] + 0x44u);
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
    if (c->eflags_zf) { c->eip = 0x60d2a3u; recomp_jump(c, 0x60d2a7u); return; }  /* 0060d2a3 JE 0x60d2a7 */
    c->eip = 0x60d2a3u; recomp_jump(c, 0x60d2a5u); return;
}
__attribute__((noinline)) void fn_0060d2a5(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0060d2a5 MOV BL,0x1 */
    c->eip = 0x60d2a5u; recomp_jump(c, 0x60d2a7u); return;
}
__attribute__((noinline)) void fn_0060d2a7(X86 *RECOMP_CTX c) {
    {   /* 0060d2a7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0060d2a9 MOV ECX,EDI */
    {   /* 0060d2ab CALL 0x47d890 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d2b0u);
        recomp_call(c, 0x47d890u);
    }
    c->eip = 0x60d2abu; recomp_jump(c, 0x60d2b0u); return;
}
__attribute__((noinline)) void fn_0060d2b0(X86 *RECOMP_CTX c) {
    {   /* 0060d2b0 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060d2b6 FNSTSW AX */
    {   /* 0060d2b8 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x60d2bbu; recomp_jump(c, 0x60d2dcu); return; }  /* 0060d2bb JP 0x60d2dc */
    c->eip = 0x60d2bbu; recomp_jump(c, 0x60d2bdu); return;
}
__attribute__((noinline)) void fn_0060d2bd(X86 *RECOMP_CTX c) {
    {   /* 0060d2bd TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d2bfu; recomp_jump(c, 0x60d2dcu); return; }  /* 0060d2bf JNE 0x60d2dc */
    c->eip = 0x60d2bfu; recomp_jump(c, 0x60d2c1u); return;
}
__attribute__((noinline)) void fn_0060d2c1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d2c1 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060d2c4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d2c6 CALL 0x5e8ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d2cbu);
        recomp_call(c, 0x5e8ed0u);
    }
    c->eip = 0x60d2c6u; recomp_jump(c, 0x60d2cbu); return;
}
__attribute__((noinline)) void fn_0060d2cb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x74u));  /* 0060d2cb MOV ECX,dword ptr [ESI + 0x74] */
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[1]));  /* 0060d2ce MOV dword ptr [ESI + 0x78],ECX */
    wr32((c->r[6] + 0x74u), (uint32_t)(0x3u));  /* 0060d2d1 MOV dword ptr [ESI + 0x74],0x3 */
    c->eip = 0x60d2d1u; recomp_jump(c, 0x60d2d8u); return;
}
__attribute__((noinline)) void fn_0060d2d8(X86 *RECOMP_CTX c) {
    {   /* 0060d2d8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x60d2d8u; recomp_jump(c, 0x60d2d9u); return;
}
__attribute__((noinline)) void fn_0060d2d9(X86 *RECOMP_CTX c) {
    {   /* 0060d2d9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x60d2d9u; recomp_jump(c, 0x60d2dau); return;
}
__attribute__((noinline)) void fn_0060d2da(X86 *RECOMP_CTX c) {
    {   /* 0060d2da POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060d2db RET */
}
__attribute__((noinline)) void fn_0060d2dc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060d2dc MOV ECX,ESI */
    {   /* 0060d2de CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d2e3u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60d2deu; recomp_jump(c, 0x60d2e3u); return;
}
__attribute__((noinline)) void fn_0060d2e3(X86 *RECOMP_CTX c) {
    {   /* 0060d2e3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d2e5u; recomp_jump(c, 0x60d324u); return; }  /* 0060d2e5 JE 0x60d324 */
    c->eip = 0x60d2e5u; recomp_jump(c, 0x60d2e7u); return;
}
__attribute__((noinline)) void fn_0060d2e7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060d2e7 MOV ECX,ESI */
    {   /* 0060d2e9 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d2eeu);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60d2e9u; recomp_jump(c, 0x60d2eeu); return;
}
__attribute__((noinline)) void fn_0060d2ee(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0060d2ee MOV ECX,EAX */
    {   /* 0060d2f0 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d2f5u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x60d2f0u; recomp_jump(c, 0x60d2f5u); return;
}
__attribute__((noinline)) void fn_0060d2f5(X86 *RECOMP_CTX c) {
    {   /* 0060d2f5 CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0060d2f8 SETE AL */
    {   /* 0060d2fb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d2fdu; recomp_jump(c, 0x60d324u); return; }  /* 0060d2fd JE 0x60d324 */
    c->eip = 0x60d2fdu; recomp_jump(c, 0x60d2ffu); return;
}
__attribute__((noinline)) void fn_0060d2ff(X86 *RECOMP_CTX c) {
    {   /* 0060d2ff TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d301u; recomp_jump(c, 0x60d2d8u); return; }  /* 0060d301 JNE 0x60d2d8 */
    c->eip = 0x60d301u; recomp_jump(c, 0x60d303u); return;
}
__attribute__((noinline)) void fn_0060d303(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d303 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060d306 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d308 CALL 0x5e8ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d30du);
        recomp_call(c, 0x5e8ed0u);
    }
    c->eip = 0x60d308u; recomp_jump(c, 0x60d30du); return;
}
__attribute__((noinline)) void fn_0060d30d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x74u));  /* 0060d30d MOV EDX,dword ptr [ESI + 0x74] */
    {   /* 0060d310 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060d311 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x78u), (uint32_t)(c->r[2]));  /* 0060d312 MOV dword ptr [ESI + 0x78],EDX */
    wr32((c->r[6] + 0x74u), (uint32_t)(0x3u));  /* 0060d315 MOV dword ptr [ESI + 0x74],0x3 */
    c->r[1] = c->r[6];  /* 0060d31c MOV ECX,ESI */
    {   /* 0060d31e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x60d31fu; recomp_jump(c, 0x60fe60u); return;  /* 0060d31f JMP 0x60fe60 */
}
__attribute__((noinline)) void fn_0060d324(X86 *RECOMP_CTX c) {
    {   /* 0060d324 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d326u; recomp_jump(c, 0x60d2d8u); return; }  /* 0060d326 JNE 0x60d2d8 */
    c->eip = 0x60d326u; recomp_jump(c, 0x60d328u); return;
}
__attribute__((noinline)) void fn_0060d328(X86 *RECOMP_CTX c) {
    {   /* 0060d328 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060d329 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = c->r[6];  /* 0060d32a MOV ECX,ESI */
    {   /* 0060d32c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x60d32du; recomp_jump(c, 0x60a360u); return;  /* 0060d32d JMP 0x60a360 */
}
__attribute__((noinline)) void fn_0060d340(X86 *RECOMP_CTX c) {
    {   /* 0060d340 SUB ESP,0x10 */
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
    {   /* 0060d343 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060d344 MOV ESI,ECX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[6] + 0x17du))) & 0xffu);  /* 0060d346 MOV AL,byte ptr [ESI + 0x17d] */
    {   /* 0060d34c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d34eu; recomp_jump(c, 0x60d451u); return; }  /* 0060d34e JE 0x60d451 */
    c->eip = 0x60d34eu; recomp_jump(c, 0x60d354u); return;
}
__attribute__((noinline)) void fn_0060d354(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x70u));  /* 0060d354 MOV EAX,dword ptr [ESI + 0x70] */
    {   /* 0060d357 CMP EAX,0x2 */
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
    {   /* 0060d35a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d35b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x60d35cu; recomp_jump(c, 0x60d363u); return; }  /* 0060d35c JE 0x60d363 */
    c->eip = 0x60d35cu; recomp_jump(c, 0x60d35eu); return;
}
__attribute__((noinline)) void fn_0060d35e(X86 *RECOMP_CTX c) {
    {   /* 0060d35e CMP EAX,0x4 */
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
    if (!c->eflags_zf) { c->eip = 0x60d361u; recomp_jump(c, 0x60d3d7u); return; }  /* 0060d361 JNE 0x60d3d7 */
    c->eip = 0x60d361u; recomp_jump(c, 0x60d363u); return;
}
__attribute__((noinline)) void fn_0060d363(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x180u));  /* 0060d363 MOV EAX,dword ptr [ESI + 0x180] */
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060d369 MOV EDI,dword ptr [ESI + 0x3c] */
    {   /* 0060d36c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x10u);  /* 0060d36d LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 0060d371 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0060d372 MOV ECX,ESI */
    {   /* 0060d374 CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d379u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60d374u; recomp_jump(c, 0x60d379u); return;
}
__attribute__((noinline)) void fn_0060d379(X86 *RECOMP_CTX c) {
    {   /* 0060d379 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d37a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d37b CALL 0x60a840 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d380u);
        recomp_call(c, 0x60a840u);
    }
    c->eip = 0x60d37bu; recomp_jump(c, 0x60d380u); return;
}
__attribute__((noinline)) void fn_0060d380(X86 *RECOMP_CTX c) {
    wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));  /* 0060d380 FST float ptr [ESP + 0x1c] */
    {   /* 0060d384 FMUL float ptr [0x9ecd28] */
        double v_ = (double)rdf32(0x9ecd28u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 0060d38a ADD ESP,0x10 */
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
    fset(c, 0, fabs(ST(c, 0)));  /* 0060d38d FABS */
    {   /* 0060d38f FCOMP float ptr [0x9eb6c0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb6c0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060d395 FNSTSW AX */
    {   /* 0060d397 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x60d39au; recomp_jump(c, 0x60d3a0u); return; }  /* 0060d39a JNE 0x60d3a0 */
    c->eip = 0x60d39au; recomp_jump(c, 0x60d39cu); return;
}
__attribute__((noinline)) void fn_0060d39c(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0060d39c MOV BL,0x1 */
    c->eip = 0x60d39eu; recomp_jump(c, 0x60d3a2u); return;  /* 0060d39e JMP 0x60d3a2 */
}
__attribute__((noinline)) void fn_0060d3a0(X86 *RECOMP_CTX c) {
    {   /* 0060d3a0 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x60d3a0u; recomp_jump(c, 0x60d3a2u); return;
}
__attribute__((noinline)) void fn_0060d3a2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d3a2 MOV ECX,dword ptr [ESI + 0x3c] */
    c->r[2] = rd32(c->r[1]);  /* 0060d3a5 MOV EDX,dword ptr [ECX] */
    {   /* 0060d3a7 CALL dword ptr [EDX + 0x1e0] */
        uint32_t t_ = rd32((c->r[2] + 0x1e0u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d3adu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d3a7u; recomp_jump(c, 0x60d3adu); return;
}
__attribute__((noinline)) void fn_0060d3ad(X86 *RECOMP_CTX c) {
    {   /* 0060d3ad FADD float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 0060d3b1 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0060d3b3 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    if (c->eflags_zf) { c->eip = 0x60d3b7u; recomp_jump(c, 0x60d448u); return; }  /* 0060d3b7 JE 0x60d448 */
    c->eip = 0x60d3b7u; recomp_jump(c, 0x60d3bdu); return;
}
__attribute__((noinline)) void fn_0060d3bd(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0060d3bd MOV EAX,dword ptr [ESP + 0xc] */
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d3c1 MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060d3c4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d3c6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d3c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d3c8 CALL 0x66ea90 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d3cdu);
        recomp_call(c, 0x66ea90u);
    }
    c->eip = 0x60d3c8u; recomp_jump(c, 0x60d3cdu); return;
}
__attribute__((noinline)) void fn_0060d3cd(X86 *RECOMP_CTX c) {
    {   /* 0060d3cd ADD ESP,0xc */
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
    {   /* 0060d3d0 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060d3d1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0060d3d2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060d3d3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060d3d6 RET */
}
__attribute__((noinline)) void fn_0060d3d7(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x3cu));  /* 0060d3d7 MOV EDI,dword ptr [ESI + 0x3c] */
    c->r[1] = c->r[6];  /* 0060d3da MOV ECX,ESI */
    {   /* 0060d3dc CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d3e1u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x60d3dcu; recomp_jump(c, 0x60d3e1u); return;
}
__attribute__((noinline)) void fn_0060d3e1(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0060d3e1 MOV EBX,EAX */
    c->r[0] = rd32(c->r[7]);  /* 0060d3e3 MOV EAX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0060d3e5 MOV ECX,EDI */
    {   /* 0060d3e7 CALL dword ptr [EAX + 0x174] */
        uint32_t t_ = rd32((c->r[0] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d3edu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d3e7u; recomp_jump(c, 0x60d3edu); return;
}
__attribute__((noinline)) void fn_0060d3ed(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 0060d3ed MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 0060d3ef MOV ECX,EBX */
    c->r[7] = c->r[0];  /* 0060d3f1 MOV EDI,EAX */
    {   /* 0060d3f3 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d3f9u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d3f3u; recomp_jump(c, 0x60d3f9u); return;
}
__attribute__((noinline)) void fn_0060d3f9(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 0060d3f9 FLD float ptr [EAX + 0x8] */
    {   /* 0060d3fc FSUB float ptr [EDI + 0x8] */
        double v_ = (double)rdf32((c->r[7] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 0060d3ff FLD float ptr [EAX + 0x4] */
    {   /* 0060d402 FSUB float ptr [EDI + 0x4] */
        double v_ = (double)rdf32((c->r[7] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 0060d405 FLD float ptr [EAX] */
    c->r[0] = (c->r[4] + 0x10u);  /* 0060d407 LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 0060d40b FSUB float ptr [EDI] */
        double v_ = (double)rdf32(c->r[7]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 0060d40d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0060d40e FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060d412 FSTP float ptr [ESP + 0x18] */
        wrf32((c->r[4] + 0x18u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060d416 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0060d41a CALL 0x66da20 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d41fu);
        recomp_call(c, 0x66da20u);
    }
    c->eip = 0x60d41au; recomp_jump(c, 0x60d41fu); return;
}
__attribute__((noinline)) void fn_0060d41f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x3cu));  /* 0060d41f MOV ECX,dword ptr [ESI + 0x3c] */
    {   /* 0060d422 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32(c->r[1]);  /* 0060d426 MOV EDX,dword ptr [ECX] */
    {   /* 0060d428 ADD ESP,0x4 */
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
    {   /* 0060d42b CALL dword ptr [EDX + 0x1e0] */
        uint32_t t_ = rd32((c->r[2] + 0x1e0u));
        c->r[4] -= 4; wr32(c->r[4], 0x60d431u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x60d42bu; recomp_jump(c, 0x60d431u); return;
}
__attribute__((noinline)) void fn_0060d431(X86 *RECOMP_CTX c) {
    {   /* 0060d431 FSUB float ptr [ESP + 0xc] */
        double v_ = (double)rdf32((c->r[4] + 0xcu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    fset(c, 0, fabs(ST(c, 0)));  /* 0060d435 FABS */
    {   /* 0060d437 FCOMP float ptr [0x9eb6c0] */
        fcom(c, ST(c, 0), (double)rdf32(0x9eb6c0u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0060d43d FNSTSW AX */
    {   /* 0060d43f TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d442u; recomp_jump(c, 0x60d3bdu); return; }  /* 0060d442 JE 0x60d3bd */
    c->eip = 0x60d442u; recomp_jump(c, 0x60d448u); return;
}
__attribute__((noinline)) void fn_0060d448(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0060d448 MOV ECX,ESI */
    {   /* 0060d44a CALL 0x6057c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x60d44fu);
        recomp_call(c, 0x6057c0u);
    }
    c->eip = 0x60d44au; recomp_jump(c, 0x60d44fu); return;
}
__attribute__((noinline)) void fn_0060d44f(X86 *RECOMP_CTX c) {
    {   /* 0060d44f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0060d450 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x60d450u; recomp_jump(c, 0x60d451u); return;
}
__attribute__((noinline)) void fn_0060d451(X86 *RECOMP_CTX c) {
    {   /* 0060d451 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0060d452 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0060d455 RET */
}
__attribute__((noinline)) void fn_0060d460(X86 *RECOMP_CTX c) {
    {   /* 0060d460 SUB ESP,0x8 */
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
    {   /* 0060d463 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0060d464 MOV ESI,ECX */
    c->r[0] = rd32((c->r[6] + 0x6cu));  /* 0060d466 MOV EAX,dword ptr [ESI + 0x6c] */
    {   /* 0060d469 CMP EAX,0x7 */
        uint32_t a_ = c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d46cu; recomp_jump(c, 0x60d659u); return; }  /* 0060d46c JE 0x60d659 */
    c->eip = 0x60d46cu; recomp_jump(c, 0x60d472u); return;
}
__attribute__((noinline)) void fn_0060d472(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x70u));  /* 0060d472 MOV ECX,dword ptr [ESI + 0x70] */
    {   /* 0060d475 CMP ECX,0x7 */
        uint32_t a_ = c->r[1], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x60d478u; recomp_jump(c, 0x60d659u); return; }  /* 0060d478 JE 0x60d659 */
    c->eip = 0x60d478u; recomp_jump(c, 0x60d47eu); return;
}
bool unit_0060b330(X86* c, uint32_t va) {
    switch (va) {
    case 0x60b330: fn_0060b330(c); return true;
    case 0x60b33f: fn_0060b33f(c); return true;
    case 0x60b346: fn_0060b346(c); return true;
    case 0x60b34a: fn_0060b34a(c); return true;
    case 0x60b355: fn_0060b355(c); return true;
    case 0x60b35d: fn_0060b35d(c); return true;
    case 0x60b364: fn_0060b364(c); return true;
    case 0x60b369: fn_0060b369(c); return true;
    case 0x60b371: fn_0060b371(c); return true;
    case 0x60b377: fn_0060b377(c); return true;
    case 0x60b391: fn_0060b391(c); return true;
    case 0x60b3a8: fn_0060b3a8(c); return true;
    case 0x60b3a9: fn_0060b3a9(c); return true;
    case 0x60b3b0: fn_0060b3b0(c); return true;
    case 0x60b3c2: fn_0060b3c2(c); return true;
    case 0x60b3c9: fn_0060b3c9(c); return true;
    case 0x60b3ce: fn_0060b3ce(c); return true;
    case 0x60b3d4: fn_0060b3d4(c); return true;
    case 0x60b3dc: fn_0060b3dc(c); return true;
    case 0x60b3e8: fn_0060b3e8(c); return true;
    case 0x60b3f3: fn_0060b3f3(c); return true;
    case 0x60b3fe: fn_0060b3fe(c); return true;
    case 0x60b40a: fn_0060b40a(c); return true;
    case 0x60b418: fn_0060b418(c); return true;
    case 0x60b41c: fn_0060b41c(c); return true;
    case 0x60b41e: fn_0060b41e(c); return true;
    case 0x60b42e: fn_0060b42e(c); return true;
    case 0x60b439: fn_0060b439(c); return true;
    case 0x60b441: fn_0060b441(c); return true;
    case 0x60b448: fn_0060b448(c); return true;
    case 0x60b44f: fn_0060b44f(c); return true;
    case 0x60b453: fn_0060b453(c); return true;
    case 0x60b45d: fn_0060b45d(c); return true;
    case 0x60b468: fn_0060b468(c); return true;
    case 0x60b46a: fn_0060b46a(c); return true;
    case 0x60b47b: fn_0060b47b(c); return true;
    case 0x60b485: fn_0060b485(c); return true;
    case 0x60b48a: fn_0060b48a(c); return true;
    case 0x60b48c: fn_0060b48c(c); return true;
    case 0x60b491: fn_0060b491(c); return true;
    case 0x60b497: fn_0060b497(c); return true;
    case 0x60b49b: fn_0060b49b(c); return true;
    case 0x60b49f: fn_0060b49f(c); return true;
    case 0x60b4a6: fn_0060b4a6(c); return true;
    case 0x60b4b1: fn_0060b4b1(c); return true;
    case 0x60b4ba: fn_0060b4ba(c); return true;
    case 0x60b4cd: fn_0060b4cd(c); return true;
    case 0x60b4d4: fn_0060b4d4(c); return true;
    case 0x60b4ec: fn_0060b4ec(c); return true;
    case 0x60b501: fn_0060b501(c); return true;
    case 0x60b50a: fn_0060b50a(c); return true;
    case 0x60b512: fn_0060b512(c); return true;
    case 0x60b521: fn_0060b521(c); return true;
    case 0x60b534: fn_0060b534(c); return true;
    case 0x60b537: fn_0060b537(c); return true;
    case 0x60b53e: fn_0060b53e(c); return true;
    case 0x60b546: fn_0060b546(c); return true;
    case 0x60b555: fn_0060b555(c); return true;
    case 0x60b55b: fn_0060b55b(c); return true;
    case 0x60b562: fn_0060b562(c); return true;
    case 0x60b56b: fn_0060b56b(c); return true;
    case 0x60b571: fn_0060b571(c); return true;
    case 0x60b579: fn_0060b579(c); return true;
    case 0x60b583: fn_0060b583(c); return true;
    case 0x60b588: fn_0060b588(c); return true;
    case 0x60b5a7: fn_0060b5a7(c); return true;
    case 0x60b5b3: fn_0060b5b3(c); return true;
    case 0x60b5c0: fn_0060b5c0(c); return true;
    case 0x60b5c7: fn_0060b5c7(c); return true;
    case 0x60b5d0: fn_0060b5d0(c); return true;
    case 0x60b5d7: fn_0060b5d7(c); return true;
    case 0x60b600: fn_0060b600(c); return true;
    case 0x60b625: fn_0060b625(c); return true;
    case 0x60b638: fn_0060b638(c); return true;
    case 0x60b63c: fn_0060b63c(c); return true;
    case 0x60b644: fn_0060b644(c); return true;
    case 0x60b649: fn_0060b649(c); return true;
    case 0x60b64d: fn_0060b64d(c); return true;
    case 0x60b65b: fn_0060b65b(c); return true;
    case 0x60b667: fn_0060b667(c); return true;
    case 0x60b6a8: fn_0060b6a8(c); return true;
    case 0x60b6b5: fn_0060b6b5(c); return true;
    case 0x60b6c2: fn_0060b6c2(c); return true;
    case 0x60b6c9: fn_0060b6c9(c); return true;
    case 0x60b6ce: fn_0060b6ce(c); return true;
    case 0x60b6d2: fn_0060b6d2(c); return true;
    case 0x60b6de: fn_0060b6de(c); return true;
    case 0x60b6ee: fn_0060b6ee(c); return true;
    case 0x60b6f2: fn_0060b6f2(c); return true;
    case 0x60b6ff: fn_0060b6ff(c); return true;
    case 0x60b701: fn_0060b701(c); return true;
    case 0x60b708: fn_0060b708(c); return true;
    case 0x60b70c: fn_0060b70c(c); return true;
    case 0x60b713: fn_0060b713(c); return true;
    case 0x60b71a: fn_0060b71a(c); return true;
    case 0x60b720: fn_0060b720(c); return true;
    case 0x60b723: fn_0060b723(c); return true;
    case 0x60b72a: fn_0060b72a(c); return true;
    case 0x60b731: fn_0060b731(c); return true;
    case 0x60b73b: fn_0060b73b(c); return true;
    case 0x60b751: fn_0060b751(c); return true;
    case 0x60b757: fn_0060b757(c); return true;
    case 0x60b763: fn_0060b763(c); return true;
    case 0x60b766: fn_0060b766(c); return true;
    case 0x60b76f: fn_0060b76f(c); return true;
    case 0x60b776: fn_0060b776(c); return true;
    case 0x60b782: fn_0060b782(c); return true;
    case 0x60b786: fn_0060b786(c); return true;
    case 0x60b790: fn_0060b790(c); return true;
    case 0x60b799: fn_0060b799(c); return true;
    case 0x60b79e: fn_0060b79e(c); return true;
    case 0x60b7a6: fn_0060b7a6(c); return true;
    case 0x60b7ae: fn_0060b7ae(c); return true;
    case 0x60b7b8: fn_0060b7b8(c); return true;
    case 0x60b7db: fn_0060b7db(c); return true;
    case 0x60b7ee: fn_0060b7ee(c); return true;
    case 0x60b801: fn_0060b801(c); return true;
    case 0x60b80f: fn_0060b80f(c); return true;
    case 0x60b815: fn_0060b815(c); return true;
    case 0x60b81c: fn_0060b81c(c); return true;
    case 0x60b820: fn_0060b820(c); return true;
    case 0x60b827: fn_0060b827(c); return true;
    case 0x60b82d: fn_0060b82d(c); return true;
    case 0x60b83c: fn_0060b83c(c); return true;
    case 0x60b851: fn_0060b851(c); return true;
    case 0x60b85a: fn_0060b85a(c); return true;
    case 0x60b861: fn_0060b861(c); return true;
    case 0x60b867: fn_0060b867(c); return true;
    case 0x60b86a: fn_0060b86a(c); return true;
    case 0x60b86b: fn_0060b86b(c); return true;
    case 0x60b86d: fn_0060b86d(c); return true;
    case 0x60b880: fn_0060b880(c); return true;
    case 0x60b893: fn_0060b893(c); return true;
    case 0x60b89a: fn_0060b89a(c); return true;
    case 0x60b8a4: fn_0060b8a4(c); return true;
    case 0x60b8a8: fn_0060b8a8(c); return true;
    case 0x60b8c5: fn_0060b8c5(c); return true;
    case 0x60b8d0: fn_0060b8d0(c); return true;
    case 0x60b8f8: fn_0060b8f8(c); return true;
    case 0x60b90b: fn_0060b90b(c); return true;
    case 0x60b913: fn_0060b913(c); return true;
    case 0x60b91a: fn_0060b91a(c); return true;
    case 0x60b926: fn_0060b926(c); return true;
    case 0x60b93a: fn_0060b93a(c); return true;
    case 0x60b94c: fn_0060b94c(c); return true;
    case 0x60b952: fn_0060b952(c); return true;
    case 0x60b95c: fn_0060b95c(c); return true;
    case 0x60b963: fn_0060b963(c); return true;
    case 0x60b976: fn_0060b976(c); return true;
    case 0x60b97f: fn_0060b97f(c); return true;
    case 0x60b981: fn_0060b981(c); return true;
    case 0x60b983: fn_0060b983(c); return true;
    case 0x60b991: fn_0060b991(c); return true;
    case 0x60b99e: fn_0060b99e(c); return true;
    case 0x60b9c0: fn_0060b9c0(c); return true;
    case 0x60ba20: fn_0060ba20(c); return true;
    case 0x60ba3e: fn_0060ba3e(c); return true;
    case 0x60ba63: fn_0060ba63(c); return true;
    case 0x60ba8a: fn_0060ba8a(c); return true;
    case 0x60ba93: fn_0060ba93(c); return true;
    case 0x60ba9b: fn_0060ba9b(c); return true;
    case 0x60baa1: fn_0060baa1(c); return true;
    case 0x60baba: fn_0060baba(c); return true;
    case 0x60badf: fn_0060badf(c); return true;
    case 0x60baea: fn_0060baea(c); return true;
    case 0x60baec: fn_0060baec(c); return true;
    case 0x60bb0b: fn_0060bb0b(c); return true;
    case 0x60bb11: fn_0060bb11(c); return true;
    case 0x60bb1e: fn_0060bb1e(c); return true;
    case 0x60bb40: fn_0060bb40(c); return true;
    case 0x60bb4a: fn_0060bb4a(c); return true;
    case 0x60bb56: fn_0060bb56(c); return true;
    case 0x60bb78: fn_0060bb78(c); return true;
    case 0x60bba8: fn_0060bba8(c); return true;
    case 0x60bbcd: fn_0060bbcd(c); return true;
    case 0x60bbdd: fn_0060bbdd(c); return true;
    case 0x60bbea: fn_0060bbea(c); return true;
    case 0x60bbf7: fn_0060bbf7(c); return true;
    case 0x60bc04: fn_0060bc04(c); return true;
    case 0x60bc11: fn_0060bc11(c); return true;
    case 0x60bc26: fn_0060bc26(c); return true;
    case 0x60bc4b: fn_0060bc4b(c); return true;
    case 0x60bc65: fn_0060bc65(c); return true;
    case 0x60bc6d: fn_0060bc6d(c); return true;
    case 0x60bc82: fn_0060bc82(c); return true;
    case 0x60bc8f: fn_0060bc8f(c); return true;
    case 0x60bc93: fn_0060bc93(c); return true;
    case 0x60bc9e: fn_0060bc9e(c); return true;
    case 0x60bca5: fn_0060bca5(c); return true;
    case 0x60bcaa: fn_0060bcaa(c); return true;
    case 0x60bcba: fn_0060bcba(c); return true;
    case 0x60bcbf: fn_0060bcbf(c); return true;
    case 0x60bcd4: fn_0060bcd4(c); return true;
    case 0x60bcdb: fn_0060bcdb(c); return true;
    case 0x60bcef: fn_0060bcef(c); return true;
    case 0x60bcf6: fn_0060bcf6(c); return true;
    case 0x60bcfb: fn_0060bcfb(c); return true;
    case 0x60bd12: fn_0060bd12(c); return true;
    case 0x60bd27: fn_0060bd27(c); return true;
    case 0x60bd2a: fn_0060bd2a(c); return true;
    case 0x60bd4c: fn_0060bd4c(c); return true;
    case 0x60bd55: fn_0060bd55(c); return true;
    case 0x60bd60: fn_0060bd60(c); return true;
    case 0x60bd67: fn_0060bd67(c); return true;
    case 0x60bd75: fn_0060bd75(c); return true;
    case 0x60bd7a: fn_0060bd7a(c); return true;
    case 0x60bd7e: fn_0060bd7e(c); return true;
    case 0x60bda0: fn_0060bda0(c); return true;
    case 0x60bdab: fn_0060bdab(c); return true;
    case 0x60bdb0: fn_0060bdb0(c); return true;
    case 0x60bdb7: fn_0060bdb7(c); return true;
    case 0x60bdc0: fn_0060bdc0(c); return true;
    case 0x60bdda: fn_0060bdda(c); return true;
    case 0x60bdee: fn_0060bdee(c); return true;
    case 0x60bdf8: fn_0060bdf8(c); return true;
    case 0x60bdfc: fn_0060bdfc(c); return true;
    case 0x60be0a: fn_0060be0a(c); return true;
    case 0x60be0e: fn_0060be0e(c); return true;
    case 0x60be2d: fn_0060be2d(c); return true;
    case 0x60be33: fn_0060be33(c); return true;
    case 0x60be3c: fn_0060be3c(c); return true;
    case 0x60be44: fn_0060be44(c); return true;
    case 0x60be48: fn_0060be48(c); return true;
    case 0x60be4f: fn_0060be4f(c); return true;
    case 0x60be50: fn_0060be50(c); return true;
    case 0x60be56: fn_0060be56(c); return true;
    case 0x60be5d: fn_0060be5d(c); return true;
    case 0x60be67: fn_0060be67(c); return true;
    case 0x60be6b: fn_0060be6b(c); return true;
    case 0x60be79: fn_0060be79(c); return true;
    case 0x60be7d: fn_0060be7d(c); return true;
    case 0x60be9c: fn_0060be9c(c); return true;
    case 0x60bea2: fn_0060bea2(c); return true;
    case 0x60beab: fn_0060beab(c); return true;
    case 0x60beb2: fn_0060beb2(c); return true;
    case 0x60bebe: fn_0060bebe(c); return true;
    case 0x60beca: fn_0060beca(c); return true;
    case 0x60bed1: fn_0060bed1(c); return true;
    case 0x60bedf: fn_0060bedf(c); return true;
    case 0x60bee6: fn_0060bee6(c); return true;
    case 0x60beeb: fn_0060beeb(c); return true;
    case 0x60bf0d: fn_0060bf0d(c); return true;
    case 0x60bf18: fn_0060bf18(c); return true;
    case 0x60bf20: fn_0060bf20(c); return true;
    case 0x60bf27: fn_0060bf27(c); return true;
    case 0x60bf30: fn_0060bf30(c); return true;
    case 0x60bf4a: fn_0060bf4a(c); return true;
    case 0x60bf5e: fn_0060bf5e(c); return true;
    case 0x60bf68: fn_0060bf68(c); return true;
    case 0x60bf6c: fn_0060bf6c(c); return true;
    case 0x60bf7a: fn_0060bf7a(c); return true;
    case 0x60bf7e: fn_0060bf7e(c); return true;
    case 0x60bf9d: fn_0060bf9d(c); return true;
    case 0x60bfa3: fn_0060bfa3(c); return true;
    case 0x60bfac: fn_0060bfac(c); return true;
    case 0x60bfb4: fn_0060bfb4(c); return true;
    case 0x60bfb8: fn_0060bfb8(c); return true;
    case 0x60bfbf: fn_0060bfbf(c); return true;
    case 0x60bfc0: fn_0060bfc0(c); return true;
    case 0x60bfc6: fn_0060bfc6(c); return true;
    case 0x60bfcd: fn_0060bfcd(c); return true;
    case 0x60bfd7: fn_0060bfd7(c); return true;
    case 0x60bfdb: fn_0060bfdb(c); return true;
    case 0x60bfe9: fn_0060bfe9(c); return true;
    case 0x60bfed: fn_0060bfed(c); return true;
    case 0x60c00c: fn_0060c00c(c); return true;
    case 0x60c012: fn_0060c012(c); return true;
    case 0x60c01b: fn_0060c01b(c); return true;
    case 0x60c022: fn_0060c022(c); return true;
    case 0x60c02e: fn_0060c02e(c); return true;
    case 0x60c03a: fn_0060c03a(c); return true;
    case 0x60c041: fn_0060c041(c); return true;
    case 0x60c04f: fn_0060c04f(c); return true;
    case 0x60c056: fn_0060c056(c); return true;
    case 0x60c05b: fn_0060c05b(c); return true;
    case 0x60c07d: fn_0060c07d(c); return true;
    case 0x60c088: fn_0060c088(c); return true;
    case 0x60c090: fn_0060c090(c); return true;
    case 0x60c097: fn_0060c097(c); return true;
    case 0x60c0a0: fn_0060c0a0(c); return true;
    case 0x60c0ba: fn_0060c0ba(c); return true;
    case 0x60c0ce: fn_0060c0ce(c); return true;
    case 0x60c0d8: fn_0060c0d8(c); return true;
    case 0x60c0dc: fn_0060c0dc(c); return true;
    case 0x60c0ea: fn_0060c0ea(c); return true;
    case 0x60c0ee: fn_0060c0ee(c); return true;
    case 0x60c10d: fn_0060c10d(c); return true;
    case 0x60c113: fn_0060c113(c); return true;
    case 0x60c11c: fn_0060c11c(c); return true;
    case 0x60c124: fn_0060c124(c); return true;
    case 0x60c128: fn_0060c128(c); return true;
    case 0x60c12f: fn_0060c12f(c); return true;
    case 0x60c130: fn_0060c130(c); return true;
    case 0x60c136: fn_0060c136(c); return true;
    case 0x60c13d: fn_0060c13d(c); return true;
    case 0x60c147: fn_0060c147(c); return true;
    case 0x60c14b: fn_0060c14b(c); return true;
    case 0x60c159: fn_0060c159(c); return true;
    case 0x60c15d: fn_0060c15d(c); return true;
    case 0x60c17c: fn_0060c17c(c); return true;
    case 0x60c182: fn_0060c182(c); return true;
    case 0x60c18b: fn_0060c18b(c); return true;
    case 0x60c192: fn_0060c192(c); return true;
    case 0x60c19e: fn_0060c19e(c); return true;
    case 0x60c1aa: fn_0060c1aa(c); return true;
    case 0x60c1b1: fn_0060c1b1(c); return true;
    case 0x60c1bd: fn_0060c1bd(c); return true;
    case 0x60c1c4: fn_0060c1c4(c); return true;
    case 0x60c1c9: fn_0060c1c9(c); return true;
    case 0x60c1eb: fn_0060c1eb(c); return true;
    case 0x60c1f4: fn_0060c1f4(c); return true;
    case 0x60c1ff: fn_0060c1ff(c); return true;
    case 0x60c208: fn_0060c208(c); return true;
    case 0x60c222: fn_0060c222(c); return true;
    case 0x60c236: fn_0060c236(c); return true;
    case 0x60c240: fn_0060c240(c); return true;
    case 0x60c244: fn_0060c244(c); return true;
    case 0x60c252: fn_0060c252(c); return true;
    case 0x60c256: fn_0060c256(c); return true;
    case 0x60c275: fn_0060c275(c); return true;
    case 0x60c27b: fn_0060c27b(c); return true;
    case 0x60c284: fn_0060c284(c); return true;
    case 0x60c28c: fn_0060c28c(c); return true;
    case 0x60c290: fn_0060c290(c); return true;
    case 0x60c297: fn_0060c297(c); return true;
    case 0x60c29d: fn_0060c29d(c); return true;
    case 0x60c2a4: fn_0060c2a4(c); return true;
    case 0x60c2ae: fn_0060c2ae(c); return true;
    case 0x60c2b2: fn_0060c2b2(c); return true;
    case 0x60c2c0: fn_0060c2c0(c); return true;
    case 0x60c2c4: fn_0060c2c4(c); return true;
    case 0x60c2e3: fn_0060c2e3(c); return true;
    case 0x60c2e9: fn_0060c2e9(c); return true;
    case 0x60c2f2: fn_0060c2f2(c); return true;
    case 0x60c2f9: fn_0060c2f9(c); return true;
    case 0x60c305: fn_0060c305(c); return true;
    case 0x60c30a: fn_0060c30a(c); return true;
    case 0x60c316: fn_0060c316(c); return true;
    case 0x60c31a: fn_0060c31a(c); return true;
    case 0x60c33c: fn_0060c33c(c); return true;
    case 0x60c346: fn_0060c346(c); return true;
    case 0x60c350: fn_0060c350(c); return true;
    case 0x60c354: fn_0060c354(c); return true;
    case 0x60c376: fn_0060c376(c); return true;
    case 0x60c380: fn_0060c380(c); return true;
    case 0x60c38a: fn_0060c38a(c); return true;
    case 0x60c3a0: fn_0060c3a0(c); return true;
    case 0x60c3a7: fn_0060c3a7(c); return true;
    case 0x60c3b1: fn_0060c3b1(c); return true;
    case 0x60c3c4: fn_0060c3c4(c); return true;
    case 0x60c3e5: fn_0060c3e5(c); return true;
    case 0x60c3f4: fn_0060c3f4(c); return true;
    case 0x60c413: fn_0060c413(c); return true;
    case 0x60c41a: fn_0060c41a(c); return true;
    case 0x60c420: fn_0060c420(c); return true;
    case 0x60c442: fn_0060c442(c); return true;
    case 0x60c448: fn_0060c448(c); return true;
    case 0x60c44b: fn_0060c44b(c); return true;
    case 0x60c453: fn_0060c453(c); return true;
    case 0x60c45c: fn_0060c45c(c); return true;
    case 0x60c47e: fn_0060c47e(c); return true;
    case 0x60c492: fn_0060c492(c); return true;
    case 0x60c499: fn_0060c499(c); return true;
    case 0x60c49e: fn_0060c49e(c); return true;
    case 0x60c4a4: fn_0060c4a4(c); return true;
    case 0x60c4aa: fn_0060c4aa(c); return true;
    case 0x60c4b3: fn_0060c4b3(c); return true;
    case 0x60c4c3: fn_0060c4c3(c); return true;
    case 0x60c4e8: fn_0060c4e8(c); return true;
    case 0x60c4f5: fn_0060c4f5(c); return true;
    case 0x60c4fc: fn_0060c4fc(c); return true;
    case 0x60c50c: fn_0060c50c(c); return true;
    case 0x60c552: fn_0060c552(c); return true;
    case 0x60c563: fn_0060c563(c); return true;
    case 0x60c574: fn_0060c574(c); return true;
    case 0x60c57c: fn_0060c57c(c); return true;
    case 0x60c586: fn_0060c586(c); return true;
    case 0x60c58a: fn_0060c58a(c); return true;
    case 0x60c594: fn_0060c594(c); return true;
    case 0x60c5a6: fn_0060c5a6(c); return true;
    case 0x60c5ae: fn_0060c5ae(c); return true;
    case 0x60c5b8: fn_0060c5b8(c); return true;
    case 0x60c5cd: fn_0060c5cd(c); return true;
    case 0x60c5dd: fn_0060c5dd(c); return true;
    case 0x60c5f7: fn_0060c5f7(c); return true;
    case 0x60c608: fn_0060c608(c); return true;
    case 0x60c610: fn_0060c610(c); return true;
    case 0x60c61f: fn_0060c61f(c); return true;
    case 0x60c62e: fn_0060c62e(c); return true;
    case 0x60c66f: fn_0060c66f(c); return true;
    case 0x60c694: fn_0060c694(c); return true;
    case 0x60c6a3: fn_0060c6a3(c); return true;
    case 0x60c6d7: fn_0060c6d7(c); return true;
    case 0x60c6e0: fn_0060c6e0(c); return true;
    case 0x60c6f0: fn_0060c6f0(c); return true;
    case 0x60c6f4: fn_0060c6f4(c); return true;
    case 0x60c6fe: fn_0060c6fe(c); return true;
    case 0x60c705: fn_0060c705(c); return true;
    case 0x60c70c: fn_0060c70c(c); return true;
    case 0x60c711: fn_0060c711(c); return true;
    case 0x60c717: fn_0060c717(c); return true;
    case 0x60c722: fn_0060c722(c); return true;
    case 0x60c727: fn_0060c727(c); return true;
    case 0x60c72e: fn_0060c72e(c); return true;
    case 0x60c733: fn_0060c733(c); return true;
    case 0x60c746: fn_0060c746(c); return true;
    case 0x60c74a: fn_0060c74a(c); return true;
    case 0x60c754: fn_0060c754(c); return true;
    case 0x60c75b: fn_0060c75b(c); return true;
    case 0x60c760: fn_0060c760(c); return true;
    case 0x60c76a: fn_0060c76a(c); return true;
    case 0x60c771: fn_0060c771(c); return true;
    case 0x60c779: fn_0060c779(c); return true;
    case 0x60c781: fn_0060c781(c); return true;
    case 0x60c788: fn_0060c788(c); return true;
    case 0x60c7a6: fn_0060c7a6(c); return true;
    case 0x60c7ae: fn_0060c7ae(c); return true;
    case 0x60c7b6: fn_0060c7b6(c); return true;
    case 0x60c7c1: fn_0060c7c1(c); return true;
    case 0x60c7c8: fn_0060c7c8(c); return true;
    case 0x60c7d2: fn_0060c7d2(c); return true;
    case 0x60c7d9: fn_0060c7d9(c); return true;
    case 0x60c7e4: fn_0060c7e4(c); return true;
    case 0x60c7e9: fn_0060c7e9(c); return true;
    case 0x60c7f0: fn_0060c7f0(c); return true;
    case 0x60c7f5: fn_0060c7f5(c); return true;
    case 0x60c808: fn_0060c808(c); return true;
    case 0x60c80c: fn_0060c80c(c); return true;
    case 0x60c813: fn_0060c813(c); return true;
    case 0x60c818: fn_0060c818(c); return true;
    case 0x60c81f: fn_0060c81f(c); return true;
    case 0x60c824: fn_0060c824(c); return true;
    case 0x60c828: fn_0060c828(c); return true;
    case 0x60c832: fn_0060c832(c); return true;
    case 0x60c839: fn_0060c839(c); return true;
    case 0x60c83e: fn_0060c83e(c); return true;
    case 0x60c848: fn_0060c848(c); return true;
    case 0x60c853: fn_0060c853(c); return true;
    case 0x60c864: fn_0060c864(c); return true;
    case 0x60c86a: fn_0060c86a(c); return true;
    case 0x60c870: fn_0060c870(c); return true;
    case 0x60c877: fn_0060c877(c); return true;
    case 0x60c87c: fn_0060c87c(c); return true;
    case 0x60c882: fn_0060c882(c); return true;
    case 0x60c88d: fn_0060c88d(c); return true;
    case 0x60c894: fn_0060c894(c); return true;
    case 0x60c8a5: fn_0060c8a5(c); return true;
    case 0x60c8a9: fn_0060c8a9(c); return true;
    case 0x60c8ab: fn_0060c8ab(c); return true;
    case 0x60c8b3: fn_0060c8b3(c); return true;
    case 0x60c8ba: fn_0060c8ba(c); return true;
    case 0x60c8c4: fn_0060c8c4(c); return true;
    case 0x60c8cc: fn_0060c8cc(c); return true;
    case 0x60c8d0: fn_0060c8d0(c); return true;
    case 0x60c8db: fn_0060c8db(c); return true;
    case 0x60c8e1: fn_0060c8e1(c); return true;
    case 0x60c8f0: fn_0060c8f0(c); return true;
    case 0x60c8fe: fn_0060c8fe(c); return true;
    case 0x60c912: fn_0060c912(c); return true;
    case 0x60c919: fn_0060c919(c); return true;
    case 0x60c925: fn_0060c925(c); return true;
    case 0x60c92c: fn_0060c92c(c); return true;
    case 0x60c932: fn_0060c932(c); return true;
    case 0x60c935: fn_0060c935(c); return true;
    case 0x60c93a: fn_0060c93a(c); return true;
    case 0x60c944: fn_0060c944(c); return true;
    case 0x60c94d: fn_0060c94d(c); return true;
    case 0x60c957: fn_0060c957(c); return true;
    case 0x60c960: fn_0060c960(c); return true;
    case 0x60c96a: fn_0060c96a(c); return true;
    case 0x60c973: fn_0060c973(c); return true;
    case 0x60c97d: fn_0060c97d(c); return true;
    case 0x60c986: fn_0060c986(c); return true;
    case 0x60c994: fn_0060c994(c); return true;
    case 0x60c99d: fn_0060c99d(c); return true;
    case 0x60c9ad: fn_0060c9ad(c); return true;
    case 0x60c9b6: fn_0060c9b6(c); return true;
    case 0x60c9bd: fn_0060c9bd(c); return true;
    case 0x60c9c8: fn_0060c9c8(c); return true;
    case 0x60c9d2: fn_0060c9d2(c); return true;
    case 0x60c9d9: fn_0060c9d9(c); return true;
    case 0x60c9e6: fn_0060c9e6(c); return true;
    case 0x60c9ed: fn_0060c9ed(c); return true;
    case 0x60c9f2: fn_0060c9f2(c); return true;
    case 0x60ca06: fn_0060ca06(c); return true;
    case 0x60ca11: fn_0060ca11(c); return true;
    case 0x60ca1c: fn_0060ca1c(c); return true;
    case 0x60ca28: fn_0060ca28(c); return true;
    case 0x60ca2d: fn_0060ca2d(c); return true;
    case 0x60ca2f: fn_0060ca2f(c); return true;
    case 0x60ca35: fn_0060ca35(c); return true;
    case 0x60ca3e: fn_0060ca3e(c); return true;
    case 0x60ca45: fn_0060ca45(c); return true;
    case 0x60ca4e: fn_0060ca4e(c); return true;
    case 0x60ca80: fn_0060ca80(c); return true;
    case 0x60caa7: fn_0060caa7(c); return true;
    case 0x60cb92: fn_0060cb92(c); return true;
    case 0x60cb99: fn_0060cb99(c); return true;
    case 0x60cba0: fn_0060cba0(c); return true;
    case 0x60cba2: fn_0060cba2(c); return true;
    case 0x60cbae: fn_0060cbae(c); return true;
    case 0x60cbbe: fn_0060cbbe(c); return true;
    case 0x60cbce: fn_0060cbce(c); return true;
    case 0x60cbd5: fn_0060cbd5(c); return true;
    case 0x60cbd9: fn_0060cbd9(c); return true;
    case 0x60cbdb: fn_0060cbdb(c); return true;
    case 0x60cbe7: fn_0060cbe7(c); return true;
    case 0x60cbf3: fn_0060cbf3(c); return true;
    case 0x60cbfb: fn_0060cbfb(c); return true;
    case 0x60cbff: fn_0060cbff(c); return true;
    case 0x60cc06: fn_0060cc06(c); return true;
    case 0x60cc0c: fn_0060cc0c(c); return true;
    case 0x60cc0f: fn_0060cc0f(c); return true;
    case 0x60cc16: fn_0060cc16(c); return true;
    case 0x60cc26: fn_0060cc26(c); return true;
    case 0x60cc2d: fn_0060cc2d(c); return true;
    case 0x60cc31: fn_0060cc31(c); return true;
    case 0x60cc33: fn_0060cc33(c); return true;
    case 0x60cc3f: fn_0060cc3f(c); return true;
    case 0x60cc48: fn_0060cc48(c); return true;
    case 0x60cc55: fn_0060cc55(c); return true;
    case 0x60cc59: fn_0060cc59(c); return true;
    case 0x60cc60: fn_0060cc60(c); return true;
    case 0x60cc66: fn_0060cc66(c); return true;
    case 0x60cc69: fn_0060cc69(c); return true;
    case 0x60ccaa: fn_0060ccaa(c); return true;
    case 0x60ccb6: fn_0060ccb6(c); return true;
    case 0x60ccd3: fn_0060ccd3(c); return true;
    case 0x60ccd9: fn_0060ccd9(c); return true;
    case 0x60ccde: fn_0060ccde(c); return true;
    case 0x60cce7: fn_0060cce7(c); return true;
    case 0x60ccf0: fn_0060ccf0(c); return true;
    case 0x60cd69: fn_0060cd69(c); return true;
    case 0x60ce75: fn_0060ce75(c); return true;
    case 0x60ce84: fn_0060ce84(c); return true;
    case 0x60ce93: fn_0060ce93(c); return true;
    case 0x60cef3: fn_0060cef3(c); return true;
    case 0x60cf01: fn_0060cf01(c); return true;
    case 0x60cf0a: fn_0060cf0a(c); return true;
    case 0x60cf10: fn_0060cf10(c); return true;
    case 0x60cf1b: fn_0060cf1b(c); return true;
    case 0x60cf24: fn_0060cf24(c); return true;
    case 0x60d020: fn_0060d020(c); return true;
    case 0x60d028: fn_0060d028(c); return true;
    case 0x60d02f: fn_0060d02f(c); return true;
    case 0x60d035: fn_0060d035(c); return true;
    case 0x60d038: fn_0060d038(c); return true;
    case 0x60d040: fn_0060d040(c); return true;
    case 0x60d056: fn_0060d056(c); return true;
    case 0x60d05a: fn_0060d05a(c); return true;
    case 0x60d062: fn_0060d062(c); return true;
    case 0x60d06c: fn_0060d06c(c); return true;
    case 0x60d070: fn_0060d070(c); return true;
    case 0x60d078: fn_0060d078(c); return true;
    case 0x60d07c: fn_0060d07c(c); return true;
    case 0x60d085: fn_0060d085(c); return true;
    case 0x60d08f: fn_0060d08f(c); return true;
    case 0x60d0a2: fn_0060d0a2(c); return true;
    case 0x60d0ae: fn_0060d0ae(c); return true;
    case 0x60d0bf: fn_0060d0bf(c); return true;
    case 0x60d0ca: fn_0060d0ca(c); return true;
    case 0x60d0d0: fn_0060d0d0(c); return true;
    case 0x60d0d9: fn_0060d0d9(c); return true;
    case 0x60d0df: fn_0060d0df(c); return true;
    case 0x60d0f4: fn_0060d0f4(c); return true;
    case 0x60d104: fn_0060d104(c); return true;
    case 0x60d112: fn_0060d112(c); return true;
    case 0x60d125: fn_0060d125(c); return true;
    case 0x60d131: fn_0060d131(c); return true;
    case 0x60d13a: fn_0060d13a(c); return true;
    case 0x60d142: fn_0060d142(c); return true;
    case 0x60d159: fn_0060d159(c); return true;
    case 0x60d160: fn_0060d160(c); return true;
    case 0x60d176: fn_0060d176(c); return true;
    case 0x60d184: fn_0060d184(c); return true;
    case 0x60d191: fn_0060d191(c); return true;
    case 0x60d198: fn_0060d198(c); return true;
    case 0x60d19d: fn_0060d19d(c); return true;
    case 0x60d1a6: fn_0060d1a6(c); return true;
    case 0x60d1ae: fn_0060d1ae(c); return true;
    case 0x60d1c2: fn_0060d1c2(c); return true;
    case 0x60d1c9: fn_0060d1c9(c); return true;
    case 0x60d1e4: fn_0060d1e4(c); return true;
    case 0x60d1f0: fn_0060d1f0(c); return true;
    case 0x60d1f9: fn_0060d1f9(c); return true;
    case 0x60d1fb: fn_0060d1fb(c); return true;
    case 0x60d210: fn_0060d210(c); return true;
    case 0x60d21d: fn_0060d21d(c); return true;
    case 0x60d225: fn_0060d225(c); return true;
    case 0x60d229: fn_0060d229(c); return true;
    case 0x60d236: fn_0060d236(c); return true;
    case 0x60d247: fn_0060d247(c); return true;
    case 0x60d24b: fn_0060d24b(c); return true;
    case 0x60d25b: fn_0060d25b(c); return true;
    case 0x60d261: fn_0060d261(c); return true;
    case 0x60d26f: fn_0060d26f(c); return true;
    case 0x60d273: fn_0060d273(c); return true;
    case 0x60d280: fn_0060d280(c); return true;
    case 0x60d287: fn_0060d287(c); return true;
    case 0x60d28b: fn_0060d28b(c); return true;
    case 0x60d298: fn_0060d298(c); return true;
    case 0x60d29f: fn_0060d29f(c); return true;
    case 0x60d2a5: fn_0060d2a5(c); return true;
    case 0x60d2a7: fn_0060d2a7(c); return true;
    case 0x60d2b0: fn_0060d2b0(c); return true;
    case 0x60d2bd: fn_0060d2bd(c); return true;
    case 0x60d2c1: fn_0060d2c1(c); return true;
    case 0x60d2cb: fn_0060d2cb(c); return true;
    case 0x60d2d8: fn_0060d2d8(c); return true;
    case 0x60d2d9: fn_0060d2d9(c); return true;
    case 0x60d2da: fn_0060d2da(c); return true;
    case 0x60d2dc: fn_0060d2dc(c); return true;
    case 0x60d2e3: fn_0060d2e3(c); return true;
    case 0x60d2e7: fn_0060d2e7(c); return true;
    case 0x60d2ee: fn_0060d2ee(c); return true;
    case 0x60d2f5: fn_0060d2f5(c); return true;
    case 0x60d2ff: fn_0060d2ff(c); return true;
    case 0x60d303: fn_0060d303(c); return true;
    case 0x60d30d: fn_0060d30d(c); return true;
    case 0x60d324: fn_0060d324(c); return true;
    case 0x60d328: fn_0060d328(c); return true;
    case 0x60d340: fn_0060d340(c); return true;
    case 0x60d354: fn_0060d354(c); return true;
    case 0x60d35e: fn_0060d35e(c); return true;
    case 0x60d363: fn_0060d363(c); return true;
    case 0x60d379: fn_0060d379(c); return true;
    case 0x60d380: fn_0060d380(c); return true;
    case 0x60d39c: fn_0060d39c(c); return true;
    case 0x60d3a0: fn_0060d3a0(c); return true;
    case 0x60d3a2: fn_0060d3a2(c); return true;
    case 0x60d3ad: fn_0060d3ad(c); return true;
    case 0x60d3bd: fn_0060d3bd(c); return true;
    case 0x60d3cd: fn_0060d3cd(c); return true;
    case 0x60d3d7: fn_0060d3d7(c); return true;
    case 0x60d3e1: fn_0060d3e1(c); return true;
    case 0x60d3ed: fn_0060d3ed(c); return true;
    case 0x60d3f9: fn_0060d3f9(c); return true;
    case 0x60d41f: fn_0060d41f(c); return true;
    case 0x60d431: fn_0060d431(c); return true;
    case 0x60d448: fn_0060d448(c); return true;
    case 0x60d44f: fn_0060d44f(c); return true;
    case 0x60d451: fn_0060d451(c); return true;
    case 0x60d460: fn_0060d460(c); return true;
    case 0x60d472: fn_0060d472(c); return true;
    default: return false;
    }
}
