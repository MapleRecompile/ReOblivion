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
__attribute__((noinline)) void fn_007a0000(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb4bbb4u;  /* 007a0000 MOV EAX,0xb4bbb4 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007a0005 RET */
}
__attribute__((noinline)) void fn_007a0010(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 007a0010 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 007a0014 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0x8u));  /* 007a0015 MOV EBX,dword ptr [ESP + 0x8] */
    {   /* 007a0019 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a001a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a001b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a001c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007a001d MOV EDI,ECX */
    {   /* 007a001f CALL 0x7dbe30 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0024u);
        recomp_call(c, 0x7dbe30u);
    }
    c->eip = 0x7a001fu; recomp_jump(c, 0x7a0024u); return;
}
__attribute__((noinline)) void fn_007a0024(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(rd16((c->r[7] + 0x62u)));  /* 007a0024 MOVZX ESI,word ptr [EDI + 0x62] */
    {   /* 007a0028 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a002au; recomp_jump(c, 0x7a004bu); return; }  /* 007a002a JE 0x7a004b */
    c->eip = 0x7a002au; recomp_jump(c, 0x7a002cu); return;
}
__attribute__((noinline)) void fn_007a002c(X86 *RECOMP_CTX c) {
    {   /* 007a002c ADD EBX,0x58 */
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
    {   /* 007a002f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 007a0030 MOV ECX,EBX */
    {   /* 007a0032 CALL 0x701780 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0037u);
        recomp_call(c, 0x701780u);
    }
    c->eip = 0x7a0032u; recomp_jump(c, 0x7a0037u); return;
}
__attribute__((noinline)) void fn_007a0037(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x5cu));  /* 007a0037 MOV ECX,dword ptr [EDI + 0x5c] */
    {   /* 007a003a DEC ESI */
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
    c->r[2] = (c->r[1] + c->r[6] * 4u);  /* 007a003b LEA EDX,dword ptr [ECX + ESI*0x4] */
    {   /* 007a003e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a003f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 007a0040 MOV ECX,EBX */
    {   /* 007a0042 CALL 0x701990 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0047u);
        recomp_call(c, 0x701990u);
    }
    c->eip = 0x7a0042u; recomp_jump(c, 0x7a0047u); return;
}
__attribute__((noinline)) void fn_007a0047(X86 *RECOMP_CTX c) {
    {   /* 007a0047 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7a0049u; recomp_jump(c, 0x7a0037u); return; }  /* 007a0049 JNE 0x7a0037 */
    c->eip = 0x7a0049u; recomp_jump(c, 0x7a004bu); return;
}
__attribute__((noinline)) void fn_007a004b(X86 *RECOMP_CTX c) {
    {   /* 007a004b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007a004c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007a004d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007a004e RET 0x8 */
}
__attribute__((noinline)) void fn_007a0060(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 007a0060 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007a0066 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0068 PUSH 0x98c7c8 */
        uint32_t v_ = 0x98c7c8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a006d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007a006e MOV dword ptr FS:[0x0],ESP */
    {   /* 007a0075 SUB ESP,0x10 */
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
    {   /* 007a0078 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0079 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 007a007a MOV EDI,dword ptr [ESP + 0x28] */
    {   /* 007a007e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007a007f MOV ESI,ECX */
    {   /* 007a0081 CALL 0x7dbfa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0086u);
        recomp_call(c, 0x7dbfa0u);
    }
    c->eip = 0x7a0081u; recomp_jump(c, 0x7a0086u); return;
}
__attribute__((noinline)) void fn_007a0086(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 007a0086 MOV ECX,dword ptr [EDI] */
    c->r[0] = (c->r[4] + 0x8u);  /* 007a0088 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 007a008c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a008d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a008e CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0093u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x7a008eu; recomp_jump(c, 0x7a0093u); return;
}
__attribute__((noinline)) void fn_007a0093(X86 *RECOMP_CTX c) {
    {   /* 007a0093 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a0095u; recomp_jump(c, 0x7a017au); return; }  /* 007a0095 JE 0x7a017a */
    c->eip = 0x7a0095u; recomp_jump(c, 0x7a009bu); return;
}
__attribute__((noinline)) void fn_007a009b(X86 *RECOMP_CTX c) {
    {   /* 007a009b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 007a009c MOV EBX,dword ptr [ESP + 0xc] */
    c->r[7] = (uint32_t)(rd16((c->r[3] + 0x62u)));  /* 007a00a0 MOVZX EDI,word ptr [EBX + 0x62] */
    {   /* 007a00a4 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 007a00a6 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x7a00aeu; recomp_jump(c, 0x7a0167u); return; }  /* 007a00ae JE 0x7a0167 */
    c->eip = 0x7a00aeu; recomp_jump(c, 0x7a00b4u); return;
}
__attribute__((noinline)) void fn_007a00b4(X86 *RECOMP_CTX c) {
    {   /* 007a00b4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = (c->r[3] + 0x58u);  /* 007a00b5 LEA EBP,dword ptr [EBX + 0x58] */
    c->eip = 0x7a00b8u; recomp_jump(c, 0x7a00c0u); return;  /* 007a00b8 JMP 0x7a00c0 */
}
__attribute__((noinline)) void fn_007a00c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x5cu));  /* 007a00c0 MOV ECX,dword ptr [EBX + 0x5c] */
    c->r[0] = rd32((c->r[1] + c->r[7] * 4u + 0xfffffffcu));  /* 007a00c3 MOV EAX,dword ptr [ECX + EDI*0x4 + -0x4] */
    c->r[2] = (c->r[4] + 0x14u);  /* 007a00c7 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 007a00cb DEC EDI */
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
    {   /* 007a00cc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a00cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 007a00ce MOV EAX,dword ptr [ESP + 0x38] */
    c->r[1] = rd32(c->r[0]);  /* 007a00d2 MOV ECX,dword ptr [EAX] */
    {   /* 007a00d4 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a00d9u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x7a00d4u; recomp_jump(c, 0x7a00d9u); return;
}
__attribute__((noinline)) void fn_007a00d9(X86 *RECOMP_CTX c) {
    {   /* 007a00d9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a00dbu; recomp_jump(c, 0x7a012du); return; }  /* 007a00db JE 0x7a012d */
    c->eip = 0x7a00dbu; recomp_jump(c, 0x7a00ddu); return;
}
__attribute__((noinline)) void fn_007a00dd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007a00dd MOV ECX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 007a00e1 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 007a00e5 INC ECX */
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
    {   /* 007a00e6 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 007a00e8 MOV dword ptr [ESP + 0x10],ECX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 007a00ec MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_zf) { c->eip = 0x7a00f0u; recomp_jump(c, 0x7a00fcu); return; }  /* 007a00f0 JE 0x7a00fc */
    c->eip = 0x7a00f0u; recomp_jump(c, 0x7a00f2u); return;
}
__attribute__((noinline)) void fn_007a00f2(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x4u);  /* 007a00f2 LEA ECX,dword ptr [ESI + 0x4] */
    {   /* 007a00f5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a00f6 CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x7a00fcu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7a00f6u; recomp_jump(c, 0x7a00fcu); return;
}
__attribute__((noinline)) void fn_007a00fc(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[4] + 0x18u);  /* 007a00fc LEA EDX,dword ptr [ESP + 0x18] */
    {   /* 007a0100 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0101 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 007a0102 MOV ECX,EBP */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 007a0104 MOV dword ptr [ESP + 0x30],0x0 */
    {   /* 007a010c CALL 0x701990 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0111u);
        recomp_call(c, 0x701990u);
    }
    c->eip = 0x7a010cu; recomp_jump(c, 0x7a0111u); return;
}
__attribute__((noinline)) void fn_007a0111(X86 *RECOMP_CTX c) {
    {   /* 007a0111 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0xffffffffu));  /* 007a0113 MOV dword ptr [ESP + 0x28],0xffffffff */
    if (c->eflags_zf) { c->eip = 0x7a011bu; recomp_jump(c, 0x7a015eu); return; }  /* 007a011b JE 0x7a015e */
    c->eip = 0x7a011bu; recomp_jump(c, 0x7a011du); return;
}
__attribute__((noinline)) void fn_007a011d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x4u);  /* 007a011d LEA EAX,dword ptr [ESI + 0x4] */
    {   /* 007a0120 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0121 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7a0127u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7a0121u; recomp_jump(c, 0x7a0127u); return;
}
__attribute__((noinline)) void fn_007a0127(X86 *RECOMP_CTX c) {
    {   /* 007a0127 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7a0129u; recomp_jump(c, 0x7a015eu); return; }  /* 007a0129 JNE 0x7a015e */
    c->eip = 0x7a0129u; recomp_jump(c, 0x7a012bu); return;
}
__attribute__((noinline)) void fn_007a012b(X86 *RECOMP_CTX c) {
    c->eip = 0x7a012bu; recomp_jump(c, 0x7a0156u); return;  /* 007a012b JMP 0x7a0156 */
}
__attribute__((noinline)) void fn_007a012d(X86 *RECOMP_CTX c) {
    {   /* 007a012d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x20u);  /* 007a012e LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 007a0132 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 007a0133 MOV ECX,EBP */
    {   /* 007a0135 CALL 0x701b60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a013au);
        recomp_call(c, 0x701b60u);
    }
    c->eip = 0x7a0135u; recomp_jump(c, 0x7a013au); return;
}
__attribute__((noinline)) void fn_007a013a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007a013a MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 007a013e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a0140u; recomp_jump(c, 0x7a015eu); return; }  /* 007a0140 JE 0x7a015e */
    c->eip = 0x7a0140u; recomp_jump(c, 0x7a0142u); return;
}
__attribute__((noinline)) void fn_007a0142(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007a0142 MOV ESI,EAX */
    {   /* 007a0144 ADD EAX,0x4 */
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
    {   /* 007a0147 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0148 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7a014eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7a0148u; recomp_jump(c, 0x7a014eu); return;
}
__attribute__((noinline)) void fn_007a014e(X86 *RECOMP_CTX c) {
    {   /* 007a014e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7a0150u; recomp_jump(c, 0x7a015eu); return; }  /* 007a0150 JNE 0x7a015e */
    c->eip = 0x7a0150u; recomp_jump(c, 0x7a0152u); return;
}
__attribute__((noinline)) void fn_007a0152(X86 *RECOMP_CTX c) {
    {   /* 007a0152 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a0154u; recomp_jump(c, 0x7a015eu); return; }  /* 007a0154 JE 0x7a015e */
    c->eip = 0x7a0154u; recomp_jump(c, 0x7a0156u); return;
}
__attribute__((noinline)) void fn_007a0156(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007a0156 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 007a0158 MOV ECX,ESI */
    {   /* 007a015a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a015c CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7a015eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7a015cu; recomp_jump(c, 0x7a015eu); return;
}
__attribute__((noinline)) void fn_007a015e(X86 *RECOMP_CTX c) {
    {   /* 007a015e TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7a0160u; recomp_jump(c, 0x7a00c0u); return; }  /* 007a0160 JNE 0x7a00c0 */
    c->eip = 0x7a0160u; recomp_jump(c, 0x7a0166u); return;
}
__attribute__((noinline)) void fn_007a0166(X86 *RECOMP_CTX c) {
    {   /* 007a0166 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x7a0166u; recomp_jump(c, 0x7a0167u); return;
}
__attribute__((noinline)) void fn_007a0167(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x62u)));  /* 007a0167 MOVZX EAX,word ptr [EBX + 0x62] */
    {   /* 007a016b CMP dword ptr [ESP + 0xc],EAX */
        uint32_t ad_ = (c->r[4] + 0xcu);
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
    if (c->eflags_zf) { c->eip = 0x7a016fu; recomp_jump(c, 0x7a0179u); return; }  /* 007a016f JE 0x7a0179 */
    c->eip = 0x7a016fu; recomp_jump(c, 0x7a0171u); return;
}
__attribute__((noinline)) void fn_007a0171(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[3] + 0x58u);  /* 007a0171 LEA ECX,dword ptr [EBX + 0x58] */
    {   /* 007a0174 CALL 0x4712f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0179u);
        recomp_call(c, 0x4712f0u);
    }
    c->eip = 0x7a0174u; recomp_jump(c, 0x7a0179u); return;
}
__attribute__((noinline)) void fn_007a0179(X86 *RECOMP_CTX c) {
    {   /* 007a0179 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x7a0179u; recomp_jump(c, 0x7a017au); return;
}
__attribute__((noinline)) void fn_007a017a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 007a017a MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 007a017e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007a017f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007a0180 MOV dword ptr FS:[0x0],ECX */
    {   /* 007a0187 ADD ESP,0x1c */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a018a RET 0x4 */
}
__attribute__((noinline)) void fn_007a0190(X86 *RECOMP_CTX c) {
    {   /* 007a0190 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0192 PUSH 0x98c80b */
        uint32_t v_ = 0x98c80bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007a0197 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007a019d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007a019e MOV dword ptr FS:[0x0],ESP */
    {   /* 007a01a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a01a6 PUSH 0x68 */
        uint32_t v_ = 0x68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a01a8 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a01adu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7a01a8u; recomp_jump(c, 0x7a01adu); return;
}
__attribute__((noinline)) void fn_007a01ad(X86 *RECOMP_CTX c) {
    {   /* 007a01ad ADD ESP,0x4 */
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
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 007a01b0 MOV dword ptr [ESP],EAX */
    {   /* 007a01b3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 007a01b5 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x7a01bdu; recomp_jump(c, 0x7a01d5u); return; }  /* 007a01bd JE 0x7a01d5 */
    c->eip = 0x7a01bdu; recomp_jump(c, 0x7a01bfu); return;
}
__attribute__((noinline)) void fn_007a01bf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 007a01bf MOV ECX,EAX */
    {   /* 007a01c1 CALL 0x79ffa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a01c6u);
        recomp_call(c, 0x79ffa0u);
    }
    c->eip = 0x7a01c1u; recomp_jump(c, 0x7a01c6u); return;
}
__attribute__((noinline)) void fn_007a01c6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 007a01c6 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007a01ca MOV dword ptr FS:[0x0],ECX */
    {   /* 007a01d1 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007a01d4 RET */
}
__attribute__((noinline)) void fn_007a01d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 007a01d5 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 007a01d9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007a01db MOV dword ptr FS:[0x0],ECX */
    {   /* 007a01e2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007a01e5 RET */
}
__attribute__((noinline)) void fn_007a01f0(X86 *RECOMP_CTX c) {
    {   /* 007a01f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a01f1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007a01f2 MOV ESI,ECX */
    {   /* 007a01f4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0x62u)));  /* 007a01f5 MOVZX EDI,word ptr [ESI + 0x62] */
    {   /* 007a01f9 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a01fbu; recomp_jump(c, 0x7a0236u); return; }  /* 007a01fb JE 0x7a0236 */
    c->eip = 0x7a01fbu; recomp_jump(c, 0x7a01fdu); return;
}
__attribute__((noinline)) void fn_007a01fd(X86 *RECOMP_CTX c) {
    {   /* 007a01fd CALL 0x963361 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0202u);
        recomp_call(c, 0x963361u);
    }
    c->eip = 0x7a01fdu; recomp_jump(c, 0x7a0202u); return;
}
__attribute__((noinline)) void fn_007a0202(X86 *RECOMP_CTX c) {
    {   /* 007a0202 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 007a0204 MOV dword ptr [ESP + 0x8],EAX */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 007a0208 FILD dword ptr [ESP + 0x8] */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 007a020c MOV dword ptr [ESP + 0x8],EDI */
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x8u)));  /* 007a0210 FILD dword ptr [ESP + 0x8] */
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x7a0214u; recomp_jump(c, 0x7a021cu); return; }  /* 007a0214 JGE 0x7a021c */
    c->eip = 0x7a0214u; recomp_jump(c, 0x7a0216u); return;
}
__attribute__((noinline)) void fn_007a0216(X86 *RECOMP_CTX c) {
    {   /* 007a0216 FADD float ptr [0x9eb6bc] */
        double v_ = (double)rdf32(0x9eb6bcu);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    c->eip = 0x7a0216u; recomp_jump(c, 0x7a021cu); return;
}
__attribute__((noinline)) void fn_007a021c(X86 *RECOMP_CTX c) {
    {   /* 007a021c FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    {   /* 007a021e FMUL float ptr [0x9f91f4] */
        double v_ = (double)rdf32(0x9f91f4u);
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007a0224 CALL 0x9610c4 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0229u);
        recomp_call(c, 0x9610c4u);
    }
    c->eip = 0x7a0224u; recomp_jump(c, 0x7a0229u); return;
}
__attribute__((noinline)) void fn_007a0229(X86 *RECOMP_CTX c) {
    {   /* 007a0229 CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x7a022bu; recomp_jump(c, 0x7a022eu); return; }  /* 007a022b JNE 0x7a022e */
    c->eip = 0x7a022bu; recomp_jump(c, 0x7a022du); return;
}
__attribute__((noinline)) void fn_007a022d(X86 *RECOMP_CTX c) {
    {   /* 007a022d DEC EAX */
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
    c->eip = 0x7a022du; recomp_jump(c, 0x7a022eu); return;
}
__attribute__((noinline)) void fn_007a022e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x5cu));  /* 007a022e MOV ECX,dword ptr [ESI + 0x5c] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u));  /* 007a0231 MOV EAX,dword ptr [ECX + EAX*0x4] */
    c->eip = 0x7a0234u; recomp_jump(c, 0x7a0238u); return;  /* 007a0234 JMP 0x7a0238 */
}
__attribute__((noinline)) void fn_007a0236(X86 *RECOMP_CTX c) {
    {   /* 007a0236 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7a0236u; recomp_jump(c, 0x7a0238u); return;
}
__attribute__((noinline)) void fn_007a0238(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x54u));  /* 007a0238 MOV ECX,dword ptr [ESI + 0x54] */
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 007a023b MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 007a023f TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007a0241 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 007a0245 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0246 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a0247 MOV ECX,ESI */
    {   /* 007a0249 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x7a024au; recomp_jump(c, 0x7a0257u); return; }  /* 007a024a JE 0x7a0257 */
    c->eip = 0x7a024au; recomp_jump(c, 0x7a024cu); return;
}
__attribute__((noinline)) void fn_007a024c(X86 *RECOMP_CTX c) {
    {   /* 007a024c CALL 0x79fc80 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0251u);
        recomp_call(c, 0x79fc80u);
    }
    c->eip = 0x7a024cu; recomp_jump(c, 0x7a0251u); return;
}
__attribute__((noinline)) void fn_007a0251(X86 *RECOMP_CTX c) {
    {   /* 007a0251 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007a0252 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007a0253 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007a0254 RET 0x8 */
}
__attribute__((noinline)) void fn_007a0257(X86 *RECOMP_CTX c) {
    {   /* 007a0257 CALL 0x79fe30 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a025cu);
        recomp_call(c, 0x79fe30u);
    }
    c->eip = 0x7a0257u; recomp_jump(c, 0x7a025cu); return;
}
__attribute__((noinline)) void fn_007a025c(X86 *RECOMP_CTX c) {
    {   /* 007a025c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007a025d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007a025e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007a025f RET 0x8 */
}
__attribute__((noinline)) void fn_007a0270(X86 *RECOMP_CTX c) {
    {   /* 007a0270 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007a0271 MOV ESI,ECX */
    {   /* 007a0273 CALL 0x7a0290 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0278u);
        recomp_call(c, 0x7a0290u);
    }
    c->eip = 0x7a0273u; recomp_jump(c, 0x7a0278u); return;
}
__attribute__((noinline)) void fn_007a0278(X86 *RECOMP_CTX c) {
    {   /* 007a0278 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a027du; recomp_jump(c, 0x7a0288u); return; }  /* 007a027d JE 0x7a0288 */
    c->eip = 0x7a027du; recomp_jump(c, 0x7a027fu); return;
}
__attribute__((noinline)) void fn_007a027f(X86 *RECOMP_CTX c) {
    {   /* 007a027f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0280 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0285u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7a0280u; recomp_jump(c, 0x7a0285u); return;
}
__attribute__((noinline)) void fn_007a0285(X86 *RECOMP_CTX c) {
    {   /* 007a0285 ADD ESP,0x4 */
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
    c->eip = 0x7a0285u; recomp_jump(c, 0x7a0288u); return;
}
__attribute__((noinline)) void fn_007a0288(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007a0288 MOV EAX,ESI */
    {   /* 007a028a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a028b RET 0x4 */
}
__attribute__((noinline)) void fn_007a0290(X86 *RECOMP_CTX c) {
    {   /* 007a0290 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0292 PUSH 0x98c7e8 */
        uint32_t v_ = 0x98c7e8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007a0297 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007a029d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007a029e MOV dword ptr FS:[0x0],ESP */
    {   /* 007a02a5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a02a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007a02a7 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 007a02a9 MOV dword ptr [ESP + 0x4],ESI */
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 007a02ad MOV EAX,dword ptr [ESI + 0x5c] */
    {   /* 007a02b0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 007a02b2 MOV dword ptr [ESP + 0x10],0x0 */
    wr32((c->r[6] + 0x58u), (uint32_t)(0xa3af8cu));  /* 007a02ba MOV dword ptr [ESI + 0x58],0xa3af8c */
    if (c->eflags_zf) { c->eip = 0x7a02c1u; recomp_jump(c, 0x7a02e2u); return; }  /* 007a02c1 JE 0x7a02e2 */
    c->eip = 0x7a02c1u; recomp_jump(c, 0x7a02c3u); return;
}
__attribute__((noinline)) void fn_007a02c3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xfffffffcu));  /* 007a02c3 MOV ECX,dword ptr [EAX + -0x4] */
    {   /* 007a02c6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[0] + 0xfffffffcu);  /* 007a02c7 LEA EDI,dword ptr [EAX + -0x4] */
    {   /* 007a02ca PUSH 0x6d1500 */
        uint32_t v_ = 0x6d1500u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a02cf PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a02d0 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a02d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a02d3 CALL 0x960a9e */
        c->r[4] -= 4; wr32(c->r[4], 0x7a02d8u);
        recomp_call(c, 0x960a9eu);
    }
    c->eip = 0x7a02d3u; recomp_jump(c, 0x7a02d8u); return;
}
__attribute__((noinline)) void fn_007a02d8(X86 *RECOMP_CTX c) {
    {   /* 007a02d8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a02d9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a02deu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7a02d9u; recomp_jump(c, 0x7a02deu); return;
}
__attribute__((noinline)) void fn_007a02de(X86 *RECOMP_CTX c) {
    {   /* 007a02de ADD ESP,0x4 */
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
    {   /* 007a02e1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x7a02e1u; recomp_jump(c, 0x7a02e2u); return;
}
__attribute__((noinline)) void fn_007a02e2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 007a02e2 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 007a02e4 MOV dword ptr [ESP + 0x10],0xffffffff */
    {   /* 007a02ec CALL 0x7a6c40 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a02f1u);
        recomp_call(c, 0x7a6c40u);
    }
    c->eip = 0x7a02ecu; recomp_jump(c, 0x7a02f1u); return;
}
__attribute__((noinline)) void fn_007a02f1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 007a02f1 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 007a02f5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007a02f6 MOV dword ptr FS:[0x0],ECX */
    {   /* 007a02fd ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007a0300 RET */
}
__attribute__((noinline)) void fn_007a0310(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 007a0310 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 007a0314 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 007a0318 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0319 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a031a CALL 0x7a01f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a031fu);
        recomp_call(c, 0x7a01f0u);
    }
    c->eip = 0x7a031au; recomp_jump(c, 0x7a031fu); return;
}
__attribute__((noinline)) void fn_007a031f(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 007a031f RET 0xc */
}
__attribute__((noinline)) void fn_007a0330(X86 *RECOMP_CTX c) {
    {   /* 007a0330 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0332 PUSH 0x98c80b */
        uint32_t v_ = 0x98c80bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007a0337 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007a033d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007a033e MOV dword ptr FS:[0x0],ESP */
    {   /* 007a0345 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0346 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0347 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0348 PUSH 0x68 */
        uint32_t v_ = 0x68u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007a034a MOV EDI,ECX */
    {   /* 007a034c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0351u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7a034cu; recomp_jump(c, 0x7a0351u); return;
}
__attribute__((noinline)) void fn_007a0351(X86 *RECOMP_CTX c) {
    {   /* 007a0351 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 007a0354 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 007a0358 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007a035a CMP EAX,ESI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 007a035c MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x7a0360u; recomp_jump(c, 0x7a036bu); return; }  /* 007a0360 JE 0x7a036b */
    c->eip = 0x7a0360u; recomp_jump(c, 0x7a0362u); return;
}
__attribute__((noinline)) void fn_007a0362(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 007a0362 MOV ECX,EAX */
    {   /* 007a0364 CALL 0x79ffa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0369u);
        recomp_call(c, 0x79ffa0u);
    }
    c->eip = 0x7a0364u; recomp_jump(c, 0x7a0369u); return;
}
__attribute__((noinline)) void fn_007a0369(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007a0369 MOV ESI,EAX */
    c->eip = 0x7a0369u; recomp_jump(c, 0x7a036bu); return;
}
__attribute__((noinline)) void fn_007a036b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007a036b MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 007a036f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0370 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007a0371 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 007a0373 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 007a037b CALL 0x7a0010 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0380u);
        recomp_call(c, 0x7a0010u);
    }
    c->eip = 0x7a037bu; recomp_jump(c, 0x7a0380u); return;
}
__attribute__((noinline)) void fn_007a0380(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007a0380 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 007a0384 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 007a0385 MOV EAX,ESI */
    {   /* 007a0387 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007a0388 MOV dword ptr FS:[0x0],ECX */
    {   /* 007a038f ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a0392 RET 0x4 */
}
__attribute__((noinline)) void fn_007a03a0(X86 *RECOMP_CTX c) {
    {   /* 007a03a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a03a1 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a03a2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a03a3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 007a03a4 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 007a03a8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 007a03a9 MOV EBX,ECX */
    {   /* 007a03ab PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[3]));  /* 007a03ac MOV dword ptr [ESP + 0x14],EBX */
    {   /* 007a03b0 CALL 0x7dc000 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a03b5u);
        recomp_call(c, 0x7dc000u);
    }
    c->eip = 0x7a03b0u; recomp_jump(c, 0x7a03b5u); return;
}
__attribute__((noinline)) void fn_007a03b5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4bbb4u);  /* 007a03b5 MOV EAX,dword ptr [0xb4bbb4] */
    {   /* 007a03ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a03bb CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a03c0u);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x7a03bbu; recomp_jump(c, 0x7a03c0u); return;
}
__attribute__((noinline)) void fn_007a03c0(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007a03c0 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007a03c4 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007a03c8 ADD ESP,0x4 */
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
    {   /* 007a03cb CMP EDI,ECX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007a03cd MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_cf) { c->eip = 0x7a03d1u; recomp_jump(c, 0x7a03e1u); return; }  /* 007a03d1 JB 0x7a03e1 */
    c->eip = 0x7a03d1u; recomp_jump(c, 0x7a03d3u); return;
}
__attribute__((noinline)) void fn_007a03d3(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007a03d3 MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007a03d7 ADD EDX,EDI */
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
    {   /* 007a03d9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a03da MOV ECX,ESI */
    {   /* 007a03dc CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a03e1u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7a03dcu; recomp_jump(c, 0x7a03e1u); return;
}
__attribute__((noinline)) void fn_007a03e1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 007a03e1 LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 007a03e5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a03e6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a03e7 MOV ECX,ESI */
    {   /* 007a03e9 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a03eeu);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7a03e9u; recomp_jump(c, 0x7a03eeu); return;
}
__attribute__((noinline)) void fn_007a03ee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x54u));  /* 007a03ee MOV EAX,dword ptr [EBX + 0x54] */
    {   /* 007a03f1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a03f2 PUSH 0xa46074 */
        uint32_t v_ = 0xa46074u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 007a03f7 MOV ECX,EBX */
    {   /* 007a03f9 CALL 0x79fc00 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a03feu);
        recomp_call(c, 0x79fc00u);
    }
    c->eip = 0x7a03f9u; recomp_jump(c, 0x7a03feu); return;
}
__attribute__((noinline)) void fn_007a03fe(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007a03fe MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007a0402 MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007a0406 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 007a0408 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_cf) { c->eip = 0x7a040cu; recomp_jump(c, 0x7a041cu); return; }  /* 007a040c JB 0x7a041c */
    c->eip = 0x7a040cu; recomp_jump(c, 0x7a040eu); return;
}
__attribute__((noinline)) void fn_007a040e(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007a040e MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007a0412 ADD EDX,EDI */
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
    {   /* 007a0414 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a0415 MOV ECX,ESI */
    {   /* 007a0417 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a041cu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7a0417u; recomp_jump(c, 0x7a041cu); return;
}
__attribute__((noinline)) void fn_007a041c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x18u);  /* 007a041c LEA EAX,dword ptr [ESP + 0x18] */
    {   /* 007a0420 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0421 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a0422 MOV ECX,ESI */
    {   /* 007a0424 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0429u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7a0424u; recomp_jump(c, 0x7a0429u); return;
}
__attribute__((noinline)) void fn_007a0429(X86 *RECOMP_CTX c) {
    c->r[5] = (uint32_t)(rd16((c->r[3] + 0x62u)));  /* 007a0429 MOVZX EBP,word ptr [EBX + 0x62] */
    {   /* 007a042d TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a042fu; recomp_jump(c, 0x7a04b5u); return; }  /* 007a042f JE 0x7a04b5 */
    c->eip = 0x7a042fu; recomp_jump(c, 0x7a0435u); return;
}
__attribute__((noinline)) void fn_007a0435(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x5cu));  /* 007a0435 MOV ECX,dword ptr [EBX + 0x5c] */
    c->r[0] = rd32((c->r[1] + c->r[5] * 4u + 0xfffffffcu));  /* 007a0438 MOV EAX,dword ptr [ECX + EBP*0x4 + -0x4] */
    {   /* 007a043c DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007a043d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a043fu; recomp_jump(c, 0x7a04b1u); return; }  /* 007a043f JE 0x7a04b1 */
    c->eip = 0x7a043fu; recomp_jump(c, 0x7a0441u); return;
}
__attribute__((noinline)) void fn_007a0441(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 007a0441 MOV EAX,dword ptr [EAX + 0x8] */
    {   /* 007a0444 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0445 PUSH 0xa1df64 */
        uint32_t v_ = 0xa1df64u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a044a CALL 0x70c330 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a044fu);
        recomp_call(c, 0x70c330u);
    }
    c->eip = 0x7a044au; recomp_jump(c, 0x7a044fu); return;
}
__attribute__((noinline)) void fn_007a044f(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007a044f MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007a0453 MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 007a0457 ADD ESP,0x8 */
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
    {   /* 007a045a CMP EDI,EDX */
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
    c->r[3] = c->r[0];  /* 007a045c MOV EBX,EAX */
    if (c->eflags_cf) { c->eip = 0x7a045eu; recomp_jump(c, 0x7a046eu); return; }  /* 007a045e JB 0x7a046e */
    c->eip = 0x7a045eu; recomp_jump(c, 0x7a0460u); return;
}
__attribute__((noinline)) void fn_007a0460(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007a0460 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 007a0464 ADD EAX,EDI */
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
    {   /* 007a0466 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a0467 MOV ECX,ESI */
    {   /* 007a0469 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a046eu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7a0469u; recomp_jump(c, 0x7a046eu); return;
}
__attribute__((noinline)) void fn_007a046e(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007a046e MOVZX ECX,word ptr [ESI + 0xa] */
    {   /* 007a0472 CMP EDI,ECX */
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
    if (c->eflags_cf) { c->eip = 0x7a0474u; recomp_jump(c, 0x7a0487u); return; }  /* 007a0474 JB 0x7a0487 */
    c->eip = 0x7a0474u; recomp_jump(c, 0x7a0476u); return;
}
__attribute__((noinline)) void fn_007a0476(X86 *RECOMP_CTX c) {
    {   /* 007a0476 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = (c->r[7] + 0x1u);  /* 007a0478 LEA EDX,dword ptr [EDI + 0x1] */
    wr16((c->r[6] + 0xau), (uint16_t)((uint16_t)c->r[2]));  /* 007a047b MOV word ptr [ESI + 0xa],DX */
    if (c->eflags_zf) { c->eip = 0x7a047fu; recomp_jump(c, 0x7a04a7u); return; }  /* 007a047f JE 0x7a04a7 */
    c->eip = 0x7a047fu; recomp_jump(c, 0x7a0481u); return;
}
__attribute__((noinline)) void fn_007a0481(X86 *RECOMP_CTX c) {
    {   /* 007a0481 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x7a0485u; recomp_jump(c, 0x7a04a7u); return;  /* 007a0485 JMP 0x7a04a7 */
}
__attribute__((noinline)) void fn_007a0487(X86 *RECOMP_CTX c) {
    {   /* 007a0487 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a0489u; recomp_jump(c, 0x7a049au); return; }  /* 007a0489 JE 0x7a049a */
    c->eip = 0x7a0489u; recomp_jump(c, 0x7a048bu); return;
}
__attribute__((noinline)) void fn_007a048b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 007a048b MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 007a048e CMP dword ptr [EAX + EDI*0x4],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x7a0492u; recomp_jump(c, 0x7a04a7u); return; }  /* 007a0492 JNE 0x7a04a7 */
    c->eip = 0x7a0492u; recomp_jump(c, 0x7a0494u); return;
}
__attribute__((noinline)) void fn_007a0494(X86 *RECOMP_CTX c) {
    {   /* 007a0494 INC word ptr [ESI + 0xc] */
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
    c->eip = 0x7a0498u; recomp_jump(c, 0x7a04a7u); return;  /* 007a0498 JMP 0x7a04a7 */
}
__attribute__((noinline)) void fn_007a049a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 007a049a MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 007a049d CMP dword ptr [ECX + EDI*0x4],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x7a04a1u; recomp_jump(c, 0x7a04a7u); return; }  /* 007a04a1 JE 0x7a04a7 */
    c->eip = 0x7a04a1u; recomp_jump(c, 0x7a04a3u); return;
}
__attribute__((noinline)) void fn_007a04a3(X86 *RECOMP_CTX c) {
    {   /* 007a04a3 DEC word ptr [ESI + 0xc] */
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
    c->eip = 0x7a04a3u; recomp_jump(c, 0x7a04a7u); return;
}
__attribute__((noinline)) void fn_007a04a7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 007a04a7 MOV EDX,dword ptr [ESI + 0x4] */
    wr32((c->r[2] + c->r[7] * 4u), (uint32_t)(c->r[3]));  /* 007a04aa MOV dword ptr [EDX + EDI*0x4],EBX */
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 007a04ad MOV EBX,dword ptr [ESP + 0x10] */
    c->eip = 0x7a04adu; recomp_jump(c, 0x7a04b1u); return;
}
__attribute__((noinline)) void fn_007a04b1(X86 *RECOMP_CTX c) {
    {   /* 007a04b1 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7a04b3u; recomp_jump(c, 0x7a0435u); return; }  /* 007a04b3 JNE 0x7a0435 */
    c->eip = 0x7a04b3u; recomp_jump(c, 0x7a04b5u); return;
}
__attribute__((noinline)) void fn_007a04b5(X86 *RECOMP_CTX c) {
    {   /* 007a04b5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007a04b6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007a04b7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007a04b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007a04b9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a04ba RET 0x4 */
}
__attribute__((noinline)) void fn_007a04c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 007a04c0 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007a04c6 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a04c8 PUSH 0x98c828 */
        uint32_t v_ = 0x98c828u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a04cd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007a04ce MOV dword ptr FS:[0x0],ESP */
    {   /* 007a04d5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a04d6 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a04d7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 007a04d8 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 007a04dc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007a04de PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 007a04df MOV EBP,ECX */
    if (c->eflags_zf) { c->eip = 0x7a04e1u; recomp_jump(c, 0x7a0598u); return; }  /* 007a04e1 JE 0x7a0598 */
    c->eip = 0x7a04e1u; recomp_jump(c, 0x7a04e7u); return;
}
__attribute__((noinline)) void fn_007a04e7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 007a04e7 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 007a04e9 MOV ECX,ESI */
    {   /* 007a04eb CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7a04eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7a04ebu; recomp_jump(c, 0x7a04eeu); return;
}
__attribute__((noinline)) void fn_007a04ee(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 007a04ee MOV EBX,EAX */
    {   /* 007a04f0 CMP ESI,dword ptr [EBP + 0x50] */
        uint32_t a_ = c->r[6], b_ = rd32((c->r[5] + 0x50u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a04f3u; recomp_jump(c, 0x7a0598u); return; }  /* 007a04f3 JE 0x7a0598 */
    c->eip = 0x7a04f3u; recomp_jump(c, 0x7a04f9u); return;
}
__attribute__((noinline)) void fn_007a04f9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x54u));  /* 007a04f9 MOV EAX,dword ptr [EBP + 0x54] */
    {   /* 007a04fc SUB EAX,0x0 */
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
    if (c->eflags_zf) { c->eip = 0x7a04ffu; recomp_jump(c, 0x7a0516u); return; }  /* 007a04ff JE 0x7a0516 */
    c->eip = 0x7a04ffu; recomp_jump(c, 0x7a0501u); return;
}
__attribute__((noinline)) void fn_007a0501(X86 *RECOMP_CTX c) {
    {   /* 007a0501 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x7a0502u; recomp_jump(c, 0x7a0508u); return; }  /* 007a0502 JE 0x7a0508 */
    c->eip = 0x7a0502u; recomp_jump(c, 0x7a0504u); return;
}
__attribute__((noinline)) void fn_007a0504(X86 *RECOMP_CTX c) {
    {   /* 007a0504 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7a0506u; recomp_jump(c, 0x7a051fu); return;  /* 007a0506 JMP 0x7a051f */
}
__attribute__((noinline)) void fn_007a0508(X86 *RECOMP_CTX c) {
    {   /* 007a0508 PUSH 0xa45fc8 */
        uint32_t v_ = 0xa45fc8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a050d MOV ECX,ESI */
    {   /* 007a050f CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0514u);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x7a050fu; recomp_jump(c, 0x7a0514u); return;
}
__attribute__((noinline)) void fn_007a0514(X86 *RECOMP_CTX c) {
    c->eip = 0x7a0514u; recomp_jump(c, 0x7a051du); return;  /* 007a0514 JMP 0x7a051d */
}
__attribute__((noinline)) void fn_007a0516(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007a0516 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 007a0518 MOV ECX,ESI */
    {   /* 007a051a CALL dword ptr [EDX + 0xc] */
        uint32_t t_ = rd32((c->r[2] + 0xcu));
        c->r[4] -= 4; wr32(c->r[4], 0x7a051du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7a051au; recomp_jump(c, 0x7a051du); return;
}
__attribute__((noinline)) void fn_007a051d(X86 *RECOMP_CTX c) {
    {   /* 007a051d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7a051du; recomp_jump(c, 0x7a051fu); return;
}
__attribute__((noinline)) void fn_007a051f(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 007a051f SETNE AL */
    {   /* 007a0522 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a0524u; recomp_jump(c, 0x7a0564u); return; }  /* 007a0524 JE 0x7a0564 */
    c->eip = 0x7a0524u; recomp_jump(c, 0x7a0526u); return;
}
__attribute__((noinline)) void fn_007a0526(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x4u);  /* 007a0526 LEA EDI,dword ptr [ESI + 0x4] */
    {   /* 007a0529 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[6]));  /* 007a052a MOV dword ptr [ESP + 0x24],ESI */
    {   /* 007a052e CALL dword ptr [0x9eb078] */
        uint32_t t_ = rd32(0x9eb078u);
        c->r[4] -= 4; wr32(c->r[4], 0x7a0534u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7a052eu; recomp_jump(c, 0x7a0534u); return;
}
__attribute__((noinline)) void fn_007a0534(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x20u);  /* 007a0534 LEA EAX,dword ptr [ESP + 0x20] */
    {   /* 007a0538 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[5] + 0x58u);  /* 007a0539 LEA ECX,dword ptr [EBP + 0x58] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 007a053c MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 007a0544 CALL 0x701a60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0549u);
        recomp_call(c, 0x701a60u);
    }
    c->eip = 0x7a0544u; recomp_jump(c, 0x7a0549u); return;
}
__attribute__((noinline)) void fn_007a0549(X86 *RECOMP_CTX c) {
    {   /* 007a0549 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 007a054a MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 007a0552 CALL dword ptr [0x9eb07c] */
        uint32_t t_ = rd32(0x9eb07cu);
        c->r[4] -= 4; wr32(c->r[4], 0x7a0558u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7a0552u; recomp_jump(c, 0x7a0558u); return;
}
__attribute__((noinline)) void fn_007a0558(X86 *RECOMP_CTX c) {
    {   /* 007a0558 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7a055au; recomp_jump(c, 0x7a0564u); return; }  /* 007a055a JNE 0x7a0564 */
    c->eip = 0x7a055au; recomp_jump(c, 0x7a055cu); return;
}
__attribute__((noinline)) void fn_007a055c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007a055c MOV EDX,dword ptr [ESI] */
    {   /* 007a055e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a0560 MOV ECX,ESI */
    {   /* 007a0562 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x7a0564u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7a0562u; recomp_jump(c, 0x7a0564u); return;
}
__attribute__((noinline)) void fn_007a0564(X86 *RECOMP_CTX c) {
    {   /* 007a0564 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a0566u; recomp_jump(c, 0x7a0598u); return; }  /* 007a0566 JE 0x7a0598 */
    c->eip = 0x7a0566u; recomp_jump(c, 0x7a0568u); return;
}
__attribute__((noinline)) void fn_007a0568(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(rd16((c->r[3] + 0x20au)));  /* 007a0568 MOVZX ESI,word ptr [EBX + 0x20a] */
    {   /* 007a056f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a0571u; recomp_jump(c, 0x7a0598u); return; }  /* 007a0571 JE 0x7a0598 */
    c->eip = 0x7a0571u; recomp_jump(c, 0x7a0573u); return;
}
__attribute__((noinline)) void fn_007a0573(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[3] + 0x20au)));  /* 007a0573 MOVZX EAX,word ptr [EBX + 0x20a] */
    {   /* 007a057a DEC ESI */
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
    {   /* 007a057b CMP EAX,ESI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x7a057du; recomp_jump(c, 0x7a0583u); return; }  /* 007a057d JA 0x7a0583 */
    c->eip = 0x7a057du; recomp_jump(c, 0x7a057fu); return;
}
__attribute__((noinline)) void fn_007a057f(X86 *RECOMP_CTX c) {
    {   /* 007a057f XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7a0581u; recomp_jump(c, 0x7a058cu); return;  /* 007a0581 JMP 0x7a058c */
}
__attribute__((noinline)) void fn_007a0583(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x204u));  /* 007a0583 MOV ECX,dword ptr [EBX + 0x204] */
    c->r[0] = rd32((c->r[1] + c->r[6] * 4u));  /* 007a0589 MOV EAX,dword ptr [ECX + ESI*0x4] */
    c->eip = 0x7a0589u; recomp_jump(c, 0x7a058cu); return;
}
__attribute__((noinline)) void fn_007a058c(X86 *RECOMP_CTX c) {
    {   /* 007a058c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 007a058d MOV ECX,EBP */
    {   /* 007a058f CALL 0x7a04c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0594u);
        recomp_call(c, 0x7a04c0u);
    }
    c->eip = 0x7a058fu; recomp_jump(c, 0x7a0594u); return;
}
__attribute__((noinline)) void fn_007a0594(X86 *RECOMP_CTX c) {
    {   /* 007a0594 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7a0596u; recomp_jump(c, 0x7a0573u); return; }  /* 007a0596 JNE 0x7a0573 */
    c->eip = 0x7a0596u; recomp_jump(c, 0x7a0598u); return;
}
__attribute__((noinline)) void fn_007a0598(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 007a0598 MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 007a059c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007a059d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007a059e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007a059f MOV dword ptr FS:[0x0],ECX */
    {   /* 007a05a6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007a05a7 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a05aa RET 0x4 */
}
__attribute__((noinline)) void fn_007a05b0(X86 *RECOMP_CTX c) {
    {   /* 007a05b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 007a05b1 MOV EBX,ECX */
    c->r[1] = (c->r[3] + 0x58u);  /* 007a05b3 LEA ECX,dword ptr [EBX + 0x58] */
    {   /* 007a05b6 CALL 0x471260 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a05bbu);
        recomp_call(c, 0x471260u);
    }
    c->eip = 0x7a05b6u; recomp_jump(c, 0x7a05bbu); return;
}
__attribute__((noinline)) void fn_007a05bb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x50u));  /* 007a05bb MOV ECX,dword ptr [EBX + 0x50] */
    {   /* 007a05be TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a05c0u; recomp_jump(c, 0x7a060cu); return; }  /* 007a05c0 JE 0x7a060c */
    c->eip = 0x7a05c0u; recomp_jump(c, 0x7a05c2u); return;
}
__attribute__((noinline)) void fn_007a05c2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 007a05c2 MOV EAX,dword ptr [ECX] */
    {   /* 007a05c4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a05c5 CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x7a05c8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7a05c5u; recomp_jump(c, 0x7a05c8u); return;
}
__attribute__((noinline)) void fn_007a05c8(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 007a05c8 MOV EDI,EAX */
    {   /* 007a05ca TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a05ccu; recomp_jump(c, 0x7a060bu); return; }  /* 007a05cc JE 0x7a060b */
    c->eip = 0x7a05ccu; recomp_jump(c, 0x7a05ceu); return;
}
__attribute__((noinline)) void fn_007a05ce(X86 *RECOMP_CTX c) {
    {   /* 007a05ce PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a05cf PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a05d1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007a05d3 MOV ECX,EDI */
    {   /* 007a05d5 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a05dau);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x7a05d5u; recomp_jump(c, 0x7a05dau); return;
}
__attribute__((noinline)) void fn_007a05da(X86 *RECOMP_CTX c) {
    c->r[6] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 007a05da MOVZX ESI,word ptr [EDI + 0x20a] */
    {   /* 007a05e1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a05e3u; recomp_jump(c, 0x7a060au); return; }  /* 007a05e3 JE 0x7a060a */
    c->eip = 0x7a05e3u; recomp_jump(c, 0x7a05e5u); return;
}
__attribute__((noinline)) void fn_007a05e5(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd16((c->r[7] + 0x20au)));  /* 007a05e5 MOVZX ECX,word ptr [EDI + 0x20a] */
    {   /* 007a05ec DEC ESI */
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
    {   /* 007a05ed CMP ECX,ESI */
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
    if ((!c->eflags_cf && !c->eflags_zf)) { c->eip = 0x7a05efu; recomp_jump(c, 0x7a05f5u); return; }  /* 007a05ef JA 0x7a05f5 */
    c->eip = 0x7a05efu; recomp_jump(c, 0x7a05f1u); return;
}
__attribute__((noinline)) void fn_007a05f1(X86 *RECOMP_CTX c) {
    {   /* 007a05f1 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7a05f3u; recomp_jump(c, 0x7a05feu); return;  /* 007a05f3 JMP 0x7a05fe */
}
__attribute__((noinline)) void fn_007a05f5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x204u));  /* 007a05f5 MOV EDX,dword ptr [EDI + 0x204] */
    c->r[0] = rd32((c->r[2] + c->r[6] * 4u));  /* 007a05fb MOV EAX,dword ptr [EDX + ESI*0x4] */
    c->eip = 0x7a05fbu; recomp_jump(c, 0x7a05feu); return;
}
__attribute__((noinline)) void fn_007a05fe(X86 *RECOMP_CTX c) {
    {   /* 007a05fe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 007a05ff MOV ECX,EBX */
    {   /* 007a0601 CALL 0x7a04c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0606u);
        recomp_call(c, 0x7a04c0u);
    }
    c->eip = 0x7a0601u; recomp_jump(c, 0x7a0606u); return;
}
__attribute__((noinline)) void fn_007a0606(X86 *RECOMP_CTX c) {
    {   /* 007a0606 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7a0608u; recomp_jump(c, 0x7a05e5u); return; }  /* 007a0608 JNE 0x7a05e5 */
    c->eip = 0x7a0608u; recomp_jump(c, 0x7a060au); return;
}
__attribute__((noinline)) void fn_007a060a(X86 *RECOMP_CTX c) {
    {   /* 007a060a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x7a060au; recomp_jump(c, 0x7a060bu); return;
}
__attribute__((noinline)) void fn_007a060b(X86 *RECOMP_CTX c) {
    {   /* 007a060b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x7a060bu; recomp_jump(c, 0x7a060cu); return;
}
__attribute__((noinline)) void fn_007a060c(X86 *RECOMP_CTX c) {
    {   /* 007a060c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007a060d RET */
}
__attribute__((noinline)) void fn_007a0610(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 007a0610 MOV EAX,dword ptr [ESP + 0x4] */
    wr32((c->r[1] + 0x50u), (uint32_t)(c->r[0]));  /* 007a0614 MOV dword ptr [ECX + 0x50],EAX */
    {   /* 007a0617 CALL 0x7a05b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a061cu);
        recomp_call(c, 0x7a05b0u);
    }
    c->eip = 0x7a0617u; recomp_jump(c, 0x7a061cu); return;
}
__attribute__((noinline)) void fn_007a061c(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a061c RET 0x4 */
}
__attribute__((noinline)) void fn_007a0620(X86 *RECOMP_CTX c) {
    {   /* 007a0620 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007a0621 MOV ESI,ECX */
    {   /* 007a0623 CALL 0x7a05b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0628u);
        recomp_call(c, 0x7a05b0u);
    }
    c->eip = 0x7a0623u; recomp_jump(c, 0x7a0628u); return;
}
__attribute__((noinline)) void fn_007a0628(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 007a0628 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 007a062c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a062d MOV ECX,ESI */
    {   /* 007a062f CALL 0x465800 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0634u);
        recomp_call(c, 0x465800u);
    }
    c->eip = 0x7a062fu; recomp_jump(c, 0x7a0634u); return;
}
__attribute__((noinline)) void fn_007a0634(X86 *RECOMP_CTX c) {
    {   /* 007a0634 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a0635 RET 0x4 */
}
__attribute__((noinline)) void fn_007a0640(X86 *RECOMP_CTX c) {
    {   /* 007a0640 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007a0641 MOV ESI,ECX */
    {   /* 007a0643 CALL 0x7a6c10 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0648u);
        recomp_call(c, 0x7a6c10u);
    }
    c->eip = 0x7a0643u; recomp_jump(c, 0x7a0648u); return;
}
__attribute__((noinline)) void fn_007a0648(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa460b0u));  /* 007a0648 MOV dword ptr [ESI],0xa460b0 */
    wr32((c->r[6] + 0xcu), (uint32_t)(0xbb8u));  /* 007a064e MOV dword ptr [ESI + 0xc],0xbb8 */
    c->r[1] = rd32(0xb482d0u);  /* 007a0655 MOV ECX,dword ptr [0xb482d0] */
    c->r[0] = (c->r[6] + 0x24u);  /* 007a065b LEA EAX,dword ptr [ESI + 0x24] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 007a065e MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb482d4u);  /* 007a0660 MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 007a0666 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xb482d8u);  /* 007a0669 MOV ECX,dword ptr [0xb482d8] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 007a066f MOV dword ptr [EAX + 0x8],ECX */
    c->r[0] = rd32(0xb482d0u);  /* 007a0672 MOV EAX,dword ptr [0xb482d0] */
    c->r[2] = (c->r[6] + 0x30u);  /* 007a0677 LEA EDX,dword ptr [ESI + 0x30] */
    wr32(c->r[2], (uint32_t)(c->r[0]));  /* 007a067a MOV dword ptr [EDX],EAX */
    c->r[1] = rd32(0xb482d4u);  /* 007a067c MOV ECX,dword ptr [0xb482d4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[1]));  /* 007a0682 MOV dword ptr [EDX + 0x4],ECX */
    c->r[0] = rd32(0xb482d8u);  /* 007a0685 MOV EAX,dword ptr [0xb482d8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[0]));  /* 007a068a MOV dword ptr [EDX + 0x8],EAX */
    {   /* 007a068d XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x20u), (uint32_t)(c->r[0]));  /* 007a068f MOV dword ptr [ESI + 0x20],EAX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 007a0692 MOV dword ptr [ESI + 0x18],EAX */
    c->r[0] = c->r[6];  /* 007a0695 MOV EAX,ESI */
    {   /* 007a0697 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007a0698 RET */
}
__attribute__((noinline)) void fn_007a06a0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xb4bbbcu;  /* 007a06a0 MOV EAX,0xb4bbbc */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007a06a5 RET */
}
__attribute__((noinline)) void fn_007a06b0(X86 *RECOMP_CTX c) {
    {   /* 007a06b0 SUB ESP,0xc */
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
    c->r[2] = (uint32_t)(rd16((c->r[4] + 0x14u)));  /* 007a06b3 MOVZX EDX,word ptr [ESP + 0x14] */
    fpush(c, (double)rdf32((c->r[1] + 0x30u)));  /* 007a06b8 FLD float ptr [ECX + 0x30] */
    c->r[0] = c->r[2];  /* 007a06bb MOV EAX,EDX */
    c->r[0] = imul2_32_f(c, c->r[0], 0x1cu);  /* 007a06bd IMUL EAX,EAX,0x1c */
    {   /* 007a06c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 007a06c1 MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 007a06c5 ADD EAX,dword ptr [ESI + 0x5c] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0x5cu));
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
    {   /* 007a06c8 FADD float ptr [EAX] */
        double v_ = (double)rdf32(c->r[0]);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007a06ca FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007a06d2 FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[1] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007a06db FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = (c->r[2] + c->r[2] * 2u);  /* 007a06de LEA EAX,dword ptr [EDX + EDX*0x2] */
    fpush(c, (double)rdf32((c->r[1] + 0x18u)));  /* 007a06e1 FLD float ptr [ECX + 0x18] */
    fpush_st(c, 0);  /* 007a06e4 FLD ST0 */
    {   /* 007a06e6 FMUL float ptr [ECX + 0x30] */
        double v_ = (double)rdf32((c->r[1] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    fpush_st(c, 1);  /* 007a06e9 FLD ST1 */
    {   /* 007a06eb FMUL float ptr [ECX + 0x34] */
        double v_ = (double)rdf32((c->r[1] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007a06ee FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 007a06f2 FXCH ST0,ST1 */
    {   /* 007a06f4 FMUL float ptr [ECX + 0x38] */
        double v_ = (double)rdf32((c->r[1] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    c->r[1] = rd32((c->r[6] + 0x1cu));  /* 007a06f7 MOV ECX,dword ptr [ESI + 0x1c] */
    c->r[0] = (c->r[1] + c->r[0] * 4u);  /* 007a06fa LEA EAX,dword ptr [ECX + EAX*0x4] */
    {   /* 007a06fd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007a06fe FSTP float ptr [ESP + 0x8] */
        wrf32((c->r[4] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(c->r[0]));  /* 007a0702 FLD float ptr [EAX] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 1)));  /* 007a0704 FSUB ST1 */
    {   /* 007a0706 FSTP float ptr [EAX] */
        wrf32(c->r[0], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 007a0708 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[0] + 0x4u)));  /* 007a070a FLD float ptr [EAX + 0x4] */
    {   /* 007a070d FSUB float ptr [ESP + 0x4] */
        double v_ = (double)rdf32((c->r[4] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007a0711 FSTP float ptr [EAX + 0x4] */
        wrf32((c->r[0] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[0] + 0x8u)));  /* 007a0714 FLD float ptr [EAX + 0x8] */
    {   /* 007a0717 FSUB float ptr [ESP + 0x8] */
        double v_ = (double)rdf32((c->r[4] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007a071b FSTP float ptr [EAX + 0x8] */
        wrf32((c->r[0] + 0x8u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007a071e ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007a0721 RET 0x8 */
}
__attribute__((noinline)) void fn_007a0730(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb482d0u);  /* 007a0730 MOV EAX,dword ptr [0xb482d0] */
    {   /* 007a0735 ADD ECX,0x24 */
        uint32_t a_ = c->r[1], b_ = 0x24u;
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
    wr32(c->r[1], (uint32_t)(c->r[0]));  /* 007a0738 MOV dword ptr [ECX],EAX */
    c->r[2] = rd32(0xb482d4u);  /* 007a073a MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007a0740 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32(0xb482d8u);  /* 007a0743 MOV EAX,dword ptr [0xb482d8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 007a0748 MOV dword ptr [ECX + 0x8],EAX */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007a074b RET */
}
__attribute__((noinline)) void fn_007a0750(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 007a0750 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 007a0754 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0755 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007a0756 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007a075a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a075b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007a075c MOV ESI,ECX */
    {   /* 007a075e CALL 0x7a6c60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0763u);
        recomp_call(c, 0x7a6c60u);
    }
    c->eip = 0x7a075eu; recomp_jump(c, 0x7a0763u); return;
}
__attribute__((noinline)) void fn_007a0763(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 007a0763 MOV ECX,dword ptr [ESI + 0x20] */
    wr32((c->r[7] + 0x20u), (uint32_t)(c->r[1]));  /* 007a0766 MOV dword ptr [EDI + 0x20],ECX */
    {   /* 007a0769 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007a076a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007a076b RET 0x8 */
}
__attribute__((noinline)) void fn_007a0770(X86 *RECOMP_CTX c) {
    {   /* 007a0770 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0772 PUSH 0x98c84b */
        uint32_t v_ = 0x98c84bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007a0777 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007a077d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007a077e MOV dword ptr FS:[0x0],ESP */
    {   /* 007a0785 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0786 PUSH 0x3c */
        uint32_t v_ = 0x3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0788 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a078du);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7a0788u; recomp_jump(c, 0x7a078du); return;
}
__attribute__((noinline)) void fn_007a078d(X86 *RECOMP_CTX c) {
    {   /* 007a078d ADD ESP,0x4 */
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
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 007a0790 MOV dword ptr [ESP],EAX */
    {   /* 007a0793 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(0x0u));  /* 007a0795 MOV dword ptr [ESP + 0xc],0x0 */
    if (c->eflags_zf) { c->eip = 0x7a079du; recomp_jump(c, 0x7a07b5u); return; }  /* 007a079d JE 0x7a07b5 */
    c->eip = 0x7a079du; recomp_jump(c, 0x7a079fu); return;
}
__attribute__((noinline)) void fn_007a079f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 007a079f MOV ECX,EAX */
    {   /* 007a07a1 CALL 0x7a0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a07a6u);
        recomp_call(c, 0x7a0640u);
    }
    c->eip = 0x7a07a1u; recomp_jump(c, 0x7a07a6u); return;
}
__attribute__((noinline)) void fn_007a07a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 007a07a6 MOV ECX,dword ptr [ESP + 0x4] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007a07aa MOV dword ptr FS:[0x0],ECX */
    {   /* 007a07b1 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007a07b4 RET */
}
__attribute__((noinline)) void fn_007a07b5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 007a07b5 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 007a07b9 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007a07bb MOV dword ptr FS:[0x0],ECX */
    {   /* 007a07c2 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 007a07c5 RET */
}
__attribute__((noinline)) void fn_007a07d0(X86 *RECOMP_CTX c) {
    {   /* 007a07d0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a07d1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007a07d2 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007a07d6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007a07d7 MOV ESI,ECX */
    {   /* 007a07d9 CALL 0x7a6cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a07deu);
        recomp_call(c, 0x7a6cb0u);
    }
    c->eip = 0x7a07d9u; recomp_jump(c, 0x7a07deu); return;
}
__attribute__((noinline)) void fn_007a07de(X86 *RECOMP_CTX c) {
    {   /* 007a07de TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a07e0u; recomp_jump(c, 0x7a07fau); return; }  /* 007a07e0 JE 0x7a07fa */
    c->eip = 0x7a07e0u; recomp_jump(c, 0x7a07e2u); return;
}
__attribute__((noinline)) void fn_007a07e2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x20u)));  /* 007a07e2 FLD float ptr [ESI + 0x20] */
    fpush(c, (double)rdf32((c->r[7] + 0x20u)));  /* 007a07e5 FLD float ptr [EDI + 0x20] */
    {   /* 007a07e8 FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007a07ea FNSTSW AX */
    {   /* 007a07ec TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x7a07efu; recomp_jump(c, 0x7a07f8u); return; }  /* 007a07ef JP 0x7a07f8 */
    c->eip = 0x7a07efu; recomp_jump(c, 0x7a07f1u); return;
}
__attribute__((noinline)) void fn_007a07f1(X86 *RECOMP_CTX c) {
    {   /* 007a07f1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 007a07f2 MOV AL,0x1 */
    {   /* 007a07f4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a07f5 RET 0x4 */
}
__attribute__((noinline)) void fn_007a07f8(X86 *RECOMP_CTX c) {
    {   /* 007a07f8 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x7a07f8u; recomp_jump(c, 0x7a07fau); return;
}
__attribute__((noinline)) void fn_007a07fa(X86 *RECOMP_CTX c) {
    {   /* 007a07fa POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007a07fb POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a07fc RET 0x4 */
}
__attribute__((noinline)) void fn_007a0800(X86 *RECOMP_CTX c) {
    {   /* 007a0800 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007a0801 MOV ESI,ECX */
    {   /* 007a0803 CALL 0x761e60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0808u);
        recomp_call(c, 0x761e60u);
    }
    c->eip = 0x7a0803u; recomp_jump(c, 0x7a0808u); return;
}
__attribute__((noinline)) void fn_007a0808(X86 *RECOMP_CTX c) {
    {   /* 007a0808 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a080du; recomp_jump(c, 0x7a0818u); return; }  /* 007a080d JE 0x7a0818 */
    c->eip = 0x7a080du; recomp_jump(c, 0x7a080fu); return;
}
__attribute__((noinline)) void fn_007a080f(X86 *RECOMP_CTX c) {
    {   /* 007a080f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0810 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0815u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x7a0810u; recomp_jump(c, 0x7a0815u); return;
}
__attribute__((noinline)) void fn_007a0815(X86 *RECOMP_CTX c) {
    {   /* 007a0815 ADD ESP,0x4 */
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
    c->eip = 0x7a0815u; recomp_jump(c, 0x7a0818u); return;
}
__attribute__((noinline)) void fn_007a0818(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 007a0818 MOV EAX,ESI */
    {   /* 007a081a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a081b RET 0x4 */
}
__attribute__((noinline)) void fn_007a0820(X86 *RECOMP_CTX c) {
    {   /* 007a0820 SUB ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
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
    {   /* 007a0823 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x38u));  /* 007a0824 MOV EBP,dword ptr [ESP + 0x38] */
    {   /* 007a0828 CMP word ptr [EBP + 0x48],0x0 */
        uint32_t ad_ = (c->r[5] + 0x48u);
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
    {   /* 007a082d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007a082e MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x7a0830u; recomp_jump(c, 0x7a09d9u); return; }  /* 007a0830 JE 0x7a09d9 */
    c->eip = 0x7a0830u; recomp_jump(c, 0x7a0836u); return;
}
__attribute__((noinline)) void fn_007a0836(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x10u));  /* 007a0836 MOV EAX,dword ptr [ESI + 0x10] */
    {   /* 007a0839 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[0] + 0x104u));  /* 007a083a MOV EBX,dword ptr [EAX + 0x104] */
    {   /* 007a0840 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x7a0842u; recomp_jump(c, 0x7a0852u); return; }  /* 007a0842 JNE 0x7a0852 */
    c->eip = 0x7a0842u; recomp_jump(c, 0x7a0844u); return;
}
__attribute__((noinline)) void fn_007a0844(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 007a0844 MOV EDX,dword ptr [ESI] */
    {   /* 007a0846 CALL dword ptr [EDX + 0x54] */
        uint32_t t_ = rd32((c->r[2] + 0x54u));
        c->r[4] -= 4; wr32(c->r[4], 0x7a0849u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x7a0846u; recomp_jump(c, 0x7a0849u); return;
}
__attribute__((noinline)) void fn_007a0849(X86 *RECOMP_CTX c) {
    {   /* 007a0849 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 007a084a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007a084b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007a084c ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007a084f RET 0x8 */
}
__attribute__((noinline)) void fn_007a0852(X86 *RECOMP_CTX c) {
    {   /* 007a0852 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x24u);  /* 007a0853 LEA EDI,dword ptr [ESI + 0x24] */
    {   /* 007a0856 PUSH 0xb482d0 */
        uint32_t v_ = 0xb482d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007a085b MOV ECX,EDI */
    {   /* 007a085d CALL 0x538ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0862u);
        recomp_call(c, 0x538ec0u);
    }
    c->eip = 0x7a085du; recomp_jump(c, 0x7a0862u); return;
}
__attribute__((noinline)) void fn_007a0862(X86 *RECOMP_CTX c) {
    {   /* 007a0862 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a0864u; recomp_jump(c, 0x7a08a2u); return; }  /* 007a0864 JE 0x7a08a2 */
    c->eip = 0x7a0864u; recomp_jump(c, 0x7a0866u); return;
}
__attribute__((noinline)) void fn_007a0866(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xb482d0u);  /* 007a0866 MOV ECX,dword ptr [0xb482d0] */
    c->r[0] = (c->r[6] + 0x30u);  /* 007a086c LEA EAX,dword ptr [ESI + 0x30] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 007a086f MOV dword ptr [EAX],ECX */
    c->r[2] = rd32(0xb482d4u);  /* 007a0871 MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 007a0877 MOV dword ptr [EAX + 0x4],EDX */
    c->r[1] = rd32(0xb482d8u);  /* 007a087a MOV ECX,dword ptr [0xb482d8] */
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 007a0880 MOV EDX,dword ptr [ESP + 0x40] */
    wr32((c->r[0] + 0x8u), (uint32_t)(c->r[1]));  /* 007a0884 MOV dword ptr [EAX + 0x8],ECX */
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[2]));  /* 007a0887 MOV dword ptr [ESI + 0x1c],EDX */
    c->r[0] = (c->r[3] + 0x170u);  /* 007a088a LEA EAX,dword ptr [EBX + 0x170] */
    c->r[2] = rd32(c->r[0]);  /* 007a0890 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[7];  /* 007a0892 MOV ECX,EDI */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 007a0894 MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 007a0896 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 007a0899 MOV dword ptr [ECX + 0x4],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 007a089c MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 007a089f MOV dword ptr [ECX + 0x8],EAX */
    c->eip = 0x7a089fu; recomp_jump(c, 0x7a08a2u); return;
}
__attribute__((noinline)) void fn_007a08a2(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x40u)));  /* 007a08a2 FLD float ptr [ESP + 0x40] */
    c->r[5] = (uint32_t)(rd16((c->r[5] + 0x48u)));  /* 007a08a6 MOVZX EBP,word ptr [EBP + 0x48] */
    {   /* 007a08aa FSUB float ptr [ESI + 0x1c] */
        double v_ = (double)rdf32((c->r[6] + 0x1cu));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007a08ad ADD EBX,0x170 */
        uint32_t a_ = c->r[3], b_ = 0x170u;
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
    c->r[1] = c->r[3];  /* 007a08b3 MOV ECX,EBX */
    c->r[3] = rd32(c->r[1]);  /* 007a08b5 MOV EBX,dword ptr [ECX] */
    c->r[2] = rd32((c->r[1] + 0x4u));  /* 007a08b7 MOV EDX,dword ptr [ECX + 0x4] */
    {   /* 007a08ba FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 007a08be FLD float ptr [0xa60f94] */
    c->r[0] = rd32((c->r[1] + 0x8u));  /* 007a08c4 MOV EAX,dword ptr [ECX + 0x8] */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 007a08c7 FLD float ptr [ESP + 0x14] */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 007a08cb MOV dword ptr [ESP + 0x2c],EAX */
    {   /* 007a08cf FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 007a08d1 MOV dword ptr [ESP + 0x24],EBX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 007a08d5 MOV dword ptr [ESP + 0x28],EDX */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 007a08d9 FNSTSW AX */
    {   /* 007a08db TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x7a08deu; recomp_jump(c, 0x7a09b9u); return; }  /* 007a08de JNP 0x7a09b9 */
    c->eip = 0x7a08deu; recomp_jump(c, 0x7a08e4u); return;
}
__attribute__((noinline)) void fn_007a08e4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 007a08e4 FLD float ptr [ESP + 0x24] */
    c->r[1] = rd32((c->r[6] + 0x20u));  /* 007a08e8 MOV ECX,dword ptr [ESI + 0x20] */
    {   /* 007a08eb FSUB float ptr [EDI] */
        double v_ = (double)rdf32(c->r[7]);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 007a08ed MOV dword ptr [ESP + 0x10],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x28u)));  /* 007a08f1 FLD float ptr [ESP + 0x28] */
    {   /* 007a08f5 PUSH 0xb482d0 */
        uint32_t v_ = 0xb482d0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a08fa FSUB float ptr [EDI + 0x4] */
        double v_ = (double)rdf32((c->r[7] + 0x4u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    c->r[1] = (c->r[4] + 0x34u);  /* 007a08fd LEA ECX,dword ptr [ESP + 0x34] */
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 007a0901 FLD float ptr [ESP + 0x30] */
    {   /* 007a0905 FSUB float ptr [EDI + 0x8] */
        double v_ = (double)rdf32((c->r[7] + 0x8u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007a0908 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 1);  /* 007a090c FXCH ST0,ST1 */
    {   /* 007a090e FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    {   /* 007a0912 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007a0916 FMUL float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, ST(c, 0) * v_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x3cu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[4] + 0x14u));
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 007a0922 FLD float ptr [0x9eb4e0] */
    {   /* 007a0928 FDIV float ptr [ESP + 0x18] */
        double v_ = (double)rdf32((c->r[4] + 0x18u));
        fset(c, 0, fx87(c, fdivz(c, ST(c, 0), v_)));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 007a092c FLD float ptr [ESP + 0x1c] */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007a0930 FMUL ST1 */
    {   /* 007a0932 FSTP float ptr [ESP + 0x1c] */
        wrf32((c->r[4] + 0x1cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fxch(c, 2);  /* 007a0936 FXCH ST0,ST2 */
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 2)));  /* 007a0938 FMUL ST2 */
    {   /* 007a093a FSTP float ptr [ESP + 0x20] */
        wrf32((c->r[4] + 0x20u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) * ST(c, 1)));  /* 007a093e FMUL ST1 */
    {   /* 007a0940 FSTP float ptr [ESP + 0x24] */
        wrf32((c->r[4] + 0x24u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fdrop(c);  /* 007a0944 FSTP ST0 */
    fpush(c, (double)rdf32((c->r[4] + 0x1cu)));  /* 007a0946 FLD float ptr [ESP + 0x1c] */
    {   /* 007a094a FSUB float ptr [ESI + 0x30] */
        double v_ = (double)rdf32((c->r[6] + 0x30u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007a094d FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x20u)));  /* 007a0951 FLD float ptr [ESP + 0x20] */
    {   /* 007a0955 FSUB float ptr [ESI + 0x34] */
        double v_ = (double)rdf32((c->r[6] + 0x34u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007a0958 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32((c->r[4] + 0x24u)));  /* 007a095c FLD float ptr [ESP + 0x24] */
    {   /* 007a0960 FSUB float ptr [ESI + 0x38] */
        double v_ = (double)rdf32((c->r[6] + 0x38u));
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 007a0963 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 007a0967 CALL 0x42a1c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a096cu);
        recomp_call(c, 0x42a1c0u);
    }
    c->eip = 0x7a0967u; recomp_jump(c, 0x7a096cu); return;
}
__attribute__((noinline)) void fn_007a096c(X86 *RECOMP_CTX c) {
    {   /* 007a096c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x7a096eu; recomp_jump(c, 0x7a09a4u); return; }  /* 007a096e JE 0x7a09a4 */
    c->eip = 0x7a096eu; recomp_jump(c, 0x7a0970u); return;
}
__attribute__((noinline)) void fn_007a0970(X86 *RECOMP_CTX c) {
    {   /* 007a0970 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32((c->r[4] + 0x44u));  /* 007a0972 MOV EDX,dword ptr [ESP + 0x44] */
    c->r[0] = rd32((c->r[2] + 0x5cu));  /* 007a0976 MOV EAX,dword ptr [EDX + 0x5c] */
    if (c->eflags_zf) { c->eip = 0x7a0979u; recomp_jump(c, 0x7a09a4u); return; }  /* 007a0979 JE 0x7a09a4 */
    c->eip = 0x7a0979u; recomp_jump(c, 0x7a097bu); return;
}
__attribute__((noinline)) void fn_007a097b(X86 *RECOMP_CTX c) {
    c->eip = 0x7a097bu; recomp_jump(c, 0x7a0980u); return;  /* 007a097b JMP 0x7a0980 */
}
__attribute__((noinline)) void fn_007a0980(X86 *RECOMP_CTX c) {
L_007a0980: ;
    fpush(c, (double)rdf32((c->r[4] + 0x30u)));  /* 007a0980 FLD float ptr [ESP + 0x30] */
    {   /* 007a0984 ADD EAX,0x1c */
        uint32_t a_ = c->r[0], b_ = 0x1cu;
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
    {   /* 007a0987 DEC EBP */
        uint32_t a_ = c->r[5], b_ = 1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007a0988 FADD float ptr [EAX + -0x1c] */
        double v_ = (double)rdf32((c->r[0] + 0xffffffe4u));
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    {   /* 007a098b FSTP float ptr [EAX + -0x1c] */
        wrf32((c->r[0] + 0xffffffe4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x34u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xffffffe8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007a0995 FSTP float ptr [EAX + -0x18] */
        wrf32((c->r[0] + 0xffffffe8u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x38u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0xffffffecu));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 007a099f FSTP float ptr [EAX + -0x14] */
        wrf32((c->r[0] + 0xffffffecu), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x007a0980u); }  /* 007a09a2 JNE 0x7a0980 */
    c->eip = 0x7a09a2u; recomp_jump(c, 0x7a09a4u); return;
}
__attribute__((noinline)) void fn_007a09a4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 007a09a4 MOV EAX,dword ptr [ESP + 0x18] */
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 007a09a8 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 007a09ac MOV EDX,dword ptr [ESP + 0x20] */
    wr32((c->r[6] + 0x30u), (uint32_t)(c->r[0]));  /* 007a09b0 MOV dword ptr [ESI + 0x30],EAX */
    wr32((c->r[6] + 0x34u), (uint32_t)(c->r[1]));  /* 007a09b3 MOV dword ptr [ESI + 0x34],ECX */
    wr32((c->r[6] + 0x38u), (uint32_t)(c->r[2]));  /* 007a09b6 MOV dword ptr [ESI + 0x38],EDX */
    c->eip = 0x7a09b6u; recomp_jump(c, 0x7a09b9u); return;
}
__attribute__((noinline)) void fn_007a09b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 007a09b9 MOV EAX,dword ptr [ESP + 0x14] */
    c->r[2] = rd32((c->r[4] + 0x28u));  /* 007a09bd MOV EDX,dword ptr [ESP + 0x28] */
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 007a09c1 MOV ECX,dword ptr [ESP + 0x40] */
    wr32(c->r[7], (uint32_t)(c->r[3]));  /* 007a09c5 MOV dword ptr [EDI],EBX */
    wr32((c->r[6] + 0x18u), (uint32_t)(c->r[0]));  /* 007a09c7 MOV dword ptr [ESI + 0x18],EAX */
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 007a09ca MOV EAX,dword ptr [ESP + 0x2c] */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[2]));  /* 007a09ce MOV dword ptr [EDI + 0x4],EDX */
    wr32((c->r[7] + 0x8u), (uint32_t)(c->r[0]));  /* 007a09d1 MOV dword ptr [EDI + 0x8],EAX */
    {   /* 007a09d4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x1cu), (uint32_t)(c->r[1]));  /* 007a09d5 MOV dword ptr [ESI + 0x1c],ECX */
    {   /* 007a09d8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x7a09d8u; recomp_jump(c, 0x7a09d9u); return;
}
__attribute__((noinline)) void fn_007a09d9(X86 *RECOMP_CTX c) {
    {   /* 007a09d9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007a09da POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 007a09db ADD ESP,0x2c */
        uint32_t a_ = c->r[4], b_ = 0x2cu;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 007a09de RET 0x8 */
}
__attribute__((noinline)) void fn_007a09f0(X86 *RECOMP_CTX c) {
    {   /* 007a09f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a09f2 PUSH 0x98c84b */
        uint32_t v_ = 0x98c84bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 007a09f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 007a09fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 007a09fe MOV dword ptr FS:[0x0],ESP */
    {   /* 007a0a05 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0a06 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0a07 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0a08 PUSH 0x3c */
        uint32_t v_ = 0x3cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 007a0a0a MOV EDI,ECX */
    {   /* 007a0a0c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0a11u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x7a0a0cu; recomp_jump(c, 0x7a0a11u); return;
}
__attribute__((noinline)) void fn_007a0a11(X86 *RECOMP_CTX c) {
    {   /* 007a0a11 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 007a0a14 MOV dword ptr [ESP + 0x8],EAX */
    {   /* 007a0a18 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 007a0a1a CMP EAX,ESI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[6]));  /* 007a0a1c MOV dword ptr [ESP + 0x14],ESI */
    if (c->eflags_zf) { c->eip = 0x7a0a20u; recomp_jump(c, 0x7a0a2bu); return; }  /* 007a0a20 JE 0x7a0a2b */
    c->eip = 0x7a0a20u; recomp_jump(c, 0x7a0a22u); return;
}
__attribute__((noinline)) void fn_007a0a22(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 007a0a22 MOV ECX,EAX */
    {   /* 007a0a24 CALL 0x7a0640 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0a29u);
        recomp_call(c, 0x7a0640u);
    }
    c->eip = 0x7a0a24u; recomp_jump(c, 0x7a0a29u); return;
}
__attribute__((noinline)) void fn_007a0a29(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 007a0a29 MOV ESI,EAX */
    c->eip = 0x7a0a29u; recomp_jump(c, 0x7a0a2bu); return;
}
__attribute__((noinline)) void fn_007a0a2b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 007a0a2b MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 007a0a2f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0a30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 007a0a31 MOV ECX,EDI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 007a0a33 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 007a0a3b CALL 0x7a0750 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0a40u);
        recomp_call(c, 0x7a0750u);
    }
    c->eip = 0x7a0a3bu; recomp_jump(c, 0x7a0a40u); return;
}
__attribute__((noinline)) void fn_007a0a40(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 007a0a40 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 007a0a44 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 007a0a45 MOV EAX,ESI */
    {   /* 007a0a47 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 007a0a48 MOV dword ptr FS:[0x0],ECX */
    {   /* 007a0a4f ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a0a52 RET 0x4 */
}
__attribute__((noinline)) void fn_007a0a60(X86 *RECOMP_CTX c) {
    {   /* 007a0a60 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0a61 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007a0a62 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007a0a66 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007a0a67 MOV ESI,ECX */
    {   /* 007a0a69 CALL 0x7a6db0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0a6eu);
        recomp_call(c, 0x7a6db0u);
    }
    c->eip = 0x7a0a69u; recomp_jump(c, 0x7a0a6eu); return;
}
__attribute__((noinline)) void fn_007a0a6e(X86 *RECOMP_CTX c) {
    {   /* 007a0a6e ADD ESI,0x20 */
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
    {   /* 007a0a71 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0a72 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0a73 CALL 0x6a7910 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0a78u);
        recomp_call(c, 0x6a7910u);
    }
    c->eip = 0x7a0a73u; recomp_jump(c, 0x7a0a78u); return;
}
__attribute__((noinline)) void fn_007a0a78(X86 *RECOMP_CTX c) {
    {   /* 007a0a78 ADD ESP,0x8 */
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
    {   /* 007a0a7b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007a0a7c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a0a7d RET 0x4 */
}
__attribute__((noinline)) void fn_007a0a80(X86 *RECOMP_CTX c) {
    {   /* 007a0a80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0a81 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0xcu));  /* 007a0a82 MOV EDI,dword ptr [ESP + 0xc] */
    {   /* 007a0a86 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 007a0a87 MOV ESI,ECX */
    {   /* 007a0a89 CALL 0x7a6e30 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0a8eu);
        recomp_call(c, 0x7a6e30u);
    }
    c->eip = 0x7a0a89u; recomp_jump(c, 0x7a0a8eu); return;
}
__attribute__((noinline)) void fn_007a0a8e(X86 *RECOMP_CTX c) {
    {   /* 007a0a8e ADD ESI,0x20 */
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
    {   /* 007a0a91 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0a92 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0a93 CALL 0x773810 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0a98u);
        recomp_call(c, 0x773810u);
    }
    c->eip = 0x7a0a93u; recomp_jump(c, 0x7a0a98u); return;
}
__attribute__((noinline)) void fn_007a0a98(X86 *RECOMP_CTX c) {
    {   /* 007a0a98 ADD ESP,0x8 */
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
    {   /* 007a0a9b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007a0a9c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a0a9d RET 0x4 */
}
__attribute__((noinline)) void fn_007a0aa0(X86 *RECOMP_CTX c) {
    {   /* 007a0aa0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0aa1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0xcu));  /* 007a0aa2 MOV ESI,dword ptr [ESP + 0xc] */
    {   /* 007a0aa6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0aa7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[1];  /* 007a0aa8 MOV EBX,ECX */
    {   /* 007a0aaa CALL 0x7a6eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0aafu);
        recomp_call(c, 0x7a6eb0u);
    }
    c->eip = 0x7a0aaau; recomp_jump(c, 0x7a0aafu); return;
}
__attribute__((noinline)) void fn_007a0aaf(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xb4bbbcu);  /* 007a0aaf MOV EAX,dword ptr [0xb4bbbc] */
    {   /* 007a0ab4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0ab5 CALL 0x70c080 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0abau);
        recomp_call(c, 0x70c080u);
    }
    c->eip = 0x7a0ab5u; recomp_jump(c, 0x7a0abau); return;
}
__attribute__((noinline)) void fn_007a0aba(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007a0aba MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[1] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007a0abe MOVZX ECX,word ptr [ESI + 0x8] */
    {   /* 007a0ac2 ADD ESP,0x4 */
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
    {   /* 007a0ac5 CMP EDI,ECX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007a0ac7 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x7a0acbu; recomp_jump(c, 0x7a0adbu); return; }  /* 007a0acb JB 0x7a0adb */
    c->eip = 0x7a0acbu; recomp_jump(c, 0x7a0acdu); return;
}
__attribute__((noinline)) void fn_007a0acd(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007a0acd MOVZX EDX,word ptr [ESI + 0xe] */
    {   /* 007a0ad1 ADD EDX,EDI */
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
    {   /* 007a0ad3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a0ad4 MOV ECX,ESI */
    {   /* 007a0ad6 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0adbu);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7a0ad6u; recomp_jump(c, 0x7a0adbu); return;
}
__attribute__((noinline)) void fn_007a0adb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x10u);  /* 007a0adb LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 007a0adf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0ae0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a0ae1 MOV ECX,ESI */
    {   /* 007a0ae3 CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0ae8u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7a0ae3u; recomp_jump(c, 0x7a0ae8u); return;
}
__attribute__((noinline)) void fn_007a0ae8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + 0x20u));  /* 007a0ae8 MOV ECX,dword ptr [EBX + 0x20] */
    {   /* 007a0aeb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0aec PUSH 0xa3e0f4 */
        uint32_t v_ = 0xa3e0f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0af1 CALL 0x70c2a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0af6u);
        recomp_call(c, 0x70c2a0u);
    }
    c->eip = 0x7a0af1u; recomp_jump(c, 0x7a0af6u); return;
}
__attribute__((noinline)) void fn_007a0af6(X86 *RECOMP_CTX c) {
    c->r[7] = (uint32_t)(rd16((c->r[6] + 0xau)));  /* 007a0af6 MOVZX EDI,word ptr [ESI + 0xa] */
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x8u)));  /* 007a0afa MOVZX EDX,word ptr [ESI + 0x8] */
    {   /* 007a0afe ADD ESP,0x8 */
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
    {   /* 007a0b01 CMP EDI,EDX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 007a0b03 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_cf) { c->eip = 0x7a0b07u; recomp_jump(c, 0x7a0b17u); return; }  /* 007a0b07 JB 0x7a0b17 */
    c->eip = 0x7a0b07u; recomp_jump(c, 0x7a0b09u); return;
}
__attribute__((noinline)) void fn_007a0b09(X86 *RECOMP_CTX c) {
    c->r[0] = (uint32_t)(rd16((c->r[6] + 0xeu)));  /* 007a0b09 MOVZX EAX,word ptr [ESI + 0xe] */
    {   /* 007a0b0d ADD EAX,EDI */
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
    {   /* 007a0b0f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a0b10 MOV ECX,ESI */
    {   /* 007a0b12 CALL 0x404f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0b17u);
        recomp_call(c, 0x404f60u);
    }
    c->eip = 0x7a0b12u; recomp_jump(c, 0x7a0b17u); return;
}
__attribute__((noinline)) void fn_007a0b17(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x10u);  /* 007a0b17 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 007a0b1b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 007a0b1c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 007a0b1d MOV ECX,ESI */
    {   /* 007a0b1f CALL 0x70d8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x7a0b24u);
        recomp_call(c, 0x70d8e0u);
    }
    c->eip = 0x7a0b1fu; recomp_jump(c, 0x7a0b24u); return;
}
__attribute__((noinline)) void fn_007a0b24(X86 *RECOMP_CTX c) {
    {   /* 007a0b24 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 007a0b25 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 007a0b26 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 007a0b27 RET 0x4 */
}
bool unit_007a0000(X86* c, uint32_t va) {
    switch (va) {
    case 0x7a0000: fn_007a0000(c); return true;
    case 0x7a0010: fn_007a0010(c); return true;
    case 0x7a0024: fn_007a0024(c); return true;
    case 0x7a002c: fn_007a002c(c); return true;
    case 0x7a0037: fn_007a0037(c); return true;
    case 0x7a0047: fn_007a0047(c); return true;
    case 0x7a004b: fn_007a004b(c); return true;
    case 0x7a0060: fn_007a0060(c); return true;
    case 0x7a0086: fn_007a0086(c); return true;
    case 0x7a0093: fn_007a0093(c); return true;
    case 0x7a009b: fn_007a009b(c); return true;
    case 0x7a00b4: fn_007a00b4(c); return true;
    case 0x7a00c0: fn_007a00c0(c); return true;
    case 0x7a00d9: fn_007a00d9(c); return true;
    case 0x7a00dd: fn_007a00dd(c); return true;
    case 0x7a00f2: fn_007a00f2(c); return true;
    case 0x7a00fc: fn_007a00fc(c); return true;
    case 0x7a0111: fn_007a0111(c); return true;
    case 0x7a011d: fn_007a011d(c); return true;
    case 0x7a0127: fn_007a0127(c); return true;
    case 0x7a012b: fn_007a012b(c); return true;
    case 0x7a012d: fn_007a012d(c); return true;
    case 0x7a013a: fn_007a013a(c); return true;
    case 0x7a0142: fn_007a0142(c); return true;
    case 0x7a014e: fn_007a014e(c); return true;
    case 0x7a0152: fn_007a0152(c); return true;
    case 0x7a0156: fn_007a0156(c); return true;
    case 0x7a015e: fn_007a015e(c); return true;
    case 0x7a0166: fn_007a0166(c); return true;
    case 0x7a0167: fn_007a0167(c); return true;
    case 0x7a0171: fn_007a0171(c); return true;
    case 0x7a0179: fn_007a0179(c); return true;
    case 0x7a017a: fn_007a017a(c); return true;
    case 0x7a0190: fn_007a0190(c); return true;
    case 0x7a01ad: fn_007a01ad(c); return true;
    case 0x7a01bf: fn_007a01bf(c); return true;
    case 0x7a01c6: fn_007a01c6(c); return true;
    case 0x7a01d5: fn_007a01d5(c); return true;
    case 0x7a01f0: fn_007a01f0(c); return true;
    case 0x7a01fd: fn_007a01fd(c); return true;
    case 0x7a0202: fn_007a0202(c); return true;
    case 0x7a0216: fn_007a0216(c); return true;
    case 0x7a021c: fn_007a021c(c); return true;
    case 0x7a0229: fn_007a0229(c); return true;
    case 0x7a022d: fn_007a022d(c); return true;
    case 0x7a022e: fn_007a022e(c); return true;
    case 0x7a0236: fn_007a0236(c); return true;
    case 0x7a0238: fn_007a0238(c); return true;
    case 0x7a024c: fn_007a024c(c); return true;
    case 0x7a0251: fn_007a0251(c); return true;
    case 0x7a0257: fn_007a0257(c); return true;
    case 0x7a025c: fn_007a025c(c); return true;
    case 0x7a0270: fn_007a0270(c); return true;
    case 0x7a0278: fn_007a0278(c); return true;
    case 0x7a027f: fn_007a027f(c); return true;
    case 0x7a0285: fn_007a0285(c); return true;
    case 0x7a0288: fn_007a0288(c); return true;
    case 0x7a0290: fn_007a0290(c); return true;
    case 0x7a02c3: fn_007a02c3(c); return true;
    case 0x7a02d8: fn_007a02d8(c); return true;
    case 0x7a02de: fn_007a02de(c); return true;
    case 0x7a02e2: fn_007a02e2(c); return true;
    case 0x7a02f1: fn_007a02f1(c); return true;
    case 0x7a0310: fn_007a0310(c); return true;
    case 0x7a031f: fn_007a031f(c); return true;
    case 0x7a0330: fn_007a0330(c); return true;
    case 0x7a0351: fn_007a0351(c); return true;
    case 0x7a0362: fn_007a0362(c); return true;
    case 0x7a0369: fn_007a0369(c); return true;
    case 0x7a036b: fn_007a036b(c); return true;
    case 0x7a0380: fn_007a0380(c); return true;
    case 0x7a03a0: fn_007a03a0(c); return true;
    case 0x7a03b5: fn_007a03b5(c); return true;
    case 0x7a03c0: fn_007a03c0(c); return true;
    case 0x7a03d3: fn_007a03d3(c); return true;
    case 0x7a03e1: fn_007a03e1(c); return true;
    case 0x7a03ee: fn_007a03ee(c); return true;
    case 0x7a03fe: fn_007a03fe(c); return true;
    case 0x7a040e: fn_007a040e(c); return true;
    case 0x7a041c: fn_007a041c(c); return true;
    case 0x7a0429: fn_007a0429(c); return true;
    case 0x7a0435: fn_007a0435(c); return true;
    case 0x7a0441: fn_007a0441(c); return true;
    case 0x7a044f: fn_007a044f(c); return true;
    case 0x7a0460: fn_007a0460(c); return true;
    case 0x7a046e: fn_007a046e(c); return true;
    case 0x7a0476: fn_007a0476(c); return true;
    case 0x7a0481: fn_007a0481(c); return true;
    case 0x7a0487: fn_007a0487(c); return true;
    case 0x7a048b: fn_007a048b(c); return true;
    case 0x7a0494: fn_007a0494(c); return true;
    case 0x7a049a: fn_007a049a(c); return true;
    case 0x7a04a3: fn_007a04a3(c); return true;
    case 0x7a04a7: fn_007a04a7(c); return true;
    case 0x7a04b1: fn_007a04b1(c); return true;
    case 0x7a04b5: fn_007a04b5(c); return true;
    case 0x7a04c0: fn_007a04c0(c); return true;
    case 0x7a04e7: fn_007a04e7(c); return true;
    case 0x7a04ee: fn_007a04ee(c); return true;
    case 0x7a04f9: fn_007a04f9(c); return true;
    case 0x7a0501: fn_007a0501(c); return true;
    case 0x7a0504: fn_007a0504(c); return true;
    case 0x7a0508: fn_007a0508(c); return true;
    case 0x7a0514: fn_007a0514(c); return true;
    case 0x7a0516: fn_007a0516(c); return true;
    case 0x7a051d: fn_007a051d(c); return true;
    case 0x7a051f: fn_007a051f(c); return true;
    case 0x7a0526: fn_007a0526(c); return true;
    case 0x7a0534: fn_007a0534(c); return true;
    case 0x7a0549: fn_007a0549(c); return true;
    case 0x7a0558: fn_007a0558(c); return true;
    case 0x7a055c: fn_007a055c(c); return true;
    case 0x7a0564: fn_007a0564(c); return true;
    case 0x7a0568: fn_007a0568(c); return true;
    case 0x7a0573: fn_007a0573(c); return true;
    case 0x7a057f: fn_007a057f(c); return true;
    case 0x7a0583: fn_007a0583(c); return true;
    case 0x7a058c: fn_007a058c(c); return true;
    case 0x7a0594: fn_007a0594(c); return true;
    case 0x7a0598: fn_007a0598(c); return true;
    case 0x7a05b0: fn_007a05b0(c); return true;
    case 0x7a05bb: fn_007a05bb(c); return true;
    case 0x7a05c2: fn_007a05c2(c); return true;
    case 0x7a05c8: fn_007a05c8(c); return true;
    case 0x7a05ce: fn_007a05ce(c); return true;
    case 0x7a05da: fn_007a05da(c); return true;
    case 0x7a05e5: fn_007a05e5(c); return true;
    case 0x7a05f1: fn_007a05f1(c); return true;
    case 0x7a05f5: fn_007a05f5(c); return true;
    case 0x7a05fe: fn_007a05fe(c); return true;
    case 0x7a0606: fn_007a0606(c); return true;
    case 0x7a060a: fn_007a060a(c); return true;
    case 0x7a060b: fn_007a060b(c); return true;
    case 0x7a060c: fn_007a060c(c); return true;
    case 0x7a0610: fn_007a0610(c); return true;
    case 0x7a061c: fn_007a061c(c); return true;
    case 0x7a0620: fn_007a0620(c); return true;
    case 0x7a0628: fn_007a0628(c); return true;
    case 0x7a0634: fn_007a0634(c); return true;
    case 0x7a0640: fn_007a0640(c); return true;
    case 0x7a0648: fn_007a0648(c); return true;
    case 0x7a06a0: fn_007a06a0(c); return true;
    case 0x7a06b0: fn_007a06b0(c); return true;
    case 0x7a0730: fn_007a0730(c); return true;
    case 0x7a0750: fn_007a0750(c); return true;
    case 0x7a0763: fn_007a0763(c); return true;
    case 0x7a0770: fn_007a0770(c); return true;
    case 0x7a078d: fn_007a078d(c); return true;
    case 0x7a079f: fn_007a079f(c); return true;
    case 0x7a07a6: fn_007a07a6(c); return true;
    case 0x7a07b5: fn_007a07b5(c); return true;
    case 0x7a07d0: fn_007a07d0(c); return true;
    case 0x7a07de: fn_007a07de(c); return true;
    case 0x7a07e2: fn_007a07e2(c); return true;
    case 0x7a07f1: fn_007a07f1(c); return true;
    case 0x7a07f8: fn_007a07f8(c); return true;
    case 0x7a07fa: fn_007a07fa(c); return true;
    case 0x7a0800: fn_007a0800(c); return true;
    case 0x7a0808: fn_007a0808(c); return true;
    case 0x7a080f: fn_007a080f(c); return true;
    case 0x7a0815: fn_007a0815(c); return true;
    case 0x7a0818: fn_007a0818(c); return true;
    case 0x7a0820: fn_007a0820(c); return true;
    case 0x7a0836: fn_007a0836(c); return true;
    case 0x7a0844: fn_007a0844(c); return true;
    case 0x7a0849: fn_007a0849(c); return true;
    case 0x7a0852: fn_007a0852(c); return true;
    case 0x7a0862: fn_007a0862(c); return true;
    case 0x7a0866: fn_007a0866(c); return true;
    case 0x7a08a2: fn_007a08a2(c); return true;
    case 0x7a08e4: fn_007a08e4(c); return true;
    case 0x7a096c: fn_007a096c(c); return true;
    case 0x7a0970: fn_007a0970(c); return true;
    case 0x7a097b: fn_007a097b(c); return true;
    case 0x7a0980: fn_007a0980(c); return true;
    case 0x7a09a4: fn_007a09a4(c); return true;
    case 0x7a09b9: fn_007a09b9(c); return true;
    case 0x7a09d9: fn_007a09d9(c); return true;
    case 0x7a09f0: fn_007a09f0(c); return true;
    case 0x7a0a11: fn_007a0a11(c); return true;
    case 0x7a0a22: fn_007a0a22(c); return true;
    case 0x7a0a29: fn_007a0a29(c); return true;
    case 0x7a0a2b: fn_007a0a2b(c); return true;
    case 0x7a0a40: fn_007a0a40(c); return true;
    case 0x7a0a60: fn_007a0a60(c); return true;
    case 0x7a0a6e: fn_007a0a6e(c); return true;
    case 0x7a0a78: fn_007a0a78(c); return true;
    case 0x7a0a80: fn_007a0a80(c); return true;
    case 0x7a0a8e: fn_007a0a8e(c); return true;
    case 0x7a0a98: fn_007a0a98(c); return true;
    case 0x7a0aa0: fn_007a0aa0(c); return true;
    case 0x7a0aaf: fn_007a0aaf(c); return true;
    case 0x7a0aba: fn_007a0aba(c); return true;
    case 0x7a0acd: fn_007a0acd(c); return true;
    case 0x7a0adb: fn_007a0adb(c); return true;
    case 0x7a0ae8: fn_007a0ae8(c); return true;
    case 0x7a0af6: fn_007a0af6(c); return true;
    case 0x7a0b09: fn_007a0b09(c); return true;
    case 0x7a0b17: fn_007a0b17(c); return true;
    case 0x7a0b24: fn_007a0b24(c); return true;
    default: return false;
    }
}
