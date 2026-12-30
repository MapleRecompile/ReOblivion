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
__attribute__((noinline)) void fn_004ae526(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 004ae526 MOV EAX,dword ptr [ECX] */
    {   /* 004ae528 CALL dword ptr [EAX + 0x354] */
        uint32_t t_ = rd32((c->r[0] + 0x354u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ae52eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ae528u; recomp_jump(c, 0x4ae52eu); return;
}
__attribute__((noinline)) void fn_004ae52e(X86 *RECOMP_CTX c) {
    {   /* 004ae52e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae530u; recomp_jump(c, 0x4ae576u); return; }  /* 004ae530 JE 0x4ae576 */
    c->eip = 0x4ae530u; recomp_jump(c, 0x4ae532u); return;
}
__attribute__((noinline)) void fn_004ae532(X86 *RECOMP_CTX c) {
    {   /* 004ae532 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae534u; recomp_jump(c, 0x4ae5a4u); return; }  /* 004ae534 JE 0x4ae5a4 */
    c->eip = 0x4ae534u; recomp_jump(c, 0x4ae536u); return;
}
__attribute__((noinline)) void fn_004ae536(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x20u));  /* 004ae536 MOV EAX,dword ptr [ESP + 0x20] */
    {   /* 004ae53a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae53cu; recomp_jump(c, 0x4ae5a4u); return; }  /* 004ae53c JE 0x4ae5a4 */
    c->eip = 0x4ae53cu; recomp_jump(c, 0x4ae53eu); return;
}
__attribute__((noinline)) void fn_004ae53e(X86 *RECOMP_CTX c) {
    {   /* 004ae53e CMP byte ptr [EAX],0x64 */
        uint32_t ad_ = c->r[0];
        uint32_t a_ = rd8(ad_), b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae541u; recomp_jump(c, 0x4ae5a4u); return; }  /* 004ae541 JE 0x4ae5a4 */
    c->eip = 0x4ae541u; recomp_jump(c, 0x4ae543u); return;
}
__attribute__((noinline)) void fn_004ae543(X86 *RECOMP_CTX c) {
    {   /* 004ae543 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae545u; recomp_jump(c, 0x4ae4a4u); return; }  /* 004ae545 JE 0x4ae4a4 */
    c->eip = 0x4ae545u; recomp_jump(c, 0x4ae54bu); return;
}
__attribute__((noinline)) void fn_004ae54b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004ae54b MOV ECX,EBP */
    {   /* 004ae54d CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae552u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x4ae54du; recomp_jump(c, 0x4ae552u); return;
}
__attribute__((noinline)) void fn_004ae552(X86 *RECOMP_CTX c) {
    {   /* 004ae552 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae554u; recomp_jump(c, 0x4ae4a4u); return; }  /* 004ae554 JE 0x4ae4a4 */
    c->eip = 0x4ae554u; recomp_jump(c, 0x4ae55au); return;
}
__attribute__((noinline)) void fn_004ae55a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004ae55a MOV ECX,EBP */
    {   /* 004ae55c CALL 0x4c06c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae561u);
        recomp_call(c, 0x4c06c0u);
    }
    c->eip = 0x4ae55cu; recomp_jump(c, 0x4ae561u); return;
}
__attribute__((noinline)) void fn_004ae561(X86 *RECOMP_CTX c) {
    {   /* 004ae561 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae563u; recomp_jump(c, 0x4ae5a4u); return; }  /* 004ae563 JE 0x4ae5a4 */
    c->eip = 0x4ae563u; recomp_jump(c, 0x4ae565u); return;
}
__attribute__((noinline)) void fn_004ae565(X86 *RECOMP_CTX c) {
    {   /* 004ae565 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ae566 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr8((c->r[4] + 0xbu), (uint8_t)(0x1u));  /* 004ae567 MOV byte ptr [ESP + 0xb],0x1 */
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xbu))) & 0xffu);  /* 004ae56c MOV AL,byte ptr [ESP + 0xb] */
    {   /* 004ae570 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004ae571 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004ae572 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ae575 RET */
}
__attribute__((noinline)) void fn_004ae576(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ae576 MOV ECX,ESI */
    {   /* 004ae578 CALL 0x5d2270 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae57du);
        recomp_call(c, 0x5d2270u);
    }
    c->eip = 0x4ae578u; recomp_jump(c, 0x4ae57du); return;
}
__attribute__((noinline)) void fn_004ae57d(X86 *RECOMP_CTX c) {
    {   /* 004ae57d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae57fu; recomp_jump(c, 0x4ae5a4u); return; }  /* 004ae57f JE 0x4ae5a4 */
    c->eip = 0x4ae57fu; recomp_jump(c, 0x4ae581u); return;
}
__attribute__((noinline)) void fn_004ae581(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 004ae581 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 004ae584 MOV EDX,dword ptr [ECX] */
    {   /* 004ae586 CALL dword ptr [EDX + 0xc8] */
        uint32_t t_ = rd32((c->r[2] + 0xc8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ae58cu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ae586u; recomp_jump(c, 0x4ae58cu); return;
}
__attribute__((noinline)) void fn_004ae58c(X86 *RECOMP_CTX c) {
    {   /* 004ae58c CMP EAX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae592u; recomp_jump(c, 0x4ae5a4u); return; }  /* 004ae592 JNE 0x4ae5a4 */
    c->eip = 0x4ae592u; recomp_jump(c, 0x4ae594u); return;
}
__attribute__((noinline)) void fn_004ae594(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ae594 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ae596 MOV ECX,ESI */
    {   /* 004ae598 CALL dword ptr [EAX + 0x354] */
        uint32_t t_ = rd32((c->r[0] + 0x354u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ae59eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ae598u; recomp_jump(c, 0x4ae59eu); return;
}
__attribute__((noinline)) void fn_004ae59e(X86 *RECOMP_CTX c) {
    {   /* 004ae59e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ae5a0 MOV AL,0x1 */
    if (!c->eflags_zf) { c->eip = 0x4ae5a2u; recomp_jump(c, 0x4ae5a8u); return; }  /* 004ae5a2 JNE 0x4ae5a8 */
    c->eip = 0x4ae5a2u; recomp_jump(c, 0x4ae5a4u); return;
}
__attribute__((noinline)) void fn_004ae5a4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x13u))) & 0xffu);  /* 004ae5a4 MOV AL,byte ptr [ESP + 0x13] */
    c->eip = 0x4ae5a4u; recomp_jump(c, 0x4ae5a8u); return;
}
__attribute__((noinline)) void fn_004ae5a8(X86 *RECOMP_CTX c) {
    {   /* 004ae5a8 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ae5a9 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004ae5aa POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004ae5ab POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004ae5ac ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ae5af RET */
}
__attribute__((noinline)) void fn_004ae5b0(X86 *RECOMP_CTX c) {
    {   /* 004ae5b0 SUB ESP,0x8 */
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
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004ae5b3 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004ae5b7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae5b8 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 004ae5b9 MOV EDI,dword ptr [ESP + 0x14] */
    {   /* 004ae5bd XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ae5bf CMP EDI,EBP */
        uint32_t a_ = c->r[7], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr8((c->r[4] + 0xbu), (uint8_t)(0x0u));  /* 004ae5c1 MOV byte ptr [ESP + 0xb],0x0 */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[5]));  /* 004ae5c6 MOV dword ptr [ESP + 0xc],EBP */
    wr8(c->r[0], (uint8_t)(0x0u));  /* 004ae5ca MOV byte ptr [EAX],0x0 */
    if (c->eflags_zf) { c->eip = 0x4ae5cdu; recomp_jump(c, 0x4ae7a2u); return; }  /* 004ae5cd JE 0x4ae7a2 */
    c->eip = 0x4ae5cdu; recomp_jump(c, 0x4ae5d3u); return;
}
__attribute__((noinline)) void fn_004ae5d3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004ae5d3 MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004ae5d5 MOV ECX,EDI */
    {   /* 004ae5d7 CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ae5ddu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ae5d7u; recomp_jump(c, 0x4ae5ddu); return;
}
__attribute__((noinline)) void fn_004ae5dd(X86 *RECOMP_CTX c) {
    {   /* 004ae5dd CMP byte ptr [EAX + 0x4],0x18 */
        uint32_t ad_ = (c->r[0] + 0x4u);
        uint32_t a_ = rd8(ad_), b_ = 0x18u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae5e1u; recomp_jump(c, 0x4ae7a2u); return; }  /* 004ae5e1 JNE 0x4ae7a2 */
    c->eip = 0x4ae5e1u; recomp_jump(c, 0x4ae5e7u); return;
}
__attribute__((noinline)) void fn_004ae5e7(X86 *RECOMP_CTX c) {
    {   /* 004ae5e7 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 004ae5e8 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 004ae5ec CMP ESI,EBP */
        uint32_t a_ = c->r[6], b_ = c->r[5];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae5eeu; recomp_jump(c, 0x4ae7a1u); return; }  /* 004ae5ee JE 0x4ae7a1 */
    c->eip = 0x4ae5eeu; recomp_jump(c, 0x4ae5f4u); return;
}
__attribute__((noinline)) void fn_004ae5f4(X86 *RECOMP_CTX c) {
    {   /* 004ae5f4 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ae5f5 MOV ECX,EDI */
    {   /* 004ae5f7 CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae5fcu);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x4ae5f7u; recomp_jump(c, 0x4ae5fcu); return;
}
__attribute__((noinline)) void fn_004ae5fc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004ae5fc MOV ECX,EDI */
    c->r[3] = c->r[0];  /* 004ae5fe MOV EBX,EAX */
    {   /* 004ae600 CALL 0x4cdf00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae605u);
        recomp_call(c, 0x4cdf00u);
    }
    c->eip = 0x4ae600u; recomp_jump(c, 0x4ae605u); return;
}
__attribute__((noinline)) void fn_004ae605(X86 *RECOMP_CTX c) {
    {   /* 004ae605 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 004ae607 MOV dword ptr [ESP + 0x1c],EAX */
    if (c->eflags_zf) { c->eip = 0x4ae60bu; recomp_jump(c, 0x4ae79bu); return; }  /* 004ae60b JE 0x4ae79b */
    c->eip = 0x4ae60bu; recomp_jump(c, 0x4ae611u); return;
}
__attribute__((noinline)) void fn_004ae611(X86 *RECOMP_CTX c) {
    {   /* 004ae611 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae613u; recomp_jump(c, 0x4ae67au); return; }  /* 004ae613 JE 0x4ae67a */
    c->eip = 0x4ae613u; recomp_jump(c, 0x4ae615u); return;
}
__attribute__((noinline)) void fn_004ae615(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 004ae615 MOV ECX,EBX */
    {   /* 004ae617 CALL 0x429d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae61cu);
        recomp_call(c, 0x429d60u);
    }
    c->eip = 0x4ae617u; recomp_jump(c, 0x4ae61cu); return;
}
__attribute__((noinline)) void fn_004ae61c(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004ae61c MOV EBP,EAX */
    {   /* 004ae61e CMP ESI,dword ptr [0xad51d4] */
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
    if (c->eflags_zf) { c->eip = 0x4ae624u; recomp_jump(c, 0x4ae67au); return; }  /* 004ae624 JE 0x4ae67a */
    c->eip = 0x4ae624u; recomp_jump(c, 0x4ae626u); return;
}
__attribute__((noinline)) void fn_004ae626(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ae626 MOV ECX,ESI */
    {   /* 004ae628 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae62du);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4ae628u; recomp_jump(c, 0x4ae62du); return;
}
__attribute__((noinline)) void fn_004ae62d(X86 *RECOMP_CTX c) {
    {   /* 004ae62d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae62fu; recomp_jump(c, 0x4ae67au); return; }  /* 004ae62f JE 0x4ae67a */
    c->eip = 0x4ae62fu; recomp_jump(c, 0x4ae631u); return;
}
__attribute__((noinline)) void fn_004ae631(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ae631 MOV ECX,ESI */
    {   /* 004ae633 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae638u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4ae633u; recomp_jump(c, 0x4ae638u); return;
}
__attribute__((noinline)) void fn_004ae638(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ae638 MOV ECX,EAX */
    {   /* 004ae63a CALL 0x4c0bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae63fu);
        recomp_call(c, 0x4c0bd0u);
    }
    c->eip = 0x4ae63au; recomp_jump(c, 0x4ae63fu); return;
}
__attribute__((noinline)) void fn_004ae63f(X86 *RECOMP_CTX c) {
    {   /* 004ae63f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae641u; recomp_jump(c, 0x4ae67au); return; }  /* 004ae641 JE 0x4ae67a */
    c->eip = 0x4ae641u; recomp_jump(c, 0x4ae643u); return;
}
__attribute__((noinline)) void fn_004ae643(X86 *RECOMP_CTX c) {
    {   /* 004ae643 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ae644 MOV ECX,ESI */
    {   /* 004ae646 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae64bu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4ae646u; recomp_jump(c, 0x4ae64bu); return;
}
__attribute__((noinline)) void fn_004ae64b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ae64b MOV ECX,EAX */
    {   /* 004ae64d CALL 0x4c0d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae652u);
        recomp_call(c, 0x4c0d00u);
    }
    c->eip = 0x4ae64du; recomp_jump(c, 0x4ae652u); return;
}
__attribute__((noinline)) void fn_004ae652(X86 *RECOMP_CTX c) {
    {   /* 004ae652 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae654u; recomp_jump(c, 0x4ae67au); return; }  /* 004ae654 JE 0x4ae67a */
    c->eip = 0x4ae654u; recomp_jump(c, 0x4ae656u); return;
}
__attribute__((noinline)) void fn_004ae656(X86 *RECOMP_CTX c) {
    {   /* 004ae656 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae658u; recomp_jump(c, 0x4ae79bu); return; }  /* 004ae658 JE 0x4ae79b */
    c->eip = 0x4ae658u; recomp_jump(c, 0x4ae65eu); return;
}
__attribute__((noinline)) void fn_004ae65e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004ae65e MOV ECX,EBP */
    {   /* 004ae660 CALL 0x4c0bd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae665u);
        recomp_call(c, 0x4c0bd0u);
    }
    c->eip = 0x4ae660u; recomp_jump(c, 0x4ae665u); return;
}
__attribute__((noinline)) void fn_004ae665(X86 *RECOMP_CTX c) {
    {   /* 004ae665 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae667u; recomp_jump(c, 0x4ae79bu); return; }  /* 004ae667 JE 0x4ae79b */
    c->eip = 0x4ae667u; recomp_jump(c, 0x4ae66du); return;
}
__attribute__((noinline)) void fn_004ae66d(X86 *RECOMP_CTX c) {
    {   /* 004ae66d PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004ae66e MOV ECX,EBP */
    {   /* 004ae670 CALL 0x4c0d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae675u);
        recomp_call(c, 0x4c0d00u);
    }
    c->eip = 0x4ae670u; recomp_jump(c, 0x4ae675u); return;
}
__attribute__((noinline)) void fn_004ae675(X86 *RECOMP_CTX c) {
    c->eip = 0x4ae675u; recomp_jump(c, 0x4ae711u); return;  /* 004ae675 JMP 0x4ae711 */
}
__attribute__((noinline)) void fn_004ae67a(X86 *RECOMP_CTX c) {
    {   /* 004ae67a PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae67c PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ae67d MOV ECX,EDI */
    {   /* 004ae67f CALL 0x4d36a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae684u);
        recomp_call(c, 0x4d36a0u);
    }
    c->eip = 0x4ae67fu; recomp_jump(c, 0x4ae684u); return;
}
__attribute__((noinline)) void fn_004ae684(X86 *RECOMP_CTX c) {
    {   /* 004ae684 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae686u; recomp_jump(c, 0x4ae79bu); return; }  /* 004ae686 JNE 0x4ae79b */
    c->eip = 0x4ae686u; recomp_jump(c, 0x4ae68cu); return;
}
__attribute__((noinline)) void fn_004ae68c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ae68c MOV ECX,ESI */
    {   /* 004ae68e CALL 0x5d4ba0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae693u);
        recomp_call(c, 0x5d4ba0u);
    }
    c->eip = 0x4ae68eu; recomp_jump(c, 0x4ae693u); return;
}
__attribute__((noinline)) void fn_004ae693(X86 *RECOMP_CTX c) {
    {   /* 004ae693 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae695u; recomp_jump(c, 0x4ae6a6u); return; }  /* 004ae695 JE 0x4ae6a6 */
    c->eip = 0x4ae695u; recomp_jump(c, 0x4ae697u); return;
}
__attribute__((noinline)) void fn_004ae697(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ae697 MOV ECX,ESI */
    {   /* 004ae699 CALL 0x5d4ad0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae69eu);
        recomp_call(c, 0x5d4ad0u);
    }
    c->eip = 0x4ae699u; recomp_jump(c, 0x4ae69eu); return;
}
__attribute__((noinline)) void fn_004ae69e(X86 *RECOMP_CTX c) {
    {   /* 004ae69e TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae6a0u; recomp_jump(c, 0x4ae79bu); return; }  /* 004ae6a0 JNE 0x4ae79b */
    c->eip = 0x4ae6a0u; recomp_jump(c, 0x4ae6a6u); return;
}
__attribute__((noinline)) void fn_004ae6a6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004ae6a6 MOV ECX,dword ptr [0xad51d4] */
    {   /* 004ae6ac CMP ESI,ECX */
        uint32_t a_ = c->r[6], b_ = c->r[1];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae6aeu; recomp_jump(c, 0x4ae6e9u); return; }  /* 004ae6ae JNE 0x4ae6e9 */
    c->eip = 0x4ae6aeu; recomp_jump(c, 0x4ae6b0u); return;
}
__attribute__((noinline)) void fn_004ae6b0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[1]);  /* 004ae6b0 MOV EAX,dword ptr [ECX] */
    {   /* 004ae6b2 CALL dword ptr [EAX + 0x354] */
        uint32_t t_ = rd32((c->r[0] + 0x354u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ae6b8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ae6b2u; recomp_jump(c, 0x4ae6b8u); return;
}
__attribute__((noinline)) void fn_004ae6b8(X86 *RECOMP_CTX c) {
    {   /* 004ae6b8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae6bau; recomp_jump(c, 0x4ae6e9u); return; }  /* 004ae6ba JE 0x4ae6e9 */
    c->eip = 0x4ae6bau; recomp_jump(c, 0x4ae6bcu); return;
}
__attribute__((noinline)) void fn_004ae6bc(X86 *RECOMP_CTX c) {
    {   /* 004ae6bc TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae6beu; recomp_jump(c, 0x4ae719u); return; }  /* 004ae6be JE 0x4ae719 */
    c->eip = 0x4ae6beu; recomp_jump(c, 0x4ae6c0u); return;
}
__attribute__((noinline)) void fn_004ae6c0(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004ae6c0 MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 004ae6c4 CMP byte ptr [ECX],0x64 */
        uint32_t ad_ = c->r[1];
        uint32_t a_ = rd8(ad_), b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae6c7u; recomp_jump(c, 0x4ae719u); return; }  /* 004ae6c7 JE 0x4ae719 */
    c->eip = 0x4ae6c7u; recomp_jump(c, 0x4ae6c9u); return;
}
__attribute__((noinline)) void fn_004ae6c9(X86 *RECOMP_CTX c) {
    {   /* 004ae6c9 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae6cbu; recomp_jump(c, 0x4ae79bu); return; }  /* 004ae6cb JE 0x4ae79b */
    c->eip = 0x4ae6cbu; recomp_jump(c, 0x4ae6d1u); return;
}
__attribute__((noinline)) void fn_004ae6d1(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004ae6d1 MOV ECX,EBP */
    {   /* 004ae6d3 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae6d8u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x4ae6d3u; recomp_jump(c, 0x4ae6d8u); return;
}
__attribute__((noinline)) void fn_004ae6d8(X86 *RECOMP_CTX c) {
    {   /* 004ae6d8 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae6dau; recomp_jump(c, 0x4ae79bu); return; }  /* 004ae6da JE 0x4ae79b */
    c->eip = 0x4ae6dau; recomp_jump(c, 0x4ae6e0u); return;
}
__attribute__((noinline)) void fn_004ae6e0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004ae6e0 MOV ECX,EBP */
    {   /* 004ae6e2 CALL 0x4c06c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae6e7u);
        recomp_call(c, 0x4c06c0u);
    }
    c->eip = 0x4ae6e2u; recomp_jump(c, 0x4ae6e7u); return;
}
__attribute__((noinline)) void fn_004ae6e7(X86 *RECOMP_CTX c) {
    c->eip = 0x4ae6e7u; recomp_jump(c, 0x4ae711u); return;  /* 004ae6e7 JMP 0x4ae711 */
}
__attribute__((noinline)) void fn_004ae6e9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004ae6e9 MOV ECX,ESI */
    {   /* 004ae6eb CALL 0x5d2270 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae6f0u);
        recomp_call(c, 0x5d2270u);
    }
    c->eip = 0x4ae6ebu; recomp_jump(c, 0x4ae6f0u); return;
}
__attribute__((noinline)) void fn_004ae6f0(X86 *RECOMP_CTX c) {
    {   /* 004ae6f0 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae6f2u; recomp_jump(c, 0x4ae719u); return; }  /* 004ae6f2 JE 0x4ae719 */
    c->eip = 0x4ae6f2u; recomp_jump(c, 0x4ae6f4u); return;
}
__attribute__((noinline)) void fn_004ae6f4(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x58u));  /* 004ae6f4 MOV ECX,dword ptr [ESI + 0x58] */
    c->r[2] = rd32(c->r[1]);  /* 004ae6f7 MOV EDX,dword ptr [ECX] */
    {   /* 004ae6f9 CALL dword ptr [EDX + 0xc8] */
        uint32_t t_ = rd32((c->r[2] + 0xc8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ae6ffu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ae6f9u; recomp_jump(c, 0x4ae6ffu); return;
}
__attribute__((noinline)) void fn_004ae6ff(X86 *RECOMP_CTX c) {
    {   /* 004ae6ff CMP EAX,dword ptr [0xad51d4] */
        uint32_t a_ = c->r[0], b_ = rd32(0xad51d4u);
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae705u; recomp_jump(c, 0x4ae719u); return; }  /* 004ae705 JNE 0x4ae719 */
    c->eip = 0x4ae705u; recomp_jump(c, 0x4ae707u); return;
}
__attribute__((noinline)) void fn_004ae707(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004ae707 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004ae709 MOV ECX,ESI */
    {   /* 004ae70b CALL dword ptr [EAX + 0x354] */
        uint32_t t_ = rd32((c->r[0] + 0x354u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ae711u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ae70bu; recomp_jump(c, 0x4ae711u); return;
}
__attribute__((noinline)) void fn_004ae711(X86 *RECOMP_CTX c) {
    {   /* 004ae711 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae713u; recomp_jump(c, 0x4ae79bu); return; }  /* 004ae713 JNE 0x4ae79b */
    c->eip = 0x4ae713u; recomp_jump(c, 0x4ae719u); return;
}
__attribute__((noinline)) void fn_004ae719(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004ae719 MOV ECX,EDI */
    {   /* 004ae71b CALL 0x4cdf00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae720u);
        recomp_call(c, 0x4cdf00u);
    }
    c->eip = 0x4ae71bu; recomp_jump(c, 0x4ae720u); return;
}
__attribute__((noinline)) void fn_004ae720(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004ae720 MOV EDI,EAX */
    {   /* 004ae722 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae724u; recomp_jump(c, 0x4ae79bu); return; }  /* 004ae724 JE 0x4ae79b */
    c->eip = 0x4ae724u; recomp_jump(c, 0x4ae726u); return;
}
__attribute__((noinline)) void fn_004ae726(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004ae726 MOV ECX,EDI */
    {   /* 004ae728 CALL 0x427950 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae72du);
        recomp_call(c, 0x427950u);
    }
    c->eip = 0x4ae728u; recomp_jump(c, 0x4ae72du); return;
}
__attribute__((noinline)) void fn_004ae72d(X86 *RECOMP_CTX c) {
    {   /* 004ae72d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae72fu; recomp_jump(c, 0x4ae79bu); return; }  /* 004ae72f JE 0x4ae79b */
    c->eip = 0x4ae72fu; recomp_jump(c, 0x4ae731u); return;
}
__attribute__((noinline)) void fn_004ae731(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 004ae731 MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 004ae734 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae736u; recomp_jump(c, 0x4ae74fu); return; }  /* 004ae736 JE 0x4ae74f */
    c->eip = 0x4ae736u; recomp_jump(c, 0x4ae738u); return;
}
__attribute__((noinline)) void fn_004ae738(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x14u);  /* 004ae738 LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 004ae73c PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae73d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae73f PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae741 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae743 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ae744 MOV ECX,ESI */
    {   /* 004ae746 CALL 0x5d3820 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae74bu);
        recomp_call(c, 0x5d3820u);
    }
    c->eip = 0x4ae746u; recomp_jump(c, 0x4ae74bu); return;
}
__attribute__((noinline)) void fn_004ae74b(X86 *RECOMP_CTX c) {
    {   /* 004ae74b TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae74du; recomp_jump(c, 0x4ae79bu); return; }  /* 004ae74d JNE 0x4ae79b */
    c->eip = 0x4ae74du; recomp_jump(c, 0x4ae74fu); return;
}
__attribute__((noinline)) void fn_004ae74f(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004ae74f MOV ECX,EDI */
    {   /* 004ae751 CALL 0x427900 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae756u);
        recomp_call(c, 0x427900u);
    }
    c->eip = 0x4ae751u; recomp_jump(c, 0x4ae756u); return;
}
__attribute__((noinline)) void fn_004ae756(X86 *RECOMP_CTX c) {
    {   /* 004ae756 CMP EAX,0x64 */
        uint32_t a_ = c->r[0], b_ = 0x64u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_sf == c->eflags_of) { c->eip = 0x4ae759u; recomp_jump(c, 0x4ae7a0u); return; }  /* 004ae759 JGE 0x4ae7a0 */
    c->eip = 0x4ae759u; recomp_jump(c, 0x4ae75bu); return;
}
__attribute__((noinline)) void fn_004ae75b(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xadb498u);  /* 004ae75b MOV EAX,dword ptr [0xadb498] */
    c->r[2] = (c->r[4] + 0x14u);  /* 004ae760 LEA EDX,dword ptr [ESP + 0x14] */
    {   /* 004ae764 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae765 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae767 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae769 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae76b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ae76c MOV ECX,ESI */
    {   /* 004ae76e CALL 0x5d3820 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae773u);
        recomp_call(c, 0x5d3820u);
    }
    c->eip = 0x4ae76eu; recomp_jump(c, 0x4ae773u); return;
}
__attribute__((noinline)) void fn_004ae773(X86 *RECOMP_CTX c) {
    {   /* 004ae773 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae775u; recomp_jump(c, 0x4ae794u); return; }  /* 004ae775 JNE 0x4ae794 */
    c->eip = 0x4ae775u; recomp_jump(c, 0x4ae777u); return;
}
__attribute__((noinline)) void fn_004ae777(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadb49cu);  /* 004ae777 MOV EDX,dword ptr [0xadb49c] */
    c->r[1] = (c->r[4] + 0x14u);  /* 004ae77d LEA ECX,dword ptr [ESP + 0x14] */
    {   /* 004ae781 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae782 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae784 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae786 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae788 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004ae789 MOV ECX,ESI */
    {   /* 004ae78b CALL 0x5d3820 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae790u);
        recomp_call(c, 0x5d3820u);
    }
    c->eip = 0x4ae78bu; recomp_jump(c, 0x4ae790u); return;
}
__attribute__((noinline)) void fn_004ae790(X86 *RECOMP_CTX c) {
    {   /* 004ae790 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae792u; recomp_jump(c, 0x4ae7a0u); return; }  /* 004ae792 JE 0x4ae7a0 */
    c->eip = 0x4ae792u; recomp_jump(c, 0x4ae794u); return;
}
__attribute__((noinline)) void fn_004ae794(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 004ae794 MOV EAX,dword ptr [ESP + 0x24] */
    wr8(c->r[0], (uint8_t)(0x1u));  /* 004ae798 MOV byte ptr [EAX],0x1 */
    c->eip = 0x4ae798u; recomp_jump(c, 0x4ae79bu); return;
}
__attribute__((noinline)) void fn_004ae79b(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x13u), (uint8_t)(0x1u));  /* 004ae79b MOV byte ptr [ESP + 0x13],0x1 */
    c->eip = 0x4ae79bu; recomp_jump(c, 0x4ae7a0u); return;
}
__attribute__((noinline)) void fn_004ae7a0(X86 *RECOMP_CTX c) {
    {   /* 004ae7a0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x4ae7a0u; recomp_jump(c, 0x4ae7a1u); return;
}
__attribute__((noinline)) void fn_004ae7a1(X86 *RECOMP_CTX c) {
    {   /* 004ae7a1 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4ae7a1u; recomp_jump(c, 0x4ae7a2u); return;
}
__attribute__((noinline)) void fn_004ae7a2(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xbu))) & 0xffu);  /* 004ae7a2 MOV AL,byte ptr [ESP + 0xb] */
    {   /* 004ae7a6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ae7a7 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004ae7a8 ADD ESP,0x8 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ae7ab RET */
}
__attribute__((noinline)) void fn_004ae820(X86 *RECOMP_CTX c) {
    {   /* 004ae820 CALL 0x56d100 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae825u);
        recomp_call(c, 0x56d100u);
    }
    c->eip = 0x4ae820u; recomp_jump(c, 0x4ae825u); return;
}
__attribute__((noinline)) void fn_004ae825(X86 *RECOMP_CTX c) {
    {   /* 004ae825 CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae827u; recomp_jump(c, 0x4ae84au); return; }  /* 004ae827 JNE 0x4ae84a */
    c->eip = 0x4ae827u; recomp_jump(c, 0x4ae829u); return;
}
__attribute__((noinline)) void fn_004ae829(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51d4u);  /* 004ae829 MOV EAX,dword ptr [0xad51d4] */
    c->r[1] = rd32(0xadac5cu);  /* 004ae82e MOV ECX,dword ptr [0xadac5c] */
    {   /* 004ae834 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae836 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae838 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae83a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae83b CALL 0x4d2580 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae840u);
        recomp_call(c, 0x4d2580u);
    }
    c->eip = 0x4ae83bu; recomp_jump(c, 0x4ae840u); return;
}
__attribute__((noinline)) void fn_004ae840(X86 *RECOMP_CTX c) {
    wr32(0xadac5cu, (uint32_t)(0x0u));  /* 004ae840 MOV dword ptr [0xadac5c],0x0 */
    c->eip = 0x4ae840u; recomp_jump(c, 0x4ae84au); return;
}
__attribute__((noinline)) void fn_004ae84a(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ae84a RET */
}
__attribute__((noinline)) void fn_004ae850(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004ae850 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004ae854 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae855 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ae857 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae859u; recomp_jump(c, 0x4ae895u); return; }  /* 004ae859 JE 0x4ae895 */
    c->eip = 0x4ae859u; recomp_jump(c, 0x4ae85bu); return;
}
__attribute__((noinline)) void fn_004ae85b(X86 *RECOMP_CTX c) {
    c->r[1] = (uint32_t)(rd8((c->r[0] + 0x4u)));  /* 004ae85b MOVZX ECX,byte ptr [EAX + 0x4] */
    {   /* 004ae85f CMP ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae862u; recomp_jump(c, 0x4ae86du); return; }  /* 004ae862 JE 0x4ae86d */
    c->eip = 0x4ae862u; recomp_jump(c, 0x4ae864u); return;
}
__attribute__((noinline)) void fn_004ae864(X86 *RECOMP_CTX c) {
    {   /* 004ae864 CMP ECX,0x35 */
        uint32_t a_ = c->r[1], b_ = 0x35u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae867u; recomp_jump(c, 0x4ae895u); return; }  /* 004ae867 JNE 0x4ae895 */
    c->eip = 0x4ae867u; recomp_jump(c, 0x4ae869u); return;
}
__attribute__((noinline)) void fn_004ae869(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ae869 MOV AL,0x1 */
    {   /* 004ae86b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ae86c RET */
}
__attribute__((noinline)) void fn_004ae86d(X86 *RECOMP_CTX c) {
    {   /* 004ae86d PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae86f PUSH 0xaaf724 */
        uint32_t v_ = 0xaaf724u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae874 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae879 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae87b PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae87c CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae881u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4ae87cu; recomp_jump(c, 0x4ae881u); return;
}
__attribute__((noinline)) void fn_004ae881(X86 *RECOMP_CTX c) {
    {   /* 004ae881 ADD ESP,0x14 */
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
    {   /* 004ae884 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae886u; recomp_jump(c, 0x4ae895u); return; }  /* 004ae886 JE 0x4ae895 */
    c->eip = 0x4ae886u; recomp_jump(c, 0x4ae888u); return;
}
__attribute__((noinline)) void fn_004ae888(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ae888 MOV ECX,EAX */
    {   /* 004ae88a CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae88fu);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x4ae88au; recomp_jump(c, 0x4ae88fu); return;
}
__attribute__((noinline)) void fn_004ae88f(X86 *RECOMP_CTX c) {
    {   /* 004ae88f TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004ae891 MOV AL,0x1 */
    if (!c->eflags_zf) { c->eip = 0x4ae893u; recomp_jump(c, 0x4ae897u); return; }  /* 004ae893 JNE 0x4ae897 */
    c->eip = 0x4ae893u; recomp_jump(c, 0x4ae895u); return;
}
__attribute__((noinline)) void fn_004ae895(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 004ae895 MOV AL,BL */
    c->eip = 0x4ae895u; recomp_jump(c, 0x4ae897u); return;
}
__attribute__((noinline)) void fn_004ae897(X86 *RECOMP_CTX c) {
    {   /* 004ae897 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ae898 RET */
}
__attribute__((noinline)) void fn_004ae8a0(X86 *RECOMP_CTX c) {
    {   /* 004ae8a0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 004ae8a1 MOV EDI,dword ptr [ESP + 0x8] */
    {   /* 004ae8a5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae8a7u; recomp_jump(c, 0x4ae8dcu); return; }  /* 004ae8a7 JE 0x4ae8dc */
    c->eip = 0x4ae8a7u; recomp_jump(c, 0x4ae8a9u); return;
}
__attribute__((noinline)) void fn_004ae8a9(X86 *RECOMP_CTX c) {
    {   /* 004ae8a9 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ae8aa MOV ECX,EDI */
    {   /* 004ae8ac CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae8b1u);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x4ae8acu; recomp_jump(c, 0x4ae8b1u); return;
}
__attribute__((noinline)) void fn_004ae8b1(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004ae8b1 MOV ESI,EAX */
    {   /* 004ae8b3 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae8b5u; recomp_jump(c, 0x4ae8dbu); return; }  /* 004ae8b5 JE 0x4ae8db */
    c->eip = 0x4ae8b5u; recomp_jump(c, 0x4ae8b7u); return;
}
__attribute__((noinline)) void fn_004ae8b7(X86 *RECOMP_CTX c) {
    {   /* 004ae8b7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae8b8 CALL 0x669150 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae8bdu);
        recomp_call(c, 0x669150u);
    }
    c->eip = 0x4ae8b8u; recomp_jump(c, 0x4ae8bdu); return;
}
__attribute__((noinline)) void fn_004ae8bd(X86 *RECOMP_CTX c) {
    {   /* 004ae8bd ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 004ae8c0 MOV ECX,ESI */
    {   /* 004ae8c2 CALL 0x6756b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae8c7u);
        recomp_call(c, 0x6756b0u);
    }
    c->eip = 0x4ae8c2u; recomp_jump(c, 0x4ae8c7u); return;
}
__attribute__((noinline)) void fn_004ae8c7(X86 *RECOMP_CTX c) {
    {   /* 004ae8c7 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae8c9u; recomp_jump(c, 0x4ae8d2u); return; }  /* 004ae8c9 JE 0x4ae8d2 */
    c->eip = 0x4ae8c9u; recomp_jump(c, 0x4ae8cbu); return;
}
__attribute__((noinline)) void fn_004ae8cb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004ae8cb MOV ECX,EAX */
    {   /* 004ae8cd CALL 0x4cde90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae8d2u);
        recomp_call(c, 0x4cde90u);
    }
    c->eip = 0x4ae8cdu; recomp_jump(c, 0x4ae8d2u); return;
}
__attribute__((noinline)) void fn_004ae8d2(X86 *RECOMP_CTX c) {
    {   /* 004ae8d2 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[1] = c->r[7];  /* 004ae8d3 MOV ECX,EDI */
    {   /* 004ae8d5 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = 0x4ae8d6u; recomp_jump(c, 0x4cde90u); return;  /* 004ae8d6 JMP 0x4cde90 */
}
__attribute__((noinline)) void fn_004ae8db(X86 *RECOMP_CTX c) {
    {   /* 004ae8db POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4ae8dbu; recomp_jump(c, 0x4ae8dcu); return;
}
__attribute__((noinline)) void fn_004ae8dc(X86 *RECOMP_CTX c) {
    {   /* 004ae8dc POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ae8dd RET */
}
__attribute__((noinline)) void fn_004ae8e0(X86 *RECOMP_CTX c) {
    {   /* 004ae8e0 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ae8e2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae8e4u; recomp_jump(c, 0x4ae8f3u); return; }  /* 004ae8e4 JE 0x4ae8f3 */
    c->eip = 0x4ae8e4u; recomp_jump(c, 0x4ae8e6u); return;
}
__attribute__((noinline)) void fn_004ae8e6(X86 *RECOMP_CTX c) {
    {   /* 004ae8e6 CMP dword ptr [ECX],0x0 */
        uint32_t ad_ = c->r[1];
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
    if (c->eflags_zf) { c->eip = 0x4ae8e9u; recomp_jump(c, 0x4ae8ecu); return; }  /* 004ae8e9 JE 0x4ae8ec */
    c->eip = 0x4ae8e9u; recomp_jump(c, 0x4ae8ebu); return;
}
__attribute__((noinline)) void fn_004ae8eb(X86 *RECOMP_CTX c) {
    {   /* 004ae8eb INC EAX */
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
    c->eip = 0x4ae8ebu; recomp_jump(c, 0x4ae8ecu); return;
}
__attribute__((noinline)) void fn_004ae8ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[1] + 0x4u));  /* 004ae8ec MOV ECX,dword ptr [ECX + 0x4] */
    {   /* 004ae8ef TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae8f1u; recomp_jump(c, 0x4ae8e6u); return; }  /* 004ae8f1 JNE 0x4ae8e6 */
    c->eip = 0x4ae8f1u; recomp_jump(c, 0x4ae8f3u); return;
}
__attribute__((noinline)) void fn_004ae8f3(X86 *RECOMP_CTX c) {
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ae8f3 RET */
}
__attribute__((noinline)) void fn_004ae900(X86 *RECOMP_CTX c) {
    {   /* 004ae900 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae901 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004ae902 MOV EDI,ECX */
    c->r[0] = rd32((c->r[7] + 0x8u));  /* 004ae904 MOV EAX,dword ptr [EDI + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0x3u);  /* 004ae907 SHR EAX,0x3 */
    {   /* 004ae90a TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae90cu; recomp_jump(c, 0x4ae9dfu); return; }  /* 004ae90c JNE 0x4ae9df */
    c->eip = 0x4ae90cu; recomp_jump(c, 0x4ae912u); return;
}
__attribute__((noinline)) void fn_004ae912(X86 *RECOMP_CTX c) {
    {   /* 004ae912 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae913 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae914 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x48u);  /* 004ae915 LEA ECX,dword ptr [EDI + 0x48] */
    {   /* 004ae918 CALL 0x468670 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae91du);
        recomp_call(c, 0x468670u);
    }
    c->eip = 0x4ae918u; recomp_jump(c, 0x4ae91du); return;
}
__attribute__((noinline)) void fn_004ae91d(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x68u);  /* 004ae91d LEA ESI,dword ptr [EDI + 0x68] */
    {   /* 004ae920 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004ae922 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae924u; recomp_jump(c, 0x4ae9d4u); return; }  /* 004ae924 JE 0x4ae9d4 */
    c->eip = 0x4ae924u; recomp_jump(c, 0x4ae92au); return;
}
__attribute__((noinline)) void fn_004ae92a(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[3];  /* 004ae92a LEA EBX,dword ptr [EBX] */
    c->eip = 0x4ae92au; recomp_jump(c, 0x4ae930u); return;
}
__attribute__((noinline)) void fn_004ae930(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004ae930 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004ae933 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae935u; recomp_jump(c, 0x4ae940u); return; }  /* 004ae935 JNE 0x4ae940 */
    c->eip = 0x4ae935u; recomp_jump(c, 0x4ae937u); return;
}
__attribute__((noinline)) void fn_004ae937(X86 *RECOMP_CTX c) {
    {   /* 004ae937 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x4ae93au; recomp_jump(c, 0x4ae9d4u); return; }  /* 004ae93a JE 0x4ae9d4 */
    c->eip = 0x4ae93au; recomp_jump(c, 0x4ae940u); return;
}
__attribute__((noinline)) void fn_004ae940(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 004ae940 MOV ECX,dword ptr [ESI] */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[1]));  /* 004ae942 MOV dword ptr [ESP + 0xc],ECX */
    {   /* 004ae946 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ae948 MOV ECX,EDI */
    {   /* 004ae94a CALL 0x465a90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae94fu);
        recomp_call(c, 0x465a90u);
    }
    c->eip = 0x4ae94au; recomp_jump(c, 0x4ae94fu); return;
}
__attribute__((noinline)) void fn_004ae94f(X86 *RECOMP_CTX c) {
    {   /* 004ae94f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0x10u);  /* 004ae950 LEA EDX,dword ptr [ESP + 0x10] */
    {   /* 004ae954 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae955 CALL 0x465230 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae95au);
        recomp_call(c, 0x465230u);
    }
    c->eip = 0x4ae955u; recomp_jump(c, 0x4ae95au); return;
}
__attribute__((noinline)) void fn_004ae95a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004ae95a MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004ae95e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae95f CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae964u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4ae95fu; recomp_jump(c, 0x4ae964u); return;
}
__attribute__((noinline)) void fn_004ae964(X86 *RECOMP_CTX c) {
    {   /* 004ae964 ADD ESP,0xc */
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
    {   /* 004ae967 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae969u; recomp_jump(c, 0x4ae974u); return; }  /* 004ae969 JE 0x4ae974 */
    c->eip = 0x4ae969u; recomp_jump(c, 0x4ae96bu); return;
}
__attribute__((noinline)) void fn_004ae96b(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[0]));  /* 004ae96b MOV dword ptr [ESI],EAX */
    c->r[3] = c->r[6];  /* 004ae96d MOV EBX,ESI */
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004ae96f MOV ESI,dword ptr [ESI + 0x4] */
    c->eip = 0x4ae972u; recomp_jump(c, 0x4ae9ccu); return;  /* 004ae972 JMP 0x4ae9cc */
}
__attribute__((noinline)) void fn_004ae974(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0xcu));  /* 004ae974 MOV EAX,dword ptr [EDI + 0xc] */
    c->r[2] = rd32(c->r[7]);  /* 004ae977 MOV EDX,dword ptr [EDI] */
    {   /* 004ae979 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ae97a MOV ECX,EDI */
    {   /* 004ae97c CALL dword ptr [EDX + 0xd4] */
        uint32_t t_ = rd32((c->r[2] + 0xd4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4ae982u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4ae97cu; recomp_jump(c, 0x4ae982u); return;
}
__attribute__((noinline)) void fn_004ae982(X86 *RECOMP_CTX c) {
    {   /* 004ae982 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004ae983 MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004ae987 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae988 PUSH 0xa00868 */
        uint32_t v_ = 0xa00868u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae98d CALL 0x4046e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae992u);
        recomp_call(c, 0x4046e0u);
    }
    c->eip = 0x4ae98du; recomp_jump(c, 0x4ae992u); return;
}
__attribute__((noinline)) void fn_004ae992(X86 *RECOMP_CTX c) {
    {   /* 004ae992 ADD ESP,0x10 */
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
    {   /* 004ae995 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae997u; recomp_jump(c, 0x4ae9aau); return; }  /* 004ae997 JE 0x4ae9aa */
    c->eip = 0x4ae997u; recomp_jump(c, 0x4ae999u); return;
}
__attribute__((noinline)) void fn_004ae999(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 004ae999 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 004ae99d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004ae99e MOV ECX,EBX */
    {   /* 004ae9a0 CALL 0x467c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae9a5u);
        recomp_call(c, 0x467c30u);
    }
    c->eip = 0x4ae9a0u; recomp_jump(c, 0x4ae9a5u); return;
}
__attribute__((noinline)) void fn_004ae9a5(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[3] + 0x4u));  /* 004ae9a5 MOV ESI,dword ptr [EBX + 0x4] */
    c->eip = 0x4ae9a8u; recomp_jump(c, 0x4ae9ccu); return;  /* 004ae9a8 JMP 0x4ae9cc */
}
__attribute__((noinline)) void fn_004ae9aa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004ae9aa MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004ae9ad TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4ae9afu; recomp_jump(c, 0x4ae9c6u); return; }  /* 004ae9af JE 0x4ae9c6 */
    c->eip = 0x4ae9afu; recomp_jump(c, 0x4ae9b1u); return;
}
__attribute__((noinline)) void fn_004ae9b1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 004ae9b1 MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[2]));  /* 004ae9b4 MOV dword ptr [ESI + 0x4],EDX */
    c->r[1] = rd32(c->r[0]);  /* 004ae9b7 MOV ECX,dword ptr [EAX] */
    {   /* 004ae9b9 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(c->r[1]));  /* 004ae9ba MOV dword ptr [ESI],ECX */
    {   /* 004ae9bc CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae9c1u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4ae9bcu; recomp_jump(c, 0x4ae9c1u); return;
}
__attribute__((noinline)) void fn_004ae9c1(X86 *RECOMP_CTX c) {
    {   /* 004ae9c1 ADD ESP,0x4 */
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
    c->eip = 0x4ae9c4u; recomp_jump(c, 0x4ae9ccu); return;  /* 004ae9c4 JMP 0x4ae9cc */
}
__attribute__((noinline)) void fn_004ae9c6(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0x0u));  /* 004ae9c6 MOV dword ptr [ESI],0x0 */
    c->eip = 0x4ae9c6u; recomp_jump(c, 0x4ae9ccu); return;
}
__attribute__((noinline)) void fn_004ae9cc(X86 *RECOMP_CTX c) {
    {   /* 004ae9cc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4ae9ceu; recomp_jump(c, 0x4ae930u); return; }  /* 004ae9ce JNE 0x4ae930 */
    c->eip = 0x4ae9ceu; recomp_jump(c, 0x4ae9d4u); return;
}
__attribute__((noinline)) void fn_004ae9d4(X86 *RECOMP_CTX c) {
    {   /* 004ae9d4 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004ae9d6 MOV ECX,EDI */
    {   /* 004ae9d8 CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4ae9ddu);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x4ae9d8u; recomp_jump(c, 0x4ae9ddu); return;
}
__attribute__((noinline)) void fn_004ae9dd(X86 *RECOMP_CTX c) {
    {   /* 004ae9dd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004ae9de POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x4ae9deu; recomp_jump(c, 0x4ae9dfu); return;
}
__attribute__((noinline)) void fn_004ae9df(X86 *RECOMP_CTX c) {
    {   /* 004ae9df POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004ae9e0 POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004ae9e1 RET */
}
__attribute__((noinline)) void fn_004ae9f0(X86 *RECOMP_CTX c) {
    {   /* 004ae9f0 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[4];  /* 004ae9f1 MOV EBP,ESP */
    {   /* 004ae9f3 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae9f4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004ae9f5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[5] + 0x8u));  /* 004ae9f6 MOV EDI,dword ptr [EBP + 0x8] */
    c->r[6] = c->r[1];  /* 004ae9f9 MOV ESI,ECX */
    c->r[1] = c->r[7];  /* 004ae9fb MOV ECX,EDI */
    {   /* 004ae9fd CALL 0x44be10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aea02u);
        recomp_call(c, 0x44be10u);
    }
    c->eip = 0x4ae9fdu; recomp_jump(c, 0x4aea02u); return;
}
__attribute__((noinline)) void fn_004aea02(X86 *RECOMP_CTX c) {
    {   /* 004aea02 CMP AL,0x18 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x18u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aea04u; recomp_jump(c, 0x4aea12u); return; }  /* 004aea04 JE 0x4aea12 */
    c->eip = 0x4aea04u; recomp_jump(c, 0x4aea06u); return;
}
__attribute__((noinline)) void fn_004aea06(X86 *RECOMP_CTX c) {
    {   /* 004aea06 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[4] = (c->r[5] + 0xfffffff4u);  /* 004aea08 LEA ESP,dword ptr [EBP + -0xc] */
    {   /* 004aea0b POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004aea0c POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004aea0d POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004aea0e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004aea0f RET 0x4 */
}
__attribute__((noinline)) void fn_004aea12(X86 *RECOMP_CTX c) {
    {   /* 004aea12 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004aea13 MOV ECX,EDI */
    {   /* 004aea15 CALL 0x44be60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aea1au);
        recomp_call(c, 0x44be60u);
    }
    c->eip = 0x4aea15u; recomp_jump(c, 0x4aea1au); return;
}
__attribute__((noinline)) void fn_004aea1a(X86 *RECOMP_CTX c) {
    {   /* 004aea1a XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004aea1c PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aea1d MOV ECX,ESI */
    {   /* 004aea1f CALL 0x464b10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aea24u);
        recomp_call(c, 0x464b10u);
    }
    c->eip = 0x4aea1fu; recomp_jump(c, 0x4aea24u); return;
}
__attribute__((noinline)) void fn_004aea24(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004aea24 MOV ECX,EDI */
    {   /* 004aea26 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aea2bu);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x4aea26u; recomp_jump(c, 0x4aea2bu); return;
}
__attribute__((noinline)) void fn_004aea2b(X86 *RECOMP_CTX c) {
    {   /* 004aea2b CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4aea2du; recomp_jump(c, 0x4aec25u); return; }  /* 004aea2d JE 0x4aec25 */
    c->eip = 0x4aea2du; recomp_jump(c, 0x4aea33u); return;
}
__attribute__((noinline)) void fn_004aea33(X86 *RECOMP_CTX c) {
    {   /* 004aea33 CMP EAX,0x4d414e41 */
        uint32_t a_ = c->r[0], b_ = 0x4d414e41u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4aea38u; recomp_jump(c, 0x4aeb2bu); return; }  /* 004aea38 JG 0x4aeb2b */
    c->eip = 0x4aea38u; recomp_jump(c, 0x4aea3eu); return;
}
__attribute__((noinline)) void fn_004aea3e(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x4aea3eu; recomp_jump(c, 0x4aeaf4u); return; }  /* 004aea3e JE 0x4aeaf4 */
    c->eip = 0x4aea3eu; recomp_jump(c, 0x4aea44u); return;
}
__attribute__((noinline)) void fn_004aea44(X86 *RECOMP_CTX c) {
    {   /* 004aea44 CMP EAX,0x49524353 */
        uint32_t a_ = c->r[0], b_ = 0x49524353u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4aea49u; recomp_jump(c, 0x4aeab7u); return; }  /* 004aea49 JG 0x4aeab7 */
    c->eip = 0x4aea49u; recomp_jump(c, 0x4aea4bu); return;
}
__attribute__((noinline)) void fn_004aea4b(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x4aea4bu; recomp_jump(c, 0x4aea95u); return; }  /* 004aea4b JE 0x4aea95 */
    c->eip = 0x4aea4bu; recomp_jump(c, 0x4aea4du); return;
}
__attribute__((noinline)) void fn_004aea4d(X86 *RECOMP_CTX c) {
    {   /* 004aea4d CMP EAX,0x42444f4d */
        uint32_t a_ = c->r[0], b_ = 0x42444f4du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aea52u; recomp_jump(c, 0x4aebd0u); return; }  /* 004aea52 JE 0x4aebd0 */
    c->eip = 0x4aea52u; recomp_jump(c, 0x4aea58u); return;
}
__attribute__((noinline)) void fn_004aea58(X86 *RECOMP_CTX c) {
    {   /* 004aea58 CMP EAX,0x44494445 */
        uint32_t a_ = c->r[0], b_ = 0x44494445u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4aea5du; recomp_jump(c, 0x4aec0bu); return; }  /* 004aea5d JNE 0x4aec0b */
    c->eip = 0x4aea5du; recomp_jump(c, 0x4aea63u); return;
}
__attribute__((noinline)) void fn_004aea63(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x254u));  /* 004aea63 MOV EAX,dword ptr [EDI + 0x254] */
    {   /* 004aea69 ADD EAX,0x3 */
        uint32_t a_ = c->r[0], b_ = 0x3u;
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
    {   /* 004aea6c AND EAX,0xfffffffc */
        uint32_t r_ = (c->r[0] & 0xfffffffcu) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004aea6f CALL 0x9620e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aea74u);
        recomp_call(c, 0x9620e0u);
    }
    c->eip = 0x4aea6fu; recomp_jump(c, 0x4aea74u); return;
}
__attribute__((noinline)) void fn_004aea74(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[4];  /* 004aea74 MOV EBX,ESP */
    {   /* 004aea76 PUSH 0x200 */
        uint32_t v_ = 0x200u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aea7b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004aea7c MOV ECX,EDI */
    {   /* 004aea7e CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aea83u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4aea7eu; recomp_jump(c, 0x4aea83u); return;
}
__attribute__((noinline)) void fn_004aea83(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004aea83 MOV EAX,dword ptr [ESI] */
    {   /* 004aea85 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aea86 MOV ECX,ESI */
    {   /* 004aea88 CALL dword ptr [EAX + 0xd8] */
        uint32_t t_ = rd32((c->r[0] + 0xd8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4aea8eu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4aea88u; recomp_jump(c, 0x4aea8eu); return;
}
__attribute__((noinline)) void fn_004aea8e(X86 *RECOMP_CTX c) {
    {   /* 004aea8e XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4aea90u; recomp_jump(c, 0x4aec0bu); return;  /* 004aea90 JMP 0x4aec0b */
}
__attribute__((noinline)) void fn_004aea95(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x8u);  /* 004aea95 LEA ECX,dword ptr [EBP + 0x8] */
    {   /* 004aea98 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004aea99 MOV ECX,EDI */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 004aea9b MOV dword ptr [EBP + 0x8],EBX */
    {   /* 004aea9e CALL 0x44bcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeaa3u);
        recomp_call(c, 0x44bcf0u);
    }
    c->eip = 0x4aea9eu; recomp_jump(c, 0x4aeaa3u); return;
}
__attribute__((noinline)) void fn_004aeaa3(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 004aeaa3 MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 004aeaa6 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x48u);  /* 004aeaa7 LEA ECX,dword ptr [ESI + 0x48] */
    wr32((c->r[6] + 0x4cu), (uint32_t)(c->r[2]));  /* 004aeaaa MOV dword ptr [ESI + 0x4c],EDX */
    {   /* 004aeaad CALL 0x468670 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeab2u);
        recomp_call(c, 0x468670u);
    }
    c->eip = 0x4aeaadu; recomp_jump(c, 0x4aeab2u); return;
}
__attribute__((noinline)) void fn_004aeab2(X86 *RECOMP_CTX c) {
    c->eip = 0x4aeab2u; recomp_jump(c, 0x4aec0bu); return;  /* 004aeab2 JMP 0x4aec0b */
}
__attribute__((noinline)) void fn_004aeab7(X86 *RECOMP_CTX c) {
    {   /* 004aeab7 CMP EAX,0x4c444f4d */
        uint32_t a_ = c->r[0], b_ = 0x4c444f4du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aeabcu; recomp_jump(c, 0x4aebd0u); return; }  /* 004aeabc JE 0x4aebd0 */
    c->eip = 0x4aeabcu; recomp_jump(c, 0x4aeac2u); return;
}
__attribute__((noinline)) void fn_004aeac2(X86 *RECOMP_CTX c) {
    {   /* 004aeac2 CMP EAX,0x4c4c5546 */
        uint32_t a_ = c->r[0], b_ = 0x4c4c5546u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4aeac7u; recomp_jump(c, 0x4aec0bu); return; }  /* 004aeac7 JNE 0x4aec0b */
    c->eip = 0x4aeac7u; recomp_jump(c, 0x4aeacdu); return;
}
__attribute__((noinline)) void fn_004aeacd(X86 *RECOMP_CTX c) {
    {   /* 004aeacd CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4aeacfu; recomp_jump(c, 0x4aeae3u); return; }  /* 004aeacf JE 0x4aeae3 */
    c->eip = 0x4aeacfu; recomp_jump(c, 0x4aead1u); return;
}
__attribute__((noinline)) void fn_004aead1(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x24u);  /* 004aead1 LEA EAX,dword ptr [ESI + 0x24] */
    {   /* 004aead4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aead5 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aead6 CALL 0x466420 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeadbu);
        recomp_call(c, 0x466420u);
    }
    c->eip = 0x4aead6u; recomp_jump(c, 0x4aeadbu); return;
}
__attribute__((noinline)) void fn_004aeadb(X86 *RECOMP_CTX c) {
    {   /* 004aeadb ADD ESP,0x8 */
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
    c->eip = 0x4aeadeu; recomp_jump(c, 0x4aec0bu); return;  /* 004aeade JMP 0x4aec0b */
}
__attribute__((noinline)) void fn_004aeae3(X86 *RECOMP_CTX c) {
    {   /* 004aeae3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004aeae5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeae6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeae7 CALL 0x466420 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeaecu);
        recomp_call(c, 0x466420u);
    }
    c->eip = 0x4aeae7u; recomp_jump(c, 0x4aeaecu); return;
}
__attribute__((noinline)) void fn_004aeaec(X86 *RECOMP_CTX c) {
    {   /* 004aeaec ADD ESP,0x8 */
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
    c->eip = 0x4aeaefu; recomp_jump(c, 0x4aec0bu); return;  /* 004aeaef JMP 0x4aec0b */
}
__attribute__((noinline)) void fn_004aeaf4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x8u);  /* 004aeaf4 LEA EAX,dword ptr [EBP + 0x8] */
    {   /* 004aeaf7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004aeaf8 MOV ECX,EDI */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 004aeafa MOV dword ptr [EBP + 0x8],EBX */
    {   /* 004aeafd CALL 0x44bcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeb02u);
        recomp_call(c, 0x44bcf0u);
    }
    c->eip = 0x4aeafdu; recomp_jump(c, 0x4aeb02u); return;
}
__attribute__((noinline)) void fn_004aeb02(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 004aeb02 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 004aeb05 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeb06 PUSH 0xaafb18 */
        uint32_t v_ = 0xaafb18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeb0b PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeb10 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeb11 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeb12 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeb17u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4aeb12u; recomp_jump(c, 0x4aeb17u); return;
}
__attribute__((noinline)) void fn_004aeb17(X86 *RECOMP_CTX c) {
    {   /* 004aeb17 ADD ESP,0x4 */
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
    {   /* 004aeb1a PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeb1b CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeb20u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4aeb1bu; recomp_jump(c, 0x4aeb20u); return;
}
__attribute__((noinline)) void fn_004aeb20(X86 *RECOMP_CTX c) {
    {   /* 004aeb20 ADD ESP,0x14 */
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
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[0]));  /* 004aeb23 MOV dword ptr [ESI + 0x5c],EAX */
    c->eip = 0x4aeb26u; recomp_jump(c, 0x4aec0bu); return;  /* 004aeb26 JMP 0x4aec0b */
}
__attribute__((noinline)) void fn_004aeb2b(X86 *RECOMP_CTX c) {
    {   /* 004aeb2b CMP EAX,0x4d414e53 */
        uint32_t a_ = c->r[0], b_ = 0x4d414e53u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if ((!c->eflags_zf && c->eflags_sf == c->eflags_of)) { c->eip = 0x4aeb30u; recomp_jump(c, 0x4aebc2u); return; }  /* 004aeb30 JG 0x4aebc2 */
    c->eip = 0x4aeb30u; recomp_jump(c, 0x4aeb36u); return;
}
__attribute__((noinline)) void fn_004aeb36(X86 *RECOMP_CTX c) {
    if (c->eflags_zf) { c->eip = 0x4aeb36u; recomp_jump(c, 0x4aeb8eu); return; }  /* 004aeb36 JE 0x4aeb8e */
    c->eip = 0x4aeb36u; recomp_jump(c, 0x4aeb38u); return;
}
__attribute__((noinline)) void fn_004aeb38(X86 *RECOMP_CTX c) {
    {   /* 004aeb38 SUB EAX,0x4d414e42 */
        uint32_t a_ = c->r[0], b_ = 0x4d414e42u;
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
    if (c->eflags_zf) { c->eip = 0x4aeb3du; recomp_jump(c, 0x4aeb5au); return; }  /* 004aeb3d JE 0x4aeb5a */
    c->eip = 0x4aeb3du; recomp_jump(c, 0x4aeb3fu); return;
}
__attribute__((noinline)) void fn_004aeb3f(X86 *RECOMP_CTX c) {
    {   /* 004aeb3f SUB EAX,0x4 */
        uint32_t a_ = c->r[0], b_ = 0x4u;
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
    if (!c->eflags_zf) { c->eip = 0x4aeb42u; recomp_jump(c, 0x4aec0bu); return; }  /* 004aeb42 JNE 0x4aec0b */
    c->eip = 0x4aeb42u; recomp_jump(c, 0x4aeb48u); return;
}
__attribute__((noinline)) void fn_004aeb48(X86 *RECOMP_CTX c) {
    {   /* 004aeb48 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[6] + 0x64u);  /* 004aeb4a LEA EDX,dword ptr [ESI + 0x64] */
    {   /* 004aeb4d PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004aeb4e MOV ECX,EDI */
    {   /* 004aeb50 CALL 0x44b6d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeb55u);
        recomp_call(c, 0x44b6d0u);
    }
    c->eip = 0x4aeb50u; recomp_jump(c, 0x4aeb55u); return;
}
__attribute__((noinline)) void fn_004aeb55(X86 *RECOMP_CTX c) {
    c->eip = 0x4aeb55u; recomp_jump(c, 0x4aec0bu); return;  /* 004aeb55 JMP 0x4aec0b */
}
__attribute__((noinline)) void fn_004aeb5a(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[5] + 0x8u);  /* 004aeb5a LEA EAX,dword ptr [EBP + 0x8] */
    {   /* 004aeb5d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004aeb5e MOV ECX,EDI */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 004aeb60 MOV dword ptr [EBP + 0x8],EBX */
    {   /* 004aeb63 CALL 0x44bcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeb68u);
        recomp_call(c, 0x44bcf0u);
    }
    c->eip = 0x4aeb63u; recomp_jump(c, 0x4aeb68u); return;
}
__attribute__((noinline)) void fn_004aeb68(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 004aeb68 MOV ECX,dword ptr [EBP + 0x8] */
    {   /* 004aeb6b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeb6c PUSH 0xaafb18 */
        uint32_t v_ = 0xaafb18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeb71 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeb76 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeb77 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeb78 CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeb7du);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4aeb78u; recomp_jump(c, 0x4aeb7du); return;
}
__attribute__((noinline)) void fn_004aeb7d(X86 *RECOMP_CTX c) {
    {   /* 004aeb7d ADD ESP,0x4 */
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
    {   /* 004aeb80 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeb81 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeb86u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4aeb81u; recomp_jump(c, 0x4aeb86u); return;
}
__attribute__((noinline)) void fn_004aeb86(X86 *RECOMP_CTX c) {
    {   /* 004aeb86 ADD ESP,0x14 */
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
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[0]));  /* 004aeb89 MOV dword ptr [ESI + 0x60],EAX */
    c->eip = 0x4aeb8cu; recomp_jump(c, 0x4aec0bu); return;  /* 004aeb8c JMP 0x4aec0b */
}
__attribute__((noinline)) void fn_004aeb8e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[5] + 0x8u);  /* 004aeb8e LEA EDX,dword ptr [EBP + 0x8] */
    {   /* 004aeb91 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004aeb92 MOV ECX,EDI */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 004aeb94 MOV dword ptr [EBP + 0x8],EBX */
    {   /* 004aeb97 CALL 0x44bcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeb9cu);
        recomp_call(c, 0x44bcf0u);
    }
    c->eip = 0x4aeb97u; recomp_jump(c, 0x4aeb9cu); return;
}
__attribute__((noinline)) void fn_004aeb9c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[5] + 0x8u));  /* 004aeb9c MOV EAX,dword ptr [EBP + 0x8] */
    {   /* 004aeb9f PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeba0 PUSH 0xaafb18 */
        uint32_t v_ = 0xaafb18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeba5 PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aebaa PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aebab PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aebac CALL 0x465830 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aebb1u);
        recomp_call(c, 0x465830u);
    }
    c->eip = 0x4aebacu; recomp_jump(c, 0x4aebb1u); return;
}
__attribute__((noinline)) void fn_004aebb1(X86 *RECOMP_CTX c) {
    {   /* 004aebb1 ADD ESP,0x4 */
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
    {   /* 004aebb4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aebb5 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4aebbau);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4aebb5u; recomp_jump(c, 0x4aebbau); return;
}
__attribute__((noinline)) void fn_004aebba(X86 *RECOMP_CTX c) {
    {   /* 004aebba ADD ESP,0x14 */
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
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[0]));  /* 004aebbd MOV dword ptr [ESI + 0x58],EAX */
    c->eip = 0x4aebc0u; recomp_jump(c, 0x4aec0bu); return;  /* 004aebc0 JMP 0x4aec0b */
}
__attribute__((noinline)) void fn_004aebc2(X86 *RECOMP_CTX c) {
    {   /* 004aebc2 CMP EAX,0x4d414e54 */
        uint32_t a_ = c->r[0], b_ = 0x4d414e54u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aebc7u; recomp_jump(c, 0x4aebf1u); return; }  /* 004aebc7 JE 0x4aebf1 */
    c->eip = 0x4aebc7u; recomp_jump(c, 0x4aebc9u); return;
}
__attribute__((noinline)) void fn_004aebc9(X86 *RECOMP_CTX c) {
    {   /* 004aebc9 CMP EAX,0x54444f4d */
        uint32_t a_ = c->r[0], b_ = 0x54444f4du;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4aebceu; recomp_jump(c, 0x4aec0bu); return; }  /* 004aebce JNE 0x4aec0b */
    c->eip = 0x4aebceu; recomp_jump(c, 0x4aebd0u); return;
}
__attribute__((noinline)) void fn_004aebd0(X86 *RECOMP_CTX c) {
    {   /* 004aebd0 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4aebd2u; recomp_jump(c, 0x4aebe3u); return; }  /* 004aebd2 JE 0x4aebe3 */
    c->eip = 0x4aebd2u; recomp_jump(c, 0x4aebd4u); return;
}
__attribute__((noinline)) void fn_004aebd4(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x30u);  /* 004aebd4 LEA EAX,dword ptr [ESI + 0x30] */
    {   /* 004aebd7 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aebd8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aebd9 CALL 0x4671f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aebdeu);
        recomp_call(c, 0x4671f0u);
    }
    c->eip = 0x4aebd9u; recomp_jump(c, 0x4aebdeu); return;
}
__attribute__((noinline)) void fn_004aebde(X86 *RECOMP_CTX c) {
    {   /* 004aebde ADD ESP,0x8 */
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
    c->eip = 0x4aebe1u; recomp_jump(c, 0x4aec0bu); return;  /* 004aebe1 JMP 0x4aec0b */
}
__attribute__((noinline)) void fn_004aebe3(X86 *RECOMP_CTX c) {
    {   /* 004aebe3 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004aebe5 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aebe6 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aebe7 CALL 0x4671f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aebecu);
        recomp_call(c, 0x4671f0u);
    }
    c->eip = 0x4aebe7u; recomp_jump(c, 0x4aebecu); return;
}
__attribute__((noinline)) void fn_004aebec(X86 *RECOMP_CTX c) {
    {   /* 004aebec ADD ESP,0x8 */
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
    c->eip = 0x4aebefu; recomp_jump(c, 0x4aec0bu); return;  /* 004aebef JMP 0x4aec0b */
}
__attribute__((noinline)) void fn_004aebf1(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[5] + 0x8u);  /* 004aebf1 LEA ECX,dword ptr [EBP + 0x8] */
    {   /* 004aebf4 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004aebf5 MOV ECX,EDI */
    wr32((c->r[5] + 0x8u), (uint32_t)(c->r[3]));  /* 004aebf7 MOV dword ptr [EBP + 0x8],EBX */
    {   /* 004aebfa CALL 0x44bcf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aebffu);
        recomp_call(c, 0x44bcf0u);
    }
    c->eip = 0x4aebfau; recomp_jump(c, 0x4aebffu); return;
}
__attribute__((noinline)) void fn_004aebff(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[5] + 0x8u));  /* 004aebff MOV EDX,dword ptr [EBP + 0x8] */
    {   /* 004aec02 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[6] + 0x68u);  /* 004aec03 LEA ECX,dword ptr [ESI + 0x68] */
    {   /* 004aec06 CALL 0x452c20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aec0bu);
        recomp_call(c, 0x452c20u);
    }
    c->eip = 0x4aec06u; recomp_jump(c, 0x4aec0bu); return;
}
__attribute__((noinline)) void fn_004aec0b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004aec0b MOV ECX,EDI */
    {   /* 004aec0d CALL 0x44abf0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aec12u);
        recomp_call(c, 0x44abf0u);
    }
    c->eip = 0x4aec0du; recomp_jump(c, 0x4aec12u); return;
}
__attribute__((noinline)) void fn_004aec12(X86 *RECOMP_CTX c) {
    {   /* 004aec12 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aec14u; recomp_jump(c, 0x4aec25u); return; }  /* 004aec14 JE 0x4aec25 */
    c->eip = 0x4aec14u; recomp_jump(c, 0x4aec16u); return;
}
__attribute__((noinline)) void fn_004aec16(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004aec16 MOV ECX,EDI */
    {   /* 004aec18 CALL 0x44bcc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aec1du);
        recomp_call(c, 0x44bcc0u);
    }
    c->eip = 0x4aec18u; recomp_jump(c, 0x4aec1du); return;
}
__attribute__((noinline)) void fn_004aec1d(X86 *RECOMP_CTX c) {
    {   /* 004aec1d CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4aec1fu; recomp_jump(c, 0x4aea33u); return; }  /* 004aec1f JNE 0x4aea33 */
    c->eip = 0x4aec1fu; recomp_jump(c, 0x4aec25u); return;
}
__attribute__((noinline)) void fn_004aec25(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004aec25 MOV AL,0x1 */
    c->r[4] = (c->r[5] + 0xfffffff4u);  /* 004aec27 LEA ESP,dword ptr [EBP + -0xc] */
    {   /* 004aec2a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004aec2b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004aec2c POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004aec2d POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004aec2e RET 0x4 */
}
__attribute__((noinline)) void fn_004aec40(X86 *RECOMP_CTX c) {
    {   /* 004aec40 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aec41 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aec42 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004aec43 MOV EDI,ECX */
    {   /* 004aec45 CALL 0x465060 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aec4au);
        recomp_call(c, 0x465060u);
    }
    c->eip = 0x4aec45u; recomp_jump(c, 0x4aec4au); return;
}
__attribute__((noinline)) void fn_004aec4a(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x24u);  /* 004aec4a LEA ECX,dword ptr [EDI + 0x24] */
    {   /* 004aec4d CALL 0x4662b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aec52u);
        recomp_call(c, 0x4662b0u);
    }
    c->eip = 0x4aec4du; recomp_jump(c, 0x4aec52u); return;
}
__attribute__((noinline)) void fn_004aec52(X86 *RECOMP_CTX c) {
    {   /* 004aec52 PUSH 0x54444f4d */
        uint32_t v_ = 0x54444f4du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aec57 PUSH 0x42444f4d */
        uint32_t v_ = 0x42444f4du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aec5c PUSH 0x4c444f4d */
        uint32_t v_ = 0x4c444f4du;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[7] + 0x30u);  /* 004aec61 LEA ECX,dword ptr [EDI + 0x30] */
    {   /* 004aec64 CALL 0x467180 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aec69u);
        recomp_call(c, 0x467180u);
    }
    c->eip = 0x4aec64u; recomp_jump(c, 0x4aec69u); return;
}
__attribute__((noinline)) void fn_004aec69(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[7] + 0x48u);  /* 004aec69 LEA ECX,dword ptr [EDI + 0x48] */
    {   /* 004aec6c CALL 0x4685d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aec71u);
        recomp_call(c, 0x4685d0u);
    }
    c->eip = 0x4aec6cu; recomp_jump(c, 0x4aec71u); return;
}
__attribute__((noinline)) void fn_004aec71(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x58u));  /* 004aec71 MOV EAX,dword ptr [EDI + 0x58] */
    {   /* 004aec74 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aec76u; recomp_jump(c, 0x4aec93u); return; }  /* 004aec76 JE 0x4aec93 */
    c->eip = 0x4aec76u; recomp_jump(c, 0x4aec78u); return;
}
__attribute__((noinline)) void fn_004aec78(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 004aec78 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 004aec7b PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0xcu);  /* 004aec7d LEA ECX,dword ptr [ESP + 0xc] */
    {   /* 004aec81 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aec82 PUSH 0x4d414e53 */
        uint32_t v_ = 0x4d414e53u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[0]));  /* 004aec87 MOV dword ptr [ESP + 0x14],EAX */
    {   /* 004aec8b CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aec90u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4aec8bu; recomp_jump(c, 0x4aec90u); return;
}
__attribute__((noinline)) void fn_004aec90(X86 *RECOMP_CTX c) {
    {   /* 004aec90 ADD ESP,0xc */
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
    c->eip = 0x4aec90u; recomp_jump(c, 0x4aec93u); return;
}
__attribute__((noinline)) void fn_004aec93(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x5cu));  /* 004aec93 MOV EAX,dword ptr [EDI + 0x5c] */
    {   /* 004aec96 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aec98u; recomp_jump(c, 0x4aecb5u); return; }  /* 004aec98 JE 0x4aecb5 */
    c->eip = 0x4aec98u; recomp_jump(c, 0x4aec9au); return;
}
__attribute__((noinline)) void fn_004aec9a(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0xcu));  /* 004aec9a MOV EDX,dword ptr [EAX + 0xc] */
    {   /* 004aec9d PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 004aec9f LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 004aeca3 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeca4 PUSH 0x4d414e41 */
        uint32_t v_ = 0x4d414e41u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 004aeca9 MOV dword ptr [ESP + 0x14],EDX */
    {   /* 004aecad CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aecb2u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4aecadu; recomp_jump(c, 0x4aecb2u); return;
}
__attribute__((noinline)) void fn_004aecb2(X86 *RECOMP_CTX c) {
    {   /* 004aecb2 ADD ESP,0xc */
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
    c->eip = 0x4aecb2u; recomp_jump(c, 0x4aecb5u); return;
}
__attribute__((noinline)) void fn_004aecb5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x60u));  /* 004aecb5 MOV EAX,dword ptr [EDI + 0x60] */
    {   /* 004aecb8 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aecbau; recomp_jump(c, 0x4aecd7u); return; }  /* 004aecba JE 0x4aecd7 */
    c->eip = 0x4aecbau; recomp_jump(c, 0x4aecbcu); return;
}
__attribute__((noinline)) void fn_004aecbc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 004aecbc MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 004aecbf PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[2] = (c->r[4] + 0xcu);  /* 004aecc1 LEA EDX,dword ptr [ESP + 0xc] */
    {   /* 004aecc5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aecc6 PUSH 0x4d414e42 */
        uint32_t v_ = 0x4d414e42u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[1]));  /* 004aeccb MOV dword ptr [ESP + 0x14],ECX */
    {   /* 004aeccf CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aecd4u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4aeccfu; recomp_jump(c, 0x4aecd4u); return;
}
__attribute__((noinline)) void fn_004aecd4(X86 *RECOMP_CTX c) {
    {   /* 004aecd4 ADD ESP,0xc */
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
    c->eip = 0x4aecd4u; recomp_jump(c, 0x4aecd7u); return;
}
__attribute__((noinline)) void fn_004aecd7(X86 *RECOMP_CTX c) {
    {   /* 004aecd7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[7] + 0x64u);  /* 004aecd9 LEA EAX,dword ptr [EDI + 0x64] */
    {   /* 004aecdc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aecdd PUSH 0x4d414e46 */
        uint32_t v_ = 0x4d414e46u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aece2 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aece7u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4aece2u; recomp_jump(c, 0x4aece7u); return;
}
__attribute__((noinline)) void fn_004aece7(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[7] + 0x68u);  /* 004aece7 LEA ESI,dword ptr [EDI + 0x68] */
    {   /* 004aecea ADD ESP,0xc */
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
    {   /* 004aeced TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aecefu; recomp_jump(c, 0x4aed21u); return; }  /* 004aecef JE 0x4aed21 */
    c->eip = 0x4aecefu; recomp_jump(c, 0x4aecf1u); return;
}
__attribute__((noinline)) void fn_004aecf1(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004aecf1 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004aecf4 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4aecf6u; recomp_jump(c, 0x4aecfdu); return; }  /* 004aecf6 JNE 0x4aecfd */
    c->eip = 0x4aecf6u; recomp_jump(c, 0x4aecf8u); return;
}
__attribute__((noinline)) void fn_004aecf8(X86 *RECOMP_CTX c) {
    {   /* 004aecf8 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x4aecfbu; recomp_jump(c, 0x4aed21u); return; }  /* 004aecfb JE 0x4aed21 */
    c->eip = 0x4aecfbu; recomp_jump(c, 0x4aecfdu); return;
}
__attribute__((noinline)) void fn_004aecfd(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 004aecfd MOV ECX,dword ptr [ESI] */
    c->r[2] = rd32((c->r[1] + 0xcu));  /* 004aecff MOV EDX,dword ptr [ECX + 0xc] */
    {   /* 004aed02 PUSH 0x4 */
        uint32_t v_ = 0x4u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0xcu);  /* 004aed04 LEA EAX,dword ptr [ESP + 0xc] */
    {   /* 004aed08 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aed09 PUSH 0x4d414e54 */
        uint32_t v_ = 0x4d414e54u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 004aed0e MOV dword ptr [ESP + 0x14],EDX */
    {   /* 004aed12 CALL 0x4650e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aed17u);
        recomp_call(c, 0x4650e0u);
    }
    c->eip = 0x4aed12u; recomp_jump(c, 0x4aed17u); return;
}
__attribute__((noinline)) void fn_004aed17(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004aed17 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 004aed1a ADD ESP,0xc */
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
    {   /* 004aed1d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4aed1fu; recomp_jump(c, 0x4aecf1u); return; }  /* 004aed1f JNE 0x4aecf1 */
    c->eip = 0x4aed1fu; recomp_jump(c, 0x4aed21u); return;
}
__attribute__((noinline)) void fn_004aed21(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004aed21 MOV ECX,EDI */
    {   /* 004aed23 CALL 0x4650c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aed28u);
        recomp_call(c, 0x4650c0u);
    }
    c->eip = 0x4aed23u; recomp_jump(c, 0x4aed28u); return;
}
__attribute__((noinline)) void fn_004aed28(X86 *RECOMP_CTX c) {
    {   /* 004aed28 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004aed29 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004aed2a POP ECX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[1] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004aed2b RET */
}
__attribute__((noinline)) void fn_004aed30(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004aed30 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004aed34 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aed35 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aed36 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aed38 PUSH 0xab1b18 */
        uint32_t v_ = 0xab1b18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aed3d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aed42 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aed44 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004aed45 MOV EDI,ECX */
    {   /* 004aed47 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4aed4cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4aed47u; recomp_jump(c, 0x4aed4cu); return;
}
__attribute__((noinline)) void fn_004aed4c(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004aed4c MOV ESI,EAX */
    {   /* 004aed4e ADD ESP,0x14 */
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
    {   /* 004aed51 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aed53u; recomp_jump(c, 0x4aed81u); return; }  /* 004aed53 JE 0x4aed81 */
    c->eip = 0x4aed53u; recomp_jump(c, 0x4aed55u); return;
}
__attribute__((noinline)) void fn_004aed55(X86 *RECOMP_CTX c) {
    {   /* 004aed55 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004aed56 MOV ECX,EDI */
    {   /* 004aed58 CALL 0x464dc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aed5du);
        recomp_call(c, 0x464dc0u);
    }
    c->eip = 0x4aed58u; recomp_jump(c, 0x4aed5du); return;
}
__attribute__((noinline)) void fn_004aed5d(X86 *RECOMP_CTX c) {
    {   /* 004aed5d TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4aed5fu; recomp_jump(c, 0x4aed81u); return; }  /* 004aed5f JNE 0x4aed81 */
    c->eip = 0x4aed5fu; recomp_jump(c, 0x4aed61u); return;
}
__attribute__((noinline)) void fn_004aed61(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[7] + 0x58u));  /* 004aed61 MOV ECX,dword ptr [EDI + 0x58] */
    {   /* 004aed64 CMP ECX,dword ptr [ESI + 0x58] */
        uint32_t a_ = c->r[1], b_ = rd32((c->r[6] + 0x58u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4aed67u; recomp_jump(c, 0x4aed81u); return; }  /* 004aed67 JNE 0x4aed81 */
    c->eip = 0x4aed67u; recomp_jump(c, 0x4aed69u); return;
}
__attribute__((noinline)) void fn_004aed69(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x5cu));  /* 004aed69 MOV EDX,dword ptr [EDI + 0x5c] */
    {   /* 004aed6c CMP EDX,dword ptr [ESI + 0x5c] */
        uint32_t a_ = c->r[2], b_ = rd32((c->r[6] + 0x5cu));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4aed6fu; recomp_jump(c, 0x4aed81u); return; }  /* 004aed6f JNE 0x4aed81 */
    c->eip = 0x4aed6fu; recomp_jump(c, 0x4aed71u); return;
}
__attribute__((noinline)) void fn_004aed71(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x60u));  /* 004aed71 MOV EAX,dword ptr [EDI + 0x60] */
    {   /* 004aed74 CMP EAX,dword ptr [ESI + 0x60] */
        uint32_t a_ = c->r[0], b_ = rd32((c->r[6] + 0x60u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4aed77u; recomp_jump(c, 0x4aed81u); return; }  /* 004aed77 JNE 0x4aed81 */
    c->eip = 0x4aed77u; recomp_jump(c, 0x4aed79u); return;
}
__attribute__((noinline)) void fn_004aed79(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8((c->r[7] + 0x64u))) & 0xffu);  /* 004aed79 MOV CL,byte ptr [EDI + 0x64] */
    {   /* 004aed7c CMP CL,byte ptr [ESI + 0x64] */
        uint32_t a_ = (uint8_t)c->r[1], b_ = rd8((c->r[6] + 0x64u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aed7fu; recomp_jump(c, 0x4aed88u); return; }  /* 004aed7f JE 0x4aed88 */
    c->eip = 0x4aed7fu; recomp_jump(c, 0x4aed81u); return;
}
__attribute__((noinline)) void fn_004aed81(X86 *RECOMP_CTX c) {
    {   /* 004aed81 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004aed82 MOV AL,0x1 */
    {   /* 004aed84 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004aed85 RET 0x4 */
}
__attribute__((noinline)) void fn_004aed88(X86 *RECOMP_CTX c) {
    {   /* 004aed88 ADD ESI,0x68 */
        uint32_t a_ = c->r[6], b_ = 0x68u;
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
    {   /* 004aed8b PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aed8c MOV ECX,ESI */
    c->r[3] = (c->r[7] + 0x68u);  /* 004aed8e LEA EBX,dword ptr [EDI + 0x68] */
    {   /* 004aed91 CALL 0x4ae8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aed96u);
        recomp_call(c, 0x4ae8e0u);
    }
    c->eip = 0x4aed91u; recomp_jump(c, 0x4aed96u); return;
}
__attribute__((noinline)) void fn_004aed96(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 004aed96 MOV ECX,EBX */
    c->r[7] = c->r[0];  /* 004aed98 MOV EDI,EAX */
    {   /* 004aed9a CALL 0x4ae8e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aed9fu);
        recomp_call(c, 0x4ae8e0u);
    }
    c->eip = 0x4aed9au; recomp_jump(c, 0x4aed9fu); return;
}
__attribute__((noinline)) void fn_004aed9f(X86 *RECOMP_CTX c) {
    {   /* 004aed9f CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x4aeda1u; recomp_jump(c, 0x4aedabu); return; }  /* 004aeda1 JE 0x4aedab */
    c->eip = 0x4aeda1u; recomp_jump(c, 0x4aeda3u); return;
}
__attribute__((noinline)) void fn_004aeda3(X86 *RECOMP_CTX c) {
    {   /* 004aeda3 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004aeda4 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004aeda5 MOV AL,0x1 */
    {   /* 004aeda7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004aeda8 RET 0x4 */
}
__attribute__((noinline)) void fn_004aedab(X86 *RECOMP_CTX c) {
    {   /* 004aedab TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aedadu; recomp_jump(c, 0x4aedd0u); return; }  /* 004aedad JE 0x4aedd0 */
    c->eip = 0x4aedadu; recomp_jump(c, 0x4aedafu); return;
}
__attribute__((noinline)) void fn_004aedaf(X86 *RECOMP_CTX c) {
    ;  /* 004aedaf NOP */
    c->eip = 0x4aedafu; recomp_jump(c, 0x4aedb0u); return;
}
__attribute__((noinline)) void fn_004aedb0(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[6] + 0x4u));  /* 004aedb0 MOV EDI,dword ptr [ESI + 0x4] */
    {   /* 004aedb3 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4aedb5u; recomp_jump(c, 0x4aedbcu); return; }  /* 004aedb5 JNE 0x4aedbc */
    c->eip = 0x4aedb5u; recomp_jump(c, 0x4aedb7u); return;
}
__attribute__((noinline)) void fn_004aedb7(X86 *RECOMP_CTX c) {
    {   /* 004aedb7 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x4aedbau; recomp_jump(c, 0x4aedd0u); return; }  /* 004aedba JE 0x4aedd0 */
    c->eip = 0x4aedbau; recomp_jump(c, 0x4aedbcu); return;
}
__attribute__((noinline)) void fn_004aedbc(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004aedbc MOV EDX,dword ptr [ESI] */
    {   /* 004aedbe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004aedbf MOV ECX,EBX */
    {   /* 004aedc1 CALL 0x468910 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aedc6u);
        recomp_call(c, 0x468910u);
    }
    c->eip = 0x4aedc1u; recomp_jump(c, 0x4aedc6u); return;
}
__attribute__((noinline)) void fn_004aedc6(X86 *RECOMP_CTX c) {
    {   /* 004aedc6 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aedc8u; recomp_jump(c, 0x4aeda3u); return; }  /* 004aedc8 JE 0x4aeda3 */
    c->eip = 0x4aedc8u; recomp_jump(c, 0x4aedcau); return;
}
__attribute__((noinline)) void fn_004aedca(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[7];  /* 004aedca MOV ESI,EDI */
    {   /* 004aedcc TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4aedceu; recomp_jump(c, 0x4aedb0u); return; }  /* 004aedce JNE 0x4aedb0 */
    c->eip = 0x4aedceu; recomp_jump(c, 0x4aedd0u); return;
}
__attribute__((noinline)) void fn_004aedd0(X86 *RECOMP_CTX c) {
    {   /* 004aedd0 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004aedd1 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004aedd2 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004aedd4 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004aedd5 RET 0x4 */
}
__attribute__((noinline)) void fn_004aede0(X86 *RECOMP_CTX c) {
    {   /* 004aede0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004aede1 MOV ESI,dword ptr [ESP + 0x8] */
    {   /* 004aede5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aede7u; recomp_jump(c, 0x4aef6au); return; }  /* 004aede7 JE 0x4aef6a */
    c->eip = 0x4aede7u; recomp_jump(c, 0x4aededu); return;
}
__attribute__((noinline)) void fn_004aeded(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004aeded MOV EAX,dword ptr [ESI] */
    {   /* 004aedef PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aedf0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aedf1 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aedf3 PUSH 0xab1b18 */
        uint32_t v_ = 0xab1b18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aedf8 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aedfd PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aedff MOV ECX,ESI */
    {   /* 004aee01 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4aee07u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4aee01u; recomp_jump(c, 0x4aee07u); return;
}
__attribute__((noinline)) void fn_004aee07(X86 *RECOMP_CTX c) {
    {   /* 004aee07 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aee08 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4aee0du);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4aee08u; recomp_jump(c, 0x4aee0du); return;
}
__attribute__((noinline)) void fn_004aee0d(X86 *RECOMP_CTX c) {
    {   /* 004aee0d ADD ESP,0x14 */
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
    {   /* 004aee10 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aee12u; recomp_jump(c, 0x4aef5fu); return; }  /* 004aee12 JE 0x4aef5f */
    c->eip = 0x4aee12u; recomp_jump(c, 0x4aee18u); return;
}
__attribute__((noinline)) void fn_004aee18(X86 *RECOMP_CTX c) {
    {   /* 004aee18 TEST byte ptr [EAX + 0x64],0x1 */
        uint32_t r_ = (rd8((c->r[0] + 0x64u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aee1cu; recomp_jump(c, 0x4aef5fu); return; }  /* 004aee1c JE 0x4aef5f */
    c->eip = 0x4aee1cu; recomp_jump(c, 0x4aee22u); return;
}
__attribute__((noinline)) void fn_004aee22(X86 *RECOMP_CTX c) {
    {   /* 004aee22 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aee24 MOV ECX,ESI */
    {   /* 004aee26 CALL 0x464990 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aee2bu);
        recomp_call(c, 0x464990u);
    }
    c->eip = 0x4aee26u; recomp_jump(c, 0x4aee2bu); return;
}
__attribute__((noinline)) void fn_004aee2b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004aee2b MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004aee2d MOV ECX,ESI */
    {   /* 004aee2f CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4aee35u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4aee2fu; recomp_jump(c, 0x4aee35u); return;
}
__attribute__((noinline)) void fn_004aee35(X86 *RECOMP_CTX c) {
    {   /* 004aee35 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aee37u; recomp_jump(c, 0x4aef53u); return; }  /* 004aee37 JE 0x4aef53 */
    c->eip = 0x4aee37u; recomp_jump(c, 0x4aee3du); return;
}
__attribute__((noinline)) void fn_004aee3d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004aee3d MOV EAX,dword ptr [ESI] */
    {   /* 004aee3f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aee41 MOV ECX,ESI */
    {   /* 004aee43 CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4aee49u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4aee43u; recomp_jump(c, 0x4aee49u); return;
}
__attribute__((noinline)) void fn_004aee49(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004aee49 MOV ECX,EAX */
    {   /* 004aee4b CALL 0x405090 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aee50u);
        recomp_call(c, 0x405090u);
    }
    c->eip = 0x4aee4bu; recomp_jump(c, 0x4aee50u); return;
}
__attribute__((noinline)) void fn_004aee50(X86 *RECOMP_CTX c) {
    {   /* 004aee50 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aee52u; recomp_jump(c, 0x4aef53u); return; }  /* 004aee52 JE 0x4aef53 */
    c->eip = 0x4aee52u; recomp_jump(c, 0x4aee58u); return;
}
__attribute__((noinline)) void fn_004aee58(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004aee58 MOV EDX,dword ptr [ESI] */
    {   /* 004aee5a PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aee5c MOV ECX,ESI */
    {   /* 004aee5e CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4aee64u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4aee5eu; recomp_jump(c, 0x4aee64u); return;
}
__attribute__((noinline)) void fn_004aee64(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004aee64 MOV ECX,EAX */
    {   /* 004aee66 CALL 0x405090 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aee6bu);
        recomp_call(c, 0x405090u);
    }
    c->eip = 0x4aee66u; recomp_jump(c, 0x4aee6bu); return;
}
__attribute__((noinline)) void fn_004aee6b(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0xcu));  /* 004aee6b MOV ECX,dword ptr [EAX + 0xc] */
    {   /* 004aee6e TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aee70u; recomp_jump(c, 0x4aef53u); return; }  /* 004aee70 JE 0x4aef53 */
    c->eip = 0x4aee70u; recomp_jump(c, 0x4aee76u); return;
}
__attribute__((noinline)) void fn_004aee76(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004aee76 MOV EAX,dword ptr [ESI] */
    {   /* 004aee78 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aee7a MOV ECX,ESI */
    {   /* 004aee7c CALL dword ptr [EAX + 0x154] */
        uint32_t t_ = rd32((c->r[0] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4aee82u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4aee7cu; recomp_jump(c, 0x4aee82u); return;
}
__attribute__((noinline)) void fn_004aee82(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004aee82 MOV ECX,EAX */
    {   /* 004aee84 CALL 0x405090 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aee89u);
        recomp_call(c, 0x405090u);
    }
    c->eip = 0x4aee84u; recomp_jump(c, 0x4aee89u); return;
}
__attribute__((noinline)) void fn_004aee89(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0xcu));  /* 004aee89 MOV EAX,dword ptr [EAX + 0xc] */
    {   /* 004aee8c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aee8d PUSH 0xb48460 */
        uint32_t v_ = 0xb48460u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aee92 CALL 0x554950 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aee97u);
        recomp_call(c, 0x554950u);
    }
    c->eip = 0x4aee92u; recomp_jump(c, 0x4aee97u); return;
}
__attribute__((noinline)) void fn_004aee97(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004aee97 MOV EDI,EAX */
    {   /* 004aee99 ADD ESP,0x8 */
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
    {   /* 004aee9c TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aee9eu; recomp_jump(c, 0x4aef5fu); return; }  /* 004aee9e JE 0x4aef5f */
    c->eip = 0x4aee9eu; recomp_jump(c, 0x4aeea4u); return;
}
__attribute__((noinline)) void fn_004aeea4(X86 *RECOMP_CTX c) {
    {   /* 004aeea4 PUSH 0x9ffa88 */
        uint32_t v_ = 0x9ffa88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004aeea9 MOV ECX,EDI */
    {   /* 004aeeab CALL 0x46a4c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeeb0u);
        recomp_call(c, 0x46a4c0u);
    }
    c->eip = 0x4aeeabu; recomp_jump(c, 0x4aeeb0u); return;
}
__attribute__((noinline)) void fn_004aeeb0(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 004aeeb0 MOV EBX,EAX */
    {   /* 004aeeb2 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aeeb4u; recomp_jump(c, 0x4aef5fu); return; }  /* 004aeeb4 JE 0x4aef5f */
    c->eip = 0x4aeeb4u; recomp_jump(c, 0x4aeebau); return;
}
__attribute__((noinline)) void fn_004aeeba(X86 *RECOMP_CTX c) {
    {   /* 004aeeba PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004aeebc MOV ECX,EDI */
    {   /* 004aeebe CALL 0x46a4e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeec3u);
        recomp_call(c, 0x46a4e0u);
    }
    c->eip = 0x4aeebeu; recomp_jump(c, 0x4aeec3u); return;
}
__attribute__((noinline)) void fn_004aeec3(X86 *RECOMP_CTX c) {
    {   /* 004aeec3 OR byte ptr [EDI + 0x8],0x8 */
        uint32_t ad_ = (c->r[7] + 0x8u);
        uint32_t r_ = (rd8(ad_) | 0x8u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004aeec7 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeec9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeecb PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeecd PUSH 0x3f800000 */
        uint32_t v_ = 0x3f800000u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeed2 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeed4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004aeed6 MOV ECX,EBX */
    {   /* 004aeed8 CALL 0x715390 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeeddu);
        recomp_call(c, 0x715390u);
    }
    c->eip = 0x4aeed8u; recomp_jump(c, 0x4aeeddu); return;
}
__attribute__((noinline)) void fn_004aeedd(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0x14u))) & 0xffu);  /* 004aeedd MOV AL,byte ptr [ESP + 0x14] */
    {   /* 004aeee1 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aeee3u; recomp_jump(c, 0x4aef5fu); return; }  /* 004aeee3 JE 0x4aef5f */
    c->eip = 0x4aeee3u; recomp_jump(c, 0x4aeee5u); return;
}
__attribute__((noinline)) void fn_004aeee5(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004aeee5 MOV EDX,dword ptr [ESI] */
    {   /* 004aeee7 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aeee9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aeeeb MOV ECX,ESI */
    {   /* 004aeeed CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4aeef3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4aeeedu; recomp_jump(c, 0x4aeef3u); return;
}
__attribute__((noinline)) void fn_004aeef3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004aeef3 MOV ECX,EAX */
    {   /* 004aeef5 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aeefau);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x4aeef5u; recomp_jump(c, 0x4aeefau); return;
}
__attribute__((noinline)) void fn_004aeefa(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x30u));  /* 004aeefa MOV EAX,dword ptr [EBX + 0x30] */
    c->r[2] = rd32(c->r[6]);  /* 004aeefd MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[0];  /* 004aeeff MOV ECX,EAX */
    {   /* 004aef01 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aef03 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aef04 MOV ECX,ESI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004aef06 MOV dword ptr [ESP + 0x18],EAX */
    {   /* 004aef0a CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4aef10u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4aef0au; recomp_jump(c, 0x4aef10u); return;
}
__attribute__((noinline)) void fn_004aef10(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004aef10 MOV ECX,EAX */
    {   /* 004aef12 CALL 0x6fd020 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aef17u);
        recomp_call(c, 0x6fd020u);
    }
    c->eip = 0x4aef12u; recomp_jump(c, 0x4aef17u); return;
}
__attribute__((noinline)) void fn_004aef17(X86 *RECOMP_CTX c) {
    {   /* 004aef17 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aef19 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004aef1b MOV ECX,EBX */
    {   /* 004aef1d CALL 0x7154a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aef22u);
        recomp_call(c, 0x7154a0u);
    }
    c->eip = 0x4aef1du; recomp_jump(c, 0x4aef22u); return;
}
__attribute__((noinline)) void fn_004aef22(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x8u));  /* 004aef22 MOV EAX,dword ptr [EBX + 0x8] */
    {   /* 004aef25 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aef26 MOV ECX,ESI */
    {   /* 004aef28 CALL 0x4cf400 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aef2du);
        recomp_call(c, 0x4cf400u);
    }
    c->eip = 0x4aef28u; recomp_jump(c, 0x4aef2du); return;
}
__attribute__((noinline)) void fn_004aef2d(X86 *RECOMP_CTX c) {
    {   /* 004aef2d AND byte ptr [EDI + 0x8],0xf7 */
        uint32_t ad_ = (c->r[7] + 0x8u);
        uint32_t r_ = (rd8(ad_) & 0xf7u) & 0xffu;
        wr8(ad_, (uint8_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[2] = rd32(c->r[6]);  /* 004aef31 MOV EDX,dword ptr [ESI] */
    {   /* 004aef33 PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aef35 MOV ECX,ESI */
    {   /* 004aef37 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4aef3du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4aef37u; recomp_jump(c, 0x4aef3du); return;
}
__attribute__((noinline)) void fn_004aef3d(X86 *RECOMP_CTX c) {
    {   /* 004aef3d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aef3e CALL 0x7194e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aef43u);
        recomp_call(c, 0x7194e0u);
    }
    c->eip = 0x4aef3eu; recomp_jump(c, 0x4aef43u); return;
}
__attribute__((noinline)) void fn_004aef43(X86 *RECOMP_CTX c) {
    {   /* 004aef43 ADD ESP,0x8 */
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
    {   /* 004aef46 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aef48 MOV ECX,ESI */
    {   /* 004aef4a CALL 0x4d3ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aef4fu);
        recomp_call(c, 0x4d3ea0u);
    }
    c->eip = 0x4aef4au; recomp_jump(c, 0x4aef4fu); return;
}
__attribute__((noinline)) void fn_004aef4f(X86 *RECOMP_CTX c) {
    {   /* 004aef4f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004aef50 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004aef51 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004aef52 RET */
}
__attribute__((noinline)) void fn_004aef53(X86 *RECOMP_CTX c) {
    {   /* 004aef53 PUSH 0x9ffa88 */
        uint32_t v_ = 0x9ffa88u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aef58 MOV ECX,ESI */
    {   /* 004aef5a CALL 0x4cf400 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aef5fu);
        recomp_call(c, 0x4cf400u);
    }
    c->eip = 0x4aef5au; recomp_jump(c, 0x4aef5fu); return;
}
__attribute__((noinline)) void fn_004aef5f(X86 *RECOMP_CTX c) {
    {   /* 004aef5f PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aef61 MOV ECX,ESI */
    {   /* 004aef63 CALL 0x4d3ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aef68u);
        recomp_call(c, 0x4d3ea0u);
    }
    c->eip = 0x4aef63u; recomp_jump(c, 0x4aef68u); return;
}
__attribute__((noinline)) void fn_004aef68(X86 *RECOMP_CTX c) {
    {   /* 004aef68 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004aef69 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x4aef69u; recomp_jump(c, 0x4aef6au); return;
}
__attribute__((noinline)) void fn_004aef6a(X86 *RECOMP_CTX c) {
    {   /* 004aef6a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004aef6b RET */
}
__attribute__((noinline)) void fn_004aef70(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->fs_base);  /* 004aef70 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004aef76 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aef78 PUSH 0x979d46 */
        uint32_t v_ = 0x979d46u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aef7d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004aef7e MOV dword ptr FS:[0x0],ESP */
    {   /* 004aef85 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = rd32((c->r[4] + 0x14u));  /* 004aef86 MOV EBP,dword ptr [ESP + 0x14] */
    {   /* 004aef8a PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aef8b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aef8c PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = c->r[1];  /* 004aef8d MOV EDI,ECX */
    {   /* 004aef8f CALL 0x4aa3c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aef94u);
        recomp_call(c, 0x4aa3c0u);
    }
    c->eip = 0x4aef8fu; recomp_jump(c, 0x4aef94u); return;
}
__attribute__((noinline)) void fn_004aef94(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004aef94 MOV ESI,EAX */
    {   /* 004aef96 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aef98u; recomp_jump(c, 0x4af071u); return; }  /* 004aef98 JE 0x4af071 */
    c->eip = 0x4aef98u; recomp_jump(c, 0x4aef9eu); return;
}
__attribute__((noinline)) void fn_004aef9e(X86 *RECOMP_CTX c) {
    {   /* 004aef9e PUSH 0xae4090 */
        uint32_t v_ = 0xae4090u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004aefa3 MOV ECX,ESI */
    {   /* 004aefa5 CALL 0x6f2120 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aefaau);
        recomp_call(c, 0x6f2120u);
    }
    c->eip = 0x4aefa5u; recomp_jump(c, 0x4aefaau); return;
}
__attribute__((noinline)) void fn_004aefaa(X86 *RECOMP_CTX c) {
    {   /* 004aefaa TEST byte ptr [EDI + 0x64],0x2 */
        uint32_t r_ = (rd8((c->r[7] + 0x64u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aefaeu; recomp_jump(c, 0x4af065u); return; }  /* 004aefae JE 0x4af065 */
    c->eip = 0x4aefaeu; recomp_jump(c, 0x4aefb4u); return;
}
__attribute__((noinline)) void fn_004aefb4(X86 *RECOMP_CTX c) {
    {   /* 004aefb4 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aefb6u; recomp_jump(c, 0x4aefc7u); return; }  /* 004aefb6 JE 0x4aefc7 */
    c->eip = 0x4aefb6u; recomp_jump(c, 0x4aefb8u); return;
}
__attribute__((noinline)) void fn_004aefb8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x8u));  /* 004aefb8 MOV ECX,dword ptr [EBP + 0x8] */
    c->r[1] = shr32_f(c, c->r[1], 0xdu);  /* 004aefbb SHR ECX,0xd */
    {   /* 004aefbe TEST CL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[1] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4aefc1u; recomp_jump(c, 0x4af065u); return; }  /* 004aefc1 JNE 0x4af065 */
    c->eip = 0x4aefc1u; recomp_jump(c, 0x4aefc7u); return;
}
__attribute__((noinline)) void fn_004aefc7(X86 *RECOMP_CTX c) {
    {   /* 004aefc7 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004aefc9 OR EBP,0xffffffff */
        uint32_t r_ = (c->r[5] | 0xffffffffu) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004aefcc CMP EAX,EDI */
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
    if (!c->eflags_zf) { c->eip = 0x4aefceu; recomp_jump(c, 0x4af015u); return; }  /* 004aefce JNE 0x4af015 */
    c->eip = 0x4aefceu; recomp_jump(c, 0x4aefd0u); return;
}
__attribute__((noinline)) void fn_004aefd0(X86 *RECOMP_CTX c) {
    {   /* 004aefd0 PUSH 0x44 */
        uint32_t v_ = 0x44u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aefd2 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aefd7u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4aefd2u; recomp_jump(c, 0x4aefd7u); return;
}
__attribute__((noinline)) void fn_004aefd7(X86 *RECOMP_CTX c) {
    {   /* 004aefd7 ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 004aefda MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 004aefde CMP EAX,EDI */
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
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[7]));  /* 004aefe0 MOV dword ptr [ESP + 0x14],EDI */
    if (c->eflags_zf) { c->eip = 0x4aefe4u; recomp_jump(c, 0x4aefefu); return; }  /* 004aefe4 JE 0x4aefef */
    c->eip = 0x4aefe4u; recomp_jump(c, 0x4aefe6u); return;
}
__attribute__((noinline)) void fn_004aefe6(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004aefe6 MOV ECX,EAX */
    {   /* 004aefe8 CALL 0x5fdb80 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aefedu);
        recomp_call(c, 0x5fdb80u);
    }
    c->eip = 0x4aefe8u; recomp_jump(c, 0x4aefedu); return;
}
__attribute__((noinline)) void fn_004aefed(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004aefed MOV EDI,EAX */
    c->eip = 0x4aefedu; recomp_jump(c, 0x4aefefu); return;
}
__attribute__((noinline)) void fn_004aefef(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(0xadac90u);  /* 004aefef MOV EDX,dword ptr [0xadac90] */
    {   /* 004aeff5 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004aeff6 MOV ECX,EDI */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[5]));  /* 004aeff8 MOV dword ptr [ESP + 0x18],EBP */
    {   /* 004aeffc CALL 0x5fdbc0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af001u);
        recomp_call(c, 0x5fdbc0u);
    }
    c->eip = 0x4aeffcu; recomp_jump(c, 0x4af001u); return;
}
__attribute__((noinline)) void fn_004af001(X86 *RECOMP_CTX c) {
    {   /* 004af001 PUSH 0x4ae7b0 */
        uint32_t v_ = 0x4ae7b0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004af006 MOV ECX,EDI */
    {   /* 004af008 CALL 0x5116d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af00du);
        recomp_call(c, 0x5116d0u);
    }
    c->eip = 0x4af008u; recomp_jump(c, 0x4af00du); return;
}
__attribute__((noinline)) void fn_004af00d(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004af00d MOV EAX,dword ptr [EDI] */
    {   /* 004af00f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004af010 MOV ECX,EDI */
    {   /* 004af012 CALL dword ptr [EAX + 0x58] */
        uint32_t t_ = rd32((c->r[0] + 0x58u));
        c->r[4] -= 4; wr32(c->r[4], 0x4af015u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4af012u; recomp_jump(c, 0x4af015u); return;
}
__attribute__((noinline)) void fn_004af015(X86 *RECOMP_CTX c) {
    {   /* 004af015 PUSH 0xa3ccc0 */
        uint32_t v_ = 0xa3ccc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004af01a MOV ECX,ESI */
    {   /* 004af01c CALL 0x6f1a10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af021u);
        recomp_call(c, 0x6f1a10u);
    }
    c->eip = 0x4af01cu; recomp_jump(c, 0x4af021u); return;
}
__attribute__((noinline)) void fn_004af021(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004af021 MOV EDI,EAX */
    {   /* 004af023 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af025u; recomp_jump(c, 0x4af05fu); return; }  /* 004af025 JNE 0x4af05f */
    c->eip = 0x4af025u; recomp_jump(c, 0x4af027u); return;
}
__attribute__((noinline)) void fn_004af027(X86 *RECOMP_CTX c) {
    {   /* 004af027 PUSH 0x10 */
        uint32_t v_ = 0x10u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af029 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af02eu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4af029u; recomp_jump(c, 0x4af02eu); return;
}
__attribute__((noinline)) void fn_004af02e(X86 *RECOMP_CTX c) {
    {   /* 004af02e ADD ESP,0x4 */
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
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[0]));  /* 004af031 MOV dword ptr [ESP + 0x1c],EAX */
    {   /* 004af035 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(0x1u));  /* 004af037 MOV dword ptr [ESP + 0x14],0x1 */
    if (c->eflags_zf) { c->eip = 0x4af03fu; recomp_jump(c, 0x4af04au); return; }  /* 004af03f JE 0x4af04a */
    c->eip = 0x4af03fu; recomp_jump(c, 0x4af041u); return;
}
__attribute__((noinline)) void fn_004af041(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004af041 MOV ECX,EAX */
    {   /* 004af043 CALL 0x718980 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af048u);
        recomp_call(c, 0x718980u);
    }
    c->eip = 0x4af043u; recomp_jump(c, 0x4af048u); return;
}
__attribute__((noinline)) void fn_004af048(X86 *RECOMP_CTX c) {
    c->eip = 0x4af048u; recomp_jump(c, 0x4af04cu); return;  /* 004af048 JMP 0x4af04c */
}
__attribute__((noinline)) void fn_004af04a(X86 *RECOMP_CTX c) {
    {   /* 004af04a XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4af04au; recomp_jump(c, 0x4af04cu); return;
}
__attribute__((noinline)) void fn_004af04c(X86 *RECOMP_CTX c) {
    {   /* 004af04c PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af04d PUSH 0xa3ccc0 */
        uint32_t v_ = 0xa3ccc0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004af052 MOV ECX,ESI */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 004af054 MOV dword ptr [ESP + 0x1c],EBP */
    c->r[7] = c->r[0];  /* 004af058 MOV EDI,EAX */
    {   /* 004af05a CALL 0x6f1890 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af05fu);
        recomp_call(c, 0x6f1890u);
    }
    c->eip = 0x4af05au; recomp_jump(c, 0x4af05fu); return;
}
__attribute__((noinline)) void fn_004af05f(X86 *RECOMP_CTX c) {
    {   /* 004af05f OR dword ptr [EDI + 0xc],0x1 */
        uint32_t ad_ = (c->r[7] + 0xcu);
        uint32_t r_ = (rd32(ad_) | 0x1u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4af063u; recomp_jump(c, 0x4af071u); return;  /* 004af063 JMP 0x4af071 */
}
__attribute__((noinline)) void fn_004af065(X86 *RECOMP_CTX c) {
    {   /* 004af065 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af067u; recomp_jump(c, 0x4af071u); return; }  /* 004af067 JE 0x4af071 */
    c->eip = 0x4af067u; recomp_jump(c, 0x4af069u); return;
}
__attribute__((noinline)) void fn_004af069(X86 *RECOMP_CTX c) {
    {   /* 004af069 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004af06a MOV ECX,ESI */
    {   /* 004af06c CALL 0x6f1f90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af071u);
        recomp_call(c, 0x6f1f90u);
    }
    c->eip = 0x4af06cu; recomp_jump(c, 0x4af071u); return;
}
__attribute__((noinline)) void fn_004af071(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 004af071 MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 004af075 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 004af076 MOV EAX,ESI */
    {   /* 004af078 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004af079 MOV dword ptr FS:[0x0],ECX */
    {   /* 004af080 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004af081 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004af084 RET 0x4 */
}
__attribute__((noinline)) void fn_004af090(X86 *RECOMP_CTX c) {
    {   /* 004af090 SUB ESP,0xc */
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
    c->r[1] = rd32(0xad51d4u);  /* 004af093 MOV ECX,dword ptr [0xad51d4] */
    {   /* 004af099 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af09a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af09b ADD ECX,0x44 */
        uint32_t a_ = c->r[1], b_ = 0x44u;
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
    {   /* 004af09e CALL 0x41f5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af0a3u);
        recomp_call(c, 0x41f5f0u);
    }
    c->eip = 0x4af09eu; recomp_jump(c, 0x4af0a3u); return;
}
__attribute__((noinline)) void fn_004af0a3(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004af0a3 MOV ESI,EAX */
    {   /* 004af0a5 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004af0a7 CMP ESI,EDI */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 004af0a9 MOV dword ptr [ESP + 0x10],ESI */
    if (c->eflags_zf) { c->eip = 0x4af0adu; recomp_jump(c, 0x4af242u); return; }  /* 004af0ad JE 0x4af242 */
    c->eip = 0x4af0adu; recomp_jump(c, 0x4af0b3u); return;
}
__attribute__((noinline)) void fn_004af0b3(X86 *RECOMP_CTX c) {
    {   /* 004af0b3 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af0b5 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af0bau);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4af0b5u; recomp_jump(c, 0x4af0bau); return;
}
__attribute__((noinline)) void fn_004af0ba(X86 *RECOMP_CTX c) {
    {   /* 004af0ba ADD ESP,0x4 */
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
    {   /* 004af0bd CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x4af0bfu; recomp_jump(c, 0x4af0ccu); return; }  /* 004af0bf JE 0x4af0cc */
    c->eip = 0x4af0bfu; recomp_jump(c, 0x4af0c1u); return;
}
__attribute__((noinline)) void fn_004af0c1(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 004af0c1 MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 004af0c3 MOV dword ptr [EAX + 0x4],EDI */
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[0]));  /* 004af0c6 MOV dword ptr [ESP + 0x8],EAX */
    c->eip = 0x4af0cau; recomp_jump(c, 0x4af0d0u); return;  /* 004af0ca JMP 0x4af0d0 */
}
__attribute__((noinline)) void fn_004af0cc(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x8u), (uint32_t)(c->r[7]));  /* 004af0cc MOV dword ptr [ESP + 0x8],EDI */
    c->eip = 0x4af0ccu; recomp_jump(c, 0x4af0d0u); return;
}
__attribute__((noinline)) void fn_004af0d0(X86 *RECOMP_CTX c) {
    {   /* 004af0d0 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af0d1 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af0d2 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af0d4 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af0d9u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4af0d4u; recomp_jump(c, 0x4af0d9u); return;
}
__attribute__((noinline)) void fn_004af0d9(X86 *RECOMP_CTX c) {
    {   /* 004af0d9 ADD ESP,0x4 */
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
    {   /* 004af0dc CMP EAX,EDI */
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
    if (c->eflags_zf) { c->eip = 0x4af0deu; recomp_jump(c, 0x4af0e9u); return; }  /* 004af0de JE 0x4af0e9 */
    c->eip = 0x4af0deu; recomp_jump(c, 0x4af0e0u); return;
}
__attribute__((noinline)) void fn_004af0e0(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 004af0e0 MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[7]));  /* 004af0e2 MOV dword ptr [EAX + 0x4],EDI */
    c->r[5] = c->r[0];  /* 004af0e5 MOV EBP,EAX */
    c->eip = 0x4af0e7u; recomp_jump(c, 0x4af0ebu); return;  /* 004af0e7 JMP 0x4af0eb */
}
__attribute__((noinline)) void fn_004af0e9(X86 *RECOMP_CTX c) {
    {   /* 004af0e9 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4af0e9u; recomp_jump(c, 0x4af0ebu); return;
}
__attribute__((noinline)) void fn_004af0eb(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[6] + 0xcu));  /* 004af0eb MOV EBX,dword ptr [ESI + 0xc] */
    {   /* 004af0ee CMP EBX,EDI */
        uint32_t a_ = c->r[3], b_ = c->r[7];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[5]));  /* 004af0f0 MOV dword ptr [ESP + 0x14],EBP */
    if (c->eflags_zf) { c->eip = 0x4af0f4u; recomp_jump(c, 0x4af145u); return; }  /* 004af0f4 JE 0x4af145 */
    c->eip = 0x4af0f4u; recomp_jump(c, 0x4af0f6u); return;
}
__attribute__((noinline)) void fn_004af0f6(X86 *RECOMP_CTX c) {
    c->r[7] = rd32(c->r[3]);  /* 004af0f6 MOV EDI,dword ptr [EBX] */
    {   /* 004af0f8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af0fau; recomp_jump(c, 0x4af145u); return; }  /* 004af0fa JE 0x4af145 */
    c->eip = 0x4af0fau; recomp_jump(c, 0x4af0fcu); return;
}
__attribute__((noinline)) void fn_004af0fc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[5] + 0x4u));  /* 004af0fc MOV ECX,dword ptr [EBP + 0x4] */
    {   /* 004af0ff TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[5] + 0x4u);  /* 004af101 LEA EAX,dword ptr [EBP + 0x4] */
    c->r[6] = c->r[5];  /* 004af104 MOV ESI,EBP */
    if (c->eflags_zf) { c->eip = 0x4af106u; recomp_jump(c, 0x4af114u); return; }  /* 004af106 JE 0x4af114 */
    c->eip = 0x4af106u; recomp_jump(c, 0x4af108u); return;
}
__attribute__((noinline)) void fn_004af108(X86 *RECOMP_CTX c) {
L_004af108: ;
    c->r[6] = rd32(c->r[0]);  /* 004af108 MOV ESI,dword ptr [EAX] */
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 004af10a MOV ECX,dword ptr [ESI + 0x4] */
    {   /* 004af10d TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[6] + 0x4u);  /* 004af10f LEA EAX,dword ptr [ESI + 0x4] */
    if (!c->eflags_zf) { recomp_jump(c, 0x004af108u); }  /* 004af112 JNE 0x4af108 */
    c->eip = 0x4af112u; recomp_jump(c, 0x4af114u); return;
}
__attribute__((noinline)) void fn_004af114(X86 *RECOMP_CTX c) {
    {   /* 004af114 CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x4af117u; recomp_jump(c, 0x4af13cu); return; }  /* 004af117 JE 0x4af13c */
    c->eip = 0x4af117u; recomp_jump(c, 0x4af119u); return;
}
__attribute__((noinline)) void fn_004af119(X86 *RECOMP_CTX c) {
    {   /* 004af119 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af11b CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af120u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4af11bu; recomp_jump(c, 0x4af120u); return;
}
__attribute__((noinline)) void fn_004af120(X86 *RECOMP_CTX c) {
    {   /* 004af120 ADD ESP,0x4 */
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
    {   /* 004af123 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af125u; recomp_jump(c, 0x4af135u); return; }  /* 004af125 JE 0x4af135 */
    c->eip = 0x4af125u; recomp_jump(c, 0x4af127u); return;
}
__attribute__((noinline)) void fn_004af127(X86 *RECOMP_CTX c) {
    wr32(c->r[0], (uint32_t)(c->r[7]));  /* 004af127 MOV dword ptr [EAX],EDI */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 004af129 MOV dword ptr [EAX + 0x4],0x0 */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 004af130 MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x4af133u; recomp_jump(c, 0x4af13eu); return;  /* 004af133 JMP 0x4af13e */
}
__attribute__((noinline)) void fn_004af135(X86 *RECOMP_CTX c) {
    {   /* 004af135 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 004af137 MOV dword ptr [ESI + 0x4],EAX */
    c->eip = 0x4af13au; recomp_jump(c, 0x4af13eu); return;  /* 004af13a JMP 0x4af13e */
}
__attribute__((noinline)) void fn_004af13c(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(c->r[7]));  /* 004af13c MOV dword ptr [ESI],EDI */
    c->eip = 0x4af13cu; recomp_jump(c, 0x4af13eu); return;
}
__attribute__((noinline)) void fn_004af13e(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[3] + 0x4u));  /* 004af13e MOV EBX,dword ptr [EBX + 0x4] */
    {   /* 004af141 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af143u; recomp_jump(c, 0x4af0f6u); return; }  /* 004af143 JNE 0x4af0f6 */
    c->eip = 0x4af143u; recomp_jump(c, 0x4af145u); return;
}
__attribute__((noinline)) void fn_004af145(X86 *RECOMP_CTX c) {
    {   /* 004af145 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004af147 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004af148 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    if (c->eflags_zf) { c->eip = 0x4af149u; recomp_jump(c, 0x4af1dfu); return; }  /* 004af149 JE 0x4af1df */
    c->eip = 0x4af149u; recomp_jump(c, 0x4af14fu); return;
}
__attribute__((noinline)) void fn_004af14f(X86 *RECOMP_CTX c) {
    ;  /* 004af14f NOP */
    c->eip = 0x4af14fu; recomp_jump(c, 0x4af150u); return;
}
__attribute__((noinline)) void fn_004af150(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 004af150 MOV EAX,dword ptr [ESP + 0xc] */
    c->r[6] = rd32(c->r[0]);  /* 004af154 MOV ESI,dword ptr [EAX] */
    {   /* 004af156 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af158u; recomp_jump(c, 0x4af1dfu); return; }  /* 004af158 JE 0x4af1df */
    c->eip = 0x4af158u; recomp_jump(c, 0x4af15eu); return;
}
__attribute__((noinline)) void fn_004af15e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af15e MOV ECX,ESI */
    {   /* 004af160 CALL 0x5d2050 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af165u);
        recomp_call(c, 0x5d2050u);
    }
    c->eip = 0x4af160u; recomp_jump(c, 0x4af165u); return;
}
__attribute__((noinline)) void fn_004af165(X86 *RECOMP_CTX c) {
    {   /* 004af165 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af167u; recomp_jump(c, 0x4af19bu); return; }  /* 004af167 JE 0x4af19b */
    c->eip = 0x4af167u; recomp_jump(c, 0x4af169u); return;
}
__attribute__((noinline)) void fn_004af169(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[0] + 0x20u))) & 0xffu);  /* 004af169 MOV AL,byte ptr [EAX + 0x20] */
    {   /* 004af16c CMP AL,0x1 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x1u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af16eu; recomp_jump(c, 0x4af174u); return; }  /* 004af16e JE 0x4af174 */
    c->eip = 0x4af16eu; recomp_jump(c, 0x4af170u); return;
}
__attribute__((noinline)) void fn_004af170(X86 *RECOMP_CTX c) {
    {   /* 004af170 CMP AL,0x7 */
        uint32_t a_ = (uint8_t)c->r[0], b_ = 0x7u;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af172u; recomp_jump(c, 0x4af19bu); return; }  /* 004af172 JNE 0x4af19b */
    c->eip = 0x4af172u; recomp_jump(c, 0x4af174u); return;
}
__attribute__((noinline)) void fn_004af174(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af174 MOV ECX,ESI */
    {   /* 004af176 CALL 0x6454b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af17bu);
        recomp_call(c, 0x6454b0u);
    }
    c->eip = 0x4af176u; recomp_jump(c, 0x4af17bu); return;
}
__attribute__((noinline)) void fn_004af17b(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x58u));  /* 004af17b MOV ESI,dword ptr [ESI + 0x58] */
    c->r[7] = rd32(c->r[6]);  /* 004af17e MOV EDI,dword ptr [ESI] */
    c->r[1] = 0xad5064u;  /* 004af180 MOV ECX,0xad5064 */
    {   /* 004af185 CALL 0x4029e0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af18au);
        recomp_call(c, 0x4029e0u);
    }
    c->eip = 0x4af185u; recomp_jump(c, 0x4af18au); return;
}
__attribute__((noinline)) void fn_004af18a(X86 *RECOMP_CTX c) {
    {   /* 004af18a FSUB float ptr [0x9eb4e0] */
        double v_ = (double)rdf32(0x9eb4e0u);
        fset(c, 0, fx87(c, ST(c, 0) - v_));
    }
    {   /* 004af190 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004af191 MOV ECX,ESI */
    {   /* 004af193 FSTP float ptr [ESP] */
        wrf32(c->r[4], fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004af196 CALL dword ptr [EDI + 0x1c] */
        uint32_t t_ = rd32((c->r[7] + 0x1cu));
        c->r[4] -= 4; wr32(c->r[4], 0x4af199u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4af196u; recomp_jump(c, 0x4af199u); return;
}
__attribute__((noinline)) void fn_004af199(X86 *RECOMP_CTX c) {
    c->eip = 0x4af199u; recomp_jump(c, 0x4af1ccu); return;  /* 004af199 JMP 0x4af1cc */
}
__attribute__((noinline)) void fn_004af19b(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x8u));  /* 004af19b MOV EDI,dword ptr [ESP + 0x8] */
    {   /* 004af19f CMP dword ptr [EDI],0x0 */
        uint32_t ad_ = c->r[7];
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
    if (c->eflags_zf) { c->eip = 0x4af1a2u; recomp_jump(c, 0x4af1cau); return; }  /* 004af1a2 JE 0x4af1ca */
    c->eip = 0x4af1a2u; recomp_jump(c, 0x4af1a4u); return;
}
__attribute__((noinline)) void fn_004af1a4(X86 *RECOMP_CTX c) {
    {   /* 004af1a4 PUSH 0x8 */
        uint32_t v_ = 0x8u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af1a6 CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af1abu);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4af1a6u; recomp_jump(c, 0x4af1abu); return;
}
__attribute__((noinline)) void fn_004af1ab(X86 *RECOMP_CTX c) {
    {   /* 004af1ab ADD ESP,0x4 */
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
    {   /* 004af1ae TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af1b0u; recomp_jump(c, 0x4af1bfu); return; }  /* 004af1b0 JE 0x4af1bf */
    c->eip = 0x4af1b0u; recomp_jump(c, 0x4af1b2u); return;
}
__attribute__((noinline)) void fn_004af1b2(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[7]);  /* 004af1b2 MOV ECX,dword ptr [EDI] */
    wr32(c->r[0], (uint32_t)(c->r[1]));  /* 004af1b4 MOV dword ptr [EAX],ECX */
    wr32((c->r[0] + 0x4u), (uint32_t)(0x0u));  /* 004af1b6 MOV dword ptr [EAX + 0x4],0x0 */
    c->eip = 0x4af1bdu; recomp_jump(c, 0x4af1c1u); return;  /* 004af1bd JMP 0x4af1c1 */
}
__attribute__((noinline)) void fn_004af1bf(X86 *RECOMP_CTX c) {
    {   /* 004af1bf XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4af1bfu; recomp_jump(c, 0x4af1c1u); return;
}
__attribute__((noinline)) void fn_004af1c1(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 004af1c1 MOV EDX,dword ptr [EDI + 0x4] */
    wr32((c->r[0] + 0x4u), (uint32_t)(c->r[2]));  /* 004af1c4 MOV dword ptr [EAX + 0x4],EDX */
    wr32((c->r[7] + 0x4u), (uint32_t)(c->r[0]));  /* 004af1c7 MOV dword ptr [EDI + 0x4],EAX */
    c->eip = 0x4af1c7u; recomp_jump(c, 0x4af1cau); return;
}
__attribute__((noinline)) void fn_004af1ca(X86 *RECOMP_CTX c) {
    wr32(c->r[7], (uint32_t)(c->r[6]));  /* 004af1ca MOV dword ptr [EDI],ESI */
    c->eip = 0x4af1cau; recomp_jump(c, 0x4af1ccu); return;
}
__attribute__((noinline)) void fn_004af1cc(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0xcu));  /* 004af1cc MOV EAX,dword ptr [ESP + 0xc] */
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004af1d0 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004af1d3 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[0]));  /* 004af1d5 MOV dword ptr [ESP + 0xc],EAX */
    if (!c->eflags_zf) { c->eip = 0x4af1d9u; recomp_jump(c, 0x4af150u); return; }  /* 004af1d9 JNE 0x4af150 */
    c->eip = 0x4af1d9u; recomp_jump(c, 0x4af1dfu); return;
}
__attribute__((noinline)) void fn_004af1df(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x8u));  /* 004af1df MOV ESI,dword ptr [ESP + 0x8] */
    c->r[7] = c->r[6];  /* 004af1e3 MOV EDI,ESI */
    {   /* 004af1e5 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af1e7u; recomp_jump(c, 0x4af20cu); return; }  /* 004af1e7 JE 0x4af20c */
    c->eip = 0x4af1e7u; recomp_jump(c, 0x4af1e9u); return;
}
__attribute__((noinline)) void fn_004af1e9(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 004af1e9 LEA ESP,dword ptr [ESP] */
    c->eip = 0x4af1e9u; recomp_jump(c, 0x4af1f0u); return;
}
__attribute__((noinline)) void fn_004af1f0(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004af1f0 MOV EAX,dword ptr [ESI] */
    {   /* 004af1f2 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af1f4u; recomp_jump(c, 0x4af20cu); return; }  /* 004af1f4 JE 0x4af20c */
    c->eip = 0x4af1f4u; recomp_jump(c, 0x4af1f6u); return;
}
__attribute__((noinline)) void fn_004af1f6(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004af1f6 MOV ECX,dword ptr [0xad51d4] */
    {   /* 004af1fc PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af1fd ADD ECX,0x44 */
        uint32_t a_ = c->r[1], b_ = 0x44u;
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
    {   /* 004af200 CALL 0x421960 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af205u);
        recomp_call(c, 0x421960u);
    }
    c->eip = 0x4af200u; recomp_jump(c, 0x4af205u); return;
}
__attribute__((noinline)) void fn_004af205(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004af205 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 004af208 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af20au; recomp_jump(c, 0x4af1f0u); return; }  /* 004af20a JNE 0x4af1f0 */
    c->eip = 0x4af20au; recomp_jump(c, 0x4af20cu); return;
}
__attribute__((noinline)) void fn_004af20c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004af20c MOV ECX,EDI */
    {   /* 004af20e CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af213u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x4af20eu; recomp_jump(c, 0x4af213u); return;
}
__attribute__((noinline)) void fn_004af213(X86 *RECOMP_CTX c) {
    {   /* 004af213 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af214 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af219u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4af214u; recomp_jump(c, 0x4af219u); return;
}
__attribute__((noinline)) void fn_004af219(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004af219 MOV ECX,dword ptr [ESP + 0x14] */
    c->r[0] = rd32((c->r[1] + 0xcu));  /* 004af21d MOV EAX,dword ptr [ECX + 0xc] */
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 004af220 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 004af223 ADD ESP,0x4 */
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
    {   /* 004af226 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af228u; recomp_jump(c, 0x4af242u); return; }  /* 004af228 JNE 0x4af242 */
    c->eip = 0x4af228u; recomp_jump(c, 0x4af22au); return;
}
__attribute__((noinline)) void fn_004af22a(X86 *RECOMP_CTX c) {
    {   /* 004af22a CMP dword ptr [EAX],0x0 */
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
    if (!c->eflags_zf) { c->eip = 0x4af22du; recomp_jump(c, 0x4af242u); return; }  /* 004af22d JNE 0x4af242 */
    c->eip = 0x4af22du; recomp_jump(c, 0x4af22fu); return;
}
__attribute__((noinline)) void fn_004af22f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004af22f MOV ECX,dword ptr [0xad51d4] */
    {   /* 004af235 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004af236 ADD ECX,0x44 */
        uint32_t a_ = c->r[1], b_ = 0x44u;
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
    {   /* 004af239 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004af23a ADD ESP,0xc */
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
    c->eip = 0x4af23du; recomp_jump(c, 0x41f600u); return;  /* 004af23d JMP 0x41f600 */
}
__attribute__((noinline)) void fn_004af242(X86 *RECOMP_CTX c) {
    {   /* 004af242 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004af243 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004af244 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004af247 RET */
}
__attribute__((noinline)) void fn_004af250(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x6cu));  /* 004af250 MOV EAX,dword ptr [ECX + 0x6c] */
    {   /* 004af253 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af255u; recomp_jump(c, 0x4af25eu); return; }  /* 004af255 JNE 0x4af25e */
    c->eip = 0x4af255u; recomp_jump(c, 0x4af257u); return;
}
__attribute__((noinline)) void fn_004af257(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[1] + 0x68u));  /* 004af257 MOV EAX,dword ptr [ECX + 0x68] */
    {   /* 004af25a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af25cu; recomp_jump(c, 0x4af261u); return; }  /* 004af25c JE 0x4af261 */
    c->eip = 0x4af25cu; recomp_jump(c, 0x4af25eu); return;
}
__attribute__((noinline)) void fn_004af25e(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004af25e MOV AL,0x1 */
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004af260 RET */
}
__attribute__((noinline)) void fn_004af261(X86 *RECOMP_CTX c) {
    {   /* 004af261 XOR AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] ^ (uint8_t)c->r[0]) & 0xffu;
        c->r[0] = (c->r[0] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004af263 RET */
}
__attribute__((noinline)) void fn_004af270(X86 *RECOMP_CTX c) {
    {   /* 004af270 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af271 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af272 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x10u));  /* 004af273 MOV EDI,dword ptr [ESP + 0x10] */
    {   /* 004af277 XOR BL,BL */
        uint32_t r_ = ((uint8_t)c->r[3] ^ (uint8_t)c->r[3]) & 0xffu;
        c->r[3] = (c->r[3] & 0xffffff00u) | ((r_) & 0xffu);
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004af279 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[6] = c->r[1];  /* 004af27b MOV ESI,ECX */
    if (c->eflags_zf) { c->eip = 0x4af27du; recomp_jump(c, 0x4af29eu); return; }  /* 004af27d JE 0x4af29e */
    c->eip = 0x4af27du; recomp_jump(c, 0x4af27fu); return;
}
__attribute__((noinline)) void fn_004af27f(X86 *RECOMP_CTX c) {
    {   /* 004af27f PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af280 CALL 0x4ae850 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af285u);
        recomp_call(c, 0x4ae850u);
    }
    c->eip = 0x4af280u; recomp_jump(c, 0x4af285u); return;
}
__attribute__((noinline)) void fn_004af285(X86 *RECOMP_CTX c) {
    {   /* 004af285 ADD ESP,0x4 */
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
    {   /* 004af288 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af28au; recomp_jump(c, 0x4af29eu); return; }  /* 004af28a JE 0x4af29e */
    c->eip = 0x4af28au; recomp_jump(c, 0x4af28cu); return;
}
__attribute__((noinline)) void fn_004af28c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[6] + 0x68u);  /* 004af28c LEA EAX,dword ptr [ESI + 0x68] */
    {   /* 004af28f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af291u; recomp_jump(c, 0x4af29eu); return; }  /* 004af291 JE 0x4af29e */
    c->eip = 0x4af291u; recomp_jump(c, 0x4af293u); return;
}
__attribute__((noinline)) void fn_004af293(X86 *RECOMP_CTX c) {
    {   /* 004af293 CMP dword ptr [EAX],EDI */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x4af295u; recomp_jump(c, 0x4af2a6u); return; }  /* 004af295 JE 0x4af2a6 */
    c->eip = 0x4af295u; recomp_jump(c, 0x4af297u); return;
}
__attribute__((noinline)) void fn_004af297(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004af297 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004af29a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af29cu; recomp_jump(c, 0x4af293u); return; }  /* 004af29c JNE 0x4af293 */
    c->eip = 0x4af29cu; recomp_jump(c, 0x4af29eu); return;
}
__attribute__((noinline)) void fn_004af29e(X86 *RECOMP_CTX c) {
    {   /* 004af29e POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004af29f POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | (((uint8_t)c->r[3]) & 0xffu);  /* 004af2a0 MOV AL,BL */
    {   /* 004af2a2 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004af2a3 RET 0x4 */
}
__attribute__((noinline)) void fn_004af2a6(X86 *RECOMP_CTX c) {
    {   /* 004af2a6 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004af2a7 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = (c->r[0] & 0xffffff00u) | ((0x1u) & 0xffu);  /* 004af2a8 MOV AL,0x1 */
    {   /* 004af2aa POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004af2ab RET 0x4 */
}
__attribute__((noinline)) void fn_004af2b0(X86 *RECOMP_CTX c) {
    {   /* 004af2b0 SUB ESP,0x28 */
        uint32_t a_ = c->r[4], b_ = 0x28u;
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
    {   /* 004af2b3 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = rd32((c->r[4] + 0x30u));  /* 004af2b4 MOV EDI,dword ptr [ESP + 0x30] */
    {   /* 004af2b8 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af2bau; recomp_jump(c, 0x4af539u); return; }  /* 004af2ba JE 0x4af539 */
    c->eip = 0x4af2bau; recomp_jump(c, 0x4af2c0u); return;
}
__attribute__((noinline)) void fn_004af2c0(X86 *RECOMP_CTX c) {
    {   /* 004af2c0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x38u));  /* 004af2c1 MOV ESI,dword ptr [ESP + 0x38] */
    {   /* 004af2c5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af2c7u; recomp_jump(c, 0x4af538u); return; }  /* 004af2c7 JE 0x4af538 */
    c->eip = 0x4af2c7u; recomp_jump(c, 0x4af2cdu); return;
}
__attribute__((noinline)) void fn_004af2cd(X86 *RECOMP_CTX c) {
    {   /* 004af2cd CMP EDI,ESI */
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
    if (c->eflags_zf) { c->eip = 0x4af2cfu; recomp_jump(c, 0x4af538u); return; }  /* 004af2cf JE 0x4af538 */
    c->eip = 0x4af2cfu; recomp_jump(c, 0x4af2d5u); return;
}
__attribute__((noinline)) void fn_004af2d5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[7]);  /* 004af2d5 MOV EAX,dword ptr [EDI] */
    {   /* 004af2d7 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af2d8 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af2da PUSH 0xab1b18 */
        uint32_t v_ = 0xab1b18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af2df PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af2e4 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004af2e6 MOV ECX,EDI */
    {   /* 004af2e8 CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4af2eeu);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4af2e8u; recomp_jump(c, 0x4af2eeu); return;
}
__attribute__((noinline)) void fn_004af2ee(X86 *RECOMP_CTX c) {
    {   /* 004af2ee PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af2ef CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4af2f4u);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4af2efu; recomp_jump(c, 0x4af2f4u); return;
}
__attribute__((noinline)) void fn_004af2f4(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004af2f4 MOV EDX,dword ptr [ESI] */
    {   /* 004af2f6 ADD ESP,0x14 */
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
    {   /* 004af2f9 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af2fb PUSH 0xab1b18 */
        uint32_t v_ = 0xab1b18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af300 PUSH 0xaaf95c */
        uint32_t v_ = 0xaaf95cu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[3] = c->r[0];  /* 004af305 MOV EBX,EAX */
    {   /* 004af307 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004af309 MOV ECX,ESI */
    wr32((c->r[4] + 0x28u), (uint32_t)(c->r[3]));  /* 004af30b MOV dword ptr [ESP + 0x28],EBX */
    {   /* 004af30f CALL dword ptr [EDX + 0x170] */
        uint32_t t_ = rd32((c->r[2] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4af315u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4af30fu; recomp_jump(c, 0x4af315u); return;
}
__attribute__((noinline)) void fn_004af315(X86 *RECOMP_CTX c) {
    {   /* 004af315 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af316 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4af31bu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4af316u; recomp_jump(c, 0x4af31bu); return;
}
__attribute__((noinline)) void fn_004af31b(X86 *RECOMP_CTX c) {
    {   /* 004af31b ADD ESP,0x14 */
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
    {   /* 004af31e TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 004af320 MOV dword ptr [ESP + 0x10],EAX */
    if (c->eflags_zf) { c->eip = 0x4af324u; recomp_jump(c, 0x4af537u); return; }  /* 004af324 JE 0x4af537 */
    c->eip = 0x4af324u; recomp_jump(c, 0x4af32au); return;
}
__attribute__((noinline)) void fn_004af32a(X86 *RECOMP_CTX c) {
    {   /* 004af32a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af32cu; recomp_jump(c, 0x4af537u); return; }  /* 004af32c JE 0x4af537 */
    c->eip = 0x4af32cu; recomp_jump(c, 0x4af332u); return;
}
__attribute__((noinline)) void fn_004af332(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004af332 MOV ECX,EDI */
    {   /* 004af334 CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af339u);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x4af334u; recomp_jump(c, 0x4af339u); return;
}
__attribute__((noinline)) void fn_004af339(X86 *RECOMP_CTX c) {
    {   /* 004af339 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af33bu; recomp_jump(c, 0x4af537u); return; }  /* 004af33b JNE 0x4af537 */
    c->eip = 0x4af33bu; recomp_jump(c, 0x4af341u); return;
}
__attribute__((noinline)) void fn_004af341(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af341 MOV ECX,ESI */
    {   /* 004af343 CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af348u);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x4af343u; recomp_jump(c, 0x4af348u); return;
}
__attribute__((noinline)) void fn_004af348(X86 *RECOMP_CTX c) {
    {   /* 004af348 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af34au; recomp_jump(c, 0x4af537u); return; }  /* 004af34a JNE 0x4af537 */
    c->eip = 0x4af34au; recomp_jump(c, 0x4af350u); return;
}
__attribute__((noinline)) void fn_004af350(X86 *RECOMP_CTX c) {
    {   /* 004af350 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004af351 MOV ECX,EDI */
    {   /* 004af353 CALL 0x4cde10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af358u);
        recomp_call(c, 0x4cde10u);
    }
    c->eip = 0x4af353u; recomp_jump(c, 0x4af358u); return;
}
__attribute__((noinline)) void fn_004af358(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af358 MOV ECX,ESI */
    c->r[5] = c->r[0];  /* 004af35a MOV EBP,EAX */
    {   /* 004af35c CALL 0x4cde10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af361u);
        recomp_call(c, 0x4cde10u);
    }
    c->eip = 0x4af35cu; recomp_jump(c, 0x4af361u); return;
}
__attribute__((noinline)) void fn_004af361(X86 *RECOMP_CTX c) {
    {   /* 004af361 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004af363 MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_zf) { c->eip = 0x4af367u; recomp_jump(c, 0x4af52du); return; }  /* 004af367 JE 0x4af52d */
    c->eip = 0x4af367u; recomp_jump(c, 0x4af36du); return;
}
__attribute__((noinline)) void fn_004af36d(X86 *RECOMP_CTX c) {
    {   /* 004af36d TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af36fu; recomp_jump(c, 0x4af52du); return; }  /* 004af36f JE 0x4af52d */
    c->eip = 0x4af36fu; recomp_jump(c, 0x4af375u); return;
}
__attribute__((noinline)) void fn_004af375(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32(0xadac90u));  /* 004af375 FLD float ptr [0xadac90] */
    c->r[0] = rd32(0xadaca8u);  /* 004af37b MOV EAX,dword ptr [0xadaca8] */
    {   /* 004af380 FADD float ptr [0x9ec940] */
        double v_ = (double)rdf32(0x9ec940u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[0]));  /* 004af386 MOV dword ptr [ESP + 0x10],EAX */
    fpush(c, (double)rdf32(0xadaca8u));  /* 004af38a FLD float ptr [0xadaca8] */
    {   /* 004af390 FCOMP ST1 */
        fcom(c, ST(c, 0), ST(c, 1));
        fdrop(c);
    }
    c->r[0] = (c->r[0] & 0xffff0000u) | fstsw(c);  /* 004af392 FNSTSW AX */
    {   /* 004af394 TEST AH,0x41 */
        uint32_t r_ = ((uint8_t)(c->r[0] >> 8) & 0x41u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af397u; recomp_jump(c, 0x4af3a7u); return; }  /* 004af397 JNE 0x4af3a7 */
    c->eip = 0x4af397u; recomp_jump(c, 0x4af399u); return;
}
__attribute__((noinline)) void fn_004af399(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadaca8u);  /* 004af399 MOV ECX,dword ptr [0xadaca8] */
    fdrop(c);  /* 004af39f FSTP ST0 */
    wr32((c->r[4] + 0x3cu), (uint32_t)(c->r[1]));  /* 004af3a1 MOV dword ptr [ESP + 0x3c],ECX */
    c->eip = 0x4af3a5u; recomp_jump(c, 0x4af3abu); return;  /* 004af3a5 JMP 0x4af3ab */
}
__attribute__((noinline)) void fn_004af3a7(X86 *RECOMP_CTX c) {
    {   /* 004af3a7 FSTP float ptr [ESP + 0x3c] */
        wrf32((c->r[4] + 0x3cu), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x4af3a7u; recomp_jump(c, 0x4af3abu); return;
}
__attribute__((noinline)) void fn_004af3ab(X86 *RECOMP_CTX c) {
    {   /* 004af3ab PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004af3ac MOV ECX,EBP */
    {   /* 004af3ae CALL 0x84b4b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af3b3u);
        recomp_call(c, 0x84b4b0u);
    }
    c->eip = 0x4af3aeu; recomp_jump(c, 0x4af3b3u); return;
}
__attribute__((noinline)) void fn_004af3b3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af3b3 MOV ECX,ESI */
    {   /* 004af3b5 CALL 0x4ce0d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af3bau);
        recomp_call(c, 0x4ce0d0u);
    }
    c->eip = 0x4af3b5u; recomp_jump(c, 0x4af3bau); return;
}
__attribute__((noinline)) void fn_004af3ba(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 004af3ba MOV EBX,EAX */
    {   /* 004af3bc TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af3beu; recomp_jump(c, 0x4af3dbu); return; }  /* 004af3be JE 0x4af3db */
    c->eip = 0x4af3beu; recomp_jump(c, 0x4af3c0u); return;
}
__attribute__((noinline)) void fn_004af3c0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[3]);  /* 004af3c0 MOV EDX,dword ptr [EBX] */
    c->r[1] = c->r[3];  /* 004af3c2 MOV ECX,EBX */
    {   /* 004af3c4 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x4af3cau);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4af3c4u; recomp_jump(c, 0x4af3cau); return;
}
__attribute__((noinline)) void fn_004af3ca(X86 *RECOMP_CTX c) {
    {   /* 004af3ca PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004af3cb MOV ECX,EBP */
    {   /* 004af3cd CALL 0x429d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af3d2u);
        recomp_call(c, 0x429d20u);
    }
    c->eip = 0x4af3cdu; recomp_jump(c, 0x4af3d2u); return;
}
__attribute__((noinline)) void fn_004af3d2(X86 *RECOMP_CTX c) {
    {   /* 004af3d2 ADD EBX,0x20 */
        uint32_t a_ = c->r[3], b_ = 0x20u;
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
    {   /* 004af3d5 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4af3d6u; recomp_jump(c, 0x4af463u); return;  /* 004af3d6 JMP 0x4af463 */
}
__attribute__((noinline)) void fn_004af3db(X86 *RECOMP_CTX c) {
    {   /* 004af3db PUSH 0x40490fdb */
        uint32_t v_ = 0x40490fdbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 004af3e0 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 004af3e4 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004af3e5 MOV ECX,ESI */
    {   /* 004af3e7 CALL 0x4d2200 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af3ecu);
        recomp_call(c, 0x4d2200u);
    }
    c->eip = 0x4af3e7u; recomp_jump(c, 0x4af3ecu); return;
}
__attribute__((noinline)) void fn_004af3ec(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004af3ec MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 004af3f0 TEST byte ptr [ECX + 0x64],0x2 */
        uint32_t r_ = (rd8((c->r[1] + 0x64u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 004af3f4 LEA ECX,dword ptr [ESP + 0x20] */
    if (c->eflags_zf) { c->eip = 0x4af3f8u; recomp_jump(c, 0x4af401u); return; }  /* 004af3f8 JE 0x4af401 */
    c->eip = 0x4af3f8u; recomp_jump(c, 0x4af3fau); return;
}
__attribute__((noinline)) void fn_004af3fa(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 004af3fa MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 004af3fe PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4af3ffu; recomp_jump(c, 0x4af406u); return;  /* 004af3ff JMP 0x4af406 */
}
__attribute__((noinline)) void fn_004af401(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004af401 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004af405 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4af405u; recomp_jump(c, 0x4af406u); return;
}
__attribute__((noinline)) void fn_004af406(X86 *RECOMP_CTX c) {
    {   /* 004af406 CALL 0x686680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af40bu);
        recomp_call(c, 0x686680u);
    }
    c->eip = 0x4af406u; recomp_jump(c, 0x4af40bu); return;
}
__attribute__((noinline)) void fn_004af40b(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004af40b MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004af40d MOV ECX,ESI */
    {   /* 004af40f CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x4af415u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4af40fu; recomp_jump(c, 0x4af415u); return;
}
__attribute__((noinline)) void fn_004af415(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[1] = c->r[5];  /* 004af41c MOV ECX,EBP */
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = (c->r[4] + 0x2cu);  /* 004af42b LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 004af42f PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af430 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004af434 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004af438 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004af43c CALL 0x429d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af441u);
        recomp_call(c, 0x429d20u);
    }
    c->eip = 0x4af43cu; recomp_jump(c, 0x4af441u); return;
}
__attribute__((noinline)) void fn_004af441(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[6] + 0x28u)));  /* 004af441 FLD float ptr [ESI + 0x28] */
    c->r[1] = (c->r[4] + 0x2cu);  /* 004af444 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 004af448 FADD float ptr [0x9f9200] */
        double v_ = (double)rdf32(0x9f9200u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 004af44e MOV dword ptr [ESP + 0x2c],0x0 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 004af456 MOV dword ptr [ESP + 0x30],0x0 */
    {   /* 004af45e PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af45f FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x4af45fu; recomp_jump(c, 0x4af463u); return;
}
__attribute__((noinline)) void fn_004af463(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004af463 MOV ECX,EBP */
    {   /* 004af465 CALL 0x429d40 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af46au);
        recomp_call(c, 0x429d40u);
    }
    c->eip = 0x4af465u; recomp_jump(c, 0x4af46au); return;
}
__attribute__((noinline)) void fn_004af46a(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 004af46a MOV EBX,dword ptr [ESP + 0x18] */
    {   /* 004af46e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004af46f MOV ECX,EBX */
    {   /* 004af471 CALL 0x84b4b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af476u);
        recomp_call(c, 0x84b4b0u);
    }
    c->eip = 0x4af471u; recomp_jump(c, 0x4af476u); return;
}
__attribute__((noinline)) void fn_004af476(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004af476 MOV ECX,EDI */
    {   /* 004af478 CALL 0x4ce0d0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af47du);
        recomp_call(c, 0x4ce0d0u);
    }
    c->eip = 0x4af478u; recomp_jump(c, 0x4af47du); return;
}
__attribute__((noinline)) void fn_004af47d(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004af47d MOV ESI,EAX */
    {   /* 004af47f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af481u; recomp_jump(c, 0x4af49eu); return; }  /* 004af481 JE 0x4af49e */
    c->eip = 0x4af481u; recomp_jump(c, 0x4af483u); return;
}
__attribute__((noinline)) void fn_004af483(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[6]);  /* 004af483 MOV EDX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004af485 MOV ECX,ESI */
    {   /* 004af487 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x4af48du);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4af487u; recomp_jump(c, 0x4af48du); return;
}
__attribute__((noinline)) void fn_004af48d(X86 *RECOMP_CTX c) {
    {   /* 004af48d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[3];  /* 004af48e MOV ECX,EBX */
    {   /* 004af490 CALL 0x429d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af495u);
        recomp_call(c, 0x429d20u);
    }
    c->eip = 0x4af490u; recomp_jump(c, 0x4af495u); return;
}
__attribute__((noinline)) void fn_004af495(X86 *RECOMP_CTX c) {
    {   /* 004af495 ADD ESI,0x20 */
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
    {   /* 004af498 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4af499u; recomp_jump(c, 0x4af526u); return;  /* 004af499 JMP 0x4af526 */
}
__attribute__((noinline)) void fn_004af49e(X86 *RECOMP_CTX c) {
    {   /* 004af49e PUSH 0x40490fdb */
        uint32_t v_ = 0x40490fdbu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = (c->r[4] + 0x24u);  /* 004af4a3 LEA EAX,dword ptr [ESP + 0x24] */
    {   /* 004af4a7 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004af4a8 MOV ECX,EDI */
    {   /* 004af4aa CALL 0x4d2200 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af4afu);
        recomp_call(c, 0x4d2200u);
    }
    c->eip = 0x4af4aau; recomp_jump(c, 0x4af4afu); return;
}
__attribute__((noinline)) void fn_004af4af(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x1cu));  /* 004af4af MOV ECX,dword ptr [ESP + 0x1c] */
    {   /* 004af4b3 TEST byte ptr [ECX + 0x64],0x2 */
        uint32_t r_ = (rd8((c->r[1] + 0x64u)) & 0x2u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[1] = (c->r[4] + 0x20u);  /* 004af4b7 LEA ECX,dword ptr [ESP + 0x20] */
    if (c->eflags_zf) { c->eip = 0x4af4bbu; recomp_jump(c, 0x4af4c4u); return; }  /* 004af4bb JE 0x4af4c4 */
    c->eip = 0x4af4bbu; recomp_jump(c, 0x4af4bdu); return;
}
__attribute__((noinline)) void fn_004af4bd(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x3cu));  /* 004af4bd MOV EDX,dword ptr [ESP + 0x3c] */
    {   /* 004af4c1 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4af4c2u; recomp_jump(c, 0x4af4c9u); return;  /* 004af4c2 JMP 0x4af4c9 */
}
__attribute__((noinline)) void fn_004af4c4(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004af4c4 MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004af4c8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->eip = 0x4af4c8u; recomp_jump(c, 0x4af4c9u); return;
}
__attribute__((noinline)) void fn_004af4c9(X86 *RECOMP_CTX c) {
    {   /* 004af4c9 CALL 0x686680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af4ceu);
        recomp_call(c, 0x686680u);
    }
    c->eip = 0x4af4c9u; recomp_jump(c, 0x4af4ceu); return;
}
__attribute__((noinline)) void fn_004af4ce(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004af4ce MOV EDX,dword ptr [EDI] */
    c->r[1] = c->r[7];  /* 004af4d0 MOV ECX,EDI */
    {   /* 004af4d2 CALL dword ptr [EDX + 0x174] */
        uint32_t t_ = rd32((c->r[2] + 0x174u));
        c->r[4] -= 4; wr32(c->r[4], 0x4af4d8u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4af4d2u; recomp_jump(c, 0x4af4d8u); return;
}
__attribute__((noinline)) void fn_004af4d8(X86 *RECOMP_CTX c) {
    { const uint32_t left_ = rd32((c->r[4] + 0x28u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x8u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[1] = c->r[3];  /* 004af4df MOV ECX,EBX */
    { const uint32_t left_ = rd32((c->r[4] + 0x24u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32((c->r[0] + 0x4u));
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    { const uint32_t left_ = rd32((c->r[4] + 0x20u));
      fpush(c, (double)std::bit_cast<float>(left_));
      const uint32_t right_ = rd32(c->r[0]);
      fset(c, 0, reob_x87_binary<false>(c, left_, right_));
    }
    c->r[0] = (c->r[4] + 0x2cu);  /* 004af4ee LEA EAX,dword ptr [ESP + 0x2c] */
    {   /* 004af4f2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af4f3 FSTP float ptr [ESP + 0x30] */
        wrf32((c->r[4] + 0x30u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004af4f7 FSTP float ptr [ESP + 0x34] */
        wrf32((c->r[4] + 0x34u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004af4fb FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    {   /* 004af4ff CALL 0x429d20 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af504u);
        recomp_call(c, 0x429d20u);
    }
    c->eip = 0x4af4ffu; recomp_jump(c, 0x4af504u); return;
}
__attribute__((noinline)) void fn_004af504(X86 *RECOMP_CTX c) {
    fpush(c, (double)rdf32((c->r[7] + 0x28u)));  /* 004af504 FLD float ptr [EDI + 0x28] */
    c->r[1] = (c->r[4] + 0x2cu);  /* 004af507 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 004af50b FADD float ptr [0x9f9200] */
        double v_ = (double)rdf32(0x9f9200u);
        fset(c, 0, fx87(c, ST(c, 0) + v_));
    }
    wr32((c->r[4] + 0x2cu), (uint32_t)(0x0u));  /* 004af511 MOV dword ptr [ESP + 0x2c],0x0 */
    wr32((c->r[4] + 0x30u), (uint32_t)(0x0u));  /* 004af519 MOV dword ptr [ESP + 0x30],0x0 */
    {   /* 004af521 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af522 FSTP float ptr [ESP + 0x38] */
        wrf32((c->r[4] + 0x38u), fto_float(c, ST(c, 0)));
        fdrop(c);
    }
    c->eip = 0x4af522u; recomp_jump(c, 0x4af526u); return;
}
__attribute__((noinline)) void fn_004af526(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 004af526 MOV ECX,EBX */
    {   /* 004af528 CALL 0x429d40 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af52du);
        recomp_call(c, 0x429d40u);
    }
    c->eip = 0x4af528u; recomp_jump(c, 0x4af52du); return;
}
__attribute__((noinline)) void fn_004af52d(X86 *RECOMP_CTX c) {
    {   /* 004af52d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af52e CALL 0x669e60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af533u);
        recomp_call(c, 0x669e60u);
    }
    c->eip = 0x4af52eu; recomp_jump(c, 0x4af533u); return;
}
__attribute__((noinline)) void fn_004af533(X86 *RECOMP_CTX c) {
    {   /* 004af533 ADD ESP,0x4 */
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
    {   /* 004af536 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    c->eip = 0x4af536u; recomp_jump(c, 0x4af537u); return;
}
__attribute__((noinline)) void fn_004af537(X86 *RECOMP_CTX c) {
    {   /* 004af537 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = 0x4af537u; recomp_jump(c, 0x4af538u); return;
}
__attribute__((noinline)) void fn_004af538(X86 *RECOMP_CTX c) {
    {   /* 004af538 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4af538u; recomp_jump(c, 0x4af539u); return;
}
__attribute__((noinline)) void fn_004af539(X86 *RECOMP_CTX c) {
    {   /* 004af539 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004af53a ADD ESP,0x28 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004af53d RET */
}
__attribute__((noinline)) void fn_004af560(X86 *RECOMP_CTX c) {
    {   /* 004af560 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af562 PUSH 0x979d58 */
        uint32_t v_ = 0x979d58u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004af567 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004af56d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004af56e MOV dword ptr FS:[0x0],ESP */
    {   /* 004af575 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af576 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004af577 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 004af579 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa008a8u));  /* 004af57d MOV dword ptr [ESI],0xa008a8 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 004af583 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 004af58b CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af590u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x4af58bu; recomp_jump(c, 0x4af590u); return;
}
__attribute__((noinline)) void fn_004af590(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af590 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 004af592 MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32(c->r[6], (uint32_t)(0xa0082cu));  /* 004af59a MOV dword ptr [ESI],0xa0082c */
    {   /* 004af5a0 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af5a5u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x4af5a0u; recomp_jump(c, 0x4af5a5u); return;
}
__attribute__((noinline)) void fn_004af5a5(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 004af5a5 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 004af5a8 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af5a9 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af5aeu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4af5a9u; recomp_jump(c, 0x4af5aeu); return;
}
__attribute__((noinline)) void fn_004af5ae(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 004af5ae MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 004af5b2 ADD ESP,0x4 */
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
    {   /* 004af5b5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004af5b6 MOV dword ptr FS:[0x0],ECX */
    {   /* 004af5bd ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004af5c0 RET */
}
__attribute__((noinline)) void fn_004af5f0(X86 *RECOMP_CTX c) {
    {   /* 004af5f0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af5f2 PUSH 0x979d78 */
        uint32_t v_ = 0x979d78u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004af5f7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004af5fd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004af5fe MOV dword ptr FS:[0x0],ESP */
    {   /* 004af605 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af606 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004af607 MOV ESI,ECX */
    wr32((c->r[4] + 0x4u), (uint32_t)(c->r[6]));  /* 004af609 MOV dword ptr [ESP + 0x4],ESI */
    wr32(c->r[6], (uint32_t)(0xa008c8u));  /* 004af60d MOV dword ptr [ESI],0xa008c8 */
    wr32((c->r[4] + 0x10u), (uint32_t)(0x0u));  /* 004af613 MOV dword ptr [ESP + 0x10],0x0 */
    {   /* 004af61b CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af620u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x4af61bu; recomp_jump(c, 0x4af620u); return;
}
__attribute__((noinline)) void fn_004af620(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af620 MOV ECX,ESI */
    wr32((c->r[4] + 0x10u), (uint32_t)(0xffffffffu));  /* 004af622 MOV dword ptr [ESP + 0x10],0xffffffff */
    wr32(c->r[6], (uint32_t)(0xa0084cu));  /* 004af62a MOV dword ptr [ESI],0xa0084c */
    {   /* 004af630 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af635u);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x4af630u; recomp_jump(c, 0x4af635u); return;
}
__attribute__((noinline)) void fn_004af635(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 004af635 MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 004af638 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af639 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af63eu);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4af639u; recomp_jump(c, 0x4af63eu); return;
}
__attribute__((noinline)) void fn_004af63e(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0xcu));  /* 004af63e MOV ECX,dword ptr [ESP + 0xc] */
    {   /* 004af642 ADD ESP,0x4 */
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
    {   /* 004af645 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004af646 MOV dword ptr FS:[0x0],ECX */
    {   /* 004af64d ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004af650 RET */
}
__attribute__((noinline)) void fn_004af660(X86 *RECOMP_CTX c) {
    {   /* 004af660 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004af661 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa0082cu));  /* 004af663 MOV dword ptr [ESI],0xa0082c */
    {   /* 004af669 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af66eu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x4af669u; recomp_jump(c, 0x4af66eu); return;
}
__attribute__((noinline)) void fn_004af66e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 004af66e MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 004af671 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af672 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af677u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4af672u; recomp_jump(c, 0x4af677u); return;
}
__attribute__((noinline)) void fn_004af677(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 004af677 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 004af67b ADD ESP,0x4 */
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
    {   /* 004af67e TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af680u; recomp_jump(c, 0x4af68bu); return; }  /* 004af680 JE 0x4af68b */
    c->eip = 0x4af680u; recomp_jump(c, 0x4af682u); return;
}
__attribute__((noinline)) void fn_004af682(X86 *RECOMP_CTX c) {
    {   /* 004af682 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af683 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af688u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4af683u; recomp_jump(c, 0x4af688u); return;
}
__attribute__((noinline)) void fn_004af688(X86 *RECOMP_CTX c) {
    {   /* 004af688 ADD ESP,0x4 */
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
    c->eip = 0x4af688u; recomp_jump(c, 0x4af68bu); return;
}
__attribute__((noinline)) void fn_004af68b(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004af68b MOV EAX,ESI */
    {   /* 004af68d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004af68e RET 0x4 */
}
__attribute__((noinline)) void fn_004af6a0(X86 *RECOMP_CTX c) {
    {   /* 004af6a0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004af6a1 MOV ESI,ECX */
    wr32(c->r[6], (uint32_t)(0xa0084cu));  /* 004af6a3 MOV dword ptr [ESI],0xa0084c */
    {   /* 004af6a9 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af6aeu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x4af6a9u; recomp_jump(c, 0x4af6aeu); return;
}
__attribute__((noinline)) void fn_004af6ae(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 004af6ae MOV EAX,dword ptr [ESI + 0x8] */
    {   /* 004af6b1 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af6b2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af6b7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4af6b2u; recomp_jump(c, 0x4af6b7u); return;
}
__attribute__((noinline)) void fn_004af6b7(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[0] & 0xffffff00u) | ((rd8((c->r[4] + 0xcu))) & 0xffu);  /* 004af6b7 MOV AL,byte ptr [ESP + 0xc] */
    {   /* 004af6bb ADD ESP,0x4 */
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
    {   /* 004af6be TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af6c0u; recomp_jump(c, 0x4af6cbu); return; }  /* 004af6c0 JE 0x4af6cb */
    c->eip = 0x4af6c0u; recomp_jump(c, 0x4af6c2u); return;
}
__attribute__((noinline)) void fn_004af6c2(X86 *RECOMP_CTX c) {
    {   /* 004af6c2 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af6c3 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af6c8u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4af6c3u; recomp_jump(c, 0x4af6c8u); return;
}
__attribute__((noinline)) void fn_004af6c8(X86 *RECOMP_CTX c) {
    {   /* 004af6c8 ADD ESP,0x4 */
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
    c->eip = 0x4af6c8u; recomp_jump(c, 0x4af6cbu); return;
}
__attribute__((noinline)) void fn_004af6cb(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004af6cb MOV EAX,ESI */
    {   /* 004af6cd POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004af6ce RET 0x4 */
}
__attribute__((noinline)) void fn_004af6e0(X86 *RECOMP_CTX c) {
    {   /* 004af6e0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004af6e1 MOV ESI,ECX */
    c->r[1] = (c->r[6] + 0x68u);  /* 004af6e3 LEA ECX,dword ptr [ESI + 0x68] */
    {   /* 004af6e6 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af6ebu);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x4af6e6u; recomp_jump(c, 0x4af6ebu); return;
}
__attribute__((noinline)) void fn_004af6eb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af6eb MOV ECX,ESI */
    {   /* 004af6ed POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4af6eeu; recomp_jump(c, 0x465820u); return;  /* 004af6ee JMP 0x465820 */
}
__attribute__((noinline)) void fn_004af700(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004af700 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004af704 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af705 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af706 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af708 PUSH 0xab1b18 */
        uint32_t v_ = 0xab1b18u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af70d PUSH 0xaaf688 */
        uint32_t v_ = 0xaaf688u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af712 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af714 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[5] = c->r[1];  /* 004af715 MOV EBP,ECX */
    {   /* 004af717 CALL 0x96183e */
        c->r[4] -= 4; wr32(c->r[4], 0x4af71cu);
        recomp_call(c, 0x96183eu);
    }
    c->eip = 0x4af717u; recomp_jump(c, 0x4af71cu); return;
}
__attribute__((noinline)) void fn_004af71c(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 004af71c MOV EBX,EAX */
    {   /* 004af71e ADD ESP,0x14 */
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
    {   /* 004af721 TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af723u; recomp_jump(c, 0x4af784u); return; }  /* 004af723 JE 0x4af784 */
    c->eip = 0x4af723u; recomp_jump(c, 0x4af725u); return;
}
__attribute__((noinline)) void fn_004af725(X86 *RECOMP_CTX c) {
    {   /* 004af725 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af726 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[5] + 0x68u);  /* 004af727 LEA EDI,dword ptr [EBP + 0x68] */
    c->r[1] = c->r[7];  /* 004af72a MOV ECX,EDI */
    {   /* 004af72c CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af731u);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x4af72cu; recomp_jump(c, 0x4af731u); return;
}
__attribute__((noinline)) void fn_004af731(X86 *RECOMP_CTX c) {
    c->r[6] = (c->r[3] + 0x68u);  /* 004af731 LEA ESI,dword ptr [EBX + 0x68] */
    {   /* 004af734 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af736u; recomp_jump(c, 0x4af75eu); return; }  /* 004af736 JE 0x4af75e */
    c->eip = 0x4af736u; recomp_jump(c, 0x4af738u); return;
}
__attribute__((noinline)) void fn_004af738(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x4u));  /* 004af738 MOV EAX,dword ptr [ESI + 0x4] */
    {   /* 004af73b TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af73du; recomp_jump(c, 0x4af744u); return; }  /* 004af73d JNE 0x4af744 */
    c->eip = 0x4af73du; recomp_jump(c, 0x4af73fu); return;
}
__attribute__((noinline)) void fn_004af73f(X86 *RECOMP_CTX c) {
    {   /* 004af73f CMP dword ptr [ESI],0x0 */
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
    if (c->eflags_zf) { c->eip = 0x4af742u; recomp_jump(c, 0x4af75eu); return; }  /* 004af742 JE 0x4af75e */
    c->eip = 0x4af742u; recomp_jump(c, 0x4af744u); return;
}
__attribute__((noinline)) void fn_004af744(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[6]);  /* 004af744 MOV ECX,dword ptr [ESI] */
    {   /* 004af746 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[7];  /* 004af747 MOV ECX,EDI */
    {   /* 004af749 CALL 0x50ee10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af74eu);
        recomp_call(c, 0x50ee10u);
    }
    c->eip = 0x4af749u; recomp_jump(c, 0x4af74eu); return;
}
__attribute__((noinline)) void fn_004af74e(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[7] + 0x4u));  /* 004af74e MOV EAX,dword ptr [EDI + 0x4] */
    {   /* 004af751 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af753u; recomp_jump(c, 0x4af757u); return; }  /* 004af753 JE 0x4af757 */
    c->eip = 0x4af753u; recomp_jump(c, 0x4af755u); return;
}
__attribute__((noinline)) void fn_004af755(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004af755 MOV EDI,EAX */
    c->eip = 0x4af755u; recomp_jump(c, 0x4af757u); return;
}
__attribute__((noinline)) void fn_004af757(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[6] + 0x4u));  /* 004af757 MOV ESI,dword ptr [ESI + 0x4] */
    {   /* 004af75a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af75cu; recomp_jump(c, 0x4af738u); return; }  /* 004af75c JNE 0x4af738 */
    c->eip = 0x4af75cu; recomp_jump(c, 0x4af75eu); return;
}
__attribute__((noinline)) void fn_004af75e(X86 *RECOMP_CTX c) {
    c->r[2] = (c->r[2] & 0xffffff00u) | ((rd8((c->r[3] + 0x64u))) & 0xffu);  /* 004af75e MOV DL,byte ptr [EBX + 0x64] */
    wr8((c->r[5] + 0x64u), (uint8_t)((uint8_t)c->r[2]));  /* 004af761 MOV byte ptr [EBP + 0x64],DL */
    c->r[0] = rd32((c->r[3] + 0x58u));  /* 004af764 MOV EAX,dword ptr [EBX + 0x58] */
    wr32((c->r[5] + 0x58u), (uint32_t)(c->r[0]));  /* 004af767 MOV dword ptr [EBP + 0x58],EAX */
    c->r[1] = rd32((c->r[3] + 0x5cu));  /* 004af76a MOV ECX,dword ptr [EBX + 0x5c] */
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004af76d MOV EAX,dword ptr [ESP + 0x14] */
    wr32((c->r[5] + 0x5cu), (uint32_t)(c->r[1]));  /* 004af771 MOV dword ptr [EBP + 0x5c],ECX */
    c->r[2] = rd32((c->r[3] + 0x60u));  /* 004af774 MOV EDX,dword ptr [EBX + 0x60] */
    {   /* 004af777 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[5];  /* 004af778 MOV ECX,EBP */
    wr32((c->r[5] + 0x60u), (uint32_t)(c->r[2]));  /* 004af77a MOV dword ptr [EBP + 0x60],EDX */
    {   /* 004af77d CALL 0x464d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af782u);
        recomp_call(c, 0x464d10u);
    }
    c->eip = 0x4af77du; recomp_jump(c, 0x4af782u); return;
}
__attribute__((noinline)) void fn_004af782(X86 *RECOMP_CTX c) {
    {   /* 004af782 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004af783 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = 0x4af783u; recomp_jump(c, 0x4af784u); return;
}
__attribute__((noinline)) void fn_004af784(X86 *RECOMP_CTX c) {
    {   /* 004af784 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004af785 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004af786 RET 0x4 */
}
__attribute__((noinline)) void fn_004af790(X86 *RECOMP_CTX c) {
    {   /* 004af790 SUB ESP,0xc */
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
    {   /* 004af793 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af794 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af795 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x1cu));  /* 004af796 MOV ESI,dword ptr [ESP + 0x1c] */
    {   /* 004af79a TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[3] = c->r[1];  /* 004af79c MOV EBX,ECX */
    {   /* 004af79e PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[3]));  /* 004af79f MOV dword ptr [ESP + 0x18],EBX */
    if (c->eflags_zf) { c->eip = 0x4af7a3u; recomp_jump(c, 0x4af9eeu); return; }  /* 004af7a3 JE 0x4af9ee */
    c->eip = 0x4af7a3u; recomp_jump(c, 0x4af7a9u); return;
}
__attribute__((noinline)) void fn_004af7a9(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(c->r[6]);  /* 004af7a9 MOV EAX,dword ptr [ESI] */
    c->r[1] = c->r[6];  /* 004af7ab MOV ECX,ESI */
    {   /* 004af7ad CALL dword ptr [EAX + 0x170] */
        uint32_t t_ = rd32((c->r[0] + 0x170u));
        c->r[4] -= 4; wr32(c->r[4], 0x4af7b3u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4af7adu; recomp_jump(c, 0x4af7b3u); return;
}
__attribute__((noinline)) void fn_004af7b3(X86 *RECOMP_CTX c) {
    {   /* 004af7b3 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4af7b5u; recomp_jump(c, 0x4af9eeu); return; }  /* 004af7b5 JNE 0x4af9ee */
    c->eip = 0x4af7b5u; recomp_jump(c, 0x4af7bbu); return;
}
__attribute__((noinline)) void fn_004af7bb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af7bb MOV ECX,ESI */
    {   /* 004af7bd CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af7c2u);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x4af7bdu; recomp_jump(c, 0x4af7c2u); return;
}
__attribute__((noinline)) void fn_004af7c2(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004af7c2 MOV EBP,EAX */
    {   /* 004af7c4 TEST EBP,EBP */
        uint32_t r_ = (c->r[5] & c->r[5]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af7c6u; recomp_jump(c, 0x4af9eeu); return; }  /* 004af7c6 JE 0x4af9ee */
    c->eip = 0x4af7c6u; recomp_jump(c, 0x4af7ccu); return;
}
__attribute__((noinline)) void fn_004af7cc(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004af7cc MOV ECX,EBP */
    {   /* 004af7ce CALL 0x429d60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af7d3u);
        recomp_call(c, 0x429d60u);
    }
    c->eip = 0x4af7ceu; recomp_jump(c, 0x4af7d3u); return;
}
__attribute__((noinline)) void fn_004af7d3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004af7d3 MOV ECX,EBP */
    c->r[6] = c->r[0];  /* 004af7d5 MOV ESI,EAX */
    {   /* 004af7d7 CALL 0x429d70 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af7dcu);
        recomp_call(c, 0x429d70u);
    }
    c->eip = 0x4af7d7u; recomp_jump(c, 0x4af7dcu); return;
}
__attribute__((noinline)) void fn_004af7dc(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadaf00u);  /* 004af7dc MOV ECX,dword ptr [0xadaf00] */
    {   /* 004af7e2 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = c->r[0];  /* 004af7e4 MOV EDI,EAX */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 004af7e6 MOV dword ptr [ESP + 0x20],EDI */
    if (c->eflags_zf) { c->eip = 0x4af7eau; recomp_jump(c, 0x4af7f1u); return; }  /* 004af7ea JE 0x4af7f1 */
    c->eip = 0x4af7eau; recomp_jump(c, 0x4af7ecu); return;
}
__attribute__((noinline)) void fn_004af7ec(X86 *RECOMP_CTX c) {
    {   /* 004af7ec CALL 0x4b5440 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af7f1u);
        recomp_call(c, 0x4b5440u);
    }
    c->eip = 0x4af7ecu; recomp_jump(c, 0x4af7f1u); return;
}
__attribute__((noinline)) void fn_004af7f1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xadad80u);  /* 004af7f1 MOV ECX,dword ptr [0xadad80] */
    {   /* 004af7f7 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af7f9u; recomp_jump(c, 0x4af800u); return; }  /* 004af7f9 JE 0x4af800 */
    c->eip = 0x4af7f9u; recomp_jump(c, 0x4af7fbu); return;
}
__attribute__((noinline)) void fn_004af7fb(X86 *RECOMP_CTX c) {
    {   /* 004af7fb CALL 0x4b4c30 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af800u);
        recomp_call(c, 0x4b4c30u);
    }
    c->eip = 0x4af7fbu; recomp_jump(c, 0x4af800u); return;
}
__attribute__((noinline)) void fn_004af800(X86 *RECOMP_CTX c) {
    {   /* 004af800 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af802u; recomp_jump(c, 0x4af86fu); return; }  /* 004af802 JNE 0x4af86f */
    c->eip = 0x4af802u; recomp_jump(c, 0x4af804u); return;
}
__attribute__((noinline)) void fn_004af804(X86 *RECOMP_CTX c) {
    {   /* 004af804 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af806u; recomp_jump(c, 0x4af9eeu); return; }  /* 004af806 JE 0x4af9ee */
    c->eip = 0x4af806u; recomp_jump(c, 0x4af80cu); return;
}
__attribute__((noinline)) void fn_004af80c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004af80c MOV ECX,EBP */
    {   /* 004af80e CALL 0x429d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af813u);
        recomp_call(c, 0x429d00u);
    }
    c->eip = 0x4af80eu; recomp_jump(c, 0x4af813u); return;
}
__attribute__((noinline)) void fn_004af813(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(c->r[0]);  /* 004af813 MOV ECX,dword ptr [EAX] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 004af815 MOV dword ptr [ESP + 0x10],ECX */
    fpush(c, (double)rdf32((c->r[4] + 0x10u)));  /* 004af819 FLD float ptr [ESP + 0x10] */
    {   /* 004af81d FISTP dword ptr [ESP + 0x14] */
        wr32((c->r[4] + 0x14u), (uint32_t)fist_i32(c));
        fdrop(c);
    }
    c->r[7] = rd32((c->r[4] + 0x14u));  /* 004af821 MOV EDI,dword ptr [ESP + 0x14] */
    c->r[1] = c->r[5];  /* 004af825 MOV ECX,EBP */
    c->r[7] = sar32_f(c, c->r[7], 0xcu);  /* 004af827 SAR EDI,0xc */
    {   /* 004af82a CALL 0x429d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af82fu);
        recomp_call(c, 0x429d00u);
    }
    c->eip = 0x4af82au; recomp_jump(c, 0x4af82fu); return;
}
__attribute__((noinline)) void fn_004af82f(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 004af82f MOV EDX,dword ptr [EAX + 0x4] */
    wr32((c->r[4] + 0x14u), (uint32_t)(c->r[2]));  /* 004af832 MOV dword ptr [ESP + 0x14],EDX */
    fpush(c, (double)rdf32((c->r[4] + 0x14u)));  /* 004af836 FLD float ptr [ESP + 0x14] */
    {   /* 004af83a FISTP dword ptr [ESP + 0x10] */
        wr32((c->r[4] + 0x10u), (uint32_t)fist_i32(c));
        fdrop(c);
    }
    c->r[3] = rd32((c->r[4] + 0x10u));  /* 004af83e MOV EBX,dword ptr [ESP + 0x10] */
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 004af842 MOV ECX,dword ptr [ESP + 0x20] */
    c->r[3] = sar32_f(c, c->r[3], 0xcu);  /* 004af846 SAR EBX,0xc */
    {   /* 004af849 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af84a PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af84b CALL 0x4e5e90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af850u);
        recomp_call(c, 0x4e5e90u);
    }
    c->eip = 0x4af84bu; recomp_jump(c, 0x4af850u); return;
}
__attribute__((noinline)) void fn_004af850(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004af850 MOV ESI,EAX */
    {   /* 004af852 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af854u; recomp_jump(c, 0x4af86bu); return; }  /* 004af854 JNE 0x4af86b */
    c->eip = 0x4af854u; recomp_jump(c, 0x4af856u); return;
}
__attribute__((noinline)) void fn_004af856(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x20u));  /* 004af856 MOV ECX,dword ptr [ESP + 0x20] */
    {   /* 004af85a PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af85b PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af85c CALL 0x4e7400 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af861u);
        recomp_call(c, 0x4e7400u);
    }
    c->eip = 0x4af85cu; recomp_jump(c, 0x4af861u); return;
}
__attribute__((noinline)) void fn_004af861(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004af861 MOV ESI,EAX */
    {   /* 004af863 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af865u; recomp_jump(c, 0x4af9eeu); return; }  /* 004af865 JE 0x4af9ee */
    c->eip = 0x4af865u; recomp_jump(c, 0x4af86bu); return;
}
__attribute__((noinline)) void fn_004af86b(X86 *RECOMP_CTX c) {
    c->r[3] = rd32((c->r[4] + 0x18u));  /* 004af86b MOV EBX,dword ptr [ESP + 0x18] */
    c->eip = 0x4af86bu; recomp_jump(c, 0x4af86fu); return;
}
__attribute__((noinline)) void fn_004af86f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004af86f MOV ECX,dword ptr [0xad51d4] */
    {   /* 004af875 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af87au);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4af875u; recomp_jump(c, 0x4af87au); return;
}
__attribute__((noinline)) void fn_004af87a(X86 *RECOMP_CTX c) {
    {   /* 004af87a TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004af87c MOV dword ptr [ESP + 0x18],EAX */
    if (c->eflags_zf) { c->eip = 0x4af880u; recomp_jump(c, 0x4af88fu); return; }  /* 004af880 JE 0x4af88f */
    c->eip = 0x4af880u; recomp_jump(c, 0x4af882u); return;
}
__attribute__((noinline)) void fn_004af882(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004af882 MOV ECX,EAX */
    {   /* 004af884 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af889u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x4af884u; recomp_jump(c, 0x4af889u); return;
}
__attribute__((noinline)) void fn_004af889(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x20u), (uint8_t)((uint8_t)c->r[0]));  /* 004af889 MOV byte ptr [ESP + 0x20],AL */
    c->eip = 0x4af88du; recomp_jump(c, 0x4af894u); return;  /* 004af88d JMP 0x4af894 */
}
__attribute__((noinline)) void fn_004af88f(X86 *RECOMP_CTX c) {
    wr8((c->r[4] + 0x20u), (uint8_t)(0x0u));  /* 004af88f MOV byte ptr [ESP + 0x20],0x0 */
    c->eip = 0x4af88fu; recomp_jump(c, 0x4af894u); return;
}
__attribute__((noinline)) void fn_004af894(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004af894 MOV ECX,dword ptr [0xad51d4] */
    {   /* 004af89a CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af89fu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4af89au; recomp_jump(c, 0x4af89fu); return;
}
__attribute__((noinline)) void fn_004af89f(X86 *RECOMP_CTX c) {
    {   /* 004af89f TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af8a1u; recomp_jump(c, 0x4af8b9u); return; }  /* 004af8a1 JE 0x4af8b9 */
    c->eip = 0x4af8a1u; recomp_jump(c, 0x4af8a3u); return;
}
__attribute__((noinline)) void fn_004af8a3(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004af8a3 MOV ECX,dword ptr [0xad51d4] */
    {   /* 004af8a9 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af8aeu);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4af8a9u; recomp_jump(c, 0x4af8aeu); return;
}
__attribute__((noinline)) void fn_004af8ae(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004af8ae MOV ECX,EAX */
    {   /* 004af8b0 CALL 0x4c1220 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af8b5u);
        recomp_call(c, 0x4c1220u);
    }
    c->eip = 0x4af8b0u; recomp_jump(c, 0x4af8b5u); return;
}
__attribute__((noinline)) void fn_004af8b5(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004af8b5 MOV EDI,EAX */
    c->eip = 0x4af8b7u; recomp_jump(c, 0x4af8bbu); return;  /* 004af8b7 JMP 0x4af8bb */
}
__attribute__((noinline)) void fn_004af8b9(X86 *RECOMP_CTX c) {
    {   /* 004af8b9 XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4af8b9u; recomp_jump(c, 0x4af8bbu); return;
}
__attribute__((noinline)) void fn_004af8bb(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af8bb MOV ECX,ESI */
    {   /* 004af8bd CALL 0x4c1220 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af8c2u);
        recomp_call(c, 0x4c1220u);
    }
    c->eip = 0x4af8bdu; recomp_jump(c, 0x4af8c2u); return;
}
__attribute__((noinline)) void fn_004af8c2(X86 *RECOMP_CTX c) {
    {   /* 004af8c2 TEST EDI,EDI */
        uint32_t r_ = (c->r[7] & c->r[7]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af8c4u; recomp_jump(c, 0x4af8e0u); return; }  /* 004af8c4 JE 0x4af8e0 */
    c->eip = 0x4af8c4u; recomp_jump(c, 0x4af8c6u); return;
}
__attribute__((noinline)) void fn_004af8c6(X86 *RECOMP_CTX c) {
    {   /* 004af8c6 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af8c8u; recomp_jump(c, 0x4af8e0u); return; }  /* 004af8c8 JE 0x4af8e0 */
    c->eip = 0x4af8c8u; recomp_jump(c, 0x4af8cau); return;
}
__attribute__((noinline)) void fn_004af8ca(X86 *RECOMP_CTX c) {
    {   /* 004af8ca CMP EDI,EAX */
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
    if (c->eflags_zf) { c->eip = 0x4af8ccu; recomp_jump(c, 0x4af8e0u); return; }  /* 004af8cc JE 0x4af8e0 */
    c->eip = 0x4af8ccu; recomp_jump(c, 0x4af8ceu); return;
}
__attribute__((noinline)) void fn_004af8ce(X86 *RECOMP_CTX c) {
    {   /* 004af8ce TEST byte ptr [EBX + 0x64],0x1 */
        uint32_t r_ = (rd8((c->r[3] + 0x64u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4af8d2u; recomp_jump(c, 0x4af8e0u); return; }  /* 004af8d2 JNE 0x4af8e0 */
    c->eip = 0x4af8d2u; recomp_jump(c, 0x4af8d4u); return;
}
__attribute__((noinline)) void fn_004af8d4(X86 *RECOMP_CTX c) {
    {   /* 004af8d4 CALL 0x537ab0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af8d9u);
        recomp_call(c, 0x537ab0u);
    }
    c->eip = 0x4af8d4u; recomp_jump(c, 0x4af8d9u); return;
}
__attribute__((noinline)) void fn_004af8d9(X86 *RECOMP_CTX c) {
    wr32((c->r[0] + 0x1cu), (uint32_t)(0x0u));  /* 004af8d9 MOV dword ptr [EAX + 0x1c],0x0 */
    c->eip = 0x4af8d9u; recomp_jump(c, 0x4af8e0u); return;
}
__attribute__((noinline)) void fn_004af8e0(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004af8e0 MOV ECX,EBP */
    {   /* 004af8e2 CALL 0x429d10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af8e7u);
        recomp_call(c, 0x429d10u);
    }
    c->eip = 0x4af8e2u; recomp_jump(c, 0x4af8e7u); return;
}
__attribute__((noinline)) void fn_004af8e7(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004af8e7 MOV ECX,EBP */
    c->r[7] = c->r[0];  /* 004af8e9 MOV EDI,EAX */
    {   /* 004af8eb CALL 0x429d00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af8f0u);
        recomp_call(c, 0x429d00u);
    }
    c->eip = 0x4af8ebu; recomp_jump(c, 0x4af8f0u); return;
}
__attribute__((noinline)) void fn_004af8f0(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[7]);  /* 004af8f0 MOV EDX,dword ptr [EDI] */
    {   /* 004af8f2 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af8f4 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af8f5 SUB ESP,0xc */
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
    c->r[1] = c->r[4];  /* 004af8f8 MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 004af8fa MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[7] + 0x4u));  /* 004af8fc MOV EDX,dword ptr [EDI + 0x4] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 004af8ff MOV dword ptr [ECX + 0x4],EDX */
    c->r[2] = rd32((c->r[7] + 0x8u));  /* 004af902 MOV EDX,dword ptr [EDI + 0x8] */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[2]));  /* 004af905 MOV dword ptr [ECX + 0x8],EDX */
    c->r[2] = rd32(c->r[0]);  /* 004af908 MOV EDX,dword ptr [EAX] */
    {   /* 004af90a SUB ESP,0xc */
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
    c->r[1] = c->r[4];  /* 004af90d MOV ECX,ESP */
    wr32(c->r[1], (uint32_t)(c->r[2]));  /* 004af90f MOV dword ptr [ECX],EDX */
    c->r[2] = rd32((c->r[0] + 0x4u));  /* 004af911 MOV EDX,dword ptr [EAX + 0x4] */
    c->r[0] = rd32((c->r[0] + 0x8u));  /* 004af914 MOV EAX,dword ptr [EAX + 0x8] */
    wr32((c->r[1] + 0x4u), (uint32_t)(c->r[2]));  /* 004af917 MOV dword ptr [ECX + 0x4],EDX */
    wr32((c->r[1] + 0x8u), (uint32_t)(c->r[0]));  /* 004af91a MOV dword ptr [ECX + 0x8],EAX */
    c->r[1] = rd32(0xad51d4u);  /* 004af91d MOV ECX,dword ptr [0xad51d4] */
    {   /* 004af923 CALL 0x658080 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af928u);
        recomp_call(c, 0x658080u);
    }
    c->eip = 0x4af923u; recomp_jump(c, 0x4af928u); return;
}
__attribute__((noinline)) void fn_004af928(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[3];  /* 004af928 MOV ECX,EBX */
    {   /* 004af92a CALL 0x4af090 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af92fu);
        recomp_call(c, 0x4af090u);
    }
    c->eip = 0x4af92au; recomp_jump(c, 0x4af92fu); return;
}
__attribute__((noinline)) void fn_004af92f(X86 *RECOMP_CTX c) {
    {   /* 004af92f TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af931u; recomp_jump(c, 0x4af945u); return; }  /* 004af931 JE 0x4af945 */
    c->eip = 0x4af931u; recomp_jump(c, 0x4af933u); return;
}
__attribute__((noinline)) void fn_004af933(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af933 MOV ECX,ESI */
    {   /* 004af935 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af93au);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x4af935u; recomp_jump(c, 0x4af93au); return;
}
__attribute__((noinline)) void fn_004af93a(X86 *RECOMP_CTX c) {
    {   /* 004af93a TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af93cu; recomp_jump(c, 0x4af945u); return; }  /* 004af93c JE 0x4af945 */
    c->eip = 0x4af93cu; recomp_jump(c, 0x4af93eu); return;
}
__attribute__((noinline)) void fn_004af93e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af93e MOV ECX,ESI */
    {   /* 004af940 CALL 0x4c1180 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af945u);
        recomp_call(c, 0x4c1180u);
    }
    c->eip = 0x4af940u; recomp_jump(c, 0x4af945u); return;
}
__attribute__((noinline)) void fn_004af945(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[3] + 0x5cu));  /* 004af945 MOV EAX,dword ptr [EBX + 0x5c] */
    {   /* 004af948 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af94au; recomp_jump(c, 0x4af9aau); return; }  /* 004af94a JE 0x4af9aa */
    c->eip = 0x4af94au; recomp_jump(c, 0x4af94cu); return;
}
__attribute__((noinline)) void fn_004af94c(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004af94c MOV ECX,EBP */
    {   /* 004af94e CALL 0x6756b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af953u);
        recomp_call(c, 0x6756b0u);
    }
    c->eip = 0x4af94eu; recomp_jump(c, 0x4af953u); return;
}
__attribute__((noinline)) void fn_004af953(X86 *RECOMP_CTX c) {
    {   /* 004af953 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af955u; recomp_jump(c, 0x4af9aau); return; }  /* 004af955 JE 0x4af9aa */
    c->eip = 0x4af955u; recomp_jump(c, 0x4af957u); return;
}
__attribute__((noinline)) void fn_004af957(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[5];  /* 004af957 MOV ECX,EBP */
    {   /* 004af959 CALL 0x6756b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af95eu);
        recomp_call(c, 0x6756b0u);
    }
    c->eip = 0x4af959u; recomp_jump(c, 0x4af95eu); return;
}
__attribute__((noinline)) void fn_004af95e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004af95e MOV EDX,dword ptr [EAX] */
    c->r[1] = c->r[0];  /* 004af960 MOV ECX,EAX */
    {   /* 004af962 CALL dword ptr [EDX + 0x154] */
        uint32_t t_ = rd32((c->r[2] + 0x154u));
        c->r[4] -= 4; wr32(c->r[4], 0x4af968u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4af962u; recomp_jump(c, 0x4af968u); return;
}
__attribute__((noinline)) void fn_004af968(X86 *RECOMP_CTX c) {
    {   /* 004af968 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af96au; recomp_jump(c, 0x4af9aau); return; }  /* 004af96a JE 0x4af9aa */
    c->eip = 0x4af96au; recomp_jump(c, 0x4af96cu); return;
}
__attribute__((noinline)) void fn_004af96c(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad51a8u);  /* 004af96c MOV EAX,dword ptr [0xad51a8] */
    c->r[1] = rd32((c->r[0] + 0x20u));  /* 004af971 MOV ECX,dword ptr [EAX + 0x20] */
    {   /* 004af974 TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af976u; recomp_jump(c, 0x4af9aau); return; }  /* 004af976 JE 0x4af9aa */
    c->eip = 0x4af976u; recomp_jump(c, 0x4af978u); return;
}
__attribute__((noinline)) void fn_004af978(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[3] + 0x5cu));  /* 004af978 MOV EDX,dword ptr [EBX + 0x5c] */
    c->r[0] = rd32((c->r[2] + 0xcu));  /* 004af97b MOV EAX,dword ptr [EDX + 0xc] */
    {   /* 004af97e PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af980 PUSH 0x121 */
        uint32_t v_ = 0x121u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af985 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af986 CALL 0x6953c0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af98bu);
        recomp_call(c, 0x6953c0u);
    }
    c->eip = 0x4af986u; recomp_jump(c, 0x4af98bu); return;
}
__attribute__((noinline)) void fn_004af98b(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004af98b MOV ESI,EAX */
    {   /* 004af98d TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af98fu; recomp_jump(c, 0x4af9aau); return; }  /* 004af98f JE 0x4af9aa */
    c->eip = 0x4af98fu; recomp_jump(c, 0x4af991u); return;
}
__attribute__((noinline)) void fn_004af991(X86 *RECOMP_CTX c) {
    {   /* 004af991 PUSH 0x0 */
        uint32_t v_ = 0x0u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004af993 MOV ECX,ESI */
    {   /* 004af995 CALL 0x69de90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af99au);
        recomp_call(c, 0x69de90u);
    }
    c->eip = 0x4af995u; recomp_jump(c, 0x4af99au); return;
}
__attribute__((noinline)) void fn_004af99a(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004af99a MOV ECX,ESI */
    {   /* 004af99c CALL 0x69de60 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af9a1u);
        recomp_call(c, 0x69de60u);
    }
    c->eip = 0x4af99cu; recomp_jump(c, 0x4af9a1u); return;
}
__attribute__((noinline)) void fn_004af9a1(X86 *RECOMP_CTX c) {
    {   /* 004af9a1 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004af9a2 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af9a7u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4af9a2u; recomp_jump(c, 0x4af9a7u); return;
}
__attribute__((noinline)) void fn_004af9a7(X86 *RECOMP_CTX c) {
    {   /* 004af9a7 ADD ESP,0x4 */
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
    c->eip = 0x4af9a7u; recomp_jump(c, 0x4af9aau); return;
}
__attribute__((noinline)) void fn_004af9aa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004af9aa MOV ECX,dword ptr [0xad51d4] */
    {   /* 004af9b0 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af9b5u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4af9b0u; recomp_jump(c, 0x4af9b5u); return;
}
__attribute__((noinline)) void fn_004af9b5(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae14b0u)) & 0xffu);  /* 004af9b5 MOV CL,byte ptr [0xae14b0] */
    {   /* 004af9bb TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af9bdu; recomp_jump(c, 0x4af9eeu); return; }  /* 004af9bd JE 0x4af9ee */
    c->eip = 0x4af9bdu; recomp_jump(c, 0x4af9bfu); return;
}
__attribute__((noinline)) void fn_004af9bf(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[1] & 0xffffff00u) | ((rd8(0xae1490u)) & 0xffu);  /* 004af9bf MOV CL,byte ptr [0xae1490] */
    {   /* 004af9c5 TEST CL,CL */
        uint32_t r_ = ((uint8_t)c->r[1] & (uint8_t)c->r[1]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af9c7u; recomp_jump(c, 0x4af9eeu); return; }  /* 004af9c7 JE 0x4af9ee */
    c->eip = 0x4af9c7u; recomp_jump(c, 0x4af9c9u); return;
}
__attribute__((noinline)) void fn_004af9c9(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 004af9c9 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 004af9cd TEST ECX,ECX */
        uint32_t r_ = (c->r[1] & c->r[1]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af9cfu; recomp_jump(c, 0x4af9eeu); return; }  /* 004af9cf JE 0x4af9ee */
    c->eip = 0x4af9cfu; recomp_jump(c, 0x4af9d1u); return;
}
__attribute__((noinline)) void fn_004af9d1(X86 *RECOMP_CTX c) {
    {   /* 004af9d1 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af9d3u; recomp_jump(c, 0x4af9eeu); return; }  /* 004af9d3 JE 0x4af9ee */
    c->eip = 0x4af9d3u; recomp_jump(c, 0x4af9d5u); return;
}
__attribute__((noinline)) void fn_004af9d5(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004af9d5 MOV ECX,EAX */
    {   /* 004af9d7 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4af9dcu);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x4af9d7u; recomp_jump(c, 0x4af9dcu); return;
}
__attribute__((noinline)) void fn_004af9dc(X86 *RECOMP_CTX c) {
    {   /* 004af9dc CMP byte ptr [ESP + 0x20],AL */
        uint32_t ad_ = (c->r[4] + 0x20u);
        uint32_t a_ = rd8(ad_), b_ = (uint8_t)c->r[0];
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffu;
        c->eflags_cf = (uint32_t)((rf_ >> 8) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 7) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4af9e0u; recomp_jump(c, 0x4af9eeu); return; }  /* 004af9e0 JE 0x4af9ee */
    c->eip = 0x4af9e0u; recomp_jump(c, 0x4af9e2u); return;
}
__attribute__((noinline)) void fn_004af9e2(X86 *RECOMP_CTX c) {
    c->r[0] = rd32(0xad7800u);  /* 004af9e2 MOV EAX,dword ptr [0xad7800] */
    {   /* 004af9e7 OR dword ptr [EAX + 0x18],0x8000 */
        uint32_t ad_ = (c->r[0] + 0x18u);
        uint32_t r_ = (rd32(ad_) | 0x8000u) & 0xffffffffu;
        wr32(ad_, (uint32_t)(r_));
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4af9e7u; recomp_jump(c, 0x4af9eeu); return;
}
__attribute__((noinline)) void fn_004af9ee(X86 *RECOMP_CTX c) {
    {   /* 004af9ee POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004af9ef POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004af9f0 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004af9f1 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    {   /* 004af9f2 ADD ESP,0xc */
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
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004af9f5 RET 0x4 */
}
__attribute__((noinline)) void fn_004afa00(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004afa00 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004afa04 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004afa05 MOV ESI,ECX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 004afa07 MOV dword ptr [ESI + 0x4],EAX */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 004afa0a SHL EAX,0x2 */
    {   /* 004afa0d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afa0e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa0082cu));  /* 004afa0f MOV dword ptr [ESI],0xa0082c */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 004afa15 MOV dword ptr [ESI + 0xc],0x0 */
    {   /* 004afa1c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afa21u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4afa1cu; recomp_jump(c, 0x4afa21u); return;
}
__attribute__((noinline)) void fn_004afa21(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 004afa21 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 004afa24 SHL ECX,0x2 */
    c->r[2] = c->r[1];  /* 004afa27 MOV EDX,ECX */
    c->r[7] = c->r[0];  /* 004afa29 MOV EDI,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 004afa2b SHR ECX,0x2 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 004afa2e MOV dword ptr [ESI + 0x8],EDI */
    {   /* 004afa31 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 004afa33 STOSD.REP */
    c->r[1] = c->r[2];  /* 004afa35 MOV ECX,EDX */
    {   /* 004afa37 ADD ESP,0x4 */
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
    {   /* 004afa3a AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 004afa3d STOSB.REP */
    {   /* 004afa3f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[6], (uint32_t)(0xa008a8u));  /* 004afa40 MOV dword ptr [ESI],0xa008a8 */
    c->r[0] = c->r[6];  /* 004afa46 MOV EAX,ESI */
    {   /* 004afa48 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004afa49 RET 0x4 */
}
__attribute__((noinline)) void fn_004afa50(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x4u));  /* 004afa50 MOV EAX,dword ptr [ESP + 0x4] */
    {   /* 004afa54 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004afa55 MOV ESI,ECX */
    wr32((c->r[6] + 0x4u), (uint32_t)(c->r[0]));  /* 004afa57 MOV dword ptr [ESI + 0x4],EAX */
    c->r[0] = shl32_f(c, c->r[0], 0x2u);  /* 004afa5a SHL EAX,0x2 */
    {   /* 004afa5d PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afa5e PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->r[6], (uint32_t)(0xa0084cu));  /* 004afa5f MOV dword ptr [ESI],0xa0084c */
    wr32((c->r[6] + 0xcu), (uint32_t)(0x0u));  /* 004afa65 MOV dword ptr [ESI + 0xc],0x0 */
    {   /* 004afa6c CALL 0x401ea0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afa71u);
        recomp_call(c, 0x401ea0u);
    }
    c->eip = 0x4afa6cu; recomp_jump(c, 0x4afa71u); return;
}
__attribute__((noinline)) void fn_004afa71(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[6] + 0x4u));  /* 004afa71 MOV ECX,dword ptr [ESI + 0x4] */
    c->r[1] = shl32_f(c, c->r[1], 0x2u);  /* 004afa74 SHL ECX,0x2 */
    c->r[2] = c->r[1];  /* 004afa77 MOV EDX,ECX */
    c->r[7] = c->r[0];  /* 004afa79 MOV EDI,EAX */
    c->r[1] = shr32_f(c, c->r[1], 0x2u);  /* 004afa7b SHR ECX,0x2 */
    wr32((c->r[6] + 0x8u), (uint32_t)(c->r[7]));  /* 004afa7e MOV dword ptr [ESI + 0x8],EDI */
    {   /* 004afa81 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosd(c);  /* 004afa83 STOSD.REP */
    c->r[1] = c->r[2];  /* 004afa85 MOV ECX,EDX */
    {   /* 004afa87 ADD ESP,0x4 */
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
    {   /* 004afa8a AND ECX,0x3 */
        uint32_t r_ = (c->r[1] & 0x3u) & 0xffffffffu;
        c->r[1] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    rep_stosb(c);  /* 004afa8d STOSB.REP */
    {   /* 004afa8f POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    wr32(c->r[6], (uint32_t)(0xa008c8u));  /* 004afa90 MOV dword ptr [ESI],0xa008c8 */
    c->r[0] = c->r[6];  /* 004afa96 MOV EAX,ESI */
    {   /* 004afa98 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004afa99 RET 0x4 */
}
__attribute__((noinline)) void fn_004afaa0(X86 *RECOMP_CTX c) {
    {   /* 004afaa0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004afaa1 MOV ESI,ECX */
    {   /* 004afaa3 CALL 0x4af560 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afaa8u);
        recomp_call(c, 0x4af560u);
    }
    c->eip = 0x4afaa3u; recomp_jump(c, 0x4afaa8u); return;
}
__attribute__((noinline)) void fn_004afaa8(X86 *RECOMP_CTX c) {
    {   /* 004afaa8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4afaadu; recomp_jump(c, 0x4afab8u); return; }  /* 004afaad JE 0x4afab8 */
    c->eip = 0x4afaadu; recomp_jump(c, 0x4afaafu); return;
}
__attribute__((noinline)) void fn_004afaaf(X86 *RECOMP_CTX c) {
    {   /* 004afaaf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afab0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afab5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4afab0u; recomp_jump(c, 0x4afab5u); return;
}
__attribute__((noinline)) void fn_004afab5(X86 *RECOMP_CTX c) {
    {   /* 004afab5 ADD ESP,0x4 */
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
    c->eip = 0x4afab5u; recomp_jump(c, 0x4afab8u); return;
}
__attribute__((noinline)) void fn_004afab8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004afab8 MOV EAX,ESI */
    {   /* 004afaba POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004afabb RET 0x4 */
}
__attribute__((noinline)) void fn_004afac0(X86 *RECOMP_CTX c) {
    {   /* 004afac0 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004afac1 MOV ESI,ECX */
    {   /* 004afac3 CALL 0x4af5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afac8u);
        recomp_call(c, 0x4af5f0u);
    }
    c->eip = 0x4afac3u; recomp_jump(c, 0x4afac8u); return;
}
__attribute__((noinline)) void fn_004afac8(X86 *RECOMP_CTX c) {
    {   /* 004afac8 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4afacdu; recomp_jump(c, 0x4afad8u); return; }  /* 004afacd JE 0x4afad8 */
    c->eip = 0x4afacdu; recomp_jump(c, 0x4afacfu); return;
}
__attribute__((noinline)) void fn_004afacf(X86 *RECOMP_CTX c) {
    {   /* 004afacf PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afad0 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afad5u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4afad0u; recomp_jump(c, 0x4afad5u); return;
}
__attribute__((noinline)) void fn_004afad5(X86 *RECOMP_CTX c) {
    {   /* 004afad5 ADD ESP,0x4 */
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
    c->eip = 0x4afad5u; recomp_jump(c, 0x4afad8u); return;
}
__attribute__((noinline)) void fn_004afad8(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004afad8 MOV EAX,ESI */
    {   /* 004afada POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004afadb RET 0x4 */
}
__attribute__((noinline)) void fn_004afae0(X86 *RECOMP_CTX c) {
    {   /* 004afae0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afae2 PUSH 0x979de6 */
        uint32_t v_ = 0x979de6u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004afae7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004afaed PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004afaee MOV dword ptr FS:[0x0],ESP */
    {   /* 004afaf5 SUB ESP,0xc */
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
    {   /* 004afaf8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004afaf9 MOV ESI,ECX */
    {   /* 004afafb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[7] = (c->r[6] + 0x30u);  /* 004afafc LEA EDI,dword ptr [ESI + 0x30] */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 004afaff MOV dword ptr [ESP + 0x10],ESI */
    wr32(c->r[6], (uint32_t)(0xa00934u));  /* 004afb03 MOV dword ptr [ESI],0xa00934 */
    wr32((c->r[6] + 0x24u), (uint32_t)(0xa0091cu));  /* 004afb09 MOV dword ptr [ESI + 0x24],0xa0091c */
    wr32(c->r[7], (uint32_t)(0xa008fcu));  /* 004afb10 MOV dword ptr [EDI],0xa008fc */
    wr32((c->r[6] + 0x48u), (uint32_t)(0xa008e8u));  /* 004afb16 MOV dword ptr [ESI + 0x48],0xa008e8 */
    c->r[1] = (c->r[6] + 0x68u);  /* 004afb1d LEA ECX,dword ptr [ESI + 0x68] */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0x2u));  /* 004afb20 MOV dword ptr [ESP + 0x1c],0x2 */
    {   /* 004afb28 CALL 0x4e5720 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afb2du);
        recomp_call(c, 0x4e5720u);
    }
    c->eip = 0x4afb28u; recomp_jump(c, 0x4afb2du); return;
}
__attribute__((noinline)) void fn_004afb2d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004afb2d MOV ECX,ESI */
    {   /* 004afb2f CALL 0x465820 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afb34u);
        recomp_call(c, 0x465820u);
    }
    c->eip = 0x4afb2fu; recomp_jump(c, 0x4afb34u); return;
}
__attribute__((noinline)) void fn_004afb34(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[7];  /* 004afb34 MOV ECX,EDI */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x1u));  /* 004afb36 MOV byte ptr [ESP + 0x1c],0x1 */
    {   /* 004afb3b CALL 0x4674a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afb40u);
        recomp_call(c, 0x4674a0u);
    }
    c->eip = 0x4afb3bu; recomp_jump(c, 0x4afb40u); return;
}
__attribute__((noinline)) void fn_004afb40(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x28u));  /* 004afb40 MOV EAX,dword ptr [ESI + 0x28] */
    {   /* 004afb43 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afb44 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afb49u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4afb44u; recomp_jump(c, 0x4afb49u); return;
}
__attribute__((noinline)) void fn_004afb49(X86 *RECOMP_CTX c) {
    {   /* 004afb49 XOR EAX,EAX */
        uint32_t r_ = (c->r[0] ^ c->r[0]) & 0xffffffffu;
        c->r[0] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004afb4b ADD ESP,0x4 */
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
    c->r[1] = c->r[6];  /* 004afb4e MOV ECX,ESI */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[0]));  /* 004afb50 MOV dword ptr [ESI + 0x28],EAX */
    wr16((c->r[6] + 0x2eu), (uint16_t)((uint16_t)c->r[0]));  /* 004afb53 MOV word ptr [ESI + 0x2e],AX */
    wr16((c->r[6] + 0x2cu), (uint16_t)((uint16_t)c->r[0]));  /* 004afb57 MOV word ptr [ESI + 0x2c],AX */
    wr32((c->r[4] + 0x1cu), (uint32_t)(0xffffffffu));  /* 004afb5b MOV dword ptr [ESP + 0x1c],0xffffffff */
    {   /* 004afb63 CALL 0x4aaa50 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afb68u);
        recomp_call(c, 0x4aaa50u);
    }
    c->eip = 0x4afb63u; recomp_jump(c, 0x4afb68u); return;
}
__attribute__((noinline)) void fn_004afb68(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004afb68 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 004afb6c POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004afb6d POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004afb6e MOV dword ptr FS:[0x0],ECX */
    {   /* 004afb75 ADD ESP,0x18 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004afb78 RET */
}
__attribute__((noinline)) void fn_004afb80(X86 *RECOMP_CTX c) {
    {   /* 004afb80 SUB ECX,0x30 */
        uint32_t a_ = c->r[1], b_ = 0x30u;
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
    c->eip = 0x4afb83u; recomp_jump(c, 0x4aff80u); return;  /* 004afb83 JMP 0x4aff80 */
}
__attribute__((noinline)) void fn_004afb90(X86 *RECOMP_CTX c) {
    {   /* 004afb90 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afb92 PUSH 0x979e00 */
        uint32_t v_ = 0x979e00u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004afb97 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004afb9d PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004afb9e MOV dword ptr FS:[0x0],ESP */
    {   /* 004afba5 SUB ESP,0x34 */
        uint32_t a_ = c->r[4], b_ = 0x34u;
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
    {   /* 004afba8 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afba9 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afbaa PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x50u));  /* 004afbab MOV ESI,dword ptr [ESP + 0x50] */
    {   /* 004afbaf XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004afbb1 XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004afbb3 CMP ESI,EBX */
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
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[1]));  /* 004afbb5 MOV dword ptr [ESP + 0x10],ECX */
    wr32((c->r[4] + 0xcu), (uint32_t)(c->r[3]));  /* 004afbb9 MOV dword ptr [ESP + 0xc],EBX */
    if (c->eflags_zf) { c->eip = 0x4afbbdu; recomp_jump(c, 0x4afeb1u); return; }  /* 004afbbd JE 0x4afeb1 */
    c->eip = 0x4afbbdu; recomp_jump(c, 0x4afbc3u); return;
}
__attribute__((noinline)) void fn_004afbc3(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004afbc3 MOV ECX,ESI */
    {   /* 004afbc5 CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afbcau);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x4afbc5u; recomp_jump(c, 0x4afbcau); return;
}
__attribute__((noinline)) void fn_004afbca(X86 *RECOMP_CTX c) {
    {   /* 004afbca CMP EAX,EBX */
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
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 004afbcc MOV dword ptr [ESP + 0x50],EAX */
    if (!c->eflags_zf) { c->eip = 0x4afbd0u; recomp_jump(c, 0x4afbfau); return; }  /* 004afbd0 JNE 0x4afbfa */
    c->eip = 0x4afbd0u; recomp_jump(c, 0x4afbd2u); return;
}
__attribute__((noinline)) void fn_004afbd2(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004afbd2 MOV ECX,ESI */
    {   /* 004afbd4 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afbd9u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4afbd4u; recomp_jump(c, 0x4afbd9u); return;
}
__attribute__((noinline)) void fn_004afbd9(X86 *RECOMP_CTX c) {
    {   /* 004afbd9 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4afbdbu; recomp_jump(c, 0x4afbfau); return; }  /* 004afbdb JE 0x4afbfa */
    c->eip = 0x4afbdbu; recomp_jump(c, 0x4afbddu); return;
}
__attribute__((noinline)) void fn_004afbdd(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004afbdd MOV ECX,ESI */
    {   /* 004afbdf CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afbe4u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4afbdfu; recomp_jump(c, 0x4afbe4u); return;
}
__attribute__((noinline)) void fn_004afbe4(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004afbe4 MOV ECX,EAX */
    {   /* 004afbe6 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afbebu);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x4afbe6u; recomp_jump(c, 0x4afbebu); return;
}
__attribute__((noinline)) void fn_004afbeb(X86 *RECOMP_CTX c) {
    {   /* 004afbeb TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4afbedu; recomp_jump(c, 0x4afbfau); return; }  /* 004afbed JE 0x4afbfa */
    c->eip = 0x4afbedu; recomp_jump(c, 0x4afbefu); return;
}
__attribute__((noinline)) void fn_004afbef(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004afbef MOV ECX,ESI */
    {   /* 004afbf1 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afbf6u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4afbf1u; recomp_jump(c, 0x4afbf6u); return;
}
__attribute__((noinline)) void fn_004afbf6(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x50u), (uint32_t)(c->r[0]));  /* 004afbf6 MOV dword ptr [ESP + 0x50],EAX */
    c->eip = 0x4afbf6u; recomp_jump(c, 0x4afbfau); return;
}
__attribute__((noinline)) void fn_004afbfa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 004afbfa MOV ECX,dword ptr [ESP + 0x54] */
    {   /* 004afbfe PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afbff XOR EDI,EDI */
        uint32_t r_ = (c->r[7] ^ c->r[7]) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004afc01 CMP ECX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4afc03u; recomp_jump(c, 0x4afc44u); return; }  /* 004afc03 JE 0x4afc44 */
    c->eip = 0x4afc03u; recomp_jump(c, 0x4afc05u); return;
}
__attribute__((noinline)) void fn_004afc05(X86 *RECOMP_CTX c) {
    {   /* 004afc05 CALL 0x4cf130 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afc0au);
        recomp_call(c, 0x4cf130u);
    }
    c->eip = 0x4afc05u; recomp_jump(c, 0x4afc0au); return;
}
__attribute__((noinline)) void fn_004afc0a(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004afc0a MOV ESI,EAX */
    {   /* 004afc0c CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4afc0eu; recomp_jump(c, 0x4afc44u); return; }  /* 004afc0e JE 0x4afc44 */
    c->eip = 0x4afc0eu; recomp_jump(c, 0x4afc10u); return;
}
__attribute__((noinline)) void fn_004afc10(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004afc10 MOV ECX,ESI */
    {   /* 004afc12 CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afc17u);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x4afc12u; recomp_jump(c, 0x4afc17u); return;
}
__attribute__((noinline)) void fn_004afc17(X86 *RECOMP_CTX c) {
    {   /* 004afc17 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4afc19u; recomp_jump(c, 0x4afc44u); return; }  /* 004afc19 JE 0x4afc44 */
    c->eip = 0x4afc19u; recomp_jump(c, 0x4afc1bu); return;
}
__attribute__((noinline)) void fn_004afc1b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004afc1b MOV ECX,ESI */
    {   /* 004afc1d CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afc22u);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x4afc1du; recomp_jump(c, 0x4afc22u); return;
}
__attribute__((noinline)) void fn_004afc22(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004afc22 MOV ECX,EAX */
    {   /* 004afc24 CALL 0x6756b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afc29u);
        recomp_call(c, 0x6756b0u);
    }
    c->eip = 0x4afc24u; recomp_jump(c, 0x4afc29u); return;
}
__attribute__((noinline)) void fn_004afc29(X86 *RECOMP_CTX c) {
    {   /* 004afc29 TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4afc2bu; recomp_jump(c, 0x4afc44u); return; }  /* 004afc2b JE 0x4afc44 */
    c->eip = 0x4afc2bu; recomp_jump(c, 0x4afc2du); return;
}
__attribute__((noinline)) void fn_004afc2d(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004afc2d MOV ECX,ESI */
    {   /* 004afc2f CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afc34u);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x4afc2fu; recomp_jump(c, 0x4afc34u); return;
}
__attribute__((noinline)) void fn_004afc34(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004afc34 MOV ECX,EAX */
    {   /* 004afc36 CALL 0x6756b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afc3bu);
        recomp_call(c, 0x6756b0u);
    }
    c->eip = 0x4afc36u; recomp_jump(c, 0x4afc3bu); return;
}
__attribute__((noinline)) void fn_004afc3b(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004afc3b MOV ECX,EAX */
    {   /* 004afc3d CALL 0x4d2cd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afc42u);
        recomp_call(c, 0x4d2cd0u);
    }
    c->eip = 0x4afc3du; recomp_jump(c, 0x4afc42u); return;
}
__attribute__((noinline)) void fn_004afc42(X86 *RECOMP_CTX c) {
    c->r[7] = c->r[0];  /* 004afc42 MOV EDI,EAX */
    c->eip = 0x4afc42u; recomp_jump(c, 0x4afc44u); return;
}
__attribute__((noinline)) void fn_004afc44(X86 *RECOMP_CTX c) {
    {   /* 004afc44 CMP dword ptr [ESP + 0x54],EBX */
        uint32_t ad_ = (c->r[4] + 0x54u);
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
    if (c->eflags_zf) { c->eip = 0x4afc48u; recomp_jump(c, 0x4afe9au); return; }  /* 004afc48 JE 0x4afe9a */
    c->eip = 0x4afc48u; recomp_jump(c, 0x4afc4eu); return;
}
__attribute__((noinline)) void fn_004afc4e(X86 *RECOMP_CTX c) {
    {   /* 004afc4e PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 004afc50 LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 004afc54 CALL 0x4afa00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afc59u);
        recomp_call(c, 0x4afa00u);
    }
    c->eip = 0x4afc54u; recomp_jump(c, 0x4afc59u); return;
}
__attribute__((noinline)) void fn_004afc59(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004afc59 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 004afc5d XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[0] = (c->r[2] + 0x68u);  /* 004afc5f LEA EAX,dword ptr [EDX + 0x68] */
    {   /* 004afc62 CMP EAX,EBX */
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
    wr32((c->r[4] + 0x4cu), (uint32_t)(c->r[3]));  /* 004afc64 MOV dword ptr [ESP + 0x4c],EBX */
    wr32((c->r[4] + 0x58u), (uint32_t)(c->r[3]));  /* 004afc68 MOV dword ptr [ESP + 0x58],EBX */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 004afc6c MOV dword ptr [ESP + 0x18],ESI */
    if (c->eflags_zf) { c->eip = 0x4afc70u; recomp_jump(c, 0x4afc82u); return; }  /* 004afc70 JE 0x4afc82 */
    c->eip = 0x4afc70u; recomp_jump(c, 0x4afc72u); return;
}
__attribute__((noinline)) void fn_004afc72(X86 *RECOMP_CTX c) {
    {   /* 004afc72 CMP dword ptr [EAX],EBX */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x4afc74u; recomp_jump(c, 0x4afc77u); return; }  /* 004afc74 JE 0x4afc77 */
    c->eip = 0x4afc74u; recomp_jump(c, 0x4afc76u); return;
}
__attribute__((noinline)) void fn_004afc76(X86 *RECOMP_CTX c) {
    {   /* 004afc76 INC ESI */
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
    c->eip = 0x4afc76u; recomp_jump(c, 0x4afc77u); return;
}
__attribute__((noinline)) void fn_004afc77(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[0] + 0x4u));  /* 004afc77 MOV EAX,dword ptr [EAX + 0x4] */
    {   /* 004afc7a CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4afc7cu; recomp_jump(c, 0x4afc72u); return; }  /* 004afc7c JNE 0x4afc72 */
    c->eip = 0x4afc7cu; recomp_jump(c, 0x4afc7eu); return;
}
__attribute__((noinline)) void fn_004afc7e(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[6]));  /* 004afc7e MOV dword ptr [ESP + 0x18],ESI */
    c->eip = 0x4afc7eu; recomp_jump(c, 0x4afc82u); return;
}
__attribute__((noinline)) void fn_004afc82(X86 *RECOMP_CTX c) {
    {   /* 004afc82 CMP EDI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4afc84u; recomp_jump(c, 0x4afccbu); return; }  /* 004afc84 JE 0x4afccb */
    c->eip = 0x4afc84u; recomp_jump(c, 0x4afc86u); return;
}
__attribute__((noinline)) void fn_004afc86(X86 *RECOMP_CTX c) {
    {   /* 004afc86 CMP EDI,dword ptr [ESP + 0x54] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x54u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4afc8au; recomp_jump(c, 0x4afccbu); return; }  /* 004afc8a JE 0x4afccb */
    c->eip = 0x4afc8au; recomp_jump(c, 0x4afc8cu); return;
}
__attribute__((noinline)) void fn_004afc8c(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[2] + 0x68u);  /* 004afc8c LEA EAX,dword ptr [EDX + 0x68] */
    {   /* 004afc8f CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4afc91u; recomp_jump(c, 0x4afccbu); return; }  /* 004afc91 JE 0x4afccb */
    c->eip = 0x4afc91u; recomp_jump(c, 0x4afc93u); return;
}
__attribute__((noinline)) void fn_004afc93(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 004afc93 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 004afc96 CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4afc98u; recomp_jump(c, 0x4afc9eu); return; }  /* 004afc98 JNE 0x4afc9e */
    c->eip = 0x4afc98u; recomp_jump(c, 0x4afc9au); return;
}
__attribute__((noinline)) void fn_004afc9a(X86 *RECOMP_CTX c) {
    {   /* 004afc9a CMP dword ptr [EAX],EBX */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x4afc9cu; recomp_jump(c, 0x4afccbu); return; }  /* 004afc9c JE 0x4afccb */
    c->eip = 0x4afc9cu; recomp_jump(c, 0x4afc9eu); return;
}
__attribute__((noinline)) void fn_004afc9e(X86 *RECOMP_CTX c) {
    {   /* 004afc9e CMP dword ptr [EAX],EDI */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x4afca0u; recomp_jump(c, 0x4afcaau); return; }  /* 004afca0 JE 0x4afcaa */
    c->eip = 0x4afca0u; recomp_jump(c, 0x4afca2u); return;
}
__attribute__((noinline)) void fn_004afca2(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 004afca2 MOV EAX,ECX */
    {   /* 004afca4 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4afca6u; recomp_jump(c, 0x4afc93u); return; }  /* 004afca6 JNE 0x4afc93 */
    c->eip = 0x4afca6u; recomp_jump(c, 0x4afca8u); return;
}
__attribute__((noinline)) void fn_004afca8(X86 *RECOMP_CTX c) {
    c->eip = 0x4afca8u; recomp_jump(c, 0x4afccbu); return;  /* 004afca8 JMP 0x4afccb */
}
__attribute__((noinline)) void fn_004afcaa(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x54u));  /* 004afcaa MOV ECX,dword ptr [ESP + 0x54] */
    c->r[0] = (c->r[4] + 0x10u);  /* 004afcae LEA EAX,dword ptr [ESP + 0x10] */
    {   /* 004afcb2 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afcb3 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afcb4 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x64u), (uint32_t)(c->r[6]));  /* 004afcb5 MOV dword ptr [ESP + 0x64],ESI */
    {   /* 004afcb9 CALL 0x4c2fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afcbeu);
        recomp_call(c, 0x4c2fd0u);
    }
    c->eip = 0x4afcb9u; recomp_jump(c, 0x4afcbeu); return;
}
__attribute__((noinline)) void fn_004afcbe(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x20u));  /* 004afcbe MOV EDX,dword ptr [ESP + 0x20] */
    {   /* 004afcc2 ADD ESP,0xc */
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
    c->r[5] = c->r[0];  /* 004afcc5 MOV EBP,EAX */
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[3]));  /* 004afcc7 MOV dword ptr [ESP + 0x10],EBX */
    c->eip = 0x4afcc7u; recomp_jump(c, 0x4afccbu); return;
}
__attribute__((noinline)) void fn_004afccb(X86 *RECOMP_CTX c) {
    c->r[1] = rd32(0xad51d4u);  /* 004afccb MOV ECX,dword ptr [0xad51d4] */
    {   /* 004afcd1 OR EDI,0xffffffff */
        uint32_t r_ = (c->r[7] | 0xffffffffu) & 0xffffffffu;
        c->r[7] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004afcd4 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[7]));  /* 004afcd5 MOV dword ptr [ESP + 0x20],EDI */
    {   /* 004afcd9 CALL 0x6504f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afcdeu);
        recomp_call(c, 0x6504f0u);
    }
    c->eip = 0x4afcd9u; recomp_jump(c, 0x4afcdeu); return;
}
__attribute__((noinline)) void fn_004afcde(X86 *RECOMP_CTX c) {
    c->r[2] = (uint32_t)((uint8_t)c->r[0]);  /* 004afcde MOVZX EDX,AL */
    {   /* 004afce1 CMP dword ptr [ESP + 0x58],ESI */
        uint32_t ad_ = (c->r[4] + 0x58u);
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
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[2]));  /* 004afce5 MOV dword ptr [ESP + 0x20],EDX */
    if (!c->eflags_cf) { c->eip = 0x4afce9u; recomp_jump(c, 0x4afde6u); return; }  /* 004afce9 JAE 0x4afde6 */
    c->eip = 0x4afce9u; recomp_jump(c, 0x4afcefu); return;
}
__attribute__((noinline)) void fn_004afcef(X86 *RECOMP_CTX c) {
    c->eip = 0x4afcefu; recomp_jump(c, 0x4afcf5u); return;  /* 004afcef JMP 0x4afcf5 */
}
__attribute__((noinline)) void fn_004afcf1(X86 *RECOMP_CTX c) {
    c->r[6] = rd32((c->r[4] + 0x18u));  /* 004afcf1 MOV ESI,dword ptr [ESP + 0x18] */
    c->eip = 0x4afcf1u; recomp_jump(c, 0x4afcf5u); return;
}
__attribute__((noinline)) void fn_004afcf5(X86 *RECOMP_CTX c) {
    {   /* 004afcf5 CMP EBP,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4afcf7u; recomp_jump(c, 0x4afe73u); return; }  /* 004afcf7 JNE 0x4afe73 */
    c->eip = 0x4afcf7u; recomp_jump(c, 0x4afcfdu); return;
}
__attribute__((noinline)) void fn_004afcfd(X86 *RECOMP_CTX c) {
    c->r[7] = rd32((c->r[4] + 0x58u));  /* 004afcfd MOV EDI,dword ptr [ESP + 0x58] */
    {   /* 004afd01 INC EDI */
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
    {   /* 004afd02 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x5cu), (uint32_t)(c->r[7]));  /* 004afd03 MOV dword ptr [ESP + 0x5c],EDI */
    {   /* 004afd07 CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afd0cu);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x4afd07u; recomp_jump(c, 0x4afd0cu); return;
}
__attribute__((noinline)) void fn_004afd0c(X86 *RECOMP_CTX c) {
    {   /* 004afd0c XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004afd0e ADD ESP,0x4 */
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
    {   /* 004afd11 DIV ESI */
        div32(c, (uint32_t)(c->r[6]), 0x4afd11u);
        if (reob_fault) return;
    }
    c->eip = 0x4afd11u; recomp_jump(c, 0x4afd13u); return;
}
__attribute__((noinline)) void fn_004afd13(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 004afd13 MOV EAX,dword ptr [ESP + 0x24] */
    c->r[7] = c->r[2];  /* 004afd17 MOV EDI,EDX */
    {   /* 004afd19 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x28u);  /* 004afd1a LEA ECX,dword ptr [ESP + 0x28] */
    {   /* 004afd1e CALL dword ptr [EAX + 0x4] */
        uint32_t t_ = rd32((c->r[0] + 0x4u));
        c->r[4] -= 4; wr32(c->r[4], 0x4afd21u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4afd1eu; recomp_jump(c, 0x4afd21u); return;
}
__attribute__((noinline)) void fn_004afd21(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x2cu));  /* 004afd21 MOV ECX,dword ptr [ESP + 0x2c] */
    c->r[6] = rd32((c->r[1] + c->r[0] * 4u));  /* 004afd25 MOV ESI,dword ptr [ECX + EAX*0x4] */
    {   /* 004afd28 CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4afd2au; recomp_jump(c, 0x4afd4au); return; }  /* 004afd2a JE 0x4afd4a */
    c->eip = 0x4afd2au; recomp_jump(c, 0x4afd2cu); return;
}
__attribute__((noinline)) void fn_004afd2c(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 004afd2c LEA ESP,dword ptr [ESP] */
    c->eip = 0x4afd2cu; recomp_jump(c, 0x4afd30u); return;
}
__attribute__((noinline)) void fn_004afd30(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[6] + 0x4u));  /* 004afd30 MOV EDX,dword ptr [ESI + 0x4] */
    c->r[0] = rd32((c->r[4] + 0x24u));  /* 004afd33 MOV EAX,dword ptr [ESP + 0x24] */
    {   /* 004afd37 PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afd38 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 004afd39 LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 004afd3d CALL dword ptr [EAX + 0x8] */
        uint32_t t_ = rd32((c->r[0] + 0x8u));
        c->r[4] -= 4; wr32(c->r[4], 0x4afd40u);
        if (t_ - GUEST_SHIM_BASE < GUEST_SHIM_END - GUEST_SHIM_BASE && !recomp_frame_watch) recomp_shim_call(c, t_); else recomp_call(c, t_);
    }
    c->eip = 0x4afd3du; recomp_jump(c, 0x4afd40u); return;
}
__attribute__((noinline)) void fn_004afd40(X86 *RECOMP_CTX c) {
    {   /* 004afd40 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4afd42u; recomp_jump(c, 0x4afd78u); return; }  /* 004afd42 JNE 0x4afd78 */
    c->eip = 0x4afd42u; recomp_jump(c, 0x4afd44u); return;
}
__attribute__((noinline)) void fn_004afd44(X86 *RECOMP_CTX c) {
    c->r[6] = rd32(c->r[6]);  /* 004afd44 MOV ESI,dword ptr [ESI] */
    {   /* 004afd46 CMP ESI,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4afd48u; recomp_jump(c, 0x4afd30u); return; }  /* 004afd48 JNE 0x4afd30 */
    c->eip = 0x4afd48u; recomp_jump(c, 0x4afd4au); return;
}
__attribute__((noinline)) void fn_004afd4a(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x14u));  /* 004afd4a MOV EAX,dword ptr [ESP + 0x14] */
    {   /* 004afd4e ADD EAX,0x68 */
        uint32_t a_ = c->r[0], b_ = 0x68u;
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
    {   /* 004afd51 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004afd53 XOR ESI,ESI */
        uint32_t r_ = (c->r[6] ^ c->r[6]) & 0xffffffffu;
        c->r[6] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004afd55 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4afd57u; recomp_jump(c, 0x4afd90u); return; }  /* 004afd57 JE 0x4afd90 */
    c->eip = 0x4afd57u; recomp_jump(c, 0x4afd59u); return;
}
__attribute__((noinline)) void fn_004afd59(X86 *RECOMP_CTX c) {
    c->r[4] = c->r[4];  /* 004afd59 LEA ESP,dword ptr [ESP] */
    c->eip = 0x4afd59u; recomp_jump(c, 0x4afd60u); return;
}
__attribute__((noinline)) void fn_004afd60(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[0] + 0x4u));  /* 004afd60 MOV ECX,dword ptr [EAX + 0x4] */
    {   /* 004afd63 CMP ECX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4afd65u; recomp_jump(c, 0x4afd6bu); return; }  /* 004afd65 JNE 0x4afd6b */
    c->eip = 0x4afd65u; recomp_jump(c, 0x4afd67u); return;
}
__attribute__((noinline)) void fn_004afd67(X86 *RECOMP_CTX c) {
    {   /* 004afd67 CMP dword ptr [EAX],EBX */
        uint32_t ad_ = c->r[0];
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
    if (c->eflags_zf) { c->eip = 0x4afd69u; recomp_jump(c, 0x4afd90u); return; }  /* 004afd69 JE 0x4afd90 */
    c->eip = 0x4afd69u; recomp_jump(c, 0x4afd6bu); return;
}
__attribute__((noinline)) void fn_004afd6b(X86 *RECOMP_CTX c) {
    {   /* 004afd6b CMP ESI,EDI */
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
    if (c->eflags_zf) { c->eip = 0x4afd6du; recomp_jump(c, 0x4afd8eu); return; }  /* 004afd6d JE 0x4afd8e */
    c->eip = 0x4afd6du; recomp_jump(c, 0x4afd6fu); return;
}
__attribute__((noinline)) void fn_004afd6f(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[1];  /* 004afd6f MOV EAX,ECX */
    {   /* 004afd71 INC ESI */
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
    {   /* 004afd72 CMP EAX,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4afd74u; recomp_jump(c, 0x4afd60u); return; }  /* 004afd74 JNE 0x4afd60 */
    c->eip = 0x4afd74u; recomp_jump(c, 0x4afd76u); return;
}
__attribute__((noinline)) void fn_004afd76(X86 *RECOMP_CTX c) {
    c->eip = 0x4afd76u; recomp_jump(c, 0x4afd90u); return;  /* 004afd76 JMP 0x4afd90 */
}
__attribute__((noinline)) void fn_004afd78(X86 *RECOMP_CTX c) {
    {   /* 004afd78 CMP byte ptr [ESI + 0x8],BL */
        uint32_t ad_ = (c->r[6] + 0x8u);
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
    if (c->eflags_zf) { c->eip = 0x4afd7bu; recomp_jump(c, 0x4afd4au); return; }  /* 004afd7b JE 0x4afd4a */
    c->eip = 0x4afd7bu; recomp_jump(c, 0x4afd7du); return;
}
__attribute__((noinline)) void fn_004afd7d(X86 *RECOMP_CTX c) {
    {   /* 004afd7d PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afd7e CALL 0x4767f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afd83u);
        recomp_call(c, 0x4767f0u);
    }
    c->eip = 0x4afd7eu; recomp_jump(c, 0x4afd83u); return;
}
__attribute__((noinline)) void fn_004afd83(X86 *RECOMP_CTX c) {
    {   /* 004afd83 XOR EDX,EDX */
        uint32_t r_ = (c->r[2] ^ c->r[2]) & 0xffffffffu;
        c->r[2] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    {   /* 004afd85 ADD ESP,0x4 */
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
    {   /* 004afd88 DIV dword ptr [ESP + 0x18] */
        div32(c, (uint32_t)(rd32((c->r[4] + 0x18u))), 0x4afd88u);
        if (reob_fault) return;
    }
    c->eip = 0x4afd8cu; recomp_jump(c, 0x4afd13u); return;  /* 004afd8c JMP 0x4afd13 */
}
__attribute__((noinline)) void fn_004afd8e(X86 *RECOMP_CTX c) {
    c->r[2] = rd32(c->r[0]);  /* 004afd8e MOV EDX,dword ptr [EAX] */
    c->eip = 0x4afd8eu; recomp_jump(c, 0x4afd90u); return;
}
__attribute__((noinline)) void fn_004afd90(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x54u));  /* 004afd90 MOV EAX,dword ptr [ESP + 0x54] */
    c->r[1] = (c->r[4] + 0x10u);  /* 004afd94 LEA ECX,dword ptr [ESP + 0x10] */
    {   /* 004afd98 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afd99 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afd9a PUSH EDX */
        uint32_t v_ = c->r[2];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afd9b CALL 0x4c2fd0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afda0u);
        recomp_call(c, 0x4c2fd0u);
    }
    c->eip = 0x4afd9bu; recomp_jump(c, 0x4afda0u); return;
}
__attribute__((noinline)) void fn_004afda0(X86 *RECOMP_CTX c) {
    c->r[5] = c->r[0];  /* 004afda0 MOV EBP,EAX */
    c->r[0] = rd32((c->r[4] + 0x1cu));  /* 004afda2 MOV EAX,dword ptr [ESP + 0x1c] */
    {   /* 004afda6 ADD ESP,0xc */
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
    {   /* 004afda9 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4afdabu; recomp_jump(c, 0x4afdb8u); return; }  /* 004afdab JE 0x4afdb8 */
    c->eip = 0x4afdabu; recomp_jump(c, 0x4afdadu); return;
}
__attribute__((noinline)) void fn_004afdad(X86 *RECOMP_CTX c) {
    {   /* 004afdad CMP dword ptr [ESP + 0x1c],-0x1 */
        uint32_t ad_ = (c->r[4] + 0x1cu);
        uint32_t a_ = rd32(ad_), b_ = 0xffffffffu;
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4afdb2u; recomp_jump(c, 0x4afdb8u); return; }  /* 004afdb2 JNE 0x4afdb8 */
    c->eip = 0x4afdb2u; recomp_jump(c, 0x4afdb4u); return;
}
__attribute__((noinline)) void fn_004afdb4(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 004afdb4 MOV dword ptr [ESP + 0x1c],EDI */
    c->eip = 0x4afdb4u; recomp_jump(c, 0x4afdb8u); return;
}
__attribute__((noinline)) void fn_004afdb8(X86 *RECOMP_CTX c) {
    {   /* 004afdb8 CMP EBP,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4afdbau; recomp_jump(c, 0x4afdccu); return; }  /* 004afdba JE 0x4afdcc */
    c->eip = 0x4afdbau; recomp_jump(c, 0x4afdbcu); return;
}
__attribute__((noinline)) void fn_004afdbc(X86 *RECOMP_CTX c) {
    {   /* 004afdbc CMP EDI,dword ptr [ESP + 0x20] */
        uint32_t a_ = c->r[7], b_ = rd32((c->r[4] + 0x20u));
        uint64_t rf_ = (uint64_t)a_ - b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)(((a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4afdc0u; recomp_jump(c, 0x4afdccu); return; }  /* 004afdc0 JNE 0x4afdcc */
    c->eip = 0x4afdc0u; recomp_jump(c, 0x4afdc2u); return;
}
__attribute__((noinline)) void fn_004afdc2(X86 *RECOMP_CTX c) {
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[5]));  /* 004afdc2 MOV dword ptr [ESP + 0x10],EBP */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[7]));  /* 004afdc6 MOV dword ptr [ESP + 0x1c],EDI */
    {   /* 004afdca XOR EBP,EBP */
        uint32_t r_ = (c->r[5] ^ c->r[5]) & 0xffffffffu;
        c->r[5] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = 0x4afdcau; recomp_jump(c, 0x4afdccu); return;
}
__attribute__((noinline)) void fn_004afdcc(X86 *RECOMP_CTX c) {
    {   /* 004afdcc PUSH 0x1 */
        uint32_t v_ = 0x1u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afdce PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x2cu);  /* 004afdcf LEA ECX,dword ptr [ESP + 0x2c] */
    {   /* 004afdd3 CALL 0x6e3b90 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afdd8u);
        recomp_call(c, 0x6e3b90u);
    }
    c->eip = 0x4afdd3u; recomp_jump(c, 0x4afdd8u); return;
}
__attribute__((noinline)) void fn_004afdd8(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x18u));  /* 004afdd8 MOV ECX,dword ptr [ESP + 0x18] */
    {   /* 004afddc CMP dword ptr [ESP + 0x58],ECX */
        uint32_t ad_ = (c->r[4] + 0x58u);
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
    if (c->eflags_cf) { c->eip = 0x4afde0u; recomp_jump(c, 0x4afcf1u); return; }  /* 004afde0 JB 0x4afcf1 */
    c->eip = 0x4afde0u; recomp_jump(c, 0x4afde6u); return;
}
__attribute__((noinline)) void fn_004afde6(X86 *RECOMP_CTX c) {
    {   /* 004afde6 CMP EBP,EBX */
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
    if (!c->eflags_zf) { c->eip = 0x4afde8u; recomp_jump(c, 0x4afe73u); return; }  /* 004afde8 JNE 0x4afe73 */
    c->eip = 0x4afde8u; recomp_jump(c, 0x4afdeeu); return;
}
__attribute__((noinline)) void fn_004afdee(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[4] + 0x10u));  /* 004afdee MOV EAX,dword ptr [ESP + 0x10] */
    {   /* 004afdf2 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4afdf4u; recomp_jump(c, 0x4afe73u); return; }  /* 004afdf4 JE 0x4afe73 */
    c->eip = 0x4afdf4u; recomp_jump(c, 0x4afdf6u); return;
}
__attribute__((noinline)) void fn_004afdf6(X86 *RECOMP_CTX c) {
    c->r[2] = rd32((c->r[4] + 0x14u));  /* 004afdf6 MOV EDX,dword ptr [ESP + 0x14] */
    {   /* 004afdfa TEST byte ptr [EDX + 0x64],0x1 */
        uint32_t r_ = (rd8((c->r[2] + 0x64u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4afdfeu; recomp_jump(c, 0x4afe73u); return; }  /* 004afdfe JE 0x4afe73 */
    c->eip = 0x4afdfeu; recomp_jump(c, 0x4afe00u); return;
}
__attribute__((noinline)) void fn_004afe00(X86 *RECOMP_CTX c) {
    {   /* 004afe00 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afe01 CALL 0x4ae8a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afe06u);
        recomp_call(c, 0x4ae8a0u);
    }
    c->eip = 0x4afe01u; recomp_jump(c, 0x4afe06u); return;
}
__attribute__((noinline)) void fn_004afe06(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004afe06 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 004afe0a ADD ESP,0x4 */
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
    {   /* 004afe0d CALL 0x4ceeb0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afe12u);
        recomp_call(c, 0x4ceeb0u);
    }
    c->eip = 0x4afe0du; recomp_jump(c, 0x4afe12u); return;
}
__attribute__((noinline)) void fn_004afe12(X86 *RECOMP_CTX c) {
    {   /* 004afe12 CMP EAX,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4afe14u; recomp_jump(c, 0x4afe1fu); return; }  /* 004afe14 JE 0x4afe1f */
    c->eip = 0x4afe14u; recomp_jump(c, 0x4afe16u); return;
}
__attribute__((noinline)) void fn_004afe16(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[0];  /* 004afe16 MOV ECX,EAX */
    {   /* 004afe18 CALL 0x4e81b0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afe1du);
        recomp_call(c, 0x4e81b0u);
    }
    c->eip = 0x4afe18u; recomp_jump(c, 0x4afe1du); return;
}
__attribute__((noinline)) void fn_004afe1d(X86 *RECOMP_CTX c) {
    c->eip = 0x4afe1du; recomp_jump(c, 0x4afe6bu); return;  /* 004afe1d JMP 0x4afe6b */
}
__attribute__((noinline)) void fn_004afe1f(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x10u));  /* 004afe1f MOV ECX,dword ptr [ESP + 0x10] */
    {   /* 004afe23 CALL 0x4a7af0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afe28u);
        recomp_call(c, 0x4a7af0u);
    }
    c->eip = 0x4afe23u; recomp_jump(c, 0x4afe28u); return;
}
__attribute__((noinline)) void fn_004afe28(X86 *RECOMP_CTX c) {
    c->r[6] = c->r[0];  /* 004afe28 MOV ESI,EAX */
    {   /* 004afe2a CMP ESI,EBX */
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
    if (c->eflags_zf) { c->eip = 0x4afe2cu; recomp_jump(c, 0x4afe6bu); return; }  /* 004afe2c JE 0x4afe6b */
    c->eip = 0x4afe2cu; recomp_jump(c, 0x4afe2eu); return;
}
__attribute__((noinline)) void fn_004afe2e(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004afe2e MOV ECX,ESI */
    {   /* 004afe30 CALL 0x4c0680 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afe35u);
        recomp_call(c, 0x4c0680u);
    }
    c->eip = 0x4afe30u; recomp_jump(c, 0x4afe35u); return;
}
__attribute__((noinline)) void fn_004afe35(X86 *RECOMP_CTX c) {
    {   /* 004afe35 TEST AL,AL */
        uint32_t r_ = ((uint8_t)c->r[0] & (uint8_t)c->r[0]) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4afe37u; recomp_jump(c, 0x4afe6bu); return; }  /* 004afe37 JE 0x4afe6b */
    c->eip = 0x4afe37u; recomp_jump(c, 0x4afe39u); return;
}
__attribute__((noinline)) void fn_004afe39(X86 *RECOMP_CTX c) {
    {   /* 004afe39 PUSH 0x25 */
        uint32_t v_ = 0x25u;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = (c->r[4] + 0x38u);  /* 004afe3b LEA ECX,dword ptr [ESP + 0x38] */
    {   /* 004afe3f CALL 0x4afa50 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afe44u);
        recomp_call(c, 0x4afa50u);
    }
    c->eip = 0x4afe3fu; recomp_jump(c, 0x4afe44u); return;
}
__attribute__((noinline)) void fn_004afe44(X86 *RECOMP_CTX c) {
    c->r[0] = (c->r[4] + 0x34u);  /* 004afe44 LEA EAX,dword ptr [ESP + 0x34] */
    {   /* 004afe48 PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = c->r[6];  /* 004afe49 MOV ECX,ESI */
    wr8((c->r[4] + 0x50u), (uint8_t)(0x1u));  /* 004afe4b MOV byte ptr [ESP + 0x50],0x1 */
    {   /* 004afe50 CALL 0x4c42a0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afe55u);
        recomp_call(c, 0x4c42a0u);
    }
    c->eip = 0x4afe50u; recomp_jump(c, 0x4afe55u); return;
}
__attribute__((noinline)) void fn_004afe55(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x34u);  /* 004afe55 LEA ECX,dword ptr [ESP + 0x34] */
    {   /* 004afe59 CALL 0x860ee0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afe5eu);
        recomp_call(c, 0x860ee0u);
    }
    c->eip = 0x4afe59u; recomp_jump(c, 0x4afe5eu); return;
}
__attribute__((noinline)) void fn_004afe5e(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x34u);  /* 004afe5e LEA ECX,dword ptr [ESP + 0x34] */
    wr8((c->r[4] + 0x4cu), (uint8_t)((uint8_t)c->r[3]));  /* 004afe62 MOV byte ptr [ESP + 0x4c],BL */
    {   /* 004afe66 CALL 0x4af5f0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afe6bu);
        recomp_call(c, 0x4af5f0u);
    }
    c->eip = 0x4afe66u; recomp_jump(c, 0x4afe6bu); return;
}
__attribute__((noinline)) void fn_004afe6b(X86 *RECOMP_CTX c) {
    c->r[5] = rd32((c->r[4] + 0x10u));  /* 004afe6b MOV EBP,dword ptr [ESP + 0x10] */
    c->r[7] = rd32((c->r[4] + 0x1cu));  /* 004afe6f MOV EDI,dword ptr [ESP + 0x1c] */
    c->eip = 0x4afe6fu; recomp_jump(c, 0x4afe73u); return;
}
__attribute__((noinline)) void fn_004afe73(X86 *RECOMP_CTX c) {
    {   /* 004afe73 CMP EDI,-0x1 */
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
    if (c->eflags_zf) { c->eip = 0x4afe76u; recomp_jump(c, 0x4afe89u); return; }  /* 004afe76 JE 0x4afe89 */
    c->eip = 0x4afe76u; recomp_jump(c, 0x4afe78u); return;
}
__attribute__((noinline)) void fn_004afe78(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004afe78 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 004afe7c PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afe7d PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[1] = rd32(0xad51d4u);  /* 004afe7e MOV ECX,dword ptr [0xad51d4] */
    {   /* 004afe84 CALL 0x650520 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afe89u);
        recomp_call(c, 0x650520u);
    }
    c->eip = 0x4afe84u; recomp_jump(c, 0x4afe89u); return;
}
__attribute__((noinline)) void fn_004afe89(X86 *RECOMP_CTX c) {
    c->r[1] = (c->r[4] + 0x24u);  /* 004afe89 LEA ECX,dword ptr [ESP + 0x24] */
    wr32((c->r[4] + 0x4cu), (uint32_t)(0xffffffffu));  /* 004afe8d MOV dword ptr [ESP + 0x4c],0xffffffff */
    {   /* 004afe95 CALL 0x4af560 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afe9au);
        recomp_call(c, 0x4af560u);
    }
    c->eip = 0x4afe95u; recomp_jump(c, 0x4afe9au); return;
}
__attribute__((noinline)) void fn_004afe9a(X86 *RECOMP_CTX c) {
    {   /* 004afe9a POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    {   /* 004afe9b POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 004afe9c MOV EAX,EBP */
    {   /* 004afe9e POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004afe9f POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    c->r[1] = rd32((c->r[4] + 0x34u));  /* 004afea0 MOV ECX,dword ptr [ESP + 0x34] */
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004afea4 MOV dword ptr FS:[0x0],ECX */
    {   /* 004afeab ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004afeae RET 0x8 */
}
__attribute__((noinline)) void fn_004afeb1(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x40u));  /* 004afeb1 MOV ECX,dword ptr [ESP + 0x40] */
    {   /* 004afeb5 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->r[0] = c->r[5];  /* 004afeb6 MOV EAX,EBP */
    {   /* 004afeb8 POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004afeb9 POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004afeba MOV dword ptr FS:[0x0],ECX */
    {   /* 004afec1 ADD ESP,0x40 */
        uint32_t a_ = c->r[4], b_ = 0x40u;
        uint64_t rf_ = (uint64_t)a_ + b_;
        uint32_t r_ = (uint32_t)rf_ & 0xffffffffu;
        c->r[4] = r_;
        c->eflags_cf = (uint32_t)((rf_ >> 32) & 1u);
        c->eflags_of = (uint32_t)((~(a_ ^ b_) & (a_ ^ r_)) >> 31) & 1u;
        c->eflags_af = ((a_ ^ b_ ^ r_) >> 4) & 1u;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->eip = rd32(c->r[4]); c->r[4] += 12u; recomp_return(c); return;  /* 004afec4 RET 0x8 */
}
__attribute__((noinline)) void fn_004afed0(X86 *RECOMP_CTX c) {
    {   /* 004afed0 PUSH -0x1 */
        uint32_t v_ = 0xffffffffu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afed2 PUSH 0x979e2e */
        uint32_t v_ = 0x979e2eu;
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[0] = rd32(c->fs_base);  /* 004afed7 MOV EAX,dword ptr FS:[0x0] */
    {   /* 004afedd PUSH EAX */
        uint32_t v_ = c->r[0];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32(c->fs_base, (uint32_t)(c->r[4]));  /* 004afede MOV dword ptr FS:[0x0],ESP */
    {   /* 004afee5 PUSH ECX */
        uint32_t v_ = c->r[1];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afee6 PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afee7 PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004afee8 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004afee9 MOV ESI,ECX */
    {   /* 004afeeb PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x10u), (uint32_t)(c->r[6]));  /* 004afeec MOV dword ptr [ESP + 0x10],ESI */
    {   /* 004afef0 CALL 0x4aaf10 */
        c->r[4] -= 4; wr32(c->r[4], 0x4afef5u);
        recomp_call(c, 0x4aaf10u);
    }
    c->eip = 0x4afef0u; recomp_jump(c, 0x4afef5u); return;
}
__attribute__((noinline)) void fn_004afef5(X86 *RECOMP_CTX c) {
    {   /* 004afef5 XOR EBX,EBX */
        uint32_t r_ = (c->r[3] ^ c->r[3]) & 0xffffffffu;
        c->r[3] = r_;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    wr32((c->r[6] + 0x24u), (uint32_t)(0x9ee240u));  /* 004afef7 MOV dword ptr [ESI + 0x24],0x9ee240 */
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[3]));  /* 004afefe MOV dword ptr [ESP + 0x1c],EBX */
    wr32((c->r[6] + 0x28u), (uint32_t)(c->r[3]));  /* 004aff02 MOV dword ptr [ESI + 0x28],EBX */
    wr16((c->r[6] + 0x2cu), (uint16_t)((uint16_t)c->r[3]));  /* 004aff05 MOV word ptr [ESI + 0x2c],BX */
    wr16((c->r[6] + 0x2eu), (uint16_t)((uint16_t)c->r[3]));  /* 004aff09 MOV word ptr [ESI + 0x2e],BX */
    c->r[7] = (c->r[6] + 0x30u);  /* 004aff0d LEA EDI,dword ptr [ESI + 0x30] */
    c->r[1] = c->r[7];  /* 004aff10 MOV ECX,EDI */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x1u));  /* 004aff12 MOV byte ptr [ESP + 0x1c],0x1 */
    {   /* 004aff17 CALL 0x467440 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aff1cu);
        recomp_call(c, 0x467440u);
    }
    c->eip = 0x4aff17u; recomp_jump(c, 0x4aff1cu); return;
}
__attribute__((noinline)) void fn_004aff1c(X86 *RECOMP_CTX c) {
    c->r[5] = (c->r[6] + 0x48u);  /* 004aff1c LEA EBP,dword ptr [ESI + 0x48] */
    c->r[1] = c->r[5];  /* 004aff1f MOV ECX,EBP */
    wr8((c->r[4] + 0x1cu), (uint8_t)(0x2u));  /* 004aff21 MOV byte ptr [ESP + 0x1c],0x2 */
    {   /* 004aff26 CALL 0x468750 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aff2bu);
        recomp_call(c, 0x468750u);
    }
    c->eip = 0x4aff26u; recomp_jump(c, 0x4aff2bu); return;
}
__attribute__((noinline)) void fn_004aff2b(X86 *RECOMP_CTX c) {
    wr32(c->r[6], (uint32_t)(0xa00934u));  /* 004aff2b MOV dword ptr [ESI],0xa00934 */
    wr32((c->r[6] + 0x24u), (uint32_t)(0xa0091cu));  /* 004aff31 MOV dword ptr [ESI + 0x24],0xa0091c */
    wr32(c->r[7], (uint32_t)(0xa008fcu));  /* 004aff38 MOV dword ptr [EDI],0xa008fc */
    wr32(c->r[5], (uint32_t)(0xa008e8u));  /* 004aff3e MOV dword ptr [EBP],0xa008e8 */
    wr32((c->r[6] + 0x68u), (uint32_t)(c->r[3]));  /* 004aff45 MOV dword ptr [ESI + 0x68],EBX */
    wr32((c->r[6] + 0x6cu), (uint32_t)(c->r[3]));  /* 004aff48 MOV dword ptr [ESI + 0x6c],EBX */
    c->r[1] = c->r[6];  /* 004aff4b MOV ECX,ESI */
    wr8((c->r[6] + 0x4u), (uint8_t)(0x18u));  /* 004aff4d MOV byte ptr [ESI + 0x4],0x18 */
    wr32((c->r[6] + 0x58u), (uint32_t)(c->r[3]));  /* 004aff51 MOV dword ptr [ESI + 0x58],EBX */
    wr32((c->r[6] + 0x5cu), (uint32_t)(c->r[3]));  /* 004aff54 MOV dword ptr [ESI + 0x5c],EBX */
    wr32((c->r[6] + 0x60u), (uint32_t)(c->r[3]));  /* 004aff57 MOV dword ptr [ESI + 0x60],EBX */
    wr8((c->r[6] + 0x64u), (uint8_t)((uint8_t)c->r[3]));  /* 004aff5a MOV byte ptr [ESI + 0x64],BL */
    {   /* 004aff5d CALL 0x465810 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aff62u);
        recomp_call(c, 0x465810u);
    }
    c->eip = 0x4aff5du; recomp_jump(c, 0x4aff62u); return;
}
__attribute__((noinline)) void fn_004aff62(X86 *RECOMP_CTX c) {
    c->r[1] = rd32((c->r[4] + 0x14u));  /* 004aff62 MOV ECX,dword ptr [ESP + 0x14] */
    {   /* 004aff66 POP EDI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[7] = v_;
    }
    c->r[0] = c->r[6];  /* 004aff67 MOV EAX,ESI */
    {   /* 004aff69 POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    {   /* 004aff6a POP EBP */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[5] = v_;
    }
    {   /* 004aff6b POP EBX */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[3] = v_;
    }
    wr32(c->fs_base, (uint32_t)(c->r[1]));  /* 004aff6c MOV dword ptr FS:[0x0],ECX */
    {   /* 004aff73 ADD ESP,0x10 */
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
    c->eip = rd32(c->r[4]); c->r[4] += 4u; recomp_return(c); return;  /* 004aff76 RET */
}
__attribute__((noinline)) void fn_004aff80(X86 *RECOMP_CTX c) {
    {   /* 004aff80 PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = c->r[1];  /* 004aff81 MOV ESI,ECX */
    {   /* 004aff83 CALL 0x4afae0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aff88u);
        recomp_call(c, 0x4afae0u);
    }
    c->eip = 0x4aff83u; recomp_jump(c, 0x4aff88u); return;
}
__attribute__((noinline)) void fn_004aff88(X86 *RECOMP_CTX c) {
    {   /* 004aff88 TEST byte ptr [ESP + 0x8],0x1 */
        uint32_t r_ = (rd8((c->r[4] + 0x8u)) & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4aff8du; recomp_jump(c, 0x4aff98u); return; }  /* 004aff8d JE 0x4aff98 */
    c->eip = 0x4aff8du; recomp_jump(c, 0x4aff8fu); return;
}
__attribute__((noinline)) void fn_004aff8f(X86 *RECOMP_CTX c) {
    {   /* 004aff8f PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004aff90 CALL 0x401ec0 */
        c->r[4] -= 4; wr32(c->r[4], 0x4aff95u);
        recomp_call(c, 0x401ec0u);
    }
    c->eip = 0x4aff90u; recomp_jump(c, 0x4aff95u); return;
}
__attribute__((noinline)) void fn_004aff95(X86 *RECOMP_CTX c) {
    {   /* 004aff95 ADD ESP,0x4 */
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
    c->eip = 0x4aff95u; recomp_jump(c, 0x4aff98u); return;
}
__attribute__((noinline)) void fn_004aff98(X86 *RECOMP_CTX c) {
    c->r[0] = c->r[6];  /* 004aff98 MOV EAX,ESI */
    {   /* 004aff9a POP ESI */
        uint32_t v_ = rd32(c->r[4]); c->r[4] += 4;
        c->r[6] = v_;
    }
    c->eip = rd32(c->r[4]); c->r[4] += 8u; recomp_return(c); return;  /* 004aff9b RET 0x4 */
}
__attribute__((noinline)) void fn_004affa0(X86 *RECOMP_CTX c) {
    {   /* 004affa0 SUB ESP,0x124 */
        uint32_t a_ = c->r[4], b_ = 0x124u;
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
    c->r[0] = rd32(0xad3404u);  /* 004affa6 MOV EAX,dword ptr [0xad3404] */
    {   /* 004affab PUSH EBX */
        uint32_t v_ = c->r[3];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004affac PUSH EBP */
        uint32_t v_ = c->r[5];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    {   /* 004affad PUSH ESI */
        uint32_t v_ = c->r[6];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    c->r[6] = rd32((c->r[4] + 0x134u));  /* 004affae MOV ESI,dword ptr [ESP + 0x134] */
    {   /* 004affb5 TEST ESI,ESI */
        uint32_t r_ = (c->r[6] & c->r[6]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[5] = c->r[1];  /* 004affb7 MOV EBP,ECX */
    wr32((c->r[4] + 0x12cu), (uint32_t)(c->r[0]));  /* 004affb9 MOV dword ptr [ESP + 0x12c],EAX */
    {   /* 004affc0 PUSH EDI */
        uint32_t v_ = c->r[7];
        c->r[4] -= 4; wr32(c->r[4], v_);
    }
    wr32((c->r[4] + 0x1cu), (uint32_t)(c->r[5]));  /* 004affc1 MOV dword ptr [ESP + 0x1c],EBP */
    if (c->eflags_zf) { c->eip = 0x4affc5u; recomp_jump(c, 0x4b04ecu); return; }  /* 004affc5 JE 0x4b04ec */
    c->eip = 0x4affc5u; recomp_jump(c, 0x4affcbu); return;
}
__attribute__((noinline)) void fn_004affcb(X86 *RECOMP_CTX c) {
    c->r[0] = rd32((c->r[6] + 0x8u));  /* 004affcb MOV EAX,dword ptr [ESI + 0x8] */
    c->r[0] = shr32_f(c, c->r[0], 0xdu);  /* 004affce SHR EAX,0xd */
    {   /* 004affd1 TEST AL,0x1 */
        uint32_t r_ = ((uint8_t)c->r[0] & 0x1u) & 0xffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 7) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (!c->eflags_zf) { c->eip = 0x4affd3u; recomp_jump(c, 0x4b04ecu); return; }  /* 004affd3 JNE 0x4b04ec */
    c->eip = 0x4affd3u; recomp_jump(c, 0x4affd9u); return;
}
__attribute__((noinline)) void fn_004affd9(X86 *RECOMP_CTX c) {
    c->r[1] = c->r[6];  /* 004affd9 MOV ECX,ESI */
    {   /* 004affdb CALL 0x4cde00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4affe0u);
        recomp_call(c, 0x4cde00u);
    }
    c->eip = 0x4affdbu; recomp_jump(c, 0x4affe0u); return;
}
__attribute__((noinline)) void fn_004affe0(X86 *RECOMP_CTX c) {
    c->r[3] = c->r[0];  /* 004affe0 MOV EBX,EAX */
    c->r[1] = c->r[6];  /* 004affe2 MOV ECX,ESI */
    wr32((c->r[4] + 0x20u), (uint32_t)(c->r[3]));  /* 004affe4 MOV dword ptr [ESP + 0x20],EBX */
    {   /* 004affe8 CALL 0x4cdf00 */
        c->r[4] -= 4; wr32(c->r[4], 0x4affedu);
        recomp_call(c, 0x4cdf00u);
    }
    c->eip = 0x4affe8u; recomp_jump(c, 0x4affedu); return;
}
__attribute__((noinline)) void fn_004affed(X86 *RECOMP_CTX c) {
    {   /* 004affed TEST EBX,EBX */
        uint32_t r_ = (c->r[3] & c->r[3]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    c->r[7] = rd32((c->r[4] + 0x13cu));  /* 004affef MOV EDI,dword ptr [ESP + 0x13c] */
    wr32((c->r[4] + 0x18u), (uint32_t)(c->r[0]));  /* 004afff6 MOV dword ptr [ESP + 0x18],EAX */
    if (!c->eflags_zf) { c->eip = 0x4afffau; recomp_jump(c, 0x4b0000u); return; }  /* 004afffa JNE 0x4b0000 */
    c->eip = 0x4afffau; recomp_jump(c, 0x4afffcu); return;
}
__attribute__((noinline)) void fn_004afffc(X86 *RECOMP_CTX c) {
    {   /* 004afffc TEST EAX,EAX */
        uint32_t r_ = (c->r[0] & c->r[0]) & 0xffffffffu;
        c->eflags_cf = 0;
        c->eflags_of = 0;
        c->eflags_zf = (r_ == 0);
        c->eflags_sf = (r_ >> 31) & 1u;
        c->eflags_pf = parity8(r_);
    }
    if (c->eflags_zf) { c->eip = 0x4afffeu; recomp_jump(c, 0x4b0028u); return; }  /* 004afffe JE 0x4b0028 */
    c->eip = 0x4afffeu; recomp_jump(c, 0x4b0000u); return;
}
bool unit_004ae526(X86* c, uint32_t va) {
    switch (va) {
    case 0x4ae526: fn_004ae526(c); return true;
    case 0x4ae52e: fn_004ae52e(c); return true;
    case 0x4ae532: fn_004ae532(c); return true;
    case 0x4ae536: fn_004ae536(c); return true;
    case 0x4ae53e: fn_004ae53e(c); return true;
    case 0x4ae543: fn_004ae543(c); return true;
    case 0x4ae54b: fn_004ae54b(c); return true;
    case 0x4ae552: fn_004ae552(c); return true;
    case 0x4ae55a: fn_004ae55a(c); return true;
    case 0x4ae561: fn_004ae561(c); return true;
    case 0x4ae565: fn_004ae565(c); return true;
    case 0x4ae576: fn_004ae576(c); return true;
    case 0x4ae57d: fn_004ae57d(c); return true;
    case 0x4ae581: fn_004ae581(c); return true;
    case 0x4ae58c: fn_004ae58c(c); return true;
    case 0x4ae594: fn_004ae594(c); return true;
    case 0x4ae59e: fn_004ae59e(c); return true;
    case 0x4ae5a4: fn_004ae5a4(c); return true;
    case 0x4ae5a8: fn_004ae5a8(c); return true;
    case 0x4ae5b0: fn_004ae5b0(c); return true;
    case 0x4ae5d3: fn_004ae5d3(c); return true;
    case 0x4ae5dd: fn_004ae5dd(c); return true;
    case 0x4ae5e7: fn_004ae5e7(c); return true;
    case 0x4ae5f4: fn_004ae5f4(c); return true;
    case 0x4ae5fc: fn_004ae5fc(c); return true;
    case 0x4ae605: fn_004ae605(c); return true;
    case 0x4ae611: fn_004ae611(c); return true;
    case 0x4ae615: fn_004ae615(c); return true;
    case 0x4ae61c: fn_004ae61c(c); return true;
    case 0x4ae626: fn_004ae626(c); return true;
    case 0x4ae62d: fn_004ae62d(c); return true;
    case 0x4ae631: fn_004ae631(c); return true;
    case 0x4ae638: fn_004ae638(c); return true;
    case 0x4ae63f: fn_004ae63f(c); return true;
    case 0x4ae643: fn_004ae643(c); return true;
    case 0x4ae64b: fn_004ae64b(c); return true;
    case 0x4ae652: fn_004ae652(c); return true;
    case 0x4ae656: fn_004ae656(c); return true;
    case 0x4ae65e: fn_004ae65e(c); return true;
    case 0x4ae665: fn_004ae665(c); return true;
    case 0x4ae66d: fn_004ae66d(c); return true;
    case 0x4ae675: fn_004ae675(c); return true;
    case 0x4ae67a: fn_004ae67a(c); return true;
    case 0x4ae684: fn_004ae684(c); return true;
    case 0x4ae68c: fn_004ae68c(c); return true;
    case 0x4ae693: fn_004ae693(c); return true;
    case 0x4ae697: fn_004ae697(c); return true;
    case 0x4ae69e: fn_004ae69e(c); return true;
    case 0x4ae6a6: fn_004ae6a6(c); return true;
    case 0x4ae6b0: fn_004ae6b0(c); return true;
    case 0x4ae6b8: fn_004ae6b8(c); return true;
    case 0x4ae6bc: fn_004ae6bc(c); return true;
    case 0x4ae6c0: fn_004ae6c0(c); return true;
    case 0x4ae6c9: fn_004ae6c9(c); return true;
    case 0x4ae6d1: fn_004ae6d1(c); return true;
    case 0x4ae6d8: fn_004ae6d8(c); return true;
    case 0x4ae6e0: fn_004ae6e0(c); return true;
    case 0x4ae6e7: fn_004ae6e7(c); return true;
    case 0x4ae6e9: fn_004ae6e9(c); return true;
    case 0x4ae6f0: fn_004ae6f0(c); return true;
    case 0x4ae6f4: fn_004ae6f4(c); return true;
    case 0x4ae6ff: fn_004ae6ff(c); return true;
    case 0x4ae707: fn_004ae707(c); return true;
    case 0x4ae711: fn_004ae711(c); return true;
    case 0x4ae719: fn_004ae719(c); return true;
    case 0x4ae720: fn_004ae720(c); return true;
    case 0x4ae726: fn_004ae726(c); return true;
    case 0x4ae72d: fn_004ae72d(c); return true;
    case 0x4ae731: fn_004ae731(c); return true;
    case 0x4ae738: fn_004ae738(c); return true;
    case 0x4ae74b: fn_004ae74b(c); return true;
    case 0x4ae74f: fn_004ae74f(c); return true;
    case 0x4ae756: fn_004ae756(c); return true;
    case 0x4ae75b: fn_004ae75b(c); return true;
    case 0x4ae773: fn_004ae773(c); return true;
    case 0x4ae777: fn_004ae777(c); return true;
    case 0x4ae790: fn_004ae790(c); return true;
    case 0x4ae794: fn_004ae794(c); return true;
    case 0x4ae79b: fn_004ae79b(c); return true;
    case 0x4ae7a0: fn_004ae7a0(c); return true;
    case 0x4ae7a1: fn_004ae7a1(c); return true;
    case 0x4ae7a2: fn_004ae7a2(c); return true;
    case 0x4ae820: fn_004ae820(c); return true;
    case 0x4ae825: fn_004ae825(c); return true;
    case 0x4ae829: fn_004ae829(c); return true;
    case 0x4ae840: fn_004ae840(c); return true;
    case 0x4ae84a: fn_004ae84a(c); return true;
    case 0x4ae850: fn_004ae850(c); return true;
    case 0x4ae85b: fn_004ae85b(c); return true;
    case 0x4ae864: fn_004ae864(c); return true;
    case 0x4ae869: fn_004ae869(c); return true;
    case 0x4ae86d: fn_004ae86d(c); return true;
    case 0x4ae881: fn_004ae881(c); return true;
    case 0x4ae888: fn_004ae888(c); return true;
    case 0x4ae88f: fn_004ae88f(c); return true;
    case 0x4ae895: fn_004ae895(c); return true;
    case 0x4ae897: fn_004ae897(c); return true;
    case 0x4ae8a0: fn_004ae8a0(c); return true;
    case 0x4ae8a9: fn_004ae8a9(c); return true;
    case 0x4ae8b1: fn_004ae8b1(c); return true;
    case 0x4ae8b7: fn_004ae8b7(c); return true;
    case 0x4ae8bd: fn_004ae8bd(c); return true;
    case 0x4ae8c7: fn_004ae8c7(c); return true;
    case 0x4ae8cb: fn_004ae8cb(c); return true;
    case 0x4ae8d2: fn_004ae8d2(c); return true;
    case 0x4ae8db: fn_004ae8db(c); return true;
    case 0x4ae8dc: fn_004ae8dc(c); return true;
    case 0x4ae8e0: fn_004ae8e0(c); return true;
    case 0x4ae8e6: fn_004ae8e6(c); return true;
    case 0x4ae8eb: fn_004ae8eb(c); return true;
    case 0x4ae8ec: fn_004ae8ec(c); return true;
    case 0x4ae8f3: fn_004ae8f3(c); return true;
    case 0x4ae900: fn_004ae900(c); return true;
    case 0x4ae912: fn_004ae912(c); return true;
    case 0x4ae91d: fn_004ae91d(c); return true;
    case 0x4ae92a: fn_004ae92a(c); return true;
    case 0x4ae930: fn_004ae930(c); return true;
    case 0x4ae937: fn_004ae937(c); return true;
    case 0x4ae940: fn_004ae940(c); return true;
    case 0x4ae94f: fn_004ae94f(c); return true;
    case 0x4ae95a: fn_004ae95a(c); return true;
    case 0x4ae964: fn_004ae964(c); return true;
    case 0x4ae96b: fn_004ae96b(c); return true;
    case 0x4ae974: fn_004ae974(c); return true;
    case 0x4ae982: fn_004ae982(c); return true;
    case 0x4ae992: fn_004ae992(c); return true;
    case 0x4ae999: fn_004ae999(c); return true;
    case 0x4ae9a5: fn_004ae9a5(c); return true;
    case 0x4ae9aa: fn_004ae9aa(c); return true;
    case 0x4ae9b1: fn_004ae9b1(c); return true;
    case 0x4ae9c1: fn_004ae9c1(c); return true;
    case 0x4ae9c6: fn_004ae9c6(c); return true;
    case 0x4ae9cc: fn_004ae9cc(c); return true;
    case 0x4ae9d4: fn_004ae9d4(c); return true;
    case 0x4ae9dd: fn_004ae9dd(c); return true;
    case 0x4ae9df: fn_004ae9df(c); return true;
    case 0x4ae9f0: fn_004ae9f0(c); return true;
    case 0x4aea02: fn_004aea02(c); return true;
    case 0x4aea06: fn_004aea06(c); return true;
    case 0x4aea12: fn_004aea12(c); return true;
    case 0x4aea1a: fn_004aea1a(c); return true;
    case 0x4aea24: fn_004aea24(c); return true;
    case 0x4aea2b: fn_004aea2b(c); return true;
    case 0x4aea33: fn_004aea33(c); return true;
    case 0x4aea3e: fn_004aea3e(c); return true;
    case 0x4aea44: fn_004aea44(c); return true;
    case 0x4aea4b: fn_004aea4b(c); return true;
    case 0x4aea4d: fn_004aea4d(c); return true;
    case 0x4aea58: fn_004aea58(c); return true;
    case 0x4aea63: fn_004aea63(c); return true;
    case 0x4aea74: fn_004aea74(c); return true;
    case 0x4aea83: fn_004aea83(c); return true;
    case 0x4aea8e: fn_004aea8e(c); return true;
    case 0x4aea95: fn_004aea95(c); return true;
    case 0x4aeaa3: fn_004aeaa3(c); return true;
    case 0x4aeab2: fn_004aeab2(c); return true;
    case 0x4aeab7: fn_004aeab7(c); return true;
    case 0x4aeac2: fn_004aeac2(c); return true;
    case 0x4aeacd: fn_004aeacd(c); return true;
    case 0x4aead1: fn_004aead1(c); return true;
    case 0x4aeadb: fn_004aeadb(c); return true;
    case 0x4aeae3: fn_004aeae3(c); return true;
    case 0x4aeaec: fn_004aeaec(c); return true;
    case 0x4aeaf4: fn_004aeaf4(c); return true;
    case 0x4aeb02: fn_004aeb02(c); return true;
    case 0x4aeb17: fn_004aeb17(c); return true;
    case 0x4aeb20: fn_004aeb20(c); return true;
    case 0x4aeb2b: fn_004aeb2b(c); return true;
    case 0x4aeb36: fn_004aeb36(c); return true;
    case 0x4aeb38: fn_004aeb38(c); return true;
    case 0x4aeb3f: fn_004aeb3f(c); return true;
    case 0x4aeb48: fn_004aeb48(c); return true;
    case 0x4aeb55: fn_004aeb55(c); return true;
    case 0x4aeb5a: fn_004aeb5a(c); return true;
    case 0x4aeb68: fn_004aeb68(c); return true;
    case 0x4aeb7d: fn_004aeb7d(c); return true;
    case 0x4aeb86: fn_004aeb86(c); return true;
    case 0x4aeb8e: fn_004aeb8e(c); return true;
    case 0x4aeb9c: fn_004aeb9c(c); return true;
    case 0x4aebb1: fn_004aebb1(c); return true;
    case 0x4aebba: fn_004aebba(c); return true;
    case 0x4aebc2: fn_004aebc2(c); return true;
    case 0x4aebc9: fn_004aebc9(c); return true;
    case 0x4aebd0: fn_004aebd0(c); return true;
    case 0x4aebd4: fn_004aebd4(c); return true;
    case 0x4aebde: fn_004aebde(c); return true;
    case 0x4aebe3: fn_004aebe3(c); return true;
    case 0x4aebec: fn_004aebec(c); return true;
    case 0x4aebf1: fn_004aebf1(c); return true;
    case 0x4aebff: fn_004aebff(c); return true;
    case 0x4aec0b: fn_004aec0b(c); return true;
    case 0x4aec12: fn_004aec12(c); return true;
    case 0x4aec16: fn_004aec16(c); return true;
    case 0x4aec1d: fn_004aec1d(c); return true;
    case 0x4aec25: fn_004aec25(c); return true;
    case 0x4aec40: fn_004aec40(c); return true;
    case 0x4aec4a: fn_004aec4a(c); return true;
    case 0x4aec52: fn_004aec52(c); return true;
    case 0x4aec69: fn_004aec69(c); return true;
    case 0x4aec71: fn_004aec71(c); return true;
    case 0x4aec78: fn_004aec78(c); return true;
    case 0x4aec90: fn_004aec90(c); return true;
    case 0x4aec93: fn_004aec93(c); return true;
    case 0x4aec9a: fn_004aec9a(c); return true;
    case 0x4aecb2: fn_004aecb2(c); return true;
    case 0x4aecb5: fn_004aecb5(c); return true;
    case 0x4aecbc: fn_004aecbc(c); return true;
    case 0x4aecd4: fn_004aecd4(c); return true;
    case 0x4aecd7: fn_004aecd7(c); return true;
    case 0x4aece7: fn_004aece7(c); return true;
    case 0x4aecf1: fn_004aecf1(c); return true;
    case 0x4aecf8: fn_004aecf8(c); return true;
    case 0x4aecfd: fn_004aecfd(c); return true;
    case 0x4aed17: fn_004aed17(c); return true;
    case 0x4aed21: fn_004aed21(c); return true;
    case 0x4aed28: fn_004aed28(c); return true;
    case 0x4aed30: fn_004aed30(c); return true;
    case 0x4aed4c: fn_004aed4c(c); return true;
    case 0x4aed55: fn_004aed55(c); return true;
    case 0x4aed5d: fn_004aed5d(c); return true;
    case 0x4aed61: fn_004aed61(c); return true;
    case 0x4aed69: fn_004aed69(c); return true;
    case 0x4aed71: fn_004aed71(c); return true;
    case 0x4aed79: fn_004aed79(c); return true;
    case 0x4aed81: fn_004aed81(c); return true;
    case 0x4aed88: fn_004aed88(c); return true;
    case 0x4aed96: fn_004aed96(c); return true;
    case 0x4aed9f: fn_004aed9f(c); return true;
    case 0x4aeda3: fn_004aeda3(c); return true;
    case 0x4aedab: fn_004aedab(c); return true;
    case 0x4aedaf: fn_004aedaf(c); return true;
    case 0x4aedb0: fn_004aedb0(c); return true;
    case 0x4aedb7: fn_004aedb7(c); return true;
    case 0x4aedbc: fn_004aedbc(c); return true;
    case 0x4aedc6: fn_004aedc6(c); return true;
    case 0x4aedca: fn_004aedca(c); return true;
    case 0x4aedd0: fn_004aedd0(c); return true;
    case 0x4aede0: fn_004aede0(c); return true;
    case 0x4aeded: fn_004aeded(c); return true;
    case 0x4aee07: fn_004aee07(c); return true;
    case 0x4aee0d: fn_004aee0d(c); return true;
    case 0x4aee18: fn_004aee18(c); return true;
    case 0x4aee22: fn_004aee22(c); return true;
    case 0x4aee2b: fn_004aee2b(c); return true;
    case 0x4aee35: fn_004aee35(c); return true;
    case 0x4aee3d: fn_004aee3d(c); return true;
    case 0x4aee49: fn_004aee49(c); return true;
    case 0x4aee50: fn_004aee50(c); return true;
    case 0x4aee58: fn_004aee58(c); return true;
    case 0x4aee64: fn_004aee64(c); return true;
    case 0x4aee6b: fn_004aee6b(c); return true;
    case 0x4aee76: fn_004aee76(c); return true;
    case 0x4aee82: fn_004aee82(c); return true;
    case 0x4aee89: fn_004aee89(c); return true;
    case 0x4aee97: fn_004aee97(c); return true;
    case 0x4aeea4: fn_004aeea4(c); return true;
    case 0x4aeeb0: fn_004aeeb0(c); return true;
    case 0x4aeeba: fn_004aeeba(c); return true;
    case 0x4aeec3: fn_004aeec3(c); return true;
    case 0x4aeedd: fn_004aeedd(c); return true;
    case 0x4aeee5: fn_004aeee5(c); return true;
    case 0x4aeef3: fn_004aeef3(c); return true;
    case 0x4aeefa: fn_004aeefa(c); return true;
    case 0x4aef10: fn_004aef10(c); return true;
    case 0x4aef17: fn_004aef17(c); return true;
    case 0x4aef22: fn_004aef22(c); return true;
    case 0x4aef2d: fn_004aef2d(c); return true;
    case 0x4aef3d: fn_004aef3d(c); return true;
    case 0x4aef43: fn_004aef43(c); return true;
    case 0x4aef4f: fn_004aef4f(c); return true;
    case 0x4aef53: fn_004aef53(c); return true;
    case 0x4aef5f: fn_004aef5f(c); return true;
    case 0x4aef68: fn_004aef68(c); return true;
    case 0x4aef6a: fn_004aef6a(c); return true;
    case 0x4aef70: fn_004aef70(c); return true;
    case 0x4aef94: fn_004aef94(c); return true;
    case 0x4aef9e: fn_004aef9e(c); return true;
    case 0x4aefaa: fn_004aefaa(c); return true;
    case 0x4aefb4: fn_004aefb4(c); return true;
    case 0x4aefb8: fn_004aefb8(c); return true;
    case 0x4aefc7: fn_004aefc7(c); return true;
    case 0x4aefd0: fn_004aefd0(c); return true;
    case 0x4aefd7: fn_004aefd7(c); return true;
    case 0x4aefe6: fn_004aefe6(c); return true;
    case 0x4aefed: fn_004aefed(c); return true;
    case 0x4aefef: fn_004aefef(c); return true;
    case 0x4af001: fn_004af001(c); return true;
    case 0x4af00d: fn_004af00d(c); return true;
    case 0x4af015: fn_004af015(c); return true;
    case 0x4af021: fn_004af021(c); return true;
    case 0x4af027: fn_004af027(c); return true;
    case 0x4af02e: fn_004af02e(c); return true;
    case 0x4af041: fn_004af041(c); return true;
    case 0x4af048: fn_004af048(c); return true;
    case 0x4af04a: fn_004af04a(c); return true;
    case 0x4af04c: fn_004af04c(c); return true;
    case 0x4af05f: fn_004af05f(c); return true;
    case 0x4af065: fn_004af065(c); return true;
    case 0x4af069: fn_004af069(c); return true;
    case 0x4af071: fn_004af071(c); return true;
    case 0x4af090: fn_004af090(c); return true;
    case 0x4af0a3: fn_004af0a3(c); return true;
    case 0x4af0b3: fn_004af0b3(c); return true;
    case 0x4af0ba: fn_004af0ba(c); return true;
    case 0x4af0c1: fn_004af0c1(c); return true;
    case 0x4af0cc: fn_004af0cc(c); return true;
    case 0x4af0d0: fn_004af0d0(c); return true;
    case 0x4af0d9: fn_004af0d9(c); return true;
    case 0x4af0e0: fn_004af0e0(c); return true;
    case 0x4af0e9: fn_004af0e9(c); return true;
    case 0x4af0eb: fn_004af0eb(c); return true;
    case 0x4af0f6: fn_004af0f6(c); return true;
    case 0x4af0fc: fn_004af0fc(c); return true;
    case 0x4af108: fn_004af108(c); return true;
    case 0x4af114: fn_004af114(c); return true;
    case 0x4af119: fn_004af119(c); return true;
    case 0x4af120: fn_004af120(c); return true;
    case 0x4af127: fn_004af127(c); return true;
    case 0x4af135: fn_004af135(c); return true;
    case 0x4af13c: fn_004af13c(c); return true;
    case 0x4af13e: fn_004af13e(c); return true;
    case 0x4af145: fn_004af145(c); return true;
    case 0x4af14f: fn_004af14f(c); return true;
    case 0x4af150: fn_004af150(c); return true;
    case 0x4af15e: fn_004af15e(c); return true;
    case 0x4af165: fn_004af165(c); return true;
    case 0x4af169: fn_004af169(c); return true;
    case 0x4af170: fn_004af170(c); return true;
    case 0x4af174: fn_004af174(c); return true;
    case 0x4af17b: fn_004af17b(c); return true;
    case 0x4af18a: fn_004af18a(c); return true;
    case 0x4af199: fn_004af199(c); return true;
    case 0x4af19b: fn_004af19b(c); return true;
    case 0x4af1a4: fn_004af1a4(c); return true;
    case 0x4af1ab: fn_004af1ab(c); return true;
    case 0x4af1b2: fn_004af1b2(c); return true;
    case 0x4af1bf: fn_004af1bf(c); return true;
    case 0x4af1c1: fn_004af1c1(c); return true;
    case 0x4af1ca: fn_004af1ca(c); return true;
    case 0x4af1cc: fn_004af1cc(c); return true;
    case 0x4af1df: fn_004af1df(c); return true;
    case 0x4af1e9: fn_004af1e9(c); return true;
    case 0x4af1f0: fn_004af1f0(c); return true;
    case 0x4af1f6: fn_004af1f6(c); return true;
    case 0x4af205: fn_004af205(c); return true;
    case 0x4af20c: fn_004af20c(c); return true;
    case 0x4af213: fn_004af213(c); return true;
    case 0x4af219: fn_004af219(c); return true;
    case 0x4af22a: fn_004af22a(c); return true;
    case 0x4af22f: fn_004af22f(c); return true;
    case 0x4af242: fn_004af242(c); return true;
    case 0x4af250: fn_004af250(c); return true;
    case 0x4af257: fn_004af257(c); return true;
    case 0x4af25e: fn_004af25e(c); return true;
    case 0x4af261: fn_004af261(c); return true;
    case 0x4af270: fn_004af270(c); return true;
    case 0x4af27f: fn_004af27f(c); return true;
    case 0x4af285: fn_004af285(c); return true;
    case 0x4af28c: fn_004af28c(c); return true;
    case 0x4af293: fn_004af293(c); return true;
    case 0x4af297: fn_004af297(c); return true;
    case 0x4af29e: fn_004af29e(c); return true;
    case 0x4af2a6: fn_004af2a6(c); return true;
    case 0x4af2b0: fn_004af2b0(c); return true;
    case 0x4af2c0: fn_004af2c0(c); return true;
    case 0x4af2cd: fn_004af2cd(c); return true;
    case 0x4af2d5: fn_004af2d5(c); return true;
    case 0x4af2ee: fn_004af2ee(c); return true;
    case 0x4af2f4: fn_004af2f4(c); return true;
    case 0x4af315: fn_004af315(c); return true;
    case 0x4af31b: fn_004af31b(c); return true;
    case 0x4af32a: fn_004af32a(c); return true;
    case 0x4af332: fn_004af332(c); return true;
    case 0x4af339: fn_004af339(c); return true;
    case 0x4af341: fn_004af341(c); return true;
    case 0x4af348: fn_004af348(c); return true;
    case 0x4af350: fn_004af350(c); return true;
    case 0x4af358: fn_004af358(c); return true;
    case 0x4af361: fn_004af361(c); return true;
    case 0x4af36d: fn_004af36d(c); return true;
    case 0x4af375: fn_004af375(c); return true;
    case 0x4af399: fn_004af399(c); return true;
    case 0x4af3a7: fn_004af3a7(c); return true;
    case 0x4af3ab: fn_004af3ab(c); return true;
    case 0x4af3b3: fn_004af3b3(c); return true;
    case 0x4af3ba: fn_004af3ba(c); return true;
    case 0x4af3c0: fn_004af3c0(c); return true;
    case 0x4af3ca: fn_004af3ca(c); return true;
    case 0x4af3d2: fn_004af3d2(c); return true;
    case 0x4af3db: fn_004af3db(c); return true;
    case 0x4af3ec: fn_004af3ec(c); return true;
    case 0x4af3fa: fn_004af3fa(c); return true;
    case 0x4af401: fn_004af401(c); return true;
    case 0x4af406: fn_004af406(c); return true;
    case 0x4af40b: fn_004af40b(c); return true;
    case 0x4af415: fn_004af415(c); return true;
    case 0x4af441: fn_004af441(c); return true;
    case 0x4af463: fn_004af463(c); return true;
    case 0x4af46a: fn_004af46a(c); return true;
    case 0x4af476: fn_004af476(c); return true;
    case 0x4af47d: fn_004af47d(c); return true;
    case 0x4af483: fn_004af483(c); return true;
    case 0x4af48d: fn_004af48d(c); return true;
    case 0x4af495: fn_004af495(c); return true;
    case 0x4af49e: fn_004af49e(c); return true;
    case 0x4af4af: fn_004af4af(c); return true;
    case 0x4af4bd: fn_004af4bd(c); return true;
    case 0x4af4c4: fn_004af4c4(c); return true;
    case 0x4af4c9: fn_004af4c9(c); return true;
    case 0x4af4ce: fn_004af4ce(c); return true;
    case 0x4af4d8: fn_004af4d8(c); return true;
    case 0x4af504: fn_004af504(c); return true;
    case 0x4af526: fn_004af526(c); return true;
    case 0x4af52d: fn_004af52d(c); return true;
    case 0x4af533: fn_004af533(c); return true;
    case 0x4af537: fn_004af537(c); return true;
    case 0x4af538: fn_004af538(c); return true;
    case 0x4af539: fn_004af539(c); return true;
    case 0x4af560: fn_004af560(c); return true;
    case 0x4af590: fn_004af590(c); return true;
    case 0x4af5a5: fn_004af5a5(c); return true;
    case 0x4af5ae: fn_004af5ae(c); return true;
    case 0x4af5f0: fn_004af5f0(c); return true;
    case 0x4af620: fn_004af620(c); return true;
    case 0x4af635: fn_004af635(c); return true;
    case 0x4af63e: fn_004af63e(c); return true;
    case 0x4af660: fn_004af660(c); return true;
    case 0x4af66e: fn_004af66e(c); return true;
    case 0x4af677: fn_004af677(c); return true;
    case 0x4af682: fn_004af682(c); return true;
    case 0x4af688: fn_004af688(c); return true;
    case 0x4af68b: fn_004af68b(c); return true;
    case 0x4af6a0: fn_004af6a0(c); return true;
    case 0x4af6ae: fn_004af6ae(c); return true;
    case 0x4af6b7: fn_004af6b7(c); return true;
    case 0x4af6c2: fn_004af6c2(c); return true;
    case 0x4af6c8: fn_004af6c8(c); return true;
    case 0x4af6cb: fn_004af6cb(c); return true;
    case 0x4af6e0: fn_004af6e0(c); return true;
    case 0x4af6eb: fn_004af6eb(c); return true;
    case 0x4af700: fn_004af700(c); return true;
    case 0x4af71c: fn_004af71c(c); return true;
    case 0x4af725: fn_004af725(c); return true;
    case 0x4af731: fn_004af731(c); return true;
    case 0x4af738: fn_004af738(c); return true;
    case 0x4af73f: fn_004af73f(c); return true;
    case 0x4af744: fn_004af744(c); return true;
    case 0x4af74e: fn_004af74e(c); return true;
    case 0x4af755: fn_004af755(c); return true;
    case 0x4af757: fn_004af757(c); return true;
    case 0x4af75e: fn_004af75e(c); return true;
    case 0x4af782: fn_004af782(c); return true;
    case 0x4af784: fn_004af784(c); return true;
    case 0x4af790: fn_004af790(c); return true;
    case 0x4af7a9: fn_004af7a9(c); return true;
    case 0x4af7b3: fn_004af7b3(c); return true;
    case 0x4af7bb: fn_004af7bb(c); return true;
    case 0x4af7c2: fn_004af7c2(c); return true;
    case 0x4af7cc: fn_004af7cc(c); return true;
    case 0x4af7d3: fn_004af7d3(c); return true;
    case 0x4af7dc: fn_004af7dc(c); return true;
    case 0x4af7ec: fn_004af7ec(c); return true;
    case 0x4af7f1: fn_004af7f1(c); return true;
    case 0x4af7fb: fn_004af7fb(c); return true;
    case 0x4af800: fn_004af800(c); return true;
    case 0x4af804: fn_004af804(c); return true;
    case 0x4af80c: fn_004af80c(c); return true;
    case 0x4af813: fn_004af813(c); return true;
    case 0x4af82f: fn_004af82f(c); return true;
    case 0x4af850: fn_004af850(c); return true;
    case 0x4af856: fn_004af856(c); return true;
    case 0x4af861: fn_004af861(c); return true;
    case 0x4af86b: fn_004af86b(c); return true;
    case 0x4af86f: fn_004af86f(c); return true;
    case 0x4af87a: fn_004af87a(c); return true;
    case 0x4af882: fn_004af882(c); return true;
    case 0x4af889: fn_004af889(c); return true;
    case 0x4af88f: fn_004af88f(c); return true;
    case 0x4af894: fn_004af894(c); return true;
    case 0x4af89f: fn_004af89f(c); return true;
    case 0x4af8a3: fn_004af8a3(c); return true;
    case 0x4af8ae: fn_004af8ae(c); return true;
    case 0x4af8b5: fn_004af8b5(c); return true;
    case 0x4af8b9: fn_004af8b9(c); return true;
    case 0x4af8bb: fn_004af8bb(c); return true;
    case 0x4af8c2: fn_004af8c2(c); return true;
    case 0x4af8c6: fn_004af8c6(c); return true;
    case 0x4af8ca: fn_004af8ca(c); return true;
    case 0x4af8ce: fn_004af8ce(c); return true;
    case 0x4af8d4: fn_004af8d4(c); return true;
    case 0x4af8d9: fn_004af8d9(c); return true;
    case 0x4af8e0: fn_004af8e0(c); return true;
    case 0x4af8e7: fn_004af8e7(c); return true;
    case 0x4af8f0: fn_004af8f0(c); return true;
    case 0x4af928: fn_004af928(c); return true;
    case 0x4af92f: fn_004af92f(c); return true;
    case 0x4af933: fn_004af933(c); return true;
    case 0x4af93a: fn_004af93a(c); return true;
    case 0x4af93e: fn_004af93e(c); return true;
    case 0x4af945: fn_004af945(c); return true;
    case 0x4af94c: fn_004af94c(c); return true;
    case 0x4af953: fn_004af953(c); return true;
    case 0x4af957: fn_004af957(c); return true;
    case 0x4af95e: fn_004af95e(c); return true;
    case 0x4af968: fn_004af968(c); return true;
    case 0x4af96c: fn_004af96c(c); return true;
    case 0x4af978: fn_004af978(c); return true;
    case 0x4af98b: fn_004af98b(c); return true;
    case 0x4af991: fn_004af991(c); return true;
    case 0x4af99a: fn_004af99a(c); return true;
    case 0x4af9a1: fn_004af9a1(c); return true;
    case 0x4af9a7: fn_004af9a7(c); return true;
    case 0x4af9aa: fn_004af9aa(c); return true;
    case 0x4af9b5: fn_004af9b5(c); return true;
    case 0x4af9bf: fn_004af9bf(c); return true;
    case 0x4af9c9: fn_004af9c9(c); return true;
    case 0x4af9d1: fn_004af9d1(c); return true;
    case 0x4af9d5: fn_004af9d5(c); return true;
    case 0x4af9dc: fn_004af9dc(c); return true;
    case 0x4af9e2: fn_004af9e2(c); return true;
    case 0x4af9ee: fn_004af9ee(c); return true;
    case 0x4afa00: fn_004afa00(c); return true;
    case 0x4afa21: fn_004afa21(c); return true;
    case 0x4afa50: fn_004afa50(c); return true;
    case 0x4afa71: fn_004afa71(c); return true;
    case 0x4afaa0: fn_004afaa0(c); return true;
    case 0x4afaa8: fn_004afaa8(c); return true;
    case 0x4afaaf: fn_004afaaf(c); return true;
    case 0x4afab5: fn_004afab5(c); return true;
    case 0x4afab8: fn_004afab8(c); return true;
    case 0x4afac0: fn_004afac0(c); return true;
    case 0x4afac8: fn_004afac8(c); return true;
    case 0x4afacf: fn_004afacf(c); return true;
    case 0x4afad5: fn_004afad5(c); return true;
    case 0x4afad8: fn_004afad8(c); return true;
    case 0x4afae0: fn_004afae0(c); return true;
    case 0x4afb2d: fn_004afb2d(c); return true;
    case 0x4afb34: fn_004afb34(c); return true;
    case 0x4afb40: fn_004afb40(c); return true;
    case 0x4afb49: fn_004afb49(c); return true;
    case 0x4afb68: fn_004afb68(c); return true;
    case 0x4afb80: fn_004afb80(c); return true;
    case 0x4afb90: fn_004afb90(c); return true;
    case 0x4afbc3: fn_004afbc3(c); return true;
    case 0x4afbca: fn_004afbca(c); return true;
    case 0x4afbd2: fn_004afbd2(c); return true;
    case 0x4afbd9: fn_004afbd9(c); return true;
    case 0x4afbdd: fn_004afbdd(c); return true;
    case 0x4afbe4: fn_004afbe4(c); return true;
    case 0x4afbeb: fn_004afbeb(c); return true;
    case 0x4afbef: fn_004afbef(c); return true;
    case 0x4afbf6: fn_004afbf6(c); return true;
    case 0x4afbfa: fn_004afbfa(c); return true;
    case 0x4afc05: fn_004afc05(c); return true;
    case 0x4afc0a: fn_004afc0a(c); return true;
    case 0x4afc10: fn_004afc10(c); return true;
    case 0x4afc17: fn_004afc17(c); return true;
    case 0x4afc1b: fn_004afc1b(c); return true;
    case 0x4afc22: fn_004afc22(c); return true;
    case 0x4afc29: fn_004afc29(c); return true;
    case 0x4afc2d: fn_004afc2d(c); return true;
    case 0x4afc34: fn_004afc34(c); return true;
    case 0x4afc3b: fn_004afc3b(c); return true;
    case 0x4afc42: fn_004afc42(c); return true;
    case 0x4afc44: fn_004afc44(c); return true;
    case 0x4afc4e: fn_004afc4e(c); return true;
    case 0x4afc59: fn_004afc59(c); return true;
    case 0x4afc72: fn_004afc72(c); return true;
    case 0x4afc76: fn_004afc76(c); return true;
    case 0x4afc77: fn_004afc77(c); return true;
    case 0x4afc7e: fn_004afc7e(c); return true;
    case 0x4afc82: fn_004afc82(c); return true;
    case 0x4afc86: fn_004afc86(c); return true;
    case 0x4afc8c: fn_004afc8c(c); return true;
    case 0x4afc93: fn_004afc93(c); return true;
    case 0x4afc9a: fn_004afc9a(c); return true;
    case 0x4afc9e: fn_004afc9e(c); return true;
    case 0x4afca2: fn_004afca2(c); return true;
    case 0x4afca8: fn_004afca8(c); return true;
    case 0x4afcaa: fn_004afcaa(c); return true;
    case 0x4afcbe: fn_004afcbe(c); return true;
    case 0x4afccb: fn_004afccb(c); return true;
    case 0x4afcde: fn_004afcde(c); return true;
    case 0x4afcef: fn_004afcef(c); return true;
    case 0x4afcf1: fn_004afcf1(c); return true;
    case 0x4afcf5: fn_004afcf5(c); return true;
    case 0x4afcfd: fn_004afcfd(c); return true;
    case 0x4afd0c: fn_004afd0c(c); return true;
    case 0x4afd13: fn_004afd13(c); return true;
    case 0x4afd21: fn_004afd21(c); return true;
    case 0x4afd2c: fn_004afd2c(c); return true;
    case 0x4afd30: fn_004afd30(c); return true;
    case 0x4afd40: fn_004afd40(c); return true;
    case 0x4afd44: fn_004afd44(c); return true;
    case 0x4afd4a: fn_004afd4a(c); return true;
    case 0x4afd59: fn_004afd59(c); return true;
    case 0x4afd60: fn_004afd60(c); return true;
    case 0x4afd67: fn_004afd67(c); return true;
    case 0x4afd6b: fn_004afd6b(c); return true;
    case 0x4afd6f: fn_004afd6f(c); return true;
    case 0x4afd76: fn_004afd76(c); return true;
    case 0x4afd78: fn_004afd78(c); return true;
    case 0x4afd7d: fn_004afd7d(c); return true;
    case 0x4afd83: fn_004afd83(c); return true;
    case 0x4afd8e: fn_004afd8e(c); return true;
    case 0x4afd90: fn_004afd90(c); return true;
    case 0x4afda0: fn_004afda0(c); return true;
    case 0x4afdad: fn_004afdad(c); return true;
    case 0x4afdb4: fn_004afdb4(c); return true;
    case 0x4afdb8: fn_004afdb8(c); return true;
    case 0x4afdbc: fn_004afdbc(c); return true;
    case 0x4afdc2: fn_004afdc2(c); return true;
    case 0x4afdcc: fn_004afdcc(c); return true;
    case 0x4afdd8: fn_004afdd8(c); return true;
    case 0x4afde6: fn_004afde6(c); return true;
    case 0x4afdee: fn_004afdee(c); return true;
    case 0x4afdf6: fn_004afdf6(c); return true;
    case 0x4afe00: fn_004afe00(c); return true;
    case 0x4afe06: fn_004afe06(c); return true;
    case 0x4afe12: fn_004afe12(c); return true;
    case 0x4afe16: fn_004afe16(c); return true;
    case 0x4afe1d: fn_004afe1d(c); return true;
    case 0x4afe1f: fn_004afe1f(c); return true;
    case 0x4afe28: fn_004afe28(c); return true;
    case 0x4afe2e: fn_004afe2e(c); return true;
    case 0x4afe35: fn_004afe35(c); return true;
    case 0x4afe39: fn_004afe39(c); return true;
    case 0x4afe44: fn_004afe44(c); return true;
    case 0x4afe55: fn_004afe55(c); return true;
    case 0x4afe5e: fn_004afe5e(c); return true;
    case 0x4afe6b: fn_004afe6b(c); return true;
    case 0x4afe73: fn_004afe73(c); return true;
    case 0x4afe78: fn_004afe78(c); return true;
    case 0x4afe89: fn_004afe89(c); return true;
    case 0x4afe9a: fn_004afe9a(c); return true;
    case 0x4afeb1: fn_004afeb1(c); return true;
    case 0x4afed0: fn_004afed0(c); return true;
    case 0x4afef5: fn_004afef5(c); return true;
    case 0x4aff1c: fn_004aff1c(c); return true;
    case 0x4aff2b: fn_004aff2b(c); return true;
    case 0x4aff62: fn_004aff62(c); return true;
    case 0x4aff80: fn_004aff80(c); return true;
    case 0x4aff88: fn_004aff88(c); return true;
    case 0x4aff8f: fn_004aff8f(c); return true;
    case 0x4aff95: fn_004aff95(c); return true;
    case 0x4aff98: fn_004aff98(c); return true;
    case 0x4affa0: fn_004affa0(c); return true;
    case 0x4affcb: fn_004affcb(c); return true;
    case 0x4affd9: fn_004affd9(c); return true;
    case 0x4affe0: fn_004affe0(c); return true;
    case 0x4affed: fn_004affed(c); return true;
    case 0x4afffc: fn_004afffc(c); return true;
    default: return false;
    }
}
