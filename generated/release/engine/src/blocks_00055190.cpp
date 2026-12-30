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
__attribute__((noinline)) void fn_00455190(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00455190 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00455194 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 00455198 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 00455199 MOV EAX,dword ptr [EDX + 0xc] */
    c->r[2] = rd32((c->r[1] + 0x64u));  /* 0045519c MOV EDX,dword ptr [ECX + 0x64] */
    {   /* 0045519f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004551a0 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004551a1 CALL 0x454d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4551a6u);
        recomp_call(c, 0x454d10u);
    }
    c->eip = 0x4551a1u; recomp_jump(c, 0x4551a6u); return;
}
__attribute__((noinline)) void fn_004551a6(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004551a6 RET 0x8 */
}
__attribute__((noinline)) void fn_004551b0(X86 *RECOMP_CTX c) {
    {   /* 004551b0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004551b1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004551b2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004551b3 MOV ESI,ECX */
    c->r[5] = rd32((c->r[6] + 0x14u));  /* 004551b5 MOV EBP,dword ptr [ESI + 0x14] */
    {   /* 004551b8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 004551b9 MOV EDI,dword ptr [ESP + 0x18] */
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[7]));  /* 004551bd MOV dword ptr [ESI + 0x14],EDI */
    c->r[1] = rd32(0xad7800u);  /* 004551c0 MOV ECX,dword ptr [0xad7800] */
    c->r[0] = rd32((c->r[1] + 0x14u));  /* 004551c6 MOV EAX,dword ptr [ECX + 0x14] */
    c->r[3] = (c->r[3] & 0xffff0000u) | ((rd16(c->r[0])) & 0xffffu);  /* 004551c9 MOV BX,word ptr [EAX] */
    {   /* 004551cc ADD EAX,0x2 */
        uint32_t a_ = c->r[0], b_ = 0x2u;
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
    wr32((c->r[1] + 0x14u), (uint32_t)(c->r[0]));  /* 004551cf MOV dword ptr [ECX + 0x14],EAX */
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004551d2 MOV ECX,dword ptr [ESP + 0x14] */
    wr16((c->r[4] + 0x18u), (uint16_t)((uint16_t)c->r[3]));  /* 004551d6 MOV word ptr [ESP + 0x18],BX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 004551db MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 004551df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004551e0 CALL 0x4d7fa0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4551e5u);
        recomp_call(c, 0x4d7fa0u);
    }
    c->eip = 0x4551e0u; recomp_jump(c, 0x4551e5u); return;
}
__attribute__((noinline)) void fn_004551e5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x14u));  /* 004551e5 MOV EAX,dword ptr [ESI + 0x14] */
    c->r[1] = (uint32_t)((uint16_t)c->r[3]);  /* 004551e8 MOVZX ECX,BX */
    c->r[2] = (c->r[1] + c->r[7] + 0x2u);  /* 004551eb LEA EDX,dword ptr [ECX + EDI*0x1 + 0x2] */
    {   /* 004551ef CMP EDX,EAX */
        uint32_t a_ = c->r[2], b_ = c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4551f1u; recomp_jump(c, 0x455203u); return; }  /* 004551f1 JE 0x455203 */
    c->eip = 0x4551f1u; recomp_jump(c, 0x4551f3u); return;
}
__attribute__((noinline)) void fn_004551f3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad8f14u);  /* 004551f3 MOV ECX,dword ptr [0xad8f14] */
    c->r[0] = rd32(c->r[1]);  /* 004551f9 MOV EAX,dword ptr [ECX] */
    {   /* 004551fb PUSH 0x9f5f90 */
        uint32_t v_ = 0x9f5f90u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00455200 CALL dword ptr [EAX + 0x20] */
        uint32_t t_ = rd32((c->r[0] + 0x20u));
        c->r[4] -= 4; wr32(c->r[4], 0x455203u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x455200u; recomp_jump(c, 0x455203u); return;
}
__attribute__((noinline)) void fn_00455203(X86 *RECOMP_CTX c) {
    {   /* 00455203 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32((c->r[6] + 0x14u), (uint32_t)(c->r[5]));  /* 00455204 MOV dword ptr [ESI + 0x14],EBP */
    {   /* 00455207 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00455208 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00455209 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0045520a RET 0x8 */
}
__attribute__((noinline)) void fn_00455210(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00455210 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 00455214 ADD ECX,0x68 */
        uint32_t a_ = c->r[1], b_ = 0x68u;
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
    c->r[0] = c->r[1];  /* 00455217 MOV EAX,ECX */
    if (c->eflags_zf) { c->eip = 0x455219u; recomp_jump(c, 0x45522bu); return; }  /* 00455219 JE 0x45522b */
    c->eip = 0x455219u; recomp_jump(c, 0x45521bu); return;
}
__attribute__((noinline)) void fn_0045521b(X86 *RECOMP_CTX c) {
    c->eip = 0x45521bu; recomp_jump(c, 0x455220u); return;  /* 0045521b JMP 0x455220 */
}
__attribute__((noinline)) void fn_00455220(X86 *RECOMP_CTX c) {
    {   /* 00455220 CMP dword ptr [EAX],EDX */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x455222u; recomp_jump(c, 0x455234u); return; }  /* 00455222 JE 0x455234 */
    c->eip = 0x455222u; recomp_jump(c, 0x455224u); return;
}
__attribute__((noinline)) void fn_00455224(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 00455224 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 00455227 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x455229u; recomp_jump(c, 0x455220u); return; }  /* 00455229 JNE 0x455220 */
    c->eip = 0x455229u; recomp_jump(c, 0x45522bu); return;
}
__attribute__((noinline)) void fn_0045522b(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[2]));  /* 0045522b MOV dword ptr [ESP + 0x4],EDX */
    c->eip = 0x45522fu; recomp_jump(c, 0x452c20u); return;  /* 0045522f JMP 0x452c20 */
}
__attribute__((noinline)) void fn_00455234(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 00455234 RET 0x4 */
}
__attribute__((noinline)) void fn_00455240(X86 *RECOMP_CTX c) {
    {   /* 00455240 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[1] + 0x68u);  /* 00455241 LEA EBX,dword ptr [ECX + 0x68] */
    {   /* 00455244 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[3];  /* 00455245 MOV EDI,EBX */
    {   /* 00455247 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x455249u; recomp_jump(c, 0x4552a2u); return; }  /* 00455249 JE 0x4552a2 */
    c->eip = 0x455249u; recomp_jump(c, 0x45524bu); return;
}
__attribute__((noinline)) void fn_0045524b(X86 *RECOMP_CTX c) {
    {   /* 0045524b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[4] = c->r[4];  /* 0045524c LEA ESP,dword ptr [ESP] */
    c->eip = 0x45524cu; recomp_jump(c, 0x455250u); return;
}
__attribute__((noinline)) void fn_00455250(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 00455250 MOV EAX,dword ptr [EDI] */
    {   /* 00455252 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x455254u; recomp_jump(c, 0x45529au); return; }  /* 00455254 JE 0x45529a */
    c->eip = 0x455254u; recomp_jump(c, 0x455256u); return;
}
__attribute__((noinline)) void fn_00455256(X86 *RECOMP_CTX c) {
    {   /* 00455256 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00455258 PUSH 0xab1f78 */
        uint32_t v_ = 0xab1f78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0045525d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00455262 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00455264 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00455265 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x45526au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x455265u; recomp_jump(c, 0x45526au); return;
}
__attribute__((noinline)) void fn_0045526a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0045526a MOV ESI,EAX */
    {   /* 0045526c ADD ESP,0x14 */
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
    {   /* 0045526f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x455271u; recomp_jump(c, 0x45529au); return; }  /* 00455271 JE 0x45529a */
    c->eip = 0x455271u; recomp_jump(c, 0x455273u); return;
}
__attribute__((noinline)) void fn_00455273(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x5cu));  /* 00455273 MOV EAX,dword ptr [ESI + 0x5c] */
    {   /* 00455276 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x455278u; recomp_jump(c, 0x455293u); return; }  /* 00455278 JE 0x455293 */
    c->eip = 0x455278u; recomp_jump(c, 0x45527au); return;
}
__attribute__((noinline)) void fn_0045527a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x28u));  /* 0045527a MOV EAX,dword ptr [EAX + 0x28] */
    {   /* 0045527d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x45527fu; recomp_jump(c, 0x455293u); return; }  /* 0045527f JE 0x455293 */
    c->eip = 0x45527fu; recomp_jump(c, 0x455281u); return;
}
__attribute__((noinline)) void fn_00455281(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x3cu));  /* 00455281 MOV EAX,dword ptr [EAX + 0x3c] */
    {   /* 00455284 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x455286u; recomp_jump(c, 0x455293u); return; }  /* 00455286 JE 0x455293 */
    c->eip = 0x455286u; recomp_jump(c, 0x455288u); return;
}
__attribute__((noinline)) void fn_00455288(X86 *RECOMP_CTX c) {
    {   /* 00455288 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0045528a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0045528c MOV ECX,EAX */
    {   /* 0045528e CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x455293u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x45528eu; recomp_jump(c, 0x455293u); return;
}
__attribute__((noinline)) void fn_00455293(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00455293 MOV ECX,ESI */
    {   /* 00455295 CALL 0x5fbea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x45529au);
        recomp_call(c, 0x5fbea0u);
    }
    c->eip = 0x455295u; recomp_jump(c, 0x45529au); return;
}
__attribute__((noinline)) void fn_0045529a(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[7] + 0x4u));  /* 0045529a MOV EDI,dword ptr [EDI + 0x4] */
    {   /* 0045529d TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x45529fu; recomp_jump(c, 0x455250u); return; }  /* 0045529f JNE 0x455250 */
    c->eip = 0x45529fu; recomp_jump(c, 0x4552a1u); return;
}
__attribute__((noinline)) void fn_004552a1(X86 *RECOMP_CTX c) {
    {   /* 004552a1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4552a1u; recomp_jump(c, 0x4552a2u); return;
}
__attribute__((noinline)) void fn_004552a2(X86 *RECOMP_CTX c) {
    {   /* 004552a2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = c->r[3];  /* 004552a3 MOV ECX,EBX */
    {   /* 004552a5 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x4552a6u; recomp_jump(c, 0x4e5720u); return;  /* 004552a6 JMP 0x4e5720 */
}
__attribute__((noinline)) void fn_004552b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 004552b0 MOV EAX,dword ptr [0xad51a8] */
    {   /* 004552b5 SUB ESP,0x18 */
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
    {   /* 004552b8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004552b9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x10u));  /* 004552ba MOV ESI,dword ptr [EAX + 0x10] */
    c->r[3] = c->r[1];  /* 004552bd MOV EBX,ECX */
    {   /* 004552bf CALL dword ptr [0x9eb0d0] */
        uint32_t t_ = rd32(0x9eb0d0u);
        c->r[4] -= 4; wr32(c->r[4], 0x4552c5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4552bfu; recomp_jump(c, 0x4552c5u); return;
}
__attribute__((noinline)) void fn_004552c5(X86 *RECOMP_CTX c) {
    {   /* 004552c5 CMP EAX,ESI */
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
    if (!c->eflags_zf) { c->eip = 0x4552c7u; recomp_jump(c, 0x4552ceu); return; }  /* 004552c7 JNE 0x4552ce */
    c->eip = 0x4552c7u; recomp_jump(c, 0x4552c9u); return;
}
__attribute__((noinline)) void fn_004552c9(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[3] + 0x18u))) & 0xffu);  /* 004552c9 MOV AL,byte ptr [EBX + 0x18] */
    c->eip = 0x4552ccu; recomp_jump(c, 0x4552d4u); return;  /* 004552cc JMP 0x4552d4 */
}
__attribute__((noinline)) void fn_004552ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x18u));  /* 004552ce MOV EAX,dword ptr [EBX + 0x18] */
    c->r[0] = shr32_f(c, c->r[0], 0x12u);  /* 004552d1 SHR EAX,0x12 */
    c->eip = 0x4552d1u; recomp_jump(c, 0x4552d4u); return;
}
__attribute__((noinline)) void fn_004552d4(X86 *RECOMP_CTX c) {
    {   /* 004552d4 AND AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004552d6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4552d8u; recomp_jump(c, 0x4553f6u); return; }  /* 004552d8 JNE 0x4553f6 */
    c->eip = 0x4552d8u; recomp_jump(c, 0x4552deu); return;
}
__attribute__((noinline)) void fn_004552de(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 004552de MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 004552e2 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004552e3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004552e4 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004552e6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004552e7 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004552ec PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004552f1 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004552f2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004552f3 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4552f8u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4552f3u; recomp_jump(c, 0x4552f8u); return;
}
__attribute__((noinline)) void fn_004552f8(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004552f8 MOV EBP,EAX */
    {   /* 004552fa ADD ESP,0x14 */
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
    {   /* 004552fd CMP EBP,EDI */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 004552ff MOV dword ptr [ESP + 0x10],EBP */
    if (c->eflags_zf) { c->eip = 0x455303u; recomp_jump(c, 0x455333u); return; }  /* 00455303 JE 0x455333 */
    c->eip = 0x455303u; recomp_jump(c, 0x455305u); return;
}
__attribute__((noinline)) void fn_00455305(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0xcu));  /* 00455305 MOV EDX,dword ptr [ESI + 0xc] */
    c->r[1] = (c->r[4] + 0x2cu);  /* 00455308 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 0045530c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(c->r[3]);  /* 0045530d MOV ECX,dword ptr [EBX] */
    {   /* 0045530f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x34u), (uint32_t)(c->r[7]));  /* 00455310 MOV dword ptr [ESP + 0x34],EDI */
    {   /* 00455314 CALL 0x6e0f60 */
        c->r[4] -= 4; wr32(c->r[4], 0x455319u);
        recomp_call(c, 0x6e0f60u);
    }
    c->eip = 0x455314u; recomp_jump(c, 0x455319u); return;
}
__attribute__((noinline)) void fn_00455319(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x2cu));  /* 00455319 MOV EAX,dword ptr [ESP + 0x2c] */
    {   /* 0045531d CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x45531fu; recomp_jump(c, 0x455325u); return; }  /* 0045531f JE 0x455325 */
    c->eip = 0x45531fu; recomp_jump(c, 0x455321u); return;
}
__attribute__((noinline)) void fn_00455321(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[0]);  /* 00455321 MOV EAX,dword ptr [EAX] */
    c->eip = 0x455323u; recomp_jump(c, 0x455327u); return;  /* 00455323 JMP 0x455327 */
}
__attribute__((noinline)) void fn_00455325(X86 *RECOMP_CTX c) {
    {   /* 00455325 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x455325u; recomp_jump(c, 0x455327u); return;
}
__attribute__((noinline)) void fn_00455327(X86 *RECOMP_CTX c) {
    {   /* 00455327 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 00455328 MOV ECX,EBP */
    {   /* 0045532a CALL 0x5dc6f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x45532fu);
        recomp_call(c, 0x5dc6f0u);
    }
    c->eip = 0x45532au; recomp_jump(c, 0x45532fu); return;
}
bool unit_00455190(X86* c, uint32_t va) {
    switch (va) {
    case 0x455190: fn_00455190(c); return true;
    case 0x4551a6: fn_004551a6(c); return true;
    case 0x4551b0: fn_004551b0(c); return true;
    case 0x4551e5: fn_004551e5(c); return true;
    case 0x4551f3: fn_004551f3(c); return true;
    case 0x455203: fn_00455203(c); return true;
    case 0x455210: fn_00455210(c); return true;
    case 0x45521b: fn_0045521b(c); return true;
    case 0x455220: fn_00455220(c); return true;
    case 0x455224: fn_00455224(c); return true;
    case 0x45522b: fn_0045522b(c); return true;
    case 0x455234: fn_00455234(c); return true;
    case 0x455240: fn_00455240(c); return true;
    case 0x45524b: fn_0045524b(c); return true;
    case 0x455250: fn_00455250(c); return true;
    case 0x455256: fn_00455256(c); return true;
    case 0x45526a: fn_0045526a(c); return true;
    case 0x455273: fn_00455273(c); return true;
    case 0x45527a: fn_0045527a(c); return true;
    case 0x455281: fn_00455281(c); return true;
    case 0x455288: fn_00455288(c); return true;
    case 0x455293: fn_00455293(c); return true;
    case 0x45529a: fn_0045529a(c); return true;
    case 0x4552a1: fn_004552a1(c); return true;
    case 0x4552a2: fn_004552a2(c); return true;
    case 0x4552b0: fn_004552b0(c); return true;
    case 0x4552c5: fn_004552c5(c); return true;
    case 0x4552c9: fn_004552c9(c); return true;
    case 0x4552ce: fn_004552ce(c); return true;
    case 0x4552d4: fn_004552d4(c); return true;
    case 0x4552de: fn_004552de(c); return true;
    case 0x4552f8: fn_004552f8(c); return true;
    case 0x455305: fn_00455305(c); return true;
    case 0x455319: fn_00455319(c); return true;
    case 0x455321: fn_00455321(c); return true;
    case 0x455325: fn_00455325(c); return true;
    case 0x455327: fn_00455327(c); return true;
    default: return false;
    }
}
