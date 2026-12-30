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
__attribute__((noinline)) void fn_00500001(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00500001 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00500005 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 00500009 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050000a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050000c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050000d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050000e CALL 0x4ed6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500013u);
        recomp_call(c, 0x4ed6d0u);
    }
    c->eip = 0x50000eu; recomp_jump(c, 0x500013u); return;
}
__attribute__((noinline)) void fn_00500013(X86 *RECOMP_CTX c) {
    {   /* 00500013 ADD ESP,0x10 */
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
    {   /* 00500016 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500017 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500018 RET */
}
__attribute__((noinline)) void fn_00500020(X86 *RECOMP_CTX c) {
    {   /* 00500020 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500021 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00500025 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00500029 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0050002a MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 0050002e LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00500032 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500033 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500037 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00500038 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0050003c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0050003d MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00500041 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500042 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500046 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500047 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500048 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500049 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0050004a MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00500052 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500057u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500052u; recomp_jump(c, 0x500057u); return;
}
__attribute__((noinline)) void fn_00500057(X86 *RECOMP_CTX c) {
    {   /* 00500057 ADD ESP,0x20 */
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
    {   /* 0050005a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50005cu; recomp_jump(c, 0x500061u); return; }  /* 0050005c JNE 0x500061 */
    c->eip = 0x50005cu; recomp_jump(c, 0x50005eu); return;
}
__attribute__((noinline)) void fn_0050005e(X86 *RECOMP_CTX c) {
    {   /* 0050005e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050005f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500060 RET */
}
__attribute__((noinline)) void fn_00500061(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00500061 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00500065 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 00500069 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050006a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050006c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050006d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050006e CALL 0x4ed750 */
        c->r[4] -= 4; wr32(c->r[4], 0x500073u);
        recomp_call(c, 0x4ed750u);
    }
    c->eip = 0x50006eu; recomp_jump(c, 0x500073u); return;
}
__attribute__((noinline)) void fn_00500073(X86 *RECOMP_CTX c) {
    {   /* 00500073 ADD ESP,0x10 */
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
    {   /* 00500076 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500077 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500078 RET */
}
__attribute__((noinline)) void fn_00500080(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00500080 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00500084 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 00500085 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 00500089 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050008a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050008c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050008e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050008f CALL 0x4ed7c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500094u);
        recomp_call(c, 0x4ed7c0u);
    }
    c->eip = 0x50008fu; recomp_jump(c, 0x500094u); return;
}
__attribute__((noinline)) void fn_00500094(X86 *RECOMP_CTX c) {
    {   /* 00500094 ADD ESP,0x10 */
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
    {   /* 00500097 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x500099u; recomp_jump(c, 0x50009du); return; }  /* 00500099 JNE 0x50009d */
    c->eip = 0x500099u; recomp_jump(c, 0x50009bu); return;
}
__attribute__((noinline)) void fn_0050009b(X86 *RECOMP_CTX c) {
    {   /* 0050009b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050009c RET */
}
__attribute__((noinline)) void fn_0050009d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 0050009d MOV AL,byte ptr [0xadb894] */
    {   /* 005000a2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5000a4u; recomp_jump(c, 0x5000bbu); return; }  /* 005000a4 JE 0x5000bb */
    c->eip = 0x5000a4u; recomp_jump(c, 0x5000a6u); return;
}
__attribute__((noinline)) void fn_005000a6(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 005000a6 FLD double ptr [ESI] */
    {   /* 005000a8 SUB ESP,0x8 */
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
    {   /* 005000ab FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 005000ae PUSH 0xa08618 */
        uint32_t v_ = 0xa08618u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005000b3 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5000b8u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x5000b3u; recomp_jump(c, 0x5000b8u); return;
}
__attribute__((noinline)) void fn_005000b8(X86 *RECOMP_CTX c) {
    {   /* 005000b8 ADD ESP,0xc */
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
    c->eip = 0x5000b8u; recomp_jump(c, 0x5000bbu); return;
}
__attribute__((noinline)) void fn_005000bb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005000bb MOV AL,0x1 */
    {   /* 005000bd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005000be RET */
}
__attribute__((noinline)) void fn_005000c0(X86 *RECOMP_CTX c) {
    {   /* 005000c0 SUB ESP,0x8 */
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
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 005000c3 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 005000c7 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 005000cb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 005000cc MOV ESI,dword ptr [ESP + 0x18] */
    c->r[0] = (c->r[4] + 0x8u);  /* 005000d0 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 005000d4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 005000d5 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 005000d9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 005000da MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 005000de PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 005000df MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 005000e3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 005000e4 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 005000e8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005000e9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005000ea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005000eb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 005000ec MOV dword ptr [ESP + 0x28],0x0 */
    {   /* 005000f4 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5000f9u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5000f4u; recomp_jump(c, 0x5000f9u); return;
}
__attribute__((noinline)) void fn_005000f9(X86 *RECOMP_CTX c) {
    {   /* 005000f9 ADD ESP,0x20 */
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
    {   /* 005000fc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5000feu; recomp_jump(c, 0x500105u); return; }  /* 005000fe JNE 0x500105 */
    c->eip = 0x5000feu; recomp_jump(c, 0x500100u); return;
}
__attribute__((noinline)) void fn_00500100(X86 *RECOMP_CTX c) {
    {   /* 00500100 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500101 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500104 RET */
}
__attribute__((noinline)) void fn_00500105(X86 *RECOMP_CTX c) {
    {   /* 00500105 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500107u; recomp_jump(c, 0x5001c7u); return; }  /* 00500107 JE 0x5001c7 */
    c->eip = 0x500107u; recomp_jump(c, 0x50010du); return;
}
__attribute__((noinline)) void fn_0050010d(X86 *RECOMP_CTX c) {
    {   /* 0050010d PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050010f MOV ECX,ESI */
    {   /* 00500111 CALL 0x4ce650 */
        c->r[4] -= 4; wr32(c->r[4], 0x500116u);
        recomp_call(c, 0x4ce650u);
    }
    c->eip = 0x500111u; recomp_jump(c, 0x500116u); return;
}
__attribute__((noinline)) void fn_00500116(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x7u), (uint8_t)((uint8_t)c->r[0]));  /* 00500116 MOV byte ptr [ESP + 0x7],AL */
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0050011a MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 0050011e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 00500120 MOV ECX,ESI */
    {   /* 00500122 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x500124u; recomp_jump(c, 0x50012du); return; }  /* 00500124 JE 0x50012d */
    c->eip = 0x500124u; recomp_jump(c, 0x500126u); return;
}
__attribute__((noinline)) void fn_00500126(X86 *RECOMP_CTX c) {
    {   /* 00500126 CALL 0x4ce660 */
        c->r[4] -= 4; wr32(c->r[4], 0x50012bu);
        recomp_call(c, 0x4ce660u);
    }
    c->eip = 0x500126u; recomp_jump(c, 0x50012bu); return;
}
__attribute__((noinline)) void fn_0050012b(X86 *RECOMP_CTX c) {
    c->eip = 0x50012bu; recomp_jump(c, 0x500132u); return;  /* 0050012b JMP 0x500132 */
}
__attribute__((noinline)) void fn_0050012d(X86 *RECOMP_CTX c) {
    {   /* 0050012d CALL 0x4ce6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500132u);
        recomp_call(c, 0x4ce6d0u);
    }
    c->eip = 0x50012du; recomp_jump(c, 0x500132u); return;
}
__attribute__((noinline)) void fn_00500132(X86 *RECOMP_CTX c) {
    {   /* 00500132 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500133 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500134 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500136 MOV ECX,ESI */
    {   /* 00500138 CALL 0x4ce650 */
        c->r[4] -= 4; wr32(c->r[4], 0x50013du);
        recomp_call(c, 0x4ce650u);
    }
    c->eip = 0x500138u; recomp_jump(c, 0x50013du); return;
}
__attribute__((noinline)) void fn_0050013d(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0050013d MOV EDX,dword ptr [ESI] */
    {   /* 0050013f PUSH 0x1000000 */
        uint32_t v_ = 0x1000000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500144 MOV ECX,ESI */
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 00500146 MOV BL,AL */
    {   /* 00500148 CALL dword ptr [EDX + 0x44] */
        uint32_t t_ = rd32((c->r[2] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x50014bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500148u; recomp_jump(c, 0x50014bu); return;
}
__attribute__((noinline)) void fn_0050014b(X86 *RECOMP_CTX c) {
    c->r[7] = (c->r[6] + 0x44u);  /* 0050014b LEA EDI,dword ptr [ESI + 0x44] */
    c->r[1] = c->r[7];  /* 0050014e MOV ECX,EDI */
    {   /* 00500150 CALL 0x41f9b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500155u);
        recomp_call(c, 0x41f9b0u);
    }
    c->eip = 0x500150u; recomp_jump(c, 0x500155u); return;
}
__attribute__((noinline)) void fn_00500155(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00500155 MOV ECX,EDI */
    {   /* 00500157 CALL 0x41f6e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50015cu);
        recomp_call(c, 0x41f6e0u);
    }
    c->eip = 0x500157u; recomp_jump(c, 0x50015cu); return;
}
__attribute__((noinline)) void fn_0050015c(X86 *RECOMP_CTX c) {
    {   /* 0050015c CMP byte ptr [ESP + 0xf],BL */
        uint32_t ad_ = (c->r[4] + 0xfu);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[3];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500160u; recomp_jump(c, 0x50018au); return; }  /* 00500160 JE 0x50018a */
    c->eip = 0x500160u; recomp_jump(c, 0x500162u); return;
}
__attribute__((noinline)) void fn_00500162(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad7800u);  /* 00500162 MOV ECX,dword ptr [0xad7800] */
    {   /* 00500168 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050016a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050016b CALL 0x453ce0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500170u);
        recomp_call(c, 0x453ce0u);
    }
    c->eip = 0x50016bu; recomp_jump(c, 0x500170u); return;
}
__attribute__((noinline)) void fn_00500170(X86 *RECOMP_CTX c) {
    {   /* 00500170 TEST EAX,0x40000 */
        uint32_t r_ = (c->r[0] & 0x40000u) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 00500175 MOV ECX,ESI */
    {   /* 00500177 PUSH 0x40000 */
        uint32_t v_ = 0x40000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x50017cu; recomp_jump(c, 0x500185u); return; }  /* 0050017c JE 0x500185 */
    c->eip = 0x50017cu; recomp_jump(c, 0x50017eu); return;
}
__attribute__((noinline)) void fn_0050017e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0050017e MOV EAX,dword ptr [ESI] */
    {   /* 00500180 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x500183u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500180u; recomp_jump(c, 0x500183u); return;
}
__attribute__((noinline)) void fn_00500183(X86 *RECOMP_CTX c) {
    c->eip = 0x500183u; recomp_jump(c, 0x50018au); return;  /* 00500183 JMP 0x50018a */
}
__attribute__((noinline)) void fn_00500185(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00500185 MOV EDX,dword ptr [ESI] */
    {   /* 00500187 CALL dword ptr [EDX + 0x40] */
        uint32_t t_ = rd32((c->r[2] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x50018au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500187u; recomp_jump(c, 0x50018au); return;
}
__attribute__((noinline)) void fn_0050018a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 0050018a MOV EAX,dword ptr [ESI] */
    {   /* 0050018c PUSH 0x80000 */
        uint32_t v_ = 0x80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500191 MOV ECX,ESI */
    {   /* 00500193 CALL dword ptr [EAX + 0x44] */
        uint32_t t_ = rd32((c->r[0] + 0x44u));
        c->r[4] -= 4; wr32(c->r[4], 0x500196u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500193u; recomp_jump(c, 0x500196u); return;
}
__attribute__((noinline)) void fn_00500196(X86 *RECOMP_CTX c) {
    {   /* 00500196 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500198 MOV ECX,ESI */
    {   /* 0050019a CALL 0x4cd5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50019fu);
        recomp_call(c, 0x4cd5f0u);
    }
    c->eip = 0x50019au; recomp_jump(c, 0x50019fu); return;
}
__attribute__((noinline)) void fn_0050019f(X86 *RECOMP_CTX c) {
    {   /* 0050019f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5001a1u; recomp_jump(c, 0x5001b5u); return; }  /* 005001a1 JE 0x5001b5 */
    c->eip = 0x5001a1u; recomp_jump(c, 0x5001a3u); return;
}
__attribute__((noinline)) void fn_005001a3(X86 *RECOMP_CTX c) {
    {   /* 005001a3 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5001a5u; recomp_jump(c, 0x5001c5u); return; }  /* 005001a5 JNE 0x5001c5 */
    c->eip = 0x5001a5u; recomp_jump(c, 0x5001a7u); return;
}
__attribute__((noinline)) void fn_005001a7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005001a7 MOV EDX,dword ptr [ESI] */
    {   /* 005001a9 PUSH 0x80000 */
        uint32_t v_ = 0x80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005001ae MOV ECX,ESI */
    {   /* 005001b0 CALL dword ptr [EDX + 0x40] */
        uint32_t t_ = rd32((c->r[2] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x5001b3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5001b0u; recomp_jump(c, 0x5001b3u); return;
}
__attribute__((noinline)) void fn_005001b3(X86 *RECOMP_CTX c) {
    c->eip = 0x5001b3u; recomp_jump(c, 0x5001c5u); return;  /* 005001b3 JMP 0x5001c5 */
}
__attribute__((noinline)) void fn_005001b5(X86 *RECOMP_CTX c) {
    {   /* 005001b5 TEST BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] & (uint8_t)c->r[3]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5001b7u; recomp_jump(c, 0x5001c5u); return; }  /* 005001b7 JE 0x5001c5 */
    c->eip = 0x5001b7u; recomp_jump(c, 0x5001b9u); return;
}
__attribute__((noinline)) void fn_005001b9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 005001b9 MOV EAX,dword ptr [ESI] */
    {   /* 005001bb PUSH 0x80000 */
        uint32_t v_ = 0x80000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005001c0 MOV ECX,ESI */
    {   /* 005001c2 CALL dword ptr [EAX + 0x40] */
        uint32_t t_ = rd32((c->r[0] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x5001c5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5001c2u; recomp_jump(c, 0x5001c5u); return;
}
__attribute__((noinline)) void fn_005001c5(X86 *RECOMP_CTX c) {
    {   /* 005001c5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005001c6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5001c6u; recomp_jump(c, 0x5001c7u); return;
}
__attribute__((noinline)) void fn_005001c7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 005001c7 MOV AL,byte ptr [0xadb894] */
    {   /* 005001cc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5001ceu; recomp_jump(c, 0x5001e2u); return; }  /* 005001ce JE 0x5001e2 */
    c->eip = 0x5001ceu; recomp_jump(c, 0x5001d0u); return;
}
__attribute__((noinline)) void fn_005001d0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 005001d0 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 005001d4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005001d5 PUSH 0xa08634 */
        uint32_t v_ = 0xa08634u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005001da CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5001dfu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x5001dau; recomp_jump(c, 0x5001dfu); return;
}
__attribute__((noinline)) void fn_005001df(X86 *RECOMP_CTX c) {
    {   /* 005001df ADD ESP,0x8 */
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
    c->eip = 0x5001dfu; recomp_jump(c, 0x5001e2u); return;
}
__attribute__((noinline)) void fn_005001e2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005001e2 MOV AL,0x1 */
    {   /* 005001e4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005001e5 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005001e8 RET */
}
__attribute__((noinline)) void fn_005001f0(X86 *RECOMP_CTX c) {
    {   /* 005001f0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005001f1 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005001f5 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 005001f9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 005001fa MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 005001fe LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00500202 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500203 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500207 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00500208 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0050020c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0050020d MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00500211 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500212 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500216 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500217 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500218 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500219 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0050021a MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00500222 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500227u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500222u; recomp_jump(c, 0x500227u); return;
}
__attribute__((noinline)) void fn_00500227(X86 *RECOMP_CTX c) {
    {   /* 00500227 ADD ESP,0x20 */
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
    {   /* 0050022a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50022cu; recomp_jump(c, 0x500231u); return; }  /* 0050022c JNE 0x500231 */
    c->eip = 0x50022cu; recomp_jump(c, 0x50022eu); return;
}
__attribute__((noinline)) void fn_0050022e(X86 *RECOMP_CTX c) {
    {   /* 0050022e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050022f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500230 RET */
}
__attribute__((noinline)) void fn_00500231(X86 *RECOMP_CTX c) {
    {   /* 00500231 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500233u; recomp_jump(c, 0x50029eu); return; }  /* 00500233 JE 0x50029e */
    c->eip = 0x500233u; recomp_jump(c, 0x500235u); return;
}
__attribute__((noinline)) void fn_00500235(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00500235 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00500239 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 0050023b MOV ECX,ESI */
    if (c->eflags_zf) { c->eip = 0x50023du; recomp_jump(c, 0x500271u); return; }  /* 0050023d JE 0x500271 */
    c->eip = 0x50023du; recomp_jump(c, 0x50023fu); return;
}
__attribute__((noinline)) void fn_0050023f(X86 *RECOMP_CTX c) {
    {   /* 0050023f CALL 0x4d3590 */
        c->r[4] -= 4; wr32(c->r[4], 0x500244u);
        recomp_call(c, 0x4d3590u);
    }
    c->eip = 0x50023fu; recomp_jump(c, 0x500244u); return;
}
__attribute__((noinline)) void fn_00500244(X86 *RECOMP_CTX c) {
    {   /* 00500244 CMP EAX,0x2 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x500247u; recomp_jump(c, 0x500258u); return; }  /* 00500247 JLE 0x500258 */
    c->eip = 0x500247u; recomp_jump(c, 0x500249u); return;
}
__attribute__((noinline)) void fn_00500249(X86 *RECOMP_CTX c) {
    {   /* 00500249 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050024b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050024d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050024f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500251 MOV ECX,ESI */
    {   /* 00500253 CALL 0x4d2580 */
        c->r[4] -= 4; wr32(c->r[4], 0x500258u);
        recomp_call(c, 0x4d2580u);
    }
    c->eip = 0x500253u; recomp_jump(c, 0x500258u); return;
}
__attribute__((noinline)) void fn_00500258(X86 *RECOMP_CTX c) {
    {   /* 00500258 PUSH 0x9ef90c */
        uint32_t v_ = 0x9ef90cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050025d MOV ECX,ESI */
    {   /* 0050025f CALL 0x4cf400 */
        c->r[4] -= 4; wr32(c->r[4], 0x500264u);
        recomp_call(c, 0x4cf400u);
    }
    c->eip = 0x50025fu; recomp_jump(c, 0x500264u); return;
}
__attribute__((noinline)) void fn_00500264(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 00500264 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 00500267 CALL 0x41f9b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50026cu);
        recomp_call(c, 0x41f9b0u);
    }
    c->eip = 0x500267u; recomp_jump(c, 0x50026cu); return;
}
__attribute__((noinline)) void fn_0050026c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050026c MOV AL,0x1 */
    {   /* 0050026e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050026f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500270 RET */
}
__attribute__((noinline)) void fn_00500271(X86 *RECOMP_CTX c) {
    {   /* 00500271 CALL 0x4d3590 */
        c->r[4] -= 4; wr32(c->r[4], 0x500276u);
        recomp_call(c, 0x4d3590u);
    }
    c->eip = 0x500271u; recomp_jump(c, 0x500276u); return;
}
__attribute__((noinline)) void fn_00500276(X86 *RECOMP_CTX c) {
    {   /* 00500276 CMP EAX,0x3 */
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
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x500279u; recomp_jump(c, 0x50028au); return; }  /* 00500279 JGE 0x50028a */
    c->eip = 0x500279u; recomp_jump(c, 0x50027bu); return;
}
__attribute__((noinline)) void fn_0050027b(X86 *RECOMP_CTX c) {
    {   /* 0050027b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050027d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050027f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500281 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500283 MOV ECX,ESI */
    {   /* 00500285 CALL 0x4d2580 */
        c->r[4] -= 4; wr32(c->r[4], 0x50028au);
        recomp_call(c, 0x4d2580u);
    }
    c->eip = 0x500285u; recomp_jump(c, 0x50028au); return;
}
__attribute__((noinline)) void fn_0050028a(X86 *RECOMP_CTX c) {
    {   /* 0050028a PUSH 0xa00a54 */
        uint32_t v_ = 0xa00a54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050028f MOV ECX,ESI */
    {   /* 00500291 CALL 0x4cf400 */
        c->r[4] -= 4; wr32(c->r[4], 0x500296u);
        recomp_call(c, 0x4cf400u);
    }
    c->eip = 0x500291u; recomp_jump(c, 0x500296u); return;
}
__attribute__((noinline)) void fn_00500296(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 00500296 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 00500299 CALL 0x41f9b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50029eu);
        recomp_call(c, 0x41f9b0u);
    }
    c->eip = 0x500299u; recomp_jump(c, 0x50029eu); return;
}
__attribute__((noinline)) void fn_0050029e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050029e MOV AL,0x1 */
    {   /* 005002a0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005002a1 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005002a2 RET */
}
__attribute__((noinline)) void fn_005002b0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005002b0 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005002b6 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5002b8u; recomp_jump(c, 0x5002e4u); return; }  /* 005002b8 JE 0x5002e4 */
    c->eip = 0x5002b8u; recomp_jump(c, 0x5002bau); return;
}
__attribute__((noinline)) void fn_005002ba(X86 *RECOMP_CTX c) {
    {   /* 005002ba PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005002bb CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5002c0u);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x5002bbu; recomp_jump(c, 0x5002c0u); return;
}
__attribute__((noinline)) void fn_005002c0(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005002c0 MOV ESI,EAX */
    c->r[1] = c->r[6];  /* 005002c2 MOV ECX,ESI */
    {   /* 005002c4 CALL 0x5116e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5002c9u);
        recomp_call(c, 0x5116e0u);
    }
    c->eip = 0x5002c4u; recomp_jump(c, 0x5002c9u); return;
}
__attribute__((noinline)) void fn_005002c9(X86 *RECOMP_CTX c) {
    {   /* 005002c9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5002cbu; recomp_jump(c, 0x5002dau); return; }  /* 005002cb JNE 0x5002da */
    c->eip = 0x5002cbu; recomp_jump(c, 0x5002cdu); return;
}
__attribute__((noinline)) void fn_005002cd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005002cd MOV ECX,dword ptr [0xad51d4] */
    {   /* 005002d3 CALL 0x64a1b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5002d8u);
        recomp_call(c, 0x64a1b0u);
    }
    c->eip = 0x5002d3u; recomp_jump(c, 0x5002d8u); return;
}
__attribute__((noinline)) void fn_005002d8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005002d8 MOV ESI,EAX */
    c->eip = 0x5002d8u; recomp_jump(c, 0x5002dau); return;
}
__attribute__((noinline)) void fn_005002da(X86 *RECOMP_CTX c) {
    {   /* 005002da PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005002db CALL 0x56def0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5002e0u);
        recomp_call(c, 0x56def0u);
    }
    c->eip = 0x5002dbu; recomp_jump(c, 0x5002e0u); return;
}
__attribute__((noinline)) void fn_005002e0(X86 *RECOMP_CTX c) {
    {   /* 005002e0 ADD ESP,0x4 */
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
    {   /* 005002e3 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x5002e3u; recomp_jump(c, 0x5002e4u); return;
}
__attribute__((noinline)) void fn_005002e4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005002e4 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005002e6 RET */
}
__attribute__((noinline)) void fn_005002f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 005002f0 MOV EAX,dword ptr [0xad51d4] */
    {   /* 005002f5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5002f7u; recomp_jump(c, 0x5002feu); return; }  /* 005002f7 JE 0x5002fe */
    c->eip = 0x5002f7u; recomp_jump(c, 0x5002f9u); return;
}
__attribute__((noinline)) void fn_005002f9(X86 *RECOMP_CTX c) {
    {   /* 005002f9 CALL 0x56ed20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5002feu);
        recomp_call(c, 0x56ed20u);
    }
    c->eip = 0x5002f9u; recomp_jump(c, 0x5002feu); return;
}
__attribute__((noinline)) void fn_005002fe(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005002fe MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500300 RET */
}
__attribute__((noinline)) void fn_00500310(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00500310 MOV EAX,dword ptr [0xad51d4] */
    {   /* 00500315 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500317u; recomp_jump(c, 0x50031eu); return; }  /* 00500317 JE 0x50031e */
    c->eip = 0x500317u; recomp_jump(c, 0x500319u); return;
}
__attribute__((noinline)) void fn_00500319(X86 *RECOMP_CTX c) {
    {   /* 00500319 CALL 0x56de80 */
        c->r[4] -= 4; wr32(c->r[4], 0x50031eu);
        recomp_call(c, 0x56de80u);
    }
    c->eip = 0x500319u; recomp_jump(c, 0x50031eu); return;
}
__attribute__((noinline)) void fn_0050031e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050031e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500320 RET */
}
__attribute__((noinline)) void fn_00500330(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00500330 MOV EAX,dword ptr [0xad51d4] */
    {   /* 00500335 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500337u; recomp_jump(c, 0x50033eu); return; }  /* 00500337 JE 0x50033e */
    c->eip = 0x500337u; recomp_jump(c, 0x500339u); return;
}
__attribute__((noinline)) void fn_00500339(X86 *RECOMP_CTX c) {
    {   /* 00500339 CALL 0x5c90b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50033eu);
        recomp_call(c, 0x5c90b0u);
    }
    c->eip = 0x500339u; recomp_jump(c, 0x50033eu); return;
}
__attribute__((noinline)) void fn_0050033e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050033e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500340 RET */
}
__attribute__((noinline)) void fn_00500350(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00500350 MOV EAX,dword ptr [0xad51d4] */
    {   /* 00500355 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500357u; recomp_jump(c, 0x50035eu); return; }  /* 00500357 JE 0x50035e */
    c->eip = 0x500357u; recomp_jump(c, 0x500359u); return;
}
__attribute__((noinline)) void fn_00500359(X86 *RECOMP_CTX c) {
    {   /* 00500359 CALL 0x594810 */
        c->r[4] -= 4; wr32(c->r[4], 0x50035eu);
        recomp_call(c, 0x594810u);
    }
    c->eip = 0x500359u; recomp_jump(c, 0x50035eu); return;
}
__attribute__((noinline)) void fn_0050035e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050035e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500360 RET */
}
__attribute__((noinline)) void fn_00500370(X86 *RECOMP_CTX c) {
    {   /* 00500370 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500371 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00500375 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00500379 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0050037a MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 0050037e LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00500382 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500383 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500387 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00500388 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0050038c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0050038d MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00500391 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500392 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500396 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500397 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500398 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500399 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0050039a MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 005003a2 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5003a7u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5003a2u; recomp_jump(c, 0x5003a7u); return;
}
__attribute__((noinline)) void fn_005003a7(X86 *RECOMP_CTX c) {
    {   /* 005003a7 ADD ESP,0x20 */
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
    {   /* 005003aa TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5003acu; recomp_jump(c, 0x5003b1u); return; }  /* 005003ac JNE 0x5003b1 */
    c->eip = 0x5003acu; recomp_jump(c, 0x5003aeu); return;
}
__attribute__((noinline)) void fn_005003ae(X86 *RECOMP_CTX c) {
    {   /* 005003ae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005003af POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005003b0 RET */
}
__attribute__((noinline)) void fn_005003b1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005003b1 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 005003b5 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 005003b9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005003ba PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005003bc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005003bd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005003be CALL 0x4ed7f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5003c3u);
        recomp_call(c, 0x4ed7f0u);
    }
    c->eip = 0x5003beu; recomp_jump(c, 0x5003c3u); return;
}
__attribute__((noinline)) void fn_005003c3(X86 *RECOMP_CTX c) {
    {   /* 005003c3 ADD ESP,0x10 */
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
    {   /* 005003c6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005003c7 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005003c8 RET */
}
__attribute__((noinline)) void fn_005003d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005003d0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005003d4 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005003d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005003d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005003db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005003dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005003de CALL 0x4ed850 */
        c->r[4] -= 4; wr32(c->r[4], 0x5003e3u);
        recomp_call(c, 0x4ed850u);
    }
    c->eip = 0x5003deu; recomp_jump(c, 0x5003e3u); return;
}
__attribute__((noinline)) void fn_005003e3(X86 *RECOMP_CTX c) {
    {   /* 005003e3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005003e6 RET */
}
__attribute__((noinline)) void fn_005003f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005003f0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005003f4 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005003f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005003f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005003fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005003fd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005003fe CALL 0x4ed880 */
        c->r[4] -= 4; wr32(c->r[4], 0x500403u);
        recomp_call(c, 0x4ed880u);
    }
    c->eip = 0x5003feu; recomp_jump(c, 0x500403u); return;
}
__attribute__((noinline)) void fn_00500403(X86 *RECOMP_CTX c) {
    {   /* 00500403 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500406 RET */
}
__attribute__((noinline)) void fn_00500410(X86 *RECOMP_CTX c) {
    {   /* 00500410 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500411 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00500415 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00500419 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0050041a MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 0050041e LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00500422 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500423 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500427 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00500428 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0050042c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0050042d MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00500431 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500432 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500436 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500437 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500438 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500439 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0050043a MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00500442 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500447u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500442u; recomp_jump(c, 0x500447u); return;
}
__attribute__((noinline)) void fn_00500447(X86 *RECOMP_CTX c) {
    {   /* 00500447 ADD ESP,0x20 */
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
    {   /* 0050044a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50044cu; recomp_jump(c, 0x500451u); return; }  /* 0050044c JNE 0x500451 */
    c->eip = 0x50044cu; recomp_jump(c, 0x50044eu); return;
}
__attribute__((noinline)) void fn_0050044e(X86 *RECOMP_CTX c) {
    {   /* 0050044e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050044f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500450 RET */
}
__attribute__((noinline)) void fn_00500451(X86 *RECOMP_CTX c) {
    {   /* 00500451 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500453u; recomp_jump(c, 0x5004bau); return; }  /* 00500453 JE 0x5004ba */
    c->eip = 0x500453u; recomp_jump(c, 0x500455u); return;
}
__attribute__((noinline)) void fn_00500455(X86 *RECOMP_CTX c) {
    {   /* 00500455 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500456 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500458 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050045d PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500462 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500464 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500465 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x50046au);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x500465u; recomp_jump(c, 0x50046au); return;
}
__attribute__((noinline)) void fn_0050046a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 0050046a MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 0050046e ADD ESP,0x14 */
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
    {   /* 00500471 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 00500473 MOV EDI,EAX */
    if (c->eflags_zf) { c->eip = 0x500475u; recomp_jump(c, 0x5004b9u); return; }  /* 00500475 JE 0x5004b9 */
    c->eip = 0x500475u; recomp_jump(c, 0x500477u); return;
}
__attribute__((noinline)) void fn_00500477(X86 *RECOMP_CTX c) {
    {   /* 00500477 CALL 0x5d4f50 */
        c->r[4] -= 4; wr32(c->r[4], 0x50047cu);
        recomp_call(c, 0x5d4f50u);
    }
    c->eip = 0x500477u; recomp_jump(c, 0x50047cu); return;
}
__attribute__((noinline)) void fn_0050047c(X86 *RECOMP_CTX c) {
    {   /* 0050047c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50047eu; recomp_jump(c, 0x5004b9u); return; }  /* 0050047e JE 0x5004b9 */
    c->eip = 0x50047eu; recomp_jump(c, 0x500480u); return;
}
__attribute__((noinline)) void fn_00500480(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00500480 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[6] = rd32((c->r[1] + 0x58u));  /* 00500484 MOV ESI,dword ptr [ECX + 0x58] */
    c->r[2] = rd32(c->r[6]);  /* 00500487 MOV EDX,dword ptr [ESI] */
    {   /* 00500489 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = rd32(c->r[7]);  /* 0050048a MOV EBX,dword ptr [EDI] */
    c->r[1] = c->r[6];  /* 0050048c MOV ECX,ESI */
    {   /* 0050048e CALL dword ptr [EDX + 0x378] */
        uint32_t t_ = rd32((c->r[2] + 0x378u));
        c->r[4] -= 4; wr32(c->r[4], 0x500494u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50048eu; recomp_jump(c, 0x500494u); return;
}
__attribute__((noinline)) void fn_00500494(X86 *RECOMP_CTX c) {
    {   /* 00500494 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->r[6]);  /* 00500495 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00500497 MOV ECX,ESI */
    {   /* 00500499 CALL dword ptr [EAX + 0x37c] */
        uint32_t t_ = rd32((c->r[0] + 0x37cu));
        c->r[4] -= 4; wr32(c->r[4], 0x50049fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500499u; recomp_jump(c, 0x50049fu); return;
}
__attribute__((noinline)) void fn_0050049f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0050049f MOV EDX,dword ptr [ESI] */
    {   /* 005004a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005004a2 MOV ECX,ESI */
    {   /* 005004a4 CALL dword ptr [EDX + 0x374] */
        uint32_t t_ = rd32((c->r[2] + 0x374u));
        c->r[4] -= 4; wr32(c->r[4], 0x5004aau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5004a4u; recomp_jump(c, 0x5004aau); return;
}
__attribute__((noinline)) void fn_005004aa(X86 *RECOMP_CTX c) {
    {   /* 005004aa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005004ab MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005004af PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005004b0 MOV ECX,EDI */
    {   /* 005004b2 CALL dword ptr [EBX + 0x300] */
        uint32_t t_ = rd32((c->r[3] + 0x300u));
        c->r[4] -= 4; wr32(c->r[4], 0x5004b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5004b2u; recomp_jump(c, 0x5004b8u); return;
}
__attribute__((noinline)) void fn_005004b8(X86 *RECOMP_CTX c) {
    {   /* 005004b8 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x5004b8u; recomp_jump(c, 0x5004b9u); return;
}
__attribute__((noinline)) void fn_005004b9(X86 *RECOMP_CTX c) {
    {   /* 005004b9 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x5004b9u; recomp_jump(c, 0x5004bau); return;
}
__attribute__((noinline)) void fn_005004ba(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005004ba MOV AL,0x1 */
    {   /* 005004bc POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005004bd POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005004be RET */
}
__attribute__((noinline)) void fn_005004c0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005004c0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005004c4 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005004c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005004c9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005004cb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005004cd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005004ce CALL 0x4ed8b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5004d3u);
        recomp_call(c, 0x4ed8b0u);
    }
    c->eip = 0x5004ceu; recomp_jump(c, 0x5004d3u); return;
}
__attribute__((noinline)) void fn_005004d3(X86 *RECOMP_CTX c) {
    {   /* 005004d3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005004d6 RET */
}
__attribute__((noinline)) void fn_005004e0(X86 *RECOMP_CTX c) {
    {   /* 005004e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005004e1 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005004e5 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 005004e9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 005004ea MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 005004ee LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 005004f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005004f3 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005004f7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 005004f8 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 005004fc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 005004fd MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00500501 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500502 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500506 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500507 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500508 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500509 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0050050a MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00500512 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500517u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500512u; recomp_jump(c, 0x500517u); return;
}
__attribute__((noinline)) void fn_00500517(X86 *RECOMP_CTX c) {
    {   /* 00500517 ADD ESP,0x20 */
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
    {   /* 0050051a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50051cu; recomp_jump(c, 0x500521u); return; }  /* 0050051c JNE 0x500521 */
    c->eip = 0x50051cu; recomp_jump(c, 0x50051eu); return;
}
__attribute__((noinline)) void fn_0050051e(X86 *RECOMP_CTX c) {
    {   /* 0050051e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050051f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500520 RET */
}
__attribute__((noinline)) void fn_00500521(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00500521 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00500525 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 00500529 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050052a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050052c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050052d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050052e CALL 0x4ed920 */
        c->r[4] -= 4; wr32(c->r[4], 0x500533u);
        recomp_call(c, 0x4ed920u);
    }
    c->eip = 0x50052eu; recomp_jump(c, 0x500533u); return;
}
__attribute__((noinline)) void fn_00500533(X86 *RECOMP_CTX c) {
    {   /* 00500533 ADD ESP,0x10 */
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
    {   /* 00500536 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500537 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500538 RET */
}
__attribute__((noinline)) void fn_00500540(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500540 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00500544 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00500548 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500549 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050054b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050054d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050054e CALL 0x4ed980 */
        c->r[4] -= 4; wr32(c->r[4], 0x500553u);
        recomp_call(c, 0x4ed980u);
    }
    c->eip = 0x50054eu; recomp_jump(c, 0x500553u); return;
}
__attribute__((noinline)) void fn_00500553(X86 *RECOMP_CTX c) {
    {   /* 00500553 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500556 RET */
}
__attribute__((noinline)) void fn_00500560(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500560 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00500564 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00500568 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500569 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050056b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050056d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050056e CALL 0x4eda10 */
        c->r[4] -= 4; wr32(c->r[4], 0x500573u);
        recomp_call(c, 0x4eda10u);
    }
    c->eip = 0x50056eu; recomp_jump(c, 0x500573u); return;
}
__attribute__((noinline)) void fn_00500573(X86 *RECOMP_CTX c) {
    {   /* 00500573 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500576 RET */
}
__attribute__((noinline)) void fn_00500580(X86 *RECOMP_CTX c) {
    {   /* 00500580 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500581 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00500585 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00500589 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0050058a MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 0050058e LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00500592 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500593 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500597 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00500598 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0050059c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0050059d MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 005005a1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005005a2 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005005a6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005005a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005005a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005005a9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 005005aa MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 005005b2 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5005b7u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5005b2u; recomp_jump(c, 0x5005b7u); return;
}
__attribute__((noinline)) void fn_005005b7(X86 *RECOMP_CTX c) {
    {   /* 005005b7 ADD ESP,0x20 */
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
    {   /* 005005ba TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5005bcu; recomp_jump(c, 0x5005c1u); return; }  /* 005005bc JNE 0x5005c1 */
    c->eip = 0x5005bcu; recomp_jump(c, 0x5005beu); return;
}
__attribute__((noinline)) void fn_005005be(X86 *RECOMP_CTX c) {
    {   /* 005005be POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005005bf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005005c0 RET */
}
__attribute__((noinline)) void fn_005005c1(X86 *RECOMP_CTX c) {
    {   /* 005005c1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005005c3 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005005c8 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005005cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005005cf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005005d0 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5005d5u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5005d0u; recomp_jump(c, 0x5005d5u); return;
}
__attribute__((noinline)) void fn_005005d5(X86 *RECOMP_CTX c) {
    {   /* 005005d5 ADD ESP,0x14 */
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
    {   /* 005005d8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5005dau; recomp_jump(c, 0x5005edu); return; }  /* 005005da JE 0x5005ed */
    c->eip = 0x5005dau; recomp_jump(c, 0x5005dcu); return;
}
__attribute__((noinline)) void fn_005005dc(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x4u));  /* 005005dc MOV ESI,dword ptr [ESP + 0x4] */
    {   /* 005005e0 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | ((((!c->eflags_zf && c->eflags_sf == c->eflags_of)) ? 1u : 0u) & 0xffu);  /* 005005e2 SETG CL */
    {   /* 005005e5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005005e6 MOV ECX,EAX */
    {   /* 005005e8 CALL 0x5d5830 */
        c->r[4] -= 4; wr32(c->r[4], 0x5005edu);
        recomp_call(c, 0x5d5830u);
    }
    c->eip = 0x5005e8u; recomp_jump(c, 0x5005edu); return;
}
__attribute__((noinline)) void fn_005005ed(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 005005ed MOV AL,byte ptr [0xadb894] */
    {   /* 005005f2 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5005f4u; recomp_jump(c, 0x500608u); return; }  /* 005005f4 JE 0x500608 */
    c->eip = 0x5005f4u; recomp_jump(c, 0x5005f6u); return;
}
__attribute__((noinline)) void fn_005005f6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 005005f6 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 005005fa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005005fb PUSH 0xa08650 */
        uint32_t v_ = 0xa08650u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500600 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x500605u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x500600u; recomp_jump(c, 0x500605u); return;
}
__attribute__((noinline)) void fn_00500605(X86 *RECOMP_CTX c) {
    {   /* 00500605 ADD ESP,0x8 */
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
    c->eip = 0x500605u; recomp_jump(c, 0x500608u); return;
}
__attribute__((noinline)) void fn_00500608(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500608 MOV AL,0x1 */
    {   /* 0050060a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050060b POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050060c RET */
}
__attribute__((noinline)) void fn_00500610(X86 *RECOMP_CTX c) {
    {   /* 00500610 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500611 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00500615 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00500619 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0050061a MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 0050061e LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00500622 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500623 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500627 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00500628 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0050062c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0050062d MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00500631 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500632 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500636 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500637 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500638 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500639 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0050063a MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00500642 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500647u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500642u; recomp_jump(c, 0x500647u); return;
}
__attribute__((noinline)) void fn_00500647(X86 *RECOMP_CTX c) {
    {   /* 00500647 ADD ESP,0x20 */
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
    {   /* 0050064a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50064cu; recomp_jump(c, 0x500651u); return; }  /* 0050064c JNE 0x500651 */
    c->eip = 0x50064cu; recomp_jump(c, 0x50064eu); return;
}
__attribute__((noinline)) void fn_0050064e(X86 *RECOMP_CTX c) {
    {   /* 0050064e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050064f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500650 RET */
}
__attribute__((noinline)) void fn_00500651(X86 *RECOMP_CTX c) {
    {   /* 00500651 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500653u; recomp_jump(c, 0x5006b0u); return; }  /* 00500653 JE 0x5006b0 */
    c->eip = 0x500653u; recomp_jump(c, 0x500655u); return;
}
__attribute__((noinline)) void fn_00500655(X86 *RECOMP_CTX c) {
    {   /* 00500655 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500657 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050065c PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500661 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500663 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500664 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x500669u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x500664u; recomp_jump(c, 0x500669u); return;
}
__attribute__((noinline)) void fn_00500669(X86 *RECOMP_CTX c) {
    {   /* 00500669 ADD ESP,0x14 */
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
    {   /* 0050066c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50066eu; recomp_jump(c, 0x5006b0u); return; }  /* 0050066e JE 0x5006b0 */
    c->eip = 0x50066eu; recomp_jump(c, 0x500670u); return;
}
__attribute__((noinline)) void fn_00500670(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00500670 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 00500674 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500676u; recomp_jump(c, 0x5006b0u); return; }  /* 00500676 JE 0x5006b0 */
    c->eip = 0x500676u; recomp_jump(c, 0x500678u); return;
}
__attribute__((noinline)) void fn_00500678(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00500678 MOV EDX,dword ptr [EAX] */
    {   /* 0050067a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050067c PUSH 0xaaf6a0 */
        uint32_t v_ = 0xaaf6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500681 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500686 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00500688 MOV ECX,EAX */
    {   /* 0050068a CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x500690u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50068au; recomp_jump(c, 0x500690u); return;
}
__attribute__((noinline)) void fn_00500690(X86 *RECOMP_CTX c) {
    {   /* 00500690 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500691 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x500696u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x500691u; recomp_jump(c, 0x500696u); return;
}
__attribute__((noinline)) void fn_00500696(X86 *RECOMP_CTX c) {
    {   /* 00500696 ADD ESP,0x14 */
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
    {   /* 00500699 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50069bu; recomp_jump(c, 0x5006b0u); return; }  /* 0050069b JE 0x5006b0 */
    c->eip = 0x50069bu; recomp_jump(c, 0x50069du); return;
}
__attribute__((noinline)) void fn_0050069d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 0050069d MOV ECX,dword ptr [ESP + 0x4] */
    wr32((c->r[0] + 0x104u), (uint32_t)(c->r[1]));  /* 005006a1 MOV dword ptr [EAX + 0x104],ECX */
    {   /* 005006a7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005006a9 MOV ECX,EAX */
    {   /* 005006ab CALL 0x517190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5006b0u);
        recomp_call(c, 0x517190u);
    }
    c->eip = 0x5006abu; recomp_jump(c, 0x5006b0u); return;
}
__attribute__((noinline)) void fn_005006b0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005006b0 MOV AL,0x1 */
    {   /* 005006b2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005006b3 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005006b4 RET */
}
__attribute__((noinline)) void fn_005006c0(X86 *RECOMP_CTX c) {
    {   /* 005006c0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005006c1 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005006c5 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 005006c9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 005006ca MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 005006ce LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 005006d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005006d3 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005006d7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 005006d8 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 005006dc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 005006dd MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 005006e1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005006e2 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005006e6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005006e7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005006e8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005006e9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 005006ea MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 005006f2 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5006f7u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5006f2u; recomp_jump(c, 0x5006f7u); return;
}
__attribute__((noinline)) void fn_005006f7(X86 *RECOMP_CTX c) {
    {   /* 005006f7 ADD ESP,0x20 */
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
    {   /* 005006fa TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5006fcu; recomp_jump(c, 0x500701u); return; }  /* 005006fc JNE 0x500701 */
    c->eip = 0x5006fcu; recomp_jump(c, 0x5006feu); return;
}
__attribute__((noinline)) void fn_005006fe(X86 *RECOMP_CTX c) {
    {   /* 005006fe POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005006ff POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500700 RET */
}
__attribute__((noinline)) void fn_00500701(X86 *RECOMP_CTX c) {
    {   /* 00500701 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500703u; recomp_jump(c, 0x500746u); return; }  /* 00500703 JE 0x500746 */
    c->eip = 0x500703u; recomp_jump(c, 0x500705u); return;
}
__attribute__((noinline)) void fn_00500705(X86 *RECOMP_CTX c) {
    {   /* 00500705 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500707 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050070c PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500711 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500713 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500714 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x500719u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x500714u; recomp_jump(c, 0x500719u); return;
}
__attribute__((noinline)) void fn_00500719(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00500719 MOV ESI,EAX */
    {   /* 0050071b ADD ESP,0x14 */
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
    {   /* 0050071e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500720u; recomp_jump(c, 0x500746u); return; }  /* 00500720 JE 0x500746 */
    c->eip = 0x500720u; recomp_jump(c, 0x500722u); return;
}
__attribute__((noinline)) void fn_00500722(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00500722 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00500726 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 00500728 MOV ECX,ESI */
    if (c->eflags_zf) { c->eip = 0x50072au; recomp_jump(c, 0x50073fu); return; }  /* 0050072a JE 0x50073f */
    c->eip = 0x50072au; recomp_jump(c, 0x50072cu); return;
}
__attribute__((noinline)) void fn_0050072c(X86 *RECOMP_CTX c) {
    {   /* 0050072c PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050072e CALL 0x5dca80 */
        c->r[4] -= 4; wr32(c->r[4], 0x500733u);
        recomp_call(c, 0x5dca80u);
    }
    c->eip = 0x50072eu; recomp_jump(c, 0x500733u); return;
}
__attribute__((noinline)) void fn_00500733(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00500733 MOV ECX,ESI */
    {   /* 00500735 CALL 0x5d1f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x50073au);
        recomp_call(c, 0x5d1f40u);
    }
    c->eip = 0x500735u; recomp_jump(c, 0x50073au); return;
}
__attribute__((noinline)) void fn_0050073a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050073a MOV AL,0x1 */
    {   /* 0050073c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050073d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050073e RET */
}
__attribute__((noinline)) void fn_0050073f(X86 *RECOMP_CTX c) {
    {   /* 0050073f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500741 CALL 0x5dca80 */
        c->r[4] -= 4; wr32(c->r[4], 0x500746u);
        recomp_call(c, 0x5dca80u);
    }
    c->eip = 0x500741u; recomp_jump(c, 0x500746u); return;
}
__attribute__((noinline)) void fn_00500746(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500746 MOV AL,0x1 */
    {   /* 00500748 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500749 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050074a RET */
}
__attribute__((noinline)) void fn_00500750(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500750 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00500754 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00500758 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500759 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050075b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050075d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050075e CALL 0x4ebe00 */
        c->r[4] -= 4; wr32(c->r[4], 0x500763u);
        recomp_call(c, 0x4ebe00u);
    }
    c->eip = 0x50075eu; recomp_jump(c, 0x500763u); return;
}
__attribute__((noinline)) void fn_00500763(X86 *RECOMP_CTX c) {
    {   /* 00500763 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500766 RET */
}
__attribute__((noinline)) void fn_00500770(X86 *RECOMP_CTX c) {
    {   /* 00500770 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500771 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00500775 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00500779 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0050077a MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 0050077e LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00500782 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500783 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500787 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00500788 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0050078c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0050078d MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00500791 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500792 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500796 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500797 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500798 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500799 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0050079a MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 005007a2 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5007a7u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5007a2u; recomp_jump(c, 0x5007a7u); return;
}
__attribute__((noinline)) void fn_005007a7(X86 *RECOMP_CTX c) {
    {   /* 005007a7 ADD ESP,0x20 */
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
    {   /* 005007aa TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5007acu; recomp_jump(c, 0x5007b1u); return; }  /* 005007ac JNE 0x5007b1 */
    c->eip = 0x5007acu; recomp_jump(c, 0x5007aeu); return;
}
__attribute__((noinline)) void fn_005007ae(X86 *RECOMP_CTX c) {
    {   /* 005007ae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005007af POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005007b0 RET */
}
__attribute__((noinline)) void fn_005007b1(X86 *RECOMP_CTX c) {
    {   /* 005007b1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5007b3u; recomp_jump(c, 0x5007f6u); return; }  /* 005007b3 JE 0x5007f6 */
    c->eip = 0x5007b3u; recomp_jump(c, 0x5007b5u); return;
}
__attribute__((noinline)) void fn_005007b5(X86 *RECOMP_CTX c) {
    {   /* 005007b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005007b7 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005007bc PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005007c1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005007c3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005007c4 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5007c9u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5007c4u; recomp_jump(c, 0x5007c9u); return;
}
__attribute__((noinline)) void fn_005007c9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005007c9 MOV ESI,EAX */
    {   /* 005007cb ADD ESP,0x14 */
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
    {   /* 005007ce TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5007d0u; recomp_jump(c, 0x5007f6u); return; }  /* 005007d0 JE 0x5007f6 */
    c->eip = 0x5007d0u; recomp_jump(c, 0x5007d2u); return;
}
__attribute__((noinline)) void fn_005007d2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 005007d2 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 005007d6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[6];  /* 005007d8 MOV ECX,ESI */
    if (c->eflags_zf) { c->eip = 0x5007dau; recomp_jump(c, 0x5007efu); return; }  /* 005007da JE 0x5007ef */
    c->eip = 0x5007dau; recomp_jump(c, 0x5007dcu); return;
}
__attribute__((noinline)) void fn_005007dc(X86 *RECOMP_CTX c) {
    {   /* 005007dc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005007de CALL 0x5dcab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5007e3u);
        recomp_call(c, 0x5dcab0u);
    }
    c->eip = 0x5007deu; recomp_jump(c, 0x5007e3u); return;
}
__attribute__((noinline)) void fn_005007e3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005007e3 MOV ECX,ESI */
    {   /* 005007e5 CALL 0x5d1f40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5007eau);
        recomp_call(c, 0x5d1f40u);
    }
    c->eip = 0x5007e5u; recomp_jump(c, 0x5007eau); return;
}
__attribute__((noinline)) void fn_005007ea(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005007ea MOV AL,0x1 */
    {   /* 005007ec POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005007ed POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005007ee RET */
}
__attribute__((noinline)) void fn_005007ef(X86 *RECOMP_CTX c) {
    {   /* 005007ef PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005007f1 CALL 0x5dcab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5007f6u);
        recomp_call(c, 0x5dcab0u);
    }
    c->eip = 0x5007f1u; recomp_jump(c, 0x5007f6u); return;
}
__attribute__((noinline)) void fn_005007f6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005007f6 MOV AL,0x1 */
    {   /* 005007f8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005007f9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005007fa RET */
}
__attribute__((noinline)) void fn_00500800(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500800 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00500804 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00500808 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500809 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050080b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050080d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050080e CALL 0x4ebe90 */
        c->r[4] -= 4; wr32(c->r[4], 0x500813u);
        recomp_call(c, 0x4ebe90u);
    }
    c->eip = 0x50080eu; recomp_jump(c, 0x500813u); return;
}
__attribute__((noinline)) void fn_00500813(X86 *RECOMP_CTX c) {
    {   /* 00500813 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500816 RET */
}
__attribute__((noinline)) void fn_00500820(X86 *RECOMP_CTX c) {
    {   /* 00500820 SUB ESP,0x8 */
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
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00500823 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00500827 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500828 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 00500829 MOV ESI,dword ptr [ESP + 0x1c] */
    c->r[0] = (c->r[4] + 0xcu);  /* 0050082d LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 00500831 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00500832 MOV EAX,dword ptr [ESP + 0x28] */
    c->r[1] = (c->r[4] + 0xcu);  /* 00500836 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 0050083a PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0050083b MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0050083f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 00500840 MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 00500844 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 00500845 MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 00500849 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x28u));  /* 0050084a MOV ECX,dword ptr [ESP + 0x28] */
    {   /* 0050084e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050084f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500850 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500851 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00500853 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[3]));  /* 00500854 MOV dword ptr [ESP + 0x30],EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[3]));  /* 00500858 MOV dword ptr [ESP + 0x2c],EBX */
    {   /* 0050085c CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500861u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x50085cu; recomp_jump(c, 0x500861u); return;
}
__attribute__((noinline)) void fn_00500861(X86 *RECOMP_CTX c) {
    {   /* 00500861 ADD ESP,0x24 */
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
    {   /* 00500864 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x500866u; recomp_jump(c, 0x50086eu); return; }  /* 00500866 JNE 0x50086e */
    c->eip = 0x500866u; recomp_jump(c, 0x500868u); return;
}
__attribute__((noinline)) void fn_00500868(X86 *RECOMP_CTX c) {
    {   /* 00500868 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500869 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0050086a ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050086d RET */
}
__attribute__((noinline)) void fn_0050086e(X86 *RECOMP_CTX c) {
    {   /* 0050086e CMP ESI,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[6], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500874u; recomp_jump(c, 0x50094fu); return; }  /* 00500874 JE 0x50094f */
    c->eip = 0x500874u; recomp_jump(c, 0x50087au); return;
}
__attribute__((noinline)) void fn_0050087a(X86 *RECOMP_CTX c) {
    {   /* 0050087a CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x50087cu; recomp_jump(c, 0x50094fu); return; }  /* 0050087c JE 0x50094f */
    c->eip = 0x50087cu; recomp_jump(c, 0x500882u); return;
}
__attribute__((noinline)) void fn_00500882(X86 *RECOMP_CTX c) {
    {   /* 00500882 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500883 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500888 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050088d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050088e PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050088f CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x500894u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x50088fu; recomp_jump(c, 0x500894u); return;
}
__attribute__((noinline)) void fn_00500894(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00500894 MOV ESI,EAX */
    {   /* 00500896 ADD ESP,0x14 */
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
    {   /* 00500899 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x50089bu; recomp_jump(c, 0x50094fu); return; }  /* 0050089b JE 0x50094f */
    c->eip = 0x50089bu; recomp_jump(c, 0x5008a1u); return;
}
__attribute__((noinline)) void fn_005008a1(X86 *RECOMP_CTX c) {
    {   /* 005008a1 CMP dword ptr [ESI + 0x58],EBX */
        uint32_t ad_ = (c->r[6] + 0x58u);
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
    if (c->eflags_zf) { c->eip = 0x5008a4u; recomp_jump(c, 0x50094fu); return; }  /* 005008a4 JE 0x50094f */
    c->eip = 0x5008a4u; recomp_jump(c, 0x5008aau); return;
}
__attribute__((noinline)) void fn_005008aa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 005008aa MOV EDX,dword ptr [ESI] */
    {   /* 005008ac PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005008ad MOV ECX,ESI */
    {   /* 005008af CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x5008b5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5008afu; recomp_jump(c, 0x5008b5u); return;
}
__attribute__((noinline)) void fn_005008b5(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005008b5 MOV EDI,EAX */
    {   /* 005008b7 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5008b9u; recomp_jump(c, 0x500937u); return; }  /* 005008b9 JE 0x500937 */
    c->eip = 0x5008b9u; recomp_jump(c, 0x5008bbu); return;
}
__attribute__((noinline)) void fn_005008bb(X86 *RECOMP_CTX c) {
    {   /* 005008bb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005008bc MOV ECX,EDI */
    {   /* 005008be CALL 0x604130 */
        c->r[4] -= 4; wr32(c->r[4], 0x5008c3u);
        recomp_call(c, 0x604130u);
    }
    c->eip = 0x5008beu; recomp_jump(c, 0x5008c3u); return;
}
__attribute__((noinline)) void fn_005008c3(X86 *RECOMP_CTX c) {
    {   /* 005008c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005008c4 MOV ECX,EDI */
    {   /* 005008c6 CALL 0x610800 */
        c->r[4] -= 4; wr32(c->r[4], 0x5008cbu);
        recomp_call(c, 0x610800u);
    }
    c->eip = 0x5008c6u; recomp_jump(c, 0x5008cbu); return;
}
__attribute__((noinline)) void fn_005008cb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005008cb MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 005008ce MOV EAX,dword ptr [ECX] */
    {   /* 005008d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005008d1 PUSH 0xab5a5c */
        uint32_t v_ = 0xab5a5cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005008d6 PUSH 0xab0394 */
        uint32_t v_ = 0xab0394u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005008db PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005008dc CALL dword ptr [EAX + 0x180] */
        uint32_t t_ = rd32((c->r[0] + 0x180u));
        c->r[4] -= 4; wr32(c->r[4], 0x5008e2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5008dcu; recomp_jump(c, 0x5008e2u); return;
}
__attribute__((noinline)) void fn_005008e2(X86 *RECOMP_CTX c) {
    {   /* 005008e2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005008e3 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5008e8u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5008e3u; recomp_jump(c, 0x5008e8u); return;
}
__attribute__((noinline)) void fn_005008e8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005008e8 MOV ESI,EAX */
    {   /* 005008ea ADD ESP,0x14 */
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
    {   /* 005008ed CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x5008efu; recomp_jump(c, 0x50094eu); return; }  /* 005008ef JE 0x50094e */
    c->eip = 0x5008efu; recomp_jump(c, 0x5008f1u); return;
}
__attribute__((noinline)) void fn_005008f1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005008f1 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 005008f5 CMP EAX,EBX */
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
    c->r[7] = rd32((c->r[6] + 0x24u));  /* 005008f7 MOV EDI,dword ptr [ESI + 0x24] */
    if (c->eflags_zf) { c->eip = 0x5008fau; recomp_jump(c, 0x500910u); return; }  /* 005008fa JE 0x500910 */
    c->eip = 0x5008fau; recomp_jump(c, 0x5008fcu); return;
}
__attribute__((noinline)) void fn_005008fc(X86 *RECOMP_CTX c) {
    {   /* 005008fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005008fd MOV ECX,EDI */
    {   /* 005008ff CALL 0x55d580 */
        c->r[4] -= 4; wr32(c->r[4], 0x500904u);
        recomp_call(c, 0x55d580u);
    }
    c->eip = 0x5008ffu; recomp_jump(c, 0x500904u); return;
}
__attribute__((noinline)) void fn_00500904(X86 *RECOMP_CTX c) {
    {   /* 00500904 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[6] + 0x3cu), (uint8_t)((uint8_t)c->r[3]));  /* 00500905 MOV byte ptr [ESI + 0x3c],BL */
    {   /* 00500908 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500909 MOV AL,0x1 */
    {   /* 0050090b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0050090c ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050090f RET */
}
__attribute__((noinline)) void fn_00500910(X86 *RECOMP_CTX c) {
    {   /* 00500910 CMP dword ptr [ESP + 0xc],EBX */
        uint32_t ad_ = (c->r[4] + 0xcu);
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
    if (c->eflags_zf) { c->eip = 0x500914u; recomp_jump(c, 0x50094eu); return; }  /* 00500914 JE 0x50094e */
    c->eip = 0x500914u; recomp_jump(c, 0x500916u); return;
}
__attribute__((noinline)) void fn_00500916(X86 *RECOMP_CTX c) {
    {   /* 00500916 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00500918 MOV ECX,EDI */
    {   /* 0050091a CALL 0x55d4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50091fu);
        recomp_call(c, 0x55d4e0u);
    }
    c->eip = 0x50091au; recomp_jump(c, 0x50091fu); return;
}
__attribute__((noinline)) void fn_0050091f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0050091f MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00500923 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00500924 MOV ECX,EDI */
    {   /* 00500926 CALL 0x55d5a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50092bu);
        recomp_call(c, 0x55d5a0u);
    }
    c->eip = 0x500926u; recomp_jump(c, 0x50092bu); return;
}
__attribute__((noinline)) void fn_0050092b(X86 *RECOMP_CTX c) {
    {   /* 0050092b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr8((c->r[6] + 0x3cu), (uint8_t)((uint8_t)c->r[3]));  /* 0050092c MOV byte ptr [ESI + 0x3c],BL */
    {   /* 0050092f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500930 MOV AL,0x1 */
    {   /* 00500932 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00500933 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500936 RET */
}
__attribute__((noinline)) void fn_00500937(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 00500937 MOV EAX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 0050093b MOV ECX,dword ptr [ESP + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 0050093f MOV EDX,dword ptr [ESI] */
    {   /* 00500941 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500942 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500943 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500944 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500945 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500946 MOV ECX,ESI */
    {   /* 00500948 CALL dword ptr [EDX + 0x318] */
        uint32_t t_ = rd32((c->r[2] + 0x318u));
        c->r[4] -= 4; wr32(c->r[4], 0x50094eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500948u; recomp_jump(c, 0x50094eu); return;
}
__attribute__((noinline)) void fn_0050094e(X86 *RECOMP_CTX c) {
    {   /* 0050094e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x50094eu; recomp_jump(c, 0x50094fu); return;
}
__attribute__((noinline)) void fn_0050094f(X86 *RECOMP_CTX c) {
    {   /* 0050094f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500950 MOV AL,0x1 */
    {   /* 00500952 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00500953 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500956 RET */
}
__attribute__((noinline)) void fn_00500960(X86 *RECOMP_CTX c) {
    {   /* 00500960 SUB ESP,0x8 */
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
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00500963 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00500967 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 00500968 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[0] = (c->r[4] + 0x4u);  /* 0050096c LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00500970 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00500971 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[4] + 0xcu);  /* 00500975 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 00500979 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 0050097a MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0050097e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 0050097f MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 00500983 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00500984 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 00500988 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00500989 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 0050098d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050098e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050098f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500990 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 00500991 MOV dword ptr [ESP + 0x2c],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 00500999 MOV dword ptr [ESP + 0x28],0x0 */
    {   /* 005009a1 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5009a6u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5009a1u; recomp_jump(c, 0x5009a6u); return;
}
__attribute__((noinline)) void fn_005009a6(X86 *RECOMP_CTX c) {
    {   /* 005009a6 ADD ESP,0x24 */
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
    {   /* 005009a9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5009abu; recomp_jump(c, 0x5009b2u); return; }  /* 005009ab JNE 0x5009b2 */
    c->eip = 0x5009abu; recomp_jump(c, 0x5009adu); return;
}
__attribute__((noinline)) void fn_005009ad(X86 *RECOMP_CTX c) {
    {   /* 005009ad POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005009ae ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005009b1 RET */
}
__attribute__((noinline)) void fn_005009b2(X86 *RECOMP_CTX c) {
    {   /* 005009b2 CMP ESI,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[6], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5009b8u; recomp_jump(c, 0x500a02u); return; }  /* 005009b8 JE 0x500a02 */
    c->eip = 0x5009b8u; recomp_jump(c, 0x5009bau); return;
}
__attribute__((noinline)) void fn_005009ba(X86 *RECOMP_CTX c) {
    {   /* 005009ba TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5009bcu; recomp_jump(c, 0x500a02u); return; }  /* 005009bc JE 0x500a02 */
    c->eip = 0x5009bcu; recomp_jump(c, 0x5009beu); return;
}
__attribute__((noinline)) void fn_005009be(X86 *RECOMP_CTX c) {
    {   /* 005009be PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005009c0 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005009c5 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005009ca PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005009cc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005009cd CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5009d2u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5009cdu; recomp_jump(c, 0x5009d2u); return;
}
__attribute__((noinline)) void fn_005009d2(X86 *RECOMP_CTX c) {
    {   /* 005009d2 ADD ESP,0x14 */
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
    {   /* 005009d5 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5009d7u; recomp_jump(c, 0x500a02u); return; }  /* 005009d7 JE 0x500a02 */
    c->eip = 0x5009d7u; recomp_jump(c, 0x5009d9u); return;
}
__attribute__((noinline)) void fn_005009d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x58u));  /* 005009d9 MOV ECX,dword ptr [EAX + 0x58] */
    {   /* 005009dc TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5009deu; recomp_jump(c, 0x500a02u); return; }  /* 005009de JE 0x500a02 */
    c->eip = 0x5009deu; recomp_jump(c, 0x5009e0u); return;
}
__attribute__((noinline)) void fn_005009e0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 005009e0 MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 005009e2 MOV ECX,EAX */
    {   /* 005009e4 CALL dword ptr [EDX + 0x330] */
        uint32_t t_ = rd32((c->r[2] + 0x330u));
        c->r[4] -= 4; wr32(c->r[4], 0x5009eau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5009e4u; recomp_jump(c, 0x5009eau); return;
}
__attribute__((noinline)) void fn_005009ea(X86 *RECOMP_CTX c) {
    {   /* 005009ea TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5009ecu; recomp_jump(c, 0x500a02u); return; }  /* 005009ec JE 0x500a02 */
    c->eip = 0x5009ecu; recomp_jump(c, 0x5009eeu); return;
}
__attribute__((noinline)) void fn_005009ee(X86 *RECOMP_CTX c) {
    fpush_int(c, (int32_t)rd32((c->r[4] + 0x4u)));  /* 005009ee FILD dword ptr [ESP + 0x4] */
    {   /* 005009f2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005009f3 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005009f7 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005009fa PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 005009fb MOV ECX,EAX */
    {   /* 005009fd CALL 0x60e480 */
        c->r[4] -= 4; wr32(c->r[4], 0x500a02u);
        recomp_call(c, 0x60e480u);
    }
    c->eip = 0x5009fdu; recomp_jump(c, 0x500a02u); return;
}
__attribute__((noinline)) void fn_00500a02(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500a02 MOV AL,0x1 */
    {   /* 00500a04 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500a05 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500a08 RET */
}
__attribute__((noinline)) void fn_00500a10(X86 *RECOMP_CTX c) {
    {   /* 00500a10 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500a11 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00500a15 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = c->r[4];  /* 00500a19 LEA EAX,dword ptr [ESP] */
    {   /* 00500a1c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00500a1d MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00500a21 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00500a22 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00500a26 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 00500a27 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 00500a2b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500a2c MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500a30 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500a31 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00500a35 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500a36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500a37 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00500a38 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00500a40 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500a45u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500a40u; recomp_jump(c, 0x500a45u); return;
}
__attribute__((noinline)) void fn_00500a45(X86 *RECOMP_CTX c) {
    {   /* 00500a45 ADD ESP,0x20 */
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
    {   /* 00500a48 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x500a4au; recomp_jump(c, 0x500a4eu); return; }  /* 00500a4a JNE 0x500a4e */
    c->eip = 0x500a4au; recomp_jump(c, 0x500a4cu); return;
}
__attribute__((noinline)) void fn_00500a4c(X86 *RECOMP_CTX c) {
    {   /* 00500a4c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500a4d RET */
}
__attribute__((noinline)) void fn_00500a4e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00500a4e MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 00500a54 MOV EDX,dword ptr [ECX] */
    {   /* 00500a56 CALL dword ptr [EDX + 0x204] */
        uint32_t t_ = rd32((c->r[2] + 0x204u));
        c->r[4] -= 4; wr32(c->r[4], 0x500a5cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500a56u; recomp_jump(c, 0x500a5cu); return;
}
__attribute__((noinline)) void fn_00500a5c(X86 *RECOMP_CTX c) {
    {   /* 00500a5c ADD EAX,dword ptr [ESP] */
        uint32_t a_ = c->r[0], b_ = rd32(c->r[4]);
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
    c->r[1] = rd32(0xad51d4u);  /* 00500a5f MOV ECX,dword ptr [0xad51d4] */
    wr32((c->r[1] + 0x6f4u), (uint32_t)(c->r[0]));  /* 00500a65 MOV dword ptr [ECX + 0x6f4],EAX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00500a6b MOV AL,byte ptr [0xadb894] */
    {   /* 00500a70 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500a72u; recomp_jump(c, 0x500a90u); return; }  /* 00500a72 JE 0x500a90 */
    c->eip = 0x500a72u; recomp_jump(c, 0x500a74u); return;
}
__attribute__((noinline)) void fn_00500a74(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00500a74 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 00500a7a MOV EDX,dword ptr [ECX] */
    {   /* 00500a7c CALL dword ptr [EDX + 0x204] */
        uint32_t t_ = rd32((c->r[2] + 0x204u));
        c->r[4] -= 4; wr32(c->r[4], 0x500a82u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500a7cu; recomp_jump(c, 0x500a82u); return;
}
__attribute__((noinline)) void fn_00500a82(X86 *RECOMP_CTX c) {
    {   /* 00500a82 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500a83 PUSH 0xa08660 */
        uint32_t v_ = 0xa08660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500a88 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x500a8du);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x500a88u; recomp_jump(c, 0x500a8du); return;
}
__attribute__((noinline)) void fn_00500a8d(X86 *RECOMP_CTX c) {
    {   /* 00500a8d ADD ESP,0x8 */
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
    c->eip = 0x500a8du; recomp_jump(c, 0x500a90u); return;
}
__attribute__((noinline)) void fn_00500a90(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500a90 MOV AL,0x1 */
    {   /* 00500a92 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500a93 RET */
}
__attribute__((noinline)) void fn_00500aa0(X86 *RECOMP_CTX c) {
    {   /* 00500aa0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500aa1 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00500aa5 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = c->r[4];  /* 00500aa9 LEA EAX,dword ptr [ESP] */
    {   /* 00500aac PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00500aad MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00500ab1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00500ab2 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00500ab6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 00500ab7 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 00500abb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500abc MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500ac0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500ac1 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00500ac5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500ac6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500ac7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00500ac8 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00500ad0 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500ad5u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500ad0u; recomp_jump(c, 0x500ad5u); return;
}
__attribute__((noinline)) void fn_00500ad5(X86 *RECOMP_CTX c) {
    {   /* 00500ad5 ADD ESP,0x20 */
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
    {   /* 00500ad8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x500adau; recomp_jump(c, 0x500adeu); return; }  /* 00500ada JNE 0x500ade */
    c->eip = 0x500adau; recomp_jump(c, 0x500adcu); return;
}
__attribute__((noinline)) void fn_00500adc(X86 *RECOMP_CTX c) {
    {   /* 00500adc POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500add RET */
}
__attribute__((noinline)) void fn_00500ade(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00500ade MOV EAX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[4]);  /* 00500ae3 MOV EDX,dword ptr [ESP] */
    wr32((c->r[0] + 0x6f4u), (uint32_t)(c->r[2]));  /* 00500ae6 MOV dword ptr [EAX + 0x6f4],EDX */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00500aec MOV AL,byte ptr [0xadb894] */
    {   /* 00500af1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500af3u; recomp_jump(c, 0x500b11u); return; }  /* 00500af3 JE 0x500b11 */
    c->eip = 0x500af3u; recomp_jump(c, 0x500af5u); return;
}
__attribute__((noinline)) void fn_00500af5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00500af5 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 00500afb MOV EDX,dword ptr [ECX] */
    {   /* 00500afd CALL dword ptr [EDX + 0x204] */
        uint32_t t_ = rd32((c->r[2] + 0x204u));
        c->r[4] -= 4; wr32(c->r[4], 0x500b03u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500afdu; recomp_jump(c, 0x500b03u); return;
}
__attribute__((noinline)) void fn_00500b03(X86 *RECOMP_CTX c) {
    {   /* 00500b03 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500b04 PUSH 0xa08660 */
        uint32_t v_ = 0xa08660u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500b09 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x500b0eu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x500b09u; recomp_jump(c, 0x500b0eu); return;
}
__attribute__((noinline)) void fn_00500b0e(X86 *RECOMP_CTX c) {
    {   /* 00500b0e ADD ESP,0x8 */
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
    c->eip = 0x500b0eu; recomp_jump(c, 0x500b11u); return;
}
__attribute__((noinline)) void fn_00500b11(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500b11 MOV AL,0x1 */
    {   /* 00500b13 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500b14 RET */
}
__attribute__((noinline)) void fn_00500b20(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500b20 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00500b24 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00500b28 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500b29 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500b2b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500b2d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500b2e CALL 0x4eda70 */
        c->r[4] -= 4; wr32(c->r[4], 0x500b33u);
        recomp_call(c, 0x4eda70u);
    }
    c->eip = 0x500b2eu; recomp_jump(c, 0x500b33u); return;
}
__attribute__((noinline)) void fn_00500b33(X86 *RECOMP_CTX c) {
    {   /* 00500b33 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500b36 RET */
}
__attribute__((noinline)) void fn_00500b40(X86 *RECOMP_CTX c) {
    {   /* 00500b40 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500b41 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00500b45 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = c->r[4];  /* 00500b49 LEA EAX,dword ptr [ESP] */
    {   /* 00500b4c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00500b4d MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00500b51 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00500b52 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00500b56 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 00500b57 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 00500b5b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500b5c MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500b60 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500b61 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00500b65 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500b66 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500b67 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00500b68 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00500b70 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500b75u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500b70u; recomp_jump(c, 0x500b75u); return;
}
__attribute__((noinline)) void fn_00500b75(X86 *RECOMP_CTX c) {
    {   /* 00500b75 ADD ESP,0x20 */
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
    {   /* 00500b78 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x500b7au; recomp_jump(c, 0x500b7eu); return; }  /* 00500b7a JNE 0x500b7e */
    c->eip = 0x500b7au; recomp_jump(c, 0x500b7cu); return;
}
__attribute__((noinline)) void fn_00500b7c(X86 *RECOMP_CTX c) {
    {   /* 00500b7c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500b7d RET */
}
__attribute__((noinline)) void fn_00500b7e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00500b7e MOV EAX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[4]);  /* 00500b83 MOV EDX,dword ptr [ESP] */
    {   /* 00500b86 ADD dword ptr [EAX + 0x6f8],EDX */
        uint32_t ad_ = (c->r[0] + 0x6f8u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x6fcu), (uint32_t)(0x0u));  /* 00500b8c MOV dword ptr [EAX + 0x6fc],0x0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00500b96 MOV AL,byte ptr [0xadb894] */
    {   /* 00500b9b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500b9du; recomp_jump(c, 0x500bbbu); return; }  /* 00500b9d JE 0x500bbb */
    c->eip = 0x500b9du; recomp_jump(c, 0x500b9fu); return;
}
__attribute__((noinline)) void fn_00500b9f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00500b9f MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 00500ba5 MOV EAX,dword ptr [ECX] */
    {   /* 00500ba7 CALL dword ptr [EAX + 0x208] */
        uint32_t t_ = rd32((c->r[0] + 0x208u));
        c->r[4] -= 4; wr32(c->r[4], 0x500badu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500ba7u; recomp_jump(c, 0x500badu); return;
}
__attribute__((noinline)) void fn_00500bad(X86 *RECOMP_CTX c) {
    {   /* 00500bad PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500bae PUSH 0xa08674 */
        uint32_t v_ = 0xa08674u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500bb3 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x500bb8u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x500bb3u; recomp_jump(c, 0x500bb8u); return;
}
__attribute__((noinline)) void fn_00500bb8(X86 *RECOMP_CTX c) {
    {   /* 00500bb8 ADD ESP,0x8 */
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
    c->eip = 0x500bb8u; recomp_jump(c, 0x500bbbu); return;
}
__attribute__((noinline)) void fn_00500bbb(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500bbb MOV AL,0x1 */
    {   /* 00500bbd POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500bbe RET */
}
__attribute__((noinline)) void fn_00500bc0(X86 *RECOMP_CTX c) {
    {   /* 00500bc0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500bc1 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00500bc5 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = c->r[4];  /* 00500bc9 LEA EAX,dword ptr [ESP] */
    {   /* 00500bcc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00500bcd MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00500bd1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00500bd2 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00500bd6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 00500bd7 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 00500bdb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500bdc MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500be0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00500be1 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00500be5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500be6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500be7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00500be8 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00500bf0 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500bf5u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500bf0u; recomp_jump(c, 0x500bf5u); return;
}
__attribute__((noinline)) void fn_00500bf5(X86 *RECOMP_CTX c) {
    {   /* 00500bf5 ADD ESP,0x20 */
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
    {   /* 00500bf8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x500bfau; recomp_jump(c, 0x500bfeu); return; }  /* 00500bfa JNE 0x500bfe */
    c->eip = 0x500bfau; recomp_jump(c, 0x500bfcu); return;
}
__attribute__((noinline)) void fn_00500bfc(X86 *RECOMP_CTX c) {
    {   /* 00500bfc POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500bfd RET */
}
__attribute__((noinline)) void fn_00500bfe(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00500bfe MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 00500c04 MOV EDX,dword ptr [ECX] */
    {   /* 00500c06 CALL dword ptr [EDX + 0x208] */
        uint32_t t_ = rd32((c->r[2] + 0x208u));
        c->r[4] -= 4; wr32(c->r[4], 0x500c0cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500c06u; recomp_jump(c, 0x500c0cu); return;
}
__attribute__((noinline)) void fn_00500c0c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 00500c0c MOV ECX,dword ptr [ESP] */
    {   /* 00500c0f SUB ECX,EAX */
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
    c->r[0] = rd32(0xad51d4u);  /* 00500c11 MOV EAX,dword ptr [0xad51d4] */
    {   /* 00500c16 ADD dword ptr [EAX + 0x6f8],ECX */
        uint32_t ad_ = (c->r[0] + 0x6f8u);
        uint32_t a_ = rd32(ad_), b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[0] + 0x6fcu), (uint32_t)(0x0u));  /* 00500c1c MOV dword ptr [EAX + 0x6fc],0x0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00500c26 MOV AL,byte ptr [0xadb894] */
    {   /* 00500c2b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500c2du; recomp_jump(c, 0x500c4bu); return; }  /* 00500c2d JE 0x500c4b */
    c->eip = 0x500c2du; recomp_jump(c, 0x500c2fu); return;
}
__attribute__((noinline)) void fn_00500c2f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00500c2f MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 00500c35 MOV EAX,dword ptr [ECX] */
    {   /* 00500c37 CALL dword ptr [EAX + 0x208] */
        uint32_t t_ = rd32((c->r[0] + 0x208u));
        c->r[4] -= 4; wr32(c->r[4], 0x500c3du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500c37u; recomp_jump(c, 0x500c3du); return;
}
__attribute__((noinline)) void fn_00500c3d(X86 *RECOMP_CTX c) {
    {   /* 00500c3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c3e PUSH 0xa08674 */
        uint32_t v_ = 0xa08674u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c43 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x500c48u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x500c43u; recomp_jump(c, 0x500c48u); return;
}
__attribute__((noinline)) void fn_00500c48(X86 *RECOMP_CTX c) {
    {   /* 00500c48 ADD ESP,0x8 */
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
    c->eip = 0x500c48u; recomp_jump(c, 0x500c4bu); return;
}
__attribute__((noinline)) void fn_00500c4b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500c4b MOV AL,0x1 */
    {   /* 00500c4d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500c4e RET */
}
__attribute__((noinline)) void fn_00500c50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500c50 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00500c54 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00500c58 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c59 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c5b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c5d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c5e CALL 0x4edac0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500c63u);
        recomp_call(c, 0x4edac0u);
    }
    c->eip = 0x500c5eu; recomp_jump(c, 0x500c63u); return;
}
__attribute__((noinline)) void fn_00500c63(X86 *RECOMP_CTX c) {
    {   /* 00500c63 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500c66 RET */
}
__attribute__((noinline)) void fn_00500c70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500c70 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00500c74 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00500c78 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c79 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c7b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c7d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c7e CALL 0x4edb10 */
        c->r[4] -= 4; wr32(c->r[4], 0x500c83u);
        recomp_call(c, 0x4edb10u);
    }
    c->eip = 0x500c7eu; recomp_jump(c, 0x500c83u); return;
}
__attribute__((noinline)) void fn_00500c83(X86 *RECOMP_CTX c) {
    {   /* 00500c83 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500c86 RET */
}
__attribute__((noinline)) void fn_00500c90(X86 *RECOMP_CTX c) {
    {   /* 00500c90 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c91 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c92 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 00500c93 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 00500c97 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c99 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500c9e PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500ca3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500ca5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 00500ca6 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 00500cae CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x500cb3u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x500caeu; recomp_jump(c, 0x500cb3u); return;
}
__attribute__((noinline)) void fn_00500cb3(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00500cb3 MOV ESI,EAX */
    {   /* 00500cb5 ADD ESP,0x14 */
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
    {   /* 00500cb8 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500cbau; recomp_jump(c, 0x500cf0u); return; }  /* 00500cba JE 0x500cf0 */
    c->eip = 0x500cbau; recomp_jump(c, 0x500cbcu); return;
}
__attribute__((noinline)) void fn_00500cbc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00500cbc MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00500cc0 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[4] + 0x8u);  /* 00500cc4 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 00500cc8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00500cc9 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00500ccd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00500cce MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 00500cd2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00500cd3 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00500cd7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00500cd8 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00500cdc PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500cdd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500cde PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500cdf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500ce0 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500ce5u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500ce0u; recomp_jump(c, 0x500ce5u); return;
}
__attribute__((noinline)) void fn_00500ce5(X86 *RECOMP_CTX c) {
    {   /* 00500ce5 ADD ESP,0x20 */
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
    {   /* 00500ce8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x500ceau; recomp_jump(c, 0x500cf0u); return; }  /* 00500cea JNE 0x500cf0 */
    c->eip = 0x500ceau; recomp_jump(c, 0x500cecu); return;
}
__attribute__((noinline)) void fn_00500cec(X86 *RECOMP_CTX c) {
    {   /* 00500cec POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00500ced POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500cee POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500cef RET */
}
__attribute__((noinline)) void fn_00500cf0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00500cf0 MOV AL,byte ptr [0xadb894] */
    {   /* 00500cf5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500cf7u; recomp_jump(c, 0x500d0eu); return; }  /* 00500cf7 JE 0x500d0e */
    c->eip = 0x500cf7u; recomp_jump(c, 0x500cf9u); return;
}
__attribute__((noinline)) void fn_00500cf9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00500cf9 MOV ECX,ESI */
    {   /* 00500cfb CALL 0x5ee470 */
        c->r[4] -= 4; wr32(c->r[4], 0x500d00u);
        recomp_call(c, 0x5ee470u);
    }
    c->eip = 0x500cfbu; recomp_jump(c, 0x500d00u); return;
}
__attribute__((noinline)) void fn_00500d00(X86 *RECOMP_CTX c) {
    {   /* 00500d00 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d01 PUSH 0xa0868c */
        uint32_t v_ = 0xa0868cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d06 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x500d0bu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x500d06u; recomp_jump(c, 0x500d0bu); return;
}
__attribute__((noinline)) void fn_00500d0b(X86 *RECOMP_CTX c) {
    {   /* 00500d0b ADD ESP,0x8 */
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
    c->eip = 0x500d0bu; recomp_jump(c, 0x500d0eu); return;
}
__attribute__((noinline)) void fn_00500d0e(X86 *RECOMP_CTX c) {
    {   /* 00500d0e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500d0f MOV AL,0x1 */
    {   /* 00500d11 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500d12 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500d13 RET */
}
__attribute__((noinline)) void fn_00500d20(X86 *RECOMP_CTX c) {
    {   /* 00500d20 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d21 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d22 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 00500d23 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 00500d27 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d29 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d2e PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d33 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d35 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 00500d36 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 00500d3e CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x500d43u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x500d3eu; recomp_jump(c, 0x500d43u); return;
}
__attribute__((noinline)) void fn_00500d43(X86 *RECOMP_CTX c) {
    {   /* 00500d43 ADD ESP,0x14 */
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
    {   /* 00500d46 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500d48u; recomp_jump(c, 0x500dd1u); return; }  /* 00500d48 JE 0x500dd1 */
    c->eip = 0x500d48u; recomp_jump(c, 0x500d4eu); return;
}
__attribute__((noinline)) void fn_00500d4e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 00500d4e MOV EDX,dword ptr [EAX] */
    {   /* 00500d50 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d52 PUSH 0xaaf6a0 */
        uint32_t v_ = 0xaaf6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d57 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d5c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00500d5e MOV ECX,EAX */
    {   /* 00500d60 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x500d66u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500d60u; recomp_jump(c, 0x500d66u); return;
}
__attribute__((noinline)) void fn_00500d66(X86 *RECOMP_CTX c) {
    {   /* 00500d66 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d67 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x500d6cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x500d67u; recomp_jump(c, 0x500d6cu); return;
}
__attribute__((noinline)) void fn_00500d6c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00500d6c MOV ESI,EAX */
    {   /* 00500d6e ADD ESP,0x14 */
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
    {   /* 00500d71 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500d73u; recomp_jump(c, 0x500db6u); return; }  /* 00500d73 JE 0x500db6 */
    c->eip = 0x500d73u; recomp_jump(c, 0x500d75u); return;
}
__attribute__((noinline)) void fn_00500d75(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00500d75 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00500d79 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[4] + 0x8u);  /* 00500d7d LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 00500d81 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00500d82 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00500d86 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00500d87 MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 00500d8b PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00500d8c MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00500d90 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00500d91 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00500d95 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d96 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d97 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d98 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500d99 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500d9eu);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500d99u; recomp_jump(c, 0x500d9eu); return;
}
__attribute__((noinline)) void fn_00500d9e(X86 *RECOMP_CTX c) {
    {   /* 00500d9e ADD ESP,0x20 */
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
    {   /* 00500da1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x500da3u; recomp_jump(c, 0x500da9u); return; }  /* 00500da3 JNE 0x500da9 */
    c->eip = 0x500da3u; recomp_jump(c, 0x500da5u); return;
}
__attribute__((noinline)) void fn_00500da5(X86 *RECOMP_CTX c) {
    {   /* 00500da5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00500da6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500da7 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500da8 RET */
}
__attribute__((noinline)) void fn_00500da9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00500da9 MOV ECX,dword ptr [ESP + 0x8] */
    {   /* 00500dad PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x24u);  /* 00500dae LEA ECX,dword ptr [ESI + 0x24] */
    {   /* 00500db1 CALL 0x461050 */
        c->r[4] -= 4; wr32(c->r[4], 0x500db6u);
        recomp_call(c, 0x461050u);
    }
    c->eip = 0x500db1u; recomp_jump(c, 0x500db6u); return;
}
__attribute__((noinline)) void fn_00500db6(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00500db6 MOV AL,byte ptr [0xadb894] */
    {   /* 00500dbb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500dbdu; recomp_jump(c, 0x500dd1u); return; }  /* 00500dbd JE 0x500dd1 */
    c->eip = 0x500dbdu; recomp_jump(c, 0x500dbfu); return;
}
__attribute__((noinline)) void fn_00500dbf(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)(rd16((c->r[6] + 0x30u)));  /* 00500dbf MOVZX EDX,word ptr [ESI + 0x30] */
    {   /* 00500dc3 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500dc4 PUSH 0xa086a8 */
        uint32_t v_ = 0xa086a8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500dc9 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x500dceu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x500dc9u; recomp_jump(c, 0x500dceu); return;
}
__attribute__((noinline)) void fn_00500dce(X86 *RECOMP_CTX c) {
    {   /* 00500dce ADD ESP,0x8 */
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
    c->eip = 0x500dceu; recomp_jump(c, 0x500dd1u); return;
}
__attribute__((noinline)) void fn_00500dd1(X86 *RECOMP_CTX c) {
    {   /* 00500dd1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500dd2 MOV AL,0x1 */
    {   /* 00500dd4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500dd5 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500dd6 RET */
}
__attribute__((noinline)) void fn_00500de0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500de0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00500de4 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00500de8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500de9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500deb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500ded PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500dee CALL 0x4edb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x500df3u);
        recomp_call(c, 0x4edb90u);
    }
    c->eip = 0x500deeu; recomp_jump(c, 0x500df3u); return;
}
__attribute__((noinline)) void fn_00500df3(X86 *RECOMP_CTX c) {
    {   /* 00500df3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500df6 RET */
}
__attribute__((noinline)) void fn_00500e00(X86 *RECOMP_CTX c) {
    {   /* 00500e00 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500e01 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500e02 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 00500e03 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 00500e07 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500e09 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500e0e PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500e13 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500e15 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 00500e16 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 00500e1e CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x500e23u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x500e1eu; recomp_jump(c, 0x500e23u); return;
}
__attribute__((noinline)) void fn_00500e23(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00500e23 MOV ESI,EAX */
    {   /* 00500e25 ADD ESP,0x14 */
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
    {   /* 00500e28 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500e2au; recomp_jump(c, 0x500e99u); return; }  /* 00500e2a JE 0x500e99 */
    c->eip = 0x500e2au; recomp_jump(c, 0x500e2cu); return;
}
__attribute__((noinline)) void fn_00500e2c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00500e2c MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00500e30 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[4] + 0x8u);  /* 00500e34 LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 00500e38 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00500e39 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00500e3d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00500e3e MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 00500e42 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00500e43 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00500e47 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00500e48 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00500e4c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500e4d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500e4e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500e4f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500e50 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500e55u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500e50u; recomp_jump(c, 0x500e55u); return;
}
__attribute__((noinline)) void fn_00500e55(X86 *RECOMP_CTX c) {
    {   /* 00500e55 ADD ESP,0x20 */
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
    {   /* 00500e58 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x500e5au; recomp_jump(c, 0x500e60u); return; }  /* 00500e5a JNE 0x500e60 */
    c->eip = 0x500e5au; recomp_jump(c, 0x500e5cu); return;
}
__attribute__((noinline)) void fn_00500e5c(X86 *RECOMP_CTX c) {
    {   /* 00500e5c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00500e5d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500e5e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500e5f RET */
}
__attribute__((noinline)) void fn_00500e60(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00500e60 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[7] = (c->r[6] + 0x44u);  /* 00500e64 LEA EDI,dword ptr [ESI + 0x44] */
    {   /* 00500e67 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00500e68 MOV ECX,EDI */
    {   /* 00500e6a CALL 0x41de10 */
        c->r[4] -= 4; wr32(c->r[4], 0x500e6fu);
        recomp_call(c, 0x41de10u);
    }
    c->eip = 0x500e6au; recomp_jump(c, 0x500e6fu); return;
}
__attribute__((noinline)) void fn_00500e6f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00500e6f MOV EDX,dword ptr [ESI] */
    {   /* 00500e71 PUSH 0x2000 */
        uint32_t v_ = 0x2000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500e76 MOV ECX,ESI */
    {   /* 00500e78 CALL dword ptr [EDX + 0x40] */
        uint32_t t_ = rd32((c->r[2] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x500e7bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500e78u; recomp_jump(c, 0x500e7bu); return;
}
__attribute__((noinline)) void fn_00500e7b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00500e7b MOV AL,byte ptr [0xadb894] */
    {   /* 00500e80 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500e82u; recomp_jump(c, 0x500e99u); return; }  /* 00500e82 JE 0x500e99 */
    c->eip = 0x500e82u; recomp_jump(c, 0x500e84u); return;
}
__attribute__((noinline)) void fn_00500e84(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00500e84 MOV ECX,EDI */
    {   /* 00500e86 CALL 0x41d4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500e8bu);
        recomp_call(c, 0x41d4e0u);
    }
    c->eip = 0x500e86u; recomp_jump(c, 0x500e8bu); return;
}
__attribute__((noinline)) void fn_00500e8b(X86 *RECOMP_CTX c) {
    {   /* 00500e8b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500e8c PUSH 0xa086cc */
        uint32_t v_ = 0xa086ccu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500e91 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x500e96u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x500e91u; recomp_jump(c, 0x500e96u); return;
}
__attribute__((noinline)) void fn_00500e96(X86 *RECOMP_CTX c) {
    {   /* 00500e96 ADD ESP,0x8 */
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
    c->eip = 0x500e96u; recomp_jump(c, 0x500e99u); return;
}
__attribute__((noinline)) void fn_00500e99(X86 *RECOMP_CTX c) {
    {   /* 00500e99 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00500e9a MOV AL,0x1 */
    {   /* 00500e9c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500e9d POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500e9e RET */
}
__attribute__((noinline)) void fn_00500ea0(X86 *RECOMP_CTX c) {
    {   /* 00500ea0 SUB ESP,0x10 */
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
    {   /* 00500ea3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500ea4 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500ea5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x28u));  /* 00500ea6 MOV ESI,dword ptr [ESP + 0x28] */
    {   /* 00500eaa PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500eab XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00500ead PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500eae PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500eb3 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500eb8 OR EAX,0xffffffff */
        uint32_t r_ = (c->r[0] | 0xffffffffu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00500ebb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500ebc PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(c->r[3]));  /* 00500ebd MOV dword ptr [ESP + 0x24],EBX */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 00500ec1 MOV dword ptr [ESP + 0x28],EBX */
    wr32((c->r[4] + 0x2cu), (uint32_t)(c->r[0]));  /* 00500ec5 MOV dword ptr [ESP + 0x2c],EAX */
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[0]));  /* 00500ec9 MOV dword ptr [ESP + 0x30],EAX */
    {   /* 00500ecd CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x500ed2u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x500ecdu; recomp_jump(c, 0x500ed2u); return;
}
__attribute__((noinline)) void fn_00500ed2(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 00500ed2 MOV EDI,EAX */
    {   /* 00500ed4 ADD ESP,0x14 */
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
    {   /* 00500ed7 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x500ed9u; recomp_jump(c, 0x5010a6u); return; }  /* 00500ed9 JE 0x5010a6 */
    c->eip = 0x500ed9u; recomp_jump(c, 0x500edfu); return;
}
__attribute__((noinline)) void fn_00500edf(X86 *RECOMP_CTX c) {
    {   /* 00500edf PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00500ee0 MOV ECX,EDI */
    {   /* 00500ee2 CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x500ee7u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x500ee2u; recomp_jump(c, 0x500ee7u); return;
}
__attribute__((noinline)) void fn_00500ee7(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 00500ee7 MOV EBP,EAX */
    c->r[0] = (c->r[4] + 0x1cu);  /* 00500ee9 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500eed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x1cu);  /* 00500eee LEA ECX,dword ptr [ESP + 0x1c] */
    {   /* 00500ef2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 00500ef3 MOV ECX,dword ptr [ESP + 0x40] */
    c->r[2] = (c->r[4] + 0x1cu);  /* 00500ef7 LEA EDX,dword ptr [ESP + 0x1c] */
    {   /* 00500efb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 00500efc MOV EDX,dword ptr [ESP + 0x40] */
    c->r[0] = (c->r[4] + 0x1cu);  /* 00500f00 LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500f04 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 00500f05 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 00500f09 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 00500f0a MOV ECX,dword ptr [ESP + 0x54] */
    {   /* 00500f0e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x40u));  /* 00500f0f MOV EDX,dword ptr [ESP + 0x40] */
    {   /* 00500f13 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x40u));  /* 00500f14 MOV EAX,dword ptr [ESP + 0x40] */
    {   /* 00500f18 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500f19 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500f1a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500f1b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500f1c CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500f21u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x500f1cu; recomp_jump(c, 0x500f21u); return;
}
__attribute__((noinline)) void fn_00500f21(X86 *RECOMP_CTX c) {
    {   /* 00500f21 ADD ESP,0x2c */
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
    {   /* 00500f24 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x500f26u; recomp_jump(c, 0x500f30u); return; }  /* 00500f26 JNE 0x500f30 */
    c->eip = 0x500f26u; recomp_jump(c, 0x500f28u); return;
}
__attribute__((noinline)) void fn_00500f28(X86 *RECOMP_CTX c) {
    {   /* 00500f28 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00500f29 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00500f2a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 00500f2b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 00500f2c ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00500f2f RET */
}
__attribute__((noinline)) void fn_00500f30(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00500f30 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[6] = (c->r[5] + 0x24u);  /* 00500f34 LEA ESI,dword ptr [EBP + 0x24] */
    {   /* 00500f37 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500f38 MOV ECX,ESI */
    {   /* 00500f3a CALL 0x460ff0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500f3fu);
        recomp_call(c, 0x460ff0u);
    }
    c->eip = 0x500f3au; recomp_jump(c, 0x500f3fu); return;
}
__attribute__((noinline)) void fn_00500f3f(X86 *RECOMP_CTX c) {
    {   /* 00500f3f CMP dword ptr [ESP + 0x14],EBX */
        uint32_t ad_ = (c->r[4] + 0x14u);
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
    c->r[3] = 0x80u;  /* 00500f43 MOV EBX,0x80 */
    if (c->eflags_zf) { c->eip = 0x500f48u; recomp_jump(c, 0x500f64u); return; }  /* 00500f48 JE 0x500f64 */
    c->eip = 0x500f48u; recomp_jump(c, 0x500f4au); return;
}
__attribute__((noinline)) void fn_00500f4a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 00500f4a MOV ECX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[6]);  /* 00500f4d MOV EDX,dword ptr [ESI] */
    {   /* 00500f4f OR ECX,EBX */
        uint32_t r_ = (c->r[1] | c->r[3]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[1]));  /* 00500f51 MOV dword ptr [ESI + 0x4],ECX */
    {   /* 00500f54 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500f56 MOV ECX,ESI */
    {   /* 00500f58 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x500f5bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500f58u; recomp_jump(c, 0x500f5bu); return;
}
__attribute__((noinline)) void fn_00500f5b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00500f5b MOV EAX,dword ptr [ESI] */
    {   /* 00500f5d PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500f5f MOV ECX,ESI */
    {   /* 00500f61 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x500f64u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500f61u; recomp_jump(c, 0x500f64u); return;
}
__attribute__((noinline)) void fn_00500f64(X86 *RECOMP_CTX c) {
    {   /* 00500f64 CMP EDI,dword ptr [0xad51d4] */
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
    if (c->eflags_zf) { c->eip = 0x500f6au; recomp_jump(c, 0x5010a6u); return; }  /* 00500f6a JE 0x5010a6 */
    c->eip = 0x500f6au; recomp_jump(c, 0x500f70u); return;
}
__attribute__((noinline)) void fn_00500f70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00500f70 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00500f74 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500f77u; recomp_jump(c, 0x500fa0u); return; }  /* 00500f77 JE 0x500fa0 */
    c->eip = 0x500f77u; recomp_jump(c, 0x500f79u); return;
}
__attribute__((noinline)) void fn_00500f79(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00500f79 MOV EDX,dword ptr [ESI] */
    {   /* 00500f7b PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500f7d MOV ECX,ESI */
    wr16((c->r[6] + 0x10u), (uint16_t)((uint16_t)c->r[0]));  /* 00500f7f MOV word ptr [ESI + 0x10],AX */
    {   /* 00500f83 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x500f86u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500f83u; recomp_jump(c, 0x500f86u); return;
}
__attribute__((noinline)) void fn_00500f86(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 00500f86 MOV EDX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32(c->r[6]);  /* 00500f89 MOV EAX,dword ptr [ESI] */
    {   /* 00500f8b OR EDX,EBX */
        uint32_t r_ = (c->r[2] | c->r[3]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00500f8d PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500f8f MOV ECX,ESI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 00500f91 MOV dword ptr [ESI + 0x4],EDX */
    {   /* 00500f94 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x500f97u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500f94u; recomp_jump(c, 0x500f97u); return;
}
__attribute__((noinline)) void fn_00500f97(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00500f97 MOV EDX,dword ptr [ESI] */
    {   /* 00500f99 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500f9b MOV ECX,ESI */
    {   /* 00500f9d CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x500fa0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500f9du; recomp_jump(c, 0x500fa0u); return;
}
__attribute__((noinline)) void fn_00500fa0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00500fa0 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00500fa4 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500fa7u; recomp_jump(c, 0x500fd0u); return; }  /* 00500fa7 JE 0x500fd0 */
    c->eip = 0x500fa7u; recomp_jump(c, 0x500fa9u); return;
}
__attribute__((noinline)) void fn_00500fa9(X86 *RECOMP_CTX c) {
    wr16((c->r[6] + 0x12u), (uint16_t)((uint16_t)c->r[0]));  /* 00500fa9 MOV word ptr [ESI + 0x12],AX */
    c->r[0] = rd32(c->r[6]);  /* 00500fad MOV EAX,dword ptr [ESI] */
    {   /* 00500faf PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500fb1 MOV ECX,ESI */
    {   /* 00500fb3 CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x500fb6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500fb3u; recomp_jump(c, 0x500fb6u); return;
}
__attribute__((noinline)) void fn_00500fb6(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 00500fb6 MOV EAX,dword ptr [ESI + 0x4] */
    c->r[2] = rd32(c->r[6]);  /* 00500fb9 MOV EDX,dword ptr [ESI] */
    {   /* 00500fbb OR EAX,EBX */
        uint32_t r_ = (c->r[0] | c->r[3]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00500fbd PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500fbf MOV ECX,ESI */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 00500fc1 MOV dword ptr [ESI + 0x4],EAX */
    {   /* 00500fc4 CALL dword ptr [EDX + 0x50] */
        uint32_t t_ = rd32((c->r[2] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x500fc7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500fc4u; recomp_jump(c, 0x500fc7u); return;
}
__attribute__((noinline)) void fn_00500fc7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00500fc7 MOV EAX,dword ptr [ESI] */
    {   /* 00500fc9 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00500fcb MOV ECX,ESI */
    {   /* 00500fcd CALL dword ptr [EAX + 0x50] */
        uint32_t t_ = rd32((c->r[0] + 0x50u));
        c->r[4] -= 4; wr32(c->r[4], 0x500fd0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x500fcdu; recomp_jump(c, 0x500fd0u); return;
}
__attribute__((noinline)) void fn_00500fd0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00500fd0 MOV ECX,EDI */
    {   /* 00500fd2 CALL 0x4cd4d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x500fd7u);
        recomp_call(c, 0x4cd4d0u);
    }
    c->eip = 0x500fd2u; recomp_jump(c, 0x500fd7u); return;
}
__attribute__((noinline)) void fn_00500fd7(X86 *RECOMP_CTX c) {
    {   /* 00500fd7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00500fd9 MOV ECX,EDI */
    c->r[3] = c->r[0];  /* 00500fdb MOV EBX,EAX */
    {   /* 00500fdd CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x500fe2u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x500fddu; recomp_jump(c, 0x500fe2u); return;
}
__attribute__((noinline)) void fn_00500fe2(X86 *RECOMP_CTX c) {
    {   /* 00500fe2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500fe4u; recomp_jump(c, 0x500febu); return; }  /* 00500fe4 JE 0x500feb */
    c->eip = 0x500fe4u; recomp_jump(c, 0x500fe6u); return;
}
__attribute__((noinline)) void fn_00500fe6(X86 *RECOMP_CTX c) {
    {   /* 00500fe6 ADD EAX,0x44 */
        uint32_t a_ = c->r[0], b_ = 0x44u;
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
    c->eip = 0x500fe9u; recomp_jump(c, 0x500fedu); return;  /* 00500fe9 JMP 0x500fed */
}
__attribute__((noinline)) void fn_00500feb(X86 *RECOMP_CTX c) {
    {   /* 00500feb XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x500febu; recomp_jump(c, 0x500fedu); return;
}
__attribute__((noinline)) void fn_00500fed(X86 *RECOMP_CTX c) {
    {   /* 00500fed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500fee PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00500fef CALL 0x47f440 */
        c->r[4] -= 4; wr32(c->r[4], 0x500ff4u);
        recomp_call(c, 0x47f440u);
    }
    c->eip = 0x500fefu; recomp_jump(c, 0x500ff4u); return;
}
__attribute__((noinline)) void fn_00500ff4(X86 *RECOMP_CTX c) {
    {   /* 00500ff4 ADD ESP,0x8 */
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
    {   /* 00500ff7 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[0];  /* 00500ff9 MOV ESI,EAX */
    if (c->eflags_zf) { c->eip = 0x500ffbu; recomp_jump(c, 0x50106du); return; }  /* 00500ffb JE 0x50106d */
    c->eip = 0x500ffbu; recomp_jump(c, 0x500ffdu); return;
}
__attribute__((noinline)) void fn_00500ffd(X86 *RECOMP_CTX c) {
    {   /* 00500ffd TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x500fffu; recomp_jump(c, 0x50106du); return; }  /* 00500fff JE 0x50106d */
    c->eip = 0x500fffu; recomp_jump(c, 0x501001u); return;
}
__attribute__((noinline)) void fn_00501001(X86 *RECOMP_CTX c) {
    {   /* 00501001 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00501003 MOV ECX,ESI */
    {   /* 00501005 CALL 0x47f670 */
        c->r[4] -= 4; wr32(c->r[4], 0x50100au);
        recomp_call(c, 0x47f670u);
    }
    c->eip = 0x501005u; recomp_jump(c, 0x50100au); return;
}
__attribute__((noinline)) void fn_0050100a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0050100a MOV ECX,ESI */
    {   /* 0050100c CALL 0x483e20 */
        c->r[4] -= 4; wr32(c->r[4], 0x501011u);
        recomp_call(c, 0x483e20u);
    }
    c->eip = 0x50100cu; recomp_jump(c, 0x501011u); return;
}
__attribute__((noinline)) void fn_00501011(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00501011 MOV ECX,ESI */
    {   /* 00501013 CALL 0x483cc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501018u);
        recomp_call(c, 0x483cc0u);
    }
    c->eip = 0x501013u; recomp_jump(c, 0x501018u); return;
}
__attribute__((noinline)) void fn_00501018(X86 *RECOMP_CTX c) {
    {   /* 00501018 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050101a PUSH 0xaaf6a0 */
        uint32_t v_ = 0xaaf6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050101f PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501024 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501026 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501027 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x50102cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x501027u; recomp_jump(c, 0x50102cu); return;
}
__attribute__((noinline)) void fn_0050102c(X86 *RECOMP_CTX c) {
    {   /* 0050102c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050102e PUSH 0xaafd74 */
        uint32_t v_ = 0xaafd74u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501033 PUSH 0xab0378 */
        uint32_t v_ = 0xab0378u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501038 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050103a PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[0];  /* 0050103b MOV ESI,EAX */
    {   /* 0050103d CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x501042u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x50103du; recomp_jump(c, 0x501042u); return;
}
__attribute__((noinline)) void fn_00501042(X86 *RECOMP_CTX c) {
    {   /* 00501042 ADD ESP,0x28 */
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
    {   /* 00501045 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501047u; recomp_jump(c, 0x50105bu); return; }  /* 00501047 JE 0x50105b */
    c->eip = 0x501047u; recomp_jump(c, 0x501049u); return;
}
__attribute__((noinline)) void fn_00501049(X86 *RECOMP_CTX c) {
    {   /* 00501049 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050104b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050104d PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050104f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501051 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00501052 MOV ECX,ESI */
    {   /* 00501054 CALL 0x5180c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501059u);
        recomp_call(c, 0x5180c0u);
    }
    c->eip = 0x501054u; recomp_jump(c, 0x501059u); return;
}
__attribute__((noinline)) void fn_00501059(X86 *RECOMP_CTX c) {
    c->eip = 0x501059u; recomp_jump(c, 0x50106du); return;  /* 00501059 JMP 0x50106d */
}
__attribute__((noinline)) void fn_0050105b(X86 *RECOMP_CTX c) {
    {   /* 0050105b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50105du; recomp_jump(c, 0x50106du); return; }  /* 0050105d JE 0x50106d */
    c->eip = 0x50105du; recomp_jump(c, 0x50105fu); return;
}
__attribute__((noinline)) void fn_0050105f(X86 *RECOMP_CTX c) {
    {   /* 0050105f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501061 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501063 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501065 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00501066 MOV ECX,EAX */
    {   /* 00501068 CALL 0x513200 */
        c->r[4] -= 4; wr32(c->r[4], 0x50106du);
        recomp_call(c, 0x513200u);
    }
    c->eip = 0x501068u; recomp_jump(c, 0x50106du); return;
}
__attribute__((noinline)) void fn_0050106d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0050106d MOV ECX,EDI */
    {   /* 0050106f CALL 0x4ce540 */
        c->r[4] -= 4; wr32(c->r[4], 0x501074u);
        recomp_call(c, 0x4ce540u);
    }
    c->eip = 0x50106fu; recomp_jump(c, 0x501074u); return;
}
__attribute__((noinline)) void fn_00501074(X86 *RECOMP_CTX c) {
    {   /* 00501074 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501076u; recomp_jump(c, 0x5010a6u); return; }  /* 00501076 JE 0x5010a6 */
    c->eip = 0x501076u; recomp_jump(c, 0x501078u); return;
}
__attribute__((noinline)) void fn_00501078(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00501078 MOV EDX,dword ptr [EDI] */
    {   /* 0050107a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050107c PUSH 0xaaf6a0 */
        uint32_t v_ = 0xaaf6a0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501081 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501086 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00501088 MOV ECX,EDI */
    {   /* 0050108a CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x501090u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50108au; recomp_jump(c, 0x501090u); return;
}
__attribute__((noinline)) void fn_00501090(X86 *RECOMP_CTX c) {
    {   /* 00501090 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501091 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x501096u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x501091u; recomp_jump(c, 0x501096u); return;
}
__attribute__((noinline)) void fn_00501096(X86 *RECOMP_CTX c) {
    {   /* 00501096 ADD ESP,0x14 */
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
    {   /* 00501099 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50109bu; recomp_jump(c, 0x5010a6u); return; }  /* 0050109b JE 0x5010a6 */
    c->eip = 0x50109bu; recomp_jump(c, 0x50109du); return;
}
__attribute__((noinline)) void fn_0050109d(X86 *RECOMP_CTX c) {
    {   /* 0050109d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 0050109f MOV ECX,EAX */
    {   /* 005010a1 CALL 0x517190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5010a6u);
        recomp_call(c, 0x517190u);
    }
    c->eip = 0x5010a1u; recomp_jump(c, 0x5010a6u); return;
}
__attribute__((noinline)) void fn_005010a6(X86 *RECOMP_CTX c) {
    {   /* 005010a6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005010a7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005010a8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005010a9 MOV AL,0x1 */
    {   /* 005010ab POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 005010ac ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005010af RET */
}
__attribute__((noinline)) void fn_005010b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005010b0 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 005010b4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005010b5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005010b7 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005010bc PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005010c1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005010c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005010c4 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5010c9u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5010c4u; recomp_jump(c, 0x5010c9u); return;
}
__attribute__((noinline)) void fn_005010c9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005010c9 MOV ESI,EAX */
    {   /* 005010cb ADD ESP,0x14 */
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
    {   /* 005010ce TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5010d0u; recomp_jump(c, 0x501116u); return; }  /* 005010d0 JE 0x501116 */
    c->eip = 0x5010d0u; recomp_jump(c, 0x5010d2u); return;
}
__attribute__((noinline)) void fn_005010d2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005010d2 MOV ECX,ESI */
    {   /* 005010d4 CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x5010d9u);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x5010d4u; recomp_jump(c, 0x5010d9u); return;
}
__attribute__((noinline)) void fn_005010d9(X86 *RECOMP_CTX c) {
    {   /* 005010d9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5010dbu; recomp_jump(c, 0x501116u); return; }  /* 005010db JE 0x501116 */
    c->eip = 0x5010dbu; recomp_jump(c, 0x5010ddu); return;
}
__attribute__((noinline)) void fn_005010dd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005010dd MOV ECX,ESI */
    {   /* 005010df CALL 0x646130 */
        c->r[4] -= 4; wr32(c->r[4], 0x5010e4u);
        recomp_call(c, 0x646130u);
    }
    c->eip = 0x5010dfu; recomp_jump(c, 0x5010e4u); return;
}
__attribute__((noinline)) void fn_005010e4(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[0] + 0x320u)));  /* 005010e4 FLD float ptr [EAX + 0x320] */
    wr32((c->r[0] + 0x320u), (uint32_t)(0x0u));  /* 005010ea MOV dword ptr [EAX + 0x320],0x0 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 005010f4 MOV AL,byte ptr [0xadb894] */
    {   /* 005010f9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5010fbu; recomp_jump(c, 0x501114u); return; }  /* 005010fb JE 0x501114 */
    c->eip = 0x5010fbu; recomp_jump(c, 0x5010fdu); return;
}
__attribute__((noinline)) void fn_005010fd(X86 *RECOMP_CTX c) {
    {   /* 005010fd SUB ESP,0x8 */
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
    {   /* 00501100 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 00501103 PUSH 0xa086f4 */
        uint32_t v_ = 0xa086f4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501108 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x50110du);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x501108u; recomp_jump(c, 0x50110du); return;
}
__attribute__((noinline)) void fn_0050110d(X86 *RECOMP_CTX c) {
    {   /* 0050110d ADD ESP,0xc */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501110 MOV AL,0x1 */
    {   /* 00501112 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501113 RET */
}
__attribute__((noinline)) void fn_00501114(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00501114 FSTP ST0 */
    c->eip = 0x501114u; recomp_jump(c, 0x501116u); return;
}
__attribute__((noinline)) void fn_00501116(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501116 MOV AL,0x1 */
    {   /* 00501118 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501119 RET */
}
__attribute__((noinline)) void fn_00501120(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501120 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501124 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00501128 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501129 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050112b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050112d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050112e CALL 0x4ee250 */
        c->r[4] -= 4; wr32(c->r[4], 0x501133u);
        recomp_call(c, 0x4ee250u);
    }
    c->eip = 0x50112eu; recomp_jump(c, 0x501133u); return;
}
__attribute__((noinline)) void fn_00501133(X86 *RECOMP_CTX c) {
    {   /* 00501133 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501136 RET */
}
__attribute__((noinline)) void fn_00501140(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501140 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501144 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00501148 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501149 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050114b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050114d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050114e CALL 0x4edbf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501153u);
        recomp_call(c, 0x4edbf0u);
    }
    c->eip = 0x50114eu; recomp_jump(c, 0x501153u); return;
}
__attribute__((noinline)) void fn_00501153(X86 *RECOMP_CTX c) {
    {   /* 00501153 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501156 RET */
}
__attribute__((noinline)) void fn_00501160(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501160 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501164 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00501168 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501169 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050116b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050116d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050116e CALL 0x4edc50 */
        c->r[4] -= 4; wr32(c->r[4], 0x501173u);
        recomp_call(c, 0x4edc50u);
    }
    c->eip = 0x50116eu; recomp_jump(c, 0x501173u); return;
}
__attribute__((noinline)) void fn_00501173(X86 *RECOMP_CTX c) {
    {   /* 00501173 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501176 RET */
}
__attribute__((noinline)) void fn_00501180(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501180 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501184 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00501188 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501189 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050118b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050118d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050118e CALL 0x4edcd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501193u);
        recomp_call(c, 0x4edcd0u);
    }
    c->eip = 0x50118eu; recomp_jump(c, 0x501193u); return;
}
__attribute__((noinline)) void fn_00501193(X86 *RECOMP_CTX c) {
    {   /* 00501193 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501196 RET */
}
__attribute__((noinline)) void fn_005011a0(X86 *RECOMP_CTX c) {
    {   /* 005011a0 SUB ESP,0x208 */
        uint32_t a_ = c->r[4], b_ = 0x208u;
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
    c->r[0] = rd32(0xad3404u);  /* 005011a6 MOV EAX,dword ptr [0xad3404] */
    c->r[2] = rd32((c->r[4] + 0x220u));  /* 005011ab MOV EDX,dword ptr [ESP + 0x220] */
    {   /* 005011b2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x208u), (uint32_t)(c->r[0]));  /* 005011b3 MOV dword ptr [ESP + 0x208],EAX */
    c->r[0] = (c->r[4] + 0x4u);  /* 005011ba LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 005011be PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x224u));  /* 005011bf MOV EAX,dword ptr [ESP + 0x224] */
    c->r[1] = (c->r[4] + 0x10u);  /* 005011c6 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 005011ca PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x224u));  /* 005011cb MOV ECX,dword ptr [ESP + 0x224] */
    {   /* 005011d2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x224u));  /* 005011d3 MOV EDX,dword ptr [ESP + 0x224] */
    {   /* 005011da PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x23cu));  /* 005011db MOV EAX,dword ptr [ESP + 0x23c] */
    {   /* 005011e2 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x228u));  /* 005011e3 MOV ECX,dword ptr [ESP + 0x228] */
    {   /* 005011ea PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x228u));  /* 005011eb MOV EDX,dword ptr [ESP + 0x228] */
    {   /* 005011f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005011f3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005011f4 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005011f6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x30u), (uint32_t)(c->r[7]));  /* 005011f7 MOV dword ptr [ESP + 0x30],EDI */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[7]));  /* 005011fb MOV dword ptr [ESP + 0x28],EDI */
    {   /* 005011ff CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501204u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5011ffu; recomp_jump(c, 0x501204u); return;
}
__attribute__((noinline)) void fn_00501204(X86 *RECOMP_CTX c) {
    {   /* 00501204 ADD ESP,0x24 */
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
    {   /* 00501207 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501209u; recomp_jump(c, 0x50121fu); return; }  /* 00501209 JNE 0x50121f */
    c->eip = 0x501209u; recomp_jump(c, 0x50120bu); return;
}
__attribute__((noinline)) void fn_0050120b(X86 *RECOMP_CTX c) {
    {   /* 0050120b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x204u));  /* 0050120c MOV ECX,dword ptr [ESP + 0x204] */
    {   /* 00501213 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x501218u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x501213u; recomp_jump(c, 0x501218u); return;
}
__attribute__((noinline)) void fn_00501218(X86 *RECOMP_CTX c) {
    {   /* 00501218 ADD ESP,0x208 */
        uint32_t a_ = c->r[4], b_ = 0x208u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050121e RET */
}
__attribute__((noinline)) void fn_0050121f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 0050121f MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00501223 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501224 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501225 PUSH 0x2 */
        uint32_t v_ = 0x2u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501227 CALL 0x559d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x50122cu);
        recomp_call(c, 0x559d00u);
    }
    c->eip = 0x501227u; recomp_jump(c, 0x50122cu); return;
}
__attribute__((noinline)) void fn_0050122c(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad76b4u);  /* 0050122c MOV ECX,dword ptr [0xad76b4] */
    {   /* 00501232 ADD ESP,0x8 */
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
    {   /* 00501235 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501236 CALL 0x441ca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50123bu);
        recomp_call(c, 0x441ca0u);
    }
    c->eip = 0x501236u; recomp_jump(c, 0x50123bu); return;
}
__attribute__((noinline)) void fn_0050123b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0050123b MOV ESI,EAX */
    {   /* 0050123d CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x50123fu; recomp_jump(c, 0x50152du); return; }  /* 0050123f JE 0x50152d */
    c->eip = 0x50123fu; recomp_jump(c, 0x501245u); return;
}
__attribute__((noinline)) void fn_00501245(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 00501245 MOV EAX,dword ptr [ESI + 0x2c] */
    c->r[1] = rd32(0xad51d4u);  /* 00501248 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0050124e PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050124f PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501250 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501251 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501256u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x501251u; recomp_jump(c, 0x501256u); return;
}
__attribute__((noinline)) void fn_00501256(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00501256 MOV ECX,dword ptr [0xad51d4] */
    c->r[5] = rd32((c->r[1] + 0x184u));  /* 0050125c MOV EBP,dword ptr [ECX + 0x184] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 00501262 MOV dword ptr [ESP + 0x1c],EAX */
    c->r[3] = c->r[0];  /* 00501266 MOV EBX,EAX */
    {   /* 00501268 CMP dword ptr [ESP + 0x10],EDI */
        uint32_t ad_ = (c->r[4] + 0x10u);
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
    if (c->eflags_zf) { c->eip = 0x50126cu; recomp_jump(c, 0x50133au); return; }  /* 0050126c JE 0x50133a */
    c->eip = 0x50126cu; recomp_jump(c, 0x501272u); return;
}
__attribute__((noinline)) void fn_00501272(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 00501272 MOV EAX,dword ptr [ESI + 0x2c] */
    c->r[1] = rd32(0xad51d4u);  /* 00501275 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0050127b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050127c CALL 0x649730 */
        c->r[4] -= 4; wr32(c->r[4], 0x501281u);
        recomp_call(c, 0x649730u);
    }
    c->eip = 0x50127cu; recomp_jump(c, 0x501281u); return;
}
__attribute__((noinline)) void fn_00501281(X86 *RECOMP_CTX c) {
    {   /* 00501281 FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[1] = rd32(0xad51d4u);  /* 00501285 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0050128b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050128c CALL 0x649770 */
        c->r[4] -= 4; wr32(c->r[4], 0x501291u);
        recomp_call(c, 0x649770u);
    }
    c->eip = 0x50128cu; recomp_jump(c, 0x501291u); return;
}
__attribute__((noinline)) void fn_00501291(X86 *RECOMP_CTX c) {
    {   /* 00501291 FSUBR float ptr [ESP + 0x14] */
        double v_ = (double)rdf32((c->r[4] + 0x14u));
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 00501295 MOV EAX,dword ptr [ESI + 0x2c] */
    c->r[1] = rd32(0xad51d4u);  /* 00501298 MOV ECX,dword ptr [0xad51d4] */
    {   /* 0050129e FSTP float ptr [ESP + 0x14] */
        wrf32((c->r[4] + 0x14u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 005012a2 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 005012a6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005012a7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005012a8 CALL 0x649700 */
        c->r[4] -= 4; wr32(c->r[4], 0x5012adu);
        recomp_call(c, 0x649700u);
    }
    c->eip = 0x5012a8u; recomp_jump(c, 0x5012adu); return;
}
__attribute__((noinline)) void fn_005012ad(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x2cu));  /* 005012ad MOV EDI,dword ptr [ESI + 0x2c] */
    c->r[1] = rd32(0xad51d4u);  /* 005012b0 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005012b6 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005012b7 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5012bcu);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5012b7u; recomp_jump(c, 0x5012bcu); return;
}
__attribute__((noinline)) void fn_005012bc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005012bc MOV ECX,dword ptr [0xad51d4] */
    {   /* 005012c2 INC EAX */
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
    {   /* 005012c3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005012c4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005012c5 CALL 0x648a50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5012cau);
        recomp_call(c, 0x648a50u);
    }
    c->eip = 0x5012c5u; recomp_jump(c, 0x5012cau); return;
}
__attribute__((noinline)) void fn_005012ca(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 005012ca MOV EAX,dword ptr [ESI + 0x2c] */
    c->r[1] = rd32(0xad51d4u);  /* 005012cd MOV ECX,dword ptr [0xad51d4] */
    {   /* 005012d3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005012d4 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5012d9u);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x5012d4u; recomp_jump(c, 0x5012d9u); return;
}
__attribute__((noinline)) void fn_005012d9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x2cu));  /* 005012d9 MOV ECX,dword ptr [ESI + 0x2c] */
    c->r[2] = rd32(0xad51d4u);  /* 005012dc MOV EDX,dword ptr [0xad51d4] */
    c->r[3] = c->r[0];  /* 005012e2 MOV EBX,EAX */
    c->r[0] = (c->r[2] + c->r[1] * 4u + 0x158u);  /* 005012e4 LEA EAX,dword ptr [EDX + ECX*0x4 + 0x158] */
    {   /* 005012eb INC dword ptr [EAX] */
        uint32_t ad_ = c->r[0];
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
    c->r[0] = rd32((c->r[6] + 0x34u));  /* 005012ed MOV EAX,dword ptr [ESI + 0x34] */
    c->r[1] = rd32(0xad51d4u);  /* 005012f0 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005012f6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005012f7 CALL 0x6497d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5012fcu);
        recomp_call(c, 0x6497d0u);
    }
    c->eip = 0x5012f7u; recomp_jump(c, 0x5012fcu); return;
}
__attribute__((noinline)) void fn_005012fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x30u));  /* 005012fc MOV ECX,dword ptr [ESI + 0x30] */
    {   /* 005012ff PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 00501300 MOV ECX,dword ptr [0xad51d4] */
    {   /* 00501306 CALL 0x64c600 */
        c->r[4] -= 4; wr32(c->r[4], 0x50130bu);
        recomp_call(c, 0x64c600u);
    }
    c->eip = 0x501306u; recomp_jump(c, 0x50130bu); return;
}
__attribute__((noinline)) void fn_0050130b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x2cu));  /* 0050130b MOV EAX,dword ptr [ESI + 0x2c] */
    c->r[1] = rd32(0xad51d4u);  /* 0050130e MOV ECX,dword ptr [0xad51d4] */
    {   /* 00501314 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501315 CALL 0x5d23d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50131au);
        recomp_call(c, 0x5d23d0u);
    }
    c->eip = 0x501315u; recomp_jump(c, 0x50131au); return;
}
__attribute__((noinline)) void fn_0050131a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 0050131a MOV ECX,EAX */
    {   /* 0050131c CALL 0x511820 */
        c->r[4] -= 4; wr32(c->r[4], 0x501321u);
        recomp_call(c, 0x511820u);
    }
    c->eip = 0x50131cu; recomp_jump(c, 0x501321u); return;
}
__attribute__((noinline)) void fn_00501321(X86 *RECOMP_CTX c) {
    {   /* 00501321 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501323u; recomp_jump(c, 0x501330u); return; }  /* 00501323 JE 0x501330 */
    c->eip = 0x501323u; recomp_jump(c, 0x501325u); return;
}
__attribute__((noinline)) void fn_00501325(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00501325 MOV EAX,dword ptr [0xad51d4] */
    {   /* 0050132a INC dword ptr [EAX + 0x184] */
        uint32_t ad_ = (c->r[0] + 0x184u);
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
    c->eip = 0x50132au; recomp_jump(c, 0x501330u); return;
}
__attribute__((noinline)) void fn_00501330(X86 *RECOMP_CTX c) {
    {   /* 00501330 DEC dword ptr [ESP + 0x10] */
        uint32_t ad_ = (c->r[4] + 0x10u);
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
    if (!c->eflags_zf) { c->eip = 0x501334u; recomp_jump(c, 0x501272u); return; }  /* 00501334 JNE 0x501272 */
    c->eip = 0x501334u; recomp_jump(c, 0x50133au); return;
}
__attribute__((noinline)) void fn_0050133a(X86 *RECOMP_CTX c) {
    {   /* 0050133a PUSH 0x3ec */
        uint32_t v_ = 0x3ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050133f XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00501341 CALL 0x57cf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x501346u);
        recomp_call(c, 0x57cf10u);
    }
    c->eip = 0x501341u; recomp_jump(c, 0x501346u); return;
}
__attribute__((noinline)) void fn_00501346(X86 *RECOMP_CTX c) {
    {   /* 00501346 ADD ESP,0x4 */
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
    {   /* 00501349 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50134bu; recomp_jump(c, 0x50136bu); return; }  /* 0050134b JE 0x50136b */
    c->eip = 0x50134bu; recomp_jump(c, 0x50134du); return;
}
__attribute__((noinline)) void fn_0050134d(X86 *RECOMP_CTX c) {
    {   /* 0050134d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050134e PUSH 0xab5a78 */
        uint32_t v_ = 0xab5a78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501353 PUSH 0xab5a2c */
        uint32_t v_ = 0xab5a2cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501358 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00501359 MOV ECX,EAX */
    {   /* 0050135b CALL 0x57cb90 */
        c->r[4] -= 4; wr32(c->r[4], 0x501360u);
        recomp_call(c, 0x57cb90u);
    }
    c->eip = 0x50135bu; recomp_jump(c, 0x501360u); return;
}
__attribute__((noinline)) void fn_00501360(X86 *RECOMP_CTX c) {
    {   /* 00501360 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501361 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x501366u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x501361u; recomp_jump(c, 0x501366u); return;
}
__attribute__((noinline)) void fn_00501366(X86 *RECOMP_CTX c) {
    {   /* 00501366 ADD ESP,0x14 */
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
    c->r[7] = c->r[0];  /* 00501369 MOV EDI,EAX */
    c->eip = 0x501369u; recomp_jump(c, 0x50136bu); return;
}
__attribute__((noinline)) void fn_0050136b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51d4u);  /* 0050136b MOV EDX,dword ptr [0xad51d4] */
    c->r[0] = rd32((c->r[2] + 0x184u));  /* 00501371 MOV EAX,dword ptr [EDX + 0x184] */
    {   /* 00501377 CMP EBP,EAX */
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
    if (c->eflags_zf) { c->eip = 0x501379u; recomp_jump(c, 0x501427u); return; }  /* 00501379 JE 0x501427 */
    c->eip = 0x501379u; recomp_jump(c, 0x50137fu); return;
}
__attribute__((noinline)) void fn_0050137f(X86 *RECOMP_CTX c) {
    {   /* 0050137f CMP EAX,0xa */
        uint32_t a_ = c->r[0], b_ = 0xau;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x501382u; recomp_jump(c, 0x501427u); return; }  /* 00501382 JL 0x501427 */
    c->eip = 0x501382u; recomp_jump(c, 0x501388u); return;
}
__attribute__((noinline)) void fn_00501388(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00501388 MOV ECX,EDI */
    {   /* 0050138a CALL 0x598680 */
        c->r[4] -= 4; wr32(c->r[4], 0x50138fu);
        recomp_call(c, 0x598680u);
    }
    c->eip = 0x50138au; recomp_jump(c, 0x50138fu); return;
}
__attribute__((noinline)) void fn_0050138f(X86 *RECOMP_CTX c) {
    {   /* 0050138f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501391u; recomp_jump(c, 0x501427u); return; }  /* 00501391 JNE 0x501427 */
    c->eip = 0x501391u; recomp_jump(c, 0x501397u); return;
}
__attribute__((noinline)) void fn_00501397(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf820u);  /* 00501397 MOV EAX,dword ptr [0xadf820] */
    c->r[1] = rd32(0xadf1e8u);  /* 0050139c MOV ECX,dword ptr [0xadf1e8] */
    c->r[7] = rd32(0xadebc0u);  /* 005013a2 MOV EDI,dword ptr [0xadebc0] */
    {   /* 005013a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005013a9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005013aa MOV ECX,ESI */
    {   /* 005013ac CALL 0x5239c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5013b1u);
        recomp_call(c, 0x5239c0u);
    }
    c->eip = 0x5013acu; recomp_jump(c, 0x5013b1u); return;
}
__attribute__((noinline)) void fn_005013b1(X86 *RECOMP_CTX c) {
    {   /* 005013b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005013b2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x30u);  /* 005013b3 LEA EDX,dword ptr [ESP + 0x30] */
    {   /* 005013b7 PUSH 0xa08730 */
        uint32_t v_ = 0xa08730u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005013bc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005013bd CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x5013c2u);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x5013bdu; recomp_jump(c, 0x5013c2u); return;
}
__attribute__((noinline)) void fn_005013c2(X86 *RECOMP_CTX c) {
    {   /* 005013c2 PUSH 0x40800000 */
        uint32_t v_ = 0x40800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005013c7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x40u);  /* 005013c9 LEA EAX,dword ptr [ESP + 0x40] */
    {   /* 005013cd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005013cf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005013d0 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5013d5u);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x5013d0u; recomp_jump(c, 0x5013d5u); return;
}
__attribute__((noinline)) void fn_005013d5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 005013d5 MOV ECX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[1] + 0x20u));  /* 005013db MOV ECX,dword ptr [ECX + 0x20] */
    {   /* 005013de ADD ESP,0x28 */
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
    {   /* 005013e1 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5013e3u; recomp_jump(c, 0x501415u); return; }  /* 005013e3 JE 0x501415 */
    c->eip = 0x5013e3u; recomp_jump(c, 0x5013e5u); return;
}
__attribute__((noinline)) void fn_005013e5(X86 *RECOMP_CTX c) {
    {   /* 005013e5 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005013e7 PUSH 0x121 */
        uint32_t v_ = 0x121u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005013ec PUSH 0xa08720 */
        uint32_t v_ = 0xa08720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005013f1 CALL 0x695190 */
        c->r[4] -= 4; wr32(c->r[4], 0x5013f6u);
        recomp_call(c, 0x695190u);
    }
    c->eip = 0x5013f1u; recomp_jump(c, 0x5013f6u); return;
}
__attribute__((noinline)) void fn_005013f6(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 005013f6 MOV EDI,EAX */
    {   /* 005013f8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 005013fa MOV ECX,EDI */
    {   /* 005013fc CALL 0x69de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x501401u);
        recomp_call(c, 0x69de90u);
    }
    c->eip = 0x5013fcu; recomp_jump(c, 0x501401u); return;
}
__attribute__((noinline)) void fn_00501401(X86 *RECOMP_CTX c) {
    {   /* 00501401 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501403u; recomp_jump(c, 0x501415u); return; }  /* 00501403 JE 0x501415 */
    c->eip = 0x501403u; recomp_jump(c, 0x501405u); return;
}
__attribute__((noinline)) void fn_00501405(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00501405 MOV ECX,EDI */
    {   /* 00501407 CALL 0x69de60 */
        c->r[4] -= 4; wr32(c->r[4], 0x50140cu);
        recomp_call(c, 0x69de60u);
    }
    c->eip = 0x501407u; recomp_jump(c, 0x50140cu); return;
}
__attribute__((noinline)) void fn_0050140c(X86 *RECOMP_CTX c) {
    {   /* 0050140c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050140d CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501412u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x50140du; recomp_jump(c, 0x501412u); return;
}
__attribute__((noinline)) void fn_00501412(X86 *RECOMP_CTX c) {
    {   /* 00501412 ADD ESP,0x4 */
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
    c->eip = 0x501412u; recomp_jump(c, 0x501415u); return;
}
__attribute__((noinline)) void fn_00501415(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51d4u);  /* 00501415 MOV EDX,dword ptr [0xad51d4] */
    wr8((c->r[2] + 0x1dcu), (uint8_t)(0x1u));  /* 0050141b MOV byte ptr [EDX + 0x1dc],0x1 */
    c->eip = 0x501422u; recomp_jump(c, 0x5014a1u); return;  /* 00501422 JMP 0x5014a1 */
}
__attribute__((noinline)) void fn_00501427(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadf1e8u);  /* 00501427 MOV EAX,dword ptr [0xadf1e8] */
    c->r[7] = rd32(0xadebc0u);  /* 0050142c MOV EDI,dword ptr [0xadebc0] */
    {   /* 00501432 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00501433 MOV ECX,ESI */
    {   /* 00501435 CALL 0x5239c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50143au);
        recomp_call(c, 0x5239c0u);
    }
    c->eip = 0x501435u; recomp_jump(c, 0x50143au); return;
}
__attribute__((noinline)) void fn_0050143a(X86 *RECOMP_CTX c) {
    {   /* 0050143a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050143b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 0050143c LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 00501440 PUSH 0xa08714 */
        uint32_t v_ = 0xa08714u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501445 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501446 CALL 0x960c56 */
        c->r[4] -= 4; wr32(c->r[4], 0x50144bu);
        recomp_call(c, 0x960c56u);
    }
    c->eip = 0x501446u; recomp_jump(c, 0x50144bu); return;
}
__attribute__((noinline)) void fn_0050144b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51a8u);  /* 0050144b MOV EDX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[2] + 0x20u));  /* 00501451 MOV ECX,dword ptr [EDX + 0x20] */
    {   /* 00501454 ADD ESP,0x14 */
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
    {   /* 00501457 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501459u; recomp_jump(c, 0x50148bu); return; }  /* 00501459 JE 0x50148b */
    c->eip = 0x501459u; recomp_jump(c, 0x50145bu); return;
}
__attribute__((noinline)) void fn_0050145b(X86 *RECOMP_CTX c) {
    {   /* 0050145b PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050145d PUSH 0x121 */
        uint32_t v_ = 0x121u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501462 PUSH 0xa08720 */
        uint32_t v_ = 0xa08720u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501467 CALL 0x695190 */
        c->r[4] -= 4; wr32(c->r[4], 0x50146cu);
        recomp_call(c, 0x695190u);
    }
    c->eip = 0x501467u; recomp_jump(c, 0x50146cu); return;
}
__attribute__((noinline)) void fn_0050146c(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0050146c MOV EDI,EAX */
    {   /* 0050146e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 00501470 MOV ECX,EDI */
    {   /* 00501472 CALL 0x69de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x501477u);
        recomp_call(c, 0x69de90u);
    }
    c->eip = 0x501472u; recomp_jump(c, 0x501477u); return;
}
__attribute__((noinline)) void fn_00501477(X86 *RECOMP_CTX c) {
    {   /* 00501477 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501479u; recomp_jump(c, 0x50148bu); return; }  /* 00501479 JE 0x50148b */
    c->eip = 0x501479u; recomp_jump(c, 0x50147bu); return;
}
__attribute__((noinline)) void fn_0050147b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 0050147b MOV ECX,EDI */
    {   /* 0050147d CALL 0x69de60 */
        c->r[4] -= 4; wr32(c->r[4], 0x501482u);
        recomp_call(c, 0x69de60u);
    }
    c->eip = 0x50147du; recomp_jump(c, 0x501482u); return;
}
__attribute__((noinline)) void fn_00501482(X86 *RECOMP_CTX c) {
    {   /* 00501482 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501483 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501488u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x501483u; recomp_jump(c, 0x501488u); return;
}
__attribute__((noinline)) void fn_00501488(X86 *RECOMP_CTX c) {
    {   /* 00501488 ADD ESP,0x4 */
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
    c->eip = 0x501488u; recomp_jump(c, 0x50148bu); return;
}
__attribute__((noinline)) void fn_0050148b(X86 *RECOMP_CTX c) {
    {   /* 0050148b PUSH 0xbf800000 */
        uint32_t v_ = 0xbf800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501490 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x28u);  /* 00501492 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 00501496 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501498 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501499 CALL 0x56e190 */
        c->r[4] -= 4; wr32(c->r[4], 0x50149eu);
        recomp_call(c, 0x56e190u);
    }
    c->eip = 0x501499u; recomp_jump(c, 0x50149eu); return;
}
__attribute__((noinline)) void fn_0050149e(X86 *RECOMP_CTX c) {
    {   /* 0050149e ADD ESP,0x10 */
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
    c->eip = 0x50149eu; recomp_jump(c, 0x5014a1u); return;
}
__attribute__((noinline)) void fn_005014a1(X86 *RECOMP_CTX c) {
    {   /* 005014a1 CMP EBX,dword ptr [ESP + 0x1c] */
        uint32_t a_ = c->r[3], b_ = rd32((c->r[4] + 0x1cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5014a5u; recomp_jump(c, 0x501526u); return; }  /* 005014a5 JE 0x501526 */
    c->eip = 0x5014a5u; recomp_jump(c, 0x5014abu); return;
}
__attribute__((noinline)) void fn_005014ab(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xade800u);  /* 005014ab MOV ECX,dword ptr [0xade800] */
    {   /* 005014b1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005014b3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005014b4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005014b6 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005014b8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005014b9 MOV ECX,ESI */
    {   /* 005014bb CALL 0x5239e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5014c0u);
        recomp_call(c, 0x5239e0u);
    }
    c->eip = 0x5014bbu; recomp_jump(c, 0x5014c0u); return;
}
__attribute__((noinline)) void fn_005014c0(X86 *RECOMP_CTX c) {
    {   /* 005014c0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005014c1 CALL 0x56d020 */
        c->r[4] -= 4; wr32(c->r[4], 0x5014c6u);
        recomp_call(c, 0x56d020u);
    }
    c->eip = 0x5014c1u; recomp_jump(c, 0x5014c6u); return;
}
__attribute__((noinline)) void fn_005014c6(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x2cu));  /* 005014c6 MOV ESI,dword ptr [ESI + 0x2c] */
    {   /* 005014c9 ADD ESP,0x14 */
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
    {   /* 005014cc CMP ESI,0xe */
        uint32_t a_ = c->r[6], b_ = 0xeu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5014cfu; recomp_jump(c, 0x5014dbu); return; }  /* 005014cf JE 0x5014db */
    c->eip = 0x5014cfu; recomp_jump(c, 0x5014d1u); return;
}
__attribute__((noinline)) void fn_005014d1(X86 *RECOMP_CTX c) {
    {   /* 005014d1 CMP ESI,0xf */
        uint32_t a_ = c->r[6], b_ = 0xfu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x5014d4u; recomp_jump(c, 0x501526u); return; }  /* 005014d4 JLE 0x501526 */
    c->eip = 0x5014d4u; recomp_jump(c, 0x5014d6u); return;
}
__attribute__((noinline)) void fn_005014d6(X86 *RECOMP_CTX c) {
    {   /* 005014d6 CMP ESI,0x11 */
        uint32_t a_ = c->r[6], b_ = 0x11u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x5014d9u; recomp_jump(c, 0x501526u); return; }  /* 005014d9 JG 0x501526 */
    c->eip = 0x5014d9u; recomp_jump(c, 0x5014dbu); return;
}
__attribute__((noinline)) void fn_005014db(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005014db MOV ECX,dword ptr [0xad51d4] */
    {   /* 005014e1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005014e3 CALL 0x6499a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5014e8u);
        recomp_call(c, 0x6499a0u);
    }
    c->eip = 0x5014e3u; recomp_jump(c, 0x5014e8u); return;
}
__attribute__((noinline)) void fn_005014e8(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 005014e8 MOV ESI,EAX */
    c->r[1] = c->r[6];  /* 005014ea MOV ECX,ESI */
    {   /* 005014ec CALL 0x46cc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x5014f1u);
        recomp_call(c, 0x46cc30u);
    }
    c->eip = 0x5014ecu; recomp_jump(c, 0x5014f1u); return;
}
__attribute__((noinline)) void fn_005014f1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad51d4u);  /* 005014f1 MOV EDX,dword ptr [0xad51d4] */
    {   /* 005014f7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005014f9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 005014fa MOV ECX,ESI */
    {   /* 005014fc CALL 0x46f8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501501u);
        recomp_call(c, 0x46f8e0u);
    }
    c->eip = 0x5014fcu; recomp_jump(c, 0x501501u); return;
}
__attribute__((noinline)) void fn_00501501(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00501501 MOV ECX,dword ptr [0xad51d4] */
    {   /* 00501507 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501509 CALL 0x6499a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50150eu);
        recomp_call(c, 0x6499a0u);
    }
    c->eip = 0x501509u; recomp_jump(c, 0x50150eu); return;
}
__attribute__((noinline)) void fn_0050150e(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0050150e MOV ESI,EAX */
    c->r[1] = c->r[6];  /* 00501510 MOV ECX,ESI */
    {   /* 00501512 CALL 0x46cc30 */
        c->r[4] -= 4; wr32(c->r[4], 0x501517u);
        recomp_call(c, 0x46cc30u);
    }
    c->eip = 0x501512u; recomp_jump(c, 0x501517u); return;
}
__attribute__((noinline)) void fn_00501517(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00501517 MOV EAX,dword ptr [0xad51d4] */
    {   /* 0050151c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050151e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050151f MOV ECX,ESI */
    {   /* 00501521 CALL 0x46f8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501526u);
        recomp_call(c, 0x46f8e0u);
    }
    c->eip = 0x501521u; recomp_jump(c, 0x501526u); return;
}
__attribute__((noinline)) void fn_00501526(X86 *RECOMP_CTX c) {
    {   /* 00501526 CALL 0x56dc80 */
        c->r[4] -= 4; wr32(c->r[4], 0x50152bu);
        recomp_call(c, 0x56dc80u);
    }
    c->eip = 0x501526u; recomp_jump(c, 0x50152bu); return;
}
__attribute__((noinline)) void fn_0050152b(X86 *RECOMP_CTX c) {
    {   /* 0050152b POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0050152c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x50152cu; recomp_jump(c, 0x50152du); return;
}
__attribute__((noinline)) void fn_0050152d(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20cu));  /* 0050152d MOV ECX,dword ptr [ESP + 0x20c] */
    {   /* 00501534 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501535 MOV AL,0x1 */
    {   /* 00501537 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00501538 CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x50153du);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x501538u; recomp_jump(c, 0x50153du); return;
}
__attribute__((noinline)) void fn_0050153d(X86 *RECOMP_CTX c) {
    {   /* 0050153d ADD ESP,0x208 */
        uint32_t a_ = c->r[4], b_ = 0x208u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501543 RET */
}
__attribute__((noinline)) void fn_00501550(X86 *RECOMP_CTX c) {
    {   /* 00501550 SUB ESP,0x8 */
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
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00501553 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = (c->r[4] + 0x4u);  /* 00501557 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 0050155b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0050155c MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = (c->r[4] + 0x4u);  /* 00501560 LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 00501564 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00501565 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00501569 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 0050156a MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0050156e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0050156f MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 00501573 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00501574 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 00501578 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 00501579 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0050157d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050157e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050157f PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 00501580 MOV dword ptr [ESP + 0x24],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 00501588 MOV dword ptr [ESP + 0x28],0x0 */
    {   /* 00501590 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501595u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x501590u; recomp_jump(c, 0x501595u); return;
}
__attribute__((noinline)) void fn_00501595(X86 *RECOMP_CTX c) {
    {   /* 00501595 ADD ESP,0x24 */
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
    {   /* 00501598 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50159au; recomp_jump(c, 0x5015a0u); return; }  /* 0050159a JNE 0x5015a0 */
    c->eip = 0x50159au; recomp_jump(c, 0x50159cu); return;
}
__attribute__((noinline)) void fn_0050159c(X86 *RECOMP_CTX c) {
    {   /* 0050159c ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050159f RET */
}
__attribute__((noinline)) void fn_005015a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[4]);  /* 005015a0 MOV EAX,dword ptr [ESP] */
    {   /* 005015a3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x5015a5u; recomp_jump(c, 0x5015ceu); return; }  /* 005015a5 JL 0x5015ce */
    c->eip = 0x5015a5u; recomp_jump(c, 0x5015a7u); return;
}
__attribute__((noinline)) void fn_005015a7(X86 *RECOMP_CTX c) {
    {   /* 005015a7 CMP EAX,0x8 */
        uint32_t a_ = c->r[0], b_ = 0x8u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x5015aau; recomp_jump(c, 0x5015ceu); return; }  /* 005015aa JGE 0x5015ce */
    c->eip = 0x5015aau; recomp_jump(c, 0x5015acu); return;
}
__attribute__((noinline)) void fn_005015ac(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005015ac MOV ECX,dword ptr [0xad51d4] */
    {   /* 005015b2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005015b3 CALL 0x5e4e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5015b8u);
        recomp_call(c, 0x5e4e70u);
    }
    c->eip = 0x5015b3u; recomp_jump(c, 0x5015b8u); return;
}
__attribute__((noinline)) void fn_005015b8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 005015b8 MOV ECX,dword ptr [ESP + 0x4] */
    c->r[2] = rd32(c->r[4]);  /* 005015bc MOV EDX,dword ptr [ESP] */
    {   /* 005015bf ADD EAX,ECX */
        uint32_t a_ = c->r[0], b_ = c->r[1];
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
    c->r[1] = rd32(0xad51d4u);  /* 005015c1 MOV ECX,dword ptr [0xad51d4] */
    {   /* 005015c7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005015c8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005015c9 CALL 0x648a50 */
        c->r[4] -= 4; wr32(c->r[4], 0x5015ceu);
        recomp_call(c, 0x648a50u);
    }
    c->eip = 0x5015c9u; recomp_jump(c, 0x5015ceu); return;
}
__attribute__((noinline)) void fn_005015ce(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005015ce MOV AL,0x1 */
    {   /* 005015d0 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005015d3 RET */
}
__attribute__((noinline)) void fn_005015e0(X86 *RECOMP_CTX c) {
    {   /* 005015e0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005015e1 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005015e5 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = c->r[4];  /* 005015e9 LEA EAX,dword ptr [ESP] */
    {   /* 005015ec PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 005015ed MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 005015f1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 005015f2 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 005015f6 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 005015f7 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 005015fb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005015fc MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00501600 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00501601 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00501605 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501606 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501607 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00501608 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00501610 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501615u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x501610u; recomp_jump(c, 0x501615u); return;
}
__attribute__((noinline)) void fn_00501615(X86 *RECOMP_CTX c) {
    {   /* 00501615 ADD ESP,0x20 */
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
    {   /* 00501618 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50161au; recomp_jump(c, 0x50161eu); return; }  /* 0050161a JNE 0x50161e */
    c->eip = 0x50161au; recomp_jump(c, 0x50161cu); return;
}
__attribute__((noinline)) void fn_0050161c(X86 *RECOMP_CTX c) {
    {   /* 0050161c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050161d RET */
}
__attribute__((noinline)) void fn_0050161e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[4]);  /* 0050161e MOV EAX,dword ptr [ESP] */
    {   /* 00501621 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = rd32(0xad51d4u);  /* 00501623 MOV EAX,dword ptr [0xad51d4] */
    c->r[2] = (c->r[2] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00501628 SETNE DL */
    wr8((c->r[0] + 0x5a9u), (uint8_t)((uint8_t)c->r[2]));  /* 0050162b MOV byte ptr [EAX + 0x5a9],DL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501631 MOV AL,0x1 */
    {   /* 00501633 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501634 RET */
}
__attribute__((noinline)) void fn_00501640(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501640 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501644 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00501648 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501649 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050164b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050164d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050164e CALL 0x4edd30 */
        c->r[4] -= 4; wr32(c->r[4], 0x501653u);
        recomp_call(c, 0x4edd30u);
    }
    c->eip = 0x50164eu; recomp_jump(c, 0x501653u); return;
}
__attribute__((noinline)) void fn_00501653(X86 *RECOMP_CTX c) {
    {   /* 00501653 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501656 RET */
}
__attribute__((noinline)) void fn_00501660(X86 *RECOMP_CTX c) {
    {   /* 00501660 SUB ESP,0x208 */
        uint32_t a_ = c->r[4], b_ = 0x208u;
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
    c->r[0] = rd32(0xad3404u);  /* 00501666 MOV EAX,dword ptr [0xad3404] */
    c->r[2] = rd32((c->r[4] + 0x220u));  /* 0050166b MOV EDX,dword ptr [ESP + 0x220] */
    wr32((c->r[4] + 0x204u), (uint32_t)(c->r[0]));  /* 00501672 MOV dword ptr [ESP + 0x204],EAX */
    c->r[0] = c->r[4];  /* 00501679 LEA EAX,dword ptr [ESP] */
    {   /* 0050167c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x220u));  /* 0050167d MOV EAX,dword ptr [ESP + 0x220] */
    c->r[1] = (c->r[4] + 0x8u);  /* 00501684 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 00501688 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x220u));  /* 00501689 MOV ECX,dword ptr [ESP + 0x220] */
    {   /* 00501690 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x220u));  /* 00501691 MOV EDX,dword ptr [ESP + 0x220] */
    {   /* 00501698 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x238u));  /* 00501699 MOV EAX,dword ptr [ESP + 0x238] */
    {   /* 005016a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x224u));  /* 005016a1 MOV ECX,dword ptr [ESP + 0x224] */
    {   /* 005016a8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x224u));  /* 005016a9 MOV EDX,dword ptr [ESP + 0x224] */
    {   /* 005016b0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005016b1 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005016b2 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 005016b3 MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 005016bb CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5016c0u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5016bbu; recomp_jump(c, 0x5016c0u); return;
}
__attribute__((noinline)) void fn_005016c0(X86 *RECOMP_CTX c) {
    {   /* 005016c0 ADD ESP,0x24 */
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
    {   /* 005016c3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5016c5u; recomp_jump(c, 0x5016dau); return; }  /* 005016c5 JNE 0x5016da */
    c->eip = 0x5016c5u; recomp_jump(c, 0x5016c7u); return;
}
__attribute__((noinline)) void fn_005016c7(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x204u));  /* 005016c7 MOV ECX,dword ptr [ESP + 0x204] */
    {   /* 005016ce CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x5016d3u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x5016ceu; recomp_jump(c, 0x5016d3u); return;
}
__attribute__((noinline)) void fn_005016d3(X86 *RECOMP_CTX c) {
    {   /* 005016d3 ADD ESP,0x208 */
        uint32_t a_ = c->r[4], b_ = 0x208u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005016d9 RET */
}
__attribute__((noinline)) void fn_005016da(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 005016da MOV EAX,dword ptr [0xad51a8] */
    {   /* 005016df PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[0] + 0x20u));  /* 005016e0 MOV ESI,dword ptr [EAX + 0x20] */
    {   /* 005016e3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5016e5u; recomp_jump(c, 0x5016f5u); return; }  /* 005016e5 JE 0x5016f5 */
    c->eip = 0x5016e5u; recomp_jump(c, 0x5016e7u); return;
}
__attribute__((noinline)) void fn_005016e7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005016e7 MOV ECX,ESI */
    {   /* 005016e9 CALL 0x6914d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5016eeu);
        recomp_call(c, 0x6914d0u);
    }
    c->eip = 0x5016e9u; recomp_jump(c, 0x5016eeu); return;
}
__attribute__((noinline)) void fn_005016ee(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005016ee MOV ECX,ESI */
    {   /* 005016f0 CALL 0x6906d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5016f5u);
        recomp_call(c, 0x6906d0u);
    }
    c->eip = 0x5016f0u; recomp_jump(c, 0x5016f5u); return;
}
__attribute__((noinline)) void fn_005016f5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 005016f5 MOV ECX,dword ptr [0xad51a8] */
    {   /* 005016fb PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = (c->r[3] & 0xffffff00u) | ((rd8(0xb4f19du)) & 0xffu);  /* 005016fc MOV BL,byte ptr [0xb4f19d] */
    wr8(0xb4f19du, (uint8_t)(0x0u));  /* 00501702 MOV byte ptr [0xb4f19d],0x0 */
    {   /* 00501709 CALL 0x408700 */
        c->r[4] -= 4; wr32(c->r[4], 0x50170eu);
        recomp_call(c, 0x408700u);
    }
    c->eip = 0x501709u; recomp_jump(c, 0x50170eu); return;
}
__attribute__((noinline)) void fn_0050170e(X86 *RECOMP_CTX c) {
    {   /* 0050170e PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501710 CALL 0x4324c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501715u);
        recomp_call(c, 0x4324c0u);
    }
    c->eip = 0x501710u; recomp_jump(c, 0x501715u); return;
}
__attribute__((noinline)) void fn_00501715(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00501715 MOV ECX,EAX */
    {   /* 00501717 CALL 0x42e610 */
        c->r[4] -= 4; wr32(c->r[4], 0x50171cu);
        recomp_call(c, 0x42e610u);
    }
    c->eip = 0x501717u; recomp_jump(c, 0x50171cu); return;
}
__attribute__((noinline)) void fn_0050171c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 0050171c MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 00501720 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501722 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501724 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00501726 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00501728 SETNE CL */
    {   /* 0050172b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050172d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x20u);  /* 0050172f LEA EDX,dword ptr [ESP + 0x20] */
    {   /* 00501733 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501734 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501735 CALL 0x410690 */
        c->r[4] -= 4; wr32(c->r[4], 0x50173au);
        recomp_call(c, 0x410690u);
    }
    c->eip = 0x501735u; recomp_jump(c, 0x50173au); return;
}
__attribute__((noinline)) void fn_0050173a(X86 *RECOMP_CTX c) {
    {   /* 0050173a ADD ESP,0x1c */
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
    {   /* 0050173d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050173f CALL 0x4324c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501744u);
        recomp_call(c, 0x4324c0u);
    }
    c->eip = 0x50173fu; recomp_jump(c, 0x501744u); return;
}
__attribute__((noinline)) void fn_00501744(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 00501744 MOV ECX,EAX */
    {   /* 00501746 CALL 0x42e610 */
        c->r[4] -= 4; wr32(c->r[4], 0x50174bu);
        recomp_call(c, 0x42e610u);
    }
    c->eip = 0x501746u; recomp_jump(c, 0x50174bu); return;
}
__attribute__((noinline)) void fn_0050174b(X86 *RECOMP_CTX c) {
    {   /* 0050174b TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8(0xb4f19du, (uint8_t)((uint8_t)c->r[3]));  /* 0050174d MOV byte ptr [0xb4f19d],BL */
    {   /* 00501753 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x501754u; recomp_jump(c, 0x501764u); return; }  /* 00501754 JE 0x501764 */
    c->eip = 0x501754u; recomp_jump(c, 0x501756u); return;
}
__attribute__((noinline)) void fn_00501756(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00501756 MOV ECX,ESI */
    {   /* 00501758 CALL 0x691590 */
        c->r[4] -= 4; wr32(c->r[4], 0x50175du);
        recomp_call(c, 0x691590u);
    }
    c->eip = 0x501758u; recomp_jump(c, 0x50175du); return;
}
__attribute__((noinline)) void fn_0050175d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0050175d MOV ECX,ESI */
    {   /* 0050175f CALL 0x690720 */
        c->r[4] -= 4; wr32(c->r[4], 0x501764u);
        recomp_call(c, 0x690720u);
    }
    c->eip = 0x50175fu; recomp_jump(c, 0x501764u); return;
}
__attribute__((noinline)) void fn_00501764(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x208u));  /* 00501764 MOV ECX,dword ptr [ESP + 0x208] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050176b MOV AL,0x1 */
    {   /* 0050176d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050176e CALL 0x960cdf */
        c->r[4] -= 4; wr32(c->r[4], 0x501773u);
        recomp_call(c, 0x960cdfu);
    }
    c->eip = 0x50176eu; recomp_jump(c, 0x501773u); return;
}
__attribute__((noinline)) void fn_00501773(X86 *RECOMP_CTX c) {
    {   /* 00501773 ADD ESP,0x208 */
        uint32_t a_ = c->r[4], b_ = 0x208u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501779 RET */
}
__attribute__((noinline)) void fn_00501780(X86 *RECOMP_CTX c) {
    {   /* 00501780 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00501781 MOV EDX,dword ptr [ESP + 0x1c] */
    fpush(c, rdf64(0x9fb158u));  /* 00501785 FLD double ptr [0x9fb158] */
    {   /* 0050178b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 0050178c MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 00501790 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501791 FSTP double ptr [ESI] */
        wrf64(c->r[6], ST(c, 0));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 00501793 MOV EDI,dword ptr [ESP + 0x18] */
    c->r[0] = (c->r[4] + 0x28u);  /* 00501797 LEA EAX,dword ptr [ESP + 0x28] */
    {   /* 0050179b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 0050179c MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[4] + 0xcu);  /* 005017a0 LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 005017a4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005017a5 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 005017a9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 005017aa MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 005017ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 005017af MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 005017b3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 005017b4 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 005017b8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005017b9 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005017ba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005017bb PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 005017bc MOV dword ptr [ESP + 0x2c],0x0 */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0x0u));  /* 005017c4 MOV dword ptr [ESP + 0x4c],0x0 */
    {   /* 005017cc CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5017d1u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5017ccu; recomp_jump(c, 0x5017d1u); return;
}
__attribute__((noinline)) void fn_005017d1(X86 *RECOMP_CTX c) {
    {   /* 005017d1 ADD ESP,0x24 */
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
    {   /* 005017d4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5017d6u; recomp_jump(c, 0x5017dcu); return; }  /* 005017d6 JNE 0x5017dc */
    c->eip = 0x5017d6u; recomp_jump(c, 0x5017d8u); return;
}
__attribute__((noinline)) void fn_005017d8(X86 *RECOMP_CTX c) {
    {   /* 005017d8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005017d9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005017da POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005017db RET */
}
__attribute__((noinline)) void fn_005017dc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x28u));  /* 005017dc MOV EAX,dword ptr [ESP + 0x28] */
    {   /* 005017e0 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5017e2u; recomp_jump(c, 0x5017f6u); return; }  /* 005017e2 JNE 0x5017f6 */
    c->eip = 0x5017e2u; recomp_jump(c, 0x5017e4u); return;
}
__attribute__((noinline)) void fn_005017e4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 005017e4 MOV ECX,dword ptr [0xad51d4] */
    c->r[2] = rd32(c->r[1]);  /* 005017ea MOV EDX,dword ptr [ECX] */
    {   /* 005017ec CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x5017f2u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5017ecu; recomp_jump(c, 0x5017f2u); return;
}
__attribute__((noinline)) void fn_005017f2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[0]));  /* 005017f2 MOV dword ptr [ESP + 0x28],EAX */
    c->eip = 0x5017f2u; recomp_jump(c, 0x5017f6u); return;
}
__attribute__((noinline)) void fn_005017f6(X86 *RECOMP_CTX c) {
    {   /* 005017f6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005017f7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 005017f8 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 005017fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005017fd PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005017fe CALL 0x4eeca0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501803u);
        recomp_call(c, 0x4eeca0u);
    }
    c->eip = 0x5017feu; recomp_jump(c, 0x501803u); return;
}
__attribute__((noinline)) void fn_00501803(X86 *RECOMP_CTX c) {
    {   /* 00501803 ADD ESP,0x10 */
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
    {   /* 00501806 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501807 MOV AL,0x1 */
    {   /* 00501809 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050180a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050180b RET */
}
__attribute__((noinline)) void fn_00501810(X86 *RECOMP_CTX c) {
    {   /* 00501810 SUB ESP,0x8 */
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
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00501813 MOV EDX,dword ptr [ESP + 0x20] */
    c->r[0] = c->r[4];  /* 00501817 LEA EAX,dword ptr [ESP] */
    {   /* 0050181a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 0050181b MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = (c->r[4] + 0x8u);  /* 0050181f LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 00501823 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00501824 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00501828 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00501829 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 0050182d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 0050182e MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 00501832 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00501833 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 00501837 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 00501838 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 0050183c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050183d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050183e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0050183f MOV dword ptr [ESP + 0x24],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 00501847 MOV dword ptr [ESP + 0x28],0x0 */
    {   /* 0050184f CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501854u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x50184fu; recomp_jump(c, 0x501854u); return;
}
__attribute__((noinline)) void fn_00501854(X86 *RECOMP_CTX c) {
    {   /* 00501854 ADD ESP,0x24 */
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
    {   /* 00501857 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501859u; recomp_jump(c, 0x50185fu); return; }  /* 00501859 JNE 0x50185f */
    c->eip = 0x501859u; recomp_jump(c, 0x50185bu); return;
}
__attribute__((noinline)) void fn_0050185b(X86 *RECOMP_CTX c) {
    {   /* 0050185b ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050185e RET */
}
__attribute__((noinline)) void fn_0050185f(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[4]);  /* 0050185f MOV EAX,dword ptr [ESP] */
    {   /* 00501862 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501864u; recomp_jump(c, 0x501877u); return; }  /* 00501864 JNE 0x501877 */
    c->eip = 0x501864u; recomp_jump(c, 0x501866u); return;
}
__attribute__((noinline)) void fn_00501866(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 00501866 MOV ECX,dword ptr [0xad51d4] */
    c->r[0] = rd32(c->r[1]);  /* 0050186c MOV EAX,dword ptr [ECX] */
    {   /* 0050186e CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x501874u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50186eu; recomp_jump(c, 0x501874u); return;
}
__attribute__((noinline)) void fn_00501874(X86 *RECOMP_CTX c) {
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 00501874 MOV dword ptr [ESP],EAX */
    c->eip = 0x501874u; recomp_jump(c, 0x501877u); return;
}
__attribute__((noinline)) void fn_00501877(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00501877 MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 0050187b TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50187du; recomp_jump(c, 0x501885u); return; }  /* 0050187d JE 0x501885 */
    c->eip = 0x50187du; recomp_jump(c, 0x50187fu); return;
}
__attribute__((noinline)) void fn_0050187f(X86 *RECOMP_CTX c) {
    {   /* 0050187f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501880 CALL 0x4c0c70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501885u);
        recomp_call(c, 0x4c0c70u);
    }
    c->eip = 0x501880u; recomp_jump(c, 0x501885u); return;
}
__attribute__((noinline)) void fn_00501885(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501885 MOV AL,0x1 */
    {   /* 00501887 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050188a RET */
}
__attribute__((noinline)) void fn_00501890(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501890 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501894 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00501898 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501899 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050189b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050189d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050189e CALL 0x4eed40 */
        c->r[4] -= 4; wr32(c->r[4], 0x5018a3u);
        recomp_call(c, 0x4eed40u);
    }
    c->eip = 0x50189eu; recomp_jump(c, 0x5018a3u); return;
}
__attribute__((noinline)) void fn_005018a3(X86 *RECOMP_CTX c) {
    {   /* 005018a3 ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005018a6 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005018a8 RET */
}
__attribute__((noinline)) void fn_005018b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005018b0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005018b4 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005018b8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005018b9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005018bb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005018bd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005018be CALL 0x4ee0a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5018c3u);
        recomp_call(c, 0x4ee0a0u);
    }
    c->eip = 0x5018beu; recomp_jump(c, 0x5018c3u); return;
}
__attribute__((noinline)) void fn_005018c3(X86 *RECOMP_CTX c) {
    {   /* 005018c3 ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005018c6 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005018c8 RET */
}
__attribute__((noinline)) void fn_005018d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005018d0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005018d4 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005018d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005018d9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005018db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005018dd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005018de CALL 0x4eee20 */
        c->r[4] -= 4; wr32(c->r[4], 0x5018e3u);
        recomp_call(c, 0x4eee20u);
    }
    c->eip = 0x5018deu; recomp_jump(c, 0x5018e3u); return;
}
__attribute__((noinline)) void fn_005018e3(X86 *RECOMP_CTX c) {
    {   /* 005018e3 ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005018e6 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005018e8 RET */
}
__attribute__((noinline)) void fn_005018f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005018f0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 005018f4 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 005018f8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005018f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005018fb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005018fd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005018fe CALL 0x4eeee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501903u);
        recomp_call(c, 0x4eeee0u);
    }
    c->eip = 0x5018feu; recomp_jump(c, 0x501903u); return;
}
__attribute__((noinline)) void fn_00501903(X86 *RECOMP_CTX c) {
    {   /* 00501903 ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501906 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501908 RET */
}
__attribute__((noinline)) void fn_00501910(X86 *RECOMP_CTX c) {
    {   /* 00501910 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00501911 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00501915 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00501919 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0050191a MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 0050191e LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00501922 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501923 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00501927 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00501928 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 0050192c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 0050192d MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00501931 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501932 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00501936 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501937 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501938 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501939 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 0050193a MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00501942 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501947u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x501942u; recomp_jump(c, 0x501947u); return;
}
__attribute__((noinline)) void fn_00501947(X86 *RECOMP_CTX c) {
    {   /* 00501947 ADD ESP,0x20 */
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
    {   /* 0050194a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50194cu; recomp_jump(c, 0x501951u); return; }  /* 0050194c JNE 0x501951 */
    c->eip = 0x50194cu; recomp_jump(c, 0x50194eu); return;
}
__attribute__((noinline)) void fn_0050194e(X86 *RECOMP_CTX c) {
    {   /* 0050194e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050194f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501950 RET */
}
__attribute__((noinline)) void fn_00501951(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00501951 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00501955 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 00501959 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050195a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050195c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050195d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050195e CALL 0x4eefb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501963u);
        recomp_call(c, 0x4eefb0u);
    }
    c->eip = 0x50195eu; recomp_jump(c, 0x501963u); return;
}
__attribute__((noinline)) void fn_00501963(X86 *RECOMP_CTX c) {
    {   /* 00501963 ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501966 MOV AL,0x1 */
    {   /* 00501968 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00501969 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050196a RET */
}
__attribute__((noinline)) void fn_00501970(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501970 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501974 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00501978 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501979 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050197b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050197d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050197e CALL 0x4ef070 */
        c->r[4] -= 4; wr32(c->r[4], 0x501983u);
        recomp_call(c, 0x4ef070u);
    }
    c->eip = 0x50197eu; recomp_jump(c, 0x501983u); return;
}
__attribute__((noinline)) void fn_00501983(X86 *RECOMP_CTX c) {
    {   /* 00501983 ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501986 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501988 RET */
}
__attribute__((noinline)) void fn_00501990(X86 *RECOMP_CTX c) {
    {   /* 00501990 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501991 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501992 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x18u));  /* 00501993 MOV EDI,dword ptr [ESP + 0x18] */
    {   /* 00501997 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501999 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050199e PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005019a3 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005019a5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 005019a6 MOV dword ptr [ESP + 0x1c],0x0 */
    {   /* 005019ae CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x5019b3u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x5019aeu; recomp_jump(c, 0x5019b3u); return;
}
__attribute__((noinline)) void fn_005019b3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 005019b3 MOV ECX,dword ptr [ESP + 0x38] */
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 005019b7 MOV EDX,dword ptr [ESP + 0x34] */
    c->r[6] = c->r[0];  /* 005019bb MOV ESI,EAX */
    c->r[0] = (c->r[4] + 0x1cu);  /* 005019bd LEA EAX,dword ptr [ESP + 0x1c] */
    {   /* 005019c1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 005019c2 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 005019c6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x48u));  /* 005019c7 MOV ECX,dword ptr [ESP + 0x48] */
    {   /* 005019cb PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x34u));  /* 005019cc MOV EDX,dword ptr [ESP + 0x34] */
    {   /* 005019d0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 005019d1 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 005019d5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005019d6 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005019d7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005019d8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005019d9 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5019deu);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5019d9u; recomp_jump(c, 0x5019deu); return;
}
__attribute__((noinline)) void fn_005019de(X86 *RECOMP_CTX c) {
    {   /* 005019de ADD ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005019e1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5019e3u; recomp_jump(c, 0x5019e9u); return; }  /* 005019e3 JNE 0x5019e9 */
    c->eip = 0x5019e3u; recomp_jump(c, 0x5019e5u); return;
}
__attribute__((noinline)) void fn_005019e5(X86 *RECOMP_CTX c) {
    {   /* 005019e5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 005019e6 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005019e7 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005019e8 RET */
}
__attribute__((noinline)) void fn_005019e9(X86 *RECOMP_CTX c) {
    {   /* 005019e9 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5019ebu; recomp_jump(c, 0x501a21u); return; }  /* 005019eb JE 0x501a21 */
    c->eip = 0x5019ebu; recomp_jump(c, 0x5019edu); return;
}
__attribute__((noinline)) void fn_005019ed(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 005019ed MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 005019f0 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5019f2u; recomp_jump(c, 0x501a01u); return; }  /* 005019f2 JE 0x501a01 */
    c->eip = 0x5019f2u; recomp_jump(c, 0x5019f4u); return;
}
__attribute__((noinline)) void fn_005019f4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005019f4 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 005019f8 MOV EDX,dword ptr [ECX] */
    {   /* 005019fa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005019fb CALL dword ptr [EDX + 0x3dc] */
        uint32_t t_ = rd32((c->r[2] + 0x3dcu));
        c->r[4] -= 4; wr32(c->r[4], 0x501a01u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5019fbu; recomp_jump(c, 0x501a01u); return;
}
__attribute__((noinline)) void fn_00501a01(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00501a01 MOV AL,byte ptr [0xadb894] */
    {   /* 00501a06 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501a08u; recomp_jump(c, 0x501a21u); return; }  /* 00501a08 JE 0x501a21 */
    c->eip = 0x501a08u; recomp_jump(c, 0x501a0au); return;
}
__attribute__((noinline)) void fn_00501a0a(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 00501a0a FLD float ptr [ESP + 0x8] */
    {   /* 00501a0e SUB ESP,0x8 */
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
    {   /* 00501a11 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 00501a14 PUSH 0xa08740 */
        uint32_t v_ = 0xa08740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501a19 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501a1eu);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x501a19u; recomp_jump(c, 0x501a1eu); return;
}
__attribute__((noinline)) void fn_00501a1e(X86 *RECOMP_CTX c) {
    {   /* 00501a1e ADD ESP,0xc */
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
    c->eip = 0x501a1eu; recomp_jump(c, 0x501a21u); return;
}
__attribute__((noinline)) void fn_00501a21(X86 *RECOMP_CTX c) {
    {   /* 00501a21 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501a22 MOV AL,0x1 */
    {   /* 00501a24 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00501a25 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501a26 RET */
}
__attribute__((noinline)) void fn_00501a30(X86 *RECOMP_CTX c) {
    {   /* 00501a30 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501a32 PUSH 0x97c07b */
        uint32_t v_ = 0x97c07bu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 00501a37 MOV EAX,dword ptr FS:[0x0] */
    {   /* 00501a3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 00501a3e MOV dword ptr FS:[0x0],ESP */
    {   /* 00501a45 SUB ESP,0xc */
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
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 00501a48 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 00501a4c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x28u));  /* 00501a4d MOV EDI,dword ptr [ESP + 0x28] */
    c->r[0] = (c->r[4] + 0x4u);  /* 00501a51 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00501a55 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 00501a56 MOV EAX,dword ptr [ESP + 0x34] */
    c->r[1] = (c->r[4] + 0xcu);  /* 00501a5a LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 00501a5e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00501a5f MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 00501a63 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x48u));  /* 00501a64 MOV EDX,dword ptr [ESP + 0x48] */
    {   /* 00501a68 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x34u));  /* 00501a69 MOV EAX,dword ptr [ESP + 0x34] */
    {   /* 00501a6d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00501a6e MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 00501a72 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501a73 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501a74 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501a75 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 00501a76 MOV dword ptr [ESP + 0x2c],0x0 */
    wr32((c->r[4] + 0x28u), (uint32_t)(0xbf800000u));  /* 00501a7e MOV dword ptr [ESP + 0x28],0xbf800000 */
    {   /* 00501a86 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501a8bu);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x501a86u; recomp_jump(c, 0x501a8bu); return;
}
__attribute__((noinline)) void fn_00501a8b(X86 *RECOMP_CTX c) {
    {   /* 00501a8b ADD ESP,0x24 */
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
    {   /* 00501a8e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501a90u; recomp_jump(c, 0x501aa2u); return; }  /* 00501a90 JNE 0x501aa2 */
    c->eip = 0x501a90u; recomp_jump(c, 0x501a92u); return;
}
__attribute__((noinline)) void fn_00501a92(X86 *RECOMP_CTX c) {
    {   /* 00501a92 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501a93 MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00501a97 MOV dword ptr FS:[0x0],ECX */
    {   /* 00501a9e ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501aa1 RET */
}
__attribute__((noinline)) void fn_00501aa2(X86 *RECOMP_CTX c) {
    {   /* 00501aa2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501aa4u; recomp_jump(c, 0x501aacu); return; }  /* 00501aa4 JNE 0x501aac */
    c->eip = 0x501aa4u; recomp_jump(c, 0x501aa6u); return;
}
__attribute__((noinline)) void fn_00501aa6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xad51d4u);  /* 00501aa6 MOV EDI,dword ptr [0xad51d4] */
    c->eip = 0x501aa6u; recomp_jump(c, 0x501aacu); return;
}
__attribute__((noinline)) void fn_00501aac(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00501aac MOV ECX,EDI */
    {   /* 00501aae CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501ab3u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x501aaeu; recomp_jump(c, 0x501ab3u); return;
}
__attribute__((noinline)) void fn_00501ab3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51b0u);  /* 00501ab3 MOV ECX,dword ptr [0xad51b0] */
    {   /* 00501ab9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501abb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501abc CALL 0x43a7e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501ac1u);
        recomp_call(c, 0x43a7e0u);
    }
    c->eip = 0x501abcu; recomp_jump(c, 0x501ac1u); return;
}
__attribute__((noinline)) void fn_00501ac1(X86 *RECOMP_CTX c) {
    {   /* 00501ac1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501ac3u; recomp_jump(c, 0x501bc5u); return; }  /* 00501ac3 JE 0x501bc5 */
    c->eip = 0x501ac3u; recomp_jump(c, 0x501ac9u); return;
}
__attribute__((noinline)) void fn_00501ac9(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 00501ac9 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 00501acb MOV ECX,EDI */
    {   /* 00501acd CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x501ad3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x501acdu; recomp_jump(c, 0x501ad3u); return;
}
__attribute__((noinline)) void fn_00501ad3(X86 *RECOMP_CTX c) {
    {   /* 00501ad3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501ad5u; recomp_jump(c, 0x501bc5u); return; }  /* 00501ad5 JE 0x501bc5 */
    c->eip = 0x501ad5u; recomp_jump(c, 0x501adbu); return;
}
__attribute__((noinline)) void fn_00501adb(X86 *RECOMP_CTX c) {
    {   /* 00501adb PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501adc PUSH 0x4c */
        uint32_t v_ = 0x4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501ade CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501ae3u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x501adeu; recomp_jump(c, 0x501ae3u); return;
}
__attribute__((noinline)) void fn_00501ae3(X86 *RECOMP_CTX c) {
    {   /* 00501ae3 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 00501ae6 MOV dword ptr [ESP + 0x10],EAX */
    {   /* 00501aea TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x0u));  /* 00501aec MOV dword ptr [ESP + 0x1c],0x0 */
    if (c->eflags_zf) { c->eip = 0x501af4u; recomp_jump(c, 0x501b0cu); return; }  /* 00501af4 JE 0x501b0c */
    c->eip = 0x501af4u; recomp_jump(c, 0x501af6u); return;
}
__attribute__((noinline)) void fn_00501af6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x8u));  /* 00501af6 MOV ECX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32((c->r[4] + 0xcu));  /* 00501afa MOV EDX,dword ptr [ESP + 0xc] */
    {   /* 00501afe PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501aff PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501b00 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00501b01 MOV ECX,EAX */
    {   /* 00501b03 CALL 0x6890b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501b08u);
        recomp_call(c, 0x6890b0u);
    }
    c->eip = 0x501b03u; recomp_jump(c, 0x501b08u); return;
}
__attribute__((noinline)) void fn_00501b08(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00501b08 MOV ESI,EAX */
    c->eip = 0x501b0au; recomp_jump(c, 0x501b0eu); return;  /* 00501b0a JMP 0x501b0e */
}
__attribute__((noinline)) void fn_00501b0c(X86 *RECOMP_CTX c) {
    {   /* 00501b0c XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x501b0cu; recomp_jump(c, 0x501b0eu); return;
}
__attribute__((noinline)) void fn_00501b0e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 00501b0e MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00501b10 MOV ECX,ESI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 00501b12 MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 00501b1a CALL dword ptr [EAX + 0x68] */
        uint32_t t_ = rd32((c->r[0] + 0x68u));
        c->r[4] -= 4; wr32(c->r[4], 0x501b1du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x501b1au; recomp_jump(c, 0x501b1du); return;
}
__attribute__((noinline)) void fn_00501b1d(X86 *RECOMP_CTX c) {
    {   /* 00501b1d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501b1fu; recomp_jump(c, 0x501b73u); return; }  /* 00501b1f JE 0x501b73 */
    c->eip = 0x501b1fu; recomp_jump(c, 0x501b21u); return;
}
__attribute__((noinline)) void fn_00501b21(X86 *RECOMP_CTX c) {
    {   /* 00501b21 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 00501b22 MOV ECX,0xae4c60 */
    {   /* 00501b27 CALL 0x6637a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501b2cu);
        recomp_call(c, 0x6637a0u);
    }
    c->eip = 0x501b27u; recomp_jump(c, 0x501b2cu); return;
}
__attribute__((noinline)) void fn_00501b2c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00501b2c MOV AL,byte ptr [0xadb894] */
    {   /* 00501b31 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501b33u; recomp_jump(c, 0x501bc4u); return; }  /* 00501b33 JE 0x501bc4 */
    c->eip = 0x501b33u; recomp_jump(c, 0x501b39u); return;
}
__attribute__((noinline)) void fn_00501b39(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00501b39 MOV ECX,EDI */
    {   /* 00501b3b CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501b40u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x501b3bu; recomp_jump(c, 0x501b40u); return;
}
__attribute__((noinline)) void fn_00501b40(X86 *RECOMP_CTX c) {
    {   /* 00501b40 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501b42u; recomp_jump(c, 0x501b6cu); return; }  /* 00501b42 JE 0x501b6c */
    c->eip = 0x501b42u; recomp_jump(c, 0x501b44u); return;
}
__attribute__((noinline)) void fn_00501b44(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00501b44 MOV ECX,EDI */
    {   /* 00501b46 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501b4bu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x501b46u; recomp_jump(c, 0x501b4bu); return;
}
__attribute__((noinline)) void fn_00501b4b(X86 *RECOMP_CTX c) {
    {   /* 00501b4b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501b4c PUSH 0xa087f0 */
        uint32_t v_ = 0xa087f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501b51 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501b56u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x501b51u; recomp_jump(c, 0x501b56u); return;
}
__attribute__((noinline)) void fn_00501b56(X86 *RECOMP_CTX c) {
    {   /* 00501b56 ADD ESP,0x8 */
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
    {   /* 00501b59 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501b5a MOV AL,0x1 */
    {   /* 00501b5c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501b5d MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00501b61 MOV dword ptr FS:[0x0],ECX */
    {   /* 00501b68 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501b6b RET */
}
__attribute__((noinline)) void fn_00501b6c(X86 *RECOMP_CTX c) {
    {   /* 00501b6c PUSH 0xa087c4 */
        uint32_t v_ = 0xa087c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x501b71u; recomp_jump(c, 0x501bbcu); return;  /* 00501b71 JMP 0x501bbc */
}
__attribute__((noinline)) void fn_00501b73(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00501b73 MOV EDX,dword ptr [ESI] */
    {   /* 00501b75 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00501b77 MOV ECX,ESI */
    {   /* 00501b79 CALL dword ptr [EDX] */
        uint32_t t_ = rd32(c->r[2]);
        c->r[4] -= 4; wr32(c->r[4], 0x501b7bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x501b79u; recomp_jump(c, 0x501b7bu); return;
}
__attribute__((noinline)) void fn_00501b7b(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00501b7b MOV AL,byte ptr [0xadb894] */
    {   /* 00501b80 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501b82u; recomp_jump(c, 0x501bc4u); return; }  /* 00501b82 JE 0x501bc4 */
    c->eip = 0x501b82u; recomp_jump(c, 0x501b84u); return;
}
__attribute__((noinline)) void fn_00501b84(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00501b84 MOV ECX,EDI */
    {   /* 00501b86 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501b8bu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x501b86u; recomp_jump(c, 0x501b8bu); return;
}
__attribute__((noinline)) void fn_00501b8b(X86 *RECOMP_CTX c) {
    {   /* 00501b8b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501b8du; recomp_jump(c, 0x501bb7u); return; }  /* 00501b8d JE 0x501bb7 */
    c->eip = 0x501b8du; recomp_jump(c, 0x501b8fu); return;
}
__attribute__((noinline)) void fn_00501b8f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 00501b8f MOV ECX,EDI */
    {   /* 00501b91 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501b96u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x501b91u; recomp_jump(c, 0x501b96u); return;
}
__attribute__((noinline)) void fn_00501b96(X86 *RECOMP_CTX c) {
    {   /* 00501b96 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501b97 PUSH 0xa08798 */
        uint32_t v_ = 0xa08798u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501b9c CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501ba1u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x501b9cu; recomp_jump(c, 0x501ba1u); return;
}
__attribute__((noinline)) void fn_00501ba1(X86 *RECOMP_CTX c) {
    {   /* 00501ba1 ADD ESP,0x8 */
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
    {   /* 00501ba4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501ba5 MOV AL,0x1 */
    {   /* 00501ba7 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501ba8 MOV ECX,dword ptr [ESP + 0xc] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00501bac MOV dword ptr FS:[0x0],ECX */
    {   /* 00501bb3 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501bb6 RET */
}
__attribute__((noinline)) void fn_00501bb7(X86 *RECOMP_CTX c) {
    {   /* 00501bb7 PUSH 0xa08764 */
        uint32_t v_ = 0xa08764u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x501bb7u; recomp_jump(c, 0x501bbcu); return;
}
__attribute__((noinline)) void fn_00501bbc(X86 *RECOMP_CTX c) {
    {   /* 00501bbc CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501bc1u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x501bbcu; recomp_jump(c, 0x501bc1u); return;
}
__attribute__((noinline)) void fn_00501bc1(X86 *RECOMP_CTX c) {
    {   /* 00501bc1 ADD ESP,0x4 */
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
    c->eip = 0x501bc1u; recomp_jump(c, 0x501bc4u); return;
}
__attribute__((noinline)) void fn_00501bc4(X86 *RECOMP_CTX c) {
    {   /* 00501bc4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x501bc4u; recomp_jump(c, 0x501bc5u); return;
}
__attribute__((noinline)) void fn_00501bc5(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 00501bc5 MOV ECX,dword ptr [ESP + 0x10] */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501bc9 MOV AL,0x1 */
    {   /* 00501bcb POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 00501bcc MOV dword ptr FS:[0x0],ECX */
    {   /* 00501bd3 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501bd6 RET */
}
__attribute__((noinline)) void fn_00501be0(X86 *RECOMP_CTX c) {
    {   /* 00501be0 SUB ESP,0x8 */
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
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00501be3 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00501be7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 00501be8 MOV ESI,dword ptr [ESP + 0x18] */
    c->r[0] = (c->r[4] + 0x8u);  /* 00501bec LEA EAX,dword ptr [ESP + 0x8] */
    {   /* 00501bf0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00501bf1 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[1] = (c->r[4] + 0x8u);  /* 00501bf5 LEA ECX,dword ptr [ESP + 0x8] */
    {   /* 00501bf9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00501bfa MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 00501bfe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x38u));  /* 00501bff MOV EDX,dword ptr [ESP + 0x38] */
    {   /* 00501c03 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00501c04 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 00501c08 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00501c09 MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 00501c0d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501c0e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501c0f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501c10 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x28u), (uint32_t)(0x0u));  /* 00501c11 MOV dword ptr [ESP + 0x28],0x0 */
    wr32((c->r[4] + 0x2cu), (uint32_t)(0xbf800000u));  /* 00501c19 MOV dword ptr [ESP + 0x2c],0xbf800000 */
    {   /* 00501c21 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501c26u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x501c21u; recomp_jump(c, 0x501c26u); return;
}
__attribute__((noinline)) void fn_00501c26(X86 *RECOMP_CTX c) {
    {   /* 00501c26 ADD ESP,0x24 */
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
    {   /* 00501c29 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501c2bu; recomp_jump(c, 0x501c32u); return; }  /* 00501c2b JNE 0x501c32 */
    c->eip = 0x501c2bu; recomp_jump(c, 0x501c2du); return;
}
__attribute__((noinline)) void fn_00501c2d(X86 *RECOMP_CTX c) {
    {   /* 00501c2d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00501c2e ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501c31 RET */
}
__attribute__((noinline)) void fn_00501c32(X86 *RECOMP_CTX c) {
    {   /* 00501c32 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501c34u; recomp_jump(c, 0x501c3cu); return; }  /* 00501c34 JNE 0x501c3c */
    c->eip = 0x501c34u; recomp_jump(c, 0x501c36u); return;
}
__attribute__((noinline)) void fn_00501c36(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xad51d4u);  /* 00501c36 MOV ESI,dword ptr [0xad51d4] */
    c->eip = 0x501c36u; recomp_jump(c, 0x501c3cu); return;
}
__attribute__((noinline)) void fn_00501c3c(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00501c3c MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 00501c40 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501c41 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = 0xae4c60u;  /* 00501c42 MOV ECX,0xae4c60 */
    {   /* 00501c47 CALL 0x6638d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501c4cu);
        recomp_call(c, 0x6638d0u);
    }
    c->eip = 0x501c47u; recomp_jump(c, 0x501c4cu); return;
}
__attribute__((noinline)) void fn_00501c4c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00501c4c MOV ECX,ESI */
    {   /* 00501c4e CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501c53u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x501c4eu; recomp_jump(c, 0x501c53u); return;
}
__attribute__((noinline)) void fn_00501c53(X86 *RECOMP_CTX c) {
    {   /* 00501c53 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501c55u; recomp_jump(c, 0x501c73u); return; }  /* 00501c55 JE 0x501c73 */
    c->eip = 0x501c55u; recomp_jump(c, 0x501c57u); return;
}
__attribute__((noinline)) void fn_00501c57(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00501c57 MOV ECX,ESI */
    {   /* 00501c59 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501c5eu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x501c59u; recomp_jump(c, 0x501c5eu); return;
}
__attribute__((noinline)) void fn_00501c5e(X86 *RECOMP_CTX c) {
    {   /* 00501c5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501c5f PUSH 0xa08848 */
        uint32_t v_ = 0xa08848u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501c64 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501c69u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x501c64u; recomp_jump(c, 0x501c69u); return;
}
__attribute__((noinline)) void fn_00501c69(X86 *RECOMP_CTX c) {
    {   /* 00501c69 ADD ESP,0x8 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501c6c MOV AL,0x1 */
    {   /* 00501c6e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00501c6f ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501c72 RET */
}
__attribute__((noinline)) void fn_00501c73(X86 *RECOMP_CTX c) {
    {   /* 00501c73 PUSH 0xa08818 */
        uint32_t v_ = 0xa08818u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501c78 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501c7du);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x501c78u; recomp_jump(c, 0x501c7du); return;
}
__attribute__((noinline)) void fn_00501c7d(X86 *RECOMP_CTX c) {
    {   /* 00501c7d ADD ESP,0x4 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501c80 MOV AL,0x1 */
    {   /* 00501c82 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00501c83 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501c86 RET */
}
__attribute__((noinline)) void fn_00501c90(X86 *RECOMP_CTX c) {
    {   /* 00501c90 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00501c91 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00501c95 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00501c99 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 00501c9a MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 00501c9e LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00501ca2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501ca3 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00501ca7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00501ca8 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00501cac PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00501cad MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00501cb1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501cb2 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00501cb6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501cb7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501cb8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501cb9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 00501cba MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00501cc2 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501cc7u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x501cc2u; recomp_jump(c, 0x501cc7u); return;
}
__attribute__((noinline)) void fn_00501cc7(X86 *RECOMP_CTX c) {
    {   /* 00501cc7 ADD ESP,0x20 */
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
    {   /* 00501cca TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501cccu; recomp_jump(c, 0x501cd1u); return; }  /* 00501ccc JNE 0x501cd1 */
    c->eip = 0x501cccu; recomp_jump(c, 0x501cceu); return;
}
__attribute__((noinline)) void fn_00501cce(X86 *RECOMP_CTX c) {
    {   /* 00501cce POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00501ccf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501cd0 RET */
}
__attribute__((noinline)) void fn_00501cd1(X86 *RECOMP_CTX c) {
    {   /* 00501cd1 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501cd3u; recomp_jump(c, 0x501cdbu); return; }  /* 00501cd3 JNE 0x501cdb */
    c->eip = 0x501cd3u; recomp_jump(c, 0x501cd5u); return;
}
__attribute__((noinline)) void fn_00501cd5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(0xad51d4u);  /* 00501cd5 MOV ESI,dword ptr [0xad51d4] */
    c->eip = 0x501cd5u; recomp_jump(c, 0x501cdbu); return;
}
__attribute__((noinline)) void fn_00501cdb(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00501cdb MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00501cdd MOV ECX,ESI */
    {   /* 00501cdf CALL dword ptr [EDX + 0x190] */
        uint32_t t_ = rd32((c->r[2] + 0x190u));
        c->r[4] -= 4; wr32(c->r[4], 0x501ce5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x501cdfu; recomp_jump(c, 0x501ce5u); return;
}
__attribute__((noinline)) void fn_00501ce5(X86 *RECOMP_CTX c) {
    {   /* 00501ce5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501ce7u; recomp_jump(c, 0x501d22u); return; }  /* 00501ce7 JE 0x501d22 */
    c->eip = 0x501ce7u; recomp_jump(c, 0x501ce9u); return;
}
__attribute__((noinline)) void fn_00501ce9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x58u));  /* 00501ce9 MOV EAX,dword ptr [ESI + 0x58] */
    {   /* 00501cec TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501ceeu; recomp_jump(c, 0x501d22u); return; }  /* 00501cee JE 0x501d22 */
    c->eip = 0x501ceeu; recomp_jump(c, 0x501cf0u); return;
}
__attribute__((noinline)) void fn_00501cf0(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 00501cf0 FLD float ptr [0xa60f94] */
    {   /* 00501cf6 FCOMP float ptr [ESP + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00501cfa FNSTSW AX */
    {   /* 00501cfc TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501cffu; recomp_jump(c, 0x501d27u); return; }  /* 00501cff JNE 0x501d27 */
    c->eip = 0x501cffu; recomp_jump(c, 0x501d01u); return;
}
__attribute__((noinline)) void fn_00501d01(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 00501d01 FLD float ptr [0xa60f94] */
    c->eip = 0x501d01u; recomp_jump(c, 0x501d07u); return;
}
__attribute__((noinline)) void fn_00501d07(X86 *RECOMP_CTX c) {
    {   /* 00501d07 FSTP float ptr [ESP + 0x4] */
        wrf32((c->r[4] + 0x4u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x501d07u; recomp_jump(c, 0x501d0bu); return;
}
__attribute__((noinline)) void fn_00501d0b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00501d0b MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00501d0e MOV EDX,dword ptr [ESP + 0x4] */
    c->r[0] = rd32(c->r[1]);  /* 00501d12 MOV EAX,dword ptr [ECX] */
    {   /* 00501d14 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501d15 CALL dword ptr [EAX + 0x430] */
        uint32_t t_ = rd32((c->r[0] + 0x430u));
        c->r[4] -= 4; wr32(c->r[4], 0x501d1bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x501d15u; recomp_jump(c, 0x501d1bu); return;
}
__attribute__((noinline)) void fn_00501d1b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00501d1b MOV ECX,ESI */
    {   /* 00501d1d CALL 0x5da2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501d22u);
        recomp_call(c, 0x5da2e0u);
    }
    c->eip = 0x501d1du; recomp_jump(c, 0x501d22u); return;
}
__attribute__((noinline)) void fn_00501d22(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501d22 MOV AL,0x1 */
    {   /* 00501d24 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00501d25 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501d26 RET */
}
__attribute__((noinline)) void fn_00501d27(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 00501d27 FLD float ptr [ESP + 0x4] */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00501d2b FLD float ptr [0x9eb4e0] */
    {   /* 00501d31 FCOMP float ptr [ESP + 0x4] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0x4u)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00501d35 FNSTSW AX */
    {   /* 00501d37 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x501d3au; recomp_jump(c, 0x501d07u); return; }  /* 00501d3a JP 0x501d07 */
    c->eip = 0x501d3au; recomp_jump(c, 0x501d3cu); return;
}
__attribute__((noinline)) void fn_00501d3c(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00501d3c FSTP ST0 */
    wr32((c->r[4] + 0x4u), (uint32_t)(0x3f800000u));  /* 00501d3e MOV dword ptr [ESP + 0x4],0x3f800000 */
    c->eip = 0x501d46u; recomp_jump(c, 0x501d0bu); return;  /* 00501d46 JMP 0x501d0b */
}
__attribute__((noinline)) void fn_00501d50(X86 *RECOMP_CTX c) {
    {   /* 00501d50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00501d51 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00501d55 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = c->r[4];  /* 00501d59 LEA EAX,dword ptr [ESP] */
    {   /* 00501d5c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00501d5d MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00501d61 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00501d62 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00501d66 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 00501d67 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 00501d6b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501d6c MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00501d70 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00501d71 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00501d75 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501d76 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501d77 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x0u));  /* 00501d78 MOV dword ptr [ESP + 0x20],0x0 */
    {   /* 00501d80 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501d85u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x501d80u; recomp_jump(c, 0x501d85u); return;
}
__attribute__((noinline)) void fn_00501d85(X86 *RECOMP_CTX c) {
    {   /* 00501d85 ADD ESP,0x20 */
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
    {   /* 00501d88 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501d8au; recomp_jump(c, 0x501d8eu); return; }  /* 00501d8a JNE 0x501d8e */
    c->eip = 0x501d8au; recomp_jump(c, 0x501d8cu); return;
}
__attribute__((noinline)) void fn_00501d8c(X86 *RECOMP_CTX c) {
    {   /* 00501d8c POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501d8d RET */
}
__attribute__((noinline)) void fn_00501d8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[4]);  /* 00501d8e MOV ECX,dword ptr [ESP] */
    {   /* 00501d91 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501d93u; recomp_jump(c, 0x501d9cu); return; }  /* 00501d93 JE 0x501d9c */
    c->eip = 0x501d93u; recomp_jump(c, 0x501d95u); return;
}
__attribute__((noinline)) void fn_00501d95(X86 *RECOMP_CTX c) {
    {   /* 00501d95 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501d97 CALL 0x4c0c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x501d9cu);
        recomp_call(c, 0x4c0c20u);
    }
    c->eip = 0x501d97u; recomp_jump(c, 0x501d9cu); return;
}
__attribute__((noinline)) void fn_00501d9c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501d9c MOV AL,0x1 */
    {   /* 00501d9e POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501d9f RET */
}
__attribute__((noinline)) void fn_00501da0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00501da0 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00501da4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501da6u; recomp_jump(c, 0x501db3u); return; }  /* 00501da6 JE 0x501db3 */
    c->eip = 0x501da6u; recomp_jump(c, 0x501da8u); return;
}
__attribute__((noinline)) void fn_00501da8(X86 *RECOMP_CTX c) {
    {   /* 00501da8 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501daa PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501dab CALL 0x4db1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501db0u);
        recomp_call(c, 0x4db1f0u);
    }
    c->eip = 0x501dabu; recomp_jump(c, 0x501db0u); return;
}
__attribute__((noinline)) void fn_00501db0(X86 *RECOMP_CTX c) {
    {   /* 00501db0 ADD ESP,0x8 */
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
    c->eip = 0x501db0u; recomp_jump(c, 0x501db3u); return;
}
__attribute__((noinline)) void fn_00501db3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501db3 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501db5 RET */
}
__attribute__((noinline)) void fn_00501dc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00501dc0 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00501dc4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501dc6u; recomp_jump(c, 0x501dd3u); return; }  /* 00501dc6 JE 0x501dd3 */
    c->eip = 0x501dc6u; recomp_jump(c, 0x501dc8u); return;
}
__attribute__((noinline)) void fn_00501dc8(X86 *RECOMP_CTX c) {
    {   /* 00501dc8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501dca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501dcb CALL 0x4db1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501dd0u);
        recomp_call(c, 0x4db1f0u);
    }
    c->eip = 0x501dcbu; recomp_jump(c, 0x501dd0u); return;
}
__attribute__((noinline)) void fn_00501dd0(X86 *RECOMP_CTX c) {
    {   /* 00501dd0 ADD ESP,0x8 */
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
    c->eip = 0x501dd0u; recomp_jump(c, 0x501dd3u); return;
}
__attribute__((noinline)) void fn_00501dd3(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501dd3 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501dd5 RET */
}
__attribute__((noinline)) void fn_00501de0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501de0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501de4 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00501de8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501de9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501deb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501ded PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501dee CALL 0x4ef150 */
        c->r[4] -= 4; wr32(c->r[4], 0x501df3u);
        recomp_call(c, 0x4ef150u);
    }
    c->eip = 0x501deeu; recomp_jump(c, 0x501df3u); return;
}
__attribute__((noinline)) void fn_00501df3(X86 *RECOMP_CTX c) {
    {   /* 00501df3 ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501df6 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501df8 RET */
}
__attribute__((noinline)) void fn_00501e00(X86 *RECOMP_CTX c) {
    {   /* 00501e00 SUB ESP,0x8 */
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
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00501e03 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00501e07 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[4], (uint32_t)(c->r[0]));  /* 00501e09 MOV dword ptr [ESP],EAX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[0]));  /* 00501e0c MOV dword ptr [ESP + 0x4],EAX */
    c->r[0] = (c->r[4] + 0x4u);  /* 00501e10 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00501e14 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00501e15 MOV EAX,dword ptr [ESP + 0x20] */
    c->r[1] = (c->r[4] + 0x4u);  /* 00501e19 LEA ECX,dword ptr [ESP + 0x4] */
    {   /* 00501e1d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00501e1e MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 00501e22 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00501e23 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00501e27 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x38u));  /* 00501e28 MOV EAX,dword ptr [ESP + 0x38] */
    {   /* 00501e2c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00501e2d MOV ECX,dword ptr [ESP + 0x24] */
    {   /* 00501e31 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 00501e32 MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 00501e36 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501e37 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501e38 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501e39 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501e3eu);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x501e39u; recomp_jump(c, 0x501e3eu); return;
}
__attribute__((noinline)) void fn_00501e3e(X86 *RECOMP_CTX c) {
    {   /* 00501e3e ADD ESP,0x24 */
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
    {   /* 00501e41 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501e43u; recomp_jump(c, 0x501e49u); return; }  /* 00501e43 JNE 0x501e49 */
    c->eip = 0x501e43u; recomp_jump(c, 0x501e45u); return;
}
__attribute__((noinline)) void fn_00501e45(X86 *RECOMP_CTX c) {
    {   /* 00501e45 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501e48 RET */
}
__attribute__((noinline)) void fn_00501e49(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 00501e49 MOV EAX,dword ptr [0xad51d4] */
    c->r[1] = rd32(c->r[4]);  /* 00501e4e MOV ECX,dword ptr [ESP] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00501e51 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 00501e55 ADD dword ptr [EAX + ECX*0x4 + 0x658],EDX */
        uint32_t ad_ = (c->r[0] + c->r[1] * 4u + 0x658u);
        uint32_t a_ = rd32(ad_), b_ = c->r[2];
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501e5c MOV AL,0x1 */
    {   /* 00501e5e ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501e61 RET */
}
__attribute__((noinline)) void fn_00501e70(X86 *RECOMP_CTX c) {
    {   /* 00501e70 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00501e71 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00501e75 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00501e79 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 00501e7a MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 00501e7e LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00501e82 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501e83 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00501e87 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00501e88 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00501e8c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00501e8d MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00501e91 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501e92 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00501e96 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501e97 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501e98 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501e99 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 00501e9a MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00501ea2 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501ea7u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x501ea2u; recomp_jump(c, 0x501ea7u); return;
}
__attribute__((noinline)) void fn_00501ea7(X86 *RECOMP_CTX c) {
    {   /* 00501ea7 ADD ESP,0x20 */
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
    {   /* 00501eaa TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501eacu; recomp_jump(c, 0x501eb1u); return; }  /* 00501eac JNE 0x501eb1 */
    c->eip = 0x501eacu; recomp_jump(c, 0x501eaeu); return;
}
__attribute__((noinline)) void fn_00501eae(X86 *RECOMP_CTX c) {
    {   /* 00501eae POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00501eaf POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501eb0 RET */
}
__attribute__((noinline)) void fn_00501eb1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00501eb1 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00501eb5 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 00501eb9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501eba PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501ebc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501ebd PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501ebe CALL 0x4edde0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501ec3u);
        recomp_call(c, 0x4edde0u);
    }
    c->eip = 0x501ebeu; recomp_jump(c, 0x501ec3u); return;
}
__attribute__((noinline)) void fn_00501ec3(X86 *RECOMP_CTX c) {
    {   /* 00501ec3 ADD ESP,0x10 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501ec6 MOV AL,0x1 */
    {   /* 00501ec8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00501ec9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501eca RET */
}
__attribute__((noinline)) void fn_00501ed0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501ed0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501ed4 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00501ed8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501ed9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501edb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501edd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501ede CALL 0x4ede30 */
        c->r[4] -= 4; wr32(c->r[4], 0x501ee3u);
        recomp_call(c, 0x4ede30u);
    }
    c->eip = 0x501edeu; recomp_jump(c, 0x501ee3u); return;
}
__attribute__((noinline)) void fn_00501ee3(X86 *RECOMP_CTX c) {
    {   /* 00501ee3 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501ee6 RET */
}
__attribute__((noinline)) void fn_00501ef0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501ef0 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501ef4 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00501ef8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501ef9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501efb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501efd PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501efe CALL 0x4edec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501f03u);
        recomp_call(c, 0x4edec0u);
    }
    c->eip = 0x501efeu; recomp_jump(c, 0x501f03u); return;
}
__attribute__((noinline)) void fn_00501f03(X86 *RECOMP_CTX c) {
    {   /* 00501f03 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501f06 RET */
}
__attribute__((noinline)) void fn_00501f10(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00501f10 MOV EAX,dword ptr [ESP + 0x1c] */
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00501f14 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00501f18 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f19 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f1b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f1d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f1e CALL 0x4edf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501f23u);
        recomp_call(c, 0x4edf70u);
    }
    c->eip = 0x501f1eu; recomp_jump(c, 0x501f23u); return;
}
__attribute__((noinline)) void fn_00501f23(X86 *RECOMP_CTX c) {
    {   /* 00501f23 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501f26 RET */
}
__attribute__((noinline)) void fn_00501f30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00501f30 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00501f34 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f35 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 00501f36 MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 00501f3a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f3b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f3d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f3f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f40 CALL 0x4edfc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501f45u);
        recomp_call(c, 0x4edfc0u);
    }
    c->eip = 0x501f40u; recomp_jump(c, 0x501f45u); return;
}
__attribute__((noinline)) void fn_00501f45(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 00501f45 MOV BL,AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00501f47 MOV AL,byte ptr [0xadb894] */
    {   /* 00501f4c ADD ESP,0x10 */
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
    {   /* 00501f4f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501f51u; recomp_jump(c, 0x501f68u); return; }  /* 00501f51 JE 0x501f68 */
    c->eip = 0x501f51u; recomp_jump(c, 0x501f53u); return;
}
__attribute__((noinline)) void fn_00501f53(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 00501f53 FLD double ptr [ESI] */
    {   /* 00501f55 SUB ESP,0x8 */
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
    {   /* 00501f58 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 00501f5b PUSH 0xa08870 */
        uint32_t v_ = 0xa08870u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f60 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501f65u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x501f60u; recomp_jump(c, 0x501f65u); return;
}
__attribute__((noinline)) void fn_00501f65(X86 *RECOMP_CTX c) {
    {   /* 00501f65 ADD ESP,0xc */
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
    c->eip = 0x501f65u; recomp_jump(c, 0x501f68u); return;
}
__attribute__((noinline)) void fn_00501f68(X86 *RECOMP_CTX c) {
    {   /* 00501f68 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 00501f69 MOV AL,BL */
    {   /* 00501f6b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501f6c RET */
}
__attribute__((noinline)) void fn_00501f70(X86 *RECOMP_CTX c) {
    {   /* 00501f70 SUB ESP,0x8 */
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
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 00501f73 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00501f77 MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00501f7b PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 00501f7c MOV ESI,dword ptr [ESP + 0x18] */
    c->r[0] = (c->r[4] + 0x4u);  /* 00501f80 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00501f84 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00501f85 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00501f89 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 00501f8a MOV ECX,dword ptr [ESP + 0x34] */
    {   /* 00501f8e PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00501f8f MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00501f93 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 00501f94 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 00501f98 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f99 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f9a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501f9b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 00501f9c MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00501fa4 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x501fa9u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x501fa4u; recomp_jump(c, 0x501fa9u); return;
}
__attribute__((noinline)) void fn_00501fa9(X86 *RECOMP_CTX c) {
    {   /* 00501fa9 ADD ESP,0x20 */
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
    {   /* 00501fac TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x501faeu; recomp_jump(c, 0x501fb5u); return; }  /* 00501fae JNE 0x501fb5 */
    c->eip = 0x501faeu; recomp_jump(c, 0x501fb0u); return;
}
__attribute__((noinline)) void fn_00501fb0(X86 *RECOMP_CTX c) {
    {   /* 00501fb0 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00501fb1 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00501fb4 RET */
}
__attribute__((noinline)) void fn_00501fb5(X86 *RECOMP_CTX c) {
    {   /* 00501fb5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501fb7 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501fbc PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501fc1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501fc3 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501fc4 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x501fc9u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x501fc4u; recomp_jump(c, 0x501fc9u); return;
}
__attribute__((noinline)) void fn_00501fc9(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00501fc9 MOV ESI,EAX */
    {   /* 00501fcb ADD ESP,0x14 */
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
    {   /* 00501fce TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x501fd0u; recomp_jump(c, 0x50201au); return; }  /* 00501fd0 JE 0x50201a */
    c->eip = 0x501fd0u; recomp_jump(c, 0x501fd2u); return;
}
__attribute__((noinline)) void fn_00501fd2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00501fd2 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00501fd6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00501fd7 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00501fd9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[3]));  /* 00501fdb MOV byte ptr [ESP + 0xc],BL */
    if (c->eflags_zf) { c->eip = 0x501fdfu; recomp_jump(c, 0x501fe7u); return; }  /* 00501fdf JE 0x501fe7 */
    c->eip = 0x501fdfu; recomp_jump(c, 0x501fe1u); return;
}
__attribute__((noinline)) void fn_00501fe1(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00501fe1 MOV BL,0x1 */
    wr8((c->r[4] + 0xcu), (uint8_t)((uint8_t)c->r[3]));  /* 00501fe3 MOV byte ptr [ESP + 0xc],BL */
    c->eip = 0x501fe3u; recomp_jump(c, 0x501fe7u); return;
}
__attribute__((noinline)) void fn_00501fe7(X86 *RECOMP_CTX c) {
    {   /* 00501fe7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00501fe9 MOV ECX,ESI */
    {   /* 00501feb CALL 0x5d1f70 */
        c->r[4] -= 4; wr32(c->r[4], 0x501ff0u);
        recomp_call(c, 0x5d1f70u);
    }
    c->eip = 0x501febu; recomp_jump(c, 0x501ff0u); return;
}
__attribute__((noinline)) void fn_00501ff0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x28u));  /* 00501ff0 MOV ECX,dword ptr [EAX + 0x28] */
    {   /* 00501ff3 ADD EAX,0x24 */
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
    c->r[1] = shr32_f(c, c->r[1], 0xdu);  /* 00501ff6 SHR ECX,0xd */
    {   /* 00501ff9 AND CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->r[1] = (c->r[1] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00501ffc CMP BL,CL */
        uint32_t a_ = (uint8_t)c->r[3], b_ = (uint8_t)c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 00501ffe POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = (c->r[6] + 0x44u);  /* 00501fff LEA ECX,dword ptr [ESI + 0x44] */
    if (!c->eflags_zf) { c->eip = 0x502002u; recomp_jump(c, 0x502010u); return; }  /* 00502002 JNE 0x502010 */
    c->eip = 0x502002u; recomp_jump(c, 0x502004u); return;
}
__attribute__((noinline)) void fn_00502004(X86 *RECOMP_CTX c) {
    {   /* 00502004 CALL 0x41f100 */
        c->r[4] -= 4; wr32(c->r[4], 0x502009u);
        recomp_call(c, 0x41f100u);
    }
    c->eip = 0x502004u; recomp_jump(c, 0x502009u); return;
}
__attribute__((noinline)) void fn_00502009(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00502009 MOV AL,0x1 */
    {   /* 0050200b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050200c ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050200f RET */
}
__attribute__((noinline)) void fn_00502010(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x8u));  /* 00502010 MOV EDX,dword ptr [ESP + 0x8] */
    {   /* 00502014 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502015 CALL 0x41f070 */
        c->r[4] -= 4; wr32(c->r[4], 0x50201au);
        recomp_call(c, 0x41f070u);
    }
    c->eip = 0x502015u; recomp_jump(c, 0x50201au); return;
}
__attribute__((noinline)) void fn_0050201a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 0050201a MOV AL,0x1 */
    {   /* 0050201c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0050201d ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00502020 RET */
}
__attribute__((noinline)) void fn_00502030(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00502030 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00502034 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502035 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 00502036 MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 0050203a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050203b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050203d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050203f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502040 CALL 0x4ee010 */
        c->r[4] -= 4; wr32(c->r[4], 0x502045u);
        recomp_call(c, 0x4ee010u);
    }
    c->eip = 0x502040u; recomp_jump(c, 0x502045u); return;
}
__attribute__((noinline)) void fn_00502045(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 00502045 MOV BL,AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00502047 MOV AL,byte ptr [0xadb894] */
    {   /* 0050204c ADD ESP,0x10 */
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
    {   /* 0050204f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502051u; recomp_jump(c, 0x502068u); return; }  /* 00502051 JE 0x502068 */
    c->eip = 0x502051u; recomp_jump(c, 0x502053u); return;
}
__attribute__((noinline)) void fn_00502053(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 00502053 FLD double ptr [ESI] */
    {   /* 00502055 SUB ESP,0x8 */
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
    {   /* 00502058 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0050205b PUSH 0xa08888 */
        uint32_t v_ = 0xa08888u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502060 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x502065u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x502060u; recomp_jump(c, 0x502065u); return;
}
__attribute__((noinline)) void fn_00502065(X86 *RECOMP_CTX c) {
    {   /* 00502065 ADD ESP,0xc */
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
    c->eip = 0x502065u; recomp_jump(c, 0x502068u); return;
}
__attribute__((noinline)) void fn_00502068(X86 *RECOMP_CTX c) {
    {   /* 00502068 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 00502069 MOV AL,BL */
    {   /* 0050206b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050206c RET */
}
__attribute__((noinline)) void fn_00502070(X86 *RECOMP_CTX c) {
    {   /* 00502070 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00502071 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00502075 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = c->r[4];  /* 00502079 LEA EAX,dword ptr [ESP] */
    {   /* 0050207c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0050207d MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00502081 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00502082 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00502086 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 00502087 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 0050208b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0050208c MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00502090 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00502091 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 00502095 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502096 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502097 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(0x3f800000u));  /* 00502098 MOV dword ptr [ESP + 0x20],0x3f800000 */
    {   /* 005020a0 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5020a5u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5020a0u; recomp_jump(c, 0x5020a5u); return;
}
__attribute__((noinline)) void fn_005020a5(X86 *RECOMP_CTX c) {
    {   /* 005020a5 ADD ESP,0x20 */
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
    {   /* 005020a8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5020aau; recomp_jump(c, 0x5020aeu); return; }  /* 005020aa JNE 0x5020ae */
    c->eip = 0x5020aau; recomp_jump(c, 0x5020acu); return;
}
__attribute__((noinline)) void fn_005020ac(X86 *RECOMP_CTX c) {
    {   /* 005020ac POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005020ad RET */
}
__attribute__((noinline)) void fn_005020ae(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[4]);  /* 005020ae MOV EDX,dword ptr [ESP] */
    {   /* 005020b1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005020b2 CALL 0x890e80 */
        c->r[4] -= 4; wr32(c->r[4], 0x5020b7u);
        recomp_call(c, 0x890e80u);
    }
    c->eip = 0x5020b2u; recomp_jump(c, 0x5020b7u); return;
}
__attribute__((noinline)) void fn_005020b7(X86 *RECOMP_CTX c) {
    {   /* 005020b7 ADD ESP,0x4 */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005020ba MOV AL,0x1 */
    {   /* 005020bc POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005020bd RET */
}
__attribute__((noinline)) void fn_005020c0(X86 *RECOMP_CTX c) {
    {   /* 005020c0 CALL 0x592460 */
        c->r[4] -= 4; wr32(c->r[4], 0x5020c5u);
        recomp_call(c, 0x592460u);
    }
    c->eip = 0x5020c0u; recomp_jump(c, 0x5020c5u); return;
}
__attribute__((noinline)) void fn_005020c5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005020c5 MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005020c7 RET */
}
__attribute__((noinline)) void fn_005020d0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005020d0 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 005020d4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005020d5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 005020d6 MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 005020da PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005020db PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005020dd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005020df PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005020e0 CALL 0x4ee030 */
        c->r[4] -= 4; wr32(c->r[4], 0x5020e5u);
        recomp_call(c, 0x4ee030u);
    }
    c->eip = 0x5020e0u; recomp_jump(c, 0x5020e5u); return;
}
__attribute__((noinline)) void fn_005020e5(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005020e5 MOV BL,AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 005020e7 MOV AL,byte ptr [0xadb894] */
    {   /* 005020ec ADD ESP,0x10 */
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
    {   /* 005020ef TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5020f1u; recomp_jump(c, 0x502108u); return; }  /* 005020f1 JE 0x502108 */
    c->eip = 0x5020f1u; recomp_jump(c, 0x5020f3u); return;
}
__attribute__((noinline)) void fn_005020f3(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 005020f3 FLD double ptr [ESI] */
    {   /* 005020f5 SUB ESP,0x8 */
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
    {   /* 005020f8 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 005020fb PUSH 0xa088a4 */
        uint32_t v_ = 0xa088a4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502100 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x502105u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x502100u; recomp_jump(c, 0x502105u); return;
}
__attribute__((noinline)) void fn_00502105(X86 *RECOMP_CTX c) {
    {   /* 00502105 ADD ESP,0xc */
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
    c->eip = 0x502105u; recomp_jump(c, 0x502108u); return;
}
__attribute__((noinline)) void fn_00502108(X86 *RECOMP_CTX c) {
    {   /* 00502108 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 00502109 MOV AL,BL */
    {   /* 0050210b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050210c RET */
}
__attribute__((noinline)) void fn_00502110(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00502110 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00502114 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502115 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 00502116 MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 0050211a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050211b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050211d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050211f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502120 CALL 0x4ee1a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x502125u);
        recomp_call(c, 0x4ee1a0u);
    }
    c->eip = 0x502120u; recomp_jump(c, 0x502125u); return;
}
__attribute__((noinline)) void fn_00502125(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 00502125 MOV BL,AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00502127 MOV AL,byte ptr [0xadb894] */
    {   /* 0050212c ADD ESP,0x10 */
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
    {   /* 0050212f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502131u; recomp_jump(c, 0x502148u); return; }  /* 00502131 JE 0x502148 */
    c->eip = 0x502131u; recomp_jump(c, 0x502133u); return;
}
__attribute__((noinline)) void fn_00502133(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 00502133 FLD double ptr [ESI] */
    {   /* 00502135 SUB ESP,0x8 */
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
    {   /* 00502138 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0050213b PUSH 0xa088c4 */
        uint32_t v_ = 0xa088c4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502140 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x502145u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x502140u; recomp_jump(c, 0x502145u); return;
}
__attribute__((noinline)) void fn_00502145(X86 *RECOMP_CTX c) {
    {   /* 00502145 ADD ESP,0xc */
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
    c->eip = 0x502145u; recomp_jump(c, 0x502148u); return;
}
__attribute__((noinline)) void fn_00502148(X86 *RECOMP_CTX c) {
    {   /* 00502148 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 00502149 MOV AL,BL */
    {   /* 0050214b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050214c RET */
}
__attribute__((noinline)) void fn_00502150(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00502150 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00502154 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502155 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 00502156 MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 0050215a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050215b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050215d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050215f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502160 CALL 0x4ee120 */
        c->r[4] -= 4; wr32(c->r[4], 0x502165u);
        recomp_call(c, 0x4ee120u);
    }
    c->eip = 0x502160u; recomp_jump(c, 0x502165u); return;
}
__attribute__((noinline)) void fn_00502165(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 00502165 MOV BL,AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00502167 MOV AL,byte ptr [0xadb894] */
    {   /* 0050216c ADD ESP,0x10 */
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
    {   /* 0050216f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502171u; recomp_jump(c, 0x502188u); return; }  /* 00502171 JE 0x502188 */
    c->eip = 0x502171u; recomp_jump(c, 0x502173u); return;
}
__attribute__((noinline)) void fn_00502173(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 00502173 FLD double ptr [ESI] */
    {   /* 00502175 SUB ESP,0x8 */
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
    {   /* 00502178 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 0050217b PUSH 0xa088f0 */
        uint32_t v_ = 0xa088f0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502180 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x502185u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x502180u; recomp_jump(c, 0x502185u); return;
}
__attribute__((noinline)) void fn_00502185(X86 *RECOMP_CTX c) {
    {   /* 00502185 ADD ESP,0xc */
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
    c->eip = 0x502185u; recomp_jump(c, 0x502188u); return;
}
__attribute__((noinline)) void fn_00502188(X86 *RECOMP_CTX c) {
    {   /* 00502188 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 00502189 MOV AL,BL */
    {   /* 0050218b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050218c RET */
}
__attribute__((noinline)) void fn_00502190(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00502190 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00502194 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502195 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 00502196 MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 0050219a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050219b PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050219d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050219f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005021a0 CALL 0x4ee1f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5021a5u);
        recomp_call(c, 0x4ee1f0u);
    }
    c->eip = 0x5021a0u; recomp_jump(c, 0x5021a5u); return;
}
__attribute__((noinline)) void fn_005021a5(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 005021a5 MOV BL,AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 005021a7 MOV AL,byte ptr [0xadb894] */
    {   /* 005021ac ADD ESP,0x10 */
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
    {   /* 005021af TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5021b1u; recomp_jump(c, 0x5021c8u); return; }  /* 005021b1 JE 0x5021c8 */
    c->eip = 0x5021b1u; recomp_jump(c, 0x5021b3u); return;
}
__attribute__((noinline)) void fn_005021b3(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 005021b3 FLD double ptr [ESI] */
    {   /* 005021b5 SUB ESP,0x8 */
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
    {   /* 005021b8 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 005021bb PUSH 0xa0890c */
        uint32_t v_ = 0xa0890cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005021c0 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5021c5u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x5021c0u; recomp_jump(c, 0x5021c5u); return;
}
__attribute__((noinline)) void fn_005021c5(X86 *RECOMP_CTX c) {
    {   /* 005021c5 ADD ESP,0xc */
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
    c->eip = 0x5021c5u; recomp_jump(c, 0x5021c8u); return;
}
__attribute__((noinline)) void fn_005021c8(X86 *RECOMP_CTX c) {
    {   /* 005021c8 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 005021c9 MOV AL,BL */
    {   /* 005021cb POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005021cc RET */
}
__attribute__((noinline)) void fn_00502d30(X86 *RECOMP_CTX c) {
    {   /* 00502d30 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x10u));  /* 00502d31 MOV ESI,dword ptr [ESP + 0x10] */
    {   /* 00502d35 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502d37u; recomp_jump(c, 0x502d48u); return; }  /* 00502d37 JE 0x502d48 */
    c->eip = 0x502d37u; recomp_jump(c, 0x502d39u); return;
}
__attribute__((noinline)) void fn_00502d39(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 00502d39 MOV ECX,ESI */
    {   /* 00502d3b CALL 0x4d01d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x502d40u);
        recomp_call(c, 0x4d01d0u);
    }
    c->eip = 0x502d3bu; recomp_jump(c, 0x502d40u); return;
}
__attribute__((noinline)) void fn_00502d40(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[6] + 0x44u);  /* 00502d40 LEA ECX,dword ptr [ESI + 0x44] */
    {   /* 00502d43 CALL 0x41f9a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x502d48u);
        recomp_call(c, 0x41f9a0u);
    }
    c->eip = 0x502d43u; recomp_jump(c, 0x502d48u); return;
}
__attribute__((noinline)) void fn_00502d48(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00502d48 MOV AL,0x1 */
    {   /* 00502d4a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00502d4b RET */
}
__attribute__((noinline)) void fn_00502d50(X86 *RECOMP_CTX c) {
    {   /* 00502d50 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00502d51 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00502d55 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00502d59 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 00502d5a MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 00502d5e LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00502d62 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00502d63 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00502d67 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00502d68 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00502d6c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00502d6d MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00502d71 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00502d72 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00502d76 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502d77 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502d78 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502d79 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0xffffffffu));  /* 00502d7a MOV dword ptr [ESP + 0x24],0xffffffff */
    {   /* 00502d82 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x502d87u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x502d82u; recomp_jump(c, 0x502d87u); return;
}
__attribute__((noinline)) void fn_00502d87(X86 *RECOMP_CTX c) {
    {   /* 00502d87 ADD ESP,0x20 */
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
    {   /* 00502d8a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x502d8cu; recomp_jump(c, 0x502d91u); return; }  /* 00502d8c JNE 0x502d91 */
    c->eip = 0x502d8cu; recomp_jump(c, 0x502d8eu); return;
}
__attribute__((noinline)) void fn_00502d8e(X86 *RECOMP_CTX c) {
    {   /* 00502d8e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00502d8f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00502d90 RET */
}
__attribute__((noinline)) void fn_00502d91(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 00502d91 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 00502d95 CMP EAX,-0x1 */
        uint32_t a_ = c->r[0], b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502d98u; recomp_jump(c, 0x502db0u); return; }  /* 00502d98 JE 0x502db0 */
    c->eip = 0x502d98u; recomp_jump(c, 0x502d9au); return;
}
__attribute__((noinline)) void fn_00502d9a(X86 *RECOMP_CTX c) {
    {   /* 00502d9a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 00502d9c SETNE CL */
    {   /* 00502d9f PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00502da0 MOV ECX,ESI */
    {   /* 00502da2 CALL 0x464a80 */
        c->r[4] -= 4; wr32(c->r[4], 0x502da7u);
        recomp_call(c, 0x464a80u);
    }
    c->eip = 0x502da2u; recomp_jump(c, 0x502da7u); return;
}
__attribute__((noinline)) void fn_00502da7(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00502da7 MOV EDX,dword ptr [ESI] */
    {   /* 00502da9 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00502dab MOV ECX,ESI */
    {   /* 00502dad CALL dword ptr [EDX + 0x40] */
        uint32_t t_ = rd32((c->r[2] + 0x40u));
        c->r[4] -= 4; wr32(c->r[4], 0x502db0u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x502dadu; recomp_jump(c, 0x502db0u); return;
}
__attribute__((noinline)) void fn_00502db0(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00502db0 MOV AL,0x1 */
    {   /* 00502db2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00502db3 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00502db4 RET */
}
__attribute__((noinline)) void fn_00502dc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00502dc0 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00502dc4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502dc5 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x24u));  /* 00502dc6 MOV ESI,dword ptr [ESP + 0x24] */
    {   /* 00502dca PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502dcb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502dcd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502dcf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502dd0 CALL 0x4ee220 */
        c->r[4] -= 4; wr32(c->r[4], 0x502dd5u);
        recomp_call(c, 0x4ee220u);
    }
    c->eip = 0x502dd0u; recomp_jump(c, 0x502dd5u); return;
}
__attribute__((noinline)) void fn_00502dd5(X86 *RECOMP_CTX c) {
    c->r[3] = (c->r[3] & 0xffffff00u) | (((uint8_t)c->r[0]) & 0xffu);  /* 00502dd5 MOV BL,AL */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00502dd7 MOV AL,byte ptr [0xadb894] */
    {   /* 00502ddc ADD ESP,0x10 */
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
    {   /* 00502ddf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502de1u; recomp_jump(c, 0x502e0cu); return; }  /* 00502de1 JE 0x502e0c */
    c->eip = 0x502de1u; recomp_jump(c, 0x502de3u); return;
}
__attribute__((noinline)) void fn_00502de3(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(0x9fb158u));  /* 00502de3 FLD double ptr [0x9fb158] */
    fpush(c, rdf64(c->r[6]));  /* 00502de9 FLD double ptr [ESI] */
    {   /* 00502deb FUCOMPP */
        fucom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00502ded FNSTSW AX */
    {   /* 00502def TEST AH,0x44 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x44u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = 0xa08c70u;  /* 00502df2 MOV EAX,0xa08c70 */
    if (c->eflags_pf) { c->eip = 0x502df7u; recomp_jump(c, 0x502dfeu); return; }  /* 00502df7 JP 0x502dfe */
    c->eip = 0x502df7u; recomp_jump(c, 0x502df9u); return;
}
__attribute__((noinline)) void fn_00502df9(X86 *RECOMP_CTX c) {
    c->r[0] = 0xa08c54u;  /* 00502df9 MOV EAX,0xa08c54 */
    c->eip = 0x502df9u; recomp_jump(c, 0x502dfeu); return;
}
__attribute__((noinline)) void fn_00502dfe(X86 *RECOMP_CTX c) {
    {   /* 00502dfe PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502dff PUSH 0x9eb46c */
        uint32_t v_ = 0x9eb46cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502e04 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x502e09u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x502e04u; recomp_jump(c, 0x502e09u); return;
}
__attribute__((noinline)) void fn_00502e09(X86 *RECOMP_CTX c) {
    {   /* 00502e09 ADD ESP,0x8 */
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
    c->eip = 0x502e09u; recomp_jump(c, 0x502e0cu); return;
}
__attribute__((noinline)) void fn_00502e0c(X86 *RECOMP_CTX c) {
    {   /* 00502e0c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 00502e0d MOV AL,BL */
    {   /* 00502e0f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00502e10 RET */
}
__attribute__((noinline)) void fn_00502e20(X86 *RECOMP_CTX c) {
    {   /* 00502e20 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00502e21 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00502e25 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 00502e29 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 00502e2a MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 00502e2e LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00502e32 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00502e33 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00502e37 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 00502e38 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 00502e3c PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 00502e3d MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 00502e41 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 00502e42 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 00502e46 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502e47 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502e48 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502e49 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 00502e4a MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00502e52 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x502e57u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x502e52u; recomp_jump(c, 0x502e57u); return;
}
__attribute__((noinline)) void fn_00502e57(X86 *RECOMP_CTX c) {
    {   /* 00502e57 ADD ESP,0x20 */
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
    {   /* 00502e5a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x502e5cu; recomp_jump(c, 0x502e61u); return; }  /* 00502e5c JNE 0x502e61 */
    c->eip = 0x502e5cu; recomp_jump(c, 0x502e5eu); return;
}
__attribute__((noinline)) void fn_00502e5e(X86 *RECOMP_CTX c) {
    {   /* 00502e5e POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00502e5f POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00502e60 RET */
}
__attribute__((noinline)) void fn_00502e61(X86 *RECOMP_CTX c) {
    {   /* 00502e61 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502e63u; recomp_jump(c, 0x502ebdu); return; }  /* 00502e63 JE 0x502ebd */
    c->eip = 0x502e63u; recomp_jump(c, 0x502e65u); return;
}
__attribute__((noinline)) void fn_00502e65(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00502e65 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 00502e67 MOV ECX,ESI */
    {   /* 00502e69 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x502e6fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x502e69u; recomp_jump(c, 0x502e6fu); return;
}
__attribute__((noinline)) void fn_00502e6f(X86 *RECOMP_CTX c) {
    {   /* 00502e6f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502e71u; recomp_jump(c, 0x502ebdu); return; }  /* 00502e71 JE 0x502ebd */
    c->eip = 0x502e71u; recomp_jump(c, 0x502e73u); return;
}
__attribute__((noinline)) void fn_00502e73(X86 *RECOMP_CTX c) {
    {   /* 00502e73 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502e75 PUSH 0xab2218 */
        uint32_t v_ = 0xab2218u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502e7a PUSH 0xaaf944 */
        uint32_t v_ = 0xaaf944u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502e7f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502e81 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502e82 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x502e87u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x502e82u; recomp_jump(c, 0x502e87u); return;
}
__attribute__((noinline)) void fn_00502e87(X86 *RECOMP_CTX c) {
    {   /* 00502e87 ADD ESP,0x14 */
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
    {   /* 00502e8a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502e8cu; recomp_jump(c, 0x502ebdu); return; }  /* 00502e8c JE 0x502ebd */
    c->eip = 0x502e8cu; recomp_jump(c, 0x502e8eu); return;
}
__attribute__((noinline)) void fn_00502e8e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x4u));  /* 00502e8e MOV ECX,dword ptr [ESP + 0x4] */
    {   /* 00502e92 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[0];  /* 00502e93 MOV ECX,EAX */
    {   /* 00502e95 CALL 0x469a00 */
        c->r[4] -= 4; wr32(c->r[4], 0x502e9au);
        recomp_call(c, 0x469a00u);
    }
    c->eip = 0x502e95u; recomp_jump(c, 0x502e9au); return;
}
__attribute__((noinline)) void fn_00502e9a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00502e9a MOV AL,byte ptr [0xadb894] */
    {   /* 00502e9f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502ea1u; recomp_jump(c, 0x502ebdu); return; }  /* 00502ea1 JE 0x502ebd */
    c->eip = 0x502ea1u; recomp_jump(c, 0x502ea3u); return;
}
__attribute__((noinline)) void fn_00502ea3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x4u));  /* 00502ea3 MOV EDX,dword ptr [ESP + 0x4] */
    {   /* 00502ea7 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00502ea8 MOV ECX,ESI */
    {   /* 00502eaa CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x502eafu);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x502eaau; recomp_jump(c, 0x502eafu); return;
}
__attribute__((noinline)) void fn_00502eaf(X86 *RECOMP_CTX c) {
    {   /* 00502eaf PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502eb0 PUSH 0xa08c8c */
        uint32_t v_ = 0xa08c8cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502eb5 CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x502ebau);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x502eb5u; recomp_jump(c, 0x502ebau); return;
}
__attribute__((noinline)) void fn_00502eba(X86 *RECOMP_CTX c) {
    {   /* 00502eba ADD ESP,0xc */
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
    c->eip = 0x502ebau; recomp_jump(c, 0x502ebdu); return;
}
__attribute__((noinline)) void fn_00502ebd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00502ebd MOV AL,0x1 */
    {   /* 00502ebf POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00502ec0 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00502ec1 RET */
}
__attribute__((noinline)) void fn_00502ed0(X86 *RECOMP_CTX c) {
    {   /* 00502ed0 SUB ESP,0xc */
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
    c->r[1] = rd32((c->r[4] + 0x24u));  /* 00502ed3 MOV ECX,dword ptr [ESP + 0x24] */
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 00502ed7 MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 00502edb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 00502edc MOV EDI,dword ptr [ESP + 0x1c] */
    c->r[0] = (c->r[4] + 0x4u);  /* 00502ee0 LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 00502ee4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00502ee5 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 00502ee9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x38u));  /* 00502eea MOV ECX,dword ptr [ESP + 0x38] */
    {   /* 00502eee PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x24u));  /* 00502eef MOV EDX,dword ptr [ESP + 0x24] */
    {   /* 00502ef3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 00502ef4 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 00502ef8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502ef9 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502efa PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502efb PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 00502efc MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 00502f04 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x502f09u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x502f04u; recomp_jump(c, 0x502f09u); return;
}
__attribute__((noinline)) void fn_00502f09(X86 *RECOMP_CTX c) {
    {   /* 00502f09 ADD ESP,0x20 */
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
    {   /* 00502f0c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x502f0eu; recomp_jump(c, 0x502f15u); return; }  /* 00502f0e JNE 0x502f15 */
    c->eip = 0x502f0eu; recomp_jump(c, 0x502f10u); return;
}
__attribute__((noinline)) void fn_00502f10(X86 *RECOMP_CTX c) {
    {   /* 00502f10 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 00502f11 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00502f14 RET */
}
__attribute__((noinline)) void fn_00502f15(X86 *RECOMP_CTX c) {
    {   /* 00502f15 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x502f17u; recomp_jump(c, 0x502f1fu); return; }  /* 00502f17 JNE 0x502f1f */
    c->eip = 0x502f17u; recomp_jump(c, 0x502f19u); return;
}
__attribute__((noinline)) void fn_00502f19(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(0xad51d4u);  /* 00502f19 MOV EDI,dword ptr [0xad51d4] */
    c->eip = 0x502f19u; recomp_jump(c, 0x502f1fu); return;
}
__attribute__((noinline)) void fn_00502f1f(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 00502f1f FLD float ptr [ESP + 0x4] */
    {   /* 00502f23 FCOMP float ptr [0x9edc00] */
        fcom(c, ST(c, 0), (double)rdf32(0x9edc00u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00502f29 FNSTSW AX */
    {   /* 00502f2b TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x502f2eu; recomp_jump(c, 0x502f41u); return; }  /* 00502f2e JP 0x502f41 */
    c->eip = 0x502f2eu; recomp_jump(c, 0x502f30u); return;
}
__attribute__((noinline)) void fn_00502f30(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 00502f30 FLD float ptr [ESP + 0x4] */
    {   /* 00502f34 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00502f3a FNSTSW AX */
    {   /* 00502f3c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x502f3fu; recomp_jump(c, 0x502f5cu); return; }  /* 00502f3f JNE 0x502f5c */
    c->eip = 0x502f3fu; recomp_jump(c, 0x502f41u); return;
}
__attribute__((noinline)) void fn_00502f41(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x4u)));  /* 00502f41 FLD float ptr [ESP + 0x4] */
    {   /* 00502f45 FCOMP float ptr [0x9edc00] */
        fcom(c, ST(c, 0), (double)rdf32(0x9edc00u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00502f4b FNSTSW AX */
    {   /* 00502f4d TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_pf) { c->eip = 0x502f50u; recomp_jump(c, 0x502f64u); return; }  /* 00502f50 JNP 0x502f64 */
    c->eip = 0x502f50u; recomp_jump(c, 0x502f52u); return;
}
__attribute__((noinline)) void fn_00502f52(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0x41200000u));  /* 00502f52 MOV dword ptr [ESP + 0x4],0x41200000 */
    c->eip = 0x502f5au; recomp_jump(c, 0x502f64u); return;  /* 00502f5a JMP 0x502f64 */
}
__attribute__((noinline)) void fn_00502f5c(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x4u), (uint32_t)(0x0u));  /* 00502f5c MOV dword ptr [ESP + 0x4],0x0 */
    c->eip = 0x502f5cu; recomp_jump(c, 0x502f64u); return;
}
__attribute__((noinline)) void fn_00502f64(X86 *RECOMP_CTX c) {
    {   /* 00502f64 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502f65 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502f67 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502f6c PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502f71 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502f73 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502f74 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x502f79u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x502f74u; recomp_jump(c, 0x502f79u); return;
}
__attribute__((noinline)) void fn_00502f79(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00502f79 MOV ESI,EAX */
    {   /* 00502f7b ADD ESP,0x14 */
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
    {   /* 00502f7e TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502f80u; recomp_jump(c, 0x503116u); return; }  /* 00502f80 JE 0x503116 */
    c->eip = 0x502f80u; recomp_jump(c, 0x502f86u); return;
}
__attribute__((noinline)) void fn_00502f86(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 00502f86 MOV ECX,dword ptr [ESI + 0x58] */
    {   /* 00502f89 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502f8bu; recomp_jump(c, 0x503116u); return; }  /* 00502f8b JE 0x503116 */
    c->eip = 0x502f8bu; recomp_jump(c, 0x502f91u); return;
}
__attribute__((noinline)) void fn_00502f91(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 00502f91 MOV EAX,dword ptr [ESP + 0x8] */
    c->r[2] = rd32(c->r[1]);  /* 00502f95 MOV EDX,dword ptr [ECX] */
    {   /* 00502f97 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00502f98 CALL dword ptr [EDX + 0x438] */
        uint32_t t_ = rd32((c->r[2] + 0x438u));
        c->r[4] -= 4; wr32(c->r[4], 0x502f9eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x502f98u; recomp_jump(c, 0x502f9eu); return;
}
__attribute__((noinline)) void fn_00502f9e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f239u)) & 0xffu);  /* 00502f9e MOV AL,byte ptr [0xb4f239] */
    {   /* 00502fa3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502fa5u; recomp_jump(c, 0x5030eeu); return; }  /* 00502fa5 JE 0x5030ee */
    c->eip = 0x502fa5u; recomp_jump(c, 0x502fabu); return;
}
__attribute__((noinline)) void fn_00502fab(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xb4f168u)) & 0xffu);  /* 00502fab MOV AL,byte ptr [0xb4f168] */
    {   /* 00502fb0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x502fb2u; recomp_jump(c, 0x5030eeu); return; }  /* 00502fb2 JE 0x5030ee */
    c->eip = 0x502fb2u; recomp_jump(c, 0x502fb8u); return;
}
__attribute__((noinline)) void fn_00502fb8(X86 *RECOMP_CTX c) {
    {   /* 00502fb8 CMP dword ptr [0xb4f240],0x2 */
        uint32_t ad_ = 0xb4f240u;
        uint32_t a_ = rd32(ad_), b_ = 0x2u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf != c->eflags_of) { c->eip = 0x502fbfu; recomp_jump(c, 0x5030eeu); return; }  /* 00502fbf JL 0x5030ee */
    c->eip = 0x502fbfu; recomp_jump(c, 0x502fc5u); return;
}
__attribute__((noinline)) void fn_00502fc5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00502fc5 MOV EDX,dword ptr [ESI] */
    {   /* 00502fc7 PUSH 0x2f */
        uint32_t v_ = 0x2fu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00502fc9 MOV ECX,ESI */
    {   /* 00502fcb CALL dword ptr [EDX + 0x288] */
        uint32_t t_ = rd32((c->r[2] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x502fd1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x502fcbu; recomp_jump(c, 0x502fd1u); return;
}
__attribute__((noinline)) void fn_00502fd1(X86 *RECOMP_CTX c) {
    {   /* 00502fd1 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->r[0] = rd32(c->r[6]);  /* 00502fd5 MOV EAX,dword ptr [ESI] */
    {   /* 00502fd7 PUSH 0x2e */
        uint32_t v_ = 0x2eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00502fd9 MOV ECX,ESI */
    {   /* 00502fdb CALL dword ptr [EAX + 0x288] */
        uint32_t t_ = rd32((c->r[0] + 0x288u));
        c->r[4] -= 4; wr32(c->r[4], 0x502fe1u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x502fdbu; recomp_jump(c, 0x502fe1u); return;
}
__attribute__((noinline)) void fn_00502fe1(X86 *RECOMP_CTX c) {
    {   /* 00502fe1 FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    fpush(c, (double)rdf32(0xa60f94u));  /* 00502fe5 FLD float ptr [0xa60f94] */
    {   /* 00502feb FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 00502fef FNSTSW AX */
    {   /* 00502ff1 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x502ff4u; recomp_jump(c, 0x503040u); return; }  /* 00502ff4 JNE 0x503040 */
    c->eip = 0x502ff4u; recomp_jump(c, 0x502ff6u); return;
}
__attribute__((noinline)) void fn_00502ff6(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xa60f94u));  /* 00502ff6 FLD float ptr [0xa60f94] */
    c->eip = 0x502ff6u; recomp_jump(c, 0x502ffcu); return;
}
__attribute__((noinline)) void fn_00502ffc(X86 *RECOMP_CTX c) {
    {   /* 00502ffc FSTP float ptr [ESP + 0xc] */
        wrf32((c->r[4] + 0xcu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x502ffcu; recomp_jump(c, 0x503000u); return;
}
__attribute__((noinline)) void fn_00503000(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 00503000 FLD float ptr [ESP + 0x10] */
    {   /* 00503004 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0050300a FNSTSW AX */
    {   /* 0050300c TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x50300fu; recomp_jump(c, 0x503061u); return; }  /* 0050300f JNE 0x503061 */
    c->eip = 0x50300fu; recomp_jump(c, 0x503011u); return;
}
__attribute__((noinline)) void fn_00503011(X86 *RECOMP_CTX c) {
    {   /* 00503011 CMP ESI,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[6], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x503017u; recomp_jump(c, 0x503061u); return; }  /* 00503017 JNE 0x503061 */
    c->eip = 0x503017u; recomp_jump(c, 0x503019u); return;
}
__attribute__((noinline)) void fn_00503019(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00503019 MOV EDX,dword ptr [ESI] */
    {   /* 0050301b PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00503020 MOV ECX,ESI */
    {   /* 00503022 CALL dword ptr [EDX + 0x324] */
        uint32_t t_ = rd32((c->r[2] + 0x324u));
        c->r[4] -= 4; wr32(c->r[4], 0x503028u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x503022u; recomp_jump(c, 0x503028u); return;
}
__attribute__((noinline)) void fn_00503028(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xa32338u);  /* 00503028 MOV ECX,dword ptr [0xa32338] */
    c->r[0] = rd32(c->r[6]);  /* 0050302e MOV EAX,dword ptr [ESI] */
    {   /* 00503030 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00503031 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 00503033 MOV ECX,ESI */
    {   /* 00503035 CALL dword ptr [EAX + 0x270] */
        uint32_t t_ = rd32((c->r[0] + 0x270u));
        c->r[4] -= 4; wr32(c->r[4], 0x50303bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x503035u; recomp_jump(c, 0x50303bu); return;
}
__attribute__((noinline)) void fn_0050303b(X86 *RECOMP_CTX c) {
    c->eip = 0x50303bu; recomp_jump(c, 0x5030eeu); return;  /* 0050303b JMP 0x5030ee */
}
__attribute__((noinline)) void fn_00503040(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 00503040 FLD float ptr [ESP + 0xc] */
    fpush(c, (double)rdf32(0x9eb4e0u));  /* 00503044 FLD float ptr [0x9eb4e0] */
    {   /* 0050304a FCOMP float ptr [ESP + 0xc] */
        fcom(c, ST(c, 0), (double)rdf32((c->r[4] + 0xcu)));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0050304e FNSTSW AX */
    {   /* 00503050 TEST AH,0x5 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x5u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_pf) { c->eip = 0x503053u; recomp_jump(c, 0x502ffcu); return; }  /* 00503053 JP 0x502ffc */
    c->eip = 0x503053u; recomp_jump(c, 0x503055u); return;
}
__attribute__((noinline)) void fn_00503055(X86 *RECOMP_CTX c) {
    fdrop(c);  /* 00503055 FSTP ST0 */
    wr32((c->r[4] + 0xcu), (uint32_t)(0x3f800000u));  /* 00503057 MOV dword ptr [ESP + 0xc],0x3f800000 */
    c->eip = 0x50305fu; recomp_jump(c, 0x503000u); return;  /* 0050305f JMP 0x503000 */
}
__attribute__((noinline)) void fn_00503061(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0xcu)));  /* 00503061 FLD float ptr [ESP + 0xc] */
    c->r[2] = rd32(c->r[6]);  /* 00503065 MOV EDX,dword ptr [ESI] */
    {   /* 00503067 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[1] = c->r[6];  /* 0050306d MOV ECX,ESI */
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0050306f FNSTSW AX */
    {   /* 00503071 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x503074u; recomp_jump(c, 0x5030bdu); return; }  /* 00503074 JNE 0x5030bd */
    c->eip = 0x503074u; recomp_jump(c, 0x503076u); return;
}
__attribute__((noinline)) void fn_00503076(X86 *RECOMP_CTX c) {
    {   /* 00503076 PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050307b CALL dword ptr [EDX + 0x324] */
        uint32_t t_ = rd32((c->r[2] + 0x324u));
        c->r[4] -= 4; wr32(c->r[4], 0x503081u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50307bu; recomp_jump(c, 0x503081u); return;
}
__attribute__((noinline)) void fn_00503081(X86 *RECOMP_CTX c) {
    {   /* 00503081 CALL 0x41a590 */
        c->r[4] -= 4; wr32(c->r[4], 0x503086u);
        recomp_call(c, 0x41a590u);
    }
    c->eip = 0x503081u; recomp_jump(c, 0x503086u); return;
}
__attribute__((noinline)) void fn_00503086(X86 *RECOMP_CTX c) {
    {   /* 00503086 FSTP float ptr [ESP + 0x10] */
        wrf32((c->r[4] + 0x10u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 0050308a CALL 0x41a5a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x50308fu);
        recomp_call(c, 0x41a5a0u);
    }
    c->eip = 0x50308au; recomp_jump(c, 0x50308fu); return;
}
__attribute__((noinline)) void fn_0050308f(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0xcu));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0x9f2a94u);
      fset(c, 0, reob_x87_binary<true>(c, left_, right_));
    }
    c->r[0] = rd32(c->r[6]);  /* 00503099 MOV EAX,dword ptr [ESI] */
    {   /* 0050309b PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050309c MOV ECX,ESI */
    {   /* 0050309e FSUBR float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, v_ - ST(c, 0)));
    }
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 005030a4 FLD float ptr [ESP + 0x14] */
    fset(c, 0, fx87(c, ST(c, 0) - ST(c, 2)));  /* 005030a8 FSUB ST2 */
    {   /* 005030aa FMULP ST1 */
        fset(c, 1, fx87(c, ST(c, 1) * ST(c, 0)));
        fdrop(c);
    }
    fset(c, 0, fx87(c, ST(c, 0) + ST(c, 1)));  /* 005030ac FADD ST1 */
    {   /* 005030ae FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 005030b1 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    fdrop(c);  /* 005030b3 FSTP ST0 */
    {   /* 005030b5 CALL dword ptr [EAX + 0x270] */
        uint32_t t_ = rd32((c->r[0] + 0x270u));
        c->r[4] -= 4; wr32(c->r[4], 0x5030bbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5030b5u; recomp_jump(c, 0x5030bbu); return;
}
__attribute__((noinline)) void fn_005030bb(X86 *RECOMP_CTX c) {
    c->eip = 0x5030bbu; recomp_jump(c, 0x5030eeu); return;  /* 005030bb JMP 0x5030ee */
}
__attribute__((noinline)) void fn_005030bd(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 005030bd FLD float ptr [ESP + 0x8] */
    {   /* 005030c1 FCOMP float ptr [0xa60f94] */
        fcom(c, ST(c, 0), (double)rdf32(0xa60f94u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 005030c7 FNSTSW AX */
    {   /* 005030c9 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5030ccu; recomp_jump(c, 0x5030ddu); return; }  /* 005030cc JNE 0x5030dd */
    c->eip = 0x5030ccu; recomp_jump(c, 0x5030ceu); return;
}
__attribute__((noinline)) void fn_005030ce(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x8u));  /* 005030ce MOV EAX,dword ptr [ESP + 0x8] */
    {   /* 005030d2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005030d3 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005030d5 CALL dword ptr [EDX + 0x270] */
        uint32_t t_ = rd32((c->r[2] + 0x270u));
        c->r[4] -= 4; wr32(c->r[4], 0x5030dbu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5030d5u; recomp_jump(c, 0x5030dbu); return;
}
__attribute__((noinline)) void fn_005030db(X86 *RECOMP_CTX c) {
    c->eip = 0x5030dbu; recomp_jump(c, 0x5030eeu); return;  /* 005030db JMP 0x5030ee */
}
__attribute__((noinline)) void fn_005030dd(X86 *RECOMP_CTX c) {
    {   /* 005030dd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005030df PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005030e1 CALL dword ptr [EDX + 0x270] */
        uint32_t t_ = rd32((c->r[2] + 0x270u));
        c->r[4] -= 4; wr32(c->r[4], 0x5030e7u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x5030e1u; recomp_jump(c, 0x5030e7u); return;
}
__attribute__((noinline)) void fn_005030e7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 005030e7 MOV ECX,ESI */
    {   /* 005030e9 CALL 0x5da2e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5030eeu);
        recomp_call(c, 0x5da2e0u);
    }
    c->eip = 0x5030e9u; recomp_jump(c, 0x5030eeu); return;
}
__attribute__((noinline)) void fn_005030ee(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 005030ee MOV AL,byte ptr [0xadb894] */
    {   /* 005030f3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5030f5u; recomp_jump(c, 0x503116u); return; }  /* 005030f5 JE 0x503116 */
    c->eip = 0x5030f5u; recomp_jump(c, 0x5030f7u); return;
}
__attribute__((noinline)) void fn_005030f7(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[4] + 0x8u)));  /* 005030f7 FLD float ptr [ESP + 0x8] */
    {   /* 005030fb SUB ESP,0x8 */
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
    c->r[1] = c->r[7];  /* 005030fe MOV ECX,EDI */
    {   /* 00503100 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 00503103 CALL 0x4cff70 */
        c->r[4] -= 4; wr32(c->r[4], 0x503108u);
        recomp_call(c, 0x4cff70u);
    }
    c->eip = 0x503103u; recomp_jump(c, 0x503108u); return;
}
__attribute__((noinline)) void fn_00503108(X86 *RECOMP_CTX c) {
    {   /* 00503108 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00503109 PUSH 0xa07a4c */
        uint32_t v_ = 0xa07a4cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050310e CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x503113u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x50310eu; recomp_jump(c, 0x503113u); return;
}
__attribute__((noinline)) void fn_00503113(X86 *RECOMP_CTX c) {
    {   /* 00503113 ADD ESP,0x10 */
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
    c->eip = 0x503113u; recomp_jump(c, 0x503116u); return;
}
__attribute__((noinline)) void fn_00503116(X86 *RECOMP_CTX c) {
    {   /* 00503116 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00503117 MOV AL,0x1 */
    {   /* 00503119 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0050311a ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0050311d RET */
}
__attribute__((noinline)) void fn_005033b0(X86 *RECOMP_CTX c) {
    {   /* 005033b0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005033b1 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 005033b5 MOV EDX,dword ptr [ESP + 0x18] */
    {   /* 005033b9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 005033ba MOV ESI,dword ptr [ESP + 0x14] */
    c->r[0] = (c->r[4] + 0x4u);  /* 005033be LEA EAX,dword ptr [ESP + 0x4] */
    {   /* 005033c2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005033c3 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005033c7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x30u));  /* 005033c8 MOV ECX,dword ptr [ESP + 0x30] */
    {   /* 005033cc PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x1cu));  /* 005033cd MOV EDX,dword ptr [ESP + 0x1c] */
    {   /* 005033d1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 005033d2 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005033d6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005033d7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005033d8 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005033d9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x24u), (uint32_t)(0x0u));  /* 005033da MOV dword ptr [ESP + 0x24],0x0 */
    {   /* 005033e2 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5033e7u);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5033e2u; recomp_jump(c, 0x5033e7u); return;
}
__attribute__((noinline)) void fn_005033e7(X86 *RECOMP_CTX c) {
    {   /* 005033e7 ADD ESP,0x20 */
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
    {   /* 005033ea TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5033ecu; recomp_jump(c, 0x5033f1u); return; }  /* 005033ec JNE 0x5033f1 */
    c->eip = 0x5033ecu; recomp_jump(c, 0x5033eeu); return;
}
__attribute__((noinline)) void fn_005033ee(X86 *RECOMP_CTX c) {
    {   /* 005033ee POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 005033ef POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005033f0 RET */
}
__attribute__((noinline)) void fn_005033f1(X86 *RECOMP_CTX c) {
    {   /* 005033f1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005033f3 PUSH 0xaaf75c */
        uint32_t v_ = 0xaaf75cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005033f8 PUSH 0xaaf740 */
        uint32_t v_ = 0xaaf740u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005033fd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005033ff PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 00503400 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x503405u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x503400u; recomp_jump(c, 0x503405u); return;
}
__attribute__((noinline)) void fn_00503405(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 00503405 MOV ESI,EAX */
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 00503407 MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 0050340b ADD ESP,0x14 */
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
    {   /* 0050340e TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x503410u; recomp_jump(c, 0x503432u); return; }  /* 00503410 JE 0x503432 */
    c->eip = 0x503410u; recomp_jump(c, 0x503412u); return;
}
__attribute__((noinline)) void fn_00503412(X86 *RECOMP_CTX c) {
    {   /* 00503412 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x503414u; recomp_jump(c, 0x503432u); return; }  /* 00503414 JE 0x503432 */
    c->eip = 0x503414u; recomp_jump(c, 0x503416u); return;
}
__attribute__((noinline)) void fn_00503416(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 00503416 MOV EDX,dword ptr [ESI] */
    {   /* 00503418 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32(c->r[0]);  /* 00503419 MOV EDI,dword ptr [EAX] */
    {   /* 0050341b PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0050341d MOV ECX,ESI */
    {   /* 0050341f CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x503425u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50341fu; recomp_jump(c, 0x503425u); return;
}
__attribute__((noinline)) void fn_00503425(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 00503425 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 00503429 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050342a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050342b CALL dword ptr [EDI + 0x248] */
        uint32_t t_ = rd32((c->r[7] + 0x248u));
        c->r[4] -= 4; wr32(c->r[4], 0x503431u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x50342bu; recomp_jump(c, 0x503431u); return;
}
__attribute__((noinline)) void fn_00503431(X86 *RECOMP_CTX c) {
    {   /* 00503431 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x503431u; recomp_jump(c, 0x503432u); return;
}
__attribute__((noinline)) void fn_00503432(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00503432 MOV AL,0x1 */
    {   /* 00503434 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 00503435 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00503436 RET */
}
__attribute__((noinline)) void fn_00503580(X86 *RECOMP_CTX c) {
    {   /* 00503580 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 00503581 MOV ECX,dword ptr [ESP + 0x1c] */
    c->r[2] = rd32((c->r[4] + 0x18u));  /* 00503585 MOV EDX,dword ptr [ESP + 0x18] */
    c->r[0] = c->r[4];  /* 00503589 LEA EAX,dword ptr [ESP] */
    {   /* 0050358c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x18u));  /* 0050358d MOV EAX,dword ptr [ESP + 0x18] */
    {   /* 00503591 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 00503592 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 00503596 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = rd32((c->r[4] + 0x30u));  /* 00503597 MOV EDX,dword ptr [ESP + 0x30] */
    {   /* 0050359b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 0050359c MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 005035a0 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 005035a1 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 005035a5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005035a6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005035a7 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005035a8 CALL 0x4f13f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5035adu);
        recomp_call(c, 0x4f13f0u);
    }
    c->eip = 0x5035a8u; recomp_jump(c, 0x5035adu); return;
}
__attribute__((noinline)) void fn_005035ad(X86 *RECOMP_CTX c) {
    {   /* 005035ad ADD ESP,0x20 */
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
    {   /* 005035b0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x5035b2u; recomp_jump(c, 0x5035b6u); return; }  /* 005035b2 JNE 0x5035b6 */
    c->eip = 0x5035b2u; recomp_jump(c, 0x5035b4u); return;
}
__attribute__((noinline)) void fn_005035b4(X86 *RECOMP_CTX c) {
    {   /* 005035b4 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005035b5 RET */
}
__attribute__((noinline)) void fn_005035b6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[4]);  /* 005035b6 MOV EDX,dword ptr [ESP] */
    {   /* 005035b9 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 005035bb CMP EDX,ECX */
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
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005035bd MOV AL,0x1 */
    if (c->eflags_zf) { c->eip = 0x5035bfu; recomp_jump(c, 0x5035cdu); return; }  /* 005035bf JE 0x5035cd */
    c->eip = 0x5035bfu; recomp_jump(c, 0x5035c1u); return;
}
__attribute__((noinline)) void fn_005035c1(X86 *RECOMP_CTX c) {
    wr8(0xad51cau, (uint8_t)((uint8_t)c->r[0]));  /* 005035c1 MOV byte ptr [0xad51ca],AL */
    wr8(0xb48498u, (uint8_t)((uint8_t)c->r[0]));  /* 005035c6 MOV byte ptr [0xb48498],AL */
    {   /* 005035cb POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005035cc RET */
}
__attribute__((noinline)) void fn_005035cd(X86 *RECOMP_CTX c) {
    wr8(0xad51cau, (uint8_t)((uint8_t)c->r[1]));  /* 005035cd MOV byte ptr [0xad51ca],CL */
    wr8(0xb48498u, (uint8_t)((uint8_t)c->r[1]));  /* 005035d3 MOV byte ptr [0xb48498],CL */
    {   /* 005035d9 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005035da RET */
}
__attribute__((noinline)) void fn_005035e0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005035e0 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 005035e4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 005035e5 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 005035e9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005035ea PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005035ec PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005035ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005035ef CALL 0x4ee2d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x5035f4u);
        recomp_call(c, 0x4ee2d0u);
    }
    c->eip = 0x5035efu; recomp_jump(c, 0x5035f4u); return;
}
__attribute__((noinline)) void fn_005035f4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 005035f4 MOV AL,byte ptr [0xadb894] */
    {   /* 005035f9 ADD ESP,0x10 */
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
    {   /* 005035fc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5035feu; recomp_jump(c, 0x503615u); return; }  /* 005035fe JE 0x503615 */
    c->eip = 0x5035feu; recomp_jump(c, 0x503600u); return;
}
__attribute__((noinline)) void fn_00503600(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 00503600 FLD double ptr [ESI] */
    {   /* 00503602 SUB ESP,0x8 */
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
    {   /* 00503605 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 00503608 PUSH 0xa08dac */
        uint32_t v_ = 0xa08dacu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050360d CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x503612u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x50360du; recomp_jump(c, 0x503612u); return;
}
__attribute__((noinline)) void fn_00503612(X86 *RECOMP_CTX c) {
    {   /* 00503612 ADD ESP,0xc */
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
    c->eip = 0x503612u; recomp_jump(c, 0x503615u); return;
}
__attribute__((noinline)) void fn_00503615(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00503615 MOV AL,0x1 */
    {   /* 00503617 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00503618 RET */
}
__attribute__((noinline)) void fn_00503620(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00503620 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00503624 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 00503625 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 00503629 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050362a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050362c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050362e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050362f CALL 0x4ee310 */
        c->r[4] -= 4; wr32(c->r[4], 0x503634u);
        recomp_call(c, 0x4ee310u);
    }
    c->eip = 0x50362fu; recomp_jump(c, 0x503634u); return;
}
__attribute__((noinline)) void fn_00503634(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00503634 MOV AL,byte ptr [0xadb894] */
    {   /* 00503639 ADD ESP,0x10 */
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
    {   /* 0050363c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50363eu; recomp_jump(c, 0x503655u); return; }  /* 0050363e JE 0x503655 */
    c->eip = 0x50363eu; recomp_jump(c, 0x503640u); return;
}
__attribute__((noinline)) void fn_00503640(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 00503640 FLD double ptr [ESI] */
    {   /* 00503642 SUB ESP,0x8 */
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
    {   /* 00503645 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 00503648 PUSH 0xa08dc4 */
        uint32_t v_ = 0xa08dc4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050364d CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x503652u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x50364du; recomp_jump(c, 0x503652u); return;
}
__attribute__((noinline)) void fn_00503652(X86 *RECOMP_CTX c) {
    {   /* 00503652 ADD ESP,0xc */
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
    c->eip = 0x503652u; recomp_jump(c, 0x503655u); return;
}
__attribute__((noinline)) void fn_00503655(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00503655 MOV AL,0x1 */
    {   /* 00503657 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00503658 RET */
}
__attribute__((noinline)) void fn_00503660(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 00503660 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 00503664 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 00503665 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 00503669 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050366a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050366c PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050366e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050366f CALL 0x4ee340 */
        c->r[4] -= 4; wr32(c->r[4], 0x503674u);
        recomp_call(c, 0x4ee340u);
    }
    c->eip = 0x50366fu; recomp_jump(c, 0x503674u); return;
}
__attribute__((noinline)) void fn_00503674(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 00503674 MOV AL,byte ptr [0xadb894] */
    {   /* 00503679 ADD ESP,0x10 */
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
    {   /* 0050367c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x50367eu; recomp_jump(c, 0x503695u); return; }  /* 0050367e JE 0x503695 */
    c->eip = 0x50367eu; recomp_jump(c, 0x503680u); return;
}
__attribute__((noinline)) void fn_00503680(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 00503680 FLD double ptr [ESI] */
    {   /* 00503682 SUB ESP,0x8 */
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
    {   /* 00503685 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 00503688 PUSH 0xa08dd8 */
        uint32_t v_ = 0xa08dd8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0050368d CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x503692u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x50368du; recomp_jump(c, 0x503692u); return;
}
__attribute__((noinline)) void fn_00503692(X86 *RECOMP_CTX c) {
    {   /* 00503692 ADD ESP,0xc */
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
    c->eip = 0x503692u; recomp_jump(c, 0x503695u); return;
}
__attribute__((noinline)) void fn_00503695(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 00503695 MOV AL,0x1 */
    {   /* 00503697 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 00503698 RET */
}
__attribute__((noinline)) void fn_005036a0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 005036a0 MOV EAX,dword ptr [ESP + 0xc] */
    {   /* 005036a4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x20u));  /* 005036a5 MOV ESI,dword ptr [ESP + 0x20] */
    {   /* 005036a9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005036aa PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005036ac PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005036ae PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005036af CALL 0x4ee370 */
        c->r[4] -= 4; wr32(c->r[4], 0x5036b4u);
        recomp_call(c, 0x4ee370u);
    }
    c->eip = 0x5036afu; recomp_jump(c, 0x5036b4u); return;
}
__attribute__((noinline)) void fn_005036b4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xadb894u)) & 0xffu);  /* 005036b4 MOV AL,byte ptr [0xadb894] */
    {   /* 005036b9 ADD ESP,0x10 */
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
    {   /* 005036bc TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x5036beu; recomp_jump(c, 0x5036d5u); return; }  /* 005036be JE 0x5036d5 */
    c->eip = 0x5036beu; recomp_jump(c, 0x5036c0u); return;
}
__attribute__((noinline)) void fn_005036c0(X86 *RECOMP_CTX c) {
    fpush(c, rdf64(c->r[6]));  /* 005036c0 FLD double ptr [ESI] */
    {   /* 005036c2 SUB ESP,0x8 */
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
    {   /* 005036c5 FSTP double ptr [ESP] */
        wrf64(c->r[4], ST(c, 0));
        fdrop(c);
    }
    {   /* 005036c8 PUSH 0xa08e00 */
        uint32_t v_ = 0xa08e00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 005036cd CALL 0x56cf70 */
        c->r[4] -= 4; wr32(c->r[4], 0x5036d2u);
        recomp_call(c, 0x56cf70u);
    }
    c->eip = 0x5036cdu; recomp_jump(c, 0x5036d2u); return;
}
__attribute__((noinline)) void fn_005036d2(X86 *RECOMP_CTX c) {
    {   /* 005036d2 ADD ESP,0xc */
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
    c->eip = 0x5036d2u; recomp_jump(c, 0x5036d5u); return;
}
__attribute__((noinline)) void fn_005036d5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 005036d5 MOV AL,0x1 */
    {   /* 005036d7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 005036d8 RET */
}
bool unit_00500001(X86* c, uint32_t va) {
    switch (va) {
    case 0x500001: fn_00500001(c); return true;
    case 0x500013: fn_00500013(c); return true;
    case 0x500020: fn_00500020(c); return true;
    case 0x500057: fn_00500057(c); return true;
    case 0x50005e: fn_0050005e(c); return true;
    case 0x500061: fn_00500061(c); return true;
    case 0x500073: fn_00500073(c); return true;
    case 0x500080: fn_00500080(c); return true;
    case 0x500094: fn_00500094(c); return true;
    case 0x50009b: fn_0050009b(c); return true;
    case 0x50009d: fn_0050009d(c); return true;
    case 0x5000a6: fn_005000a6(c); return true;
    case 0x5000b8: fn_005000b8(c); return true;
    case 0x5000bb: fn_005000bb(c); return true;
    case 0x5000c0: fn_005000c0(c); return true;
    case 0x5000f9: fn_005000f9(c); return true;
    case 0x500100: fn_00500100(c); return true;
    case 0x500105: fn_00500105(c); return true;
    case 0x50010d: fn_0050010d(c); return true;
    case 0x500116: fn_00500116(c); return true;
    case 0x500126: fn_00500126(c); return true;
    case 0x50012b: fn_0050012b(c); return true;
    case 0x50012d: fn_0050012d(c); return true;
    case 0x500132: fn_00500132(c); return true;
    case 0x50013d: fn_0050013d(c); return true;
    case 0x50014b: fn_0050014b(c); return true;
    case 0x500155: fn_00500155(c); return true;
    case 0x50015c: fn_0050015c(c); return true;
    case 0x500162: fn_00500162(c); return true;
    case 0x500170: fn_00500170(c); return true;
    case 0x50017e: fn_0050017e(c); return true;
    case 0x500183: fn_00500183(c); return true;
    case 0x500185: fn_00500185(c); return true;
    case 0x50018a: fn_0050018a(c); return true;
    case 0x500196: fn_00500196(c); return true;
    case 0x50019f: fn_0050019f(c); return true;
    case 0x5001a3: fn_005001a3(c); return true;
    case 0x5001a7: fn_005001a7(c); return true;
    case 0x5001b3: fn_005001b3(c); return true;
    case 0x5001b5: fn_005001b5(c); return true;
    case 0x5001b9: fn_005001b9(c); return true;
    case 0x5001c5: fn_005001c5(c); return true;
    case 0x5001c7: fn_005001c7(c); return true;
    case 0x5001d0: fn_005001d0(c); return true;
    case 0x5001df: fn_005001df(c); return true;
    case 0x5001e2: fn_005001e2(c); return true;
    case 0x5001f0: fn_005001f0(c); return true;
    case 0x500227: fn_00500227(c); return true;
    case 0x50022e: fn_0050022e(c); return true;
    case 0x500231: fn_00500231(c); return true;
    case 0x500235: fn_00500235(c); return true;
    case 0x50023f: fn_0050023f(c); return true;
    case 0x500244: fn_00500244(c); return true;
    case 0x500249: fn_00500249(c); return true;
    case 0x500258: fn_00500258(c); return true;
    case 0x500264: fn_00500264(c); return true;
    case 0x50026c: fn_0050026c(c); return true;
    case 0x500271: fn_00500271(c); return true;
    case 0x500276: fn_00500276(c); return true;
    case 0x50027b: fn_0050027b(c); return true;
    case 0x50028a: fn_0050028a(c); return true;
    case 0x500296: fn_00500296(c); return true;
    case 0x50029e: fn_0050029e(c); return true;
    case 0x5002b0: fn_005002b0(c); return true;
    case 0x5002ba: fn_005002ba(c); return true;
    case 0x5002c0: fn_005002c0(c); return true;
    case 0x5002c9: fn_005002c9(c); return true;
    case 0x5002cd: fn_005002cd(c); return true;
    case 0x5002d8: fn_005002d8(c); return true;
    case 0x5002da: fn_005002da(c); return true;
    case 0x5002e0: fn_005002e0(c); return true;
    case 0x5002e4: fn_005002e4(c); return true;
    case 0x5002f0: fn_005002f0(c); return true;
    case 0x5002f9: fn_005002f9(c); return true;
    case 0x5002fe: fn_005002fe(c); return true;
    case 0x500310: fn_00500310(c); return true;
    case 0x500319: fn_00500319(c); return true;
    case 0x50031e: fn_0050031e(c); return true;
    case 0x500330: fn_00500330(c); return true;
    case 0x500339: fn_00500339(c); return true;
    case 0x50033e: fn_0050033e(c); return true;
    case 0x500350: fn_00500350(c); return true;
    case 0x500359: fn_00500359(c); return true;
    case 0x50035e: fn_0050035e(c); return true;
    case 0x500370: fn_00500370(c); return true;
    case 0x5003a7: fn_005003a7(c); return true;
    case 0x5003ae: fn_005003ae(c); return true;
    case 0x5003b1: fn_005003b1(c); return true;
    case 0x5003c3: fn_005003c3(c); return true;
    case 0x5003d0: fn_005003d0(c); return true;
    case 0x5003e3: fn_005003e3(c); return true;
    case 0x5003f0: fn_005003f0(c); return true;
    case 0x500403: fn_00500403(c); return true;
    case 0x500410: fn_00500410(c); return true;
    case 0x500447: fn_00500447(c); return true;
    case 0x50044e: fn_0050044e(c); return true;
    case 0x500451: fn_00500451(c); return true;
    case 0x500455: fn_00500455(c); return true;
    case 0x50046a: fn_0050046a(c); return true;
    case 0x500477: fn_00500477(c); return true;
    case 0x50047c: fn_0050047c(c); return true;
    case 0x500480: fn_00500480(c); return true;
    case 0x500494: fn_00500494(c); return true;
    case 0x50049f: fn_0050049f(c); return true;
    case 0x5004aa: fn_005004aa(c); return true;
    case 0x5004b8: fn_005004b8(c); return true;
    case 0x5004b9: fn_005004b9(c); return true;
    case 0x5004ba: fn_005004ba(c); return true;
    case 0x5004c0: fn_005004c0(c); return true;
    case 0x5004d3: fn_005004d3(c); return true;
    case 0x5004e0: fn_005004e0(c); return true;
    case 0x500517: fn_00500517(c); return true;
    case 0x50051e: fn_0050051e(c); return true;
    case 0x500521: fn_00500521(c); return true;
    case 0x500533: fn_00500533(c); return true;
    case 0x500540: fn_00500540(c); return true;
    case 0x500553: fn_00500553(c); return true;
    case 0x500560: fn_00500560(c); return true;
    case 0x500573: fn_00500573(c); return true;
    case 0x500580: fn_00500580(c); return true;
    case 0x5005b7: fn_005005b7(c); return true;
    case 0x5005be: fn_005005be(c); return true;
    case 0x5005c1: fn_005005c1(c); return true;
    case 0x5005d5: fn_005005d5(c); return true;
    case 0x5005dc: fn_005005dc(c); return true;
    case 0x5005ed: fn_005005ed(c); return true;
    case 0x5005f6: fn_005005f6(c); return true;
    case 0x500605: fn_00500605(c); return true;
    case 0x500608: fn_00500608(c); return true;
    case 0x500610: fn_00500610(c); return true;
    case 0x500647: fn_00500647(c); return true;
    case 0x50064e: fn_0050064e(c); return true;
    case 0x500651: fn_00500651(c); return true;
    case 0x500655: fn_00500655(c); return true;
    case 0x500669: fn_00500669(c); return true;
    case 0x500670: fn_00500670(c); return true;
    case 0x500678: fn_00500678(c); return true;
    case 0x500690: fn_00500690(c); return true;
    case 0x500696: fn_00500696(c); return true;
    case 0x50069d: fn_0050069d(c); return true;
    case 0x5006b0: fn_005006b0(c); return true;
    case 0x5006c0: fn_005006c0(c); return true;
    case 0x5006f7: fn_005006f7(c); return true;
    case 0x5006fe: fn_005006fe(c); return true;
    case 0x500701: fn_00500701(c); return true;
    case 0x500705: fn_00500705(c); return true;
    case 0x500719: fn_00500719(c); return true;
    case 0x500722: fn_00500722(c); return true;
    case 0x50072c: fn_0050072c(c); return true;
    case 0x500733: fn_00500733(c); return true;
    case 0x50073a: fn_0050073a(c); return true;
    case 0x50073f: fn_0050073f(c); return true;
    case 0x500746: fn_00500746(c); return true;
    case 0x500750: fn_00500750(c); return true;
    case 0x500763: fn_00500763(c); return true;
    case 0x500770: fn_00500770(c); return true;
    case 0x5007a7: fn_005007a7(c); return true;
    case 0x5007ae: fn_005007ae(c); return true;
    case 0x5007b1: fn_005007b1(c); return true;
    case 0x5007b5: fn_005007b5(c); return true;
    case 0x5007c9: fn_005007c9(c); return true;
    case 0x5007d2: fn_005007d2(c); return true;
    case 0x5007dc: fn_005007dc(c); return true;
    case 0x5007e3: fn_005007e3(c); return true;
    case 0x5007ea: fn_005007ea(c); return true;
    case 0x5007ef: fn_005007ef(c); return true;
    case 0x5007f6: fn_005007f6(c); return true;
    case 0x500800: fn_00500800(c); return true;
    case 0x500813: fn_00500813(c); return true;
    case 0x500820: fn_00500820(c); return true;
    case 0x500861: fn_00500861(c); return true;
    case 0x500868: fn_00500868(c); return true;
    case 0x50086e: fn_0050086e(c); return true;
    case 0x50087a: fn_0050087a(c); return true;
    case 0x500882: fn_00500882(c); return true;
    case 0x500894: fn_00500894(c); return true;
    case 0x5008a1: fn_005008a1(c); return true;
    case 0x5008aa: fn_005008aa(c); return true;
    case 0x5008b5: fn_005008b5(c); return true;
    case 0x5008bb: fn_005008bb(c); return true;
    case 0x5008c3: fn_005008c3(c); return true;
    case 0x5008cb: fn_005008cb(c); return true;
    case 0x5008e2: fn_005008e2(c); return true;
    case 0x5008e8: fn_005008e8(c); return true;
    case 0x5008f1: fn_005008f1(c); return true;
    case 0x5008fc: fn_005008fc(c); return true;
    case 0x500904: fn_00500904(c); return true;
    case 0x500910: fn_00500910(c); return true;
    case 0x500916: fn_00500916(c); return true;
    case 0x50091f: fn_0050091f(c); return true;
    case 0x50092b: fn_0050092b(c); return true;
    case 0x500937: fn_00500937(c); return true;
    case 0x50094e: fn_0050094e(c); return true;
    case 0x50094f: fn_0050094f(c); return true;
    case 0x500960: fn_00500960(c); return true;
    case 0x5009a6: fn_005009a6(c); return true;
    case 0x5009ad: fn_005009ad(c); return true;
    case 0x5009b2: fn_005009b2(c); return true;
    case 0x5009ba: fn_005009ba(c); return true;
    case 0x5009be: fn_005009be(c); return true;
    case 0x5009d2: fn_005009d2(c); return true;
    case 0x5009d9: fn_005009d9(c); return true;
    case 0x5009e0: fn_005009e0(c); return true;
    case 0x5009ea: fn_005009ea(c); return true;
    case 0x5009ee: fn_005009ee(c); return true;
    case 0x500a02: fn_00500a02(c); return true;
    case 0x500a10: fn_00500a10(c); return true;
    case 0x500a45: fn_00500a45(c); return true;
    case 0x500a4c: fn_00500a4c(c); return true;
    case 0x500a4e: fn_00500a4e(c); return true;
    case 0x500a5c: fn_00500a5c(c); return true;
    case 0x500a74: fn_00500a74(c); return true;
    case 0x500a82: fn_00500a82(c); return true;
    case 0x500a8d: fn_00500a8d(c); return true;
    case 0x500a90: fn_00500a90(c); return true;
    case 0x500aa0: fn_00500aa0(c); return true;
    case 0x500ad5: fn_00500ad5(c); return true;
    case 0x500adc: fn_00500adc(c); return true;
    case 0x500ade: fn_00500ade(c); return true;
    case 0x500af5: fn_00500af5(c); return true;
    case 0x500b03: fn_00500b03(c); return true;
    case 0x500b0e: fn_00500b0e(c); return true;
    case 0x500b11: fn_00500b11(c); return true;
    case 0x500b20: fn_00500b20(c); return true;
    case 0x500b33: fn_00500b33(c); return true;
    case 0x500b40: fn_00500b40(c); return true;
    case 0x500b75: fn_00500b75(c); return true;
    case 0x500b7c: fn_00500b7c(c); return true;
    case 0x500b7e: fn_00500b7e(c); return true;
    case 0x500b9f: fn_00500b9f(c); return true;
    case 0x500bad: fn_00500bad(c); return true;
    case 0x500bb8: fn_00500bb8(c); return true;
    case 0x500bbb: fn_00500bbb(c); return true;
    case 0x500bc0: fn_00500bc0(c); return true;
    case 0x500bf5: fn_00500bf5(c); return true;
    case 0x500bfc: fn_00500bfc(c); return true;
    case 0x500bfe: fn_00500bfe(c); return true;
    case 0x500c0c: fn_00500c0c(c); return true;
    case 0x500c2f: fn_00500c2f(c); return true;
    case 0x500c3d: fn_00500c3d(c); return true;
    case 0x500c48: fn_00500c48(c); return true;
    case 0x500c4b: fn_00500c4b(c); return true;
    case 0x500c50: fn_00500c50(c); return true;
    case 0x500c63: fn_00500c63(c); return true;
    case 0x500c70: fn_00500c70(c); return true;
    case 0x500c83: fn_00500c83(c); return true;
    case 0x500c90: fn_00500c90(c); return true;
    case 0x500cb3: fn_00500cb3(c); return true;
    case 0x500cbc: fn_00500cbc(c); return true;
    case 0x500ce5: fn_00500ce5(c); return true;
    case 0x500cec: fn_00500cec(c); return true;
    case 0x500cf0: fn_00500cf0(c); return true;
    case 0x500cf9: fn_00500cf9(c); return true;
    case 0x500d00: fn_00500d00(c); return true;
    case 0x500d0b: fn_00500d0b(c); return true;
    case 0x500d0e: fn_00500d0e(c); return true;
    case 0x500d20: fn_00500d20(c); return true;
    case 0x500d43: fn_00500d43(c); return true;
    case 0x500d4e: fn_00500d4e(c); return true;
    case 0x500d66: fn_00500d66(c); return true;
    case 0x500d6c: fn_00500d6c(c); return true;
    case 0x500d75: fn_00500d75(c); return true;
    case 0x500d9e: fn_00500d9e(c); return true;
    case 0x500da5: fn_00500da5(c); return true;
    case 0x500da9: fn_00500da9(c); return true;
    case 0x500db6: fn_00500db6(c); return true;
    case 0x500dbf: fn_00500dbf(c); return true;
    case 0x500dce: fn_00500dce(c); return true;
    case 0x500dd1: fn_00500dd1(c); return true;
    case 0x500de0: fn_00500de0(c); return true;
    case 0x500df3: fn_00500df3(c); return true;
    case 0x500e00: fn_00500e00(c); return true;
    case 0x500e23: fn_00500e23(c); return true;
    case 0x500e2c: fn_00500e2c(c); return true;
    case 0x500e55: fn_00500e55(c); return true;
    case 0x500e5c: fn_00500e5c(c); return true;
    case 0x500e60: fn_00500e60(c); return true;
    case 0x500e6f: fn_00500e6f(c); return true;
    case 0x500e7b: fn_00500e7b(c); return true;
    case 0x500e84: fn_00500e84(c); return true;
    case 0x500e8b: fn_00500e8b(c); return true;
    case 0x500e96: fn_00500e96(c); return true;
    case 0x500e99: fn_00500e99(c); return true;
    case 0x500ea0: fn_00500ea0(c); return true;
    case 0x500ed2: fn_00500ed2(c); return true;
    case 0x500edf: fn_00500edf(c); return true;
    case 0x500ee7: fn_00500ee7(c); return true;
    case 0x500f21: fn_00500f21(c); return true;
    case 0x500f28: fn_00500f28(c); return true;
    case 0x500f30: fn_00500f30(c); return true;
    case 0x500f3f: fn_00500f3f(c); return true;
    case 0x500f4a: fn_00500f4a(c); return true;
    case 0x500f5b: fn_00500f5b(c); return true;
    case 0x500f64: fn_00500f64(c); return true;
    case 0x500f70: fn_00500f70(c); return true;
    case 0x500f79: fn_00500f79(c); return true;
    case 0x500f86: fn_00500f86(c); return true;
    case 0x500f97: fn_00500f97(c); return true;
    case 0x500fa0: fn_00500fa0(c); return true;
    case 0x500fa9: fn_00500fa9(c); return true;
    case 0x500fb6: fn_00500fb6(c); return true;
    case 0x500fc7: fn_00500fc7(c); return true;
    case 0x500fd0: fn_00500fd0(c); return true;
    case 0x500fd7: fn_00500fd7(c); return true;
    case 0x500fe2: fn_00500fe2(c); return true;
    case 0x500fe6: fn_00500fe6(c); return true;
    case 0x500feb: fn_00500feb(c); return true;
    case 0x500fed: fn_00500fed(c); return true;
    case 0x500ff4: fn_00500ff4(c); return true;
    case 0x500ffd: fn_00500ffd(c); return true;
    case 0x501001: fn_00501001(c); return true;
    case 0x50100a: fn_0050100a(c); return true;
    case 0x501011: fn_00501011(c); return true;
    case 0x501018: fn_00501018(c); return true;
    case 0x50102c: fn_0050102c(c); return true;
    case 0x501042: fn_00501042(c); return true;
    case 0x501049: fn_00501049(c); return true;
    case 0x501059: fn_00501059(c); return true;
    case 0x50105b: fn_0050105b(c); return true;
    case 0x50105f: fn_0050105f(c); return true;
    case 0x50106d: fn_0050106d(c); return true;
    case 0x501074: fn_00501074(c); return true;
    case 0x501078: fn_00501078(c); return true;
    case 0x501090: fn_00501090(c); return true;
    case 0x501096: fn_00501096(c); return true;
    case 0x50109d: fn_0050109d(c); return true;
    case 0x5010a6: fn_005010a6(c); return true;
    case 0x5010b0: fn_005010b0(c); return true;
    case 0x5010c9: fn_005010c9(c); return true;
    case 0x5010d2: fn_005010d2(c); return true;
    case 0x5010d9: fn_005010d9(c); return true;
    case 0x5010dd: fn_005010dd(c); return true;
    case 0x5010e4: fn_005010e4(c); return true;
    case 0x5010fd: fn_005010fd(c); return true;
    case 0x50110d: fn_0050110d(c); return true;
    case 0x501114: fn_00501114(c); return true;
    case 0x501116: fn_00501116(c); return true;
    case 0x501120: fn_00501120(c); return true;
    case 0x501133: fn_00501133(c); return true;
    case 0x501140: fn_00501140(c); return true;
    case 0x501153: fn_00501153(c); return true;
    case 0x501160: fn_00501160(c); return true;
    case 0x501173: fn_00501173(c); return true;
    case 0x501180: fn_00501180(c); return true;
    case 0x501193: fn_00501193(c); return true;
    case 0x5011a0: fn_005011a0(c); return true;
    case 0x501204: fn_00501204(c); return true;
    case 0x50120b: fn_0050120b(c); return true;
    case 0x501218: fn_00501218(c); return true;
    case 0x50121f: fn_0050121f(c); return true;
    case 0x50122c: fn_0050122c(c); return true;
    case 0x50123b: fn_0050123b(c); return true;
    case 0x501245: fn_00501245(c); return true;
    case 0x501256: fn_00501256(c); return true;
    case 0x501272: fn_00501272(c); return true;
    case 0x501281: fn_00501281(c); return true;
    case 0x501291: fn_00501291(c); return true;
    case 0x5012ad: fn_005012ad(c); return true;
    case 0x5012bc: fn_005012bc(c); return true;
    case 0x5012ca: fn_005012ca(c); return true;
    case 0x5012d9: fn_005012d9(c); return true;
    case 0x5012fc: fn_005012fc(c); return true;
    case 0x50130b: fn_0050130b(c); return true;
    case 0x50131a: fn_0050131a(c); return true;
    case 0x501321: fn_00501321(c); return true;
    case 0x501325: fn_00501325(c); return true;
    case 0x501330: fn_00501330(c); return true;
    case 0x50133a: fn_0050133a(c); return true;
    case 0x501346: fn_00501346(c); return true;
    case 0x50134d: fn_0050134d(c); return true;
    case 0x501360: fn_00501360(c); return true;
    case 0x501366: fn_00501366(c); return true;
    case 0x50136b: fn_0050136b(c); return true;
    case 0x50137f: fn_0050137f(c); return true;
    case 0x501388: fn_00501388(c); return true;
    case 0x50138f: fn_0050138f(c); return true;
    case 0x501397: fn_00501397(c); return true;
    case 0x5013b1: fn_005013b1(c); return true;
    case 0x5013c2: fn_005013c2(c); return true;
    case 0x5013d5: fn_005013d5(c); return true;
    case 0x5013e5: fn_005013e5(c); return true;
    case 0x5013f6: fn_005013f6(c); return true;
    case 0x501401: fn_00501401(c); return true;
    case 0x501405: fn_00501405(c); return true;
    case 0x50140c: fn_0050140c(c); return true;
    case 0x501412: fn_00501412(c); return true;
    case 0x501415: fn_00501415(c); return true;
    case 0x501427: fn_00501427(c); return true;
    case 0x50143a: fn_0050143a(c); return true;
    case 0x50144b: fn_0050144b(c); return true;
    case 0x50145b: fn_0050145b(c); return true;
    case 0x50146c: fn_0050146c(c); return true;
    case 0x501477: fn_00501477(c); return true;
    case 0x50147b: fn_0050147b(c); return true;
    case 0x501482: fn_00501482(c); return true;
    case 0x501488: fn_00501488(c); return true;
    case 0x50148b: fn_0050148b(c); return true;
    case 0x50149e: fn_0050149e(c); return true;
    case 0x5014a1: fn_005014a1(c); return true;
    case 0x5014ab: fn_005014ab(c); return true;
    case 0x5014c0: fn_005014c0(c); return true;
    case 0x5014c6: fn_005014c6(c); return true;
    case 0x5014d1: fn_005014d1(c); return true;
    case 0x5014d6: fn_005014d6(c); return true;
    case 0x5014db: fn_005014db(c); return true;
    case 0x5014e8: fn_005014e8(c); return true;
    case 0x5014f1: fn_005014f1(c); return true;
    case 0x501501: fn_00501501(c); return true;
    case 0x50150e: fn_0050150e(c); return true;
    case 0x501517: fn_00501517(c); return true;
    case 0x501526: fn_00501526(c); return true;
    case 0x50152b: fn_0050152b(c); return true;
    case 0x50152d: fn_0050152d(c); return true;
    case 0x50153d: fn_0050153d(c); return true;
    case 0x501550: fn_00501550(c); return true;
    case 0x501595: fn_00501595(c); return true;
    case 0x50159c: fn_0050159c(c); return true;
    case 0x5015a0: fn_005015a0(c); return true;
    case 0x5015a7: fn_005015a7(c); return true;
    case 0x5015ac: fn_005015ac(c); return true;
    case 0x5015b8: fn_005015b8(c); return true;
    case 0x5015ce: fn_005015ce(c); return true;
    case 0x5015e0: fn_005015e0(c); return true;
    case 0x501615: fn_00501615(c); return true;
    case 0x50161c: fn_0050161c(c); return true;
    case 0x50161e: fn_0050161e(c); return true;
    case 0x501640: fn_00501640(c); return true;
    case 0x501653: fn_00501653(c); return true;
    case 0x501660: fn_00501660(c); return true;
    case 0x5016c0: fn_005016c0(c); return true;
    case 0x5016c7: fn_005016c7(c); return true;
    case 0x5016d3: fn_005016d3(c); return true;
    case 0x5016da: fn_005016da(c); return true;
    case 0x5016e7: fn_005016e7(c); return true;
    case 0x5016ee: fn_005016ee(c); return true;
    case 0x5016f5: fn_005016f5(c); return true;
    case 0x50170e: fn_0050170e(c); return true;
    case 0x501715: fn_00501715(c); return true;
    case 0x50171c: fn_0050171c(c); return true;
    case 0x50173a: fn_0050173a(c); return true;
    case 0x501744: fn_00501744(c); return true;
    case 0x50174b: fn_0050174b(c); return true;
    case 0x501756: fn_00501756(c); return true;
    case 0x50175d: fn_0050175d(c); return true;
    case 0x501764: fn_00501764(c); return true;
    case 0x501773: fn_00501773(c); return true;
    case 0x501780: fn_00501780(c); return true;
    case 0x5017d1: fn_005017d1(c); return true;
    case 0x5017d8: fn_005017d8(c); return true;
    case 0x5017dc: fn_005017dc(c); return true;
    case 0x5017e4: fn_005017e4(c); return true;
    case 0x5017f2: fn_005017f2(c); return true;
    case 0x5017f6: fn_005017f6(c); return true;
    case 0x501803: fn_00501803(c); return true;
    case 0x501810: fn_00501810(c); return true;
    case 0x501854: fn_00501854(c); return true;
    case 0x50185b: fn_0050185b(c); return true;
    case 0x50185f: fn_0050185f(c); return true;
    case 0x501866: fn_00501866(c); return true;
    case 0x501874: fn_00501874(c); return true;
    case 0x501877: fn_00501877(c); return true;
    case 0x50187f: fn_0050187f(c); return true;
    case 0x501885: fn_00501885(c); return true;
    case 0x501890: fn_00501890(c); return true;
    case 0x5018a3: fn_005018a3(c); return true;
    case 0x5018b0: fn_005018b0(c); return true;
    case 0x5018c3: fn_005018c3(c); return true;
    case 0x5018d0: fn_005018d0(c); return true;
    case 0x5018e3: fn_005018e3(c); return true;
    case 0x5018f0: fn_005018f0(c); return true;
    case 0x501903: fn_00501903(c); return true;
    case 0x501910: fn_00501910(c); return true;
    case 0x501947: fn_00501947(c); return true;
    case 0x50194e: fn_0050194e(c); return true;
    case 0x501951: fn_00501951(c); return true;
    case 0x501963: fn_00501963(c); return true;
    case 0x501970: fn_00501970(c); return true;
    case 0x501983: fn_00501983(c); return true;
    case 0x501990: fn_00501990(c); return true;
    case 0x5019b3: fn_005019b3(c); return true;
    case 0x5019de: fn_005019de(c); return true;
    case 0x5019e5: fn_005019e5(c); return true;
    case 0x5019e9: fn_005019e9(c); return true;
    case 0x5019ed: fn_005019ed(c); return true;
    case 0x5019f4: fn_005019f4(c); return true;
    case 0x501a01: fn_00501a01(c); return true;
    case 0x501a0a: fn_00501a0a(c); return true;
    case 0x501a1e: fn_00501a1e(c); return true;
    case 0x501a21: fn_00501a21(c); return true;
    case 0x501a30: fn_00501a30(c); return true;
    case 0x501a8b: fn_00501a8b(c); return true;
    case 0x501a92: fn_00501a92(c); return true;
    case 0x501aa2: fn_00501aa2(c); return true;
    case 0x501aa6: fn_00501aa6(c); return true;
    case 0x501aac: fn_00501aac(c); return true;
    case 0x501ab3: fn_00501ab3(c); return true;
    case 0x501ac1: fn_00501ac1(c); return true;
    case 0x501ac9: fn_00501ac9(c); return true;
    case 0x501ad3: fn_00501ad3(c); return true;
    case 0x501adb: fn_00501adb(c); return true;
    case 0x501ae3: fn_00501ae3(c); return true;
    case 0x501af6: fn_00501af6(c); return true;
    case 0x501b08: fn_00501b08(c); return true;
    case 0x501b0c: fn_00501b0c(c); return true;
    case 0x501b0e: fn_00501b0e(c); return true;
    case 0x501b1d: fn_00501b1d(c); return true;
    case 0x501b21: fn_00501b21(c); return true;
    case 0x501b2c: fn_00501b2c(c); return true;
    case 0x501b39: fn_00501b39(c); return true;
    case 0x501b40: fn_00501b40(c); return true;
    case 0x501b44: fn_00501b44(c); return true;
    case 0x501b4b: fn_00501b4b(c); return true;
    case 0x501b56: fn_00501b56(c); return true;
    case 0x501b6c: fn_00501b6c(c); return true;
    case 0x501b73: fn_00501b73(c); return true;
    case 0x501b7b: fn_00501b7b(c); return true;
    case 0x501b84: fn_00501b84(c); return true;
    case 0x501b8b: fn_00501b8b(c); return true;
    case 0x501b8f: fn_00501b8f(c); return true;
    case 0x501b96: fn_00501b96(c); return true;
    case 0x501ba1: fn_00501ba1(c); return true;
    case 0x501bb7: fn_00501bb7(c); return true;
    case 0x501bbc: fn_00501bbc(c); return true;
    case 0x501bc1: fn_00501bc1(c); return true;
    case 0x501bc4: fn_00501bc4(c); return true;
    case 0x501bc5: fn_00501bc5(c); return true;
    case 0x501be0: fn_00501be0(c); return true;
    case 0x501c26: fn_00501c26(c); return true;
    case 0x501c2d: fn_00501c2d(c); return true;
    case 0x501c32: fn_00501c32(c); return true;
    case 0x501c36: fn_00501c36(c); return true;
    case 0x501c3c: fn_00501c3c(c); return true;
    case 0x501c4c: fn_00501c4c(c); return true;
    case 0x501c53: fn_00501c53(c); return true;
    case 0x501c57: fn_00501c57(c); return true;
    case 0x501c5e: fn_00501c5e(c); return true;
    case 0x501c69: fn_00501c69(c); return true;
    case 0x501c73: fn_00501c73(c); return true;
    case 0x501c7d: fn_00501c7d(c); return true;
    case 0x501c90: fn_00501c90(c); return true;
    case 0x501cc7: fn_00501cc7(c); return true;
    case 0x501cce: fn_00501cce(c); return true;
    case 0x501cd1: fn_00501cd1(c); return true;
    case 0x501cd5: fn_00501cd5(c); return true;
    case 0x501cdb: fn_00501cdb(c); return true;
    case 0x501ce5: fn_00501ce5(c); return true;
    case 0x501ce9: fn_00501ce9(c); return true;
    case 0x501cf0: fn_00501cf0(c); return true;
    case 0x501d01: fn_00501d01(c); return true;
    case 0x501d07: fn_00501d07(c); return true;
    case 0x501d0b: fn_00501d0b(c); return true;
    case 0x501d1b: fn_00501d1b(c); return true;
    case 0x501d22: fn_00501d22(c); return true;
    case 0x501d27: fn_00501d27(c); return true;
    case 0x501d3c: fn_00501d3c(c); return true;
    case 0x501d50: fn_00501d50(c); return true;
    case 0x501d85: fn_00501d85(c); return true;
    case 0x501d8c: fn_00501d8c(c); return true;
    case 0x501d8e: fn_00501d8e(c); return true;
    case 0x501d95: fn_00501d95(c); return true;
    case 0x501d9c: fn_00501d9c(c); return true;
    case 0x501da0: fn_00501da0(c); return true;
    case 0x501da8: fn_00501da8(c); return true;
    case 0x501db0: fn_00501db0(c); return true;
    case 0x501db3: fn_00501db3(c); return true;
    case 0x501dc0: fn_00501dc0(c); return true;
    case 0x501dc8: fn_00501dc8(c); return true;
    case 0x501dd0: fn_00501dd0(c); return true;
    case 0x501dd3: fn_00501dd3(c); return true;
    case 0x501de0: fn_00501de0(c); return true;
    case 0x501df3: fn_00501df3(c); return true;
    case 0x501e00: fn_00501e00(c); return true;
    case 0x501e3e: fn_00501e3e(c); return true;
    case 0x501e45: fn_00501e45(c); return true;
    case 0x501e49: fn_00501e49(c); return true;
    case 0x501e70: fn_00501e70(c); return true;
    case 0x501ea7: fn_00501ea7(c); return true;
    case 0x501eae: fn_00501eae(c); return true;
    case 0x501eb1: fn_00501eb1(c); return true;
    case 0x501ec3: fn_00501ec3(c); return true;
    case 0x501ed0: fn_00501ed0(c); return true;
    case 0x501ee3: fn_00501ee3(c); return true;
    case 0x501ef0: fn_00501ef0(c); return true;
    case 0x501f03: fn_00501f03(c); return true;
    case 0x501f10: fn_00501f10(c); return true;
    case 0x501f23: fn_00501f23(c); return true;
    case 0x501f30: fn_00501f30(c); return true;
    case 0x501f45: fn_00501f45(c); return true;
    case 0x501f53: fn_00501f53(c); return true;
    case 0x501f65: fn_00501f65(c); return true;
    case 0x501f68: fn_00501f68(c); return true;
    case 0x501f70: fn_00501f70(c); return true;
    case 0x501fa9: fn_00501fa9(c); return true;
    case 0x501fb0: fn_00501fb0(c); return true;
    case 0x501fb5: fn_00501fb5(c); return true;
    case 0x501fc9: fn_00501fc9(c); return true;
    case 0x501fd2: fn_00501fd2(c); return true;
    case 0x501fe1: fn_00501fe1(c); return true;
    case 0x501fe7: fn_00501fe7(c); return true;
    case 0x501ff0: fn_00501ff0(c); return true;
    case 0x502004: fn_00502004(c); return true;
    case 0x502009: fn_00502009(c); return true;
    case 0x502010: fn_00502010(c); return true;
    case 0x50201a: fn_0050201a(c); return true;
    case 0x502030: fn_00502030(c); return true;
    case 0x502045: fn_00502045(c); return true;
    case 0x502053: fn_00502053(c); return true;
    case 0x502065: fn_00502065(c); return true;
    case 0x502068: fn_00502068(c); return true;
    case 0x502070: fn_00502070(c); return true;
    case 0x5020a5: fn_005020a5(c); return true;
    case 0x5020ac: fn_005020ac(c); return true;
    case 0x5020ae: fn_005020ae(c); return true;
    case 0x5020b7: fn_005020b7(c); return true;
    case 0x5020c0: fn_005020c0(c); return true;
    case 0x5020c5: fn_005020c5(c); return true;
    case 0x5020d0: fn_005020d0(c); return true;
    case 0x5020e5: fn_005020e5(c); return true;
    case 0x5020f3: fn_005020f3(c); return true;
    case 0x502105: fn_00502105(c); return true;
    case 0x502108: fn_00502108(c); return true;
    case 0x502110: fn_00502110(c); return true;
    case 0x502125: fn_00502125(c); return true;
    case 0x502133: fn_00502133(c); return true;
    case 0x502145: fn_00502145(c); return true;
    case 0x502148: fn_00502148(c); return true;
    case 0x502150: fn_00502150(c); return true;
    case 0x502165: fn_00502165(c); return true;
    case 0x502173: fn_00502173(c); return true;
    case 0x502185: fn_00502185(c); return true;
    case 0x502188: fn_00502188(c); return true;
    case 0x502190: fn_00502190(c); return true;
    case 0x5021a5: fn_005021a5(c); return true;
    case 0x5021b3: fn_005021b3(c); return true;
    case 0x5021c5: fn_005021c5(c); return true;
    case 0x5021c8: fn_005021c8(c); return true;
    case 0x502d30: fn_00502d30(c); return true;
    case 0x502d39: fn_00502d39(c); return true;
    case 0x502d40: fn_00502d40(c); return true;
    case 0x502d48: fn_00502d48(c); return true;
    case 0x502d50: fn_00502d50(c); return true;
    case 0x502d87: fn_00502d87(c); return true;
    case 0x502d8e: fn_00502d8e(c); return true;
    case 0x502d91: fn_00502d91(c); return true;
    case 0x502d9a: fn_00502d9a(c); return true;
    case 0x502da7: fn_00502da7(c); return true;
    case 0x502db0: fn_00502db0(c); return true;
    case 0x502dc0: fn_00502dc0(c); return true;
    case 0x502dd5: fn_00502dd5(c); return true;
    case 0x502de3: fn_00502de3(c); return true;
    case 0x502df9: fn_00502df9(c); return true;
    case 0x502dfe: fn_00502dfe(c); return true;
    case 0x502e09: fn_00502e09(c); return true;
    case 0x502e0c: fn_00502e0c(c); return true;
    case 0x502e20: fn_00502e20(c); return true;
    case 0x502e57: fn_00502e57(c); return true;
    case 0x502e5e: fn_00502e5e(c); return true;
    case 0x502e61: fn_00502e61(c); return true;
    case 0x502e65: fn_00502e65(c); return true;
    case 0x502e6f: fn_00502e6f(c); return true;
    case 0x502e73: fn_00502e73(c); return true;
    case 0x502e87: fn_00502e87(c); return true;
    case 0x502e8e: fn_00502e8e(c); return true;
    case 0x502e9a: fn_00502e9a(c); return true;
    case 0x502ea3: fn_00502ea3(c); return true;
    case 0x502eaf: fn_00502eaf(c); return true;
    case 0x502eba: fn_00502eba(c); return true;
    case 0x502ebd: fn_00502ebd(c); return true;
    case 0x502ed0: fn_00502ed0(c); return true;
    case 0x502f09: fn_00502f09(c); return true;
    case 0x502f10: fn_00502f10(c); return true;
    case 0x502f15: fn_00502f15(c); return true;
    case 0x502f19: fn_00502f19(c); return true;
    case 0x502f1f: fn_00502f1f(c); return true;
    case 0x502f30: fn_00502f30(c); return true;
    case 0x502f41: fn_00502f41(c); return true;
    case 0x502f52: fn_00502f52(c); return true;
    case 0x502f5c: fn_00502f5c(c); return true;
    case 0x502f64: fn_00502f64(c); return true;
    case 0x502f79: fn_00502f79(c); return true;
    case 0x502f86: fn_00502f86(c); return true;
    case 0x502f91: fn_00502f91(c); return true;
    case 0x502f9e: fn_00502f9e(c); return true;
    case 0x502fab: fn_00502fab(c); return true;
    case 0x502fb8: fn_00502fb8(c); return true;
    case 0x502fc5: fn_00502fc5(c); return true;
    case 0x502fd1: fn_00502fd1(c); return true;
    case 0x502fe1: fn_00502fe1(c); return true;
    case 0x502ff6: fn_00502ff6(c); return true;
    case 0x502ffc: fn_00502ffc(c); return true;
    case 0x503000: fn_00503000(c); return true;
    case 0x503011: fn_00503011(c); return true;
    case 0x503019: fn_00503019(c); return true;
    case 0x503028: fn_00503028(c); return true;
    case 0x50303b: fn_0050303b(c); return true;
    case 0x503040: fn_00503040(c); return true;
    case 0x503055: fn_00503055(c); return true;
    case 0x503061: fn_00503061(c); return true;
    case 0x503076: fn_00503076(c); return true;
    case 0x503081: fn_00503081(c); return true;
    case 0x503086: fn_00503086(c); return true;
    case 0x50308f: fn_0050308f(c); return true;
    case 0x5030bb: fn_005030bb(c); return true;
    case 0x5030bd: fn_005030bd(c); return true;
    case 0x5030ce: fn_005030ce(c); return true;
    case 0x5030db: fn_005030db(c); return true;
    case 0x5030dd: fn_005030dd(c); return true;
    case 0x5030e7: fn_005030e7(c); return true;
    case 0x5030ee: fn_005030ee(c); return true;
    case 0x5030f7: fn_005030f7(c); return true;
    case 0x503108: fn_00503108(c); return true;
    case 0x503113: fn_00503113(c); return true;
    case 0x503116: fn_00503116(c); return true;
    case 0x5033b0: fn_005033b0(c); return true;
    case 0x5033e7: fn_005033e7(c); return true;
    case 0x5033ee: fn_005033ee(c); return true;
    case 0x5033f1: fn_005033f1(c); return true;
    case 0x503405: fn_00503405(c); return true;
    case 0x503412: fn_00503412(c); return true;
    case 0x503416: fn_00503416(c); return true;
    case 0x503425: fn_00503425(c); return true;
    case 0x503431: fn_00503431(c); return true;
    case 0x503432: fn_00503432(c); return true;
    case 0x503580: fn_00503580(c); return true;
    case 0x5035ad: fn_005035ad(c); return true;
    case 0x5035b4: fn_005035b4(c); return true;
    case 0x5035b6: fn_005035b6(c); return true;
    case 0x5035c1: fn_005035c1(c); return true;
    case 0x5035cd: fn_005035cd(c); return true;
    case 0x5035e0: fn_005035e0(c); return true;
    case 0x5035f4: fn_005035f4(c); return true;
    case 0x503600: fn_00503600(c); return true;
    case 0x503612: fn_00503612(c); return true;
    case 0x503615: fn_00503615(c); return true;
    case 0x503620: fn_00503620(c); return true;
    case 0x503634: fn_00503634(c); return true;
    case 0x503640: fn_00503640(c); return true;
    case 0x503652: fn_00503652(c); return true;
    case 0x503655: fn_00503655(c); return true;
    case 0x503660: fn_00503660(c); return true;
    case 0x503674: fn_00503674(c); return true;
    case 0x503680: fn_00503680(c); return true;
    case 0x503692: fn_00503692(c); return true;
    case 0x503695: fn_00503695(c); return true;
    case 0x5036a0: fn_005036a0(c); return true;
    case 0x5036b4: fn_005036b4(c); return true;
    case 0x5036c0: fn_005036c0(c); return true;
    case 0x5036d2: fn_005036d2(c); return true;
    case 0x5036d5: fn_005036d5(c); return true;
    default: return false;
    }
}
