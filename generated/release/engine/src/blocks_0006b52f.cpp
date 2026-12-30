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
__attribute__((noinline)) void fn_0046b52f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0046b52f MOV EAX,dword ptr [ESP + 0x8] */
    c->r[0] = rd32((c->r[1] + c->r[0] * 4u + 0xa0u));  /* 0046b533 MOV EAX,dword ptr [ECX + EAX*0x4 + 0xa0] */
    {   /* 0046b53a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0046b53c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x46b53du; recomp_jump(c, 0x46b5f2u); return; }  /* 0046b53d JE 0x46b5f2 */
    c->eip = 0x46b53du; recomp_jump(c, 0x46b543u); return;
}
__attribute__((noinline)) void fn_0046b543(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 0046b543 MOV EBP,dword ptr [ESP + 0x10] */
    {   /* 0046b547 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x46b549u; recomp_jump(c, 0x46b5f2u); return; }  /* 0046b549 JE 0x46b5f2 */
    c->eip = 0x46b549u; recomp_jump(c, 0x46b54fu); return;
}
__attribute__((noinline)) void fn_0046b54f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x3cu));  /* 0046b54f MOV ECX,dword ptr [EAX + 0x3c] */
    c->r[0] = rd32((c->r[0] + 0x20u));  /* 0046b552 MOV EAX,dword ptr [EAX + 0x20] */
    {   /* 0046b555 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[0] + 0x10u));  /* 0046b556 MOV EBX,dword ptr [EAX + 0x10] */
    {   /* 0046b559 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[0] + 0xcu));  /* 0046b55a MOV EDI,dword ptr [EAX + 0xc] */
    c->r[0] = c->r[5];  /* 0046b55d MOV EAX,EBP */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[1]));  /* 0046b55f MOV dword ptr [ESP + 0x18],ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[7]));  /* 0046b563 MOV dword ptr [ESP + 0xc],EDI */
    c->r[2] = (c->r[0] + 0x1u);  /* 0046b567 LEA EDX,dword ptr [EAX + 0x1] */
    c->r[3] = c->r[3];  /* 0046b56a LEA EBX,dword ptr [EBX] */
    c->eip = 0x46b56au; recomp_jump(c, 0x46b570u); return;
}
__attribute__((noinline)) void fn_0046b570(X86 *RECOMP_CTX c) {
L_0046b570: ;
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(c->r[0])) & 0xffu);  /* 0046b570 MOV CL,byte ptr [EAX] */
    {   /* 0046b572 INC EAX */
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
    {   /* 0046b573 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { recomp_jump(c, 0x0046b570u); }  /* 0046b575 JNE 0x46b570 */
    c->eip = 0x46b575u; recomp_jump(c, 0x46b577u); return;
}
__attribute__((noinline)) void fn_0046b577(X86 *RECOMP_CTX c) {
    {   /* 0046b577 SUB EAX,EDX */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0046b579 MOV dword ptr [ESP + 0x14],EAX */
    if (!c->eflags_zf) { c->eip = 0x46b57du; recomp_jump(c, 0x46b588u); return; }  /* 0046b57d JNE 0x46b588 */
    c->eip = 0x46b57du; recomp_jump(c, 0x46b57fu); return;
}
__attribute__((noinline)) void fn_0046b57f(X86 *RECOMP_CTX c) {
    {   /* 0046b57f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0046b580 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0046b581 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0046b583 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0046b584 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0046b585 RET 0xc */
}
__attribute__((noinline)) void fn_0046b588(X86 *RECOMP_CTX c) {
    {   /* 0046b588 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b589 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0046b58b TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_cf || c->eflags_zf)) { c->eip = 0x46b58du; recomp_jump(c, 0x46b5c2u); return; }  /* 0046b58d JBE 0x46b5c2 */
    c->eip = 0x46b58du; recomp_jump(c, 0x46b58fu); return;
}
__attribute__((noinline)) void fn_0046b58f(X86 *RECOMP_CTX c) {
    ;  /* 0046b58f NOP */
    c->eip = 0x46b58fu; recomp_jump(c, 0x46b590u); return;
}
__attribute__((noinline)) void fn_0046b590(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[3] + c->r[6] * 8u + 0x4u));  /* 0046b590 MOV EDI,dword ptr [EBX + ESI*0x8 + 0x4] */
    {   /* 0046b594 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x46b596u; recomp_jump(c, 0x46b5b9u); return; }  /* 0046b596 JE 0x46b5b9 */
    c->eip = 0x46b596u; recomp_jump(c, 0x46b598u); return;
}
__attribute__((noinline)) void fn_0046b598(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0046b598 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 0046b59c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b59d PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b59e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b59f CALL 0x962c4d */
        c->r[4] -= 4; wr32(c->r[4], 0x46b5a4u);
        recomp_call(c, 0x962c4du);
    }
    c->eip = 0x46b59fu; recomp_jump(c, 0x46b5a4u); return;
}
__attribute__((noinline)) void fn_0046b5a4(X86 *RECOMP_CTX c) {
    {   /* 0046b5a4 ADD ESP,0xc */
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
    {   /* 0046b5a7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x46b5a9u; recomp_jump(c, 0x46b5b9u); return; }  /* 0046b5a9 JNE 0x46b5b9 */
    c->eip = 0x46b5a9u; recomp_jump(c, 0x46b5abu); return;
}
__attribute__((noinline)) void fn_0046b5ab(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[3] + c->r[6] * 8u)));  /* 0046b5ab FLD float ptr [EBX + ESI*0x8] */
    {   /* 0046b5ae FCOMP float ptr [ESP + 0x1c] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x1cu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0046b5b2 FNSTSW AX */
    {   /* 0046b5b4 TEST AH,0x1 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x46b5b7u; recomp_jump(c, 0x46b5ccu); return; }  /* 0046b5b7 JE 0x46b5cc */
    c->eip = 0x46b5b7u; recomp_jump(c, 0x46b5b9u); return;
}
__attribute__((noinline)) void fn_0046b5b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 0046b5b9 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 0046b5bd INC ESI */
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
    {   /* 0046b5be CMP ESI,EAX */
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
    if (c->eflags_cf) { c->eip = 0x46b5c0u; recomp_jump(c, 0x46b590u); return; }  /* 0046b5c0 JB 0x46b590 */
    c->eip = 0x46b5c0u; recomp_jump(c, 0x46b5c2u); return;
}
__attribute__((noinline)) void fn_0046b5c2(X86 *RECOMP_CTX c) {
    {   /* 0046b5c2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0046b5c3 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0046b5c4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0046b5c5 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0046b5c7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0046b5c8 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0046b5c9 RET 0xc */
}
__attribute__((noinline)) void fn_0046b5cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0046b5cc MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 0046b5d0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x46b5d2u; recomp_jump(c, 0x46b5d9u); return; }  /* 0046b5d2 JE 0x46b5d9 */
    c->eip = 0x46b5d2u; recomp_jump(c, 0x46b5d4u); return;
}
__attribute__((noinline)) void fn_0046b5d4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[3] + c->r[6] * 8u));  /* 0046b5d4 MOV ECX,dword ptr [EBX + ESI*0x8] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 0046b5d7 MOV dword ptr [EAX],ECX */
    c->eip = 0x46b5d7u; recomp_jump(c, 0x46b5d9u); return;
}
__attribute__((noinline)) void fn_0046b5d9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 0046b5d9 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = (uint32_t)(int32_t)(int8_t)(rd8((c->r[7] + c->r[2])));  /* 0046b5dd MOVSX EAX,byte ptr [EDI + EDX*0x1] */
    {   /* 0046b5e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b5e2 CALL 0x962d94 */
        c->r[4] -= 4; wr32(c->r[4], 0x46b5e7u);
        recomp_call(c, 0x962d94u);
    }
    c->eip = 0x46b5e2u; recomp_jump(c, 0x46b5e7u); return;
}
__attribute__((noinline)) void fn_0046b5e7(X86 *RECOMP_CTX c) {
    {   /* 0046b5e7 ADD ESP,0x4 */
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
    {   /* 0046b5ea POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0046b5eb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0046b5ec POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0046b5ed POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0046b5ee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0046b5ef RET 0xc */
}
__attribute__((noinline)) void fn_0046b5f2(X86 *RECOMP_CTX c) {
    {   /* 0046b5f2 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0046b5f4 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0046b5f5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 16u; recomp_return(c); return;  /* 0046b5f6 RET 0xc */
}
__attribute__((noinline)) void fn_0046b600(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 0046b600 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 0046b604 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32((c->r[4] + 0xcu));  /* 0046b605 MOV EBX,dword ptr [ESP + 0xc] */
    {   /* 0046b609 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b60a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[0];  /* 0046b60b MOV EDI,EAX */
    {   /* 0046b60d SUB EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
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
    c->r[6] = c->r[1];  /* 0046b610 MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x46b612u; recomp_jump(c, 0x46b619u); return; }  /* 0046b612 JE 0x46b619 */
    c->eip = 0x46b612u; recomp_jump(c, 0x46b614u); return;
}
__attribute__((noinline)) void fn_0046b614(X86 *RECOMP_CTX c) {
    {   /* 0046b614 DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x46b615u; recomp_jump(c, 0x46b62du); return; }  /* 0046b615 JE 0x46b62d */
    c->eip = 0x46b615u; recomp_jump(c, 0x46b617u); return;
}
__attribute__((noinline)) void fn_0046b617(X86 *RECOMP_CTX c) {
    c->eip = 0x46b617u; recomp_jump(c, 0x46b646u); return;  /* 0046b617 JMP 0x46b646 */
}
__attribute__((noinline)) void fn_0046b619(X86 *RECOMP_CTX c) {
    {   /* 0046b619 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b61a PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0046b61c MOV ECX,ESI */
    {   /* 0046b61e CALL 0x46b600 */
        c->r[4] -= 4; wr32(c->r[4], 0x46b623u);
        recomp_call(c, 0x46b600u);
    }
    c->eip = 0x46b61eu; recomp_jump(c, 0x46b623u); return;
}
__attribute__((noinline)) void fn_0046b623(X86 *RECOMP_CTX c) {
    {   /* 0046b623 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b624 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0046b626 MOV ECX,ESI */
    {   /* 0046b628 CALL 0x46b600 */
        c->r[4] -= 4; wr32(c->r[4], 0x46b62du);
        recomp_call(c, 0x46b600u);
    }
    c->eip = 0x46b628u; recomp_jump(c, 0x46b62du); return;
}
__attribute__((noinline)) void fn_0046b62d(X86 *RECOMP_CTX c) {
    {   /* 0046b62d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b62e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0046b630 MOV ECX,ESI */
    {   /* 0046b632 CALL 0x46b600 */
        c->r[4] -= 4; wr32(c->r[4], 0x46b637u);
        recomp_call(c, 0x46b600u);
    }
    c->eip = 0x46b632u; recomp_jump(c, 0x46b637u); return;
}
__attribute__((noinline)) void fn_0046b637(X86 *RECOMP_CTX c) {
    {   /* 0046b637 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b638 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0046b63a MOV ECX,ESI */
    {   /* 0046b63c CALL 0x46b600 */
        c->r[4] -= 4; wr32(c->r[4], 0x46b641u);
        recomp_call(c, 0x46b600u);
    }
    c->eip = 0x46b63cu; recomp_jump(c, 0x46b641u); return;
}
__attribute__((noinline)) void fn_0046b641(X86 *RECOMP_CTX c) {
    c->r[7] = 0x3u;  /* 0046b641 MOV EDI,0x3 */
    c->eip = 0x46b641u; recomp_jump(c, 0x46b646u); return;
}
__attribute__((noinline)) void fn_0046b646(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x98u));  /* 0046b646 MOV EAX,dword ptr [ESI + 0x98] */
    {   /* 0046b64c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x46b64eu; recomp_jump(c, 0x46b6a0u); return; }  /* 0046b64e JE 0x46b6a0 */
    c->eip = 0x46b64eu; recomp_jump(c, 0x46b650u); return;
}
__attribute__((noinline)) void fn_0046b650(X86 *RECOMP_CTX c) {
    {   /* 0046b650 CMP EDI,0x5 */
        uint32_t a_ = c->r[7], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x46b653u; recomp_jump(c, 0x46b6a0u); return; }  /* 0046b653 JGE 0x46b6a0 */
    c->eip = 0x46b653u; recomp_jump(c, 0x46b655u); return;
}
__attribute__((noinline)) void fn_0046b655(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[7] * 4u + 0xa0u));  /* 0046b655 MOV EAX,dword ptr [ESI + EDI*0x4 + 0xa0] */
    {   /* 0046b65c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x46b65eu; recomp_jump(c, 0x46b6a0u); return; }  /* 0046b65e JE 0x46b6a0 */
    c->eip = 0x46b65eu; recomp_jump(c, 0x46b660u); return;
}
__attribute__((noinline)) void fn_0046b660(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x44u));  /* 0046b660 MOV ECX,dword ptr [EAX + 0x44] */
    {   /* 0046b663 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x46b665u; recomp_jump(c, 0x46b6a0u); return; }  /* 0046b665 JE 0x46b6a0 */
    c->eip = 0x46b665u; recomp_jump(c, 0x46b667u); return;
}
__attribute__((noinline)) void fn_0046b667(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x58u));  /* 0046b667 MOV EAX,dword ptr [EAX + 0x58] */
    {   /* 0046b66a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x46b66cu; recomp_jump(c, 0x46b678u); return; }  /* 0046b66c JE 0x46b678 */
    c->eip = 0x46b66cu; recomp_jump(c, 0x46b66eu); return;
}
__attribute__((noinline)) void fn_0046b66e(X86 *RECOMP_CTX c) {
    {   /* 0046b66e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b670 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0046b671 MOV ECX,EAX */
    {   /* 0046b673 CALL 0x7154a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x46b678u);
        recomp_call(c, 0x7154a0u);
    }
    c->eip = 0x46b673u; recomp_jump(c, 0x46b678u); return;
}
__attribute__((noinline)) void fn_0046b678(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + c->r[7] * 4u + 0xa0u));  /* 0046b678 MOV EAX,dword ptr [ESI + EDI*0x4 + 0xa0] */
    {   /* 0046b67f CMP dword ptr [EAX + 0x44],0x5 */
        uint32_t ad_ = (c->r[0] + 0x44u);
        uint32_t a_ = rd32(ad_), b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x46b683u; recomp_jump(c, 0x46b691u); return; }  /* 0046b683 JNE 0x46b691 */
    c->eip = 0x46b683u; recomp_jump(c, 0x46b685u); return;
}
__attribute__((noinline)) void fn_0046b685(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x98u));  /* 0046b685 MOV ECX,dword ptr [ESI + 0x98] */
    {   /* 0046b68b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b68c CALL 0x703380 */
        c->r[4] -= 4; wr32(c->r[4], 0x46b691u);
        recomp_call(c, 0x703380u);
    }
    c->eip = 0x46b68cu; recomp_jump(c, 0x46b691u); return;
}
__attribute__((noinline)) void fn_0046b691(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + c->r[7] * 4u + 0xa0u));  /* 0046b691 MOV ECX,dword ptr [ESI + EDI*0x4 + 0xa0] */
    {   /* 0046b698 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b69a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0046b69b CALL 0x7154a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x46b6a0u);
        recomp_call(c, 0x7154a0u);
    }
    c->eip = 0x46b69bu; recomp_jump(c, 0x46b6a0u); return;
}
__attribute__((noinline)) void fn_0046b6a0(X86 *RECOMP_CTX c) {
    c->r[0] = 0xffu;  /* 0046b6a0 MOV EAX,0xff */
    wr32((c->r[6] + c->r[7] * 4u + 0xa0u), (uint32_t)(0x0u));  /* 0046b6a5 MOV dword ptr [ESI + EDI*0x4 + 0xa0],0x0 */
    wr16((c->r[6] + c->r[7] * 2u + 0x3cu), (uint16_t)((uint16_t)c->r[0]));  /* 0046b6b0 MOV word ptr [ESI + EDI*0x2 + 0x3c],AX */
    wr16((c->r[6] + c->r[7] * 2u + 0x70u), (uint16_t)((uint16_t)c->r[0]));  /* 0046b6b5 MOV word ptr [ESI + EDI*0x2 + 0x70],AX */
    wr32((c->r[6] + c->r[7] * 4u + 0x48u), (uint32_t)(0xffffffffu));  /* 0046b6ba MOV dword ptr [ESI + EDI*0x4 + 0x48],0xffffffff */
    {   /* 0046b6c2 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0046b6c3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0046b6c4 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 0046b6c5 RET 0x8 */
}
__attribute__((noinline)) void fn_0046b6d0(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 0046b6d0 MOV EAX,ECX */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0046b6d2 MOV ECX,dword ptr [EAX + 0x8] */
    {   /* 0046b6d5 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x46b6d7u; recomp_jump(c, 0x46b7a8u); return; }  /* 0046b6d7 JE 0x46b7a8 */
    c->eip = 0x46b6d7u; recomp_jump(c, 0x46b6ddu); return;
}
__attribute__((noinline)) void fn_0046b6dd(X86 *RECOMP_CTX c) {
    {   /* 0046b6dd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32(0xb482d0u);  /* 0046b6de MOV ESI,dword ptr [0xb482d0] */
    c->r[2] = (c->r[0] + 0x18u);  /* 0046b6e4 LEA EDX,dword ptr [EAX + 0x18] */
    wr32(c->r[2], (uint32_t)(c->r[6]));  /* 0046b6e7 MOV dword ptr [EDX],ESI */
    c->r[6] = rd32(0xb482d4u);  /* 0046b6e9 MOV ESI,dword ptr [0xb482d4] */
    wr32((c->r[2] + 0x4u), (uint32_t)(c->r[6]));  /* 0046b6ef MOV dword ptr [EDX + 0x4],ESI */
    c->r[6] = rd32(0xb482d8u);  /* 0046b6f2 MOV ESI,dword ptr [0xb482d8] */
    wr32((c->r[2] + 0x8u), (uint32_t)(c->r[6]));  /* 0046b6f8 MOV dword ptr [EDX + 0x8],ESI */
    {   /* 0046b6fb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[1] + 0x118u);  /* 0046b6fc LEA EDI,dword ptr [ECX + 0x118] */
    c->r[1] = 0x9u;  /* 0046b702 MOV ECX,0x9 */
    c->r[6] = 0xad0b10u;  /* 0046b707 MOV ESI,0xad0b10 */
    rep_movsd(c);  /* 0046b70c MOVSD.REP */
    c->r[1] = rd32((c->r[0] + 0x8u));  /* 0046b70e MOV ECX,dword ptr [EAX + 0x8] */
    c->r[2] = rd32(0xb482d0u);  /* 0046b711 MOV EDX,dword ptr [0xb482d0] */
    {   /* 0046b717 ADD ECX,0x13c */
        uint32_t a_ = c->r[1], b_ = 0x13cu;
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
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 0046b71d MOV dword ptr [ECX],EDX */
    c->r[2] = rd32(0xb482d4u);  /* 0046b71f MOV EDX,dword ptr [0xb482d4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 0046b725 MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32(0xb482d8u);  /* 0046b728 MOV EDX,dword ptr [0xb482d8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 0046b72e MOV dword ptr [ECX + 0x8],EDX */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 0046b731 MOV EAX,dword ptr [EAX + 0x8] */
    c->r[7] = rd32((c->r[0] + 0xcu));  /* 0046b734 MOV EDI,dword ptr [EAX + 0xc] */
    {   /* 0046b737 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x46b739u; recomp_jump(c, 0x46b7a6u); return; }  /* 0046b739 JE 0x46b7a6 */
    c->eip = 0x46b739u; recomp_jump(c, 0x46b73bu); return;
}
__attribute__((noinline)) void fn_0046b73b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 0046b73b MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 0046b73d MOV ECX,EDI */
    {   /* 0046b73f CALL dword ptr [EDX + 0x4] */
        uint32_t t_ = rd32((c->r[2] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x46b742u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x46b73fu; recomp_jump(c, 0x46b742u); return;
}
__attribute__((noinline)) void fn_0046b742(X86 *RECOMP_CTX c) {
    {   /* 0046b742 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x46b744u; recomp_jump(c, 0x46b754u); return; }  /* 0046b744 JE 0x46b754 */
    c->eip = 0x46b744u; recomp_jump(c, 0x46b746u); return;
}
__attribute__((noinline)) void fn_0046b746(X86 *RECOMP_CTX c) {
    {   /* 0046b746 CMP EAX,0xb48a94 */
        uint32_t a_ = c->r[0], b_ = 0xb48a94u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x46b74bu; recomp_jump(c, 0x46b7a9u); return; }  /* 0046b74b JE 0x46b7a9 */
    c->eip = 0x46b74bu; recomp_jump(c, 0x46b74du); return;
}
bool unit_0046b52f(X86* c, uint32_t va) {
    switch (va) {
    case 0x46b52f: fn_0046b52f(c); return true;
    case 0x46b543: fn_0046b543(c); return true;
    case 0x46b54f: fn_0046b54f(c); return true;
    case 0x46b570: fn_0046b570(c); return true;
    case 0x46b577: fn_0046b577(c); return true;
    case 0x46b57f: fn_0046b57f(c); return true;
    case 0x46b588: fn_0046b588(c); return true;
    case 0x46b58f: fn_0046b58f(c); return true;
    case 0x46b590: fn_0046b590(c); return true;
    case 0x46b598: fn_0046b598(c); return true;
    case 0x46b5a4: fn_0046b5a4(c); return true;
    case 0x46b5ab: fn_0046b5ab(c); return true;
    case 0x46b5b9: fn_0046b5b9(c); return true;
    case 0x46b5c2: fn_0046b5c2(c); return true;
    case 0x46b5cc: fn_0046b5cc(c); return true;
    case 0x46b5d4: fn_0046b5d4(c); return true;
    case 0x46b5d9: fn_0046b5d9(c); return true;
    case 0x46b5e7: fn_0046b5e7(c); return true;
    case 0x46b5f2: fn_0046b5f2(c); return true;
    case 0x46b600: fn_0046b600(c); return true;
    case 0x46b614: fn_0046b614(c); return true;
    case 0x46b617: fn_0046b617(c); return true;
    case 0x46b619: fn_0046b619(c); return true;
    case 0x46b623: fn_0046b623(c); return true;
    case 0x46b62d: fn_0046b62d(c); return true;
    case 0x46b637: fn_0046b637(c); return true;
    case 0x46b641: fn_0046b641(c); return true;
    case 0x46b646: fn_0046b646(c); return true;
    case 0x46b650: fn_0046b650(c); return true;
    case 0x46b655: fn_0046b655(c); return true;
    case 0x46b660: fn_0046b660(c); return true;
    case 0x46b667: fn_0046b667(c); return true;
    case 0x46b66e: fn_0046b66e(c); return true;
    case 0x46b678: fn_0046b678(c); return true;
    case 0x46b685: fn_0046b685(c); return true;
    case 0x46b691: fn_0046b691(c); return true;
    case 0x46b6a0: fn_0046b6a0(c); return true;
    case 0x46b6d0: fn_0046b6d0(c); return true;
    case 0x46b6dd: fn_0046b6dd(c); return true;
    case 0x46b73b: fn_0046b73b(c); return true;
    case 0x46b742: fn_0046b742(c); return true;
    case 0x46b746: fn_0046b746(c); return true;
    default: return false;
    }
}
