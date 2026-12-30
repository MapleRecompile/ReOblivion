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
__attribute__((noinline)) void fn_0064b8ea(X86 *RECOMP_CTX c) {
    wr32((c->r[7] + 0x740u), (uint32_t)(0x0u));  /* 0064b8ea MOV dword ptr [EDI + 0x740],0x0 */
    {   /* 0064b8f4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0064b8f5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0064b8f6 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0064b8f7 RET */
}
__attribute__((noinline)) void fn_0064b900(X86 *RECOMP_CTX c) {
    {   /* 0064b900 SUB ESP,0x8 */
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
    {   /* 0064b903 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064b904 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 0064b905 MOV EBP,ECX */
    {   /* 0064b907 CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b90cu);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x64b907u; recomp_jump(c, 0x64b90cu); return;
}
__attribute__((noinline)) void fn_0064b90c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 0064b90c MOV ESI,EAX */
    {   /* 0064b90e CMP dword ptr [EBP + 0x740],ESI */
        uint32_t ad_ = (c->r[5] + 0x740u);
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
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[6]));  /* 0064b914 MOV dword ptr [ESP + 0xc],ESI */
    if (c->eflags_zf) { c->eip = 0x64b918u; recomp_jump(c, 0x64b997u); return; }  /* 0064b918 JE 0x64b997 */
    c->eip = 0x64b918u; recomp_jump(c, 0x64b91au); return;
}
__attribute__((noinline)) void fn_0064b91a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 0064b91a MOV ECX,EBP */
    {   /* 0064b91c CALL 0x64b8c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b921u);
        recomp_call(c, 0x64b8c0u);
    }
    c->eip = 0x64b91cu; recomp_jump(c, 0x64b921u); return;
}
__attribute__((noinline)) void fn_0064b921(X86 *RECOMP_CTX c) {
    {   /* 0064b921 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64b923u; recomp_jump(c, 0x64b991u); return; }  /* 0064b923 JE 0x64b991 */
    c->eip = 0x64b923u; recomp_jump(c, 0x64b925u); return;
}
__attribute__((noinline)) void fn_0064b925(X86 *RECOMP_CTX c) {
    {   /* 0064b925 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0064b926 MOV ECX,ESI */
    {   /* 0064b928 CALL 0x4e6600 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b92du);
        recomp_call(c, 0x4e6600u);
    }
    c->eip = 0x64b928u; recomp_jump(c, 0x64b92du); return;
}
__attribute__((noinline)) void fn_0064b92d(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 0064b92d MOV EBX,EAX */
    {   /* 0064b92f TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 0064b931 MOV dword ptr [ESP + 0xc],EBX */
    if (c->eflags_zf) { c->eip = 0x64b935u; recomp_jump(c, 0x64b980u); return; }  /* 0064b935 JE 0x64b980 */
    c->eip = 0x64b935u; recomp_jump(c, 0x64b937u); return;
}
__attribute__((noinline)) void fn_0064b937(X86 *RECOMP_CTX c) {
    {   /* 0064b937 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x64b937u; recomp_jump(c, 0x64b938u); return;
}
__attribute__((noinline)) void fn_0064b938(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[3]);  /* 0064b938 MOV EDI,dword ptr [EBX] */
    {   /* 0064b93a TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64b93cu; recomp_jump(c, 0x64b970u); return; }  /* 0064b93c JE 0x64b970 */
    c->eip = 0x64b93cu; recomp_jump(c, 0x64b93eu); return;
}
__attribute__((noinline)) void fn_0064b93e(X86 *RECOMP_CTX c) {
    {   /* 0064b93e PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064b940 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b945u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x64b940u; recomp_jump(c, 0x64b945u); return;
}
__attribute__((noinline)) void fn_0064b945(X86 *RECOMP_CTX c) {
    {   /* 0064b945 ADD ESP,0x4 */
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
    c->r[1] = c->r[7];  /* 0064b948 MOV ECX,EDI */
    c->r[6] = c->r[0];  /* 0064b94a MOV ESI,EAX */
    {   /* 0064b94c CALL 0x4cdef0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b951u);
        recomp_call(c, 0x4cdef0u);
    }
    c->eip = 0x64b94cu; recomp_jump(c, 0x64b951u); return;
}
__attribute__((noinline)) void fn_0064b951(X86 *RECOMP_CTX c) {
    {   /* 0064b951 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 0064b953 MOV dword ptr [ESI],EAX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[7]));  /* 0064b955 MOV dword ptr [ESI + 0x4],EDI */
    {   /* 0064b958 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x64b959u; recomp_jump(c, 0x64b968u); return; }  /* 0064b959 JE 0x64b968 */
    c->eip = 0x64b959u; recomp_jump(c, 0x64b95bu); return;
}
__attribute__((noinline)) void fn_0064b95b(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x738u);  /* 0064b95b LEA ECX,dword ptr [EBP + 0x738] */
    {   /* 0064b961 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b966u);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x64b961u; recomp_jump(c, 0x64b966u); return;
}
__attribute__((noinline)) void fn_0064b966(X86 *RECOMP_CTX c) {
    c->eip = 0x64b966u; recomp_jump(c, 0x64b970u); return;  /* 0064b966 JMP 0x64b970 */
}
__attribute__((noinline)) void fn_0064b968(X86 *RECOMP_CTX c) {
    {   /* 0064b968 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b96du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x64b968u; recomp_jump(c, 0x64b96du); return;
}
__attribute__((noinline)) void fn_0064b96d(X86 *RECOMP_CTX c) {
    {   /* 0064b96d ADD ESP,0x4 */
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
    c->eip = 0x64b96du; recomp_jump(c, 0x64b970u); return;
}
__attribute__((noinline)) void fn_0064b970(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 0064b970 MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 0064b973 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64b975u; recomp_jump(c, 0x64b938u); return; }  /* 0064b975 JNE 0x64b938 */
    c->eip = 0x64b975u; recomp_jump(c, 0x64b977u); return;
}
__attribute__((noinline)) void fn_0064b977(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 0064b977 MOV EBX,dword ptr [ESP + 0x10] */
    c->r[6] = rd32((c->r[4] + 0x14u));  /* 0064b97b MOV ESI,dword ptr [ESP + 0x14] */
    {   /* 0064b97f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x64b97fu; recomp_jump(c, 0x64b980u); return;
}
__attribute__((noinline)) void fn_0064b980(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 0064b980 MOV ECX,EBX */
    {   /* 0064b982 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b987u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x64b982u; recomp_jump(c, 0x64b987u); return;
}
__attribute__((noinline)) void fn_0064b987(X86 *RECOMP_CTX c) {
    {   /* 0064b987 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064b988 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b98du);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x64b988u; recomp_jump(c, 0x64b98du); return;
}
__attribute__((noinline)) void fn_0064b98d(X86 *RECOMP_CTX c) {
    {   /* 0064b98d ADD ESP,0x4 */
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
    {   /* 0064b990 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x64b990u; recomp_jump(c, 0x64b991u); return;
}
__attribute__((noinline)) void fn_0064b991(X86 *RECOMP_CTX c) {
    wr32((c->r[5] + 0x740u), (uint32_t)(c->r[6]));  /* 0064b991 MOV dword ptr [EBP + 0x740],ESI */
    c->eip = 0x64b991u; recomp_jump(c, 0x64b997u); return;
}
__attribute__((noinline)) void fn_0064b997(X86 *RECOMP_CTX c) {
    {   /* 0064b997 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0064b998 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0064b999 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0064b99c RET */
}
__attribute__((noinline)) void fn_0064b9a0(X86 *RECOMP_CTX c) {
    {   /* 0064b9a0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064b9a1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064b9a2 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0064b9a3 MOV ESI,ECX */
    {   /* 0064b9a5 CALL 0x4ce760 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b9aau);
        recomp_call(c, 0x4ce760u);
    }
    c->eip = 0x64b9a5u; recomp_jump(c, 0x64b9aau); return;
}
__attribute__((noinline)) void fn_0064b9aa(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0x5ccu));  /* 0064b9aa MOV EBX,dword ptr [ESI + 0x5cc] */
    c->r[7] = c->r[0];  /* 0064b9b0 MOV EDI,EAX */
    {   /* 0064b9b2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64b9b4u; recomp_jump(c, 0x64b9f8u); return; }  /* 0064b9b4 JE 0x64b9f8 */
    c->eip = 0x64b9b4u; recomp_jump(c, 0x64b9b6u); return;
}
__attribute__((noinline)) void fn_0064b9b6(X86 *RECOMP_CTX c) {
    {   /* 0064b9b6 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64b9b8u; recomp_jump(c, 0x64b9f8u); return; }  /* 0064b9b8 JE 0x64b9f8 */
    c->eip = 0x64b9b8u; recomp_jump(c, 0x64b9bau); return;
}
__attribute__((noinline)) void fn_0064b9ba(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064b9ba MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0064b9bd MOV EAX,dword ptr [ECX] */
    {   /* 0064b9bf CALL dword ptr [EAX + 0x134] */
        uint32_t t_ = rd32((c->r[0] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x64b9c5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64b9bfu; recomp_jump(c, 0x64b9c5u); return;
}
__attribute__((noinline)) void fn_0064b9c5(X86 *RECOMP_CTX c) {
    {   /* 0064b9c5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64b9c7u; recomp_jump(c, 0x64b9f8u); return; }  /* 0064b9c7 JE 0x64b9f8 */
    c->eip = 0x64b9c7u; recomp_jump(c, 0x64b9c9u); return;
}
__attribute__((noinline)) void fn_0064b9c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064b9c9 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0064b9cc MOV EDX,dword ptr [ECX] */
    {   /* 0064b9ce CALL dword ptr [EDX + 0x300] */
        uint32_t t_ = rd32((c->r[2] + 0x300u));
        c->r[4] -= 4; wr32(c->r[4], 0x64b9d4u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64b9ceu; recomp_jump(c, 0x64b9d4u); return;
}
__attribute__((noinline)) void fn_0064b9d4(X86 *RECOMP_CTX c) {
    {   /* 0064b9d4 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64b9d6u; recomp_jump(c, 0x64b9f8u); return; }  /* 0064b9d6 JE 0x64b9f8 */
    c->eip = 0x64b9d6u; recomp_jump(c, 0x64b9d8u); return;
}
__attribute__((noinline)) void fn_0064b9d8(X86 *RECOMP_CTX c) {
    {   /* 0064b9d8 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0064b9da MOV ECX,EDI */
    {   /* 0064b9dc CALL 0x469ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b9e1u);
        recomp_call(c, 0x469ee0u);
    }
    c->eip = 0x64b9dcu; recomp_jump(c, 0x64b9e1u); return;
}
__attribute__((noinline)) void fn_0064b9e1(X86 *RECOMP_CTX c) {
    {   /* 0064b9e1 CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x64b9e4u; recomp_jump(c, 0x64b9f8u); return; }  /* 0064b9e4 JNE 0x64b9f8 */
    c->eip = 0x64b9e4u; recomp_jump(c, 0x64b9e6u); return;
}
__attribute__((noinline)) void fn_0064b9e6(X86 *RECOMP_CTX c) {
    {   /* 0064b9e6 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 0064b9e8 MOV ECX,EDI */
    {   /* 0064b9ea CALL 0x469dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b9efu);
        recomp_call(c, 0x469dd0u);
    }
    c->eip = 0x64b9eau; recomp_jump(c, 0x64b9efu); return;
}
__attribute__((noinline)) void fn_0064b9ef(X86 *RECOMP_CTX c) {
    {   /* 0064b9ef PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0064b9f1 MOV ECX,EBX */
    {   /* 0064b9f3 CALL 0x469dd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64b9f8u);
        recomp_call(c, 0x469dd0u);
    }
    c->eip = 0x64b9f3u; recomp_jump(c, 0x64b9f8u); return;
}
__attribute__((noinline)) void fn_0064b9f8(X86 *RECOMP_CTX c) {
    {   /* 0064b9f8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0064b9f9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0064b9fa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0064b9fb RET */
}
__attribute__((noinline)) void fn_0064ba00(X86 *RECOMP_CTX c) {
    {   /* 0064ba00 SUB ESP,0x10 */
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
    {   /* 0064ba03 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064ba04 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064ba05 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064ba06 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 0064ba07 MOV ESI,ECX */
    c->r[7] = 0xffu;  /* 0064ba09 MOV EDI,0xff */
    {   /* 0064ba0e CALL 0x4ce760 */
        c->r[4] -= 4; wr32(c->r[4], 0x64ba13u);
        recomp_call(c, 0x4ce760u);
    }
    c->eip = 0x64ba0eu; recomp_jump(c, 0x64ba13u); return;
}
__attribute__((noinline)) void fn_0064ba13(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51a8u);  /* 0064ba13 MOV ECX,dword ptr [0xad51a8] */
    c->r[3] = rd32((c->r[1] + 0x1cu));  /* 0064ba19 MOV EBX,dword ptr [ECX + 0x1c] */
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064ba1c MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0064ba1f MOV EDX,dword ptr [ECX] */
    c->r[5] = c->r[0];  /* 0064ba21 MOV EBP,EAX */
    c->r[0] = rd32((c->r[6] + 0x5ccu));  /* 0064ba23 MOV EAX,dword ptr [ESI + 0x5cc] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 0064ba29 MOV dword ptr [ESP + 0x14],EAX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 0064ba2d MOV dword ptr [ESP + 0x1c],EBX */
    wr8((c->r[4] + 0x13u), (uint8_t)(0x0u));  /* 0064ba31 MOV byte ptr [ESP + 0x13],0x0 */
    {   /* 0064ba36 CALL dword ptr [EDX + 0x134] */
        uint32_t t_ = rd32((c->r[2] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x64ba3cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64ba36u; recomp_jump(c, 0x64ba3cu); return;
}
__attribute__((noinline)) void fn_0064ba3c(X86 *RECOMP_CTX c) {
    {   /* 0064ba3c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64ba3eu; recomp_jump(c, 0x64ba8au); return; }  /* 0064ba3e JE 0x64ba8a */
    c->eip = 0x64ba3eu; recomp_jump(c, 0x64ba40u); return;
}
__attribute__((noinline)) void fn_0064ba40(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae475du)) & 0xffu);  /* 0064ba40 MOV AL,byte ptr [0xae475d] */
    {   /* 0064ba45 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64ba47u; recomp_jump(c, 0x64ba8au); return; }  /* 0064ba47 JE 0x64ba8a */
    c->eip = 0x64ba47u; recomp_jump(c, 0x64ba49u); return;
}
__attribute__((noinline)) void fn_0064ba49(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064ba49 MOV ECX,ESI */
    {   /* 0064ba4b CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x64ba50u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x64ba4bu; recomp_jump(c, 0x64ba50u); return;
}
__attribute__((noinline)) void fn_0064ba50(X86 *RECOMP_CTX c) {
    {   /* 0064ba50 CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64ba53u; recomp_jump(c, 0x64ba8au); return; }  /* 0064ba53 JE 0x64ba8a */
    c->eip = 0x64ba53u; recomp_jump(c, 0x64ba55u); return;
}
__attribute__((noinline)) void fn_0064ba55(X86 *RECOMP_CTX c) {
    {   /* 0064ba55 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064ba57 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0064ba59 MOV ECX,EBX */
    {   /* 0064ba5b CALL 0x4034d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64ba60u);
        recomp_call(c, 0x4034d0u);
    }
    c->eip = 0x64ba5bu; recomp_jump(c, 0x64ba60u); return;
}
__attribute__((noinline)) void fn_0064ba60(X86 *RECOMP_CTX c) {
    {   /* 0064ba60 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64ba62u; recomp_jump(c, 0x64ba7du); return; }  /* 0064ba62 JNE 0x64ba7d */
    c->eip = 0x64ba62u; recomp_jump(c, 0x64ba64u); return;
}
__attribute__((noinline)) void fn_0064ba64(X86 *RECOMP_CTX c) {
    {   /* 0064ba64 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064ba66 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0064ba68 MOV ECX,EBX */
    {   /* 0064ba6a CALL 0x4034d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64ba6fu);
        recomp_call(c, 0x4034d0u);
    }
    c->eip = 0x64ba6au; recomp_jump(c, 0x64ba6fu); return;
}
__attribute__((noinline)) void fn_0064ba6f(X86 *RECOMP_CTX c) {
    {   /* 0064ba6f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64ba71u; recomp_jump(c, 0x64ba7du); return; }  /* 0064ba71 JNE 0x64ba7d */
    c->eip = 0x64ba71u; recomp_jump(c, 0x64ba73u); return;
}
__attribute__((noinline)) void fn_0064ba73(X86 *RECOMP_CTX c) {
    {   /* 0064ba73 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0064ba74 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0064ba75 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0064ba76 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0064ba78 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0064ba79 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0064ba7c RET */
}
__attribute__((noinline)) void fn_0064ba7d(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae475eu)) & 0xffu);  /* 0064ba7d MOV AL,byte ptr [0xae475e] */
    {   /* 0064ba82 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 0064ba83 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 0064ba84 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 0064ba85 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 0064ba86 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 0064ba89 RET */
}
__attribute__((noinline)) void fn_0064ba8a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae4748u);  /* 0064ba8a MOV EAX,dword ptr [0xae4748] */
    {   /* 0064ba8f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64ba91u; recomp_jump(c, 0x64bbe2u); return; }  /* 0064ba91 JE 0x64bbe2 */
    c->eip = 0x64ba91u; recomp_jump(c, 0x64ba97u); return;
}
__attribute__((noinline)) void fn_0064ba97(X86 *RECOMP_CTX c) {
    {   /* 0064ba97 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0064ba99 MOV ECX,EBP */
    {   /* 0064ba9b CALL 0x469eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64baa0u);
        recomp_call(c, 0x469eb0u);
    }
    c->eip = 0x64ba9bu; recomp_jump(c, 0x64baa0u); return;
}
__attribute__((noinline)) void fn_0064baa0(X86 *RECOMP_CTX c) {
    {   /* 0064baa0 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064baa1 CALL 0x510660 */
        c->r[4] -= 4; wr32(c->r[4], 0x64baa6u);
        recomp_call(c, 0x510660u);
    }
    c->eip = 0x64baa1u; recomp_jump(c, 0x64baa6u); return;
}
__attribute__((noinline)) void fn_0064baa6(X86 *RECOMP_CTX c) {
    {   /* 0064baa6 ADD ESP,0x4 */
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
    {   /* 0064baa9 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64baabu; recomp_jump(c, 0x64bb70u); return; }  /* 0064baab JE 0x64bb70 */
    c->eip = 0x64baabu; recomp_jump(c, 0x64bab1u); return;
}
__attribute__((noinline)) void fn_0064bab1(X86 *RECOMP_CTX c) {
    {   /* 0064bab1 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0064bab3 MOV ECX,EBP */
    {   /* 0064bab5 CALL 0x469eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64babau);
        recomp_call(c, 0x469eb0u);
    }
    c->eip = 0x64bab5u; recomp_jump(c, 0x64babau); return;
}
__attribute__((noinline)) void fn_0064baba(X86 *RECOMP_CTX c) {
    {   /* 0064baba PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064babb CALL 0x5106a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bac0u);
        recomp_call(c, 0x5106a0u);
    }
    c->eip = 0x64babbu; recomp_jump(c, 0x64bac0u); return;
}
__attribute__((noinline)) void fn_0064bac0(X86 *RECOMP_CTX c) {
    {   /* 0064bac0 ADD ESP,0x4 */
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
    {   /* 0064bac3 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bac5u; recomp_jump(c, 0x64bf97u); return; }  /* 0064bac5 JNE 0x64bf97 */
    c->eip = 0x64bac5u; recomp_jump(c, 0x64bacbu); return;
}
__attribute__((noinline)) void fn_0064bacb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064bacb MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0064bace MOV EAX,dword ptr [ECX] */
    {   /* 0064bad0 CALL dword ptr [EAX + 0x134] */
        uint32_t t_ = rd32((c->r[0] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x64bad6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64bad0u; recomp_jump(c, 0x64bad6u); return;
}
__attribute__((noinline)) void fn_0064bad6(X86 *RECOMP_CTX c) {
    {   /* 0064bad6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = c->r[5];  /* 0064bad8 MOV ECX,EBP */
    {   /* 0064bada PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    if (c->eflags_zf) { c->eip = 0x64badcu; recomp_jump(c, 0x64bb2au); return; }  /* 0064badc JE 0x64bb2a */
    c->eip = 0x64badcu; recomp_jump(c, 0x64badeu); return;
}
__attribute__((noinline)) void fn_0064bade(X86 *RECOMP_CTX c) {
    {   /* 0064bade CALL 0x469ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bae3u);
        recomp_call(c, 0x469ee0u);
    }
    c->eip = 0x64badeu; recomp_jump(c, 0x64bae3u); return;
}
__attribute__((noinline)) void fn_0064bae3(X86 *RECOMP_CTX c) {
    {   /* 0064bae3 CMP EAX,0x3 */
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
    if (!c->eflags_zf) { c->eip = 0x64bae6u; recomp_jump(c, 0x64bf97u); return; }  /* 0064bae6 JNE 0x64bf97 */
    c->eip = 0x64bae6u; recomp_jump(c, 0x64baecu); return;
}
__attribute__((noinline)) void fn_0064baec(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064baec MOV ECX,ESI */
    {   /* 0064baee CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x64baf3u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x64baeeu; recomp_jump(c, 0x64baf3u); return;
}
__attribute__((noinline)) void fn_0064baf3(X86 *RECOMP_CTX c) {
    {   /* 0064baf3 CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64baf6u; recomp_jump(c, 0x64bb0au); return; }  /* 0064baf6 JNE 0x64bb0a */
    c->eip = 0x64baf6u; recomp_jump(c, 0x64baf8u); return;
}
__attribute__((noinline)) void fn_0064baf8(X86 *RECOMP_CTX c) {
    {   /* 0064baf8 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0064bafa MOV ECX,EBP */
    {   /* 0064bafc CALL 0x469ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bb01u);
        recomp_call(c, 0x469ee0u);
    }
    c->eip = 0x64bafcu; recomp_jump(c, 0x64bb01u); return;
}
__attribute__((noinline)) void fn_0064bb01(X86 *RECOMP_CTX c) {
    {   /* 0064bb01 CMP EAX,0x3 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x64bb04u; recomp_jump(c, 0x64bf97u); return; }  /* 0064bb04 JLE 0x64bf97 */
    c->eip = 0x64bb04u; recomp_jump(c, 0x64bb0au); return;
}
__attribute__((noinline)) void fn_0064bb0a(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x640u), (uint32_t)(0x0u));  /* 0064bb0a MOV dword ptr [ESI + 0x640],0x0 */
    c->r[1] = rd32(0xadd49cu);  /* 0064bb14 MOV ECX,dword ptr [0xadd49c] */
    c->r[7] = 0x13u;  /* 0064bb1a MOV EDI,0x13 */
    wr32(0xae4754u, (uint32_t)(c->r[1]));  /* 0064bb1f MOV dword ptr [0xae4754],ECX */
    c->eip = 0x64bb25u; recomp_jump(c, 0x64bcbbu); return;  /* 0064bb25 JMP 0x64bcbb */
}
__attribute__((noinline)) void fn_0064bb2a(X86 *RECOMP_CTX c) {
    {   /* 0064bb2a CALL 0x469ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bb2fu);
        recomp_call(c, 0x469ee0u);
    }
    c->eip = 0x64bb2au; recomp_jump(c, 0x64bb2fu); return;
}
__attribute__((noinline)) void fn_0064bb2f(X86 *RECOMP_CTX c) {
    {   /* 0064bb2f CMP EAX,0x2 */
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
    if (!c->eflags_zf) { c->eip = 0x64bb32u; recomp_jump(c, 0x64bf97u); return; }  /* 0064bb32 JNE 0x64bf97 */
    c->eip = 0x64bb32u; recomp_jump(c, 0x64bb38u); return;
}
__attribute__((noinline)) void fn_0064bb38(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae4748u);  /* 0064bb38 MOV EAX,dword ptr [0xae4748] */
    {   /* 0064bb3d DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x64bb3eu; recomp_jump(c, 0x64bb51u); return; }  /* 0064bb3e JE 0x64bb51 */
    c->eip = 0x64bb3eu; recomp_jump(c, 0x64bb40u); return;
}
__attribute__((noinline)) void fn_0064bb40(X86 *RECOMP_CTX c) {
    {   /* 0064bb40 DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x64bb41u; recomp_jump(c, 0x64bf97u); return; }  /* 0064bb41 JNE 0x64bf97 */
    c->eip = 0x64bb41u; recomp_jump(c, 0x64bb47u); return;
}
__attribute__((noinline)) void fn_0064bb47(X86 *RECOMP_CTX c) {
    c->r[7] = 0x16u;  /* 0064bb47 MOV EDI,0x16 */
    c->eip = 0x64bb4cu; recomp_jump(c, 0x64bcbbu); return;  /* 0064bb4c JMP 0x64bcbb */
}
__attribute__((noinline)) void fn_0064bb51(X86 *RECOMP_CTX c) {
    {   /* 0064bb51 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064bb53 PUSH 0xa2d6ec */
        uint32_t v_ = 0xa2d6ecu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064bb58 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0064bb5a MOV ECX,EBP */
    {   /* 0064bb5c CALL 0x46b470 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bb61u);
        recomp_call(c, 0x46b470u);
    }
    c->eip = 0x64bb5cu; recomp_jump(c, 0x64bb61u); return;
}
__attribute__((noinline)) void fn_0064bb61(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 0064bb61 MOV EDI,EAX */
    {   /* 0064bb63 INC EDI */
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
    {   /* 0064bb64 NEG EDI */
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
    {   /* 0064bb66 SBB EDI,EDI */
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
    {   /* 0064bb68 ADD EDI,0x15 */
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
    c->eip = 0x64bb6bu; recomp_jump(c, 0x64bcbbu); return;  /* 0064bb6b JMP 0x64bcbb */
}
__attribute__((noinline)) void fn_0064bb70(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064bb70 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0064bb73 MOV EDX,dword ptr [ECX] */
    {   /* 0064bb75 CALL dword ptr [EDX + 0x134] */
        uint32_t t_ = rd32((c->r[2] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x64bb7bu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64bb75u; recomp_jump(c, 0x64bb7bu); return;
}
__attribute__((noinline)) void fn_0064bb7b(X86 *RECOMP_CTX c) {
    {   /* 0064bb7b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64bb7du; recomp_jump(c, 0x64bba7u); return; }  /* 0064bb7d JE 0x64bba7 */
    c->eip = 0x64bb7du; recomp_jump(c, 0x64bb7fu); return;
}
__attribute__((noinline)) void fn_0064bb7f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064bb7f MOV ECX,ESI */
    {   /* 0064bb81 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bb86u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x64bb81u; recomp_jump(c, 0x64bb86u); return;
}
__attribute__((noinline)) void fn_0064bb86(X86 *RECOMP_CTX c) {
    {   /* 0064bb86 CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bb89u; recomp_jump(c, 0x64bb9du); return; }  /* 0064bb89 JNE 0x64bb9d */
    c->eip = 0x64bb89u; recomp_jump(c, 0x64bb8bu); return;
}
__attribute__((noinline)) void fn_0064bb8b(X86 *RECOMP_CTX c) {
    {   /* 0064bb8b PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0064bb8d MOV ECX,EBP */
    {   /* 0064bb8f CALL 0x469ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bb94u);
        recomp_call(c, 0x469ee0u);
    }
    c->eip = 0x64bb8fu; recomp_jump(c, 0x64bb94u); return;
}
__attribute__((noinline)) void fn_0064bb94(X86 *RECOMP_CTX c) {
    {   /* 0064bb94 CMP EAX,0x3 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x64bb97u; recomp_jump(c, 0x64bf97u); return; }  /* 0064bb97 JLE 0x64bf97 */
    c->eip = 0x64bb97u; recomp_jump(c, 0x64bb9du); return;
}
__attribute__((noinline)) void fn_0064bb9d(X86 *RECOMP_CTX c) {
    c->r[7] = 0x13u;  /* 0064bb9d MOV EDI,0x13 */
    c->eip = 0x64bba2u; recomp_jump(c, 0x64bcbbu); return;  /* 0064bba2 JMP 0x64bcbb */
}
__attribute__((noinline)) void fn_0064bba7(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xae4748u);  /* 0064bba7 MOV EAX,dword ptr [0xae4748] */
    {   /* 0064bbac DEC EAX */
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
    if (c->eflags_zf) { c->eip = 0x64bbadu; recomp_jump(c, 0x64bbc0u); return; }  /* 0064bbad JE 0x64bbc0 */
    c->eip = 0x64bbadu; recomp_jump(c, 0x64bbafu); return;
}
__attribute__((noinline)) void fn_0064bbaf(X86 *RECOMP_CTX c) {
    {   /* 0064bbaf DEC EAX */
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
    if (!c->eflags_zf) { c->eip = 0x64bbb0u; recomp_jump(c, 0x64bf97u); return; }  /* 0064bbb0 JNE 0x64bf97 */
    c->eip = 0x64bbb0u; recomp_jump(c, 0x64bbb6u); return;
}
__attribute__((noinline)) void fn_0064bbb6(X86 *RECOMP_CTX c) {
    c->r[7] = 0x16u;  /* 0064bbb6 MOV EDI,0x16 */
    c->eip = 0x64bbbbu; recomp_jump(c, 0x64bcbbu); return;  /* 0064bbbb JMP 0x64bcbb */
}
__attribute__((noinline)) void fn_0064bbc0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad0b08u);  /* 0064bbc0 MOV EAX,dword ptr [0xad0b08] */
    {   /* 0064bbc5 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064bbc7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064bbc8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0064bbca MOV ECX,EBP */
    {   /* 0064bbcc CALL 0x46b520 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bbd1u);
        recomp_call(c, 0x46b520u);
    }
    c->eip = 0x64bbccu; recomp_jump(c, 0x64bbd1u); return;
}
__attribute__((noinline)) void fn_0064bbd1(X86 *RECOMP_CTX c) {
    {   /* 0064bbd1 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0064bbd3 CMP AL,0x6c */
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0064bbd5 SETNE CL */
    {   /* 0064bbd8 ADD ECX,0x14 */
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
    c->r[7] = c->r[1];  /* 0064bbdb MOV EDI,ECX */
    c->eip = 0x64bbddu; recomp_jump(c, 0x64bcbbu); return;  /* 0064bbdd JMP 0x64bcbb */
}
__attribute__((noinline)) void fn_0064bbe2(X86 *RECOMP_CTX c) {
    {   /* 0064bbe2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064bbe4 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0064bbe6 MOV ECX,EBX */
    {   /* 0064bbe8 CALL 0x4034d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bbedu);
        recomp_call(c, 0x4034d0u);
    }
    c->eip = 0x64bbe8u; recomp_jump(c, 0x64bbedu); return;
}
__attribute__((noinline)) void fn_0064bbed(X86 *RECOMP_CTX c) {
    {   /* 0064bbed TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64bbefu; recomp_jump(c, 0x64bd71u); return; }  /* 0064bbef JE 0x64bd71 */
    c->eip = 0x64bbefu; recomp_jump(c, 0x64bbf5u); return;
}
__attribute__((noinline)) void fn_0064bbf5(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae475cu)) & 0xffu);  /* 0064bbf5 MOV AL,byte ptr [0xae475c] */
    {   /* 0064bbfa TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bbfcu; recomp_jump(c, 0x64bd71u); return; }  /* 0064bbfc JNE 0x64bd71 */
    c->eip = 0x64bbfcu; recomp_jump(c, 0x64bc02u); return;
}
__attribute__((noinline)) void fn_0064bc02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064bc02 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0064bc05 MOV EDX,dword ptr [ECX] */
    {   /* 0064bc07 CALL dword ptr [EDX + 0x300] */
        uint32_t t_ = rd32((c->r[2] + 0x300u));
        c->r[4] -= 4; wr32(c->r[4], 0x64bc0du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64bc07u; recomp_jump(c, 0x64bc0du); return;
}
__attribute__((noinline)) void fn_0064bc0d(X86 *RECOMP_CTX c) {
    {   /* 0064bc0d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bc0fu; recomp_jump(c, 0x64bc1fu); return; }  /* 0064bc0f JNE 0x64bc1f */
    c->eip = 0x64bc0fu; recomp_jump(c, 0x64bc11u); return;
}
__attribute__((noinline)) void fn_0064bc11(X86 *RECOMP_CTX c) {
    {   /* 0064bc11 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0064bc13 MOV ECX,ESI */
    {   /* 0064bc15 CALL 0x5d4cb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bc1au);
        recomp_call(c, 0x5d4cb0u);
    }
    c->eip = 0x64bc15u; recomp_jump(c, 0x64bc1au); return;
}
__attribute__((noinline)) void fn_0064bc1a(X86 *RECOMP_CTX c) {
    c->eip = 0x64bc1au; recomp_jump(c, 0x64bca0u); return;  /* 0064bc1a JMP 0x64bca0 */
}
__attribute__((noinline)) void fn_0064bc1f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064bc1f MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0064bc22 MOV EAX,dword ptr [ECX] */
    {   /* 0064bc24 CALL dword ptr [EAX + 0x134] */
        uint32_t t_ = rd32((c->r[0] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x64bc2au);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64bc24u; recomp_jump(c, 0x64bc2au); return;
}
__attribute__((noinline)) void fn_0064bc2a(X86 *RECOMP_CTX c) {
    {   /* 0064bc2a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64bc2cu; recomp_jump(c, 0x64bc71u); return; }  /* 0064bc2c JE 0x64bc71 */
    c->eip = 0x64bc2cu; recomp_jump(c, 0x64bc2eu); return;
}
__attribute__((noinline)) void fn_0064bc2e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064bc2e MOV ECX,ESI */
    {   /* 0064bc30 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bc35u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x64bc30u; recomp_jump(c, 0x64bc35u); return;
}
__attribute__((noinline)) void fn_0064bc35(X86 *RECOMP_CTX c) {
    {   /* 0064bc35 CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x64bc38u; recomp_jump(c, 0x64bc46u); return; }  /* 0064bc38 JE 0x64bc46 */
    c->eip = 0x64bc38u; recomp_jump(c, 0x64bc3au); return;
}
__attribute__((noinline)) void fn_0064bc3a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064bc3a MOV ECX,ESI */
    {   /* 0064bc3c CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bc41u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x64bc3cu; recomp_jump(c, 0x64bc41u); return;
}
__attribute__((noinline)) void fn_0064bc41(X86 *RECOMP_CTX c) {
    {   /* 0064bc41 CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bc44u; recomp_jump(c, 0x64bc54u); return; }  /* 0064bc44 JNE 0x64bc54 */
    c->eip = 0x64bc44u; recomp_jump(c, 0x64bc46u); return;
}
__attribute__((noinline)) void fn_0064bc46(X86 *RECOMP_CTX c) {
    {   /* 0064bc46 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0064bc48 MOV ECX,EBP */
    {   /* 0064bc4a CALL 0x469ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bc4fu);
        recomp_call(c, 0x469ee0u);
    }
    c->eip = 0x64bc4au; recomp_jump(c, 0x64bc4fu); return;
}
__attribute__((noinline)) void fn_0064bc4f(X86 *RECOMP_CTX c) {
    {   /* 0064bc4f CMP EAX,0x3 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x64bc52u; recomp_jump(c, 0x64bca0u); return; }  /* 0064bc52 JLE 0x64bca0 */
    c->eip = 0x64bc52u; recomp_jump(c, 0x64bc54u); return;
}
__attribute__((noinline)) void fn_0064bc54(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x640u), (uint32_t)(0x0u));  /* 0064bc54 MOV dword ptr [ESI + 0x640],0x0 */
    c->r[1] = rd32(0xadd49cu);  /* 0064bc5e MOV ECX,dword ptr [0xadd49c] */
    c->r[7] = 0x13u;  /* 0064bc64 MOV EDI,0x13 */
    wr32(0xae4754u, (uint32_t)(c->r[1]));  /* 0064bc69 MOV dword ptr [0xae4754],ECX */
    c->eip = 0x64bc6fu; recomp_jump(c, 0x64bca0u); return;  /* 0064bc6f JMP 0x64bca0 */
}
__attribute__((noinline)) void fn_0064bc71(X86 *RECOMP_CTX c) {
    {   /* 0064bc71 PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0064bc73 MOV ECX,EBP */
    {   /* 0064bc75 CALL 0x469eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bc7au);
        recomp_call(c, 0x469eb0u);
    }
    c->eip = 0x64bc75u; recomp_jump(c, 0x64bc7au); return;
}
__attribute__((noinline)) void fn_0064bc7a(X86 *RECOMP_CTX c) {
    {   /* 0064bc7a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064bc7b CALL 0x510660 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bc80u);
        recomp_call(c, 0x510660u);
    }
    c->eip = 0x64bc7bu; recomp_jump(c, 0x64bc80u); return;
}
__attribute__((noinline)) void fn_0064bc80(X86 *RECOMP_CTX c) {
    {   /* 0064bc80 ADD ESP,0x4 */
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
    {   /* 0064bc83 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64bc85u; recomp_jump(c, 0x64bd4eu); return; }  /* 0064bc85 JE 0x64bd4e */
    c->eip = 0x64bc85u; recomp_jump(c, 0x64bc8bu); return;
}
__attribute__((noinline)) void fn_0064bc8b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064bc8b MOV ECX,ESI */
    {   /* 0064bc8d CALL 0x5d2480 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bc92u);
        recomp_call(c, 0x5d2480u);
    }
    c->eip = 0x64bc8du; recomp_jump(c, 0x64bc92u); return;
}
__attribute__((noinline)) void fn_0064bc92(X86 *RECOMP_CTX c) {
    {   /* 0064bc92 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bc94u; recomp_jump(c, 0x64bca0u); return; }  /* 0064bc94 JNE 0x64bca0 */
    c->eip = 0x64bc94u; recomp_jump(c, 0x64bc96u); return;
}
__attribute__((noinline)) void fn_0064bc96(X86 *RECOMP_CTX c) {
    wr32(0xae4748u, (uint32_t)(0x1u));  /* 0064bc96 MOV dword ptr [0xae4748],0x1 */
    c->eip = 0x64bc96u; recomp_jump(c, 0x64bca0u); return;
}
__attribute__((noinline)) void fn_0064bca0(X86 *RECOMP_CTX c) {
    wr32(0xae474cu, (uint32_t)(0x0u));  /* 0064bca0 MOV dword ptr [0xae474c],0x0 */
    c->eip = 0x64bca0u; recomp_jump(c, 0x64bcaau); return;
}
__attribute__((noinline)) void fn_0064bcaa(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 0064bcaa MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x64bcaau; recomp_jump(c, 0x64bcafu); return;
}
__attribute__((noinline)) void fn_0064bcaf(X86 *RECOMP_CTX c) {
    {   /* 0064bcaf CMP EDI,0xff */
        uint32_t a_ = c->r[7], b_ = 0xffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64bcb5u; recomp_jump(c, 0x64bf97u); return; }  /* 0064bcb5 JE 0x64bf97 */
    c->eip = 0x64bcb5u; recomp_jump(c, 0x64bcbbu); return;
}
__attribute__((noinline)) void fn_0064bcbb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064bcbb MOV ECX,ESI */
    {   /* 0064bcbd CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bcc2u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x64bcbdu; recomp_jump(c, 0x64bcc2u); return;
}
__attribute__((noinline)) void fn_0064bcc2(X86 *RECOMP_CTX c) {
    {   /* 0064bcc2 CMP EAX,0x6 */
        uint32_t a_ = c->r[0], b_ = 0x6u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bcc5u; recomp_jump(c, 0x64bcd0u); return; }  /* 0064bcc5 JNE 0x64bcd0 */
    c->eip = 0x64bcc5u; recomp_jump(c, 0x64bcc7u); return;
}
__attribute__((noinline)) void fn_0064bcc7(X86 *RECOMP_CTX c) {
    {   /* 0064bcc7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0064bcc9 MOV ECX,ESI */
    {   /* 0064bccb CALL 0x5e8ed0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bcd0u);
        recomp_call(c, 0x5e8ed0u);
    }
    c->eip = 0x64bccbu; recomp_jump(c, 0x64bcd0u); return;
}
__attribute__((noinline)) void fn_0064bcd0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064bcd0 MOV ECX,ESI */
    {   /* 0064bcd2 CALL 0x5d2480 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bcd7u);
        recomp_call(c, 0x5d2480u);
    }
    c->eip = 0x64bcd2u; recomp_jump(c, 0x64bcd7u); return;
}
__attribute__((noinline)) void fn_0064bcd7(X86 *RECOMP_CTX c) {
    {   /* 0064bcd7 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64bcd9u; recomp_jump(c, 0x64bd17u); return; }  /* 0064bcd9 JE 0x64bd17 */
    c->eip = 0x64bcd9u; recomp_jump(c, 0x64bcdbu); return;
}
__attribute__((noinline)) void fn_0064bcdb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064bcdb MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0064bcde MOV EAX,dword ptr [ECX] */
    {   /* 0064bce0 CALL dword ptr [EAX + 0x138] */
        uint32_t t_ = rd32((c->r[0] + 0x138u));
        c->r[4] -= 4; wr32(c->r[4], 0x64bce6u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64bce0u; recomp_jump(c, 0x64bce6u); return;
}
__attribute__((noinline)) void fn_0064bce6(X86 *RECOMP_CTX c) {
    {   /* 0064bce6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bce8u; recomp_jump(c, 0x64bd17u); return; }  /* 0064bce8 JNE 0x64bd17 */
    c->eip = 0x64bce8u; recomp_jump(c, 0x64bceau); return;
}
__attribute__((noinline)) void fn_0064bcea(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064bcea MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0064bced MOV EDX,dword ptr [ECX] */
    {   /* 0064bcef CALL dword ptr [EDX + 0x134] */
        uint32_t t_ = rd32((c->r[2] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x64bcf5u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64bcefu; recomp_jump(c, 0x64bcf5u); return;
}
__attribute__((noinline)) void fn_0064bcf5(X86 *RECOMP_CTX c) {
    {   /* 0064bcf5 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bcf7u; recomp_jump(c, 0x64bd17u); return; }  /* 0064bcf7 JNE 0x64bd17 */
    c->eip = 0x64bcf7u; recomp_jump(c, 0x64bcf9u); return;
}
__attribute__((noinline)) void fn_0064bcf9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064bcf9 MOV ECX,ESI */
    {   /* 0064bcfb CALL 0x5d2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bd00u);
        recomp_call(c, 0x5d2450u);
    }
    c->eip = 0x64bcfbu; recomp_jump(c, 0x64bd00u); return;
}
__attribute__((noinline)) void fn_0064bd00(X86 *RECOMP_CTX c) {
    {   /* 0064bd00 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bd02u; recomp_jump(c, 0x64bd17u); return; }  /* 0064bd02 JNE 0x64bd17 */
    c->eip = 0x64bd02u; recomp_jump(c, 0x64bd04u); return;
}
__attribute__((noinline)) void fn_0064bd04(X86 *RECOMP_CTX c) {
    {   /* 0064bd04 PUSH 0x1a */
        uint32_t v_ = 0x1au;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 0064bd06 MOV ECX,ESI */
    {   /* 0064bd08 CALL 0x5e5e70 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bd0du);
        recomp_call(c, 0x5e5e70u);
    }
    c->eip = 0x64bd08u; recomp_jump(c, 0x64bd0du); return;
}
__attribute__((noinline)) void fn_0064bd0d(X86 *RECOMP_CTX c) {
    {   /* 0064bd0d CMP EAX,0x1 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x64bd10u; recomp_jump(c, 0x64bd17u); return; }  /* 0064bd10 JLE 0x64bd17 */
    c->eip = 0x64bd10u; recomp_jump(c, 0x64bd12u); return;
}
__attribute__((noinline)) void fn_0064bd12(X86 *RECOMP_CTX c) {
    c->r[7] = 0x16u;  /* 0064bd12 MOV EDI,0x16 */
    c->eip = 0x64bd12u; recomp_jump(c, 0x64bd17u); return;
}
__attribute__((noinline)) void fn_0064bd17(X86 *RECOMP_CTX c) {
    {   /* 0064bd17 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0064bd19 CMP EDI,0x16 */
        uint32_t a_ = c->r[7], b_ = 0x16u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bd1cu; recomp_jump(c, 0x64bf52u); return; }  /* 0064bd1c JNE 0x64bf52 */
    c->eip = 0x64bd1cu; recomp_jump(c, 0x64bd22u); return;
}
__attribute__((noinline)) void fn_0064bd22(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064bd22 MOV ECX,ESI */
    {   /* 0064bd24 CALL 0x5d2480 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bd29u);
        recomp_call(c, 0x5d2480u);
    }
    c->eip = 0x64bd24u; recomp_jump(c, 0x64bd29u); return;
}
__attribute__((noinline)) void fn_0064bd29(X86 *RECOMP_CTX c) {
    {   /* 0064bd29 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bd2bu; recomp_jump(c, 0x64bf2bu); return; }  /* 0064bd2b JNE 0x64bf2b */
    c->eip = 0x64bd2bu; recomp_jump(c, 0x64bd31u); return;
}
__attribute__((noinline)) void fn_0064bd31(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064bd31 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0064bd34 MOV EAX,dword ptr [ECX] */
    {   /* 0064bd36 CALL dword ptr [EAX + 0x2bc] */
        uint32_t t_ = rd32((c->r[0] + 0x2bcu));
        c->r[4] -= 4; wr32(c->r[4], 0x64bd3cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64bd36u; recomp_jump(c, 0x64bd3cu); return;
}
__attribute__((noinline)) void fn_0064bd3c(X86 *RECOMP_CTX c) {
    {   /* 0064bd3c TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64bd3eu; recomp_jump(c, 0x64bf0cu); return; }  /* 0064bd3e JE 0x64bf0c */
    c->eip = 0x64bd3eu; recomp_jump(c, 0x64bd44u); return;
}
__attribute__((noinline)) void fn_0064bd44(X86 *RECOMP_CTX c) {
    c->r[7] = 0x17u;  /* 0064bd44 MOV EDI,0x17 */
    c->eip = 0x64bd49u; recomp_jump(c, 0x64bf2bu); return;  /* 0064bd49 JMP 0x64bf2b */
}
__attribute__((noinline)) void fn_0064bd4e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xad0b08u);  /* 0064bd4e MOV EDX,dword ptr [0xad0b08] */
    {   /* 0064bd54 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064bd56 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064bd57 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0064bd59 MOV ECX,EBP */
    {   /* 0064bd5b CALL 0x46b520 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bd60u);
        recomp_call(c, 0x46b520u);
    }
    c->eip = 0x64bd5bu; recomp_jump(c, 0x64bd60u); return;
}
__attribute__((noinline)) void fn_0064bd60(X86 *RECOMP_CTX c) {
    {   /* 0064bd60 XOR ECX,ECX */
        uint32_t r_ = (c->r[1] ^ c->r[1]) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 0064bd62 CMP AL,0x6c */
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
    c->r[1] = (c->r[1] & 0xffffff00u) | (((!c->eflags_zf) ? 1u : 0u) & 0xffu);  /* 0064bd64 SETNE CL */
    {   /* 0064bd67 ADD ECX,0x14 */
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
    c->r[7] = c->r[1];  /* 0064bd6a MOV EDI,ECX */
    c->eip = 0x64bd6cu; recomp_jump(c, 0x64bca0u); return;  /* 0064bd6c JMP 0x64bca0 */
}
__attribute__((noinline)) void fn_0064bd71(X86 *RECOMP_CTX c) {
    {   /* 0064bd71 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064bd73 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 0064bd75 MOV ECX,EBX */
    {   /* 0064bd77 CALL 0x4034d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bd7cu);
        recomp_call(c, 0x4034d0u);
    }
    c->eip = 0x64bd77u; recomp_jump(c, 0x64bd7cu); return;
}
__attribute__((noinline)) void fn_0064bd7c(X86 *RECOMP_CTX c) {
    {   /* 0064bd7c TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64bd7eu; recomp_jump(c, 0x64bf97u); return; }  /* 0064bd7e JE 0x64bf97 */
    c->eip = 0x64bd7eu; recomp_jump(c, 0x64bd84u); return;
}
__attribute__((noinline)) void fn_0064bd84(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064bd84 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0064bd87 MOV EDX,dword ptr [ECX] */
    {   /* 0064bd89 CALL dword ptr [EDX + 0x300] */
        uint32_t t_ = rd32((c->r[2] + 0x300u));
        c->r[4] -= 4; wr32(c->r[4], 0x64bd8fu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64bd89u; recomp_jump(c, 0x64bd8fu); return;
}
__attribute__((noinline)) void fn_0064bd8f(X86 *RECOMP_CTX c) {
    {   /* 0064bd8f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64bd91u; recomp_jump(c, 0x64bf97u); return; }  /* 0064bd91 JE 0x64bf97 */
    c->eip = 0x64bd91u; recomp_jump(c, 0x64bd97u); return;
}
__attribute__((noinline)) void fn_0064bd97(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8(0xae475cu)) & 0xffu);  /* 0064bd97 MOV AL,byte ptr [0xae475c] */
    {   /* 0064bd9c TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bd9eu; recomp_jump(c, 0x64bf97u); return; }  /* 0064bd9e JNE 0x64bf97 */
    c->eip = 0x64bd9eu; recomp_jump(c, 0x64bda4u); return;
}
__attribute__((noinline)) void fn_0064bda4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064bda4 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0064bda7 MOV EAX,dword ptr [ECX] */
    {   /* 0064bda9 CALL dword ptr [EAX + 0x134] */
        uint32_t t_ = rd32((c->r[0] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x64bdafu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64bda9u; recomp_jump(c, 0x64bdafu); return;
}
__attribute__((noinline)) void fn_0064bdaf(X86 *RECOMP_CTX c) {
    {   /* 0064bdaf TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x64bdb1u; recomp_jump(c, 0x64be1au); return; }  /* 0064bdb1 JE 0x64be1a */
    c->eip = 0x64bdb1u; recomp_jump(c, 0x64bdb3u); return;
}
__attribute__((noinline)) void fn_0064bdb3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064bdb3 MOV ECX,ESI */
    {   /* 0064bdb5 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bdbau);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x64bdb5u; recomp_jump(c, 0x64bdbau); return;
}
__attribute__((noinline)) void fn_0064bdba(X86 *RECOMP_CTX c) {
    {   /* 0064bdba CMP EAX,0x4 */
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
    if (c->eflags_zf) { c->eip = 0x64bdbdu; recomp_jump(c, 0x64bdcbu); return; }  /* 0064bdbd JE 0x64bdcb */
    c->eip = 0x64bdbdu; recomp_jump(c, 0x64bdbfu); return;
}
__attribute__((noinline)) void fn_0064bdbf(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064bdbf MOV ECX,ESI */
    {   /* 0064bdc1 CALL 0x5d4f00 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bdc6u);
        recomp_call(c, 0x5d4f00u);
    }
    c->eip = 0x64bdc1u; recomp_jump(c, 0x64bdc6u); return;
}
__attribute__((noinline)) void fn_0064bdc6(X86 *RECOMP_CTX c) {
    {   /* 0064bdc6 CMP EAX,0x5 */
        uint32_t a_ = c->r[0], b_ = 0x5u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64bdc9u; recomp_jump(c, 0x64bdd9u); return; }  /* 0064bdc9 JNE 0x64bdd9 */
    c->eip = 0x64bdc9u; recomp_jump(c, 0x64bdcbu); return;
}
__attribute__((noinline)) void fn_0064bdcb(X86 *RECOMP_CTX c) {
    {   /* 0064bdcb PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0064bdcd MOV ECX,EBP */
    {   /* 0064bdcf CALL 0x469ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64bdd4u);
        recomp_call(c, 0x469ee0u);
    }
    c->eip = 0x64bdcfu; recomp_jump(c, 0x64bdd4u); return;
}
__attribute__((noinline)) void fn_0064bdd4(X86 *RECOMP_CTX c) {
    {   /* 0064bdd4 CMP EAX,0x3 */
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
    if ((c->eflags_zf || c->eflags_sf != c->eflags_of)) { c->eip = 0x64bdd7u; recomp_jump(c, 0x64bdf6u); return; }  /* 0064bdd7 JLE 0x64bdf6 */
    c->eip = 0x64bdd7u; recomp_jump(c, 0x64bdd9u); return;
}
__attribute__((noinline)) void fn_0064bdd9(X86 *RECOMP_CTX c) {
    wr32((c->r[6] + 0x640u), (uint32_t)(0x0u));  /* 0064bdd9 MOV dword ptr [ESI + 0x640],0x0 */
    c->r[1] = rd32(0xadd49cu);  /* 0064bde3 MOV ECX,dword ptr [0xadd49c] */
    c->r[7] = 0x13u;  /* 0064bde9 MOV EDI,0x13 */
    wr32(0xae4754u, (uint32_t)(c->r[1]));  /* 0064bdee MOV dword ptr [0xae4754],ECX */
    c->eip = 0x64bdf4u; recomp_jump(c, 0x64be1au); return;  /* 0064bdf4 JMP 0x64be1a */
}
__attribute__((noinline)) void fn_0064bdf6(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xad7ee4u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[6] + 0x640u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0064be02 FSTP float ptr [ESI + 0x640] */
        wrf32((c->r[6] + 0x640u), reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    { const uint32_t left_ = rd32(0xad7ee4u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xae4754u);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0064be14 FSTP float ptr [0xae4754] */
        wrf32(0xae4754u, reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x64be14u; recomp_jump(c, 0x64be1au); return;
}
__attribute__((noinline)) void fn_0064be1a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 0064be1a MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 0064be1c MOV ECX,ESI */
    {   /* 0064be1e CALL dword ptr [EDX + 0x25c] */
        uint32_t t_ = rd32((c->r[2] + 0x25cu));
        c->r[4] -= 4; wr32(c->r[4], 0x64be24u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64be1eu; recomp_jump(c, 0x64be24u); return;
}
__attribute__((noinline)) void fn_0064be24(X86 *RECOMP_CTX c) {
    {   /* 0064be24 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64be26u; recomp_jump(c, 0x64bcafu); return; }  /* 0064be26 JNE 0x64bcaf */
    c->eip = 0x64be26u; recomp_jump(c, 0x64be2cu); return;
}
__attribute__((noinline)) void fn_0064be2c(X86 *RECOMP_CTX c) {
    {   /* 0064be2c PUSH 0x3 */
        uint32_t v_ = 0x3u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 0064be2e MOV ECX,EBP */
    {   /* 0064be30 CALL 0x469eb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64be35u);
        recomp_call(c, 0x469eb0u);
    }
    c->eip = 0x64be30u; recomp_jump(c, 0x64be35u); return;
}
__attribute__((noinline)) void fn_0064be35(X86 *RECOMP_CTX c) {
    {   /* 0064be35 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 0064be36 CALL 0x5106a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x64be3bu);
        recomp_call(c, 0x5106a0u);
    }
    c->eip = 0x64be36u; recomp_jump(c, 0x64be3bu); return;
}
__attribute__((noinline)) void fn_0064be3b(X86 *RECOMP_CTX c) {
    {   /* 0064be3b ADD ESP,0x4 */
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
    {   /* 0064be3e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64be40u; recomp_jump(c, 0x64be7bu); return; }  /* 0064be40 JNE 0x64be7b */
    c->eip = 0x64be40u; recomp_jump(c, 0x64be42u); return;
}
__attribute__((noinline)) void fn_0064be42(X86 *RECOMP_CTX c) {
    {   /* 0064be42 CMP dword ptr [0xae4748],0x2 */
        uint32_t ad_ = 0xae4748u;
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
    if (c->eflags_zf) { c->eip = 0x64be49u; recomp_jump(c, 0x64be7bu); return; }  /* 0064be49 JE 0x64be7b */
    c->eip = 0x64be49u; recomp_jump(c, 0x64be4bu); return;
}
__attribute__((noinline)) void fn_0064be4b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064be4b MOV ECX,dword ptr [ESI + 0x58] */
    c->r[0] = rd32(c->r[1]);  /* 0064be4e MOV EAX,dword ptr [ECX] */
    {   /* 0064be50 CALL dword ptr [EAX + 0x134] */
        uint32_t t_ = rd32((c->r[0] + 0x134u));
        c->r[4] -= 4; wr32(c->r[4], 0x64be56u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64be50u; recomp_jump(c, 0x64be56u); return;
}
__attribute__((noinline)) void fn_0064be56(X86 *RECOMP_CTX c) {
    {   /* 0064be56 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64be58u; recomp_jump(c, 0x64be7bu); return; }  /* 0064be58 JNE 0x64be7b */
    c->eip = 0x64be58u; recomp_jump(c, 0x64be5au); return;
}
__attribute__((noinline)) void fn_0064be5a(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 0064be5a MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 0064be5d MOV EDX,dword ptr [ECX] */
    {   /* 0064be5f CALL dword ptr [EDX + 0x138] */
        uint32_t t_ = rd32((c->r[2] + 0x138u));
        c->r[4] -= 4; wr32(c->r[4], 0x64be65u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x64be5fu; recomp_jump(c, 0x64be65u); return;
}
__attribute__((noinline)) void fn_0064be65(X86 *RECOMP_CTX c) {
    {   /* 0064be65 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64be67u; recomp_jump(c, 0x64be7bu); return; }  /* 0064be67 JNE 0x64be7b */
    c->eip = 0x64be67u; recomp_jump(c, 0x64be69u); return;
}
__attribute__((noinline)) void fn_0064be69(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32(0xad7ee4u);
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(0xae474cu);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    {   /* 0064be75 FSTP float ptr [0xae474c] */
        wrf32(0xae474cu, reob_x87_store(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x64be75u; recomp_jump(c, 0x64be7bu); return;
}
__attribute__((noinline)) void fn_0064be7b(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xae474cu));  /* 0064be7b FLD float ptr [0xae474c] */
    {   /* 0064be81 FCOMP float ptr [0xadcb88] */
        fcom(c, ST(c, 0), (double)rdf32(0xadcb88u));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 0064be87 FNSTSW AX */
    {   /* 0064be89 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x64be8cu; recomp_jump(c, 0x64bcaau); return; }  /* 0064be8c JNE 0x64bcaa */
    c->eip = 0x64be8cu; recomp_jump(c, 0x64be92u); return;
}
__attribute__((noinline)) void fn_0064be92(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 0064be92 MOV ECX,ESI */
    {   /* 0064be94 CALL 0x5d2450 */
        c->r[4] -= 4; wr32(c->r[4], 0x64be99u);
        recomp_call(c, 0x5d2450u);
    }
    c->eip = 0x64be94u; recomp_jump(c, 0x64be99u); return;
}
bool unit_0064b8ea(X86* c, uint32_t va) {
    switch (va) {
    case 0x64b8ea: fn_0064b8ea(c); return true;
    case 0x64b900: fn_0064b900(c); return true;
    case 0x64b90c: fn_0064b90c(c); return true;
    case 0x64b91a: fn_0064b91a(c); return true;
    case 0x64b921: fn_0064b921(c); return true;
    case 0x64b925: fn_0064b925(c); return true;
    case 0x64b92d: fn_0064b92d(c); return true;
    case 0x64b937: fn_0064b937(c); return true;
    case 0x64b938: fn_0064b938(c); return true;
    case 0x64b93e: fn_0064b93e(c); return true;
    case 0x64b945: fn_0064b945(c); return true;
    case 0x64b951: fn_0064b951(c); return true;
    case 0x64b95b: fn_0064b95b(c); return true;
    case 0x64b966: fn_0064b966(c); return true;
    case 0x64b968: fn_0064b968(c); return true;
    case 0x64b96d: fn_0064b96d(c); return true;
    case 0x64b970: fn_0064b970(c); return true;
    case 0x64b977: fn_0064b977(c); return true;
    case 0x64b980: fn_0064b980(c); return true;
    case 0x64b987: fn_0064b987(c); return true;
    case 0x64b98d: fn_0064b98d(c); return true;
    case 0x64b991: fn_0064b991(c); return true;
    case 0x64b997: fn_0064b997(c); return true;
    case 0x64b9a0: fn_0064b9a0(c); return true;
    case 0x64b9aa: fn_0064b9aa(c); return true;
    case 0x64b9b6: fn_0064b9b6(c); return true;
    case 0x64b9ba: fn_0064b9ba(c); return true;
    case 0x64b9c5: fn_0064b9c5(c); return true;
    case 0x64b9c9: fn_0064b9c9(c); return true;
    case 0x64b9d4: fn_0064b9d4(c); return true;
    case 0x64b9d8: fn_0064b9d8(c); return true;
    case 0x64b9e1: fn_0064b9e1(c); return true;
    case 0x64b9e6: fn_0064b9e6(c); return true;
    case 0x64b9ef: fn_0064b9ef(c); return true;
    case 0x64b9f8: fn_0064b9f8(c); return true;
    case 0x64ba00: fn_0064ba00(c); return true;
    case 0x64ba13: fn_0064ba13(c); return true;
    case 0x64ba3c: fn_0064ba3c(c); return true;
    case 0x64ba40: fn_0064ba40(c); return true;
    case 0x64ba49: fn_0064ba49(c); return true;
    case 0x64ba50: fn_0064ba50(c); return true;
    case 0x64ba55: fn_0064ba55(c); return true;
    case 0x64ba60: fn_0064ba60(c); return true;
    case 0x64ba64: fn_0064ba64(c); return true;
    case 0x64ba6f: fn_0064ba6f(c); return true;
    case 0x64ba73: fn_0064ba73(c); return true;
    case 0x64ba7d: fn_0064ba7d(c); return true;
    case 0x64ba8a: fn_0064ba8a(c); return true;
    case 0x64ba97: fn_0064ba97(c); return true;
    case 0x64baa0: fn_0064baa0(c); return true;
    case 0x64baa6: fn_0064baa6(c); return true;
    case 0x64bab1: fn_0064bab1(c); return true;
    case 0x64baba: fn_0064baba(c); return true;
    case 0x64bac0: fn_0064bac0(c); return true;
    case 0x64bacb: fn_0064bacb(c); return true;
    case 0x64bad6: fn_0064bad6(c); return true;
    case 0x64bade: fn_0064bade(c); return true;
    case 0x64bae3: fn_0064bae3(c); return true;
    case 0x64baec: fn_0064baec(c); return true;
    case 0x64baf3: fn_0064baf3(c); return true;
    case 0x64baf8: fn_0064baf8(c); return true;
    case 0x64bb01: fn_0064bb01(c); return true;
    case 0x64bb0a: fn_0064bb0a(c); return true;
    case 0x64bb2a: fn_0064bb2a(c); return true;
    case 0x64bb2f: fn_0064bb2f(c); return true;
    case 0x64bb38: fn_0064bb38(c); return true;
    case 0x64bb40: fn_0064bb40(c); return true;
    case 0x64bb47: fn_0064bb47(c); return true;
    case 0x64bb51: fn_0064bb51(c); return true;
    case 0x64bb61: fn_0064bb61(c); return true;
    case 0x64bb70: fn_0064bb70(c); return true;
    case 0x64bb7b: fn_0064bb7b(c); return true;
    case 0x64bb7f: fn_0064bb7f(c); return true;
    case 0x64bb86: fn_0064bb86(c); return true;
    case 0x64bb8b: fn_0064bb8b(c); return true;
    case 0x64bb94: fn_0064bb94(c); return true;
    case 0x64bb9d: fn_0064bb9d(c); return true;
    case 0x64bba7: fn_0064bba7(c); return true;
    case 0x64bbaf: fn_0064bbaf(c); return true;
    case 0x64bbb6: fn_0064bbb6(c); return true;
    case 0x64bbc0: fn_0064bbc0(c); return true;
    case 0x64bbd1: fn_0064bbd1(c); return true;
    case 0x64bbe2: fn_0064bbe2(c); return true;
    case 0x64bbed: fn_0064bbed(c); return true;
    case 0x64bbf5: fn_0064bbf5(c); return true;
    case 0x64bc02: fn_0064bc02(c); return true;
    case 0x64bc0d: fn_0064bc0d(c); return true;
    case 0x64bc11: fn_0064bc11(c); return true;
    case 0x64bc1a: fn_0064bc1a(c); return true;
    case 0x64bc1f: fn_0064bc1f(c); return true;
    case 0x64bc2a: fn_0064bc2a(c); return true;
    case 0x64bc2e: fn_0064bc2e(c); return true;
    case 0x64bc35: fn_0064bc35(c); return true;
    case 0x64bc3a: fn_0064bc3a(c); return true;
    case 0x64bc41: fn_0064bc41(c); return true;
    case 0x64bc46: fn_0064bc46(c); return true;
    case 0x64bc4f: fn_0064bc4f(c); return true;
    case 0x64bc54: fn_0064bc54(c); return true;
    case 0x64bc71: fn_0064bc71(c); return true;
    case 0x64bc7a: fn_0064bc7a(c); return true;
    case 0x64bc80: fn_0064bc80(c); return true;
    case 0x64bc8b: fn_0064bc8b(c); return true;
    case 0x64bc92: fn_0064bc92(c); return true;
    case 0x64bc96: fn_0064bc96(c); return true;
    case 0x64bca0: fn_0064bca0(c); return true;
    case 0x64bcaa: fn_0064bcaa(c); return true;
    case 0x64bcaf: fn_0064bcaf(c); return true;
    case 0x64bcbb: fn_0064bcbb(c); return true;
    case 0x64bcc2: fn_0064bcc2(c); return true;
    case 0x64bcc7: fn_0064bcc7(c); return true;
    case 0x64bcd0: fn_0064bcd0(c); return true;
    case 0x64bcd7: fn_0064bcd7(c); return true;
    case 0x64bcdb: fn_0064bcdb(c); return true;
    case 0x64bce6: fn_0064bce6(c); return true;
    case 0x64bcea: fn_0064bcea(c); return true;
    case 0x64bcf5: fn_0064bcf5(c); return true;
    case 0x64bcf9: fn_0064bcf9(c); return true;
    case 0x64bd00: fn_0064bd00(c); return true;
    case 0x64bd04: fn_0064bd04(c); return true;
    case 0x64bd0d: fn_0064bd0d(c); return true;
    case 0x64bd12: fn_0064bd12(c); return true;
    case 0x64bd17: fn_0064bd17(c); return true;
    case 0x64bd22: fn_0064bd22(c); return true;
    case 0x64bd29: fn_0064bd29(c); return true;
    case 0x64bd31: fn_0064bd31(c); return true;
    case 0x64bd3c: fn_0064bd3c(c); return true;
    case 0x64bd44: fn_0064bd44(c); return true;
    case 0x64bd4e: fn_0064bd4e(c); return true;
    case 0x64bd60: fn_0064bd60(c); return true;
    case 0x64bd71: fn_0064bd71(c); return true;
    case 0x64bd7c: fn_0064bd7c(c); return true;
    case 0x64bd84: fn_0064bd84(c); return true;
    case 0x64bd8f: fn_0064bd8f(c); return true;
    case 0x64bd97: fn_0064bd97(c); return true;
    case 0x64bda4: fn_0064bda4(c); return true;
    case 0x64bdaf: fn_0064bdaf(c); return true;
    case 0x64bdb3: fn_0064bdb3(c); return true;
    case 0x64bdba: fn_0064bdba(c); return true;
    case 0x64bdbf: fn_0064bdbf(c); return true;
    case 0x64bdc6: fn_0064bdc6(c); return true;
    case 0x64bdcb: fn_0064bdcb(c); return true;
    case 0x64bdd4: fn_0064bdd4(c); return true;
    case 0x64bdd9: fn_0064bdd9(c); return true;
    case 0x64bdf6: fn_0064bdf6(c); return true;
    case 0x64be1a: fn_0064be1a(c); return true;
    case 0x64be24: fn_0064be24(c); return true;
    case 0x64be2c: fn_0064be2c(c); return true;
    case 0x64be35: fn_0064be35(c); return true;
    case 0x64be3b: fn_0064be3b(c); return true;
    case 0x64be42: fn_0064be42(c); return true;
    case 0x64be4b: fn_0064be4b(c); return true;
    case 0x64be56: fn_0064be56(c); return true;
    case 0x64be5a: fn_0064be5a(c); return true;
    case 0x64be65: fn_0064be65(c); return true;
    case 0x64be69: fn_0064be69(c); return true;
    case 0x64be7b: fn_0064be7b(c); return true;
    case 0x64be92: fn_0064be92(c); return true;
    default: return false;
    }
}
