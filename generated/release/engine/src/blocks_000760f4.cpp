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
__attribute__((noinline)) void fn_004760f4(X86 *RECOMP_CTX c) {
    {   /* 004760f4 ADD EAX,0xffff */
        uint32_t a_ = c->r[0], b_ = 0xffffu;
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
    c->r[0] = (uint32_t)((uint16_t)c->r[0]);  /* 004760f9 MOVZX EAX,AX */
    {   /* 004760fc SUB CX,word ptr [EAX*0x2 + 0xab2c60] */
        uint32_t a_ = (uint16_t)c->r[1], b_ = rd16((c->r[0] * 2u + 0xab2c60u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffu;
        c->r[1] = (c->r[1] & 0xffff0000u) | ((r_) & 0xffffu);
        c->eflags_cf = (uint32_t)((rf_ >> 16) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 15) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 15) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr16((c->r[4] + 0x4u), (uint16_t)((uint16_t)c->r[1]));  /* 00476104 MOV word ptr [ESP + 0x4],CX */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00476109 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 0047610d ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00476110 RET */
}
__attribute__((noinline)) void fn_00476120(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00476120 MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 00476124 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 00476125 MOV ESI,ECX */
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00476127 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 0047612b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047612c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0047612d CALL 0x476070 */
        c->r[4] -= 4; wr32(c->r[4], 0x476132u);
        recomp_call(c, 0x476070u);
    }
    c->eip = 0x47612du; recomp_jump(c, 0x476132u); return;
}
__attribute__((noinline)) void fn_00476132(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16((c->r[4] + 0x18u))) & 0xffffu);  /* 00476132 MOV DX,word ptr [ESP + 0x18] */
    wr16(c->r[6], (uint16_t)((uint16_t)c->r[0]));  /* 00476137 MOV word ptr [ESI],AX */
    {   /* 0047613a ADD ESP,0x8 */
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
    wr16((c->r[6] + 0x2u), (uint16_t)((uint16_t)c->r[2]));  /* 0047613d MOV word ptr [ESI + 0x2],DX */
    c->r[0] = c->r[6];  /* 00476141 MOV EAX,ESI */
    {   /* 00476143 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 00476144 RET 0xc */
}
__attribute__((noinline)) void fn_00476190(X86 *RECOMP_CTX c) {
    {   /* 00476190 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00476192 PUSH 0x977ab1 */
        uint32_t v_ = 0x977ab1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00476197 MOV EAX,dword ptr FS:[0x0] */
    {   /* 0047619d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 0047619e MOV dword ptr FS:[0x0],ESP */
    {   /* 004761a5 SUB ESP,0x2c */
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
    c->r[0] = rd32(0xad3404u);  /* 004761a8 MOV EAX,dword ptr [0xad3404] */
    {   /* 004761ad PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004761ae PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004761af PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004761b0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004761b1 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 004761b3 MOV dword ptr [ESP + 0x20],EDI */
    wr32((c->r[4] + 0x38u), (uint32_t)(c->r[0]));  /* 004761b7 MOV dword ptr [ESP + 0x38],EAX */
    c->r[6] = c->r[1];  /* 004761bb MOV ESI,ECX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[7]));  /* 004761bd MOV dword ptr [ESP + 0x10],EDI */
    wr16((c->r[4] + 0x14u), (uint16_t)((uint16_t)c->r[7]));  /* 004761c1 MOV word ptr [ESP + 0x14],DI */
    wr16((c->r[4] + 0x16u), (uint16_t)((uint16_t)c->r[7]));  /* 004761c6 MOV word ptr [ESP + 0x16],DI */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(0x9f8dacu)) & 0xffffu);  /* 004761cb MOV AX,word ptr [0x9f8dac] */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0x9f8daeu)) & 0xffu);  /* 004761d1 MOV CL,byte ptr [0x9f8dae] */
    c->r[2] = (c->r[2] & 0xffff0000u) | ((rd16(0x9f8da8u)) & 0xffffu);  /* 004761d7 MOV DX,word ptr [0x9f8da8] */
    {   /* 004761de XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = (c->r[5] & 0xffff0000u) | ((rd16(c->r[6])) & 0xffffu);  /* 004761e0 MOV BP,word ptr [ESI] */
    wr16((c->r[4] + 0x2cu), (uint16_t)((uint16_t)c->r[0]));  /* 004761e3 MOV word ptr [ESP + 0x2c],AX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0x9f8daau)) & 0xffu);  /* 004761e8 MOV AL,byte ptr [0x9f8daa] */
    wr8((c->r[4] + 0x2eu), (uint8_t)((uint8_t)c->r[1]));  /* 004761ed MOV byte ptr [ESP + 0x2e],CL */
    c->r[1] = (c->r[1] & 0xffff0000u) | ((rd16(0x9f8da4u)) & 0xffffu);  /* 004761f1 MOV CX,word ptr [0x9f8da4] */
    wr16((c->r[4] + 0x2fu), (uint16_t)((uint16_t)c->r[2]));  /* 004761f8 MOV word ptr [ESP + 0x2f],DX */
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8(0x9f8da6u)) & 0xffu);  /* 004761fd MOV DL,byte ptr [0x9f8da6] */
    wr8((c->r[4] + 0x31u), (uint8_t)((uint8_t)c->r[0]));  /* 00476203 MOV byte ptr [ESP + 0x31],AL */
    c->r[0] = (c->r[0] & 0xffff0000u) | ((rd16(0x9f8da0u)) & 0xffffu);  /* 00476207 MOV AX,word ptr [0x9f8da0] */
    wr16((c->r[4] + 0x32u), (uint16_t)((uint16_t)c->r[1]));  /* 0047620d MOV word ptr [ESP + 0x32],CX */
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0x9f8da2u)) & 0xffu);  /* 00476212 MOV CL,byte ptr [0x9f8da2] */
    {   /* 00476218 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x48u), (uint32_t)(0x1u));  /* 00476219 MOV dword ptr [ESP + 0x48],0x1 */
    wr8((c->r[4] + 0x38u), (uint8_t)((uint8_t)c->r[2]));  /* 00476221 MOV byte ptr [ESP + 0x38],DL */
    wr16((c->r[4] + 0x39u), (uint16_t)((uint16_t)c->r[0]));  /* 00476225 MOV word ptr [ESP + 0x39],AX */
    wr8((c->r[4] + 0x3bu), (uint8_t)((uint8_t)c->r[1]));  /* 0047622a MOV byte ptr [ESP + 0x3b],CL */
    {   /* 0047622e CALL 0x4760c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x476233u);
        recomp_call(c, 0x4760c0u);
    }
    c->eip = 0x47622eu; recomp_jump(c, 0x476233u); return;
}
__attribute__((noinline)) void fn_00476233(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[2];  /* 00476233 MOV EBX,EDX */
    {   /* 00476235 ADD ESP,0x4 */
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
    {   /* 00476238 CMP BL,0x1 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 0047623b MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x47623fu; recomp_jump(c, 0x47624fu); return; }  /* 0047623f JL 0x47624f */
    c->eip = 0x47623fu; recomp_jump(c, 0x476241u); return;
}
__attribute__((noinline)) void fn_00476241(X86 *RECOMP_CTX c) {
    {   /* 00476241 CMP BL,0x3 */
        uint32_t a_ = (uint8_t)c->r[3], b_ = 0x3u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x476244u; recomp_jump(c, 0x47624fu); return; }  /* 00476244 JG 0x47624f */
    c->eip = 0x476244u; recomp_jump(c, 0x476246u); return;
}
__attribute__((noinline)) void fn_00476246(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 00476246 MOVSX EDX,BL */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[2]));  /* 00476249 MOV dword ptr [ESP + 0x18],EDX */
    c->eip = 0x47624du; recomp_jump(c, 0x476253u); return;  /* 0047624d JMP 0x476253 */
}
__attribute__((noinline)) void fn_0047624f(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[7]));  /* 0047624f MOV dword ptr [ESP + 0x18],EDI */
    c->eip = 0x47624fu; recomp_jump(c, 0x476253u); return;
}
__attribute__((noinline)) void fn_00476253(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[6] & 0xffff0000u) | ((rd16((c->r[6] + 0x2u))) & 0xffffu);  /* 00476253 MOV SI,word ptr [ESI + 0x2] */
    {   /* 00476257 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00476258 CALL 0x4760c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x47625du);
        recomp_call(c, 0x4760c0u);
    }
    c->eip = 0x476258u; recomp_jump(c, 0x47625du); return;
}
__attribute__((noinline)) void fn_0047625d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] * 4u + 0xab310cu));  /* 0047625d MOV EAX,dword ptr [EAX*0x4 + 0xab310c] */
    {   /* 00476264 ADD ESP,0x4 */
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
    {   /* 00476267 CMP EAX,EDI */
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
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[2]));  /* 00476269 MOV dword ptr [ESP + 0x28],EDX */
    if (c->eflags_zf) { c->eip = 0x47626du; recomp_jump(c, 0x476273u); return; }  /* 0047626d JE 0x476273 */
    c->eip = 0x47626du; recomp_jump(c, 0x47626fu); return;
}
__attribute__((noinline)) void fn_0047626f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 0047626f MOV EAX,dword ptr [EAX] */
    c->eip = 0x476271u; recomp_jump(c, 0x476275u); return;  /* 00476271 JMP 0x476275 */
}
__attribute__((noinline)) void fn_00476273(X86 *RECOMP_CTX c) {
    {   /* 00476273 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x476273u; recomp_jump(c, 0x476275u); return;
}
__attribute__((noinline)) void fn_00476275(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)((uint16_t)c->r[6]);  /* 00476275 MOVZX ECX,SI */
    {   /* 00476278 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00476279 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0047627a MOV EAX,dword ptr [ESP + 0x20] */
    c->r[2] = (c->r[4] + c->r[0] + 0x34u);  /* 0047627e LEA EDX,dword ptr [ESP + EAX*0x1 + 0x34] */
    c->r[0] = (c->r[2] + c->r[0] * 2u);  /* 00476282 LEA EAX,dword ptr [EDX + EAX*0x2] */
    {   /* 00476285 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (uint32_t)(int32_t)(int8_t)((uint8_t)c->r[3]);  /* 00476286 MOVSX ECX,BL */
    {   /* 00476289 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0047628a LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 0047628e PUSH 0x9f8d8c */
        uint32_t v_ = 0x9f8d8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00476293 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00476294 CALL 0x402cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x476299u);
        recomp_call(c, 0x402cd0u);
    }
    c->eip = 0x476294u; recomp_jump(c, 0x476299u); return;
}
__attribute__((noinline)) void fn_00476299(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x64u));  /* 00476299 MOV ESI,dword ptr [ESP + 0x64] */
    {   /* 0047629d ADD ESP,0x18 */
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
    {   /* 004762a0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 004762a1 MOV dword ptr [ESI],EDI */
    wr16((c->r[6] + 0x4u), (uint16_t)((uint16_t)c->r[7]));  /* 004762a3 MOV word ptr [ESI + 0x4],DI */
    wr16((c->r[6] + 0x6u), (uint16_t)((uint16_t)c->r[7]));  /* 004762a7 MOV word ptr [ESI + 0x6],DI */
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 004762ab MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 004762af PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004762b0 MOV ECX,ESI */
    {   /* 004762b2 CALL 0x402b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4762b7u);
        recomp_call(c, 0x402b10u);
    }
    c->eip = 0x4762b2u; recomp_jump(c, 0x4762b7u); return;
}
__attribute__((noinline)) void fn_004762b7(X86 *RECOMP_CTX c) {
    {   /* 004762b7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004762b8 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4762bdu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4762b8u; recomp_jump(c, 0x4762bdu); return;
}
__attribute__((noinline)) void fn_004762bd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 004762bd MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 004762c1 ADD ESP,0x4 */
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
    {   /* 004762c4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 004762c5 MOV EAX,ESI */
    {   /* 004762c7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004762c8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004762c9 MOV dword ptr FS:[0x0],ECX */
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 004762d0 MOV ECX,dword ptr [ESP + 0x2c] */
    {   /* 004762d4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004762d5 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x4762dau);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x4762d5u; recomp_jump(c, 0x4762dau); return;
}
__attribute__((noinline)) void fn_004762da(X86 *RECOMP_CTX c) {
    {   /* 004762da ADD ESP,0x38 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004762dd RET 0x4 */
}
bool unit_004760f4(X86* c, uint32_t va) {
    switch (va) {
    case 0x4760f4: fn_004760f4(c); return true;
    case 0x476120: fn_00476120(c); return true;
    case 0x476132: fn_00476132(c); return true;
    case 0x476190: fn_00476190(c); return true;
    case 0x476233: fn_00476233(c); return true;
    case 0x476241: fn_00476241(c); return true;
    case 0x476246: fn_00476246(c); return true;
    case 0x47624f: fn_0047624f(c); return true;
    case 0x476253: fn_00476253(c); return true;
    case 0x47625d: fn_0047625d(c); return true;
    case 0x47626f: fn_0047626f(c); return true;
    case 0x476273: fn_00476273(c); return true;
    case 0x476275: fn_00476275(c); return true;
    case 0x476299: fn_00476299(c); return true;
    case 0x4762b7: fn_004762b7(c); return true;
    case 0x4762bd: fn_004762bd(c); return true;
    case 0x4762da: fn_004762da(c); return true;
    default: return false;
    }
}
